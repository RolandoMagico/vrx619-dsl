/****************************************************************************

         Copyright 2020, MaxLinear, Inc.
         Copyright 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   VRX618 DP Emulation Driver - Driver to setup basic datapath (emulation)
*/
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/types.h>
#include <linux/interrupt.h>
#include <linux/etherdevice.h>
#include <linux/if_vlan.h>

#define AVM_JZ54433_AVOID_MULTIPLE_SUBIFS (1)
#if AVM_JZ54433_AVOID_MULTIPLE_SUBIFS
#include <linux/spinlock.h>
#endif

#include "drv_dsl_vrx618_dp_sys_info.h"

#include "vrx618_aca_dc_platform_data.h"
#include "vrx618_dsl_pcie_callback_data.h"

#include "drv_dsl_vrx618_dp_config.h"
#include "drv_dsl_vrx618_dp_osmap.h"

#include "drv_dsl_vrx618_dp_reg_defines.h"
#include "drv_dsl_vrx618_dp_if.h"
#include "drv_dsl_vrx618_dp.h"
#include "drv_dsl_vrx618_dp_linux.h"
#include "drv_dsl_vrx618_dp_aca.h"
#include "drv_dsl_vrx618_dp_atm.h"
#include "drv_dsl_vrx618_dp_fw_cfg.h"
#include "drv_dsl_vrx618_dp_swp.h"

#ifdef __GNUC__
#	define DSL_DP_FCT_IS_NOT_USED __attribute__ ((unused))
#else
#	define DSL_DP_FCT_IS_NOT_USED
#endif

#ifdef DSL_DP_STATIC
#	undef DSL_DP_STATIC
#endif

#if defined(DSL_DP_DEBUG) && (DSL_DP_DEBUG == 1)
#	define DSL_DP_STATIC	static
#else
#	define DSL_DP_STATIC	static
#endif


/* ToDo - provide it from outside */
#define DSL_DP_DEF_ATM_PORT	0
/* ToDo - provide it via function call */
#define DSL_DP_DEF_ATM_TX_RATE	32000

/* default for EoA + LLC */
#define DSL_DP_DEF_ATM_VCC_ACTION_EOA_LLC	(0x10) /* IPD_AAL5_VCC_FCS_REMOVAL_RX_MASK */
#define DSL_DP_DEF_ATM_VCC_ACTION_EOA_VCMUX	(0)

const char g_drv_dsl_dp_whatversion[] = DRV_DSL_DP_WHAT_STR;
struct dsl_dp_global_cfg_s g_drv_dsl_dp_global_cfg =
{
	0,	/* setup_cntrl */
	0,	/* aca_start_selection - ToDo default */
	0,	/* aca_fw_if_location */
	DSL_DP_CLK_PER_REG_OSCCFG_USE,
	e_tc_mode_ptm,
	e_fcs_on,
	DSL_DP_USED_MPOA_TYPE,
	DSL_DP_USED_MPOA_PT,
	DSL_DP_DEF_ATM_VCC_ACTION_EOA_LLC,
	DSL_DP_DEF_ATM_VCC_ACTION_EOA_VCMUX,
	{'\0'},   /* aca_fw_dir_name */
	{'\0'}    /* aca_fw_file_name */
};



static const u32 dp_def_outq_map[DSL_DP_OUTQ_PNUM] = {0xFF, 0};
static const u8 dp_def_macaddr[ETH_ALEN]= {0xAC, 0x9A, 0x96, 0x11, 0x22, 0x33};

/* keeps the PCIe interface data (from the platform device) */
struct dsl_dp_pcie_ep_if_data_s g_drv_dsl_dp_pcie_ep_if_data[DRV_DSL_DP_MAX_PCI_IF];
/* keeps the DSL Datapath driver data */
struct dsl_dp_plat_ctx_s g_dsl_dp_plat_ctx[DRV_DSL_DP_MAX_DEVS];

#if AVM_JZ54433_AVOID_MULTIPLE_SUBIFS
static spinlock_t g_lock;
#endif

#define DSL_DP_DESC_DW_SZ		4

#define DSL_DP_TXIN_BYTE_SWAP		1
#define DSL_DP_TXIN_HOST_DESC_NUM	32
#define DSL_DP_TXIN_PD_SIZE_IN_DW	2

#define DSL_DP_TXOUT_BYTE_SWAP		1
#define DSL_DP_TXOUT_HOST_DESC_NUM	32
#define DSL_DP_TXOUT_PD_SIZE_IN_DW	2

#define DSL_DP_RXIN_BYTE_SWAP		1
#define DSL_DP_RXIN_HOST_DESC_NUM	32
#define DSL_DP_RXIN_PD_SIZE_IN_DW	1

#define DSL_DP_RXOUT_BYTE_SWAP		1
#define DSL_DP_RXOUT_HOST_DESC_NUM	32
#define DSL_DP_RXOUT_PD_SIZE_IN_DW	2


/* === local function ======================
*/

DSL_DP_STATIC int dp_write__osccfg_check(
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	u32 osccfg = 0;

	DSL_DP_FCT_TRACE;

	osccfg = DSL_DP_RD32(DSL_DP_CLK_PER_REG_OSCCFG, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	if (osccfg & ~DSL_DP_GLOBAL_CFG_OSCCFG_OP)
	{
		pr_err("DSL_DP(%s): invalid OSCCFG setup (osccfg=0x%08X, op=0x%08X)\n",
			__func__, osccfg, DSL_DP_GLOBAL_CFG_OSCCFG_OP);
		return -1;
	}

	return 0;
}

/* The GENRISC FW needs access to the IPTC memory region.
   Therefore the ARP7 register is used and must be setup.
   (must be done before starting the GENRISC) */
DSL_DP_STATIC int hw_write__apr_setup(
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	u32 regval0 = 0;

	DSL_DP_FCT_TRACE;

	regval0 = DSL_DP_XBAR_ADDR_ARP_VAL_GET(DSL_DP_MMAP_MEM_BASE_IPTC);
	DSL_DP_WR32(DSL_DP_HOST_REG_APR7, regval0,
		DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
/*
	pr_info("%s - GENRISC FW - ARP7[0x%08X+0x%08X]=0x%08X\n",
		__func__, VRX618_PCIE_VIRT_ADDR_GET(p_if_data),
		DSL_DP_HOST_REG_APR7, regval0);
*/

	return 0;
}


DSL_DP_STATIC unsigned int pcie_if_2_dev_num(
	unsigned int pcie_if_num)
{
	unsigned int i;

	for (i = 0; i < DRV_DSL_DP_MAX_DEVS; i++)
	{
		if (g_dsl_dp_plat_ctx[i].pcie_if_num == pcie_if_num)
			{break;}
	}

	return i;
}

/* === BEGIN - dummy net devcie ======================
*/

#define DSL_DP_DUMP_HDR_SZ	32

DSL_DP_STATIC void dplib_net_dev_skb_data_trace_rate_limit(
	struct sk_buff *p_skb,
	size_t data_size)
{
	int i;

	if (p_skb->len < data_size)
		{data_size = p_skb->len;}
	if (p_skb->data_len != 0 && p_skb->data_len < data_size)
		{data_size = p_skb->data_len;}

	for (i = 0; i < data_size; i++)
	{
		if ((i % 16) == 0) {pr_info_ratelimited("\n");}
		pr_info_ratelimited("0x%x ", p_skb->data[i]);
	}

	return;
}

DSL_DP_STATIC void dplib_net_dev_skb_trace_rate_limit(
	struct sk_buff *p_skb)
{
	pr_info_ratelimited("skb: head: 0x%x, data: 0x%x, tail: 0x%x, end: 0x%x, len: %d\n",
		(u32)p_skb->head, (u32)p_skb->data, (u32)p_skb->tail,
		(u32)p_skb->end, p_skb->len);
	pr_info_ratelimited("skb: clone: %d, users: %d nfrag: %d\n",
		p_skb->cloned, refcount_read(&p_skb->users),
		skb_shinfo(p_skb)->nr_frags);

	if (DSL_DP_SETUP_CNTRL_NETDEV_BUF_DATA_ISSET)
		{dplib_net_dev_skb_data_trace_rate_limit(p_skb, DSL_DP_DUMP_HDR_SZ);}

	return;
}


#define DSL_DP_DUMP_MAX_SZ	512

DSL_DP_STATIC void dplib_net_dev_skb_data_trace_raw(
	struct sk_buff *p_skb,
	size_t data_size)
{
	int i, j;
	char dump_buf[64];

	if (p_skb->len < data_size)
		{data_size = p_skb->len;}
	if ((p_skb->data_len != 0) && (p_skb->data_len < data_size))
		{data_size = p_skb->data_len;}

	for (i = 0, j = 0; i < data_size; i++)
	{
		sprintf(&dump_buf[j * 3], "%02X ",  p_skb->data[i]);
		j++;
		if (j > 15)
		{
			dump_buf[j * 3] = 0;
			printk("%s\n", dump_buf);
			j = 0;
		}
	}
	if (j > 0)
	{
		dump_buf[j * 3] = 0;
		printk("%s\n", dump_buf);
	}

	{printk("\n");}

	return;
}

DSL_DP_STATIC void dplib_net_dev_skb_trace_raw(
	struct sk_buff *p_skb,
	const char *p_descr)
{
	printk("skb_trace: %s\n", p_descr ? p_descr : "none");
	printk("skb: head: 0x%x, data: 0x%x, tail: 0x%x, end: 0x%x, len: %d\n",
		(u32)p_skb->head, (u32)p_skb->data, (u32)p_skb->tail,
		(u32)p_skb->end, p_skb->len);
	printk("skb: clone: %d, users: %d nfrag: %d\n",
		p_skb->cloned, refcount_read(&p_skb->users),
		skb_shinfo(p_skb)->nr_frags);

	if (DSL_DP_SETUP_CNTRL_NETDEV_BUF_DATA_ISSET)
		{dplib_net_dev_skb_data_trace_raw(p_skb, DSL_DP_DUMP_MAX_SZ);}

	return;
}

DSL_DP_STATIC int dplib_ptm_net_get_qid(
	struct dsl_dp_net_dev_s *p_dp_net_dev,
	struct net_device *p_net_dev,
	struct sk_buff *p_skb)
{
	int qid, prio;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = p_dp_net_dev->p_plat_ctx;

	if (p_skb)
	{
		prio = p_skb->priority < DSL_DP_PTM_PRIO_Q_NUM ?
			p_skb->priority : DSL_DP_PTM_PRIO_Q_NUM - 1;
	}
	else
	{
		prio = 0;
	}

	/* Testing: allows to overwrite the found prio */
	if (p_dp_net_dev->prio_test)
	{
#if (DSL_DP_SUPPORT_FCT_TRACE == 1)
		if (DSL_DP_SETUP_CNTRL_NETDEV_FCT_TRACE_ISSET &&
		    (DSL_DP_SETUP_CNTRL_FLAG_ISSET(DSL_DP_SETUP_CNTRL_NETDEV_RXTX)))
		{
			pr_info("==> DSL_DP: %s() - overwrite prio=%d --> %d\n",
			__func__, prio, p_dp_net_dev->prio_test);
		}
#endif
		prio = p_dp_net_dev->prio_test;
	}
	p_dp_net_dev->prio_q_map_stat[prio]++;
	qid = p_dp_net_dev->prio_q_map[prio];
	qid = p_plat_ctx->sub_if.subif_num | DSL_DP_PTM_DESC_QID(qid);

	return qid;
}

/* Takes over the skb */
DSL_DP_STATIC int dplib_send(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct net_device *p_dev,
	struct sk_buff *p_skb,
	int qid,
	enum dsl_dp_pkt_type_e e_pkt_type)
{
	int retval;
	bool b_fcs = (e_pkt_type == e_pkt_type_ptm_single ||
		      e_pkt_type == e_pkt_type_ptm_bonded) &&
		     DSL_DP_DEV_FCS_MODE_GET(p_plat_ctx) == e_fcs_on;

	if (DSL_DP_SETUP_CNTRL_NETDEV_BUF_ISSET &&
	    DSL_DP_SETUP_CNTRL_NETDEV_XMIT_ISSET)
		{drv_dsl_dplib_net_dev_skb_trace(p_skb, "XMIT");}

	retval = dsl_dp_swp_xmit(p_plat_ctx->p_swp, p_skb, qid, b_fcs);
	if (retval == 0)
		{dev_consume_skb_any(p_skb);}
	else
		{dev_kfree_skb_any(p_skb);}

	return retval;
}


DSL_DP_STATIC int dplib_netdev__ops_open(
	struct net_device *p_net_dev)
{
	/* struct dsl_dp_net_dev_s *p_dp_net_dev = netdev_priv(p_net_dev); */

	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_RXTX);

	netif_tx_start_all_queues(p_net_dev);

	return 0;
}

DSL_DP_STATIC int dplib_netdev__ops_stop(
	struct net_device *p_net_dev)
{
	/* struct dsl_dp_net_dev_s *p_dp_net_dev = netdev_priv(p_net_dev); */

	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_RXTX);

	netif_tx_stop_all_queues(p_net_dev);

	return 0;
}






DSL_DP_STATIC netdev_tx_t dplib_netdev__ops_ptm_xmit(
	struct sk_buff *p_skb,
	struct net_device *p_net_dev)
{
	int qid;
	unsigned int len = p_skb->len;
	struct dsl_dp_net_dev_s *p_dp_net_dev = netdev_priv(p_net_dev);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = p_dp_net_dev->p_plat_ctx;

	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_XMIT);

	/* device/showtime status */
	if (p_plat_ctx->sub_if.net_dev_cfg_state == 0)
	{
		dev_kfree_skb_any(p_skb);
		DEV_STATS_INC(p_net_dev, tx_dropped);
		return NETDEV_TX_OK;
	}

	qid = dplib_ptm_net_get_qid(p_dp_net_dev, p_net_dev, p_skb);
	if (dplib_send(p_plat_ctx, p_net_dev, p_skb, qid, e_pkt_type_ptm_single) < 0)
		{DEV_STATS_INC(p_net_dev, tx_dropped);}
	else
		{dev_sw_netstats_tx_add(p_net_dev, 1, len);}

	return NETDEV_TX_OK;
}


DSL_DP_STATIC void dplib_netdev__ops_tx_timeout(
	struct net_device *p_net_dev,
	unsigned int txqueue)
{
	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_XMIT);

	/* the queues are woken up when the chip returns buffers */
	DEV_STATS_INC(p_net_dev, tx_errors);
	netdev_warn_once(p_net_dev, "the chip does not return sent buffers\n");
}

static const struct net_device_ops g_dplib_netdev_dummy_ops = {
	.ndo_open		= dplib_netdev__ops_open,
	.ndo_stop		= dplib_netdev__ops_stop,
	.ndo_set_mac_address	= eth_mac_addr,
	.ndo_validate_addr	= eth_validate_addr,
	.ndo_start_xmit		= dplib_netdev__ops_ptm_xmit,
	.ndo_tx_timeout		= dplib_netdev__ops_tx_timeout,
};



