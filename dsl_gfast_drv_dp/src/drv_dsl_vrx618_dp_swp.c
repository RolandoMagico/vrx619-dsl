// SPDX-License-Identifier: GPL-2.0-only OR BSD-2-Clause
/*
 * VRX618/VRX619 DP Driver - software path between the ACA and the network stack
 *
 * The ACA of the chip moves packets between its own memory and four rings:
 *
 *  TXIN   host -> chip   packets to send, 4 DW descriptors in host memory
 *  TXOUT  chip -> host   addresses of sent buffers, 1 DW each, in host memory
 *  RXIN   host -> chip   free receive buffers; the addresses are written to the
 *                        chip once and are used in turn, only a counter is
 *                        updated afterwards
 *  RXOUT  chip -> host   received packets, 4 DW descriptors in host memory
 *
 * Both sides tell each other about new entries by accumulating counters in the
 * chip. The chip does not write its counters to the host, so the rings are
 * polled: a timer looks for new entries and schedules NAPI.
 */

#include <linux/bitfield.h>
#include <linux/crc32.h>
#include <linux/dma-mapping.h>
#include <linux/etherdevice.h>
#include <linux/hrtimer.h>
#include <linux/if_vlan.h>
#include <linux/io.h>
#include <linux/module.h>
#include <linux/netdevice.h>
#include <linux/skbuff.h>
#include <linux/slab.h>
#include <linux/unaligned.h>
#include <linux/workqueue.h>

#include "drv_dsl_vrx618_dp_aca_defines.h"
#include "drv_dsl_vrx618_dp_swp.h"

#define SWP_TX_NUM		128	/* TXIN and TXOUT entries */
#define SWP_RXOUT_NUM		1024
#define SWP_TX_WAKE		32

/* Host descriptor counters, relative to ACA_HIF_RXIN_HD_ACCUM_ADD. Writing
 * adds the value to or subtracts it from the number of used entries.
 */
#define SWP_HD_RXIN_ADD		0x00
#define SWP_HD_TXIN_ADD		0x04
#define SWP_HD_RXOUT_SUB	0x30
#define SWP_HD_TXOUT_SUB	0x34
#define SWP_HD_RXIN_CNT		0x50
#define SWP_HD_TXIN_CNT		0x54
#define SWP_HD_RXOUT_CNT	0x58
#define SWP_HD_TXOUT_CNT	0x5C

#define SWP_DESC_OWN		BIT(31)
#define SWP_DESC_C		BIT(30)
#define SWP_DESC_SOP		BIT(29)
#define SWP_DESC_EOP		BIT(28)
#define SWP_DESC_BYTE_OFF	GENMASK(25, 23)
#define SWP_DESC_LEN		GENMASK(15, 0)

#define SWP_BUF_PER_PAGE	(PAGE_SIZE / DSL_DP_SWP_BUF_SIZE)

/* Transmit queues of the stack with their own byte queue limits; packets of
 * a queue beyond these are not accounted.
 */
#define SWP_BQL_QUEUES		8

/* Number of frames in a row which decide whether there is an FCS */
#define SWP_FCS_DETECT		8

static unsigned int poll_us = 250;
module_param(poll_us, uint, 0644);
MODULE_PARM_DESC(poll_us, "Ring polling interval in microseconds (default 250)");

static int rx_fcs = -1;
module_param(rx_fcs, int, 0644);
MODULE_PARM_DESC(rx_fcs, "Received frames end with an FCS: 0 no, 1 yes, -1 detect (default)");

static unsigned int tx_stall_s = 30;
module_param(tx_stall_s, uint, 0644);
MODULE_PARM_DESC(tx_stall_s, "Restart the ACA when no sent buffer came back for this many seconds, 0 never (default 30)");

/*
 * The chip is told at start that at most 32 TXOUT entries may wait for the
 * host (ACA_HIF_TX_OUT_MAX_HD), and its own list of them has 32 places: the
 * vendor's kernel connects TXOUT to a port of the buffer manager with 32
 * entries which takes them at once. With more sent buffers than that waiting
 * for the host, entries were seen to be lost and the chip stopped. So do not
 * give the chip more packets than it can give back while the host is late.
 */
static unsigned int tx_max = 31;
module_param(tx_max, uint, 0644);
MODULE_PARM_DESC(tx_max, "Packets the chip may own at a time, 1 to 127 (default 31)");

static unsigned int swp_tx_limit(void)
{
	return clamp(READ_ONCE(tx_max), 1U, SWP_TX_NUM - 1U);
}

/*
 * Byte queue limits: the stack is told how many bytes were given to the chip
 * and how many came back, and holds packets back in the qdisc as soon as more
 * are on their way than the chip returns from one poll to the next. This slows
 * the input down to what the line takes, well before tx_max is reached, and
 * leaves the waiting packets where they can be scheduled and dropped. The
 * driver of the VRX518 does the same.
 */
static bool bql = true;
module_param(bql, bool, 0444);
MODULE_PARM_DESC(bql, "Byte queue limits for the transmit queues (default on, at load time only)");

static unsigned int gap_ms = 100;
module_param(gap_ms, uint, 0644);
MODULE_PARM_DESC(gap_ms, "Skip an empty TXOUT or RXOUT entry when a later one stayed filled for this many milliseconds, 0 never (default 100)");

static unsigned int test_gap;
module_param(test_gap, uint, 0644);
MODULE_PARM_DESC(test_gap, "For testing: 1 moves the TXOUT index, 2 the RXOUT index one entry back, once, as if the chip had left an entry out");

static unsigned int trace_pkts;
module_param(trace_pkts, uint, 0644);
MODULE_PARM_DESC(trace_pkts, "Log this many descriptors and frame headers, counts down");

struct swp_desc {
	u32 dw[4];
};

struct swp_buf {
	void *va;
	dma_addr_t pa;
	bool busy;		/* TX only: owned by the chip */
	u8 txq;			/* TX only: queue of the stack it came from */
	u16 len;		/* TX only: bytes accounted for that queue */
};

