/****************************************************************************

         Copyright 2020 - 2021, MaxLinear, Inc.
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
#include <linux/atmdev.h>

#include "drv_dsl_vrx618_dp_sys_info.h"

#include "drv_dsl_vrx618_dp_config.h"

/* Still uses the datapath library of the vendor kernel */
#if (DRV_DSL_DP_SUPPORT_ATM == 1)
#if (DSL_DP_IFACE_UGW_VERS == 8)
#	include <linux/dma/lantiq_dmax.h>
#else
#	include <lantiq_dmax.h>
#	include <net/lantiq_cbm.h>
#endif

#include <linux/ltq_hwmcpy.h>
#include <net/datapath_api.h>
#include <net/lantiq_cbm_api.h>

#if (DSL_DP_IFACE_UGW_VERS < 8)
#	include <net/dsl_tc.h>
#endif
#endif

#include "drv_dsl_vrx618_dp_osmap.h"

#include "drv_dsl_vrx618_dp_reg_defines.h"
#include "drv_dsl_vrx618_dp_if.h"
#include "drv_dsl_vrx618_dp.h"
#include "drv_dsl_vrx618_dp_aca.h"
#include "drv_dsl_vrx618_dp_linux.h"

#include "drv_dsl_vrx618_dp_atm.h"
#include "drv_dsl_vrx618_dp_fw_cfg.h"


#ifdef DSL_DP_STATIC
#	undef DSL_DP_STATIC
#endif

#if defined(DSL_DP_DEBUG) && (DSL_DP_DEBUG == 1)
#	define DSL_DP_STATIC
#else
#	define DSL_DP_STATIC	static
#endif

#define DSL_DP_ATM_MAX_DATA_LEN	(DSL_DP_DMA_PACKET_SZ - 32)


#define DSL_DP_PTR_CHECK_RETURN(PTR, RET_VAL, DESCR, FUNC_NAME) \
	/*lint -e{717}*/ \
	do {if (!(PTR)) {pr_err("DSL_DP_ATM(%s) - " DESCR "\n", FUNC_NAME); \
		return (RET_VAL);}} while (0)

#define DSL_DP_PTR_CHECK_EXIT(PTR, DESCR, FUNC_NAME) \
	/*lint -e{717}*/ \
	do {if (!(PTR)) {pr_err("DSL_DP_ATM(%s) - " DESCR "\n", FUNC_NAME); \
		return;}} while (0)


#define DSL_DP_ATM_LOCK_GET(P_ATM_CTX) \
		spin_lock_bh(&(P_ATM_CTX)->atm_ctx_lock)
#define DSL_DP_ATM_LOCK_RELEASE(P_ATM_CTX) \
		spin_unlock_bh(&(P_ATM_CTX)->atm_ctx_lock)

#if (DRV_DSL_DP_SUPPORT_ATM == 1)
/** ATM device name */
const char g_drv_dsl_dp_atm_dev_name[] = DRV_DSL_DP_ATM_DEV_NAME;


#define DSL_DP_TCPRIV_ALIGN	32

DSL_DP_STATIC struct sk_buff *dp_atm_alloc_tx_skb(
	unsigned int len)
{
	struct sk_buff *p_skb;

	len = (len + DSL_DP_TCPRIV_ALIGN - 1) & ~(DSL_DP_TCPRIV_ALIGN - 1);
	p_skb = dev_alloc_skb(len);
	if (p_skb)
		{ATM_SKB(p_skb)->vcc = NULL;}

	return p_skb;
}

DSL_DP_STATIC void dp_atm_free_tx_skb_vcc(
	struct sk_buff *p_skb)
{
	struct atm_vcc *p_atm_vcc;

	p_atm_vcc = ATM_SKB(p_skb)->vcc;

	if (p_atm_vcc)
	{
		if (p_atm_vcc->pop)
		{
			p_atm_vcc->pop(p_atm_vcc, p_skb);
			return;
		}
	}

	dev_kfree_skb_any(p_skb);

	return;
}

DSL_DP_STATIC unsigned int dp_atm_pvc_id_get(
		struct sk_buff *p_skb)
{
	struct pmac_rx_hdr *p_pmac_hdr;

	if (!p_skb)
	{
		pr_err("%s : Invalid skb\n", __func__);
		return -EINVAL;
	}

	p_pmac_hdr = (struct pmac_rx_hdr *)p_skb->data;
	if (!p_pmac_hdr)
	{
		pr_err("%s : skb'data is NULL\n", __func__);
		return -EINVAL;
	}

	return (p_pmac_hdr->src_sub_inf_id2 >> 3) & 0xF;
}

/* Loop up for the connection for the given VPI/VCI
   Returns a valid PVC ID (< max PVC number) */
DSL_DP_STATIC unsigned int dp_atm_pvc_find__vpivci(
	struct dsl_dp_atm_ctx_s *p_atm_ctx,
	const unsigned int vpi,
	const unsigned int vci)
{
	unsigned int i;
	struct atm_vcc *p_atm_vcc = NULL;

	for (i = 0; i < DSL_DP_ATM_PVC_NUMBER; i++)
	{
		if ((p_atm_ctx->pvc_tbl & BIT(i)) &&
		    ((p_atm_vcc = p_atm_ctx->atm_pvc[i].p_atm_vcc) != NULL))
		{
			if ((vpi == p_atm_vcc->vpi) && (vci == p_atm_vcc->vci))
				{return i;}
		}
	}

	return DSL_DP_ATM_PVC_NUMBER;
}

/* Loop up for the connection for the given VPI/VCI
   Returns a valid PVC ID (< max PVC number) */
DSL_DP_STATIC unsigned int dp_atm_pvc_find__vpi(
	struct dsl_dp_atm_ctx_s *p_atm_ctx,
	const unsigned int vpi)
{
	unsigned int i;
	struct atm_vcc *p_atm_vcc = NULL;

	for (i = 0; i < DSL_DP_ATM_PVC_NUMBER; i++)
	{
		if ((p_atm_ctx->pvc_tbl & BIT(i)) &&
		    ((p_atm_vcc = p_atm_ctx->atm_pvc[i].p_atm_vcc) != NULL))
		{
			if (vpi == p_atm_vcc->vpi)
				{return i;}
		}
	}

	return DSL_DP_ATM_PVC_NUMBER;
}

/* Loop up for the connection for the ATM VCC
   Returns a valid PVC ID (< max PVC number) */
DSL_DP_STATIC unsigned int dp_atm_pvc_find__vcc(
	struct dsl_dp_atm_ctx_s *p_atm_ctx,
	struct atm_vcc *p_atm_vcc)
{
	unsigned int i;

	for (i = 0; i < DSL_DP_ATM_PVC_NUMBER; i++)
	{
		if ((p_atm_ctx->pvc_tbl & BIT(i)) &&
		    (p_atm_ctx->atm_pvc[i].p_atm_vcc == p_atm_vcc))
			{return i;}
	}

	return DSL_DP_ATM_PVC_NUMBER;
}

DSL_DP_STATIC int dp_atm_dplib_subif_open(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_atm_pvc_s *p_atm_pvc)
{
	int retval = 0;
	dp_subif_t dp_subif;
	char dev_name[32];

	DSL_DP_FCT_TRACE;

	if (!p_atm_pvc->p_net_dev)
	{
		dpos_snprintf(dev_name, 31, "atm_%d%d",
			p_atm_pvc->p_atm_vcc->vpi, p_atm_pvc->p_atm_vcc->vci);
	}

	dp_subif.port_id = p_plat_ctx->port_id;
	dp_subif.subif = -1;

#	if (DSL_DP_IFACE_UGW_VERS == 8)
	retval = dp_register_subif_ext(
		p_plat_ctx->dp_dyn_data.dp_inst, p_plat_ctx->owner,
		p_atm_pvc->p_net_dev,
		p_atm_pvc->p_net_dev ? p_atm_pvc->p_net_dev->name : dev_name,
		&dp_subif, NULL, 0);
	if (retval < 0)
	{
		pr_err("DSL_DP_ATM(%s): PVC[%d] VPI/VCI=%d/%d - "
			"Register subif_ext failed, retval = %d (inst=%d, port_id=%d, subif=%d)\n",
			__func__, p_atm_pvc->atm_pvc_id,
			p_atm_pvc->p_atm_vcc->vpi, p_atm_pvc->p_atm_vcc->vci, retval,
			p_plat_ctx->dp_dyn_data.dp_inst, p_plat_ctx->port_id,
			dp_subif.subif);
		return retval;
	}
	DSL_DP_TRACE_MISC(("DSL_DP_ATM(%s): PVC[%d] VPI/VCI=%d/%d - "
		"Register subif_ext (inst=%d, port_id=%d, subif=%d)\n",
		__func__, p_atm_pvc->atm_pvc_id,
		p_atm_pvc->p_atm_vcc->vpi, p_atm_pvc->p_atm_vcc->vci,
		p_plat_ctx->dp_dyn_data.dp_inst, p_plat_ctx->port_id,
		dp_subif.subif));
#	else

	retval = dp_register_subif(
		p_plat_ctx->owner, p_atm_pvc->p_net_dev,
		p_atm_pvc->p_net_dev ? p_atm_pvc->p_net_dev->name : dev_name,
		&dp_subif, 0);
	if (retval < 0)
	{
		pr_err("DSL_DP_ATM(%s): PVC[%d] VPI/VCI=%d/%d - "
			"Register subif failed, retval = %d (port_id=%d, subif=%d)\n",
			__func__, p_atm_pvc->atm_pvc_id,
			p_atm_pvc->p_atm_vcc->vpi, p_atm_pvc->p_atm_vcc->vci, retval,
			p_plat_ctx->port_id, dp_subif.subif);
		return retval;
	}
	DSL_DP_TRACE_MISC(("DSL_DP_ATM(%s): PVC[%d] VPI/VCI=%d/%d - "
		"Register subif (port_id=%d, subif=%d)\n",
		__func__, p_atm_pvc->atm_pvc_id,
		p_atm_pvc->p_atm_vcc->vpi, p_atm_pvc->p_atm_vcc->vci,
		p_plat_ctx->port_id, dp_subif.subif));
#	endif

	p_atm_pvc->subif_id = dp_subif.subif;
	return retval;
}