DSL_DP_STATIC void dplib_setup__netdev_setup(
	struct net_device *p_net_dev)
{
	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_RXTX);

	ether_setup(p_net_dev);
	p_net_dev->watchdog_timeo = 10 * HZ;
	p_net_dev->netdev_ops = &g_dplib_netdev_dummy_ops;
	p_net_dev->pcpu_stat_type = NETDEV_PCPU_STAT_TSTATS;
	p_net_dev->max_mtu = DSL_DP_SWP_BUF_SIZE - ETH_HLEN - 2 * VLAN_HLEN - ETH_FCS_LEN;
}

/*
 === END - dummy net devcie ====================== */



#define DSL_DP_NETDEV_NUM_OF_QUEUES	4
#define DSL_DP_NETDEV_NAME	"ptm%d"

DSL_DP_STATIC int dplib_setup__netdev_release(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	struct dsl_dp_net_dev_s *p_dp_net_dev = NULL;

	DSL_DP_FCT_TRACE;

	if (!p_plat_ctx->sub_if.p_dp_net_dev)
		{return 0;}

	p_dp_net_dev = p_plat_ctx->sub_if.p_dp_net_dev;
	p_plat_ctx->sub_if.p_dp_net_dev = NULL;

	unregister_netdev(p_dp_net_dev->p_net_dev);
	dsl_dp_swp_detach(p_plat_ctx->p_swp);
	free_netdev(p_dp_net_dev->p_net_dev);

	return 0;
}


/* The chip stopped taking or returning sent buffers while the line is up:
   restart the ACA as at the device start and enable the traffic again.
   Runs in a work item; skipped while the context is being reconfigured.
*/
static void dplib_swp_stall_restart(void *ctx)
{
	struct dsl_dp_plat_ctx_s *p_plat_ctx = ctx;
	unsigned int ep_id = DSL_DP_EP_ID_GET(p_plat_ctx);
	unsigned int pcie_if_num = DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx);
	unsigned int target_mask = ACA_DIR_MASK_ALL_EN;
	struct net_device *p_net_dev = NULL;
	int retval;

	if (down_trylock(&p_plat_ctx->ctx_lock))
	{
		pr_warn("DSL_DP(%s) - busy, no restart\n", __func__);
		return;
	}
	if (DSL_DP_CFG_STATE_GET(p_plat_ctx) < e_cfg_state_dev_start)
	{
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		return;
	}

	dsl_dp_swp_stop(p_plat_ctx->p_swp);
	(void)dsl_dp_aca_device_stop(p_plat_ctx, pcie_if_num, 0, &target_mask);
	dsl_dp_swp_reset(p_plat_ctx->p_swp);
	retval = dsl_dp_aca_device_start(p_plat_ctx, ep_id, pcie_if_num, 1,
		DSL_DP_GLOBAL_CFG_ACA_START_SEL);
	dsl_dp_swp_start(p_plat_ctx->p_swp);
	if (retval)
		{pr_err("DSL_DP(%s) - ACA restart failed (%d)\n", __func__, retval);}

	if (p_plat_ctx->sub_if.net_dev_cfg_state)
	{
		if ((retval = dp_drv_fw_msg_send__pmi_cb_traffic_ctrl(
				p_plat_ctx, 0, 1 /* enable */, 0)) < 0)
			{pr_err("DSL_DP(%s) - TRAFFIC_CTRL failed (%d)\n", __func__, retval);}
	}
	if (p_plat_ctx->sub_if.p_dp_net_dev)
		{p_net_dev = p_plat_ctx->sub_if.p_dp_net_dev->p_net_dev;}
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	if (p_net_dev && netif_running(p_net_dev))
		{netif_tx_wake_all_queues(p_net_dev);}
	pr_warn("DSL_DP(%s) - ACA restarted\n", __func__);
}


DSL_DP_STATIC int dplib_setup__netdev_create(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	int retval = 0;
	struct net_device *p_net_dev = NULL;
	struct dsl_dp_net_dev_s *p_dp_net_dev = NULL;

	DSL_DP_FCT_TRACE;

	if (p_plat_ctx->sub_if.p_dp_net_dev)
	{
		pr_err("DSL_DP(%s): netdev already exists\n", __func__);
		return -EEXIST;
	}

	/* open dummy netdev
	   - creates a net device with private date (sizeof(struct dsl_dp_net_dev_s))
	   --> get and setup private data afterwards
	*/
#if (LINUX_VERSION_CODE >= KERNEL_VERSION(3,17,0))
	p_net_dev = alloc_netdev_mq(
		sizeof(struct dsl_dp_net_dev_s),
		DSL_DP_NETDEV_NAME, NET_NAME_ENUM, dplib_setup__netdev_setup,
		DSL_DP_NETDEV_NUM_OF_QUEUES);
#else
	p_net_dev = alloc_netdev_mq(
		sizeof(struct dsl_dp_net_dev_s),
		DSL_DP_NETDEV_NAME, dplib_setup__netdev_setup,
		DSL_DP_NETDEV_NUM_OF_QUEUES);
#endif
	if (!p_net_dev)
	{
		pr_err("DSL_DP(%s): alloc_netdev_mq failed\n", __func__);
		return -ENOMEM;
	}

	/* get private data from the net device (allocated before) */
	p_dp_net_dev = netdev_priv(p_net_dev);
	p_dp_net_dev->p_net_dev = p_net_dev;
	eth_hw_addr_set(p_net_dev, dp_def_macaddr);
	/* ToDo - setup netdev
	p_dp_net_dev->prio_q_map;
	*/
	dpos_memcpy(p_dp_net_dev->outq_map, dp_def_outq_map, sizeof(dp_def_outq_map));
	p_dp_net_dev->p_plat_ctx = p_plat_ctx;
	SET_NETDEV_DEV(p_net_dev, dsl_dp_device_get(DSL_DP_DEV_NUM_GET(p_plat_ctx)));
	netif_carrier_off(p_net_dev);
	dsl_dp_swp_attach(p_plat_ctx->p_swp, p_net_dev);
	dsl_dp_swp_set_stall_handler(p_plat_ctx->p_swp,
		dplib_swp_stall_restart, p_plat_ctx);

	if ((retval = register_netdev(p_net_dev)))
	{
		pr_err("DSL_DP(%s): register_netdev failed\n", __func__);
		dsl_dp_swp_detach(p_plat_ctx->p_swp);
		free_netdev(p_net_dev);
		return retval;
	}
	p_plat_ctx->sub_if.p_dp_net_dev = p_dp_net_dev;

	return 0;
}













/* Rings and buffers in host memory. The addresses of the receive buffers are
   provided as the RxIn pointer list. */
DSL_DP_STATIC int dplib_setup__rx_buf_alloc(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const unsigned int rxin_ring_size,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data,
	struct dsl_dp_rx_buf_list_s *p_buf_list)
{
	DSL_DP_FCT_TRACE;

	if (!p_if_data || !p_if_data->p_dma_dev)
	{
		pr_err("DSL_DP(%s): missing PCI device\n", __func__);
		return -ENODEV;
	}

	p_buf_list->p_buffer_list = kcalloc(rxin_ring_size,
		sizeof(unsigned int), GFP_KERNEL);
	if (!p_buf_list->p_buffer_list)
		{return -ENOMEM;}

	p_plat_ctx->p_swp = dsl_dp_swp_alloc(p_if_data->p_dma_dev,
		(void __iomem *)DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data),
		rxin_ring_size, p_buf_list->p_buffer_list);
	if (!p_plat_ctx->p_swp)
	{
		kfree(p_buf_list->p_buffer_list);
		p_buf_list->p_buffer_list = NULL;
		return -ENOMEM;
	}
	p_buf_list->buf_num = rxin_ring_size;

	return 0;
}


DSL_DP_STATIC int dplib_setup__rx_buf_free(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_rx_buf_list_s *p_buf_list)
{
	DSL_DP_FCT_TRACE;

	p_buf_list->buf_num = 0;
	kfree(p_buf_list->p_buffer_list);
	p_buf_list->p_buffer_list = NULL;

	dsl_dp_swp_free(p_plat_ctx->p_swp);
	p_plat_ctx->p_swp = NULL;

	return 0;
}

/* Tell the ACA setup about the rings */
DSL_DP_STATIC void dplib_setup__rings_get(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const unsigned int ep_id)
{
	struct dsl_dp_swp_rings rings;
	struct dsl_dp_hif_soc_cfg_s *p_cfg = &p_plat_ctx->hif_soc_cfg[ep_id];

	DSL_DP_FCT_TRACE;

	dsl_dp_swp_rings_get(p_plat_ctx->p_swp, &rings);

	p_cfg->txin.setup_dyn.desc_base = rings.txin_base;
	p_cfg->txin.setup_dyn.desc_num = rings.txin_num;
	p_cfg->txin.setup_dyn.hd_size_in_dw = DSL_DP_DESC_DW_SZ;

	p_cfg->txout.setup_dyn.desc_base = rings.txout_base;
	p_cfg->txout.setup_dyn.desc_num = rings.txout_num;
	p_cfg->txout.setup_dyn.hd_size_in_dw = 1; /* fix */

	/* the chip only uses the RXIN counter, not the descriptors */
	p_cfg->rxin.setup_dyn.desc_base = rings.rxout_base;
	p_cfg->rxin.setup_dyn.desc_num = rings.rxout_num;
	p_cfg->rxin.setup_dyn.hd_size_in_dw = 1; /* fix */

	p_cfg->rxout.setup_dyn.desc_base = rings.rxout_base;
	p_cfg->rxout.setup_dyn.desc_num = rings.rxout_num;
	p_cfg->rxout.setup_dyn.hd_size_in_dw = DSL_DP_DESC_DW_SZ;
}

/*
   - register net device
   - enable carrier
*/
DSL_DP_STATIC int dp_line_cfg_showtime_enter__ptm(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_net_dev_s *p_dp_net_dev,
	const unsigned int line_num)
{
	int retval;
#if AVM_JZ54433_AVOID_MULTIPLE_SUBIFS
	unsigned long iflags;
	int do_create_subif = 0;
#endif

	DSL_DP_FCT_TRACE;

	DSL_DP_DBG_PRINT(("DSL_DP(%s): line_num=%d, net_dev_cfg_state=%d\n",
		__func__, line_num, p_plat_ctx->sub_if.net_dev_cfg_state));

	if (!p_plat_ctx->sub_if.p_dp_net_dev)
	{
		pr_err("DSL_DP(%s) - missing net device\n", __func__);
		return -ENODEV;
	}

	if (p_plat_ctx->line_info[line_num].line_state == 1)
	{
		DSL_DP_TRACE_MISC(("DSL_DP(%s) - line_num=%d already in showtime\n",
			__func__, line_num));
		return 0;
	}

/* Note: Although we avoid to create multiple subifs in bonding mode, it can theoretically
 *       happen that the first trial to create a subif fails while net_dev_cfg_state is
 *       already set to 1. In that case, no subif is created at the end. */
#if AVM_JZ54433_AVOID_MULTIPLE_SUBIFS
	spin_lock_irqsave(&g_lock, iflags);
	if (p_plat_ctx->sub_if.net_dev_cfg_state == 0) {
		p_plat_ctx->sub_if.net_dev_cfg_state = 1;
		do_create_subif = 1;
	}
	spin_unlock_irqrestore(&g_lock, iflags);
	if (do_create_subif)
#else
	if (p_plat_ctx->sub_if.net_dev_cfg_state == 0)
#endif
	{
		netif_carrier_on(p_dp_net_dev->p_net_dev);

		/* send the traffic enable message to master if group comes up */
		if ((retval = dp_drv_fw_msg_send__pmi_cb_traffic_ctrl(
				p_plat_ctx, 0, 1 /* enable */, 0)) < 0)
		{
			pr_err("DSL_DP(%s): "
				"send fw msg TRAFFIC_CTRL failed <Line[%d]> (ret=%d)\n",
				__func__, DSL_DP_DEV_NUM_GET(p_plat_ctx), retval);
		}

#if !AVM_JZ54433_AVOID_MULTIPLE_SUBIFS
		p_plat_ctx->sub_if.net_dev_cfg_state = 1;
#endif
	}
	/* dummy call, not required for GRX based systems */
	if ((retval = dp_drv_fw_msg_send__pmi_cb_datapath_cfg(
		p_plat_ctx, line_num, p_plat_ctx->sub_if.subif_num, 0)) < 0)
	{
		pr_err("DSL_DP(%s): "
			"send fw msg DATA_PATH_CFG failed <Line[%d]> (ret=%d)\n",
			__func__, DSL_DP_DEV_NUM_GET(p_plat_ctx), retval);
	}

	/* send the traffic enable to the slave in any case */
	if (line_num == 1)
	{
		if ((retval = dp_drv_fw_msg_send__pmi_cb_traffic_ctrl(
				p_plat_ctx, line_num, 1 /* enable */, 0)) < 0)
		{
			pr_err("DSL_DP(%s): "
				"send fw msg TRAFFIC_CTRL failed <Line[%d]> (ret=%d)\n",
				__func__, DSL_DP_DEV_NUM_GET(p_plat_ctx), retval);
		}
	}
	p_plat_ctx->line_info[line_num].line_state = 1;

	return 0;
}

/*
   - unregister net device
   - disable carrier
*/
DSL_DP_STATIC int dp_line_cfg_showtime_exit__ptm(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_net_dev_s *p_dp_net_dev,
	const unsigned int line_num)
{
	u32 i, showtime = 0;
	int retval = 0;

	DSL_DP_FCT_TRACE;

	if (!p_plat_ctx->sub_if.p_dp_net_dev)
	{
		pr_err("DSL_DP(%s) - missing net device\n", __func__);
		return -ENODEV;
	}

	DSL_DP_DBG_PRINT(("DSL_DP(%s): line_num=%d (curr=%d), net_dev_cfg_state=%d\n",
		__func__, line_num, p_plat_ctx->line_info[line_num].line_state,
		p_plat_ctx->sub_if.net_dev_cfg_state));

	if (p_plat_ctx->line_info[line_num].line_state == 1)
	{
		/* send the traffic disable to the slave individually */
		if (line_num == 1)
		{
			if ((retval = dp_drv_fw_msg_send__pmi_cb_traffic_ctrl(
					p_plat_ctx, line_num, 0 /* disable */, 0)) < 0)
			{
				pr_err("DSL_DP(%s): \
					send fw msg TRAFFIC_CTRL failed <Line[%d]> (ret=%d)\n",
					__func__, DSL_DP_DEV_NUM_GET(p_plat_ctx), retval);
			}
		}
		/* dummy call, not required for GRX based systems */
		if ((retval = dp_drv_fw_msg_send__pmi_cb_datapath_cfg(p_plat_ctx,
			line_num, 0 /* subif_num */, 0)) < 0)
		{
			pr_err("DSL_DP(%s): \
				send fw msg DATA_PATH_CFG failed <Line[%d]> (ret=%d)\n",
				__func__, DSL_DP_DEV_NUM_GET(p_plat_ctx), retval);
		}
	}

	p_plat_ctx->line_info[line_num].line_state = 0;
	for (i = 0; i < DSL_DP_MAX_LINES; i++)
	{
		DSL_DP_DBG_PRINT(("DSL_DP(%s): line_info[%d].line_state=%d\n",
			__func__, i, p_plat_ctx->line_info[i].line_state));

		if (p_plat_ctx->line_info[i].line_state)
			{showtime += p_plat_ctx->line_info[i].line_state;}
	}
	if ((showtime == 0) && p_plat_ctx->sub_if.net_dev_cfg_state)
	{
		/* send the disable traffic message to master if group goes down */
		if ((retval = dp_drv_fw_msg_send__pmi_cb_traffic_ctrl(
				p_plat_ctx, 0, 0 /* disable */, 0)) < 0)
		{
			pr_err("DSL_DP(%s): \
				send fw msg TRAFFIC_CTRL failed <Line[%d]> (ret=%d)\n",
				__func__, DSL_DP_DEV_NUM_GET(p_plat_ctx), retval);
		}

		DSL_DP_DBG_PRINT(("DSL_DP(%s): shutdown - showtime=%d, net_dev_cfg_state=%d\n",
			__func__, showtime, p_plat_ctx->sub_if.net_dev_cfg_state));

		/* no line in showtime --> unregister and close */
		netif_carrier_off(p_dp_net_dev->p_net_dev);
		p_plat_ctx->sub_if.net_dev_cfg_state = 0;
	}

	return 0;
}