struct swp_stats {
	u64 polls;
	u64 tx;
	u64 tx_returned;
	u64 tx_unknown;		/* TXOUT entry which is not one of our buffers */
	u64 tx_full;
	u64 rx;
	u64 rx_unknown;
	u64 rx_bad_len;
	u64 rx_bad_desc;
	u64 rx_nomem;
	u64 rx_down;
	u64 rx_ctl_dw2;		/* position of the control word in RXOUT */
	u64 rx_ctl_dw3;
	u64 tx_stalls;		/* restarts because sent buffers did not come back */
	u64 tx_gaps;		/* times an empty TXOUT entry was skipped */
	u64 tx_gap_slots;
	u64 rx_gaps;		/* the same for RXOUT */
	u64 rx_gap_slots;
};

struct dsl_dp_swp {
	struct device *dev;
	void __iomem *bar;
	void __iomem *cnt;
	struct net_device *ndev;
	struct napi_struct napi;
	struct hrtimer timer;
	bool running;

	spinlock_t tx_lock;	/* TX rings and buffers */
	struct swp_desc *txin;
	dma_addr_t txin_pa;
	u32 *txout;
	dma_addr_t txout_pa;
	unsigned int txin_idx;
	unsigned int txout_idx;
	struct swp_buf tx_buf[SWP_TX_NUM];
	unsigned int tx_next;	/* where to look for a free buffer */
	unsigned int tx_oldest;	/* where to look for a returned buffer */
	unsigned int tx_busy;
	bool tx_stopped;	/* queues stopped for lack of buffers */
	bool bql;		/* byte queue limits in use */
	unsigned int bql_bytes[SWP_BQL_QUEUES];	/* accounted and not back */
	unsigned int bql_pkts[SWP_BQL_QUEUES];

	struct swp_desc *rxout;
	dma_addr_t rxout_pa;
	unsigned int rxout_idx;
	struct swp_buf *rx_buf;
	unsigned int rx_num;
	unsigned int rx_next;
	int rx_fcs_state;	/* -1 unknown, 0 no FCS, 1 FCS */
	int rx_fcs_run;

	struct swp_stats st;

	/* an empty entry with filled ones behind it */
	unsigned long tx_gap_since;	/* jiffies, 0: none seen */
	unsigned int tx_gap_idx;
	unsigned int tx_gap_skip;	/* entries to skip, set by the timer */
	unsigned long rx_gap_since;
	unsigned int rx_gap_idx;
	unsigned int rx_gap_skip;

	/* sent buffers which do not come back */
	u64 stall_returned;	/* tx_returned when last seen moving */
	unsigned long stall_since;	/* jiffies */
	bool stall_pending;
	struct work_struct stall_work;
	void (*stall_restart)(void *ctx);
	void *stall_ctx;
};

static bool swp_trace(void)
{
	if (likely(!trace_pkts))
		return false;
	trace_pkts--;
	return true;
}

/* === buffers === */

static void swp_bufs_free(struct dsl_dp_swp *swp, struct swp_buf *buf,
			  unsigned int num, enum dma_data_direction dir)
{
	unsigned int i;

	for (i = 0; i < num; i += SWP_BUF_PER_PAGE) {
		if (!buf[i].va)
			break;
		dma_unmap_single(swp->dev, buf[i].pa, PAGE_SIZE, dir);
		free_page((unsigned long)buf[i].va);
	}
}

static int swp_bufs_alloc(struct dsl_dp_swp *swp, struct swp_buf *buf,
			  unsigned int num, enum dma_data_direction dir)
{
	unsigned int i, j;

	for (i = 0; i < num; i += SWP_BUF_PER_PAGE) {
		void *va = (void *)get_zeroed_page(GFP_KERNEL);
		dma_addr_t pa;

		if (!va)
			return -ENOMEM;
		pa = dma_map_single(swp->dev, va, PAGE_SIZE, dir);
		if (dma_mapping_error(swp->dev, pa)) {
			free_page((unsigned long)va);
			return -ENOMEM;
		}
		for (j = 0; j < SWP_BUF_PER_PAGE && i + j < num; j++) {
			buf[i + j].va = va + j * DSL_DP_SWP_BUF_SIZE;
			buf[i + j].pa = pa + j * DSL_DP_SWP_BUF_SIZE;
		}
	}

	return 0;
}

/* Buffers come back in order, so the first look normally hits */
static int swp_buf_find(const struct swp_buf *buf, unsigned int num,
			unsigned int hint, dma_addr_t pa)
{
	unsigned int i;

	pa &= ~(dma_addr_t)(DSL_DP_SWP_BUF_SIZE - 1);
	for (i = 0; i < num; i++) {
		if (buf[hint].pa == pa)
			return hint;
		if (++hint == num)
			hint = 0;
	}

	return -1;
}

/* === transmit === */