DSL_DP_STATIC int dp_atm_dplib_subif_close(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_atm_pvc_s *p_atm_pvc)
{
	int retval = 0;
	dp_subif_t dp_subif;
	char dev_name[32];

	DSL_DP_FCT_TRACE;

	if (!p_atm_pvc->p_net_dev)
	{
		dpos_snprintf(dev_name, 31, "atm_%d%d",
			p_atm_pvc->p_atm_vcc->vpi, p_atm_pvc->p_atm_vcc->vci);
	}
	dp_subif.port_id = p_plat_ctx->port_id;
	dp_subif.subif = p_atm_pvc->subif_id;

#	if (DSL_DP_IFACE_UGW_VERS == 8)
	retval = dp_register_subif_ext(
		p_plat_ctx->dp_dyn_data.dp_inst, p_plat_ctx->owner, p_atm_pvc->p_net_dev,
		(p_atm_pvc->p_net_dev) ? p_atm_pvc->p_net_dev->name : dev_name,
		&dp_subif, NULL, DP_F_DEREGISTER);
	if (retval < 0)
	{
		pr_err("DSL_DP_ATM(%s): PVC[%d] VPI/VCI=%d/%d - "
			"Unregister subif_ext failed, retval=%d (inst=%d, port_id=%d, subif=%d)\n",
			__func__, p_atm_pvc->atm_pvc_id,
			p_atm_pvc->p_atm_vcc->vpi, p_atm_pvc->p_atm_vcc->vci,
			retval, p_plat_ctx->dp_dyn_data.dp_inst, p_plat_ctx->port_id,
			p_atm_pvc->subif_id);
		return retval;
	}
	DSL_DP_TRACE_MISC(("DSL_DP_ATM(%s): PVC[%d] VPI/VCI=%d/%d - "
		"Unregister subif_ext (inst=%d, port_id=%d, subif=%d)\n",
		__func__, p_atm_pvc->atm_pvc_id,
		p_atm_pvc->p_atm_vcc->vpi, p_atm_pvc->p_atm_vcc->vci,
		p_plat_ctx->dp_dyn_data.dp_inst, p_plat_ctx->port_id,
		p_atm_pvc->subif_id));
#	else
	retval = dp_register_subif(
		p_plat_ctx->owner, p_atm_pvc->p_net_dev,
		(p_atm_pvc->p_net_dev) ? p_atm_pvc->p_net_dev->name : dev_name,
		&dp_subif, DP_F_DEREGISTER);
	if (retval < 0)
	{
		pr_err("DSL_DP_ATM(%s): PVC[%d] VPI/VCI=%d/%d - "
			"Unregister subif failed (retval=%d, port_id=%d, subif=%d)\n",
			__func__, p_atm_pvc->atm_pvc_id,
			p_atm_pvc->p_atm_vcc->vpi, p_atm_pvc->p_atm_vcc->vci,
			retval, p_plat_ctx->port_id, p_atm_pvc->subif_id);
		return retval;
	}
	DSL_DP_TRACE_MISC(("DSL_DP_ATM(%s): PVC[%d] VPI/VCI=%d/%d - "
		"Unregister subif (port_id=%d, subif=%d)\n",
		__func__, p_atm_pvc->atm_pvc_id,
		p_atm_pvc->p_atm_vcc->vpi, p_atm_pvc->p_atm_vcc->vci,
		p_plat_ctx->port_id, p_atm_pvc->subif_id));
#	endif

	return retval;
}

#if 0
/* ToDo - clarify add statistics */
DSL_DP_STATIC int dp_atm_ppe_ioctl__stats_get(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct intel_tc_stats *p_stats)
{
	struct dsl_dp_atm_stats *p_cxt_atm_stat = NULL;
	struct intel_tc_atm_stats *p_atm_stats32;

	p_cxt_atm_stat = &p_plat_ctx->atm_ctx.ctx_atm_stats;
	p_atm_stats32 = &p_stats->stats.atm_tc_stats;

	p_stats->tc_info = TC_ATM_SL_MODE;
#if 0
	/* ToDo Clarify - Read from PPE memory */
	atm_stats32->wrx_drophtu_cell = sb_r32(__WRX_DROPHTU_CELL);
	atm_stats32->wrx_dropdes_pdu = sb_r32(__WRX_DROPDES_PDU);
	atm_stats32->wrx_correct_pdu = sb_r32(__WRX_CORRECT_PDU);
	...
#endif
	p_atm_stats32->aal5_rx_pkts = p_cxt_atm_stat->aal5_rx_pkts;
	p_atm_stats32->aal5_rx_bytes = p_cxt_atm_stat->aal5_rx_bytes;
	p_atm_stats32->aal5_rx_errors = p_cxt_atm_stat->aal5_rx_errors;
	p_atm_stats32->aal5_rx_dropped = p_cxt_atm_stat->aal5_rx_dropped;
	p_atm_stats32->oam_rx_pkts = p_cxt_atm_stat->oam_rx_pkts;
	p_atm_stats32->oam_rx_bytes = p_cxt_atm_stat->oam_rx_bytes;
	p_atm_stats32->oam_rx_errors = p_cxt_atm_stat->oam_rx_errors;
	p_atm_stats32->oam_rx_dropped = p_cxt_atm_stat->oam_rx_dropped;
	p_atm_stats32->aal5_tx_pkts = p_cxt_atm_stat->aal5_tx_pkts;
	p_atm_stats32->aal5_tx_bytes = p_cxt_atm_stat->aal5_tx_bytes;
	p_atm_stats32->aal5_tx_errors = p_cxt_atm_stat->aal5_tx_errors;
	p_atm_stats32->aal5_tx_dropped = p_cxt_atm_stat->aal5_tx_dropped;
	p_atm_stats32->oam_tx_pkts = p_cxt_atm_stat->oam_tx_pkts;
	p_atm_stats32->oam_tx_bytes = p_cxt_atm_stat->oam_tx_bytes;
	p_atm_stats32->oam_tx_errors = p_cxt_atm_stat->oam_tx_errors;
	p_atm_stats32->oam_tx_dropped = p_cxt_atm_stat->oam_tx_dropped;

	return 0;
}
#endif


DSL_DP_STATIC int dp_atm_set_qsb(
	struct dsl_dp_atm_ctx_s *p_atm_ctx,
	struct dsl_dp_atm_pvc_s *p_atm_pvc,
	struct atm_vcc *p_atm_vcc,
	struct atm_qos *p_atm_qos)
{
	DSL_DP_FCT_TRACE;

	DSL_DP_TRACE_MISC(("DSL_DP_ATM(%s) - not implemented (PVC[%d]: VPI/VCI=%d/%d)\n",
		__func__, p_atm_pvc->atm_pvc_id, p_atm_vcc->vpi, p_atm_vcc->vci));

	return -1;
}

#if 1
DSL_DP_STATIC void dp_atm_mpoa_setup_sync(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	unsigned int pvc_idx)
{
	int retval = 0, line_num = 0;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = NULL;
	struct dsl_dp_atm_pvc_s *p_atm_pvc = NULL;
	struct atm_vcc *p_atm_vcc = NULL;
	struct net_device *p_net_dev = NULL;

	DSL_DP_FCT_TRACE;

	p_atm_ctx = &p_plat_ctx->atm_ctx;
	p_atm_pvc = &p_atm_ctx->atm_pvc[pvc_idx];
	p_atm_vcc = p_atm_pvc->p_atm_vcc;
	p_net_dev = p_atm_pvc->p_net_dev;

	/* ToDo: must be verified (timing) */
	/* VCC_CONFIG must be done before QUEUE_CONFIG,
		otherwise FW may mix some params */
	retval = dp_drv_fw_msg_send__pmi_cb_from_ctx(p_plat_ctx,
		line_num, DP_FW_MSG__AAL5_VCC_CFG, 0);
	if (retval < 0)
	{
		pr_err("DSL_DP_ATM(%s): \
			send fw msg AAL5_VCC_CFG failed <Line[%d]> (ret=%d)\n",
			__func__, line_num, retval);
	}
	retval = dp_drv_fw_msg_send__pmi_cb_from_ctx(p_plat_ctx,
		line_num, DP_FW_MSG__AAL5_QUEUE_CFG, 0);
	if (retval < 0)
	{
		pr_err("DSL_DP_ATM(%s): \
			send fw msg AAL5_QUEUE_CFG failed <Line[%d]> (ret=%d)\n",
			__func__, line_num, retval);
	}
	retval = dp_drv_fw_msg_send__pmi_cb_from_ctx(p_plat_ctx,
		line_num, DP_FW_MSG__AAL5_VLAN_CFG, 0);
	if (retval < 0)
	{
		pr_err("DSL_DP_ATM(%s): \
			send fw msg AAL5_VLAN_CFG failed <Line[%d]> (ret=%d)\n",
			__func__, line_num, retval);
	}

	if (dp_atm_dplib_subif_open(p_plat_ctx, p_atm_pvc) < 0)
		{return;}

	/* ToDo: clarify - set htu entry */
	/* ToDo: clarify - setup RX queue cfg and TX queue cfg */
	/* ToDo: clarify - set_qsb */
	(void)dp_atm_set_qsb(p_atm_ctx, p_atm_pvc, p_atm_vcc, &p_atm_vcc->qos);

	return;
}
#else
static void mpoa_setup_sync(struct atm_priv *priv, unsigned int conn)
{
	unsigned int sw_txq_tbl;
	int sw_tx_queue;
	struct wrx_queue_config_t rx_qcfg;
	struct wtx_queue_config_t tx_qcfg;
	struct uni_cell_header *cell_header;
	struct atm_vcc *vcc;
	struct net_device *dev;
	char dev_name[32];

	tc_dbg(priv->tc_priv, MSG_INIT,
		"sync: conn: %d, vpi: %d, vci: %d, mpoa_type: %d, mpoa_mode: %d\n",
		conn, priv->conn[conn].vcc->vpi, priv->conn[conn].vcc->vci,
		priv->conn[conn].mpoa_type, priv->conn[conn].mpoa_mode);

	dev = priv->conn[conn].dev;

	if (!dev)
		sprintf(dev_name, "atm_%d%d",
			priv->conn[conn].vcc->vpi, priv->conn[conn].vcc->vci);

	priv->tc_priv->tc_ops.dev_reg(dev, (!dev) ? dev_name : dev->name,
				&priv->conn[conn].subif_id, 0);
	tc_dbg(priv->tc_priv, MSG_INIT,
		"conn[%d]subif_id[%x]", conn, priv->conn[conn].subif_id);
	vcc = priv->conn[conn].vcc;

	/*  set htu entry   */
	set_htu_entry(priv, vcc->vpi, vcc->vci, conn,
		vcc->qos.aal == ATM_AAL5 ? 1 : 0);

	memset(&rx_qcfg, 0, sizeof(struct wrx_queue_config_t));
	/* setup RX queue cfg and TX queue cfg */
	rx_qcfg.new_vlan	= 0; /* No Vlan insert for GRX500 */
	rx_qcfg.vlan_ins	= 0; /* No Vlan insert */
	rx_qcfg.mpoa_type	= priv->conn[conn].mpoa_type;
	rx_qcfg.ip_ver		= ATM_IP_IPV4; /* set IPv4 as default */
	rx_qcfg.mpoa_mode	= priv->conn[conn].mpoa_mode;
	rx_qcfg.oversize	= MAX_DATA_LEN;/*param->aal5r_max_pktsz;*/
	rx_qcfg.undersize	= 0;/*param->aal5r_min_pktsz;*/
	rx_qcfg.mfs		= MAX_DATA_LEN;/*param->aal5s_max_pktsz;*/
	rx_qcfg.cpimask		= 0xFF;
	rx_qcfg.uumask		= 0xFF;
	rx_qcfg.uuexp		= 0;
	rx_qcfg.cpiexp		= 0;

	tc_mem_write(priv, fpi_addr(WRX_Q_CFG(conn)), &rx_qcfg,
			sizeof(struct wrx_queue_config_t));

	memset(&tx_qcfg, 0, sizeof(struct wtx_queue_config_t));
	/* only one TX queue is assigned now */
	/* use ioctl/proc to add other TX queues */
	tx_qcfg.same_vc_qmap   = 0x00;
	tx_qcfg.sbid           = priv->conn[conn].port;
	/* qsb qid = firmware qid + 1 */
	tx_qcfg.qsb_vcid       = conn + QSB_QUEUE_NUMBER_BASE;
	tx_qcfg.mpoa_mode      = priv->conn[conn].mpoa_mode;
	/* reserved in A4, however put 1 for backward compatible */
	tx_qcfg.qsben          = 1;

	cell_header = (struct uni_cell_header *)((unsigned int *)&tx_qcfg + 2);
	cell_header->clp = (vcc->atm_options & ATM_ATMOPT_CLP) ? 1 : 0;
	cell_header->pti = ATM_PTI_US0;
	cell_header->vci = vcc->vci;
	cell_header->vpi = vcc->vpi;
	cell_header->gfc = 0;

	for (sw_txq_tbl = priv->conn[conn].sw_txq_tbl, sw_tx_queue = 0;
		sw_tx_queue < pvc_num();
		sw_tx_queue++) {
		if ((sw_txq_tbl & BIT(sw_tx_queue)) != 0) {
			tx_qcfg.same_vc_qmap
				= sw_txq_tbl & ~(BIT(sw_tx_queue));
			tc_mem_write(priv,
				fpi_addr(WTX_Q_CFG(sw_tx_queue)),
				&tx_qcfg, sizeof(struct wtx_queue_config_t));
		}
	}

	/*  set qsb */
	set_qsb(priv, vcc, &vcc->qos, conn);

}
#endif