DSL_DP_STATIC int ctx_setup__global_cfg_init(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{

	DSL_DP_FCT_TRACE;

	/* take over the global init/sysfs parameters */
	/* ToDo - check mask */
	p_plat_ctx->glb_plat_cfg.setup_cntrl = DSL_DP_GLOBAL_CFG_SETUP_CNTRL;
	/* ToDo - check mask */
	p_plat_ctx->glb_plat_cfg.aca_start_sel = DSL_DP_GLOBAL_CFG_ACA_START_SEL;

	return 0;
}

DSL_DP_STATIC int ctx_setup__global_cfg_reset(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{

	DSL_DP_FCT_TRACE;

	dpos_memset(&p_plat_ctx->glb_plat_cfg, 0x0, sizeof(struct dsl_dp_global_plat_cfg_s));

	return 0;
}

/* Init constant HIF values
*/
DSL_DP_STATIC int ctx_setup__hif_const_init(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_hif_soc_cfg_s *p_hif_soc_cfg)
{
	DSL_DP_FCT_TRACE;

	p_hif_soc_cfg->txin.setup_const.byte_swap = DSL_DP_TXIN_BYTE_SWAP;
	p_hif_soc_cfg->txin.setup_const.host_desc_num = DSL_DP_TXIN_HOST_DESC_NUM;
	p_hif_soc_cfg->txin.setup_const.pd_size_in_dw = DSL_DP_TXIN_PD_SIZE_IN_DW;

	p_hif_soc_cfg->txout.setup_const.byte_swap = DSL_DP_TXOUT_BYTE_SWAP;
	p_hif_soc_cfg->txout.setup_const.host_desc_num = DSL_DP_TXOUT_HOST_DESC_NUM;
	p_hif_soc_cfg->txout.setup_const.pd_size_in_dw = DSL_DP_TXOUT_PD_SIZE_IN_DW;

	p_hif_soc_cfg->rxin.setup_const.byte_swap = DSL_DP_RXIN_BYTE_SWAP;
	p_hif_soc_cfg->rxin.setup_const.host_desc_num = DSL_DP_RXIN_HOST_DESC_NUM;
	p_hif_soc_cfg->rxin.setup_const.pd_size_in_dw = DSL_DP_RXIN_PD_SIZE_IN_DW;

	p_hif_soc_cfg->rxout.setup_const.byte_swap = DSL_DP_RXOUT_BYTE_SWAP;
	p_hif_soc_cfg->rxout.setup_const.host_desc_num = DSL_DP_RXOUT_HOST_DESC_NUM;
	p_hif_soc_cfg->rxout.setup_const.pd_size_in_dw = DSL_DP_RXOUT_PD_SIZE_IN_DW;

	DSL_DP_DBG_PRINT(("DSL_DP(%s):\n", __func__));
	DSL_DP_DBG_PRINT(
		("  soc_cfg TXIN:  byte_swap=%d, host_desc_num=%d, pd_size_in_dw=%d\n",
		p_hif_soc_cfg->txin.setup_const.byte_swap,
		p_hif_soc_cfg->txin.setup_const.host_desc_num,
		p_hif_soc_cfg->txin.setup_const.pd_size_in_dw));
	DSL_DP_DBG_PRINT(
		("  soc_cfg TXOUT: byte_swap=%d, host_desc_num=%d, pd_size_in_dw=%d\n",
		p_hif_soc_cfg->txout.setup_const.byte_swap,
		p_hif_soc_cfg->txout.setup_const.host_desc_num,
		p_hif_soc_cfg->txout.setup_const.pd_size_in_dw));
	DSL_DP_DBG_PRINT(
		("  soc_cfg RXIN: byte_swap=%d, host_desc_num=%d, pd_size_in_dw=%d\n",
		p_hif_soc_cfg->rxin.setup_const.byte_swap,
		p_hif_soc_cfg->rxin.setup_const.host_desc_num,
		p_hif_soc_cfg->rxin.setup_const.pd_size_in_dw));
	DSL_DP_DBG_PRINT(
		("  soc_cfg RXOUT: byte_swap=%d, host_desc_num=%d, pd_size_in_dw=%d\n",
		p_hif_soc_cfg->rxout.setup_const.byte_swap,
		p_hif_soc_cfg->rxout.setup_const.host_desc_num,
		p_hif_soc_cfg->rxout.setup_const.pd_size_in_dw));

	return 0;
}

/* Reset constant HIF values
*/
DSL_DP_STATIC int ctx_setup__hif_const_reset(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_hif_soc_cfg_s *p_hif_soc_cfg)
{
	DSL_DP_FCT_TRACE;

	dpos_memset(&p_hif_soc_cfg->rxout.setup_const, 0x0, sizeof(struct dsl_dp_hif_soc_setup_const_s));
	dpos_memset(&p_hif_soc_cfg->rxin.setup_const, 0x0, sizeof(struct dsl_dp_hif_soc_setup_const_s));
	dpos_memset(&p_hif_soc_cfg->txout.setup_const, 0x0, sizeof(struct dsl_dp_hif_soc_setup_const_s));
	dpos_memset(&p_hif_soc_cfg->txin.setup_const, 0x0, sizeof(struct dsl_dp_hif_soc_setup_const_s));

	return 0;
}





/* config state to allow TC mode switch */
#define DSL_DP_CFG_STATE_TC_MODE_DOWN	e_cfg_state_init

/* TC Mode - setup device config struct (default values) */
DSL_DP_STATIC int cfg_state_set_startup_tc__init(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	enum dsl_dp_tc_mode_e e_tc_mode)
{
	DSL_DP_FCT_TRACE;

	DSL_DP_TRACE_MISC(("DSL_DP(%s) - dev[%02d]: set TC mode=%d (old=%d)\n",
		__func__, DSL_DP_DEV_NUM_GET(p_plat_ctx),
		e_tc_mode, DSL_DP_DEV_TC_MODE_GET(p_plat_ctx)));
	DSL_DP_DEV_TC_MODE_SET(p_plat_ctx, e_tc_mode);
	DSL_DP_CFG_STATE_TC_SET(p_plat_ctx, e_cfg_state_init);

	return 0;
}

/* TC Mode - reset device config struct (default values) */
DSL_DP_STATIC int cfg_state_set_shutdown_tc__init(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	DSL_DP_FCT_TRACE;

	/* ToDo: clarify if nothing to do ? */
	/* DSL_DP_CFG_STATE_TC_SET(p_plat_ctx, e_cfg_state_init); */

	return 0;
}

/* TC Mode - setup constant config values
   - ATM setup
   - FCS mode
*/
DSL_DP_STATIC int cfg_state_set_startup_tc__const(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{

	DSL_DP_FCT_TRACE;

	if (dsl_dp_cfg_startup__atm_const(p_plat_ctx) != 0)
		{return -1;}
	DSL_DP_DEV_FCS_MODE_SET(p_plat_ctx, DSL_DP_GLOBAL_CFG_FCS_SWITCH);

	DSL_DP_CFG_STATE_TC_SET(p_plat_ctx, e_cfg_state_const);

	return 0;
}

/* TC Mode - reset constant config values
   - ATM setup
   - FCS mode
*/
DSL_DP_STATIC int cfg_state_set_shutdown_tc__const(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	DSL_DP_FCT_TRACE;

	/* check current state
	   - th TC mode config state can never be higher than the main state, but
	   - if a mode switch failed, the TC config state can be below the main state
	     ==> ensure that we are in the correct TC config state
	*/
	if (DSL_DP_CFG_STATE_TC_GET(p_plat_ctx) != e_cfg_state_const)
		{return 0;}

	if (dsl_dp_cfg_shutdown__atm_const(p_plat_ctx) != 0)
		{return -1;}

	/* decrement state */
	DSL_DP_CFG_STATE_TC_SET(p_plat_ctx, (e_cfg_state_const - 1));

	return 0;
}

/* TC Mode - setup dynamic config values
   - create net device / ATM device
   - open the PMI internal device interface
     --> PTM Bonding: 2 lines
*/
DSL_DP_STATIC int cfg_state_set_startup_tc__dynamic(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	int retval = 0, i, max_line = 1;

	DSL_DP_FCT_TRACE;

	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) == e_tc_mode_ptm_bnd)
		{max_line = 2;}

	if (DSL_DP_MAX_LINES < max_line)
	{
		pr_err("DSL_DP(%s) - invalid max line num = %d (compiled = %d - missmatch)\n",
			__func__, max_line, DSL_DP_MAX_LINES);
		return -EINVAL;
	}

	for (i = 0; i < max_line; i++)
	{
		if ((retval = drv_dsl_pmi_op_inst_open(i)) != 0)
			{return retval;}
	}

	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) == e_tc_mode_atm)
		{retval = dsl_dp_cfg_startup__atm_dynamic(p_plat_ctx);}
	else
		{retval = dplib_setup__netdev_create(p_plat_ctx);}
	if (retval != 0)
		{goto CFG_STATE_SET_STARTUP_TC__DYNAMIC_PMI_OP_INST_EXIT;}

	DSL_DP_CFG_STATE_TC_SET(p_plat_ctx, e_cfg_state_dynamic);

	return 0;

CFG_STATE_SET_STARTUP_TC__DYNAMIC_PMI_OP_INST_EXIT:
	for (i = 0; i < max_line; i++)
		{(void)drv_dsl_pmi_op_inst_close(i);}

	return retval;
}

/* TC mode -
   - release net device / ATM device
*/
DSL_DP_STATIC int cfg_state_set_shutdown_tc__dynamic(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	int retval = 0, tmp, i, line_num = 1;

	DSL_DP_FCT_TRACE;

	/* check current state (see cfg_state_set_shutdown_tc__const) */
	if (DSL_DP_CFG_STATE_TC_GET(p_plat_ctx) != e_cfg_state_dynamic)
		{return 0;}

	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) == e_tc_mode_atm)
		{tmp = dsl_dp_cfg_shutdown__atm_dynamic(p_plat_ctx);}
	else
		{tmp = dplib_setup__netdev_release(p_plat_ctx);}
	retval = (retval) ? retval : tmp;

	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) == e_tc_mode_ptm_bnd)
		{line_num = 2;}

	for (i = 0; i < line_num; i++)
	{
		(void)drv_dsl_pmi_op_inst_close(i);
	}

	if (retval == 0)
	{
		/* decrement state */
		DSL_DP_CFG_STATE_TC_SET(p_plat_ctx, (e_cfg_state_dynamic - 1));
	}

	return retval;
}

DSL_DP_STATIC int cfg_state_set_startup_tc__write(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	DSL_DP_FCT_TRACE;

	DSL_DP_CFG_STATE_TC_SET(p_plat_ctx, e_cfg_state_write);
	return 0;
}

DSL_DP_STATIC int cfg_state_set_shutdown_tc__write(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	DSL_DP_FCT_TRACE;

	/* check current state (see cfg_state_set_shutdown_tc__const) */
	if (DSL_DP_CFG_STATE_TC_GET(p_plat_ctx) != e_cfg_state_write)
		{return 0;}

	/* decrement state */
	DSL_DP_CFG_STATE_TC_SET(p_plat_ctx, (e_cfg_state_write - 1));
	return 0;
}

DSL_DP_STATIC int cfg_state_set_startup_tc__dev_start(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const int b_mode_switch)
{
	int retval = 0;
	unsigned int target_mask = ACA_DIR_MASK_ALL_EN;

	DSL_DP_FCT_TRACE;

	if (b_mode_switch == 1)
	{
		/* Mode Switch: only set task mask */
		if ((retval = dsl_dp_aca_device_start(
				p_plat_ctx, DSL_DP_EP_ID_GET(p_plat_ctx),
				DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx), 0, target_mask)) != 0)
			{return retval;}
	}

	dsl_dp_swp_start(p_plat_ctx->p_swp);

	DSL_DP_CFG_STATE_TC_SET(p_plat_ctx, e_cfg_state_dev_start);

	return retval;
}

DSL_DP_STATIC int cfg_state_set_shutdown_tc__dev_start(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const int b_mode_switch)
{
	int retval = 0;
	unsigned int target_mask = ACA_DIR_MASK_ALL_EN;

	DSL_DP_FCT_TRACE;

	/* check current state (see cfg_state_set_shutdown_tc__const) */
	if (DSL_DP_CFG_STATE_TC_GET(p_plat_ctx) != e_cfg_state_dev_start)
		{return 0;}

	dsl_dp_swp_stop(p_plat_ctx->p_swp);

	/* in case of a mode switch stop the device without reset */
	if (b_mode_switch)
	{
		if ((retval = dsl_dp_aca_device_stop(p_plat_ctx,
				DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx), 0, &target_mask)) != 0)
			{return retval;}
	}

	DSL_DP_CFG_STATE_TC_SET(p_plat_ctx, (e_cfg_state_dev_start - 1));
	return 0;
}

DSL_DP_STATIC int cfg_state_set_startup_tc__dev_run(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	DSL_DP_FCT_TRACE;

	DSL_DP_CFG_STATE_TC_SET(p_plat_ctx, e_cfg_state_dev_run);
	return 0;
}

DSL_DP_STATIC int cfg_state_set_shutdown_tc__dev_run(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const int b_mode_switch)
{
	int retval = 0, tmp;
	unsigned int line;

	DSL_DP_FCT_TRACE;

	/* check current state (see cfg_state_set_shutdown_tc__const) */
	if (DSL_DP_CFG_STATE_TC_GET(p_plat_ctx) != e_cfg_state_dev_run)
		{return 0;}

	/* leave showtime */
	if (b_mode_switch)
	{
		if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) == e_tc_mode_atm)
		{
			for (line = 0; line < DSL_DP_MAX_LINES; line++)
			{
				tmp = dsl_dp_line_cfg_showtime_exit__atm(
						p_plat_ctx, line, DSL_DP_DEF_ATM_PORT);
				retval = retval ? retval : tmp;
			}
		}
		else
		{
			if (p_plat_ctx->sub_if.p_dp_net_dev)
			{
				/* release showtime */
				for (line = 0; line < DSL_DP_MAX_LINES; line++)
				{
					tmp = dp_line_cfg_showtime_exit__ptm(
						p_plat_ctx, p_plat_ctx->sub_if.p_dp_net_dev, line);
					retval = retval ? retval : tmp;
				}
			}
		}
	}

	/* decrement state */
	DSL_DP_CFG_STATE_TC_SET(p_plat_ctx, (e_cfg_state_dev_run - 1));
	return 0;
}