int dsl_dp_swp_xmit(struct dsl_dp_swp *swp, const struct sk_buff *skb,
		    u32 qid, bool add_fcs)
{
	unsigned int len = max_t(unsigned int, skb->len, ETH_ZLEN);
	struct swp_desc *desc;
	struct swp_buf *buf;
	unsigned int i;
	int ret = 0;

	if (len + ETH_FCS_LEN > DSL_DP_SWP_BUF_SIZE)
		return -EMSGSIZE;

	spin_lock_bh(&swp->tx_lock);

	if (!swp->running) {
		ret = -ENETDOWN;
		goto out;
	}
	if (swp->tx_busy >= swp_tx_limit()) {
		swp->st.tx_full++;
		ret = -EBUSY;
		goto out;
	}

	/* one buffer at least is free */
	i = swp->tx_next;
	while (swp->tx_buf[i].busy)
		i = (i + 1) % SWP_TX_NUM;
	buf = &swp->tx_buf[i];

	if (skb_copy_bits(skb, 0, buf->va, skb->len)) {
		ret = -EINVAL;
		goto out;
	}
	if (len > skb->len)
		memset(buf->va + skb->len, 0, len - skb->len);
	if (add_fcs) {
		put_unaligned_le32(~crc32_le(~0, buf->va, len), buf->va + len);
		len += ETH_FCS_LEN;
	}
	dma_sync_single_for_device(swp->dev, buf->pa, len, DMA_TO_DEVICE);

	buf->busy = true;
	buf->len = 0;
	swp->tx_busy++;
	swp->tx_next = (i + 1) % SWP_TX_NUM;
	if (swp->bql) {
		unsigned int q = skb_get_queue_mapping(skb);

		if (q < SWP_BQL_QUEUES && q < swp->ndev->real_num_tx_queues) {
			buf->txq = q;
			buf->len = len;
			swp->bql_bytes[q] += len;
			swp->bql_pkts[q]++;
			netdev_tx_sent_queue(netdev_get_tx_queue(swp->ndev, q),
					     len);
		}
	}

	desc = &swp->txin[swp->txin_idx];
	desc->dw[0] = qid;
	desc->dw[1] = 0;
	desc->dw[2] = buf->pa;
	dma_wmb();	/* ownership last */
	WRITE_ONCE(desc->dw[3], SWP_DESC_OWN | SWP_DESC_SOP | SWP_DESC_EOP | len);

	if (unlikely(swp_trace())) {
		netdev_info(swp->ndev, "TXIN[%u] %08x %08x %08x %08x\n",
			    swp->txin_idx, desc->dw[0], desc->dw[1],
			    desc->dw[2], desc->dw[3]);
		print_hex_dump(KERN_INFO, "tx: ", DUMP_PREFIX_OFFSET, 16, 1,
			       buf->va, min(len, 64U), false);
	}

	swp->txin_idx = (swp->txin_idx + 1) % SWP_TX_NUM;
	swp->st.tx++;

	wmb();		/* descriptor before the doorbell */
	writel(1, swp->cnt + SWP_HD_TXIN_ADD);

	if (swp->tx_busy >= swp_tx_limit()) {
		netif_tx_stop_all_queues(swp->ndev);
		swp->tx_stopped = true;
	}
out:
	spin_unlock_bh(&swp->tx_lock);

	return ret;
}

/* === an empty ring entry with filled ones behind it ===
 *
 * Both sides walk the rings entry by entry. It was seen that the chip left
 * one TXOUT entry empty and wrote the address of the oldest sent buffer into
 * the next one, and at the same moment did the same to RXOUT: the host then
 * waits at the empty entry for ever, no sent buffer comes back, the transmit
 * queue stays stopped and nothing is received. The chip's own counters did
 * not count the empty entry.
 *
 * So when the entry the host waits at stays empty for gap_ms while one of the
 * next SWP_GAP_LOOK entries is filled, go on at the filled one. The skipped
 * entry is not given back to the chip and no buffer is taken for it.
 */
#define SWP_GAP_LOOK		8

#define SWP_ACA_GNRC_HD_TXIN	0x5C0E8
#define SWP_ACA_GNRC_HD_TXOUT	0x5C0EC
#define SWP_ACA_GNRC_HD_RXIN	0x5C0F0
#define SWP_ACA_GNRC_HD_RXOUT	0x5C0F4

static bool swp_rxout_own(struct dsl_dp_swp *swp, unsigned int idx)
{
	struct swp_desc *desc = &swp->rxout[idx % SWP_RXOUT_NUM];

	return (READ_ONCE(desc->dw[2]) | READ_ONCE(desc->dw[3])) & SWP_DESC_OWN;
}

/* Number of entries to skip from idx to the next filled one, 0 if none */
static unsigned int swp_tx_gap_len(struct dsl_dp_swp *swp, unsigned int idx)
{
	unsigned int k;

	if (READ_ONCE(swp->txout[idx]))
		return 0;
	for (k = 1; k <= SWP_GAP_LOOK; k++)
		if (READ_ONCE(swp->txout[(idx + k) % SWP_TX_NUM]))
			return k;
	return 0;
}

static unsigned int swp_rx_gap_len(struct dsl_dp_swp *swp, unsigned int idx)
{
	unsigned int k;

	if (swp_rxout_own(swp, idx))
		return 0;
	for (k = 1; k <= SWP_GAP_LOOK; k++)
		if (swp_rxout_own(swp, idx + k))
			return k;
	return 0;
}

/* tx_lock held */
static void swp_tx_gap_skip(struct dsl_dp_swp *swp)
{
	unsigned int idx = swp->txout_idx, k;

	if (likely(!swp->tx_gap_skip))
		return;
	swp->tx_gap_skip = 0;
	k = swp_tx_gap_len(swp, idx);
	if (!k)
		return;		/* it has filled in the meantime */

	swp->st.tx_gaps++;
	swp->st.tx_gap_slots += k;
	netdev_warn(swp->ndev,
		    "tx gap %llu: TXOUT[%u] stayed empty, going on at [%u] = %08x; tx %llu returned %llu busy %u, hd txin %u txout %u, chip txin %08x txout %08x\n",
		    swp->st.tx_gaps, idx, (idx + k) % SWP_TX_NUM,
		    READ_ONCE(swp->txout[(idx + k) % SWP_TX_NUM]),
		    swp->st.tx, swp->st.tx_returned, swp->tx_busy,
		    readl(swp->cnt + SWP_HD_TXIN_CNT),
		    readl(swp->cnt + SWP_HD_TXOUT_CNT),
		    readl(swp->bar + SWP_ACA_GNRC_HD_TXIN),
		    readl(swp->bar + SWP_ACA_GNRC_HD_TXOUT));
	swp->txout_idx = (idx + k) % SWP_TX_NUM;
}