DSL_DP_STATIC void dp_atm_mpoa_setup(
	struct atm_vcc *p_atm_vcc,
	int mpoa_type,
	int f_llc,
	struct net_device *p_net_dev)
{
	unsigned int pvc_idx;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = NULL;
	struct dsl_dp_atm_port_s *p_atm_port = NULL;
	struct dsl_dp_atm_pvc_s *p_atm_pvc = NULL;

	DSL_DP_FCT_TRACE;

	DSL_DP_PTR_CHECK_EXIT(p_atm_vcc, "p_atm_vcc invalid", __func__);
	DSL_DP_PTR_CHECK_EXIT(p_atm_vcc->dev, "p_atm_vcc, missing ATM dev", __func__);
	DSL_DP_PTR_CHECK_EXIT(p_atm_vcc->dev->dev_data, "p_atm_vcc->dev, missing ctx ptr", __func__);

	p_plat_ctx = p_atm_vcc->dev->dev_data;
	p_atm_ctx = &p_plat_ctx->atm_ctx;

	DSL_DP_ATM_LOCK_GET(p_atm_ctx);
	pvc_idx = dp_atm_pvc_find__vcc(p_atm_ctx, p_atm_vcc);
	if (!DSL_DP_ATM_PVC_ID_ISVALID(pvc_idx))
	{
		DSL_DP_ATM_LOCK_RELEASE(p_atm_ctx);
		pr_err("DSL_DP_ATM(%s) - ATM VCC not found (pvc_idx=%d, VPI/VCI=%d/%d)\n",
			__func__, pvc_idx, p_atm_vcc->vpi, p_atm_vcc->vci);
		return;
	}
	p_atm_pvc = &p_atm_ctx->atm_pvc[pvc_idx];
	p_atm_port = &p_atm_ctx->atm_port[p_atm_pvc->atm_port];
	DSL_DP_TRACE_MISC(("DSL_DP_ATM(%s) - Add ATM VCC[%d] (VPI/VCI=%d/%d, mpoa_type: %d, f_llc: %d)\n",
		__func__, pvc_idx, p_atm_vcc->vpi, p_atm_vcc->vci, mpoa_type, f_llc));

#ifndef VENDOR_ORIGINAL_CODE
	if ( p_atm_pvc->p_net_dev != NULL )
	{
		if( p_atm_pvc->mpoa_mode ==f_llc && p_atm_pvc->mpoa_type == mpoa_type ) {
			DSL_DP_TRACE_MISC(("DSL_DP_ATM(%s) - Skip setup, because of redundant call!\n", __func__));
			DSL_DP_ATM_LOCK_RELEASE(p_atm_ctx);
			return;
		}

		/* unregister device */
		(void)dp_atm_dplib_subif_close(p_plat_ctx, p_atm_pvc);
	}
#endif

	p_atm_pvc->p_net_dev = p_net_dev;
	p_atm_pvc->mpoa_mode = f_llc;
	p_atm_pvc->mpoa_type = mpoa_type;
	DSL_DP_ATM_LOCK_RELEASE(p_atm_ctx);

	dp_atm_mpoa_setup_sync(p_plat_ctx, pvc_idx);

	return;
}

/* === ATM Device operation callbacks ==================
*/


/* Open VRX618 ATM Device

   - check:
     - cfg: driver in ATM mode, in operation, showtime reached ?
     - protocol: AAL5 | AAL0
     - bandwidth
   - check if VPI/VCI connection already exists

   ==> open a new connection
*/
DSL_DP_STATIC int dp_atm_ppe_open(
	struct atm_vcc *p_atm_vcc)
{
	int vpi, vci;
	unsigned int dev_num = 0, pvc_id, remain_rate, txq_idx, pvc_idx;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = NULL;
	struct dsl_dp_atm_port_s *p_atm_port = NULL;

	DSL_DP_FCT_TRACE;

	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)) || !p_atm_vcc)
		{return -EACCES;}
	if (!DSL_DP_ATM_PORT_ID_ISVALID((unsigned int)p_atm_vcc->dev->phy_data))
		{return -EACCES;}

	p_atm_ctx = &p_plat_ctx->atm_ctx;
	p_atm_port = &p_atm_ctx->atm_port[(unsigned int)p_atm_vcc->dev->phy_data];

	/* check cfg:
	   - cfg-state == RUN
	   - ToDo: showtime clarify
	   - tc mode == ATM */
	if (   (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode_atm)
	    || (DSL_DP_CFG_STATE_GET(p_plat_ctx) != e_cfg_state_dev_run) )
	{
		pr_err("DSL_DP_ATM(%s) - cfg invalid (cfg_state=%d: tc_mode=%d)\n",
			__func__, DSL_DP_CFG_STATE_GET(p_plat_ctx),
			DSL_DP_DEV_TC_MODE_GET(p_plat_ctx));
		return -EACCES;
	}

	/* check protocol:
	   - AAL5 || AAL0 */
	if (p_atm_vcc->qos.aal != ATM_AAL5 && p_atm_vcc->qos.aal != ATM_AAL0)
	{
		pr_err("DSL_DP_ATM(%s) - AAL Protocol not supported (aal=%d)\n",
			__func__, p_atm_vcc->qos.aal);
		return -EPROTONOSUPPORT;
	}

	/* check bandwidth */
	remain_rate = p_atm_port->tx_max_cell_rate - p_atm_port->tx_used_cell_rate;
	if (   ((p_atm_vcc->qos.txtp.traffic_class == ATM_CBR) &&
			(p_atm_vcc->qos.txtp.max_pcr > remain_rate))
	    || ((p_atm_vcc->qos.txtp.traffic_class == ATM_VBR_RT) &&
			(p_atm_vcc->qos.txtp.max_pcr > remain_rate))
	    || ((p_atm_vcc->qos.txtp.traffic_class == ATM_VBR_NRT) &&
			(p_atm_vcc->qos.txtp.scr > remain_rate))
	    || ((p_atm_vcc->qos.txtp.traffic_class == ATM_UBR_PLUS) &&
			(p_atm_vcc->qos.txtp.min_pcr > remain_rate)) )
	{
		pr_err("DSL_DP_ATM(%s) - exceed TX line rate (atm_port[%d])\n",
			__func__, p_atm_port->atm_port_id);
		return -EINVAL;
	}

	/*  check for existing connection for the given vpi/vci */
	vpi = p_atm_vcc->vpi;
	vci = p_atm_vcc->vci;

	DSL_DP_ATM_LOCK_GET(p_atm_ctx);
	pvc_id = dp_atm_pvc_find__vpivci(p_atm_ctx, vpi, vci);
	if (DSL_DP_ATM_PVC_ID_ISVALID(pvc_id))
	{
		DSL_DP_ATM_LOCK_RELEASE(p_atm_ctx);
		pr_err("DSL_DP_ATM(%s) - PVC in use (atm_port[%d], VPI/VCI=%d/%d)\n",
			__func__, p_atm_port->atm_port_id, vpi, vci);
		return -EADDRINUSE;
	}

	/*  allocate software TX queue  */
	for (txq_idx = 0; txq_idx < DSL_DP_ATM_PRIO_Q_NUM; txq_idx++)
	{
		if (!(p_atm_ctx->sw_txq_tbl & BIT(txq_idx)))
			{break;}
	}
	if (!DSL_DP_ATM_PRIO_Q_NUM_ISVALID(txq_idx))
	{
		DSL_DP_ATM_LOCK_RELEASE(p_atm_ctx);
		pr_err("DSL_DP_ATM(%s) - no free TX queue (atm_port[%d], VPI/VCI=%d/%d)\n",
			__func__, p_atm_port->atm_port_id, vpi, vci);
		return -ENOSPC;
	}

	/* clarify: validate_oam_htu_entry(priv, 1); */

	/* allocate PVC
	   - search for free entry, take over ATM VCC
	   - update: ATM port, TX queue table, prio queue map, PVC table,
	*/
	for (pvc_idx = 0; pvc_idx < DSL_DP_ATM_PVC_NUMBER; pvc_idx++)
	{
		if (!(p_atm_ctx->pvc_tbl & BIT(pvc_idx)))
		{
			unsigned int i;
			struct dsl_dp_atm_pvc_s *p_atm_pvc = &p_atm_ctx->atm_pvc[pvc_idx];

			p_atm_ctx->sw_txq_tbl |= BIT(txq_idx);
			p_atm_pvc->p_atm_vcc = p_atm_vcc;
			p_atm_pvc->atm_port = (unsigned int)p_atm_vcc->dev->phy_data;
			p_atm_pvc->sw_txq_tbl = BIT(txq_idx);
			for (i = 0; i < DSL_DP_ATM_PRIO_Q_NUM; i++)
				{p_atm_pvc->prio_queue_map[i] = txq_idx;}
			p_atm_ctx->pvc_tbl |= BIT(pvc_idx);
			break;
		}
	}
	if (pvc_idx >= DSL_DP_ATM_PVC_NUMBER)
	{
		DSL_DP_ATM_LOCK_RELEASE(p_atm_ctx);
		pr_err("DSL_DP_ATM(%s) - exceed PVC limit (atm_port[%d], VPI/VCI=%d/%d)\n",
			__func__, p_atm_port->atm_port_id, vpi, vci);
		return -ENOSPC;
	}
	DSL_DP_ATM_LOCK_RELEASE(p_atm_ctx);

	/*  reserve bandwidth */
	switch (p_atm_vcc->qos.txtp.traffic_class) {
	case ATM_CBR:
	case ATM_VBR_RT:
		p_atm_port->tx_used_cell_rate += p_atm_vcc->qos.txtp.max_pcr;
		break;
	case ATM_VBR_NRT:
		p_atm_port->tx_used_cell_rate += p_atm_vcc->qos.txtp.scr;
		break;
	case ATM_UBR_PLUS:
		p_atm_port->tx_used_cell_rate += p_atm_vcc->qos.txtp.min_pcr;
		break;
	}

	/* update atm_vcc structure */
	p_atm_vcc->itf = (int)p_atm_vcc->dev->phy_data;
	set_bit(ATM_VF_ADDR, &p_atm_vcc->flags);
	set_bit(ATM_VF_READY, &p_atm_vcc->flags);

	DSL_DP_TRACE_MISC(("DSL_DP_ATM(%s) - done (atm_port[%d], PVC[%d]: VPI/VCI=%d/%d)\n",
		__func__, p_atm_port->atm_port_id, pvc_idx, vpi, vci));

	return 0;
}