/* Startup TC mode config with the given TC mode until the current main state
*/
DSL_DP_STATIC int cfg_state_startup_tc_mode(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	enum dsl_dp_cfg_state_e e_cfg_state_tc_mode,
	enum dsl_dp_tc_mode_e e_tc_mode)
{
	int retval = -1;

	DSL_DP_FCT_TRACE;

	switch (e_cfg_state_tc_mode)
	{
	case e_cfg_state_init:
		retval = cfg_state_set_startup_tc__init(p_plat_ctx, e_tc_mode);
		break;
	case e_cfg_state_const:
		retval = cfg_state_set_startup_tc__const(p_plat_ctx);
		break;
	case e_cfg_state_dynamic:
		retval = cfg_state_set_startup_tc__dynamic(p_plat_ctx);
		break;
	case e_cfg_state_write:
		retval = cfg_state_set_startup_tc__write(p_plat_ctx);
		break;
	case e_cfg_state_dev_start:
		retval = cfg_state_set_startup_tc__dev_start(p_plat_ctx, 1);
		break;
	case e_cfg_state_dev_run:
		retval = cfg_state_set_startup_tc__dev_run(p_plat_ctx);
		break;
	case e_cfg_state_dev_fail:
		/* device fail
		   - last state keeps last successful config state */
		break;
	default:
		return -1;
	}

	return retval;
}

/* Shutdown the TC Mode config to the base state (mode switch possible)
*/
DSL_DP_STATIC int cfg_state_shutdown_tc_mode(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	enum dsl_dp_cfg_state_e e_cfg_state_tc_mode)
{
	int retval = -1;

	DSL_DP_FCT_TRACE;

	switch (e_cfg_state_tc_mode)
	{
	case e_cfg_state_init:
		retval = cfg_state_set_shutdown_tc__init(p_plat_ctx);
		break;
	case e_cfg_state_const:
		retval = cfg_state_set_shutdown_tc__const(p_plat_ctx);
		break;
	case e_cfg_state_dynamic:
		retval = cfg_state_set_shutdown_tc__dynamic(p_plat_ctx);
		break;
	case e_cfg_state_write:
		retval = cfg_state_set_shutdown_tc__write(p_plat_ctx);
		break;
	case e_cfg_state_dev_start:
		retval = cfg_state_set_shutdown_tc__dev_start(p_plat_ctx, 1);
		break;
	case e_cfg_state_dev_run:
		retval = cfg_state_set_shutdown_tc__dev_run(p_plat_ctx, 1);
		break;
	case e_cfg_state_dev_fail:
		/* device fail
		   - last state keeps last successful config state */
		break;
	default:
		return -1;
	}

	return retval;
}


/* setup device config struct (default values) */
DSL_DP_STATIC int cfg_state_set_startup__init(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	enum dsl_dp_tc_mode_e e_tc_mode)
{
	/*
	   - init module
	   - reset config state
	   - reset statisitics
	*/

	DSL_DP_FCT_TRACE;

	if (cfg_state_set_startup_tc__init(p_plat_ctx, e_tc_mode) != 0)
		{return -1;}

	DSL_DP_CFG_STATE_SET(p_plat_ctx, e_cfg_state_init);

	return 0;
}

/* reset device config struct (default values) */
DSL_DP_STATIC int cfg_state_set_shutdown__init(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	DSL_DP_FCT_TRACE;

	(void)cfg_state_set_shutdown_tc__init(p_plat_ctx);
	/* ToDo: clarify if nothing to do ? */
	/* DSL_DP_CFG_STATE_SET(p_plat_ctx, e_cfg_state_init); */

	return 0;
}

/* setup constant config values
   - set static platform and startup values
   - set static HIF values
*/
DSL_DP_STATIC int cfg_state_set_startup__const(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{

	DSL_DP_FCT_TRACE;

	/* ToDo - check state e_cfg_state_init --> e_cfg_state_const */

	if (ctx_setup__global_cfg_init(p_plat_ctx) != 0)
		{return -1;}
	if (ctx_setup__hif_const_init(p_plat_ctx,
			&p_plat_ctx->hif_soc_cfg[DSL_DP_EP_ID_GET(p_plat_ctx)]) != 0)
		{return -1;}

	if (cfg_state_set_startup_tc__const(p_plat_ctx) != 0)
		{return -1;}

	DSL_DP_CFG_STATE_SET(p_plat_ctx, e_cfg_state_const);

	return 0;
}

/* reset constant config values
   - reset hif const values
   - reset glb config
   - reset fullname
   - decr state
*/
DSL_DP_STATIC int cfg_state_set_shutdown__const(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	DSL_DP_FCT_TRACE;

	if (cfg_state_set_shutdown_tc__const(p_plat_ctx) != 0)
		{return -1;}

	(void)ctx_setup__hif_const_reset(p_plat_ctx,
		&p_plat_ctx->hif_soc_cfg[DSL_DP_EP_ID_GET(p_plat_ctx)]);
	(void)ctx_setup__global_cfg_reset(p_plat_ctx);

	/* decrement state */
	DSL_DP_CFG_STATE_SET(p_plat_ctx, (e_cfg_state_const - 1));

	return 0;
}

/* setup dynamic config values
   - rings and buffers
   - load and parse FW image
   - setup SOC RX buffer list */
DSL_DP_STATIC int cfg_state_set_startup__dynamic(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	int retval = 0;
	unsigned int ep_id = DSL_DP_EP_ID_GET(p_plat_ctx);
	struct dsl_dp_pcie_ep_if_data_s *p_if_data =
		DSL_DP_GLB_PCIE_EP_IF_DATA_GET(DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx));
	struct dsl_dp_rx_buf_list_s *p_buf_list = &p_plat_ctx->rx_buf_list[ep_id];
	struct dsl_dp_aca_fw_info_s *p_fw_info = &p_plat_ctx->aca_fw_info[ep_id];

	DSL_DP_FCT_TRACE;

	/* ToDo - check state e_cfg_state_const --> e_cfg_state_dynamic */

	if ((retval = drv_dsl_dp_aca_fw_setup(DSL_DP_DEV_NUM_GET(p_plat_ctx),
			DSL_DP_GLOBAL_CFG_ACA_FW_DIR_NAME,
			DSL_DP_GLOBAL_CFG_ACA_FW_FILE_NAME, p_fw_info)) != 0)
		{return retval;}

	if ((retval = dplib_setup__rx_buf_alloc(p_plat_ctx,
			p_fw_info->mem_layout.fw_sec_rxin_pd_ring.buf_ring_size,
			p_if_data, p_buf_list)) != 0)
		{goto CFG_STATE_SET_STARTUP__DYNAMIC_FW_SETUP_EXIT;}

	if ((retval = cfg_state_set_startup_tc__dynamic(p_plat_ctx)) != 0)
		{goto CFG_STATE_SET_STARTUP__DYNAMIC_RX_BUF_EXIT;}

	dplib_setup__rings_get(p_plat_ctx, ep_id);

	if ((retval = dsl_dp_aca_hif_setup(p_plat_ctx,
			ep_id, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx))) != 0)
		{goto CFG_STATE_SET_STARTUP_TC__DYNAMIC_EXIT;}

	DSL_DP_CFG_STATE_SET(p_plat_ctx, e_cfg_state_dynamic);

	return retval;

CFG_STATE_SET_STARTUP_TC__DYNAMIC_EXIT:
	(void)cfg_state_set_shutdown_tc__dynamic(p_plat_ctx);
CFG_STATE_SET_STARTUP__DYNAMIC_RX_BUF_EXIT:
	(void)dplib_setup__rx_buf_free(p_plat_ctx, p_buf_list);
CFG_STATE_SET_STARTUP__DYNAMIC_FW_SETUP_EXIT:
	(void)drv_dsl_dp_aca_fw_release(p_fw_info);

	return retval;
}


DSL_DP_STATIC int cfg_state_set_shutdown__dynamic(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	int retval = 0, tmp;
	unsigned int ep_id = DSL_DP_EP_ID_GET(p_plat_ctx);
	struct dsl_dp_rx_buf_list_s *p_buf_list = &p_plat_ctx->rx_buf_list[ep_id];
	struct dsl_dp_aca_fw_info_s *p_fw_info = &p_plat_ctx->aca_fw_info[ep_id];

	DSL_DP_FCT_TRACE;

	tmp = cfg_state_set_shutdown_tc__dynamic(p_plat_ctx);
	retval = (retval) ? retval : tmp;

	tmp = dplib_setup__rx_buf_free(p_plat_ctx, p_buf_list);
	retval = (retval) ? retval : tmp;
	tmp = drv_dsl_dp_aca_fw_release(p_fw_info);
	retval = (retval) ? retval : tmp;
	tmp = dsl_dp_aca_hif_reset(p_plat_ctx);
	retval = (retval) ? retval : tmp;

	if (retval == 0)
	{
		/* decrement state */
		DSL_DP_CFG_STATE_SET(p_plat_ctx, (e_cfg_state_dynamic - 1));
	}

	return retval;
}

/* write config to the device

   - basic dev config (BAR/APR setup)
     - xxx_dp_emul_basic_dev_setup()
   - aca_mem_clear
   - aca_dma_init
   - aca_basic_init (basic cfg, Host Page/Mask, enable xBar)
   - aca_fw_download

   - download FW image
   - set host interface (HIF) params */
DSL_DP_STATIC int cfg_state_set_startup__write(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	int retval = 0;
	unsigned int ep_id = DSL_DP_EP_ID_GET(p_plat_ctx), pcie_if_num = DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx);
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	/* ToDo - check state e_cfg_state_dynamic --> e_cfg_state_write */

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}

	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
		{return -1;}

	if ((retval = dp_write__osccfg_check(p_if_data)) != 0)
		{return retval;}

	if ((retval = hw_write__apr_setup(p_if_data)) != 0)
		{return retval;}

	if ((retval = dsl_dp_aca_hw_write_aca_fw_prepare(p_plat_ctx,
			ep_id, pcie_if_num)) != 0)
		{return retval;}

	if ((retval = dsl_dp_aca_hw_write_dma_init(p_plat_ctx,
			ep_id, pcie_if_num)) != 0)
		{goto CFG_STATE_SET_STARTUP__WRITE_BASIC_FW;}

	if ((retval = dsl_dp_aca_hw_write_aca_fw(p_plat_ctx,
			ep_id, pcie_if_num)) != 0)
		{goto CFG_STATE_SET_STARTUP__WRITE_DMA_INIT_EXIT;}

	if ((retval = dsl_dp_aca_hw_write_hif_rx_buf(p_plat_ctx,
			ep_id, pcie_if_num)) != 0)
		{goto CFG_STATE_SET_STARTUP__WRITE_DMA_INIT_EXIT;}

	(void)cfg_state_set_startup_tc__write(p_plat_ctx);

	DSL_DP_CFG_STATE_SET(p_plat_ctx, e_cfg_state_write);

	return retval;

CFG_STATE_SET_STARTUP__WRITE_DMA_INIT_EXIT:
	/* ToDo cleanup write_dma_init */
CFG_STATE_SET_STARTUP__WRITE_BASIC_FW:
	/* ToDo cleanup write_basic_fw */

	return retval;
}

DSL_DP_STATIC int cfg_state_set_shutdown__write(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	int retval = 0;

	DSL_DP_FCT_TRACE;

	/* ToDo - clarify to reset FW sources and location */

	(void)cfg_state_set_shutdown_tc__write(p_plat_ctx);

	if (retval == 0)
	{
		/* decrement state */
		DSL_DP_CFG_STATE_SET(p_plat_ctx, (e_cfg_state_write - 1));
	}

	return retval;
}


/* device start
   - trigger ACA device start
   - start ring polling
*/
DSL_DP_STATIC int cfg_state_set_startup__dev_start(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	int retval = 0;
	unsigned int ep_id = DSL_DP_EP_ID_GET(p_plat_ctx), pcie_if_num = DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx);
	unsigned int target_mask = ACA_DIR_MASK_ALL_EN;

	DSL_DP_FCT_TRACE;

	/* ToDo - check state e_cfg_state_write --> e_cfg_state_dev_start */

	(void)dsl_dp_aca_device_stop(p_plat_ctx, pcie_if_num, 0, &target_mask);

	dsl_dp_swp_reset(p_plat_ctx->p_swp);

	target_mask = DSL_DP_GLOBAL_CFG_ACA_START_SEL;
	if ((retval = dsl_dp_aca_device_start(
		p_plat_ctx, ep_id, pcie_if_num, 1, target_mask)) != 0)
	{
		pr_err("DSL_DP(%s) - dsl_dp_aca_device_start failed\n", __func__);
		return retval;
	}
	if ((retval = cfg_state_set_startup_tc__dev_start(p_plat_ctx, 0)) != 0)
	{
		pr_err("DSL_DP(%s) - cfg_state_set_startup_tc__dev_start failed\n", __func__);
		return retval;
	}

	DSL_DP_CFG_STATE_SET(p_plat_ctx, e_cfg_state_dev_start);

	return retval;
}


DSL_DP_STATIC int cfg_state_set_shutdown__dev_start(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	int retval = 0, tmp;
	unsigned int target_mask = ACA_DIR_MASK_ALL_EN;

	DSL_DP_FCT_TRACE;

	/* stop traffic ? */
	tmp = cfg_state_set_shutdown_tc__dev_start(p_plat_ctx, 0);
	retval = retval ? retval : tmp;
	tmp = dsl_dp_aca_device_stop(p_plat_ctx, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx), 1, &target_mask);
	retval = retval ? retval : tmp;
	tmp = dsl_dp_aca_device_xbar_shutdown(p_plat_ctx, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx));
	retval = retval ? retval : tmp;

	if (retval == 0)
	{
		/* decrement state */
		DSL_DP_CFG_STATE_SET(p_plat_ctx, (e_cfg_state_dev_start - 1));
		return 0;
	}

	pr_err("DSL_DP(%s) - with errors\n", __func__);
	return retval;
}


/* device run
   - check run state (magic number)
     --> run state timeout */
DSL_DP_STATIC int cfg_state_set_startup__dev_run(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	int retval = 0;
	unsigned int magic_num = 0, timeout_cnt = 5000;

	DSL_DP_FCT_TRACE;

	while (timeout_cnt-- && (magic_num != ACA_HIF_INIT_MAGIC) && (retval == 0))
	{
		retval = dsl_dp_aca_device_magic_get(
			p_plat_ctx, DSL_DP_EP_ID_GET(p_plat_ctx),
			DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx), &magic_num);
		udelay(500);
	}

	if (magic_num == ACA_HIF_INIT_MAGIC)
	{
		(void)cfg_state_set_startup_tc__dev_run(p_plat_ctx);
		DSL_DP_CFG_STATE_SET(p_plat_ctx, e_cfg_state_dev_run);
	}

	return retval;
}