/* NAPI context */
static void swp_rx_gap_skip(struct dsl_dp_swp *swp)
{
	unsigned int idx = swp->rxout_idx, k;

	if (likely(!READ_ONCE(swp->rx_gap_skip)))
		return;
	WRITE_ONCE(swp->rx_gap_skip, 0);
	k = swp_rx_gap_len(swp, idx);
	if (!k)
		return;

	swp->st.rx_gaps++;
	swp->st.rx_gap_slots += k;
	netdev_warn(swp->ndev,
		    "rx gap %llu: RXOUT[%u] stayed empty (%08x %08x), going on at [%u] (%08x %08x); rx %llu, hd rxin %u rxout %u, chip rxin %08x rxout %08x\n",
		    swp->st.rx_gaps, idx, swp->rxout[idx].dw[2], swp->rxout[idx].dw[3],
		    (idx + k) % SWP_RXOUT_NUM,
		    swp->rxout[(idx + k) % SWP_RXOUT_NUM].dw[2],
		    swp->rxout[(idx + k) % SWP_RXOUT_NUM].dw[3],
		    swp->st.rx,
		    readl(swp->cnt + SWP_HD_RXIN_CNT),
		    readl(swp->cnt + SWP_HD_RXOUT_CNT),
		    readl(swp->bar + SWP_ACA_GNRC_HD_RXIN),
		    readl(swp->bar + SWP_ACA_GNRC_HD_RXOUT));
	swp->rxout_idx = (idx + k) % SWP_RXOUT_NUM;
}

/* Timer context: only looks, the skipping is left to NAPI. True if there is
 * something for NAPI to do.
 */
static bool swp_gap_check(struct dsl_dp_swp *swp)
{
	unsigned int ms = READ_ONCE(gap_ms), idx;
	bool work = false;

	if (!ms)
		return false;

	idx = READ_ONCE(swp->txout_idx);
	if (READ_ONCE(swp->tx_busy) && swp_tx_gap_len(swp, idx)) {
		if (!swp->tx_gap_since || swp->tx_gap_idx != idx) {
			swp->tx_gap_since = jiffies | 1;
			swp->tx_gap_idx = idx;
		} else if (time_after(jiffies, swp->tx_gap_since + msecs_to_jiffies(ms))) {
			swp->tx_gap_since = 0;
			WRITE_ONCE(swp->tx_gap_skip, 1);
			work = true;
		}
	} else {
		swp->tx_gap_since = 0;
	}

	idx = READ_ONCE(swp->rxout_idx);
	if (swp_rx_gap_len(swp, idx)) {
		if (!swp->rx_gap_since || swp->rx_gap_idx != idx) {
			swp->rx_gap_since = jiffies | 1;
			swp->rx_gap_idx = idx;
		} else if (time_after(jiffies, swp->rx_gap_since + msecs_to_jiffies(ms))) {
			swp->rx_gap_since = 0;
			WRITE_ONCE(swp->rx_gap_skip, 1);
			work = true;
		}
	} else {
		swp->rx_gap_since = 0;
	}

	return work;
}

static void swp_tx_reap(struct dsl_dp_swp *swp)
{
	unsigned int done_bytes[SWP_BQL_QUEUES] = {};
	unsigned int done_pkts[SWP_BQL_QUEUES] = {};
	unsigned int cnt, q;

	spin_lock(&swp->tx_lock);

	if (unlikely(READ_ONCE(test_gap) & 1)) {
		test_gap &= ~1U;
		swp->txout_idx = (swp->txout_idx + SWP_TX_NUM - 1) % SWP_TX_NUM;
		netdev_warn(swp->ndev, "test: TXOUT index moved back to %u\n",
			    swp->txout_idx);
	}
	swp_tx_gap_skip(swp);

	for (cnt = 0; cnt < SWP_TX_NUM; cnt++) {
		u32 pa = READ_ONCE(swp->txout[swp->txout_idx]);
		int i;

		if (!pa)
			break;
		WRITE_ONCE(swp->txout[swp->txout_idx], 0);

		if (unlikely(swp_trace()))
			netdev_info(swp->ndev, "TXOUT[%u] %08x\n",
				    swp->txout_idx, pa);
		swp->txout_idx = (swp->txout_idx + 1) % SWP_TX_NUM;

		i = swp_buf_find(swp->tx_buf, SWP_TX_NUM, swp->tx_oldest, pa);
		if (unlikely(i < 0 || !swp->tx_buf[i].busy)) {
			/* Still one sent packet less: take the oldest one, so
			 * that the transmitter does not run dry.
			 */
			swp->st.tx_unknown++;
			if (!swp->tx_busy)
				continue;
			i = swp->tx_oldest;
			while (!swp->tx_buf[i].busy)
				i = (i + 1) % SWP_TX_NUM;
		}
		swp->tx_buf[i].busy = false;
		swp->tx_busy--;
		swp->tx_oldest = (i + 1) % SWP_TX_NUM;
		swp->st.tx_returned++;
		if (swp->tx_buf[i].len) {
			done_bytes[swp->tx_buf[i].txq] += swp->tx_buf[i].len;
			done_pkts[swp->tx_buf[i].txq]++;
			swp->tx_buf[i].len = 0;
		}
	}

	/* Never report more than was accounted: the kernel stops on that. */
	for (q = 0; q < SWP_BQL_QUEUES; q++) {
		if (!done_pkts[q])
			continue;
		if (WARN_ON_ONCE(done_bytes[q] > swp->bql_bytes[q] ||
				 done_pkts[q] > swp->bql_pkts[q])) {
			done_bytes[q] = min(done_bytes[q], swp->bql_bytes[q]);
			done_pkts[q] = min(done_pkts[q], swp->bql_pkts[q]);
		}
		swp->bql_bytes[q] -= done_bytes[q];
		swp->bql_pkts[q] -= done_pkts[q];
		netdev_tx_completed_queue(netdev_get_tx_queue(swp->ndev, q),
					  done_pkts[q], done_bytes[q]);
	}

	if (cnt) {
		wmb();	/* cleared entries before they are given back */
		writel(cnt, swp->cnt + SWP_HD_TXOUT_SUB);
		if (swp->tx_stopped && swp->tx_busy <= swp_tx_limit() / 2) {
			swp->tx_stopped = false;
			if (netif_running(swp->ndev))
				netif_tx_wake_all_queues(swp->ndev);
		}
	}

	spin_unlock(&swp->tx_lock);
}