DSL_DP_STATIC void dp_atm_ppe_close(
	struct atm_vcc *p_atm_vcc)
{
	int vpi, vci;
	unsigned int pvc_idx;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = NULL;
	struct dsl_dp_atm_port_s *p_atm_port = NULL;
	struct dsl_dp_atm_pvc_s *p_atm_pvc = NULL;

	DSL_DP_FCT_TRACE;

	DSL_DP_PTR_CHECK_EXIT(p_atm_vcc, "p_atm_vcc invalid", __func__);
	DSL_DP_PTR_CHECK_EXIT(p_atm_vcc->dev, "p_atm_vcc, missing ATM dev", __func__);
	DSL_DP_PTR_CHECK_EXIT(p_atm_vcc->dev->dev_data, "p_atm_vcc->dev, missing ctx ptr", __func__);

	p_plat_ctx = p_atm_vcc->dev->dev_data;
	p_atm_ctx = &p_plat_ctx->atm_ctx;

	/* check cfg:
	   - cfg-state == RUN
	   - ToDo: showtime clarify
	   - tc mode == ATM */
	if (   (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode_atm)
	    || (DSL_DP_CFG_STATE_GET(p_plat_ctx) != e_cfg_state_dev_run) )
	{
		pr_err("DSL_DP_ATM(%s) - cfg invalid (cfg_state=%d: tc_mode=%d)\n",
			__func__, DSL_DP_CFG_STATE_GET(p_plat_ctx),
			DSL_DP_DEV_TC_MODE_GET(p_plat_ctx));
		return;
	}

	vpi = p_atm_vcc->vpi;
	vci = p_atm_vcc->vci;

	DSL_DP_ATM_LOCK_GET(p_atm_ctx);
	pvc_idx = dp_atm_pvc_find__vcc(p_atm_ctx, p_atm_vcc);
	if (!DSL_DP_ATM_PVC_ID_ISVALID(pvc_idx))
	{
		DSL_DP_ATM_LOCK_RELEASE(p_atm_ctx);
		pr_err("DSL_DP_ATM(%s) - ATM VCC not found (pvc_idx=%d, VPI/VCI=%d/%d)\n",
			__func__, pvc_idx, vpi, vci);
		return;
	}
	p_atm_pvc = &p_atm_ctx->atm_pvc[pvc_idx];
	p_atm_port = &p_atm_ctx->atm_port[p_atm_pvc->atm_port];

	clear_bit(ATM_VF_READY, &p_atm_vcc->flags);
	clear_bit(ATM_VF_ADDR, &p_atm_vcc->flags);
	/* ToDo clarify - clear htu clear_htu_entry(priv, cid); */

	/*
	   release connection
	*/

	p_atm_ctx->pvc_tbl &= ~(BIT(pvc_idx));
	p_atm_ctx->sw_txq_tbl &= ~p_atm_pvc->sw_txq_tbl;

	/* ToDo Clarify HTU
	if (p_atm_ctx->pvc_tbl == 0)
		{validate_oam_htu_entry(priv, 0);}
	*/

	DSL_DP_ATM_LOCK_RELEASE(p_atm_ctx);

	/* unregister device */
	(void)dp_atm_dplib_subif_close(p_plat_ctx, p_atm_pvc);
	dpos_memset(p_atm_pvc, 0x0, sizeof(struct dsl_dp_atm_pvc_s));

	/* release bandwidth */
	switch (p_atm_vcc->qos.txtp.traffic_class) {
	case ATM_CBR:
	case ATM_VBR_RT:
		p_atm_port->tx_used_cell_rate -= p_atm_vcc->qos.txtp.max_pcr;
		break;
	case ATM_VBR_NRT:
		p_atm_port->tx_used_cell_rate -= p_atm_vcc->qos.txtp.scr;
		break;
	case ATM_UBR_PLUS:
		p_atm_port->tx_used_cell_rate -= p_atm_vcc->qos.txtp.min_pcr;
		break;
	}
	/* idle for a while to let parallel operation finish */
	udelay(100);

	return;
}

DSL_DP_STATIC int dp_atm_ppe_ioctl(
	struct atm_dev *p_atm_dev,
	unsigned int cmd,
	void __user *p_arg)
{
	int retval = 0;
#if 0
	struct intel_tc_stats stats;
#endif
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	DSL_DP_FCT_TRACE;

	p_plat_ctx = p_atm_dev->dev_data;

	switch (cmd) {
#if 0
	case INTEL_ATM_TC_IOCTL_STATS:
		(void)dp_atm_ppe_ioctl__stats_get(p_plat_ctx, &stats);
		retval = copy_to_user(p_arg, (void *)&stats, sizeof(stats));
		break;
#endif
	default:
		retval = -ENOIOCTLCMD;
		break;
	}
	return retval;
}

DSL_DP_STATIC int dp_atm_ppe_send(
	struct atm_vcc *p_atm_vcc,
	struct sk_buff *p_skb)
{
	int qid, mpoa_pt, mpoa_type, vid;
	unsigned int pvc_idx, prio;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = NULL;
	struct dsl_dp_atm_port_s *p_atm_port = NULL;
	struct dsl_dp_atm_pvc_s *p_atm_pvc = NULL;

	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_XMIT);

	DSL_DP_PTR_CHECK_RETURN(p_atm_vcc, -EINVAL, "p_atm_vcc invalid", __func__);
	DSL_DP_PTR_CHECK_RETURN(p_skb, -EINVAL, "p_skb invalid", __func__);
	if (p_atm_vcc->qos.aal != ATM_AAL5)
	{
		pr_err("DSL_DP_ATM(%s) - AAL protocol invalid (not AAL5)\n", __func__);
		return  -EPROTONOSUPPORT;
	}
	DSL_DP_PTR_CHECK_RETURN(p_atm_vcc->dev, -EINVAL, "p_atm_vcc, missing ATM dev", __func__);
	DSL_DP_PTR_CHECK_RETURN(p_atm_vcc->dev->dev_data, -EINVAL, "p_atm_vcc->dev, missing ctx ptr", __func__);

	p_plat_ctx = p_atm_vcc->dev->dev_data;
	p_atm_ctx = &p_plat_ctx->atm_ctx;

	ATM_SKB(p_skb)->vcc = p_atm_vcc;
	/* check cfg:
	   - cfg-state == RUN
	   - tc mode == ATM */
	if (   (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode_atm)
	    || (DSL_DP_CFG_STATE_GET(p_plat_ctx) != e_cfg_state_dev_run) )
	{
		pr_err("DSL_DP_ATM(%s) - drop packet, cfg invalid (cfg_state=%d: tc_mode=%d)\n",
			__func__, DSL_DP_CFG_STATE_GET(p_plat_ctx),
			DSL_DP_DEV_TC_MODE_GET(p_plat_ctx));

		dp_atm_free_tx_skb_vcc(p_skb);
		return -EACCES;
	}

	/* increment the ref-count, unchain it from the VCC */
	skb_get(p_skb);
	dp_atm_free_tx_skb_vcc(p_skb);
	ATM_SKB(p_skb)->vcc = NULL;

	/* find connnection
	   - error: do statistics */
	pvc_idx = dp_atm_pvc_find__vcc(p_atm_ctx, p_atm_vcc);
	if (!DSL_DP_ATM_PVC_ID_ISVALID(pvc_idx))
	{
		pr_err("DSL_DP_ATM(%s) - ATM VCC not found (pvc_idx=%d, VPI/VCI=%d/%d)\n",
			__func__, pvc_idx, p_atm_vcc->vpi, p_atm_vcc->vci);
		if (p_atm_vcc->stats)
			{atomic_inc(&p_atm_vcc->stats->tx_err);}
		if (p_atm_vcc->qos.aal == ATM_AAL5)
			{p_atm_ctx->ctx_atm_stats.aal5_tx_errors++;}

		dp_atm_free_tx_skb_vcc(p_skb);
		return -EINVAL;
	}
	p_atm_pvc = &p_atm_ctx->atm_pvc[pvc_idx];
	p_atm_port = &p_atm_ctx->atm_port[p_atm_pvc->atm_port];

	/* check showtime
	   - error: do statistics */

	if (p_atm_port->atm_dev_cfg_state != 1)
	{
		pr_err("DSL_DP_ATM(%s) - no line in showtime (pvc_idx=%d, VPI/VCI=%d/%d)\n",
			__func__, pvc_idx, p_atm_vcc->vpi, p_atm_vcc->vci);

		if (p_atm_vcc->stats)
			{atomic_inc(&p_atm_vcc->stats->tx_err);}
		if (p_atm_vcc->qos.aal == ATM_AAL5)
		{
			p_atm_ctx->ctx_atm_stats.aal5_tx_dropped++;
			p_atm_pvc->pvc_atm_stats.aal5_tx_dropped++;
		}
		dp_atm_free_tx_skb_vcc(p_skb);

		return -EIO;
	}

	if (p_atm_pvc->mpoa_type == e_mpoa_type_eoa_wo_fcs ||
		p_atm_pvc->mpoa_type == e_mpoa_type_eoa_w_fcs)
	{
		/* assume LLC header + Ethernet ID: 6+2 */
		int eth_len = ETH_ZLEN + 8;

		if ((p_skb->len < eth_len) &&
		     DSL_DP_SETUP_CNTRL_NETDEV_BUF_ISSET && DSL_DP_SETUP_CNTRL_NETDEV_XMIT_ISSET)
		{
			DSL_DP_TRACE_MISC(("DSL_DP(%s): skb padding len=%d --> %d\n",
				__func__, p_skb->len, eth_len));
		}
#	if (LINUX_VERSION_CODE >= KERNEL_VERSION(3,19,0))
		/* increase size and pad an skbuff up to a minimal size.
		   - Returns zero on success.
		   - The skb is freed on error. */
		if (skb_put_padto(p_skb, eth_len))
		{
			pr_err("DSL_DP(%s): skb_put_padto failed (len=%d)\n", __func__, p_skb->len);
			if (p_atm_vcc->stats)
				{atomic_inc(&p_atm_vcc->stats->tx_err);}
			if (p_atm_vcc->qos.aal == ATM_AAL5)
				{p_atm_ctx->ctx_atm_stats.aal5_tx_errors++;}
			return -ENOMEM;
		}
#	else
		/* pad an skbuff up to a minimal size.
		   - Returns zero on success.
		   - The skb is freed on error. */
		if (skb_padto(p_skb, eth_len))
		{
			pr_err("DSL_DP(%s): skb_padto failed (len=%d)\n", __func__, p_skb->len);
			if (p_atm_vcc->stats)
				{atomic_inc(&p_atm_vcc->stats->tx_err);}
			if (p_atm_vcc->qos.aal == ATM_AAL5)
				{p_atm_ctx->ctx_atm_stats.aal5_tx_errors++;}
			return -ENOMEM;
		}
#	endif
	}