#define DSL_DP_SHUTDOWN_TRAFFIC_TOUT_MS	100
DSL_DP_STATIC int cfg_state_set_shutdown__dev_run(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	int retval = 0, tmp = 0;
	unsigned int line, op_mask, tout_ms, lost_cnt[2] = {0, 0};
	/* unsigned int target_mask = ACA_DIR_MASK_ALL_EN; */

	DSL_DP_FCT_TRACE;

	(void)cfg_state_set_shutdown_tc__dev_run(p_plat_ctx, 0);

	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) == e_tc_mode_atm)
	{
		for (line = 0; line < DSL_DP_MAX_LINES; line++)
		{
			tmp = dsl_dp_line_cfg_showtime_exit__atm(
					p_plat_ctx, line, DSL_DP_DEF_ATM_PORT);
			retval = retval ? retval : tmp;
		}
	}
	else
	{
		if (p_plat_ctx->sub_if.p_dp_net_dev)
		{
			/* release showtime */
			for (line = 0; line < DSL_DP_MAX_LINES; line++)
			{
				tmp = dp_line_cfg_showtime_exit__ptm(
					p_plat_ctx, p_plat_ctx->sub_if.p_dp_net_dev, line);
				retval = retval ? retval : tmp;
			}
		}
	}

	/* ToDo - clarify: DSL_GFAST_DP_OP_TRAFFIC_CNTRL_MASK_TX_RX */
	op_mask = DSL_GFAST_DP_OP_TRAFFIC_CNTRL_MASK_ALL;
	tout_ms = DSL_DP_SHUTDOWN_TRAFFIC_TOUT_MS;
	if ((tmp = drv_dsl_dp_device_traffic_ctrl(
		p_plat_ctx, op_mask, tout_ms, 2, lost_cnt)) != 0)
	{
		pr_err("DSL_DP(%s) - traffic ctrl(op_mask=0x%X, tout_ms=%d): ret=%d, lost_cnt={TX:%d, RX:%d)\n",
			__func__, op_mask, tout_ms, tmp, lost_cnt[0], lost_cnt[1]);
	}
	retval = retval ? retval : tmp;

	DSL_DP_CFG_STATE_SET(p_plat_ctx, (e_cfg_state_dev_run - 1));

	return retval;
}


/* Datapath - startup, set config
*/
DSL_DP_STATIC int cfg_state_set_startup(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	enum dsl_dp_cfg_state_e e_cfg_state_next,
	enum dsl_dp_tc_mode_e e_tc_mode)
{
	int retval = -1;

	DSL_DP_FCT_TRACE;

	if ((DSL_DP_CFG_STATE_GET(p_plat_ctx) > e_cfg_state_init) &&
	    (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode))
	{
		pr_err("DSL_DP(%s) - TC mode missmatch (state=%d: tc_mode=%d != new=%d)\n",
			__func__, DSL_DP_CFG_STATE_GET(p_plat_ctx),
			DSL_DP_DEV_TC_MODE_GET(p_plat_ctx), e_tc_mode);
		return -1;
	}

	switch (e_cfg_state_next)
	{
	case e_cfg_state_init:
		retval = cfg_state_set_startup__init(p_plat_ctx, e_tc_mode);
		break;
	case e_cfg_state_const:
		retval = cfg_state_set_startup__const(p_plat_ctx);
		break;
	case e_cfg_state_dynamic:
		retval = cfg_state_set_startup__dynamic(p_plat_ctx);
		break;
	case e_cfg_state_write:
		retval = cfg_state_set_startup__write(p_plat_ctx);
		break;
	case e_cfg_state_dev_start:
		retval = cfg_state_set_startup__dev_start(p_plat_ctx);
		break;
	case e_cfg_state_dev_run:
		retval = cfg_state_set_startup__dev_run(p_plat_ctx);
		break;
	case e_cfg_state_dev_fail:
		/* device fail
		   - last state keeps last successful config state */
		break;
	default:
		return -1;
	}

	return retval;
}

/* Datapath - shutdown, set config
*/
DSL_DP_STATIC int cfg_state_set_shutdown(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	enum dsl_dp_cfg_state_e e_cfg_state_curr)
{
	int retval = -1;

	DSL_DP_FCT_TRACE;

	switch (e_cfg_state_curr)
	{
	case e_cfg_state_init:
		retval = cfg_state_set_shutdown__init(p_plat_ctx);
		break;
	case e_cfg_state_const:
		retval = cfg_state_set_shutdown__const(p_plat_ctx);
		break;
	case e_cfg_state_dynamic:
		retval = cfg_state_set_shutdown__dynamic(p_plat_ctx);
		break;
	case e_cfg_state_write:
		retval = cfg_state_set_shutdown__write(p_plat_ctx);
		break;
	case e_cfg_state_dev_start:
		retval = cfg_state_set_shutdown__dev_start(p_plat_ctx);
		break;
	case e_cfg_state_dev_run:
		retval = cfg_state_set_shutdown__dev_run(p_plat_ctx);
		break;
	case e_cfg_state_dev_fail:
		/* device fail
		   - last state keeps last successful config state */
		break;
	default:
		return -1;
	}

	return retval;
}

/* Datapath - TC mode switch

   Expect lines are not in showtime

   Steps:
   - get current cfg state
   - shutdown TC Mode state --> switch
   - startup TC mode (new TC mode) --> current state
*/
DSL_DP_STATIC int cfg_state_switch_tc_mode(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	enum dsl_dp_tc_mode_e e_tc_mode)
{
	int retval = 0;
	enum dsl_dp_cfg_state_e e_curr;

	DSL_DP_FCT_TRACE;

	for (e_curr = DSL_DP_CFG_STATE_TC_GET(p_plat_ctx);
	     e_curr > DSL_DP_CFG_STATE_TC_MODE_DOWN; e_curr--)
	{
		if ((retval = cfg_state_shutdown_tc_mode(p_plat_ctx, e_curr)) != 0)
			{break;}
	}

	if (retval)
	{
		pr_err("DSL_DP(%s) - shutdown TC mode switch failed (cfg_state=%d, TC_cfg_state=%d\n",
			__func__, DSL_DP_CFG_STATE_GET(p_plat_ctx),
			DSL_DP_CFG_STATE_TC_GET(p_plat_ctx));
		return retval;
	}

	/* mode switch + configure up until the current main state */
	for (e_curr = DSL_DP_CFG_STATE_TC_GET(p_plat_ctx);
	     e_curr <= DSL_DP_CFG_STATE_GET(p_plat_ctx); e_curr++)
	{
		if ((retval = cfg_state_startup_tc_mode(p_plat_ctx, e_curr, e_tc_mode)) != 0)
			{break;}
	}

	if (retval)
	{
		pr_err("DSL_DP(%s) - startup TC mode switch failed (cfg_state=%d, TC_cfg_state=%d\n",
			__func__, DSL_DP_CFG_STATE_GET(p_plat_ctx),
			DSL_DP_CFG_STATE_TC_GET(p_plat_ctx));
		return -1;
	}

	return retval;
}

DSL_DP_STATIC int dp_net_dev_ptm_prio_get(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const unsigned int n_queues,
	unsigned int *p_queue_map)
{
	unsigned int i;

	DSL_DP_FCT_TRACE;

	if (n_queues > DSL_DP_PTM_PRIO_Q_NUM)
	{
		pr_err("DSL_DP(%s) - invalid num of queues = %d\n",
			__func__, n_queues);
		return -EINVAL;
	}

	if (DSL_DP_CFG_STATE_GET(p_plat_ctx) < e_cfg_state_dynamic)
	{
		pr_err("DSL_DP(%s) - invalid state = %d\n",
			__func__, DSL_DP_CFG_STATE_GET(p_plat_ctx));
		return -1;
	}
	if (!p_plat_ctx->sub_if.p_dp_net_dev)
	{
		pr_err("DSL_DP(%s) - missing net device\n", __func__);
		return -ENODEV;
	}

	for (i = 0; i < n_queues; i++)
		{p_queue_map[i] = p_plat_ctx->sub_if.p_dp_net_dev->prio_q_map[i];}

	return 0;
}

DSL_DP_STATIC int dp_net_dev_ptm_prio_set(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const unsigned int n_queues,
	const unsigned int *p_queue_map)
{
	unsigned int i;

	DSL_DP_FCT_TRACE;

	if (n_queues > DSL_DP_PTM_PRIO_Q_NUM)
	{
		pr_err("DSL_DP(%s) - invalid num of queues = %d\n",
			__func__, n_queues);
		return -EINVAL;
	}

	if (DSL_DP_CFG_STATE_GET(p_plat_ctx) < e_cfg_state_dynamic)
	{
		pr_err("DSL_DP(%s) - invalid state = %d\n",
			__func__, DSL_DP_CFG_STATE_GET(p_plat_ctx));
		return -1;
	}
	if (!p_plat_ctx->sub_if.p_dp_net_dev)
	{
		pr_err("DSL_DP(%s) - missing net device\n", __func__);
		return -ENODEV;
	}

	for (i = 0; i < n_queues; i++)
		{p_plat_ctx->sub_if.p_dp_net_dev->prio_q_map[i] = p_queue_map[i];}

	return 0;
}



DSL_DP_STATIC int dp_net_dev_ptm_prio_test_get(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	DSL_DP_FCT_TRACE;

	if (!p_plat_ctx->sub_if.p_dp_net_dev)
	{
		pr_err("DSL_DP(%s) - missing net device\n", __func__);
		return -ENODEV;
	}

	return p_plat_ctx->sub_if.p_dp_net_dev->prio_test;
}

DSL_DP_STATIC int dp_net_dev_pmt_prio_test_set(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const int prio_test)
{
	DSL_DP_FCT_TRACE;

	if (!p_plat_ctx->sub_if.p_dp_net_dev)
	{
		pr_err("DSL_DP(%s) - missing net device\n", __func__);
		return -ENODEV;
	}
	p_plat_ctx->sub_if.p_dp_net_dev->prio_test = prio_test;

	return 0;
}


/* === global function ======================
*/


#define DSL_DP_SKB_TRACE_RATE_LIMIT	0
void drv_dsl_dplib_net_dev_skb_trace(
	struct sk_buff *p_skb,
	const char *p_descr)
{
	if (DSL_DP_SKB_TRACE_RATE_LIMIT == 1)
	{
		dplib_net_dev_skb_trace_rate_limit(p_skb);
	}
	else
	{
		dplib_net_dev_skb_trace_raw(p_skb, p_descr);
	}
}


/* Datapath - basic driver init
   - reset global data
   - basic setup (alloc mem, init locks, ...)
*/
int drv_dsl_dp_init__basic(void)
{
	unsigned int i;
#	if (DRV_DSL_DP_SUPPORT_ATM == 1)
	unsigned int j;
#	endif

	DSL_DP_FCT_TRACE;

	dpos_memset(&g_dsl_dp_plat_ctx, 0x00, sizeof(struct dsl_dp_plat_ctx_s) * DRV_DSL_DP_MAX_DEVS);
	dpos_memset(&g_drv_dsl_dp_pcie_ep_if_data, 0x00,
		sizeof(struct dsl_dp_pcie_ep_if_data_s) * DRV_DSL_DP_MAX_PCI_IF);

	for (i = 0; i < DRV_DSL_DP_MAX_DEVS; i++)
	{
		g_dsl_dp_plat_ctx[i].dev_num = i;
		/* clarify - which PCIe IF should be used */
		g_dsl_dp_plat_ctx[i].pcie_if_num = i;

		sema_init(&g_dsl_dp_plat_ctx[i].ctx_lock, 1);

#		if (DRV_DSL_DP_SUPPORT_ATM == 1)
		spin_lock_init(&g_dsl_dp_plat_ctx[i].atm_ctx.atm_ctx_lock);
#		endif

#		if (DRV_DSL_DP_SUPPORT_ATM == 1)
		for (j = 0; j <DSL_DP_ATM_PORT_NUMBER; j++)
		{
			g_dsl_dp_plat_ctx[i].atm_ctx.atm_port[j].atm_port_id = j;
		}
		for (j = 0; j <DSL_DP_ATM_PVC_NUMBER; j++)
		{
			g_dsl_dp_plat_ctx[i].atm_ctx.atm_pvc[j].atm_pvc_id = j;
		}
#		endif
		(void)dp_drv_fw_cfg_basic_init(&g_dsl_dp_plat_ctx[i]);
	}

#if AVM_JZ54433_AVOID_MULTIPLE_SUBIFS
	spin_lock_init(&g_lock);
#endif

	return 0;
}

/* Datapath - basic driver release
   - release resouces (locks, free mem)
   - reset global data ?
*/
void drv_dsl_dp_exit__basic(void)
{
	unsigned int i;

	DSL_DP_FCT_TRACE;

	for (i = 0; i < DRV_DSL_DP_MAX_DEVS; i++)
	{
		(void)dp_drv_fw_cfg_basic_release(&g_dsl_dp_plat_ctx[i]);
	}

	return;
}


int drv_dsl_dp_init__dev_cfg(
	unsigned int dev_num,
	unsigned int pcie_if_num,
	unsigned int ep_id,
	unsigned int fcs_mode)
{
	struct dsl_dp_plat_ctx_s *p_plat_ctx;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	DSL_DP_DEV_NUM_CHECK_EXIT(dev_num);
	DSL_DP_PCI_IF_NUM_CHECK_EXIT(pcie_if_num);
	DSL_DP_EP_ID_CHECK_EXIT(ep_id);

	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
		{return -1;}
	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
		{return -1;}

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	DSL_DP_DEV_NUM_SET(p_plat_ctx, dev_num);
	DSL_DP_PCIE_IF_NUM_SET(p_plat_ctx, pcie_if_num);
	DSL_DP_EP_ID_SET(p_plat_ctx, ep_id);
	DSL_DP_DEV_FCS_MODE_SET(p_plat_ctx, fcs_mode);
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return 0;
}

