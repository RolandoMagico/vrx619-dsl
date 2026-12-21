/* SPDX-License-Identifier: GPL-2.0-only OR BSD-2-Clause */
#ifndef _DRV_DSL_VRX618_DP_SWP_H
#define _DRV_DSL_VRX618_DP_SWP_H
/*
 * VRX618/VRX619 DP Driver - software path between the ACA and the network stack
 *
 * On the vendor system the ACA rings are served by the buffer manager, the
 * packet DMA and the UMT of the SoC. Here they are plain rings in host memory
 * and are served by the CPU.
 */

#include <linux/types.h>

struct device;
struct net_device;
struct sk_buff;
struct dsl_dp_swp;

/* buffer size, two buffers per 4k page: the chip must not cross a 4k boundary */
#define DSL_DP_SWP_BUF_SIZE	2048

/* Ring addresses and sizes the ACA has to know */
struct dsl_dp_swp_rings {
	u32 txin_base;
	u32 txin_num;
	u32 txout_base;
	u32 txout_num;
	u32 rxout_base;
	u32 rxout_num;
};

struct dsl_dp_swp *dsl_dp_swp_alloc(struct device *dev, void __iomem *bar,
				    unsigned int rx_buf_num, u32 *rx_buf_list);
void dsl_dp_swp_free(struct dsl_dp_swp *swp);
void dsl_dp_swp_rings_get(struct dsl_dp_swp *swp, struct dsl_dp_swp_rings *r);

/* Forget everything in flight, only while the ACA is stopped */
void dsl_dp_swp_reset(struct dsl_dp_swp *swp);

void dsl_dp_swp_attach(struct dsl_dp_swp *swp, struct net_device *ndev);
void dsl_dp_swp_detach(struct dsl_dp_swp *swp);

void dsl_dp_swp_start(struct dsl_dp_swp *swp);
void dsl_dp_swp_stop(struct dsl_dp_swp *swp);

/* Copies the frame, the skb stays with the caller */
int dsl_dp_swp_xmit(struct dsl_dp_swp *swp, const struct sk_buff *skb,
		    u32 qid, bool add_fcs);

/* Called from a work item when sent buffers stop coming back, to restart the
 * ACA; the handler must not wait for dsl_dp_swp_detach().
 */
void dsl_dp_swp_set_stall_handler(struct dsl_dp_swp *swp,
				  void (*restart)(void *ctx), void *ctx);

ssize_t dsl_dp_swp_show(struct dsl_dp_swp *swp, char *buf, size_t size);

#endif /* _DRV_DSL_VRX618_DP_SWP_H */