/* === receive === */

static bool swp_rx_fcs_ok(const void *data, unsigned int len)
{
	return len > ETH_FCS_LEN &&
	       get_unaligned_le32(data + len - ETH_FCS_LEN) ==
	       (u32)~crc32_le(~0, data, len - ETH_FCS_LEN);
}

/* Length without the FCS. Whether the chip passes it on depends on the
 * firmware configuration, so look at the first frames.
 */
static unsigned int swp_rx_fcs_strip(struct dsl_dp_swp *swp, const void *data,
				     unsigned int len)
{
	int state = rx_fcs >= 0 ? !!rx_fcs : swp->rx_fcs_state;

	if (state < 0) {
		bool ok = swp_rx_fcs_ok(data, len);

		if (ok)
			swp->rx_fcs_run = max(swp->rx_fcs_run, 0) + 1;
		else
			swp->rx_fcs_run = min(swp->rx_fcs_run, 0) - 1;
		if (abs(swp->rx_fcs_run) >= SWP_FCS_DETECT) {
			swp->rx_fcs_state = ok;
			netdev_info(swp->ndev, "received frames %s an FCS\n",
				    ok ? "have" : "do not have");
		}
		state = ok;
	}

	return state ? len - ETH_FCS_LEN : len;
}

static void swp_rx_frame(struct dsl_dp_swp *swp, u32 ctl, u32 ptr)
{
	unsigned int len = FIELD_GET(SWP_DESC_LEN, ctl);
	unsigned int off;
	struct net_device *ndev = swp->ndev;
	struct swp_buf *buf;
	struct sk_buff *skb;
	int i;

	i = swp_buf_find(swp->rx_buf, swp->rx_num, swp->rx_next, ptr);
	if (unlikely(i < 0)) {
		swp->st.rx_unknown++;
		DEV_STATS_INC(ndev, rx_errors);
		return;
	}
	buf = &swp->rx_buf[i];
	swp->rx_next = (i + 1) % swp->rx_num;

	off = (ptr & (DSL_DP_SWP_BUF_SIZE - 1)) +
	      FIELD_GET(SWP_DESC_BYTE_OFF, ctl);

	if (unlikely((ctl & (SWP_DESC_SOP | SWP_DESC_EOP)) !=
		     (SWP_DESC_SOP | SWP_DESC_EOP))) {
		swp->st.rx_bad_desc++;
		DEV_STATS_INC(ndev, rx_errors);
		return;
	}
	if (unlikely(len < ETH_HLEN + ETH_FCS_LEN ||
		     off + len > DSL_DP_SWP_BUF_SIZE)) {
		swp->st.rx_bad_len++;
		DEV_STATS_INC(ndev, rx_length_errors);
		DEV_STATS_INC(ndev, rx_errors);
		return;
	}
	if (!netif_running(ndev)) {
		swp->st.rx_down++;
		return;
	}

	dma_sync_single_for_cpu(swp->dev, buf->pa, DSL_DP_SWP_BUF_SIZE,
				DMA_FROM_DEVICE);

	if (unlikely(swp_trace()))
		print_hex_dump(KERN_INFO, "rx: ", DUMP_PREFIX_OFFSET, 16, 1,
			       buf->va + off, min(len, 64U), false);

	len = swp_rx_fcs_strip(swp, buf->va + off, len);

	skb = napi_alloc_skb(&swp->napi, len);
	if (likely(skb))
		skb_put_data(skb, buf->va + off, len);

	dma_sync_single_for_device(swp->dev, buf->pa, DSL_DP_SWP_BUF_SIZE,
				   DMA_FROM_DEVICE);

	if (unlikely(!skb)) {
		swp->st.rx_nomem++;
		DEV_STATS_INC(ndev, rx_dropped);
		return;
	}

	swp->st.rx++;
	dev_sw_netstats_rx_add(ndev, len);
	skb->protocol = eth_type_trans(skb, ndev);
	napi_gro_receive(&swp->napi, skb);
}

static bool swp_rx_pending(struct dsl_dp_swp *swp)
{
	struct swp_desc *desc = &swp->rxout[swp->rxout_idx];

	return (READ_ONCE(desc->dw[2]) | READ_ONCE(desc->dw[3])) & SWP_DESC_OWN;
}

static int swp_rx(struct dsl_dp_swp *swp, int budget)
{
	int cnt;

	if (unlikely(READ_ONCE(test_gap) & 2)) {
		test_gap &= ~2U;
		swp->rxout_idx = (swp->rxout_idx + SWP_RXOUT_NUM - 1) % SWP_RXOUT_NUM;
		netdev_warn(swp->ndev, "test: RXOUT index moved back to %u\n",
			    swp->rxout_idx);
	}
	swp_rx_gap_skip(swp);

	for (cnt = 0; cnt < budget && swp_rx_pending(swp); cnt++) {
		struct swp_desc *desc = &swp->rxout[swp->rxout_idx];
		u32 ctl, ptr;

		dma_rmb();	/* ownership before the other fields */

		/* The packet DMA of the SoC, for which the chip writes these
		 * descriptors, has the two halves of each 64 bit word swapped
		 * on big endian. Memory is below 2 GB, so only the control word
		 * can have the ownership bit set.
		 */
		if (READ_ONCE(desc->dw[2]) & SWP_DESC_OWN) {
			ctl = READ_ONCE(desc->dw[2]);
			ptr = READ_ONCE(desc->dw[3]);
			swp->st.rx_ctl_dw2++;
		} else {
			ctl = READ_ONCE(desc->dw[3]);
			ptr = READ_ONCE(desc->dw[2]);
			swp->st.rx_ctl_dw3++;
		}

		if (unlikely(swp_trace()))
			netdev_info(swp->ndev, "RXOUT[%u] %08x %08x %08x %08x\n",
				    swp->rxout_idx, desc->dw[0], desc->dw[1],
				    desc->dw[2], desc->dw[3]);

		swp_rx_frame(swp, ctl, ptr);

		WRITE_ONCE(desc->dw[2], 0);
		WRITE_ONCE(desc->dw[3], 0);
		swp->rxout_idx = (swp->rxout_idx + 1) % SWP_RXOUT_NUM;
	}

	if (cnt) {
		wmb();	/* cleared entries before they are given back */
		writel(cnt, swp->cnt + SWP_HD_RXOUT_SUB);
		writel(cnt, swp->cnt + SWP_HD_RXIN_ADD);
	}

	return cnt;
}