/* Datapath - startup
   Startup until the given config state
*/
int drv_dsl_dp_cfg_startup(
	unsigned int dev_num,
	unsigned int pcie_if_num,
	enum dsl_dp_cfg_state_e e_cfg_state,
	enum dsl_dp_tc_mode_e e_tc_mode)
{
	int retval = 0;
	enum dsl_dp_cfg_state_e e_next, e_cfg_state_new;
	struct dsl_dp_plat_ctx_s *p_plat_ctx;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
	{
		pr_err("DSL_DP(%s) - invalid pcie_if_num=%d (max pcie if=%d)\n",
			__func__, dev_num, DRV_DSL_DP_MAX_PCI_IF);
		return -1;
	}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
	{
		pr_err("DSL_DP(%s) - invalid PCIe IF Data (pcie_if_num=%d)\n",
			__func__, dev_num);
		return -1;
	}
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("DSL_DP(%s) - invalid dev_num=%d (max devs=%d)\n",
			__func__, dev_num, DRV_DSL_DP_MAX_DEVS);
		return -1;
	}

	/* the last state the SW can configure is the "dev_start",
	   "dev_run" is signaled by the FW */
	e_cfg_state_new = (e_cfg_state > DSL_DP_CFG_STATE_LAST_ACT) ?
		DSL_DP_CFG_STATE_LAST_ACT : e_cfg_state;

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	if (DSL_DP_CFG_STATE_GET(p_plat_ctx) == e_cfg_state_init)
	{
		if ((retval = cfg_state_set_startup(p_plat_ctx, e_cfg_state_init, e_tc_mode)) != 0)
		{
			DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
			pr_err("DSL_DP(%s) - setup TC mode (%d) failed\n", __func__, e_tc_mode);
			return -1;
		}
	}
	else
	{
		if (!DSL_DP_DEV_TC_MODE_ISVALID(p_plat_ctx))
		{
			DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
			pr_err("DSL_DP(%s) - missing TC mode\n", __func__);
			return -1;
		}
	}

	/* setup and write until required config state */
	for (e_next = DSL_DP_CFG_STATE_GET(p_plat_ctx) + 1; e_next <= e_cfg_state_new; e_next++)
	{
		if ((retval = cfg_state_set_startup(p_plat_ctx, e_next, e_tc_mode)) != 0)
			{break;}
	}

	/* check required config state after FW start */
	if (   (retval == 0)
	    && (e_cfg_state > DSL_DP_CFG_STATE_GET(p_plat_ctx))
	    && (DSL_DP_CFG_STATE_GET(p_plat_ctx) == DSL_DP_CFG_STATE_LAST_ACT)
	   )
	{
		/* wait for Device Ready (FW must reach run-state) */
		e_cfg_state_new = (e_cfg_state > DSL_DP_CFG_STATE_DEV_RDY) ?
			DSL_DP_CFG_STATE_DEV_RDY : e_cfg_state;
		for (e_next = DSL_DP_CFG_STATE_LAST_ACT + 1; e_next <= e_cfg_state_new; e_next++)
		{
			if ((retval = cfg_state_set_startup(p_plat_ctx, e_next, e_tc_mode)) != 0)
				{break;}
		}
	}

	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
}

int drv_dsl_dp_cfg_shutdown(
	unsigned int dev_num,
	unsigned int pcie_if_num,
	enum dsl_dp_cfg_state_e e_cfg_state)
{
	int retval = 0;
	enum dsl_dp_cfg_state_e e_curr = e_cfg_state_init, e_cfg_state_new;
	struct dsl_dp_plat_ctx_s *p_plat_ctx;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
	{
		pr_err("DSL_DP(%s) - invalid pcie_if_num=%d (max pcie if=%d)\n",
			__func__, dev_num, DRV_DSL_DP_MAX_PCI_IF);
		return -1;
	}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
	{
		pr_err("DSL_DP(%s) - invalid PCIe IF Data (pcie_if_num=%d)\n",
			__func__, dev_num);
		return -1;
	}
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("DSL_DP(%s) - invalid dev_num=%d (max devs=%d)\n",
			__func__, dev_num, DRV_DSL_DP_MAX_DEVS);
		return -1;
	}

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	if (e_cfg_state > DSL_DP_CFG_STATE_GET(p_plat_ctx))
	{
		pr_err("DSL_DP(%s) - cannot configure up curr %d --> %d\n",
			__func__, DSL_DP_CFG_STATE_GET(p_plat_ctx), e_cfg_state);
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		return -1;
	}

	if (e_cfg_state == DSL_DP_CFG_STATE_GET(p_plat_ctx))
	{
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		return 0;
	}

	/* setup and write until required config state */
	e_cfg_state_new = (e_cfg_state > DSL_DP_CFG_STATE_LAST_ACT) ?
		DSL_DP_CFG_STATE_LAST_ACT : e_cfg_state;

	for (e_curr = DSL_DP_CFG_STATE_GET(p_plat_ctx); e_curr > e_cfg_state_new; e_curr--)
	{
		if ((retval = cfg_state_set_shutdown(p_plat_ctx, e_curr)) != 0)
			{break;}
	}
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
}

int drv_dsl_dp_cfg_shutdown_all_devs(void)
{
	int retval = 0, tmp;
	unsigned int dev_num;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	for (dev_num = 0; dev_num < DRV_DSL_DP_MAX_DEVS; dev_num++)
	{
		if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
			{continue;}
		DSL_DP_CTX_LOCK_GET(p_plat_ctx);
		if (DSL_DP_CFG_STATE_GET(p_plat_ctx) == e_cfg_state_init)
		{
			DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
			continue;
		}
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

		if ((tmp = drv_dsl_dp_cfg_shutdown(
				dev_num, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx), e_cfg_state_init)) != 0)
			{pr_err("DSL_DP(%s) - datapath shutdown failed\n", __func__);}
		retval = retval ? retval : tmp;
	}

	return retval;
}

/* Datapath - startup
   Startup until the given config state
*/
int drv_dsl_dp_cfg_tc_up(
	unsigned int dev_num,
	unsigned int pcie_if_num,
	enum dsl_dp_cfg_state_e e_cfg_state_tc,
	enum dsl_dp_tc_mode_e e_tc_mode)
{
	int retval = 0;
	enum dsl_dp_cfg_state_e e_curr, e_cfg_state_tc_new;
	struct dsl_dp_plat_ctx_s *p_plat_ctx;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (!DSL_DP_TC_MODE_ISVALID(e_tc_mode))
	{
		pr_err("DSL_DP(%s) - invalid TC Mode (e_tc_mode=%d)\n",
			__func__, e_tc_mode);
		return -1;
	}
	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
	{
		pr_err("DSL_DP(%s) - invalid pcie_if_num=%d (max pcie if=%d)\n",
			__func__, dev_num, DRV_DSL_DP_MAX_PCI_IF);
		return -1;
	}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
	{
		pr_err("DSL_DP(%s) - invalid PCIe IF Data (pcie_if_num=%d)\n",
			__func__, dev_num);
		return -1;
	}
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("DSL_DP(%s) - invalid dev_num=%d (max devs=%d)\n",
			__func__, dev_num, DRV_DSL_DP_MAX_DEVS);
		return -1;
	}

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);

	/* the TC config state cannot be higher like the main state */
	e_cfg_state_tc_new = (e_cfg_state_tc > DSL_DP_CFG_STATE_GET(p_plat_ctx)) ?
		DSL_DP_CFG_STATE_GET(p_plat_ctx) : e_cfg_state_tc;

	if (DSL_DP_CFG_STATE_TC_GET(p_plat_ctx) == e_cfg_state_init)
	{
		if ((retval = cfg_state_set_startup_tc__init(p_plat_ctx, e_tc_mode)) != 0)
		{
			DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
			pr_err("DSL_DP(%s) - setup TC mode (%d) failed\n", __func__, e_tc_mode);
			return -1;
		}
	}
	else
	{
		if (!DSL_DP_DEV_TC_MODE_ISVALID(p_plat_ctx))
		{
			DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
			pr_err("DSL_DP(%s) - missing TC mode\n", __func__);
			return -1;
		}
	}

	/* mode switch + configure up until the current main state */
	for (e_curr = DSL_DP_CFG_STATE_TC_GET(p_plat_ctx) + 1;
	     e_curr <= e_cfg_state_tc_new; e_curr++)
	{
		if ((retval = cfg_state_startup_tc_mode(p_plat_ctx, e_curr, e_tc_mode)) != 0)
			{break;}
	}

	if (retval)
	{
		pr_err("DSL_DP(%s) - startup TC mode (%d) failed "
			"(cfg_state=%d, cfg_state_tc=%d --> e_cfg_state_tc_new=%d\n",
			__func__, e_tc_mode, DSL_DP_CFG_STATE_GET(p_plat_ctx),
			DSL_DP_CFG_STATE_TC_GET(p_plat_ctx), e_cfg_state_tc);
	}

	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
}

int drv_dsl_dp_cfg_tc_down(
	unsigned int dev_num,
	unsigned int pcie_if_num,
	enum dsl_dp_cfg_state_e e_cfg_state_tc)
{
	int retval = 0;
	enum dsl_dp_cfg_state_e e_curr;
	struct dsl_dp_plat_ctx_s *p_plat_ctx;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
	{
		pr_err("DSL_DP(%s) - invalid pcie_if_num=%d (max pcie if=%d)\n",
			__func__, dev_num, DRV_DSL_DP_MAX_PCI_IF);
		return -1;
	}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
	{
		pr_err("DSL_DP(%s) - invalid PCIe IF Data (pcie_if_num=%d)\n",
			__func__, dev_num);
		return -1;
	}
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("DSL_DP(%s) - invalid dev_num=%d (max devs=%d)\n",
			__func__, dev_num, DRV_DSL_DP_MAX_DEVS);
		return -1;
	}

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	if (DSL_DP_CFG_STATE_TC_GET(p_plat_ctx) <= e_cfg_state_tc)
	{
		DSL_DP_TRACE_MISC(("DSL_DP(%s) - shutdown TC mode skipped "
			"(cfg_state=%d, cfg_state_tc=%d --> e_cfg_state_tc_new=%d)\n",
			__func__, DSL_DP_CFG_STATE_GET(p_plat_ctx),
			DSL_DP_CFG_STATE_TC_GET(p_plat_ctx), e_cfg_state_tc));
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		return 0;
	}

	for (e_curr = DSL_DP_CFG_STATE_TC_GET(p_plat_ctx);
	     e_curr > e_cfg_state_tc; e_curr--)
	{
		if ((retval = cfg_state_shutdown_tc_mode(p_plat_ctx, e_curr)) != 0)
			{break;}
	}

	if (retval)
	{
		pr_err("DSL_DP(%s) - shutdown TC mode failed "
			"(cfg_state=%d, cfg_state_tc=%d --> e_cfg_state_tc_new=%d\n",
			__func__, DSL_DP_CFG_STATE_GET(p_plat_ctx),
			DSL_DP_CFG_STATE_TC_GET(p_plat_ctx), e_cfg_state_tc);
	}
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
}

/* Datapath - TC mode switch
   - step down the TC config (currently: init state)
   - change TC mode
   - step up teh TC config until the current config main state
*/
int drv_dsl_dp_cfg_tc_switch(
	unsigned int dev_num,
	unsigned int pcie_if_num,
	enum dsl_dp_tc_mode_e e_tc_mode)
{
	int retval = 0;
	struct dsl_dp_plat_ctx_s *p_plat_ctx;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (!DSL_DP_TC_MODE_ISVALID(e_tc_mode))
	{
		pr_err("DSL_DP(%s) - invalid TC Mode (e_tc_mode=%d)\n",
			__func__, e_tc_mode);
		return -1;
	}
	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
	{
		pr_err("DSL_DP(%s) - invalid pcie_if_num=%d (max pcie if=%d)\n",
			__func__, dev_num, DRV_DSL_DP_MAX_PCI_IF);
		return -1;
	}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
	{
		pr_err("DSL_DP(%s) - invalid PCIe IF Data (pcie_if_num=%d)\n",
			__func__, dev_num);
		return -1;
	}
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("DSL_DP(%s) - invalid dev_num=%d (max devs=%d)\n",
			__func__, dev_num, DRV_DSL_DP_MAX_DEVS);
		return -1;
	}

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	if (e_tc_mode == DSL_DP_DEV_TC_MODE_GET(p_plat_ctx))
	{
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		return 0;
	}

	if ((retval = cfg_state_switch_tc_mode(p_plat_ctx, e_tc_mode)) != 0)
	{
		pr_err("DSL_DP(%s) - TC Mode Switch failed, "
			"cfg_state=%d, cfg_state_tc=%d, tc_mode=%d (curr), tc_mode=%d (new)\n",
			__func__, DSL_DP_CFG_STATE_GET(p_plat_ctx),
			DSL_DP_CFG_STATE_TC_GET(p_plat_ctx),
			DSL_DP_DEV_TC_MODE_GET(p_plat_ctx), e_tc_mode);
	}
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
}

int drv_dsl_dp_device_magic_get(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	unsigned int *p_magic)
{
	int retval;
	DSL_DP_FCT_TRACE;

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	retval = dsl_dp_aca_device_magic_get(
		p_plat_ctx, DSL_DP_EP_ID_GET(p_plat_ctx),
		DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx), p_magic);
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
}

int drv_dsl_dp_device_hd_cnt_get(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int n_cnt,
	unsigned int *p_cnt)
{
	int retval;

	DSL_DP_FCT_TRACE;

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	retval = dsl_dp_aca_device_hd_cnt_get(
		p_plat_ctx, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx),
		n_cnt, p_cnt);
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
}

int drv_dsl_dp_device_act_cnt_get(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int n_cnt,
	unsigned int *p_cnt)
{
	int retval;

	DSL_DP_FCT_TRACE;

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	retval = dsl_dp_aca_device_act_cnt_get(
		p_plat_ctx, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx),
		n_cnt, p_cnt);
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
}


/* Shutdown traffic

   # stop ACA HW in upstream:
   - TxIn.Halt = 1
   -> ACA stops putting descriptor to PD list
   -> upstream traffic is stopped UMT messages will continue to get generated
      from the host. The HD accumulator will increment, but HD->PD conversion
      will stop . This means that Tx traffic does no more flow.
   Note:
   UMT message will queue up in GRX and hence this queue might overflow and
   packets are discarded, However, but this should not be an issue.

   - sets SIFS_DESC_CLASS.DISC_DISCARD bit to enable release of TX descriptors
     without reading payload from Host memory  The above two steps will return
     all fetched descriptors to the host.
   Note:
   TxOut need not be halted. ACA counters can be checked to ensure all the
   fetched descriptors are returned to GRX: TxIn - TxOut == 0

  # stop IPTC System-IF HW in downstream:
  - Set Abort bit in system-IF: DMA1SL_P0_CTRL1

  - Wait until all descriptors are returned to VRX618 from the host. ACA
    counters can be checked to ensure if all packets are written to host memory
    and descriptors returned back to VRX618: RxIn - RxOut == 0
  - No need to Halt RXOut and RxIn

  # Check for lost descriptors that have not been returned to GRX:
  - Genrisc FW saves continuously the current amount of descriptors used by VRX618
    in a general purpose register The memory location is described in chapter
    LineDeactivate / OLE.
  - PMI driver checks this register -> should go down to zero within time-out
  - Time-out & threshold: If after expiry of a time-out the amount of lost
    descriptors exceeds the threshold then PMI / DSL API issue a full system re-boot
    (reasonable time-out and threshold are TBD)

*/
int drv_dsl_dp_device_traffic_ctrl(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int op_mask,
	const unsigned int tout_ms,
	const unsigned int n_lost_cnt,
	unsigned int *p_lost_cnt)
{
	int retval = 0, rettmp;
	unsigned int lost_cnt_tx = 0, lost_cnt_rx = 0;

	if (op_mask & DSL_GFAST_DP_OP_TRAFFIC_CNTRL_TX_SDOWN)
	{
		rettmp = dsl_dp_aca_op_cntrl_stop_hw_us(
			p_plat_ctx, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx),
			tout_ms, &lost_cnt_tx);
		retval = retval ? retval : rettmp;
	}
	if (op_mask & DSL_GFAST_DP_OP_TRAFFIC_CNTRL_RX_SDOWN)
	{
		rettmp = dsl_dp_aca_op_cntrl_stop_hw_ds(
			p_plat_ctx, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx),
			tout_ms, &lost_cnt_rx);
		retval = retval ? retval : rettmp;
	}
	if (op_mask & DSL_GFAST_DP_OP_TRAFFIC_CNTRL_LOST_BUF)
	{
		unsigned int dev_counter[DSL_DP_ACA_NUM_HD_CNT] = {0, 0, 0, 0};

		if ((rettmp = dsl_dp_aca_device_hd_cnt_get(
			p_plat_ctx, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx),
			DSL_DP_ACA_NUM_HD_CNT, dev_counter)) == 0)
		{
			lost_cnt_tx = dev_counter[DSL_DP_ACA_HD_TXIN_CNT_IDX] -
					dev_counter[DSL_DP_ACA_HD_TXOUT_CNT_IDX];
			lost_cnt_rx = dev_counter[DSL_DP_ACA_HD_RXIN_CNT_IDX] -
					dev_counter[DSL_DP_ACA_HD_RXOUT_CNT_IDX];
			if (lost_cnt_tx || lost_cnt_rx)
			{
				pr_err("DSL_DP(%s): buffer pending (lost_cnt_tx=%d != lost_cnt_rx=%d)\n",
					__func__, lost_cnt_tx, lost_cnt_rx);
			}
		}
		else
		{
			lost_cnt_tx = 0xFFFFFFFF;
			lost_cnt_rx = 0xFFFFFFFF;
		}
		retval = retval ? retval : rettmp;
	}
	if (op_mask & DSL_GFAST_DP_OP_TRAFFIC_CNTRL_ACA_FW_STOP)
	{
		unsigned int target_mask = ACA_DIR_MASK_ALL_EN;

		/* Stop ACA FW TXIN/TXOUT/RXIN/RXOUT */
		rettmp = dsl_dp_aca_device_stop(
			p_plat_ctx, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx), 0, &target_mask);
		retval = retval ? retval : rettmp;
	}

	p_lost_cnt[DSL_DP_ACA_LOST_TX_CNT_IDX] = lost_cnt_tx;
	p_lost_cnt[DSL_DP_ACA_LOST_RX_CNT_IDX] = lost_cnt_rx;

	return retval;
}