#define DSL_DP_TEST_PPPOA	1

#if (DSL_DP_TEST_PPPOA == 1)
	/* take this settings form the global config */
	mpoa_type = (DSL_DP_GLOBAL_CFG_ATM_MPOA_TYPE == -1) ?
		p_atm_pvc->mpoa_type : DSL_DP_GLOBAL_CFG_ATM_MPOA_TYPE;
	mpoa_pt = DSL_DP_GLOBAL_CFG_ATM_MPOA_PT;
#else
	mpoa_pt = 1;
	mpoa_type = 0; /* Ignore by FW if mpoa_pt set */
#endif

	prio = p_skb->priority < DSL_DP_ATM_PRIO_Q_NUM ?
		p_skb->priority : DSL_DP_ATM_PRIO_Q_NUM - 1;
	vid = p_atm_pvc->subif_id;
	qid = p_atm_pvc->prio_queue_map[prio];
	qid = (vid & (~0x7f)) |
		DSL_DP_ATM_DESC_SUBIF_ID(qid, mpoa_pt, mpoa_type);

	/* tc_dbg(priv->tc_priv, MSG_TX, "vid: 0x%x, qid: 0x%x\n",
			vid, qid); */

	/* ToDo_ clarify, who creates the net device ? */
	if (drv_dsl_dp_dplib_send(
		p_plat_ctx, p_atm_ctx->p_net_dev,
		p_skb, qid, e_pkt_type_atm_single) < 0)
	{
		pr_err("DSL_DP_ATM(%s) - send failed (pvc_idx=%d, VPI/VCI=%d/%d)\n",
			__func__, pvc_idx, p_atm_vcc->vpi, p_atm_vcc->vci);
		p_atm_ctx->ctx_atm_stats.aal5_tx_dropped++;
		p_atm_pvc->pvc_atm_stats.aal5_tx_dropped++;
	}
	else
	{
		p_atm_ctx->ctx_atm_stats.aal5_tx_pkts++;
		p_atm_ctx->ctx_atm_stats.aal5_tx_bytes += p_skb->len;
		p_atm_pvc->pvc_atm_stats.aal5_tx_pkts++;
		p_atm_pvc->pvc_atm_stats.aal5_tx_bytes += p_skb->len;
		p_atm_pvc->prio_tx_packets[prio]++;
	}

	if (p_atm_vcc->stats)
		atomic_inc(&p_atm_vcc->stats->tx);

	return 0;
}

DSL_DP_STATIC int dp_atm_ppe_send_oam(
	struct atm_vcc *p_atm_vcc,
	void *p_cell,
	int flags)
{
#if 1
	int vid, qid, mpoa_pt, mpoa_type;
	unsigned int pvc_idx,  pvc_tmp, prio;
	dp_subif_t dp_subif;
	struct sk_buff *p_skb = NULL;
	struct dsl_dp_uni_cell_header *p_cell_hdr = (struct dsl_dp_uni_cell_header *)p_cell;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = NULL;
	struct dsl_dp_atm_port_s *p_atm_port = NULL;
	struct dsl_dp_atm_pvc_s *p_atm_pvc = NULL;

	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_XMIT);

	DSL_DP_PTR_CHECK_RETURN(p_atm_vcc, -EINVAL, "p_atm_vcc invalid", __func__);
	DSL_DP_PTR_CHECK_RETURN(p_cell, -EINVAL, "p_cell invalid", __func__);
	if (p_atm_vcc->qos.aal != ATM_AAL5)
	{
		pr_err("DSL_DP_ATM(%s) - AAL protocol invalid (not AAL5)\n", __func__);
		return  -EPROTONOSUPPORT;
	}
	DSL_DP_PTR_CHECK_RETURN(p_atm_vcc->dev, -EINVAL, "p_atm_vcc, missing ATM dev", __func__);
	DSL_DP_PTR_CHECK_RETURN(p_atm_vcc->dev->dev_data, -EINVAL, "p_atm_vcc->dev, missing ctx ptr", __func__);

	p_plat_ctx = p_atm_vcc->dev->dev_data;
	p_atm_ctx = &p_plat_ctx->atm_ctx;

	/* check cfg:
	   - cfg-state == RUN
	   - tc mode == ATM */
	if (   (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode_atm)
	    || (DSL_DP_CFG_STATE_GET(p_plat_ctx) != e_cfg_state_dev_run) )
	{
		pr_err("DSL_DP_ATM(%s) - cfg invalid (cfg_state=%d: tc_mode=%d)\n",
			__func__, DSL_DP_CFG_STATE_GET(p_plat_ctx),
			DSL_DP_DEV_TC_MODE_GET(p_plat_ctx));
		return -EACCES;
	}

	/* dump_oam_cell(cell, 0); */
	pvc_idx = dp_atm_pvc_find__vpivci(p_atm_ctx, p_cell_hdr->vpi, p_cell_hdr->vci);
	pvc_tmp = dp_atm_pvc_find__vpi(p_atm_ctx, p_cell_hdr->vpi);
	if (  (   (p_cell_hdr->pti == ATM_PTI_SEGF5 || p_cell_hdr->pti == ATM_PTI_E2EF5)
	       && (!DSL_DP_ATM_PVC_ID_ISVALID(pvc_idx)))
	    ||(   (p_cell_hdr->vci == 0x03 || p_cell_hdr->vci == 0x04)
	       && (!DSL_DP_ATM_PVC_ID_ISVALID(pvc_tmp))))
	{
		pr_err("DSL_DP_ATM(%s) - Cell not match (pti=%d, vpi=%d, vci=%d)\n",
			__func__, p_cell_hdr->pti, p_cell_hdr->vpi, p_cell_hdr->vci);
		return -EINVAL;
	}

	/* find connnection
	   - error: do statistics */
	pvc_idx = dp_atm_pvc_find__vcc(p_atm_ctx, p_atm_vcc);
	if (!DSL_DP_ATM_PVC_ID_ISVALID(pvc_idx))
	{
		pr_err("DSL_DP_ATM(%s) - ATM VCC not found (pvc_idx=%d, VPI/VCI=%d/%d)\n",
			__func__, pvc_idx, p_atm_vcc->vpi, p_atm_vcc->vci);
		return -EINVAL;
	}
	p_atm_pvc = &p_atm_ctx->atm_pvc[pvc_idx];
	p_atm_port = &p_atm_ctx->atm_port[p_atm_pvc->atm_port];

	/* check showtime
	   - error: do statistics */
	if (1/* check showtime */)
	{
		pr_err("DSL_DP_ATM(%s) - line not in showtime (pvc_idx=%d, VPI/VCI=%d/%d)\n",
			__func__, pvc_idx, p_atm_vcc->vpi, p_atm_vcc->vci);
		return -EIO;
	}


	mpoa_pt = 1;
	mpoa_type = 0; /* Ignore by FW if mpoa_pt set */
	prio = DSL_DP_ATM_PRIO_Q_NUM - 1 /* ToDo - global config: oam_prio */;
	vid = p_atm_pvc->subif_id;
	qid = p_atm_pvc->prio_queue_map[prio];
	dp_subif.subif = (vid & (~0x7f)) |
		DSL_DP_ATM_DESC_SUBIF_ID(qid, mpoa_pt, mpoa_type);

	p_skb = (struct sk_buff *)dp_atm_alloc_tx_skb(DSL_DP_ATM_MAX_DATA_LEN);
	if (p_skb == NULL)
	{
		pr_err("DSL_DP_ATM(%s) - allocate cbm buffer fail\n", __func__);
		return -ENOMEM;
	}

	/*  copy data   */
	skb_put(p_skb, DSL_DP_ATM_CELL_SIZE);
	dpos_memcpy(p_skb->data, p_cell, DSL_DP_ATM_CELL_SIZE);
	/* SET SUBIFID */
	p_skb->DW0 = (p_skb->DW0 & ~0x7FFF) | dp_subif.subif;
	p_skb->dev = p_atm_pvc->p_net_dev;

	/* tc_dbg(priv->tc_priv, MSG_TX, "conn: %d, dev name: %s, qid: 0x%x len:%d\n",
		conn, skb->dev->name, dp_id.subif, skb->len); */

	/* ToDo_ clarify, who creates the net device ? */
	if (drv_dsl_dp_dplib_send(
		p_plat_ctx, p_atm_ctx->p_net_dev,
		p_skb, qid, e_pkt_type_atm_oam) < 0)
	{
		pr_err("DSL_DP_ATM(%s) - send failed (pvc_idx=%d, VPI/VCI=%d/%d)\n",
			__func__, pvc_idx, p_atm_vcc->vpi, p_atm_vcc->vci);
		p_atm_ctx->ctx_atm_stats.oam_tx_dropped++;
		p_atm_pvc->pvc_atm_stats.oam_tx_dropped++;
	}
	else
	{
		p_atm_ctx->ctx_atm_stats.oam_tx_pkts++;
		p_atm_ctx->ctx_atm_stats.oam_tx_bytes += p_skb->len;
		p_atm_pvc->pvc_atm_stats.oam_tx_pkts++;
		p_atm_pvc->pvc_atm_stats.oam_tx_bytes += p_skb->len;
	}

	return 0;