/* === sent buffers which do not come back === */

#define SWP_ACA_GNRC_ACT_CNT	0x5C0D4	/* 5 activation counters */
#define SWP_ACA_GNRC_HD_CNT	0x5C0E8	/* 4 host descriptor counters */

static void swp_stall_check(struct dsl_dp_swp *swp)
{
	unsigned int s = READ_ONCE(tx_stall_s);
	u64 returned = READ_ONCE(swp->st.tx_returned);

	if (!s || READ_ONCE(swp->stall_pending))
		return;
	if (!READ_ONCE(swp->tx_busy) || returned != swp->stall_returned ||
	    !netif_carrier_ok(swp->ndev)) {
		swp->stall_returned = returned;
		swp->stall_since = jiffies;
		return;
	}
	if (time_before(jiffies, swp->stall_since + s * HZ))
		return;

	WRITE_ONCE(swp->stall_pending, true);
	schedule_work(&swp->stall_work);
}

static void swp_stall_dump(struct dsl_dp_swp *swp)
{
	const struct swp_stats *st = &swp->st;
	unsigned int busy = READ_ONCE(swp->tx_busy);
	unsigned int first = (swp->txin_idx + SWP_TX_NUM - busy) % SWP_TX_NUM;
	unsigned int last = (swp->txin_idx + SWP_TX_NUM - 1) % SWP_TX_NUM;
	unsigned int i, n;

	netdev_warn(swp->ndev,
		    "tx stall: tx %llu returned %llu busy %u full %llu unknown %llu rx %llu polls %llu, index txin %u txout %u rxout %u\n",
		    st->tx, st->tx_returned, busy, st->tx_full, st->tx_unknown,
		    st->rx, st->polls, swp->txin_idx, swp->txout_idx,
		    swp->rxout_idx);
	netdev_warn(swp->ndev,
		    "tx stall: hd txin %u txout %u rxin %u rxout %u; gnrc act %08x %08x %08x %08x %08x hd %08x %08x %08x %08x\n",
		    readl(swp->cnt + SWP_HD_TXIN_CNT),
		    readl(swp->cnt + SWP_HD_TXOUT_CNT),
		    readl(swp->cnt + SWP_HD_RXIN_CNT),
		    readl(swp->cnt + SWP_HD_RXOUT_CNT),
		    readl(swp->bar + SWP_ACA_GNRC_ACT_CNT),
		    readl(swp->bar + SWP_ACA_GNRC_ACT_CNT + 4),
		    readl(swp->bar + SWP_ACA_GNRC_ACT_CNT + 8),
		    readl(swp->bar + SWP_ACA_GNRC_ACT_CNT + 12),
		    readl(swp->bar + SWP_ACA_GNRC_ACT_CNT + 16),
		    readl(swp->bar + SWP_ACA_GNRC_HD_CNT),
		    readl(swp->bar + SWP_ACA_GNRC_HD_CNT + 4),
		    readl(swp->bar + SWP_ACA_GNRC_HD_CNT + 8),
		    readl(swp->bar + SWP_ACA_GNRC_HD_CNT + 12));

	/* the oldest descriptors the chip did not take, and the newest one */
	for (n = 0, i = first; n < 3 && n < busy; n++, i = (i + 1) % SWP_TX_NUM)
		netdev_warn(swp->ndev, "tx stall: TXIN[%u] %08x %08x %08x %08x\n",
			    i, swp->txin[i].dw[0], swp->txin[i].dw[1],
			    swp->txin[i].dw[2], swp->txin[i].dw[3]);
	if (busy > 3)
		netdev_warn(swp->ndev, "tx stall: TXIN[%u] %08x %08x %08x %08x\n",
			    last, swp->txin[last].dw[0], swp->txin[last].dw[1],
			    swp->txin[last].dw[2], swp->txin[last].dw[3]);
	for (n = 0, i = swp->txout_idx; n < 2; n++, i = (i + 1) % SWP_TX_NUM)
		netdev_warn(swp->ndev, "tx stall: TXOUT[%u] %08x\n", i,
			    swp->txout[i]);

	/* every filled TXOUT entry, and RXOUT around the entry waited at */
	for (n = 0, i = 0; i < SWP_TX_NUM; i++) {
		if (!swp->txout[i])
			continue;
		if (n++ < 24)
			netdev_warn(swp->ndev, "tx stall: filled TXOUT[%u] %08x\n",
				    i, swp->txout[i]);
	}
	netdev_warn(swp->ndev, "tx stall: %u filled TXOUT entries, gaps skipped tx %llu rx %llu\n",
		    n, st->tx_gaps, st->rx_gaps);
	for (n = 0; n < 4; n++) {
		i = (swp->rxout_idx + n) % SWP_RXOUT_NUM;
		netdev_warn(swp->ndev, "tx stall: RXOUT[%u] %08x %08x %08x %08x\n", i,
			    swp->rxout[i].dw[0], swp->rxout[i].dw[1],
			    swp->rxout[i].dw[2], swp->rxout[i].dw[3]);
	}
}