int drv_dsl_dp_aca_device_start(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int task_mask)
{
	int retval = 0;

	DSL_DP_FCT_TRACE;

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	if ((retval = dsl_dp_aca_device_start(
		p_plat_ctx, DSL_DP_EP_ID_GET(p_plat_ctx), DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx),
		1, task_mask)) != 0)
	{
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		pr_err("DSL_DP(%s) - dsl_dp_aca_device_start failed\n", __func__);
		return retval;
	}
	DSL_DP_GLOBAL_CFG_ACA_START_SEL = task_mask;
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
}

int drv_dsl_dp_aca_device_stop(
	dsl_dp_plat_ctx_t *p_plat_ctx)
{
	int retval = 0;
	unsigned int task_mask = ACA_DIR_MASK_ALL_EN;

	DSL_DP_FCT_TRACE;

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	if ((retval = dsl_dp_aca_device_stop(
		p_plat_ctx, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx), 0, &task_mask)) != 0)
	{
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		pr_err("DSL_DP(%s) - dsl_dp_aca_device_stop failed\n", __func__);
		return retval;
	}
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
}

int drv_dsl_dp_aca_device_start_stop_stat_get(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	unsigned int *p_task_mask)
{
	int retval = 0;

	DSL_DP_FCT_TRACE;

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	if ((retval = dsl_dp_aca_device_start_stop_stat_get(
		p_plat_ctx, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx), p_task_mask)) != 0)
	{
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		pr_err("DSL_DP(%s) - dsl_dp_aca_device_start_stop_stat_get failed\n", __func__);
		return retval;
	}
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
}

/* DSL Datapath driver - showtime enter/exit */
int drv_dsl_dp_line_cfg_showtime_set(
	unsigned int dev_num,
	const unsigned int line_num,
	const unsigned int b_showtime)
{
	int retval = 0;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	DSL_DP_FCT_TRACE;

	if (DSL_DP_LINE_NUM_CHECK(line_num) != line_num)
	{
		pr_err("DSL_DP(%s) - invalid line num = %u\n",
			__func__, line_num);
		return -EINVAL;
	}
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("DSL_DP(%s) - missing device (dev_num=%d)\n",
			__func__, dev_num);
		return -EINVAL;
	}

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	if (DSL_DP_CFG_STATE_GET(p_plat_ctx) != e_cfg_state_dev_run)
	{
		pr_err("DSL_DP(%s) - invalid state = %d\n",
			__func__, DSL_DP_CFG_STATE_GET(p_plat_ctx));
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		return -1;
	}

	switch (b_showtime)
	{
	case DSL_DP_LINE_CFG_SHOWTIME_EXIT:
		if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) == e_tc_mode_atm)
		{
			retval = dsl_dp_line_cfg_showtime_exit__atm(
				p_plat_ctx, line_num, DSL_DP_DEF_ATM_PORT);
		}
		else
		{
			retval = dp_line_cfg_showtime_exit__ptm(
				p_plat_ctx, p_plat_ctx->sub_if.p_dp_net_dev, line_num);
		}
		break;
	case DSL_DP_LINE_CFG_SHOWTIME_ENTER:
		if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) == e_tc_mode_atm)
		{
			retval = dsl_dp_line_cfg_showtime_enter__atm(
				p_plat_ctx, line_num, DSL_DP_DEF_ATM_PORT, DSL_DP_DEF_ATM_TX_RATE);
		}
		else
		{
			retval = dp_line_cfg_showtime_enter__ptm(
				p_plat_ctx, p_plat_ctx->sub_if.p_dp_net_dev, line_num);
		}
		break;
	default:
		pr_err("DSL_DP(%s) - invalid showtime cmd = %d\n",
			__func__, b_showtime);
		retval = -1;
	}
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
}

int drv_dsl_dp_line_cfg_showtime_get(
	unsigned int dev_num,
	const unsigned int n_lines,
	unsigned int *p_b_showtime)
{
	unsigned int i;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	DSL_DP_FCT_TRACE;

	if (n_lines > DSL_DP_MAX_LINES)
	{
		pr_err("DSL_DP(%s) - invalid num of lines = %d\n",
			__func__, n_lines);
		return -EINVAL;
	}
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("DSL_DP(%s) - missing device (dev_num=%d)\n",
			__func__, dev_num);
		return -EINVAL;
	}

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	if (DSL_DP_CFG_STATE_GET(p_plat_ctx) != e_cfg_state_dev_run)
	{
		pr_err("DSL_DP(%s) - invalid state = %d\n",
			__func__, DSL_DP_CFG_STATE_GET(p_plat_ctx));
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		return -1;
	}

	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) == e_tc_mode_atm)
	{
#		if (DRV_DSL_DP_SUPPORT_ATM == 1)
		if (!p_plat_ctx->atm_ctx.atm_port[DSL_DP_DEF_ATM_PORT].p_atm_dev)
		{
			DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
			pr_err("DSL_DP(%s) - missing atm device\n", __func__);
			return -ENODEV;
		}
#		else
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		pr_err("DSL_DP(%s) - ATM not built-in\n", __func__);
		return -1;
#		endif
	}
	else
	{
		if (!p_plat_ctx->sub_if.p_dp_net_dev)
		{
			DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
			pr_err("DSL_DP(%s) - missing net device\n", __func__);
			return -ENODEV;
		}
	}

	for (i = 0; i < n_lines; i++)
	{
		p_b_showtime[i] = p_plat_ctx->line_info[i].line_state;
	}
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return 0;
}

int drv_dsl_dp_net_dev_prio_get(
	unsigned int dev_num,
	const unsigned int n_queues,
	unsigned int *p_queue_map)
{
	int retval;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	/* ToDo - lock */
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
		{return -EINVAL;}

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	if (!DSL_DP_DEV_TC_MODE_ISVALID(p_plat_ctx))
	{
		pr_err("DSL_DP(%s) - invalid TC Mode (e_tc_mode=%d)\n",
			__func__, DSL_DP_DEV_TC_MODE_GET(p_plat_ctx));
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		return -1;
	}

	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) == e_tc_mode_atm)
		{retval = dsl_dp_net_dev_atm_prio_get(p_plat_ctx, n_queues, p_queue_map);}
	else
		{retval = dp_net_dev_ptm_prio_get(p_plat_ctx, n_queues, p_queue_map);}
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
}

int drv_dsl_dp_net_dev_prio_set(
	unsigned int dev_num,
	const unsigned int n_queues,
	const unsigned int *p_queue_map)
{
	int retval;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	/* ToDo - lock */
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
		{return -EINVAL;}

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	if (!DSL_DP_DEV_TC_MODE_ISVALID(p_plat_ctx))
	{
		pr_err("DSL_DP(%s) - invalid TC Mode (e_tc_mode=%d)\n",
			__func__, DSL_DP_DEV_TC_MODE_GET(p_plat_ctx));
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		return -1;
	}

	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) == e_tc_mode_atm)
		{retval = -1;}
	else
		{retval = dp_net_dev_ptm_prio_set(p_plat_ctx, n_queues, p_queue_map);}
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
}

int drv_dsl_dp_net_dev_prio_test_get(
	unsigned int dev_num)
{
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	DSL_DP_FCT_TRACE;

	/* ToDo - lock */
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
		{return -EINVAL;}

	if (!DSL_DP_DEV_TC_MODE_ISVALID(p_plat_ctx))
	{
		pr_err("DSL_DP(%s) - invalid TC Mode (e_tc_mode=%d)\n",
			__func__, DSL_DP_DEV_TC_MODE_GET(p_plat_ctx));
		return -1;
	}
	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) == e_tc_mode_atm)
		{return -1;}
	else
		{return dp_net_dev_ptm_prio_test_get(p_plat_ctx);}
}

int drv_dsl_dp_net_dev_prio_test_set(
	unsigned int dev_num,
	const int prio_test)
{
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	DSL_DP_FCT_TRACE;

	if ((prio_test < 0) || (prio_test >= DSL_DP_PTM_PRIO_Q_NUM))
		{return -EINVAL;}

	/* ToDo - lock */
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
		{return -EINVAL;}

	if (!DSL_DP_DEV_TC_MODE_ISVALID(p_plat_ctx))
	{
		pr_err("DSL_DP(%s) - invalid TC Mode (e_tc_mode=%d)\n",
			__func__, DSL_DP_DEV_TC_MODE_GET(p_plat_ctx));
		return -1;
	}
	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) == e_tc_mode_atm)
		{return -1;}
	else
		{return dp_net_dev_pmt_prio_test_set(p_plat_ctx, prio_test);}
}

int drv_dsl_dp_net_dev_prio_stat_get(
	unsigned int dev_num,
	const unsigned int n_queues,
	unsigned int *p_prio_q_map_stat)
{

	unsigned int i;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	DSL_DP_FCT_TRACE;

	if (n_queues > DSL_DP_PTM_PRIO_Q_NUM)
	{
		pr_err("DSL_DP(%s) - invalid num of queues = %d\n",
			__func__, n_queues);
		return -EINVAL;
	}

	/* ToDo - lock */
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
		{return -EINVAL;}

	if (!p_plat_ctx->sub_if.p_dp_net_dev)
	{
		pr_err("DSL_DP(%s) - missing net device\n", __func__);
		return -ENODEV;
	}

	for (i = 0; i < n_queues; i++)
		{p_prio_q_map_stat[i] = p_plat_ctx->sub_if.p_dp_net_dev->prio_q_map_stat[i];}

	return 0;

}



/* HW send routine */
int drv_dsl_dp_dplib_send(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct net_device *p_net_dev,
	struct sk_buff *p_skb,
	int qid,
	enum dsl_dp_pkt_type_e e_pkt_type)
{
	return dplib_send(
		p_plat_ctx, p_net_dev, p_skb, qid, e_pkt_type);
}

/* Datapath callback function - datapath driver config state set/get */
int drv_dsl_dp_shared_cfg_state(
	int pcie_if_num,
	unsigned int lock_cntrl,
	int b_set,
	enum dsl_dp_cfg_state_e *p_cfg_state,
	enum dsl_dp_tc_mode_e *p_tc_mode)
{
	int retval = 0;
	unsigned int dev_num;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num);

	DSL_DP_FCT_TRACE;

	if (!p_if_data || !p_cfg_state || !p_tc_mode)
	{
		pr_err("DSL DP CP: cfg state - invalid args (pcie_if_num=%d, p_cfg_state=%d, p_tc_mode=%d)\n",
			pcie_if_num,
			(p_cfg_state ? (int)*p_cfg_state : -1),
			(p_tc_mode ? (int)*p_tc_mode : -1));
		return -1;
	}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
	{
		pr_err("DSL DP CP: cfg state - invalid PCIe Setup (pcie_if_num=%d)\n",
			pcie_if_num);
		return -1;
	}
	if ((dev_num = pcie_if_2_dev_num(pcie_if_num)) >= DRV_DSL_DP_MAX_DEVS)
	{
		pr_err("DSL DP CP: cfg state - dev not found (pcie_if_num=%d)\n",
			pcie_if_num);
		return -1;
	}
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("DSL DP CP: cfg state - dev not found (pcie_if_num=%d, dev_num=%d)\n",
			pcie_if_num, dev_num);
		return -1;
	}

	if (b_set == 1)
	{
		DSL_DP_CTX_LOCK_GET(p_plat_ctx);
		if (*p_cfg_state >= DSL_DP_CFG_STATE_GET(p_plat_ctx))
		{
			DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
			if ((retval = drv_dsl_dp_cfg_startup(
				dev_num, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx),
				*p_cfg_state, *p_tc_mode)) != 0)
			{
				pr_err("DSL DP CP: cfg state - "
					"set up failed (%d --> %d, pcie_if_num=%d, dev_num=%d, tc_mode=%d)\n",
					DSL_DP_CFG_STATE_GET(p_plat_ctx), *p_cfg_state,
					pcie_if_num, dev_num,  *p_tc_mode);
				return retval;
			}
		}
		else
		{
			DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
			if ((retval = drv_dsl_dp_cfg_shutdown(
				dev_num, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx),
				*p_cfg_state)) != 0)
			{
				pr_err("DSL DP CP: cfg state - "
					"set down failed (%d --> %d, pcie_if_num=%d, dev_num=%d)\n",
					DSL_DP_CFG_STATE_GET(p_plat_ctx), *p_cfg_state,
					pcie_if_num, dev_num);
				return retval;
			}
		}
	}
	else
	{
		DSL_DP_CTX_LOCK_GET(p_plat_ctx);
		*p_cfg_state = DSL_DP_CFG_STATE_GET(p_plat_ctx);
		*p_tc_mode = DSL_DP_DEV_TC_MODE_GET(p_plat_ctx);
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
	}

	return 0;
}