#else
	int vid, qid, mpoa_pt, mpoa_type;
	struct uni_cell_header *cell_header = (struct uni_cell_header *)cell;
	struct atm_priv *priv = g_atm_tc;
	struct sk_buff *skb;
	unsigned int conn;
	dp_subif_t dp_id;

	if (!vcc)
		return -EINVAL;

	if (!showtime_stat(priv->tc_priv)) {
		tc_dbg(priv->tc_priv, MSG_TX, "ATM not in showtime\n");
		return -EIO;
	}

	/* dump_oam_cell(cell, 0); */
	if (((cell_header->pti == ATM_PTI_SEGF5 ||
		cell_header->pti == ATM_PTI_E2EF5)
		&& !conn_valid(find_vpivci(cell_header->vpi, cell_header->vci)))
		|| ((cell_header->vci == 0x03 || cell_header->vci == 0x04)
		&& !conn_valid(find_vpi(cell_header->vpi)))) {

		tc_err(priv->tc_priv, MSG_TX, "Cell pti/vpi/vci not match: %d/%d/%d\n",
			cell_header->pti, cell_header->vpi, cell_header->vci);
		return -EINVAL;
	}

	/*  find queue ID   */
	conn = find_vcc(vcc);
	if (!conn_valid(conn)) {
		tc_err(priv->tc_priv, MSG_TX,
			"VCC is not invalid: VPI/VCI: %d/%d\n",
			vcc->vpi, vcc->vci);
		return -EINVAL;
	}
	mpoa_pt = 1;
	mpoa_type = 0; /* Ignore by FW  */
	qid = priv->conn[conn].prio_queue_map[priv->tc_priv->param.oam_prio];
	vid = priv->conn[conn].subif_id;
	dp_id.subif = (vid & (~0x7f)) |
		ATM_DESC_SUBIF_ID(qid, mpoa_pt, mpoa_type);

	/*  allocate sk_buff    */
	skb = (struct sk_buff *)alloc_skb_tx(MAX_DATA_LEN);
	if (skb == NULL) {
		tc_err(priv->tc_priv, MSG_TX,
				"%s: allocate cbm buffer fail\n", __func__);
		return -ENOMEM;
	}

	/*  copy data   */
	skb_put(skb, DSL_DP_ATM_CELL_SIZE);
	memcpy(skb->data, cell, DSL_DP_ATM_CELL_SIZE);
	/* SET SUBIFID */
	skb->DW0 = (skb->DW0 & ~0x7FFF) | dp_id.subif;
	skb->dev = priv->conn[conn].dev;

	tc_dbg(priv->tc_priv, MSG_TX, "conn: %d, dev name: %s, qid: 0x%x len:%d\n",
		conn, skb->dev->name, dp_id.subif, skb->len);
	if (priv->tc_priv->tc_ops.send(priv->dev,
			skb, qid, ATM_OAM_PKT) == 0) {
		priv->stats.oam_tx_pkts++;
		priv->stats.oam_tx_bytes += skb->len;
		priv->conn[conn].stats.oam_tx_pkts++;
		priv->conn[conn].stats.oam_tx_bytes += skb->len;
	} else {
		priv->stats.oam_tx_dropped++;
		priv->conn[conn].stats.oam_tx_dropped++;
	}

	return 0;
#endif
}

DSL_DP_STATIC int dp_atm_ppe_change_qos(
	struct atm_vcc *p_atm_vcc,
	struct atm_qos *p_atm_qos,
	int flags)
{
	unsigned int pvc_idx;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = NULL;
	struct dsl_dp_atm_port_s *p_atm_port = NULL;
	struct dsl_dp_atm_pvc_s *p_atm_pvc = NULL;

	DSL_DP_FCT_TRACE;

	DSL_DP_PTR_CHECK_RETURN(p_atm_vcc, -EINVAL, "p_atm_vcc invalid", __func__);
	DSL_DP_PTR_CHECK_RETURN(p_atm_qos, -EINVAL, "p_atm_qos invalid", __func__);
	DSL_DP_PTR_CHECK_RETURN(p_atm_vcc->dev, -EINVAL, "p_atm_vcc, missing ATM dev", __func__);
	DSL_DP_PTR_CHECK_RETURN(p_atm_vcc->dev->dev_data, -EINVAL, "p_atm_vcc->dev, missing ctx ptr", __func__);

	p_plat_ctx = p_atm_vcc->dev->dev_data;
	p_atm_ctx = &p_plat_ctx->atm_ctx;

	pvc_idx = dp_atm_pvc_find__vcc(p_atm_ctx, p_atm_vcc);
	if (!DSL_DP_ATM_PVC_ID_ISVALID(pvc_idx))
	{
		pr_err("DSL_DP_ATM(%s) - ATM VCC not found (pvc_idx=%d, VPI/VCI=%d/%d)\n",
			__func__, pvc_idx, p_atm_vcc->vpi, p_atm_vcc->vci);
		return -EINVAL;
	}
	p_atm_pvc = &p_atm_ctx->atm_pvc[pvc_idx];
	p_atm_pvc = &p_atm_ctx->atm_pvc[pvc_idx];
	p_atm_port = &p_atm_ctx->atm_port[p_atm_pvc->atm_port];

	/* set_qsb((struct atm_priv *)vcc->dev->dev_data, vcc, qos, conn); */
	(void)dp_atm_set_qsb(p_atm_ctx, p_atm_pvc, p_atm_vcc, p_atm_qos);

	return 0;
}

static struct atmdev_ops g_dsl_dp_ppe_atm_ops = {
	.owner =	THIS_MODULE,
	.open =		dp_atm_ppe_open /* ppe_open */,
	.close =	dp_atm_ppe_close /* ppe_close */,
	.ioctl =	dp_atm_ppe_ioctl,
	.send =		dp_atm_ppe_send,
	.send_oam =	dp_atm_ppe_send_oam,
	.change_qos =	dp_atm_ppe_change_qos,
};


/* === Local Functions =================
*/

DSL_DP_STATIC void dp_atm_frame_encapsulate(
	struct dsl_dp_atm_pvc_s *p_atm_pvc,
	struct sk_buff *p_skb)
{
	unsigned int proto_type;
	int mpoa_type, mpoa_mode;

	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_RECV);

	mpoa_type = p_atm_pvc->mpoa_type;
	mpoa_mode = p_atm_pvc->mpoa_mode;

	/* ETH packet, need recover ATM encapsulation  */
	if (mpoa_mode)
	{
		/*  LLC */
		switch (mpoa_type)
		{
		case e_mpoa_type_eoa_wo_fcs:
			skb_push(p_skb, 10);
			((u32 *)p_skb->data)[0] = 0xAAAA0300;
			((u32 *)p_skb->data)[1] = 0x80C20007;
			((u16 *)p_skb->data)[4] = 0x0000;
			break;

		case e_mpoa_type_eoa_w_fcs:
			skb_push(p_skb, 10);
			((u32 *)p_skb->data)[0] = 0xAAAA0300;
			((u32 *)p_skb->data)[1] = 0x80C20001;
			((u16 *)p_skb->data)[4] = 0x0000;
			break;

		case e_mpoa_type_pppoa:
			proto_type = ntohs(*(u16 *)(p_skb->data + 12));
			switch (proto_type)
			{
			case 0x0800:
				proto_type = 0x0021;
				break;
			case 0x86DD:
				proto_type = 0x0057;
				break;
			}
			skb_pull(p_skb, ETH_HLEN - 6);
			((u32 *)p_skb->data)[0] = 0xFEFE03CF;
			((u16 *)p_skb->data)[2] = (u16)proto_type;
			break;

		case e_mpoa_type_ipoa:
			skb_pull(p_skb, ETH_HLEN - 8);
			((u32 *)p_skb->data)[0] = 0xAAAA0300;
			((u16 *)p_skb->data)[2] = 0x0000;
			break;
		}
	}
	else
	{
		/*  VC-mux  */
		switch (mpoa_type)
		{
		case e_mpoa_type_eoa_wo_fcs:
			skb_push(p_skb, 2);
			*(u16 *)p_skb->data = 0x0000;
			break;

		case e_mpoa_type_eoa_w_fcs:
			skb_push(p_skb, 2);
			*(u16 *)p_skb->data = 0x0000;
			break;

		case e_mpoa_type_pppoa:
			proto_type = ntohs(*(u16 *)(p_skb->data + 12));
			switch (proto_type) {
			case 0x0800:
				proto_type = 0x0021;
				break;
			case 0x86DD:
				proto_type = 0x0057;
				break;
			}
			skb_pull(p_skb, ETH_HLEN - 2);
			*(u16 *)p_skb->data = (u16)proto_type;
			break;
		case e_mpoa_type_ipoa:
			skb_pull(p_skb, ETH_HLEN);
			break;
		}
	}

	if (DSL_DP_SETUP_CNTRL_NETDEV_BUF_ISSET &&
	    DSL_DP_SETUP_CNTRL_NETDEV_RECV_ISSET)
		{drv_dsl_dplib_net_dev_skb_trace(p_skb, "RECV");}

	return;
}

/* ATM receive function (atm_push)
   Used by the DP library (see: dp_register_dev())
*/
DSL_DP_STATIC void dp_atm_dplib_callback_atm_rx_fct(
	struct net_device *p_net_dev_rx__not_used,
	struct sk_buff *p_skb)
{
	unsigned int dev_num = 0, pvc_id;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = NULL;
	struct dsl_dp_atm_pvc_s *p_atm_pvc = NULL;
	struct atm_vcc *p_atm_vcc = NULL;

	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_RECV);

	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
		{return;}
	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode_atm)
		{return;}

	p_atm_ctx = &p_plat_ctx->atm_ctx;
	pvc_id = dp_atm_pvc_id_get(p_skb);
	skb_pull(p_skb, DSL_DP_PMAC_SIZE);
	if (unlikely(!DSL_DP_ATM_PVC_ID_ISVALID(pvc_id)))
	{
		pr_err("DSL_DP_ATM(%s): connection pvc_id=%d invalid\n", __func__, pvc_id);
		dev_kfree_skb_any(p_skb);
		return;
	}
	if (unlikely((p_atm_ctx->atm_pvc[pvc_id].p_atm_vcc == NULL)
		|| ((p_atm_ctx->pvc_tbl & BIT(pvc_id)) == 0)))
	{
		pr_err("DSL_DP_ATM(%s): connection pvc_id=%d not open\n", __func__, pvc_id);
		dev_kfree_skb_any(p_skb);
		return;
	}

#if 0
	/* For testing - drop packet */
	if (0)
	{
		pr_err("DSL_DP_ATM(%s): connection pvc_id=%d - drop packet\n", __func__, pvc_id);
		dev_kfree_skb_any(p_skb);
		return;
	}