static void swp_stall_work(struct work_struct *work)
{
	struct dsl_dp_swp *swp = container_of(work, struct dsl_dp_swp,
					      stall_work);

	if (swp->running && swp->ndev) {
		swp_stall_dump(swp);
		swp->st.tx_stalls++;
		if (swp->stall_restart) {
			netdev_warn(swp->ndev,
				    "tx stall: no sent buffer came back for %u s, restarting the ACA (%llu)\n",
				    tx_stall_s, swp->st.tx_stalls);
			swp->stall_restart(swp->stall_ctx);
		}
	}

	swp->stall_returned = swp->st.tx_returned;
	swp->stall_since = jiffies;
	WRITE_ONCE(swp->stall_pending, false);
}

void dsl_dp_swp_set_stall_handler(struct dsl_dp_swp *swp,
				  void (*restart)(void *ctx), void *ctx)
{
	swp->stall_restart = restart;
	swp->stall_ctx = ctx;
}

/* === polling === */

static int swp_poll(struct napi_struct *napi, int budget)
{
	struct dsl_dp_swp *swp = container_of(napi, struct dsl_dp_swp, napi);
	int work;

	swp->st.polls++;
	swp_tx_reap(swp);
	work = swp_rx(swp, budget);
	if (work < budget)
		napi_complete_done(napi, work);

	return work;
}

static enum hrtimer_restart swp_timer(struct hrtimer *timer)
{
	struct dsl_dp_swp *swp = container_of(timer, struct dsl_dp_swp, timer);
	unsigned int us = clamp(READ_ONCE(poll_us), 50U, 10000U);

	bool gap = swp_gap_check(swp);

	if (swp_rx_pending(swp) || READ_ONCE(swp->txout[READ_ONCE(swp->txout_idx)]) ||
	    gap)
		napi_schedule(&swp->napi);

	swp_stall_check(swp);

	/* nothing to expect without a line */
	if (!netif_carrier_ok(swp->ndev))
		us = 10000;

	hrtimer_forward_now(timer, us_to_ktime(us));
	return HRTIMER_RESTART;
}

void dsl_dp_swp_start(struct dsl_dp_swp *swp)
{
	if (swp->running || !swp->ndev)
		return;

	swp->stall_returned = swp->st.tx_returned;
	swp->stall_since = jiffies;
	netdev_info(swp->ndev,
		    "software path started: polling every %u us, at most %u packets with the chip, byte queue limits %s, empty ring entries are skipped after %u ms, ACA restart after %u s without returned buffers\n",
		    poll_us, swp_tx_limit(), swp->bql ? "on" : "off", gap_ms,
		    tx_stall_s);
	napi_enable(&swp->napi);
	spin_lock_bh(&swp->tx_lock);
	swp->running = true;
	spin_unlock_bh(&swp->tx_lock);
	hrtimer_start(&swp->timer, us_to_ktime(1000), HRTIMER_MODE_REL_SOFT);
}

void dsl_dp_swp_stop(struct dsl_dp_swp *swp)
{
	if (!swp->running)
		return;

	spin_lock_bh(&swp->tx_lock);
	swp->running = false;
	spin_unlock_bh(&swp->tx_lock);
	hrtimer_cancel(&swp->timer);
	napi_disable(&swp->napi);
}

/* === setup === */

void dsl_dp_swp_attach(struct dsl_dp_swp *swp, struct net_device *ndev)
{
	swp->ndev = ndev;
	swp->bql = bql;
	swp->rx_fcs_state = -1;
	swp->rx_fcs_run = 0;
	netif_napi_add(ndev, &swp->napi, swp_poll);
}

void dsl_dp_swp_detach(struct dsl_dp_swp *swp)
{
	if (!swp->ndev)
		return;
	cancel_work_sync(&swp->stall_work);
	dsl_dp_swp_stop(swp);
	netif_napi_del(&swp->napi);
	swp->ndev = NULL;
}

void dsl_dp_swp_reset(struct dsl_dp_swp *swp)
{
	unsigned int i;

	if (WARN_ON(swp->running))
		return;

	memset(swp->txin, 0, SWP_TX_NUM * sizeof(*swp->txin));
	memset(swp->txout, 0, SWP_TX_NUM * sizeof(*swp->txout));
	memset(swp->rxout, 0, SWP_RXOUT_NUM * sizeof(*swp->rxout));
	/* The stack may send while the rings are cleared: it is turned away
	 * as long as the path does not run, under the same lock.
	 */
	spin_lock_bh(&swp->tx_lock);
	for (i = 0; i < SWP_TX_NUM; i++) {
		swp->tx_buf[i].busy = false;
		swp->tx_buf[i].len = 0;
	}
	if (swp->bql && swp->ndev) {
		for (i = 0; i < SWP_BQL_QUEUES &&
			    i < swp->ndev->real_num_tx_queues; i++)
			netdev_tx_reset_queue(netdev_get_tx_queue(swp->ndev, i));
	}
	memset(swp->bql_bytes, 0, sizeof(swp->bql_bytes));
	memset(swp->bql_pkts, 0, sizeof(swp->bql_pkts));
	spin_unlock_bh(&swp->tx_lock);
	swp->txin_idx = 0;
	swp->txout_idx = 0;
	swp->rxout_idx = 0;
	swp->tx_next = 0;
	swp->tx_oldest = 0;
	swp->tx_busy = 0;
	swp->tx_stopped = false;
	swp->rx_next = 0;
	swp->tx_gap_since = 0;
	swp->tx_gap_skip = 0;
	swp->rx_gap_since = 0;
	swp->rx_gap_skip = 0;
	wmb();	/* clean rings before the chip is started */
}

void dsl_dp_swp_rings_get(struct dsl_dp_swp *swp, struct dsl_dp_swp_rings *r)
{
	r->txin_base = swp->txin_pa;
	r->txin_num = SWP_TX_NUM;
	r->txout_base = swp->txout_pa;
	r->txout_num = SWP_TX_NUM;
	r->rxout_base = swp->rxout_pa;
	r->rxout_num = SWP_RXOUT_NUM;
}