/* Datapath callback function - line showtime configuration get/set
*/
int drv_dsl_dp_shared_line_showtime_cfg(
	int pcie_if_num, int line_num,
	unsigned int lock_cntrl, int b_set, unsigned int *p_showtime)
{
	int retval = 0;
	unsigned int dev_num, b_showtime[DSL_DP_MAX_LINES];
	struct dsl_dp_pcie_ep_if_data_s *p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num);


	DSL_DP_FCT_TRACE;

	if (!p_if_data || !p_showtime)
	{
		pr_err("DSL DP CP: showtime cfg - invalid args (pcie_if_num=%d, p_showtime=%d)\n",
			pcie_if_num, (p_showtime ? *p_showtime : -1));
		return -1;
	}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
	{
		pr_err("DSL DP CP: showtime cfg - invalid PCIe Setup (pcie_if_num=%d)\n",
			pcie_if_num);
		return -1;
	}
	if (DSL_DP_LINE_NUM_CHECK(line_num) != line_num)
	{
		pr_err("DSL DP CP: showtime cfg - invalid line num (pcie_if_num=%d, line_num=%d)\n",
			pcie_if_num, line_num);
		return -1;
	}
	if ((dev_num = pcie_if_2_dev_num(pcie_if_num)) >= DRV_DSL_DP_MAX_DEVS)
	{
		pr_err("DSL DP CP: showtime cfg - dev not found (pcie_if_num=%d)\n",
			pcie_if_num);
		return -1;
	}

	if (b_set == 1)
	{
		if ((retval = drv_dsl_dp_line_cfg_showtime_set(
				dev_num, line_num, *p_showtime)) != 0)
		{
			pr_err("DSL DP CP: showtime cfg - status set failed (pcie_if_num=%d, line_num=%d)\n",
				pcie_if_num, line_num);
			return retval;
		}
	}
	else
	{
		if ((retval = drv_dsl_dp_line_cfg_showtime_get(
				dev_num, DSL_DP_MAX_LINES, b_showtime)) != 0)
		{
			pr_err("DSL DP CP: showtime cfg - status get failed (pcie_if_num=%d, line_num=%d)\n",
				pcie_if_num, line_num);
			return retval;
		}
		*p_showtime = b_showtime[line_num];
	}

	return 0;
}

int drv_dsl_dp_shared_hd_cnt_get(
	int pcie_if_num,
	const unsigned int n_cnt, unsigned int *p_cnt)
{
	unsigned int dev_num;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	DSL_DP_FCT_TRACE;

	if ((dev_num = pcie_if_2_dev_num(pcie_if_num)) >= DRV_DSL_DP_MAX_DEVS)
	{
		pr_err("DSL DP CP: HD cnt get - dev not found (pcie_if_num=%d)\n",
			pcie_if_num);
		return -EINVAL;
	}
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("DSL DP CP: HD cnt get - missing device (pcie_if_num=%d, dev_num=%d)\n",
			pcie_if_num, dev_num);
		return -EINVAL;
	}
	if (DSL_DP_CFG_STATE_GET(p_plat_ctx) < e_cfg_state_write)
	{
		pr_err("DSL DP CP: HD cnt get - invalid state (pcie_if_num=%d, dev_num=%d, cfg_state=%d)\n",
			pcie_if_num, dev_num, DSL_DP_CFG_STATE_GET(p_plat_ctx));
		return -ENODEV;
	}

	return drv_dsl_dp_device_hd_cnt_get(p_plat_ctx, n_cnt, p_cnt);
}

int drv_dsl_dp_shared_act_cnt_get(
	int pcie_if_num,
	const unsigned int n_cnt, unsigned int *p_cnt)
{
	unsigned int dev_num;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	DSL_DP_FCT_TRACE;

	if ((dev_num = pcie_if_2_dev_num(pcie_if_num)) >= DRV_DSL_DP_MAX_DEVS)
	{
		pr_err("DSL DP CP: ACT cnt get - dev not found (pcie_if_num=%d)\n",
			pcie_if_num);
		return -EINVAL;
	}
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("DSL DP CP: ACT cnt get - missing device (pcie_if_num=%d, dev_num=%d)\n",
			pcie_if_num, dev_num);
		return -EINVAL;
	}
	if (DSL_DP_CFG_STATE_GET(p_plat_ctx) < e_cfg_state_write)
	{
		pr_err("DSL DP CP: ACT cnt get - invalid state (pcie_if_num=%d, dev_num=%d, cfg_state=%d)\n",
			pcie_if_num, dev_num, DSL_DP_CFG_STATE_GET(p_plat_ctx));
		return -ENODEV;
	}

	return drv_dsl_dp_device_act_cnt_get(p_plat_ctx, n_cnt, p_cnt);
}

int drv_dsl_dp_shared_traffic_cntrl(
	int pcie_if_num,
	const unsigned int op_mask,
	const unsigned int tout_ms,
	const unsigned int n_lost_cnt, unsigned int *p_lost_cnt)
{
	int retval;
	unsigned int dev_num;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	DSL_DP_FCT_TRACE;

	if ((dev_num = pcie_if_2_dev_num(pcie_if_num)) >= DRV_DSL_DP_MAX_DEVS)
	{
		pr_err("DSL DP CP: traffic shutdown - dev not found (pcie_if_num=%d)\n",
			pcie_if_num);
		return -EINVAL;
	}
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("DSL DP CP: traffic shutdown - missing device (pcie_if_num=%d, dev_num=%d)\n",
			pcie_if_num, dev_num);
		return -EINVAL;
	}

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	retval = drv_dsl_dp_device_traffic_ctrl(p_plat_ctx,
		op_mask, tout_ms, n_lost_cnt, p_lost_cnt);
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
}


/* Datapath callback function - datapath driver TC config state set/get */
int drv_dsl_dp_shared_tc_cfg_state(
	int pcie_if_num,
	unsigned int lock_cntrl,
	int b_set,
	enum dsl_dp_cfg_state_e *p_tc_cfg_state,
	enum dsl_dp_tc_mode_e *p_tc_mode)
{
	int retval = 0;
	unsigned int dev_num;
	enum dsl_dp_cfg_state_e e_tc_cfg_state;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num);

	DSL_DP_FCT_TRACE;

	if (!p_if_data || !p_tc_cfg_state || !p_tc_mode)
	{
		pr_err("DSL DP CP: TC cfg state - invalid args (pcie_if_num=%d, p_cfg_state=%d, p_tc_mode=%d)\n",
			pcie_if_num,
			(p_tc_cfg_state ? (int)*p_tc_cfg_state : -1),
			(p_tc_mode ? (int)*p_tc_mode : -1));
		return -1;
	}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
	{
		pr_err("DSL DP CP: TC cfg state - invalid PCIe Setup (pcie_if_num=%d)\n",
			pcie_if_num);
		return -1;
	}
	if ((dev_num = pcie_if_2_dev_num(pcie_if_num)) >= DRV_DSL_DP_MAX_DEVS)
	{
		pr_err("DSL DP CP: TC cfg state - dev not found (pcie_if_num=%d)\n",
			pcie_if_num);
		return -1;
	}
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("DSL DP CP: TC cfg state - dev not found (pcie_if_num=%d, dev_num=%d)\n",
			pcie_if_num, dev_num);
		return -1;
	}

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	e_tc_cfg_state = DSL_DP_CFG_STATE_TC_GET(p_plat_ctx);
	if (b_set == 1)
	{
		if (*p_tc_cfg_state >= DSL_DP_CFG_STATE_TC_GET(p_plat_ctx))
		{
			DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
			if ((retval = drv_dsl_dp_cfg_tc_up(
				dev_num, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx),
				*p_tc_cfg_state, *p_tc_mode)) != 0)
			{
				pr_err("DSL DP CP: TC cfg state - set up failed "
					"(%d --> %d, pcie_if_num=%d, dev_num=%d, tc_mode=%d)\n",
					e_tc_cfg_state, *p_tc_cfg_state,
					pcie_if_num, dev_num,  *p_tc_mode);
				return retval;
			}
		}
		else
		{
			DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
			if ((retval = drv_dsl_dp_cfg_tc_down(
				dev_num, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx),
				*p_tc_cfg_state)) != 0)
			{
				pr_err("DSL DP CP: TC cfg state - set down failed "
					"(%d --> %d, pcie_if_num=%d, dev_num=%d)\n",
					e_tc_cfg_state, *p_tc_cfg_state,
					pcie_if_num, dev_num);
				return retval;
			}
		}
	}
	else
	{
		*p_tc_cfg_state = e_tc_cfg_state;
		*p_tc_mode = DSL_DP_DEV_TC_MODE_GET(p_plat_ctx);
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
	}

	return 0;
}


/* Datapath callback function - datapath driver TC mode switch */
int drv_dsl_dp_shared_tc_mode_switch(
	int pcie_if_num,
	unsigned int lock_cntrl,
	enum dsl_dp_cfg_state_e *p_tc_cfg_state,
	enum dsl_dp_tc_mode_e *p_tc_mode)
{
	int retval = 0;
	unsigned int dev_num;
	enum dsl_dp_cfg_state_e e_tc_cfg_state;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num);

	DSL_DP_FCT_TRACE;

	if (!p_if_data || !p_tc_mode)
	{
		pr_err("DSL DP CP: TC Mode Switch - invalid args (pcie_if_num=%d, p_tc_mode=%d)\n",
			pcie_if_num, (p_tc_mode ? (int)*p_tc_mode : -1));
		return -1;
	}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
	{
		pr_err("DSL DP CP: TC Mode Switch - invalid PCIe Setup (pcie_if_num=%d)\n",
			pcie_if_num);
		return -1;
	}
	if ((dev_num = pcie_if_2_dev_num(pcie_if_num)) >= DRV_DSL_DP_MAX_DEVS)
	{
		pr_err("DSL DP CP: TC Mode Switch - dev not found (pcie_if_num=%d)\n",
			pcie_if_num);
		return -1;
	}
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("DSL DP CP: TC Mode Switch - dev not found (pcie_if_num=%d, dev_num=%d)\n",
			pcie_if_num, dev_num);
		return -1;
	}

	e_tc_cfg_state = DSL_DP_CFG_STATE_TC_GET(p_plat_ctx);
	if ((retval = drv_dsl_dp_cfg_tc_switch(
		dev_num, pcie_if_num, *p_tc_mode)) != 0)
	{
		pr_err("DSL DP CP: TC Mode Switch - failed"
			"(pcie_if_num=%d, dev_num=%d, tc_mode=%d, tc_cfg = %d --> %d)\n",
			pcie_if_num, dev_num, *p_tc_mode,
			e_tc_cfg_state, DSL_DP_CFG_STATE_TC_GET(p_plat_ctx));
	}

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	*p_tc_mode = DSL_DP_DEV_TC_MODE_GET(p_plat_ctx);
	if (p_tc_cfg_state)
		{*p_tc_cfg_state = DSL_DP_CFG_STATE_TC_GET(p_plat_ctx);}
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
}

/* Datapath callback function - datapath driver FCS mode switch */
int drv_dsl_dp_shared_fcs_set(
	int pcie_if_num,
	int lock_cntrl,
	enum dsl_dp_cfg_dir_e *p_dir,
	enum dsl_dp_fcs_mode_e *p_fcs_mode)
{
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	unsigned int dev_num;
	int retval = 0;

	DSL_DP_FCT_TRACE;

	if ((dev_num = pcie_if_2_dev_num(pcie_if_num)) >= DRV_DSL_DP_MAX_DEVS)
	{
		pr_err("DSL DP CP: FCS Mode Switch - dev not found (pcie_if_num=%d)\n",
			pcie_if_num);
		return -1;
	}
	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("DSL DP CP: FCS Mode Switch - dev not found (pcie_if_num=%d, dev_num=%d)\n",
			pcie_if_num, dev_num);
		return -1;
	}
	if (!DSL_DP_DEV_FCS_MODE_ISVALID(*p_fcs_mode))
	{
		pr_err("DSL_DP(%s) - invalid FCS Mode (p_fcs_mode=%d)\n",
			__func__, *p_fcs_mode);
		return -1;
	}

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);

	DSL_DP_GLOBAL_CFG_FCS_SWITCH = *p_fcs_mode;

	/* the FCS is added in software, so this is possible in any state */
	DSL_DP_DEV_FCS_MODE_SET(p_plat_ctx, *p_fcs_mode);
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
}

struct net_device* drv_dsl_dp_drr_netdevice_get(
	unsigned int dev_num)
{
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct net_device *p_net_dev = NULL;

	DSL_DP_FCT_TRACE;

	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("DSL_DP(%s) - missing device (dev_num=%d)\n",
			__func__, dev_num);
		return NULL;
	}

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	if (DSL_DP_CFG_STATE_GET(p_plat_ctx) != e_cfg_state_dev_run)
	{
		pr_err("DSL_DP(%s) - invalid state = %d\n",
			__func__, DSL_DP_CFG_STATE_GET(p_plat_ctx));
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		return NULL;
	}

	if (!p_plat_ctx->sub_if.p_dp_net_dev)
	{
		pr_err("DSL_DP(%s) - missing p_dp_net_dev (dev_num=%d)\n",
			__func__, dev_num);
	}
	else
	{
		p_net_dev =  p_plat_ctx->sub_if.p_dp_net_dev->p_net_dev;
	}
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return p_net_dev;
}



int drv_dsl_pmi_op_inst_open(int line_num)
{
#if defined(DSL_GFAST_PMI_OP_DEV_OPEN)
	int retval = 0;
	unsigned int pcie_if_num = 0;
	struct dsl_gfast_pmi_op_hdr_s pmi_op_data;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!p_if_data->pcie_cb_fct_v1.f_cb_pcie_pmi_operation)
		{return -1;}

	pmi_op_data.op_id = DSL_GFAST_PMI_OP_ID_CALC(
		DSL_GFAST_PMI_OP_DEV_OPEN, sizeof(struct dsl_gfast_pmi_op_hdr_s));
	if ((retval = p_if_data->pcie_cb_fct_v1.f_cb_pcie_pmi_operation(
			pcie_if_num, line_num, 0, (void*)&pmi_op_data)) != 0)
	{
			pr_err("DSL_DP(%s) - PMI CB dev[%02d] open failed (retval=%d)\n",
				__func__, line_num, retval);
	}

	return retval;
#else
	return -1;
#endif
}

int drv_dsl_pmi_op_inst_close(int line_num)
{
#if defined(DSL_GFAST_PMI_OP_DEV_CLOSE)
	int retval = 0;
	unsigned int pcie_if_num = 0;
	struct dsl_gfast_pmi_op_hdr_s pmi_op_data;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!p_if_data->pcie_cb_fct_v1.f_cb_pcie_pmi_operation)
		{return -1;}

	pmi_op_data.op_id = DSL_GFAST_PMI_OP_ID_CALC(
		DSL_GFAST_PMI_OP_DEV_CLOSE, sizeof(struct dsl_gfast_pmi_op_hdr_s));
	if ((retval = p_if_data->pcie_cb_fct_v1.f_cb_pcie_pmi_operation(
			pcie_if_num, line_num, 0, (void*)&pmi_op_data)) != 0)
	{
			pr_err("DSL_DP(%s) - PMI CB dev[%02d] close failed (retval=%d)\n",
				__func__, line_num, retval);
	}

	return retval;
#else
	return -1;
#endif
}