#endif

	p_atm_pvc = &p_atm_ctx->atm_pvc[pvc_id];
	p_atm_vcc = p_atm_pvc->p_atm_vcc;
	if (atm_charge(p_atm_vcc, p_skb->truesize))
	{
		if (p_atm_vcc->stats)
			{atomic_inc(&p_atm_vcc->stats->rx);}

		DSL_DP_ATM_LOCK_GET(p_atm_ctx);
		if (p_atm_vcc->qos.aal == ATM_AAL5)
		{
			p_atm_ctx->ctx_atm_stats.aal5_rx_pkts++;
			p_atm_ctx->ctx_atm_stats.aal5_rx_bytes += p_skb->len;
			p_atm_pvc->pvc_atm_stats.aal5_rx_pkts++;
			p_atm_pvc->pvc_atm_stats.aal5_rx_bytes += p_skb->len;
		}
		else
		{
			p_atm_ctx->ctx_atm_stats.aal5_rx_errors++;
		}
		p_atm_pvc->access_time = current_kernel_time();
		DSL_DP_ATM_LOCK_RELEASE(p_atm_ctx);

		ATM_SKB(p_skb)->vcc = p_atm_vcc;
		dp_atm_frame_encapsulate(p_atm_pvc, p_skb);
		p_atm_vcc->push(p_atm_vcc, p_skb);
	}
	else
	{
		pr_err("DSL_DP_ATM(%s): connection pvc_id=%d inactive\n", __func__, pvc_id);
		if (p_atm_vcc->stats)
			{atomic_inc(&p_atm_vcc->stats->rx_drop);}

		DSL_DP_ATM_LOCK_GET(p_atm_ctx);
		if (p_atm_vcc->qos.aal == ATM_AAL5)
			{p_atm_ctx->ctx_atm_stats.aal5_rx_dropped++;}
		p_atm_pvc->pvc_atm_stats.aal5_rx_dropped++;
		DSL_DP_ATM_LOCK_RELEASE(p_atm_ctx);

		dev_kfree_skb_any(p_skb);
	}

	return;
}

/* ATM QID get function (atm_get_qid_by_vcc)
   Used by the DP library (see: dp_register_dev())
*/
DSL_DP_STATIC int dp_atm_dplib_callback_atm_get_qid_by_vcc_fct(
	struct net_device *p_net_dev,
	struct sk_buff *p_skb,
	struct atm_vcc *p_atm_vcc,
	uint32_t flags)
{
	unsigned int dev_num = 0, pvc_id;
	int qid, mpoa_type, mpoa_pt, prio;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = NULL;
	struct dsl_dp_atm_pvc_s *p_atm_pvc = NULL;

	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_RXTX);

	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
		{return -EINVAL;}
	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode_atm)
		{return -EINVAL;}

	/* ToDo - clarify atm_lock */
	if (p_skb)
	{
		prio = p_skb->priority < DSL_DP_ATM_PRIO_Q_NUM ?
			p_skb->priority : DSL_DP_ATM_PRIO_Q_NUM - 1;
	}
	else
	{
		prio = 0;
	}

	p_atm_ctx = &p_plat_ctx->atm_ctx;
	pvc_id = dp_atm_pvc_find__vcc(p_atm_ctx, p_atm_vcc);
	if (unlikely(!DSL_DP_ATM_PVC_ID_ISVALID(pvc_id)))
	{
		pr_err("DSL_DP_ATM(%s): connection pvc_id=%d invalid\n", __func__, pvc_id);
		return -ENODEV;
	}
	p_atm_pvc = &p_atm_ctx->atm_pvc[pvc_id];

	qid = p_atm_pvc->prio_queue_map[prio];
	mpoa_type = p_atm_pvc->mpoa_type;
	mpoa_pt = 0;
	qid = p_atm_pvc->subif_id | DSL_DP_ATM_DESC_SUBIF_ID(qid, mpoa_pt, mpoa_type);

	return qid;
}

#endif	/* #if (DRV_DSL_DP_SUPPORT_ATM == 1) */


/* === Global API =================
*/

/* DP Cfg Startup - setup const ATM values */
int dsl_dp_cfg_startup__atm_const(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
#if (DRV_DSL_DP_SUPPORT_ATM == 1)
	int i;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = &p_plat_ctx->atm_ctx;

	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode_atm)
		{return 0;}
	DSL_DP_FCT_TRACE;

	for (i = 0; i <DSL_DP_ATM_PORT_NUMBER; i++)
	{
		p_atm_ctx->atm_port[i].tx_max_cell_rate = DSL_DP_ATM_DEF_CELL_RATE;
	}

	return 0;
#else
	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode_atm)
		{return 0;}
	DSL_DP_FCT_TRACE;

	/* error - ATM not built int */
	return -1;
#endif	/* #if (DRV_DSL_DP_SUPPORT_ATM == 1) */
}

/* DP Cfg Shutdown - release const ATM values */
int dsl_dp_cfg_shutdown__atm_const(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
#if (DRV_DSL_DP_SUPPORT_ATM == 1)
	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode_atm)
		{return 0;}
	DSL_DP_FCT_TRACE;

	/* Cleanup ATM const values
	*/

	return 0;
#else
	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode_atm)
		{return 0;}
	DSL_DP_FCT_TRACE;

	/* error - ATM not built int */
	return -1;
#endif	/* #if (DRV_DSL_DP_SUPPORT_ATM == 1) */
}

/* DP Cfg Startup - setup dynamic ATM values */
int dsl_dp_cfg_startup__atm_dynamic(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
#if (DRV_DSL_DP_SUPPORT_ATM == 1)
	int retval = 0, i;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = &p_plat_ctx->atm_ctx;
	struct dsl_dp_atm_port_s *p_atm_port = NULL;

	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode_atm)
		{return 0;}
	DSL_DP_FCT_TRACE;

	for (i = 0; i <DSL_DP_ATM_PORT_NUMBER; i++)
	{
		struct device *p_dev = NULL;

		if (p_atm_ctx->atm_port[i].p_atm_dev)
			{continue;}

		p_dev = dsl_dp_device_get(DSL_DP_DEV_NUM_GET(p_plat_ctx));
		p_atm_port = &p_atm_ctx->atm_port[i];

		pr_err("DSL_DP_ATM(%s): [%02d] atm_dev_register(%s, <%s>, ...)\n",
			__func__, i, g_drv_dsl_dp_atm_dev_name,
			(p_dev == NULL) ? "NULL" : "parent");

		p_atm_port->p_atm_dev = atm_dev_register(
				g_drv_dsl_dp_atm_dev_name,
				dsl_dp_device_get(DSL_DP_DEV_NUM_GET(p_plat_ctx)),
				&g_dsl_dp_ppe_atm_ops, -1, NULL);
		if (!p_atm_port->p_atm_dev)
		{
			pr_err("DSL_DP_ATM(%s): ATM device[%02d] registration failed\n",
				__func__, i);
			retval = -EIO;
			break;
		}
		p_atm_port->p_atm_dev->ci_range.vpi_bits = 8;
		p_atm_port->p_atm_dev->ci_range.vci_bits = 16;
		/* assume 3200 cell rate before get real information */
		p_atm_port->p_atm_dev->link_rate = DSL_DP_ATM_DEF_CELL_RATE;
		p_atm_port->p_atm_dev->dev_data = p_plat_ctx /* ToDo: clarify atm_priv */;
		p_atm_port->p_atm_dev->phy_data = (void *)(unsigned long)i;
	}

	if (retval != 0)
	{
		pr_err("DSL_DP_ATM(%s): ATM device registration failed\n", __func__);
		(void)dsl_dp_cfg_shutdown__atm_dynamic(p_plat_ctx);

		return retval;
	}

	(void)dsl_dp_atm_mpoa_register();

	return retval;
#else
	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode_atm)
		{return 0;}
	DSL_DP_FCT_TRACE;

	/* error - ATM not built int */
	return -1;
#endif	/* #if (DRV_DSL_DP_SUPPORT_ATM == 1) */
}

/* DP Cfg Shutdown - release dynamic ATM values */
int dsl_dp_cfg_shutdown__atm_dynamic(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
#if (DRV_DSL_DP_SUPPORT_ATM == 1)
	int i;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = &p_plat_ctx->atm_ctx;
	unsigned int pvc_idx;

	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode_atm)
		{return 0;}

	DSL_DP_FCT_TRACE;

	/* UGW_SW-52904: if subif was't closed yet, do so */
	for (pvc_idx = 0; pvc_idx < DSL_DP_ATM_PVC_NUMBER; pvc_idx++)
	{
		if (!(p_atm_ctx->pvc_tbl & BIT(pvc_idx)))
		{
			struct dsl_dp_atm_pvc_s *p_atm_pvc = &p_atm_ctx->atm_pvc[pvc_idx];

			if (p_atm_pvc->p_atm_vcc)
				dp_atm_ppe_close(p_atm_pvc->p_atm_vcc);
			/*p_atm_pvc->atm_port = (unsigned int)p_atm_vcc->dev->phy_data;*/
		}
	}

	(void)dsl_dp_atm_mpoa_unregister();

	for (i = 0; i <DSL_DP_ATM_PORT_NUMBER; i++)
	{
		if (p_atm_ctx->atm_port[i].p_atm_dev)
		{
			atm_dev_deregister(p_atm_ctx->atm_port[i].p_atm_dev);
			p_atm_ctx->atm_port[i].p_atm_dev = NULL;
		}
	}

	return 0;

#else
	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode_atm)
		{return 0;}
	DSL_DP_FCT_TRACE;

	/* error - ATM not built int */
	return -1;
#endif	/* #if (DRV_DSL_DP_SUPPORT_ATM == 1) */
}

/* DP Cfg Startup - write ATM values */
int dsl_dp_cfg_startup__atm_write(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
#if (DRV_DSL_DP_SUPPORT_ATM == 1)
	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode_atm)
		{return 0;}

	DSL_DP_FCT_TRACE;

	/* Write ATM values
	*/

	return 0;
#else
	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode_atm)
		{return 0;}
	DSL_DP_FCT_TRACE;

	/* error - ATM not built int */
	return -1;
#endif	/* #if (DRV_DSL_DP_SUPPORT_ATM == 1) */
}

/* DP Cfg Shutdown - reset ATM values */
int dsl_dp_cfg_shutdown__atm_write(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
#if (DRV_DSL_DP_SUPPORT_ATM == 1)
	DSL_DP_FCT_TRACE;

	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode_atm)
		{return 0;}

	/* Reset ATM values
	*/

	return 0;
#else
	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) != e_tc_mode_atm)
		{return 0;}
	DSL_DP_FCT_TRACE;

	/* error - ATM not built int */
	return -1;
#endif	/* #if (DRV_DSL_DP_SUPPORT_ATM == 1) */
}

#if (DRV_DSL_DP_SUPPORT_ATM == 1)
/*
  TC Mode ATM: the corresponding net device is search from the open ATM connections
  --> no ned_dev check necessary
*/
int dsl_dp_dplib_callback__atm_rx_fn(
	struct net_device *p_rx_net_dev,
	struct net_device *p_tx_net_dev,
	struct sk_buff *p_skb,
	int len)
{
#if (DRV_DSL_DP_SUPPORT_ATM == 1)
	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_RECV);

	if (p_skb &&
	    DSL_DP_SETUP_CNTRL_NETDEV_RAW_ISSET &&
	    DSL_DP_SETUP_CNTRL_NETDEV_RECV_ISSET)
		{drv_dsl_dplib_net_dev_skb_trace(p_skb, "RECV RAW");}

	if (!p_skb) {
		return -1;
	}
	dp_atm_dplib_callback_atm_rx_fct(p_rx_net_dev, p_skb);

	return 0;