void dsl_dp_swp_free(struct dsl_dp_swp *swp)
{
	if (!swp)
		return;

	dsl_dp_swp_detach(swp);
	if (swp->rx_buf)
		swp_bufs_free(swp, swp->rx_buf, swp->rx_num, DMA_FROM_DEVICE);
	swp_bufs_free(swp, swp->tx_buf, SWP_TX_NUM, DMA_TO_DEVICE);
	if (swp->rxout)
		dma_free_coherent(swp->dev, SWP_RXOUT_NUM * sizeof(*swp->rxout),
				  swp->rxout, swp->rxout_pa);
	if (swp->txout)
		dma_free_coherent(swp->dev, SWP_TX_NUM * sizeof(*swp->txout),
				  swp->txout, swp->txout_pa);
	if (swp->txin)
		dma_free_coherent(swp->dev, SWP_TX_NUM * sizeof(*swp->txin),
				  swp->txin, swp->txin_pa);
	kfree(swp->rx_buf);
	kfree(swp);
}

struct dsl_dp_swp *dsl_dp_swp_alloc(struct device *dev, void __iomem *bar,
				    unsigned int rx_buf_num, u32 *rx_buf_list)
{
	struct dsl_dp_swp *swp;
	unsigned int i;

	swp = kzalloc(sizeof(*swp), GFP_KERNEL);
	if (!swp)
		return NULL;

	swp->dev = dev;
	swp->bar = bar;
	swp->cnt = bar + ACA_HIF_RXIN_HD_ACCUM_ADD;
	INIT_WORK(&swp->stall_work, swp_stall_work);
	swp->rx_num = rx_buf_num;
	swp->rx_fcs_state = -1;
	spin_lock_init(&swp->tx_lock);
	hrtimer_setup(&swp->timer, swp_timer, CLOCK_MONOTONIC,
		      HRTIMER_MODE_REL_SOFT);

	swp->txin = dma_alloc_coherent(dev, SWP_TX_NUM * sizeof(*swp->txin),
				       &swp->txin_pa, GFP_KERNEL);
	swp->txout = dma_alloc_coherent(dev, SWP_TX_NUM * sizeof(*swp->txout),
					&swp->txout_pa, GFP_KERNEL);
	swp->rxout = dma_alloc_coherent(dev, SWP_RXOUT_NUM * sizeof(*swp->rxout),
					&swp->rxout_pa, GFP_KERNEL);
	swp->rx_buf = kcalloc(rx_buf_num, sizeof(*swp->rx_buf), GFP_KERNEL);
	if (!swp->txin || !swp->txout || !swp->rxout || !swp->rx_buf)
		goto err;

	if (swp_bufs_alloc(swp, swp->tx_buf, SWP_TX_NUM, DMA_TO_DEVICE) ||
	    swp_bufs_alloc(swp, swp->rx_buf, rx_buf_num, DMA_FROM_DEVICE))
		goto err;

	for (i = 0; i < rx_buf_num; i++)
		rx_buf_list[i] = swp->rx_buf[i].pa;

	return swp;

err:
	dsl_dp_swp_free(swp);
	return NULL;
}

ssize_t dsl_dp_swp_show(struct dsl_dp_swp *swp, char *buf, size_t size)
{
	const struct swp_stats *st = &swp->st;
	unsigned int bql_bytes = 0, bql_pkts = 0, q;

	for (q = 0; q < SWP_BQL_QUEUES; q++) {
		bql_bytes += READ_ONCE(swp->bql_bytes[q]);
		bql_pkts += READ_ONCE(swp->bql_pkts[q]);
	}

	return scnprintf(buf, size,
		"running:     %d\n"
		"polls:       %llu\n"
		"tx:          %llu\n"
		"tx returned: %llu\n"
		"tx busy:     %u\n"
		"tx unknown:  %llu\n"
		"tx full:     %llu\n"
		"rx:          %llu\n"
		"rx unknown:  %llu\n"
		"rx bad len:  %llu\n"
		"rx bad desc: %llu\n"
		"rx no mem:   %llu\n"
		"rx if down:  %llu\n"
		"rx fcs:      %d\n"
		"rx ctl word: dw2 %llu, dw3 %llu\n"
		"ring index:  txin %u, txout %u, rxout %u\n"
		"hd counters: txin %u, txout %u, rxin %u, rxout %u\n"
		"tx stalls:   %llu\n"
		"tx limit:    %u\n"
		"tx bql:      %s, %u bytes in %u packets accounted\n"
		"tx gaps:     %llu (%llu entries skipped)\n"
		"rx gaps:     %llu (%llu entries skipped)\n"
		"chip hd:     txin %u, txout %u, rxin %u, rxout %u\n",
		swp->running, st->polls, st->tx, st->tx_returned, swp->tx_busy,
		st->tx_unknown, st->tx_full, st->rx, st->rx_unknown,
		st->rx_bad_len, st->rx_bad_desc, st->rx_nomem, st->rx_down,
		swp->rx_fcs_state, st->rx_ctl_dw2, st->rx_ctl_dw3,
		swp->txin_idx, swp->txout_idx, swp->rxout_idx,
		readl(swp->cnt + SWP_HD_TXIN_CNT),
		readl(swp->cnt + SWP_HD_TXOUT_CNT),
		readl(swp->cnt + SWP_HD_RXIN_CNT),
		readl(swp->cnt + SWP_HD_RXOUT_CNT),
		st->tx_stalls,
		swp_tx_limit(),
		swp->bql ? "on" : "off", bql_bytes, bql_pkts,
		st->tx_gaps, st->tx_gap_slots, st->rx_gaps, st->rx_gap_slots,
		readl(swp->bar + SWP_ACA_GNRC_HD_TXIN),
		readl(swp->bar + SWP_ACA_GNRC_HD_TXOUT),
		readl(swp->bar + SWP_ACA_GNRC_HD_RXIN),
		readl(swp->bar + SWP_ACA_GNRC_HD_RXOUT));
}