#else
	DSL_DP_FCT_TRACE;

	/* error - ATM not built int */
	return -1;
#endif	/* #if (DRV_DSL_DP_SUPPORT_ATM == 1) */
}

int dsl_dp_dplib_callback__atm_netif_subifid_fn(
	struct net_device *p_net_dev,
	struct sk_buff *p_skb,
	void *p_subif_data,
	unsigned char dst_mac[DSL_DP_MAX_ETH_ALEN],
	dp_subif_t *p_dp_subif,
	uint32_t flags)
{
#if (DRV_DSL_DP_SUPPORT_ATM == 1)
	int qid;

	DSL_DP_FCT_TRACE;

	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_RXTX);
	DSL_DP_PTR_CHECK_RETURN(p_net_dev, -EINVAL, "p_net_dev invalid", __func__);
	DSL_DP_PTR_CHECK_RETURN(p_subif_data, -EINVAL, "p_subif_data (atm_vcc) invalid", __func__);

	qid = dp_atm_dplib_callback_atm_get_qid_by_vcc_fct(
		p_net_dev, p_skb, (struct atm_vcc *)p_subif_data, flags);
	if (qid < 0)
		{return qid;}

	p_dp_subif->subif = qid;

	return 0;

#else
	DSL_DP_FCT_TRACE;

	/* error - ATM not built int */
	return -1;
#endif	/* #if (DRV_DSL_DP_SUPPORT_ATM == 1) */
}
#endif	/* #if (DRV_DSL_DP_SUPPORT_ATM == 1) */


/* DP Cfg Line state - showtime enter (ATM)
   - update TX link data rates
   - set QSB (Queue Scheduler Block)
   - ATM signal change

*/
int dsl_dp_line_cfg_showtime_enter__atm(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const unsigned int line_num,
	const unsigned int atm_port_num,
	const unsigned int tx_data_rate)
{
#if (DRV_DSL_DP_SUPPORT_ATM == 1)
	int retval;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = &p_plat_ctx->atm_ctx;

	DSL_DP_FCT_TRACE;

	if (!DSL_DP_ATM_PORT_ID_ISVALID(atm_port_num))
	{
		pr_err("DSL_DP_ATM(%s): atm_port_num=%d invalid (max=%d)\n",
			__func__, atm_port_num, DSL_DP_ATM_PORT_NUMBER);
		return -1;
	}
	if (DSL_DP_LINE_NUM_CHECK(line_num) != line_num)
	{
		pr_err("DSL_DP_ATM(%s): line_num=%d invalid (max=%d)\n",
			__func__, atm_port_num, DSL_DP_MAX_LINES);
		return -1;
	}


	if (p_plat_ctx->line_info[line_num].line_state == 1)
	{
		DSL_DP_TRACE_MISC(("DSL_DP(%s) - line_num=%d already in showtime\n",
			__func__, line_num));
		return 0;
	}

#if 0
	/* QSB setup */
	for (i = 0; i < pvc_num(); i++)
		if ((priv->pvc_tbl & BIT(i)) && priv->conn[i].vcc != NULL)
			set_qsb(priv, priv->conn[i].vcc, &priv->conn[i].vcc->qos, i);
#endif

	if (p_atm_ctx->atm_port[atm_port_num].atm_dev_cfg_state == 0)
	{
		DSL_DP_TRACE_MISC(("DSL_DP(%s): sig found - "
			"line_num=%d, atm_port_num=%d, tx_data_rate=%d, atm_dev_cfg_state=%d\n",
			__func__, line_num, atm_port_num, tx_data_rate,
			p_atm_ctx->atm_port[atm_port_num].atm_dev_cfg_state));
		atm_dev_signal_change(
			p_atm_ctx->atm_port[atm_port_num].p_atm_dev,
			ATM_PHY_SIG_FOUND);
		p_atm_ctx->atm_port[atm_port_num].tx_max_cell_rate = tx_data_rate;
		p_atm_ctx->atm_port[atm_port_num].atm_dev_cfg_state = 1;
	}

	if ((retval = dp_drv_fw_msg_send__pmi_cb_traffic_ctrl(
			p_plat_ctx, line_num, 1 /* enable */, 0)) < 0)
	{
		pr_err("DSL_DP(%s): "
			"send fw msg TRAFFIC_CTRL failed <Line[%d]> (ret=%d)\n",
			__func__, DSL_DP_DEV_NUM_GET(p_plat_ctx), retval);
	}

	p_plat_ctx->line_info[line_num].line_state = 1;

	return 0;
#else
	DSL_DP_FCT_TRACE;

	/* error - ATM not built int */
	return -1;
#endif	/* #if (DRV_DSL_DP_SUPPORT_ATM == 1) */
}

/* DP Cfg Line state - showtime exit (ATM)
   - ATM signal change
*/
int dsl_dp_line_cfg_showtime_exit__atm(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const unsigned int line_num,
	const unsigned int atm_port_num)
{
#if (DRV_DSL_DP_SUPPORT_ATM == 1)
	int retval;
	u32 i, showtime = 0;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = &p_plat_ctx->atm_ctx;

	DSL_DP_FCT_TRACE;

	if (!DSL_DP_ATM_PORT_ID_ISVALID(atm_port_num))
	{
		pr_err("DSL_DP_ATM(%s): atm_port_num=%d invalid (max=%d)\n",
			__func__, atm_port_num, DSL_DP_ATM_PORT_NUMBER);
		return -1;
	}
	if (DSL_DP_LINE_NUM_CHECK(line_num) != line_num)
	{
		pr_err("DSL_DP_ATM(%s): line_num=%d invalid (max=%d)\n",
			__func__, atm_port_num, DSL_DP_MAX_LINES);
		return -1;
	}

	DSL_DP_TRACE_MISC(("DSL_DP(%s): "
		"line_num=%d, atm_port_num=%d, atm_dev_cfg_state=%d\n",
		__func__, line_num, atm_port_num,
		p_atm_ctx->atm_port[atm_port_num].atm_dev_cfg_state));


	if (p_plat_ctx->line_info[line_num].line_state == 1)
	{
		if ((retval = dp_drv_fw_msg_send__pmi_cb_traffic_ctrl(
				p_plat_ctx, line_num, 0 /* disable */, 0)) < 0)
		{
			pr_err("DSL_DP(%s): "
				"send fw msg TRAFFIC_CTRL failed <Line[%d]> (ret=%d)\n",
				__func__, DSL_DP_DEV_NUM_GET(p_plat_ctx), retval);
		}
	}

	p_plat_ctx->line_info[line_num].line_state = 0;
	for (i = 0; i < DSL_DP_MAX_LINES; i++)
	{
		DSL_DP_TRACE_MISC(("DSL_DP(%s): line_info[%d].line_state=%d\n",
			__func__, i, p_plat_ctx->line_info[i].line_state));
		showtime += p_plat_ctx->line_info[i].line_state;
	}

	if ((showtime == 0) && p_atm_ctx->atm_port[atm_port_num].atm_dev_cfg_state)
	{
		DSL_DP_TRACE_MISC(("DSL_DP(%s): sig lost - showtime=%d, atm_dev_cfg_state=%d\n",
			__func__, showtime, p_atm_ctx->atm_port[atm_port_num].atm_dev_cfg_state));

		/* no line in showtime --> unregister and close */
		atm_dev_signal_change(
			p_atm_ctx->atm_port[atm_port_num].p_atm_dev, ATM_PHY_SIG_LOST);
		p_atm_ctx->atm_port[atm_port_num].atm_dev_cfg_state = 0;
	}

	return 0;
#else
	DSL_DP_FCT_TRACE;

	/* error - ATM not built int */
	return -1;
#endif	/* #if (DRV_DSL_DP_SUPPORT_ATM == 1) */
}


int dsl_dp_net_dev_atm_prio_get(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const unsigned int n_queues,
	unsigned int *p_queue_map)
{
#if (DRV_DSL_DP_SUPPORT_ATM == 1)
	static unsigned int trace_pvc_id = 0;

	unsigned int i;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = &p_plat_ctx->atm_ctx;
	struct dsl_dp_atm_pvc_s *p_atm_pvc = NULL;

	DSL_DP_FCT_TRACE;

	if (n_queues > DSL_DP_ATM_PRIO_Q_NUM)
	{
		pr_err("DSL_DP(%s) - invalid num of queues = %d\n",
			__func__, n_queues);
		return -EINVAL;
	}

	for (i = trace_pvc_id; i < DSL_DP_ATM_PVC_NUMBER; i++)
	{
		if ((p_atm_ctx->pvc_tbl & BIT(i)) &&
		    (p_atm_ctx->atm_pvc[i].p_atm_vcc != NULL))
			{break;}
	}
	if (!DSL_DP_ATM_PVC_ID_ISVALID(i))
	{
		pr_err("DSL_DP(%s) - no remaining pvc_id found (last=%d), restart at 0\n",
			__func__, trace_pvc_id);
		trace_pvc_id = 0;
		return -EINVAL;
	}
	p_atm_pvc = &p_atm_ctx->atm_pvc[i];

	for (i = 0; i < n_queues; i++)
		{p_queue_map[i] = p_atm_pvc->prio_queue_map[i];}

	return 0;

#else
	DSL_DP_FCT_TRACE;

	/* error - ATM not built int */
	return -1;
#endif	/* #if (DRV_DSL_DP_SUPPORT_ATM == 1) */
}

int dsl_dp_net_dev_atm_prio_set(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const unsigned int n_queues,
	unsigned int *p_queue_map)
{
#if (DRV_DSL_DP_SUPPORT_ATM == 1)
	DSL_DP_FCT_TRACE;

	pr_err("DSL_DP(%s) - not implemented\n",
		__func__);

	return -EINVAL;
#else
	DSL_DP_FCT_TRACE;

	/* error - ATM not built int */
	return -1;
#endif	/* #if (DRV_DSL_DP_SUPPORT_ATM == 1) */
}


extern void (*atm_hook_mpoa_setup)(struct atm_vcc *, int,
				int, struct net_device *);

int dsl_dp_atm_mpoa_register(void)
{
#if (DRV_DSL_DP_SUPPORT_ATM == 1)
	DSL_DP_FCT_TRACE;

	atm_hook_mpoa_setup = dp_atm_mpoa_setup;

	return 0;
#else
	DSL_DP_FCT_TRACE;

	/* error - ATM not built int */
	return -1;
#endif	/* #if (DRV_DSL_DP_SUPPORT_ATM == 1) */
}

int dsl_dp_atm_mpoa_unregister(void)
{
#if (DRV_DSL_DP_SUPPORT_ATM == 1)
	DSL_DP_FCT_TRACE;

	atm_hook_mpoa_setup = NULL;

	return 0;
#else
	DSL_DP_FCT_TRACE;

	/* error - ATM not built int */
	return -1;
#endif	/* #if (DRV_DSL_DP_SUPPORT_ATM == 1) */
}


