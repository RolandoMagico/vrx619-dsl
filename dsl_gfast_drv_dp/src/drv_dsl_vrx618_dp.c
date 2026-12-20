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

#define AVM_JZ54433_AVOID_MULTIPLE_SUBIFS (1)
#if AVM_JZ54433_AVOID_MULTIPLE_SUBIFS
#include <linux/spinlock.h>
#endif

#ifdef CONFIG_AVM_PA
#include <avm/pa/avm_pa.h>
#endif

#include "drv_dsl_vrx618_dp_sys_info.h"

#if (DSL_DP_IFACE_UGW_VERS == 8)
#	include <linux/dma/lantiq_dmax.h>
#else
#	include <lantiq_dmax.h>
#	include <net/lantiq_cbm.h>
#endif
#include <linux/ltq_hwmcpy.h>
#include <net/datapath_api.h>
#include <net/lantiq_cbm_api.h>


#include "vrx618_aca_dc_platform_data.h"
#include "vrx618_dsl_pcie_callback_data.h"

#include "drv_dsl_vrx618_dp_config.h"
#include "drv_dsl_vrx618_dp_osmap.h"

#include "drv_dsl_vrx618_dp_reg_defines.h"
#include "drv_dsl_vrx618_dp_if.h"
#include "drv_dsl_vrx618_dp.h"
#include "drv_dsl_vrx618_dp_aca.h"
#include "drv_dsl_vrx618_dp_atm.h"
#include "drv_dsl_vrx618_dp_fw_cfg.h"

#ifdef __GNUC__
#	define DSL_DP_FCT_IS_NOT_USED __attribute__ ((unused))
#else
#	define DSL_DP_FCT_IS_NOT_USED
#endif

#ifdef DSL_DP_STATIC
#	undef DSL_DP_STATIC
#endif

#if defined(DSL_DP_DEBUG) && (DSL_DP_DEBUG == 1)
#	define DSL_DP_STATIC
#else
#	define DSL_DP_STATIC	DSL_DP_STATIC
#endif


/* default 20µs, for emulation scaled up by 1000 */
#define UMT_DEF_PERIOD	20

#define DSL_DP_PTM_FLAGS	(DP_F_FAST_WLAN | DP_F_FAST_DSL)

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
	UMT_DEF_PERIOD,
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
static const char dp_def_macaddr[ETH_ALEN]= {0xAC, 0x9A, 0x96, 0x11, 0x22, 0x33};

/* keeps the PCIe interface data (from the platform device) */
struct dsl_dp_pcie_ep_if_data_s g_drv_dsl_dp_pcie_ep_if_data[DRV_DSL_DP_MAX_PCI_IF];
/* keeps the DSL Datapath driver data */
struct dsl_dp_plat_ctx_s g_dsl_dp_plat_ctx[DRV_DSL_DP_MAX_DEVS];

/* global PMAC config (can be used for startup) */
int g_dp_pmac_cfg_eg = 0;
int g_dp_pmac_cfg_ig = 0;
struct dp_pmac_cfg g_dp_glb_pmac_cfg;

#if AVM_JZ54433_AVOID_MULTIPLE_SUBIFS
static spinlock_t g_lock;
#endif

#define DSL_DP_DESC_DW_SZ		4
#define DSL_DP_DS_DEF_DESC_NUM		1024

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

/* skb port configuration */


/* DSL_DP_SKB_PORT_ID */
#define DSL_DP_SKB_PORT_ID_POS		8
#define DSL_DP_SKB_PORT_ID_MASK		(0xFu << DSL_DP_SKB_PORT_ID_POS)

/* DSL_DP_SKB_PORT_SUBID */
#define DSL_DP_SKB_PORT_SUBID_POS	0
#define DSL_DP_SKB_PORT_SUBID_MASK	(0x7FFFu << DSL_DP_SKB_PORT_SUBID_POS)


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
		p_skb->cloned, atomic_read(&p_skb->users),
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
		p_skb->cloned, atomic_read(&p_skb->users),
		skb_shinfo(p_skb)->nr_frags);
	printk("skb: DW[0-3]: 0x%08x, 0x%08x, 0x%08x, 0x%08x\n",
		p_skb->DW0, p_skb->DW1, p_skb->DW2, p_skb->DW3);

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

DSL_DP_STATIC int dplib_send(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct net_device *p_dev,
	struct sk_buff *p_skb,
	int qid,
	enum dsl_dp_pkt_type_e e_pkt_type)
{
	dp_subif_t dp_subif;
	u32 flags;

	/* DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_XMIT); */
#if (DSL_DP_SUPPORT_FCT_TRACE == 1)
	if (DSL_DP_SETUP_CNTRL_NETDEV_FCT_TRACE_ISSET &&
	    (DSL_DP_SETUP_CNTRL_FLAG_ISSET(DSL_DP_SETUP_CNTRL_NETDEV_XMIT)))
	{
		pr_info("==> DSL_DP: %s() - enter (port_id=%d, qui=%d)\n",
		__func__, p_plat_ctx->port_id, qid);
	}
#endif
	dp_subif.port_id = p_plat_ctx->port_id;
	dp_subif.subif = qid;
	switch(e_pkt_type)
	{
	case e_pkt_type_atm_single:
		flags = 0;
		break;
	case e_pkt_type_ptm_single:
		flags = DP_TX_DSL_FCS;
		break;
	case e_pkt_type_ptm_bonded:
		flags = DP_TX_DSL_FCS;
		break;
	case e_pkt_type_atm_oam:
		flags = DP_TX_OAM;
		break;
	default:
		flags = 0;
		break;
	}
	REG_MASKED_FLAGS_SET(p_skb->DW1, dp_subif.port_id, DSL_DP_SKB_PORT_ID);
	REG_MASKED_FLAGS_SET(p_skb->DW0, qid, DSL_DP_SKB_PORT_SUBID);

	if (DSL_DP_SETUP_CNTRL_NETDEV_BUF_ISSET &&
	    DSL_DP_SETUP_CNTRL_NETDEV_XMIT_ISSET)
		{drv_dsl_dplib_net_dev_skb_trace(p_skb, "XMIT");}

	return dp_xmit(p_dev, &dp_subif, p_skb, p_skb->len, flags);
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

DSL_DP_STATIC struct rtnl_link_stats64 *dplib_netdev__ops_get_stats(
		struct net_device *p_net_dev,
		struct rtnl_link_stats64 *storage)
{
	struct dsl_dp_net_dev_s *p_dp_net_dev = netdev_priv(p_net_dev);

	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_RXTX);

	dpos_memcpy(storage, &p_dp_net_dev->stats64, sizeof(p_dp_net_dev->stats64));

	return storage;
}


/* configure the PMAC - igress
   Therefor the required flag and the corresponding value (cfg field) must be set.
   !!! flag position and cfg position are not the same !!!

   /sys/class/dsl_dp/dsl_dp_0/dev_cfg_pmac_igress
   - flags=0x0000FFCB,
   - cfg=[0x07808000], pmac_hdr=[00 00 70 00 80 00 FF FF]

   [flags]: 0x0000FFCB
     * 0x0001: IG_PMAC_F_ERR_DISC
     * 0x0002: IG_PMAC_F_PRESENT
       0x0004: IG_PMAC_F_SUBIF
     * 0x0008: IG_PMAC_F_SPID
       0x0010: IG_PMAC_F_CLASSENA
       0x0020: IG_PMAC_F_CLASS
       0x0040: IG_PMAC_F_PMAPENA
       0x0080: IG_PMAC_F_PMAP
       0x0100: IG_PMAC_F_PMACHDR1
       ...
       0x8000: IG_PMAC_F_PMACHDR8

   [cfg 0]: 0x07808000                          flags=0x0000FFCB
      0xFF000000:  tx_dma_chan: 8;         -->  flag:
      0x00800000:  err_disc: 1;            --> *flag: 0x001 IG_PMAC_F_ERR_DISC
      0x00400000:  pmac: 1;                --> *flag: 0x002 IG_PMAC_F_PRESENT
      0x00200000:  def_pmac: 1;            -->  flag:
      0x00100000:  def_pmac_pmap: 1;       -->  flag: 0x080 IG_PMAC_F_PMAP
      0x00080000:  def_pmac_en_pmap: 1;    -->  flag: 0x040 IG_PMAC_F_PMAPENA
      0x00040000:  def_pmac_tc: 1;         -->  flag: 0x020 IG_PMAC_F_CLASS
      0x00020000:  def_pmac_en_tc: 1;      -->  flag: 0x010 IG_PMAC_F_CLASSENA
      0x00010000:  def_pmac_subifid: 1;    -->  flag: 0x004 IG_PMAC_F_SUBIF
      0x00008000:  def_pmac_src_port: 1;   --> *flag: 0x008 IG_PMAC_F_SPID
      0x00007FFF:  res_ing: 15;
*/
DSL_DP_STATIC int pmac_setup__cfg_igress_set(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const unsigned int flag,
	const unsigned int crtl,
	const unsigned int *p_val)
{
	struct dp_pmac_cfg *p_cfg = NULL;

	DSL_DP_FCT_TRACE;

	p_cfg = &p_plat_ctx->pmac_cfg;
	switch (flag)
	{
	case IG_PMAC_F_ERR_DISC:
		p_cfg->ig_pmac.err_disc = p_val[0] & 0x1;
		break;
	case IG_PMAC_F_PRESENT:
		p_cfg->ig_pmac.pmac = p_val[0] & 0x1;
		break;
	case IG_PMAC_F_SUBIF:
		p_cfg->ig_pmac.def_pmac_subifid = p_val[0] & 0x1;
		break;
	case IG_PMAC_F_SPID:
		p_cfg->ig_pmac.def_pmac_src_port = p_val[0] & 0x1;
		break;
	case IG_PMAC_F_CLASSENA:
		p_cfg->ig_pmac.def_pmac_en_tc = p_val[0] & 0x1;
		break;
	case IG_PMAC_F_CLASS:
		p_cfg->ig_pmac.def_pmac_tc = p_val[0] & 0x1;
		break;
	case IG_PMAC_F_PMAPENA:
		p_cfg->ig_pmac.def_pmac_en_pmap = p_val[0] & 0x1;
		break;
	case IG_PMAC_F_PMAP:
		p_cfg->ig_pmac.def_pmac_pmap = p_val[0] & 0x1;
		break;
	case IG_PMAC_F_PMACHDR1:
		p_cfg->ig_pmac.def_pmac_hdr[0] = (uint8_t)(p_val[0] & 0xFF);
		break;
	case IG_PMAC_F_PMACHDR2:
		p_cfg->ig_pmac.def_pmac_hdr[1] = (uint8_t)(p_val[0] & 0xFF);
		break;
	case IG_PMAC_F_PMACHDR3:
		p_cfg->ig_pmac.def_pmac_hdr[2] = (uint8_t)(p_val[0] & 0xFF);
		break;
	case IG_PMAC_F_PMACHDR4:
		p_cfg->ig_pmac.def_pmac_hdr[3] = (uint8_t)(p_val[0] & 0xFF);
		break;
	case IG_PMAC_F_PMACHDR5:
		p_cfg->ig_pmac.def_pmac_hdr[4] = (uint8_t)(p_val[0] & 0xFF);
		break;
	case IG_PMAC_F_PMACHDR6:
		p_cfg->ig_pmac.def_pmac_hdr[5] = (uint8_t)(p_val[0] & 0xFF);
		break;
	case IG_PMAC_F_PMACHDR7:
		p_cfg->ig_pmac.def_pmac_hdr[6] = (uint8_t)(p_val[0] & 0xFF);
		break;
	case IG_PMAC_F_PMACHDR8:
		p_cfg->ig_pmac.def_pmac_hdr[7] = (uint8_t)(p_val[0] & 0xFF);
		break;
	default:
		return -EINVAL;
	}

	if (crtl)
		{p_cfg->ig_pmac_flags |= flag;}
	else
		{p_cfg->ig_pmac_flags &= ~flag;}

	return 0;
}


/* configure the PMAC - egress
   Therefor the required flag and the corresponding value (cfg field) must be set.
   !!! flag position and cfg position are not the same !!!

   /sys/class/dsl_dp/dsl_dp_0/dev_cfg_pmac_egress (see: struct egress_pmac)
   - flags=0x00000086,
     --> EG_PMAC_F_FCS | EG_PMAC_F_PMAC | EG_PMAC_F_TCENA
   - cfg=[0x00004000 0x04000000]
     cfg[0]
     --> 0x00004000:  fcs: 1;                 --> *flag: 0x002 EG_PMAC_F_FCS
     --> 0x00002000:  pmac: 1;                --> *flag: 0x004 EG_PMAC_F_PMAC
     cfg[1]
     --> 0x04000000:  tc_enable: 1;           --> *flag: 0x080 EG_PMAC_F_TCENA (commented out)

   [flags]: 0x00000086
       0x0001: EG_PMAC_F_L2HDR_RM
     * 0x0002: EG_PMAC_F_FCS
     * 0x0004: EG_PMAC_F_PMAC
       0x0008: EG_PMAC_F_RXID
       0x0010: EG_PMAC_F_RESDW1
       0x0020: EG_PMAC_F_RES1DW0
       0x0040: EG_PMAC_F_RES2DW0
     * 0x0080: EG_PMAC_F_TCENA (commented out)
       0x0100: EG_PMAC_F_DECFLG
       0x0200: EG_PMAC_F_ENCFLG
       0x0400: EG_PMAC_F_MPE1FLG
       0x0800: EG_PMAC_F_MPE2FLG

   [cfg 0]: 0x00004000                          flags=0x00000086
      0xFF000000:  rx_dma_chan: 8;         -->  flag: 0x008 EG_PMAC_F_RXID
      0x00800000:  rm_l2hdr: 1;            -->  flag: 0x001 EG_PMAC_F_L2HDR_RM
      0x007F8000:  num_l2hdr_bytes_rm: 8;  -->  flag: 0x001 EG_PMAC_F_L2HDR_RM
      0x00004000:  fcs: 1;                 --> *flag: 0x002 EG_PMAC_F_FCS
      0x00002000:  pmac: 1;                --> *flag: 0x004 EG_PMAC_F_PMAC
      0x00001FE0:  dst_port: 8;            -->  flag:
      0x0000001E:  res_dw1: 4;             -->  flag: 0x010 EG_PMAC_F_RESDW1
      0x00000001:  padding by compiler ???
   [cfg 1]: 0x04000000
      0xE0000000:  res1_dw0: 3;            -->  flag: 0x020 EG_PMAC_F_RES1DW0
      0x18000000:  res2_dw0: 2;            -->  flag: 0x040 EG_PMAC_F_RES2DW0
      0x04000000:  tc_enable: 1;           --> *flag: 0x080 EG_PMAC_F_TCENA (commented out)
      0x03FC0000:  traffic_class: 8;       -->  flag:
      0x0003FC00:  flow_id: 8;             -->  flag:
      0x00000200:  dec_flag: 1;            -->  flag: 0x100 EG_PMAC_F_DECFLG
      0x00000100:  enc_flag: 1;            -->  flag: 0x200 EG_PMAC_F_ENCFLG
      0x00000080:  mpe1_flag: 1;           -->  flag: 0x400 EG_PMAC_F_MPE1FLG
      0x00000040:  mpe2_flag: 1;           -->  flag: 0x800 EG_PMAC_F_MPE2FLG
      0x0000003E:  res_eg: 5;              -->  flag:
      0x00000001:  padding by compiler ???
*/
DSL_DP_STATIC int pmac_setup__cfg_egress_set(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const int flag,
	const unsigned int crtl,
	const unsigned int *p_val)
{
	struct dp_pmac_cfg *p_cfg = NULL;

	DSL_DP_FCT_TRACE;

	p_cfg = &p_plat_ctx->pmac_cfg;
	switch (flag)
	{
	case EG_PMAC_F_L2HDR_RM:
		p_cfg->eg_pmac.rm_l2hdr = p_val[0] & 0x1;
		p_cfg->eg_pmac.num_l2hdr_bytes_rm = (p_val[1] & 0xFF);
		break;
	case EG_PMAC_F_FCS:
		p_cfg->eg_pmac.fcs = p_val[0] & 0x1;
		break;
	case EG_PMAC_F_PMAC:
		p_cfg->eg_pmac.pmac = p_val[0] & 0x1;
		break;
	case EG_PMAC_F_RXID:
		p_cfg->eg_pmac.rx_dma_chan = (p_val[0] & 0xFF);
		break;
	case EG_PMAC_F_RESDW1:
		p_cfg->eg_pmac.res_dw1 = p_val[0] & 0x1;
		break;
	case EG_PMAC_F_RES1DW0:
		p_cfg->eg_pmac.res1_dw0 = p_val[0] & 0x7;
		break;
	case EG_PMAC_F_RES2DW0:
		p_cfg->eg_pmac.res2_dw0 = p_val[0] & 0x3;
		break;
	case EG_PMAC_F_TCENA:
		p_cfg->eg_pmac.tc_enable = p_val[0] & 0x1;
		break;
	case EG_PMAC_F_DECFLG:
		p_cfg->eg_pmac.dec_flag = p_val[0] & 0x1;
		break;
	case EG_PMAC_F_ENCFLG:
		p_cfg->eg_pmac.enc_flag = p_val[0] & 0x1;
		break;
	case EG_PMAC_F_MPE1FLG:
		p_cfg->eg_pmac.mpe1_flag = p_val[0] & 0x1;
		break;
	case EG_PMAC_F_MPE2FLG:
		p_cfg->eg_pmac.mpe2_flag = p_val[0] & 0x1;
		break;
	default:
		return -EINVAL;
	}

	if (crtl)
		{p_cfg->eg_pmac_flags |= flag;}
	else
		{p_cfg->eg_pmac_flags &= ~flag;}

	return 0;
}

#if (DSL_DP_IFACE_UGW_VERS == 8)
	/* use it for the linux system */
#	define dsl_dp_ether_addr_copy	ether_addr_copy
#else
/* ToDo - clarify */
DSL_DP_STATIC void dsl_dp_ether_addr_copy(u8 *dst, const u8 *src)
{
	u16 *a = (u16 *)dst;
	const u16 *b = (const u16 *)src;

	a[0] = b[0];
	a[1] = b[1];
	a[2] = b[2];

	return;
}
#endif

DSL_DP_STATIC int dplib_netdev__ops_set_mac_address(
	struct net_device *p_net_dev,
	void *p)
{
	struct sockaddr *addr = (struct sockaddr *)p;
	/* struct dsl_dp_net_dev_s *p_dp_net_dev = netdev_priv(p_net_dev); */

	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_RXTX);

	if (netif_running(p_net_dev))
		return -EBUSY;

	dsl_dp_ether_addr_copy(p_net_dev->dev_addr, addr->sa_data);

	return 0;
}

DSL_DP_STATIC int dplib_netdev__ops_ptm_xmit(
	struct sk_buff *p_skb,
	struct net_device *p_net_dev)
{
	int qid;
	struct dsl_dp_net_dev_s *p_dp_net_dev = netdev_priv(p_net_dev);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = p_dp_net_dev->p_plat_ctx;

	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_XMIT);

	/* device/showtime status */
	if (p_plat_ctx->sub_if.net_dev_cfg_state == 0)
		{goto DPLIB_NETDEV__OPS_XMIT_DROP;}

#if (LINUX_VERSION_CODE >= KERNEL_VERSION(3,19,0))
	/* increase size and pad an skbuff up to a minimal size.
	   - Returns zero on success.
	   - The skb is freed on error. */
	if ((p_skb->len < ETH_ZLEN) &&
	     DSL_DP_SETUP_CNTRL_NETDEV_BUF_ISSET && DSL_DP_SETUP_CNTRL_NETDEV_XMIT_ISSET)
	{
		DSL_DP_TRACE_MISC(("DSL_DP(%s): skb_put_padto len=%d --> %d\n",
			__func__, p_skb->len, ETH_ZLEN));
	}
	if (skb_put_padto(p_skb, ETH_ZLEN))
	{
		pr_err("DSL_DP(%s): skb_put_padto failed (len=%d)\n", __func__, p_skb->len);
		if (DSL_DP_SETUP_CNTRL_NETDEV_BUF_ISSET &&
		    DSL_DP_SETUP_CNTRL_NETDEV_XMIT_ISSET)
			{drv_dsl_dplib_net_dev_skb_trace(p_skb, "XMIT::skb_put_padto");}
		goto DPLIB_NETDEV__OPS_XMIT_PAD_ERR;
	}
#else
	/* pad an skbuff up to a minimal size.
	   - Returns zero on success.
	   - The skb is freed on error. */
	if (skb_padto(p_skb, ETH_ZLEN))
	{
		pr_err("DSL_DP(%s): skb_padto failed (len=%d)\n", __func__, p_skb->len);
		goto DPLIB_NETDEV__OPS_XMIT_PAD_ERR;
	}
#endif

	qid = dplib_ptm_net_get_qid(p_dp_net_dev, p_net_dev, p_skb);
	if (dplib_send(p_plat_ctx, p_net_dev, p_skb, qid, e_pkt_type_ptm_single) < 0)
	{
		p_dp_net_dev->stats64.tx_dropped++;
	}
	else
	{
		p_dp_net_dev->stats64.tx_packets++;
		p_dp_net_dev->stats64.tx_bytes += p_skb->len;
	}

	return 0;

DPLIB_NETDEV__OPS_XMIT_DROP:

	dev_kfree_skb_any(p_skb);

DPLIB_NETDEV__OPS_XMIT_PAD_ERR:
	p_dp_net_dev->stats64.tx_dropped++;
	return 0;
}


DSL_DP_STATIC void dplib_netdev__ops_tx_timeout(
	struct net_device *p_net_dev)
{
	struct dsl_dp_net_dev_s *p_dp_net_dev = netdev_priv(p_net_dev);

	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_XMIT);

#	if (DSL_DP_IFACE_UGW_VERS == 8)
	/*
	   "trans_start" has been moved / removed:
	   trans_start here is expensive for high speed devices on SMP,
	   please use netdev_queue->trans_start instead.
	   Check:
	      static inline void txq_trans_update(struct netdev_queue *txq)
	*/

#	else
	p_net_dev->trans_start = jiffies;
#	endif
	p_dp_net_dev->stats64.tx_errors++;

	netif_tx_wake_all_queues(p_net_dev);

	return;
}

DSL_DP_STATIC int dplib_netdev__ops_ioctl(
	struct net_device *p_net_dev,
	struct ifreq *ifr,
	int cmd)
{
	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_RXTX);

	return 0;
}

#define MAX_MTU 65535
DSL_DP_STATIC int dplib_netdev__ops_change_mtu(
	struct net_device *p_net_dev,
	int new_mtu)
{
	/* struct dsl_dp_net_dev_s *p_dp_net_dev = netdev_priv(p_net_dev); */

	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_RXTX);
	if (new_mtu < ETH_ZLEN || new_mtu > MAX_MTU)
		return -EINVAL;

	/* ToDo - clarify if IF should be stopped */

	DSL_DP_TRACE_MISC(("DSL_DP: %s() - change mtu (=%d)\n", __func__, new_mtu));
	p_net_dev->mtu = new_mtu;

	return 0;
}

static struct net_device_ops g_dplib_netdev_dummy_ops = {
	.ndo_open		= dplib_netdev__ops_open,
	.ndo_stop		= dplib_netdev__ops_stop,
	.ndo_get_stats64	= dplib_netdev__ops_get_stats,
	.ndo_set_mac_address	= dplib_netdev__ops_set_mac_address,
	.ndo_start_xmit		= dplib_netdev__ops_ptm_xmit,
	.ndo_tx_timeout		= dplib_netdev__ops_tx_timeout,
	.ndo_do_ioctl		= dplib_netdev__ops_ioctl,
	.ndo_change_mtu		= dplib_netdev__ops_change_mtu,
};


DSL_DP_STATIC void dplib_netdev__ptm_rx(
	struct net_device *p_net_dev,
	struct sk_buff *p_skb)
{
	struct dsl_dp_net_dev_s *p_dp_net_dev = netdev_priv(p_net_dev);

	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_RECV);

	if (p_skb->len < ETH_ZLEN || p_skb->len > MAX_MTU)
	{
		pr_err("DSL_DP(%s): illegal packet len: %d\n", __func__, p_skb->len);
		p_dp_net_dev->stats64.rx_length_errors++;
		goto DPLIB_NETDEV__OPS_RX_EXIT;
	}
	p_skb->protocol = eth_type_trans(p_skb, p_net_dev);

	if (DSL_DP_SETUP_CNTRL_NETDEV_BUF_ISSET &&
	    DSL_DP_SETUP_CNTRL_NETDEV_RECV_ISSET)
		{drv_dsl_dplib_net_dev_skb_trace(p_skb, "RECV");}

#ifdef CONFIG_AVM_PA
	if(avm_pa_dev_receive(AVM_PA_DEVINFO(p_net_dev), p_skb) == AVM_PA_RX_ACCELERATED)
		return;
#endif


	p_dp_net_dev->stats64.rx_packets++;
	p_dp_net_dev->stats64.rx_bytes += p_skb->len;

	if (netif_rx(p_skb) == NET_RX_DROP)
		p_dp_net_dev->stats64.rx_dropped++;

	return;

DPLIB_NETDEV__OPS_RX_EXIT:
	dev_kfree_skb_any(p_skb);
	p_dp_net_dev->stats64.rx_errors++;

	return;
}

DSL_DP_STATIC void dplib_setup__netdev_setup(
	struct net_device *p_net_dev)
{
	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_RXTX);

	ether_setup(p_net_dev);
	p_net_dev->watchdog_timeo = 10 * HZ;
	p_net_dev->netdev_ops = &g_dplib_netdev_dummy_ops;
}

/*
 === END - dummy net devcie ====================== */

/* Device Receive - Function callback for packets */
DSL_DP_STATIC int dplib_callback__ptm_rx_fn(
	struct net_device *p_rx_net_dev,
	struct net_device *p_tx_net_dev,
	struct sk_buff *p_skb,
	int len)
{
	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_RECV);

	if (unlikely(!p_rx_net_dev))
	{
		if (p_tx_net_dev != NULL)
			{pr_err("DSL_DP(%s): Recv undelivered packet from DP lib\n", __func__);}
		else
			{pr_err("DSL_DP(%s): Recv unknown packet\n", __func__);}
		dev_kfree_skb_any(p_skb);
		return -ENODEV;
	}

	if (p_skb &&
	    DSL_DP_SETUP_CNTRL_NETDEV_RAW_ISSET &&
	    DSL_DP_SETUP_CNTRL_NETDEV_RECV_ISSET)
		{drv_dsl_dplib_net_dev_skb_trace(p_skb, "RECV RAW");}

	if (p_skb && DSL_DP_SETUP_CNTRL_NETDEV_COR_ISSET) {
		if (unlikely(p_skb->tail > p_skb->end) || unlikely(p_skb->data < p_skb->head))
		{
			drv_dsl_dplib_net_dev_skb_trace(p_skb, "CORRUPTED RECV");
		}
	}

	/* remove PMAC header */
	if (p_skb) {
		skb_pull(p_skb, DSL_DP_PMAC_SIZE);
		dplib_netdev__ptm_rx(p_rx_net_dev, p_skb);
	}

	return 0;
}

/* get subifid */
DSL_DP_STATIC int dplib_callback__ptm_netif_subifid_fn(
	struct net_device *p_net_dev,
	struct sk_buff *p_skb,
	void *p_subif_data,
	unsigned char dst_mac[DSL_DP_MAX_ETH_ALEN],
	dp_subif_t *p_dp_subif,
	uint32_t flags)
{
	int qid;
	struct dsl_dp_net_dev_s *p_dp_net_dev = netdev_priv(p_net_dev);

	DSL_DP_FCT_TRACE_NETDEV(DSL_DP_SETUP_CNTRL_NETDEV_RXTX);

	qid = dplib_ptm_net_get_qid(p_dp_net_dev, p_net_dev, p_skb);
	p_dp_subif->subif = p_dp_subif->subif | qid;

	return 0;
}

#if ((DSL_DP_IFACE_UGW_VERS < 8) || \
     ((DSL_DP_IFACE_UGW_VERS == 8) \
      && defined(CONFIG_LTQ_DATAPATH_CPUFREQ) \
      && defined(CONFIG_LTQ_CPUFREQ)))

/* Confirmed state by COC */
DSL_DP_STATIC int dplib_callback__coc_confirm_stat(
	enum ltq_cpufreq_state new_state,
	enum ltq_cpufreq_state old_state,
	uint32_t flags)
{
	/* DSL_DP_TRACE_MISC(("DSL_DP: %s() - callback not implemented\n", __func__)); */
	return -1;
}
#endif

/* Register driver (TC Mode dependant)
   - setup owner
   - allocate DP port (DP library)
   - setup context:
     - port ID
     - callbacks
   - register --> virtual switch port

   Requires:
   - p_plat_ctx->port_id (from dp_alloc_port())
   - callback functions (ATM/PTM)
*/
DSL_DP_STATIC int dplib_setup__datapath_register(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	enum dsl_dp_tc_mode_e e_tc_mode)
{
	DSL_DP_FCT_TRACE;

	p_plat_ctx->f_dp_cb.stop_fn = NULL;
	p_plat_ctx->f_dp_cb.restart_fn = NULL;
	p_plat_ctx->f_dp_cb.rx_fn = (e_tc_mode == e_tc_mode_atm) ?
		dsl_dp_dplib_callback__atm_rx_fn : dplib_callback__ptm_rx_fn;
	p_plat_ctx->f_dp_cb.get_subifid_fn = (e_tc_mode == e_tc_mode_atm) ?
		dsl_dp_dplib_callback__atm_netif_subifid_fn : dplib_callback__ptm_netif_subifid_fn;

#if ((DSL_DP_IFACE_UGW_VERS < 8) || \
     ((DSL_DP_IFACE_UGW_VERS == 8) \
      && defined(CONFIG_LTQ_DATAPATH_CPUFREQ) \
      && defined(CONFIG_LTQ_CPUFREQ)))
	p_plat_ctx->f_dp_cb.dp_coc_confirm_stat_fn = dplib_callback__coc_confirm_stat; /* plat_coc_stat */
#endif

#	if (DSL_DP_IFACE_UGW_VERS == 8)
	DSL_DP_DBG_PRINT(("DSL_DP(%s): ctx_setup - dp_register_dev_ext(inst=%d, dp_id=%d) - register\n",
		__func__, p_plat_ctx->dp_dyn_data.dp_inst, p_plat_ctx->port_id));
	if (dp_register_dev_ext(
		p_plat_ctx->dp_dyn_data.dp_inst, p_plat_ctx->owner,
		p_plat_ctx->port_id, &p_plat_ctx->f_dp_cb,
		/* &p_plat_ctx->dp_dyn_data.dyn__dp_dev_data */ NULL, 0) != DP_SUCCESS)
	{
		pr_err("DSL_DP(%s): ctx_setup - dp_register_dev_ext(inst=%d, dp_id=%d) - register failed\n",
			__func__, p_plat_ctx->dp_dyn_data.dp_inst, p_plat_ctx->port_id);
		return -ENODEV;
	}
#	else
	DSL_DP_DBG_PRINT(("DSL_DP(%s): ctx_setup - dp_register_dev(dp_id=%d) - register\n",
		__func__, p_plat_ctx->port_id));
	if (dp_register_dev(
		p_plat_ctx->owner, p_plat_ctx->port_id,
		&p_plat_ctx->f_dp_cb, 0) != DP_SUCCESS)
	{
		pr_err("DSL_DP(%s): ctx_setup - dp_register_dev(dp_id=%d) - register failed\n",
			__func__, p_plat_ctx->port_id);
		return -ENODEV;
	}
#	endif

	return 0;
}

DSL_DP_STATIC int dplib_setup__datapath_unregister(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	DSL_DP_FCT_TRACE;

#	if (DSL_DP_IFACE_UGW_VERS == 8)
	DSL_DP_DBG_PRINT(("DSL_DP(%s): dp_register_dev_ext(inst=%d, dp_id=%d) - deregister\n",
		__func__, p_plat_ctx->dp_dyn_data.dp_inst, p_plat_ctx->port_id));
	dp_register_dev_ext(
		p_plat_ctx->dp_dyn_data.dp_inst, p_plat_ctx->owner,
		p_plat_ctx->port_id, NULL, NULL, DP_F_DEREGISTER);
#	else
	DSL_DP_DBG_PRINT(("DSL_DP(%s): dp_register_dev(dp_id=%d) - deregister\n",
		__func__, p_plat_ctx->port_id));
	dp_register_dev(
		p_plat_ctx->owner,
		p_plat_ctx->port_id, NULL, DP_F_DEREGISTER);
#	endif

	return 0;
}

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
	free_netdev(p_dp_net_dev->p_net_dev);

	return 0;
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
	dsl_dp_ether_addr_copy(p_net_dev->dev_addr, dp_def_macaddr);
	/* ToDo - setup netdev
	p_dp_net_dev->prio_q_map;
	*/
	dpos_memcpy(p_dp_net_dev->outq_map, dp_def_outq_map, sizeof(dp_def_outq_map));
	/* ToDo: move the parent devices to this file, make it global visible
	SET_NETDEV_DEV(p_dp_net_dev->p_net_dev, p_dp_devices[dev_num]); */

	if ((retval = register_netdev(p_net_dev)))
	{
		pr_err("DSL_DP(%s): register_netdev failed\n", __func__);
		free_netdev(p_net_dev);
		return retval;
	}
	netif_carrier_off(p_net_dev);
	p_dp_net_dev->p_plat_ctx = p_plat_ctx;
	p_plat_ctx->sub_if.p_dp_net_dev = p_dp_net_dev;

#ifdef CONFIG_AVM_PA
	avm_pa_dev_register(p_dp_net_dev->p_net_dev);
#endif

	return 0;
}

DSL_DP_STATIC int dplib_setup__subif_open(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	int retval = 0;
	u32 flags;
	dp_subif_t dp_subif;
	struct dsl_dp_subif_s *p_subif = &p_plat_ctx->sub_if;
	struct dsl_dp_net_dev_s *p_dp_net_dev = NULL;

	DSL_DP_FCT_TRACE;

	if (!(p_dp_net_dev = p_subif->p_dp_net_dev))
	{
		pr_err("DSL_DP(%s): missing net device\n", __func__);
		return -ENODEV;
	}
	dp_subif.port_id = p_plat_ctx->port_id;
	dp_subif.subif = -1;

#	if (DSL_DP_IFACE_UGW_VERS == 8)
	retval = dp_register_subif_ext(
			p_plat_ctx->dp_dyn_data.dp_inst, p_plat_ctx->owner,
			p_dp_net_dev->p_net_dev,
			p_dp_net_dev->p_net_dev->name,
			&dp_subif, /* &p_plat_ctx->dp_dyn_data.dyn__dp_subif_data */ NULL, 0);
	if (retval < 0)
	{
		pr_err("DSL_DP(%s): Register subif_ext failed, retval = %d (inst=%d, port_id=%d, subif=%d)\n",
			__func__, retval, p_plat_ctx->dp_dyn_data.dp_inst,
			dp_subif.port_id, dp_subif.subif);
		return retval;
	}
	DSL_DP_DBG_PRINT(("DSL_DP(%s): dp_register_subif_ext(inst=%d, port_id=%d, subif=%d, name=%s)\n",
		__func__, p_plat_ctx->dp_dyn_data.dp_inst, dp_subif.port_id,
		dp_subif.subif, p_dp_net_dev->p_net_dev->name));
#	else
	retval = dp_register_subif(
			p_plat_ctx->owner,
			p_dp_net_dev->p_net_dev,
			p_dp_net_dev->p_net_dev->name,
			&dp_subif, 0);
	if (retval < 0)
	{
		pr_err("DSL_DP(%s): Register subif failed, retval = %d (port_id=%d, subif=%d)\n",
			__func__, retval, dp_subif.port_id, dp_subif.subif);
		return retval;
	}
	DSL_DP_DBG_PRINT(("DSL_DP(%s): dp_register_subif(port_id=%d, subif=%d, name=%s)\n",
		__func__, dp_subif.port_id, dp_subif.subif, p_dp_net_dev->p_net_dev->name));
#	endif

	p_subif->subif_num = dp_subif.subif;
	flags = DSL_DP_PTM_FLAGS;

#	if (DSL_DP_IFACE_UGW_VERS == 8)
	/* UGW 8.x, new API: cbm handling is done inside of the DP library */
	/* cbm_dp_enable(p_plat_ctx->owner, p_plat_ctx->port_id, NULL, 0, flags); */
#	else
	cbm_dp_enable(p_plat_ctx->owner, p_plat_ctx->port_id, 0, flags);
#	endif

	return 0;
}

DSL_DP_STATIC int dplib_setup__subif_close(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	int retval = 0;
	u32 flags;
	dp_subif_t dp_subif;
	struct dsl_dp_subif_s *p_subif = &p_plat_ctx->sub_if;
	struct dsl_dp_net_dev_s *p_dp_net_dev = p_plat_ctx->sub_if.p_dp_net_dev;

	DSL_DP_FCT_TRACE;

	if (p_dp_net_dev == NULL)
		{return 0;}

	flags = DSL_DP_PTM_FLAGS;

#	if (DSL_DP_IFACE_UGW_VERS == 8)
	/* UGW 8.x, new API: cbm handling is done inside of the DP library */
	/* cbm_dp_enable(p_plat_ctx->owner, p_plat_ctx->port_id,
		NULL, CBM_PORT_F_DISABLE, flags); */
#	else
	cbm_dp_enable(p_plat_ctx->owner, p_plat_ctx->port_id,
		CBM_PORT_F_DISABLE, flags);
#	endif

	dp_subif.port_id = p_plat_ctx->port_id;
	dp_subif.subif = p_subif->subif_num;

#	if (DSL_DP_IFACE_UGW_VERS == 8)
	retval = dp_register_subif_ext(
		p_plat_ctx->dp_dyn_data.dp_inst, p_plat_ctx->owner,
		p_dp_net_dev->p_net_dev, p_dp_net_dev->p_net_dev->name,
		&dp_subif, NULL, DP_F_DEREGISTER);
	if (retval < 0)
	{
		pr_err("DSL_DP(%s): Unregister subif_ext failed (inst=%d, port_id=%d, subif=%d)\n",
			__func__, p_plat_ctx->dp_dyn_data.dp_inst,
			p_plat_ctx->port_id, p_subif->subif_num);
	}
	DSL_DP_DBG_PRINT(("DSL_DP(%s): Unregister subif_ext (inst=%d, port_id=%d, subif=%d), retval = %d)\n",
			__func__, p_plat_ctx->dp_dyn_data.dp_inst,
			p_plat_ctx->port_id, p_subif->subif_num, retval));
#	else
	retval = dp_register_subif(
		p_plat_ctx->owner, p_dp_net_dev->p_net_dev,
		p_dp_net_dev->p_net_dev->name, &dp_subif, DP_F_DEREGISTER);
	if (retval < 0)
	{
		pr_err("DSL_DP(%s): Unregister subif failed (port_id=%d, subif=%d)\n",
			__func__, p_plat_ctx->port_id, p_subif->subif_num);
	}
	DSL_DP_DBG_PRINT(("DSL_DP(%s): Unregister subif (port_id=%d, subif=%d), retval = %d\n",
			__func__, p_plat_ctx->port_id, p_subif->subif_num, retval));
#	endif

	/* retval = 0; */
	return retval;
}

/* Allocate DP port
   - register --> virtual switch port

   Return:
   ==> p_plat_ctx->port_id (dp_id from dp_alloc_port())
*/
DSL_DP_STATIC int dplib_setup__dp_port_alloc(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	int dp_id = DP_FAILURE;

	DSL_DP_FCT_TRACE;

#	if (DSL_DP_IFACE_UGW_VERS == 8)
	if ((dp_id = dp_alloc_port_ext(
			p_plat_ctx->dp_dyn_data.dp_inst, p_plat_ctx->owner,
			NULL, 0, 0, NULL,
			/* &p_plat_ctx->dp_dyn_data.dyn__dp_port_data */ NULL,
			DSL_DP_PTM_FLAGS)) == DP_FAILURE)
	{
		pr_err("DSL_DP(%s): ctx_setup - dp_alloc_port_ext fail\n", __func__);
		return -ENOMEM;
	}
#	else
	if ((dp_id = dp_alloc_port(
			p_plat_ctx->owner, NULL, 0,
			0, NULL, DSL_DP_PTM_FLAGS)) == DP_FAILURE)
	{
		pr_err("DSL_DP(%s): ctx_setup - dp_alloc_port fail\n", __func__);
		return -ENOMEM;
	}
#	endif

	p_plat_ctx->port_id = dp_id;

	return 0;
}


/* Release DP port
   Return:
   ==> p_plat_ctx->port_id (clear)
*/
DSL_DP_STATIC int dplib_setup__dp_port_release(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	DSL_DP_FCT_TRACE;

#	if (DSL_DP_IFACE_UGW_VERS == 8)
	dp_alloc_port_ext(
		p_plat_ctx->dp_dyn_data.dp_inst, p_plat_ctx->owner,
		NULL, 0, p_plat_ctx->port_id, NULL, NULL, DP_F_DEREGISTER);
#	else
	dp_alloc_port(
		p_plat_ctx->owner, NULL, 0, p_plat_ctx->port_id,
		NULL, DP_F_DEREGISTER);
#	endif

	p_plat_ctx->port_id = 0;

	return 0;
}


/* Allocate UMT port

   Requires:
   ---------
   ==> p_plat_ctx->port_id (from dp_alloc_port())

   Returns:
   --------
   <== p_plat_ctx->umt_msg_addr_off
   ---------
   <== p_umt->id
   <== p_umt->cbm_id
   <== p_umt->period
   <== p_umt->dst_phy
   ---------
   <== p_dma->dma_chan
   <== p_dma->chan
*/
DSL_DP_STATIC int dplib_setup__umt_port_alloc(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_plat_umt_s *p_umt,
	struct dsl_dp_plat_dma_s *p_dma,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	int retval = 0;
	unsigned int cbm_id, dma_cid, dma_ctrlid;
	unsigned int umt_msg_addr_off = 0;

	DSL_DP_FCT_TRACE;

#	if (DRV_DSL_DP_PLATFORM_DATA_VERSION_SUPPORTED & DRV_DSL_DP_PLATFORM_DATA_HAVE_V0) || \
	   (DRV_DSL_DP_PLATFORM_DATA_VERSION_SUPPORTED & DRV_DSL_DP_PLATFORM_DATA_HAVE_V1)
	if (p_if_data->pcie_cb_fct_v0.f_aca_umt_msg_addr_get)
	{
		umt_msg_addr_off = p_if_data->pcie_cb_fct_v0.f_aca_umt_msg_addr_get();
	}
	else
#	elif (DRV_DSL_DP_PLATFORM_DATA_VERSION_SUPPORTED & DRV_DSL_DP_PLATFORM_DATA_HAVE_V2)
	if (p_if_data->pcie_cb_fct_v1.f_cb_pcie_aca_umt_msg_addr_get)
	{
		umt_msg_addr_off = p_if_data->pcie_cb_fct_v1.f_cb_pcie_aca_umt_msg_addr_get();
	}
	else
#	endif
	{
		/* for testing: use local function */
		umt_msg_addr_off = dsl_dp_aca_umt_msg_addr();
	}
	p_plat_ctx->umt_msg_addr_off = umt_msg_addr_off;
	DSL_DP_DBG_PRINT(("DSL_DP(%s): cbm_get_wlan_umt_pid(port_id=%d)\n",
		__func__, p_plat_ctx->port_id));
	if ((retval = cbm_get_wlan_umt_pid(p_plat_ctx->port_id, &cbm_id)) < 0)
	{
		pr_err("DSL_DP(%s): cbm_get_wlan_umt_pid failed for port_id=%d\n",
			__func__, p_plat_ctx->port_id);
		return -ENODEV;
	}

	p_umt->cbm_id = cbm_id/*  + ep_id --> change from Yixin */;
	if ((retval = ltq_umt_request(
			p_plat_ctx->port_id, p_umt->cbm_id,
			&dma_ctrlid, &dma_cid, &p_umt->id)) < 0)
	{
		pr_err("DSL_DP(%s): ltq_umt_request failed for port_id=%d, cbm_id=%d\n",
			__func__, p_plat_ctx->port_id, p_umt->cbm_id);
		return -ENODEV;
	}
	p_umt->period = p_plat_ctx->glb_plat_cfg.umt_period;

	DSL_DP_ADDR_P_SET(p_umt->u_dst_phy, DSL_DP_PCIE_PHY_ADDR_P_GET(p_if_data));
	DSL_DP_ADDR_P_SET(p_umt->u_dst_virt, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	DSL_DP_ADDR_LOW_SET(p_umt->u_dst_phy,
		DSL_DP_ADDR_LOW_GET(p_umt->u_dst_phy) + p_plat_ctx->umt_msg_addr_off);
	DSL_DP_ADDR_LOW_SET(p_umt->u_dst_virt,
		DSL_DP_ADDR_LOW_GET(p_umt->u_dst_virt) + p_plat_ctx->umt_msg_addr_off);
	p_dma->dma_chan = _DMA_C(dma_ctrlid, DMA1TX_PORT, dma_cid);
	p_dma->chan = dma_cid;
	DSL_DP_DBG_PRINT(
		("DSL_DP(%s): ep_id=%d, cbm_id=%d, p_umt->id=%d, dma_ctrlid=%d, dma_cid=%d\n",
		__func__, DSL_DP_EP_ID_GET(p_plat_ctx), p_umt->cbm_id, p_umt->id, dma_ctrlid, dma_cid));

	return 0;
}

DSL_DP_STATIC int dplib_setup__umt_port_release(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_plat_umt_s *p_umt)
{
	DSL_DP_FCT_TRACE;

	ltq_umt_release(p_umt->id, p_plat_ctx->port_id);

	return 0;
}

/* Alloc DMA port

   Requires:
   ---------
   ==> p_dma->dma_chan (see: umt_port_alloc)
*/
DSL_DP_STATIC int dplib_setup__dma_port_alloc(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_plat_dma_s *p_dma,
	unsigned int ep_id)
{
	int retval = 0;

	DSL_DP_FCT_TRACE;

	p_dma->ds_dnum = p_plat_ctx->hif_soc_cfg[ep_id].num_ds_desc;
	DSL_DP_DBG_PRINT(("DSL_DP(%s): ltq_request_dma(dma_chan=0x%X, name=%s)\n",
		__func__, p_dma->dma_chan, p_plat_ctx->owner->name));
	if ((retval = ltq_request_dma(p_dma->dma_chan, p_plat_ctx->owner->name)) < 0)
	{
		pr_err("DSL_DP(%s): ltq_request_dma failed for port_id=%d\n",
			__func__, p_plat_ctx->port_id);
		return retval;
	}

	DSL_DP_DBG_PRINT(("DSL_DP(%s): ltq_dma_chan_desc_alloc(dma_chan=0x%X, ds_dnum=%d)\n",
		__func__, p_dma->dma_chan, p_dma->ds_dnum));
	if ((retval = ltq_dma_chan_desc_alloc(p_dma->dma_chan, p_dma->ds_dnum)) < 0)
	{
		pr_err("DSL_DP(%s): ltq_dma_chan_desc_alloc failed for port_id=%d, ds_dnum=%d\n",
			__func__, p_plat_ctx->port_id, p_dma->ds_dnum);
		ltq_free_dma(p_dma->dma_chan);
		return retval;
	}

	DSL_DP_DBG_PRINT(("DSL_DP(%s): ltq_dma_chan_off(dma_chan=0x%X)\n",
		__func__, p_dma->dma_chan));
	ltq_dma_chan_off(p_dma->dma_chan);

	return 0;
}

DSL_DP_STATIC int dplib_setup__dma_port_release(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_plat_dma_s *p_dma)
{
	DSL_DP_FCT_TRACE;

	ltq_dma_chan_off(p_dma->dma_chan);
	ltq_dma_chan_reset(p_dma->dma_chan);
	ltq_dma_chan_desc_free(p_dma->dma_chan);
	ltq_free_dma(p_dma->dma_chan);

	dpos_memset(p_dma, 0x0, sizeof(struct dsl_dp_plat_dma_s));

	return 0;
}

/* configure the PMAC
*/
DSL_DP_STATIC int dplib_setup__pmac_cfg_set(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_plat_dma_s *p_dma)
{
	unsigned int val = 0, pid = p_plat_ctx->port_id;
	struct dp_pmac_cfg *p_pmac_cfg = &p_plat_ctx->pmac_cfg;

	DSL_DP_FCT_TRACE;

	/* PMAC update: setup the port ID from the dynamic setup */
	val = DSL_DP_MASKED_SET(pid, DSL_DP_PMAC_SPPID);
	(void)pmac_setup__cfg_igress_set(p_plat_ctx, IG_PMAC_F_PMACHDR3, 1, &val);

	/* PMAC update: setup the DMA channel from the dynamic setup
	   (ToDo: clarify for bonding) */
	p_pmac_cfg->ig_pmac.tx_dma_chan = p_dma->chan;

#	if (DSL_DP_IFACE_UGW_VERS == 8)
	dp_pmac_set(p_plat_ctx->dp_dyn_data.dp_inst, pid, p_pmac_cfg);
#	else
	dp_pmac_set(pid, p_pmac_cfg);
#	endif

	return 0;
}


static dma_addr_t clarify_allocate_free_ptr(struct device *pdev, u32 size) DSL_DP_FCT_IS_NOT_USED;
/* allocate and return the physical address */
static dma_addr_t clarify_allocate_free_ptr(struct device *pdev, u32 size)
{
	void *p;
	dma_addr_t phy_addr;

	DSL_DP_FCT_TRACE;

	p = kmalloc(size, GFP_KERNEL);
	if (!p)
		return -ENOMEM;

	/* SOC independent way of determining the physical address */
	phy_addr = dma_map_single(pdev, p, size, DMA_FROM_DEVICE);
	dma_unmap_single(pdev, phy_addr, size, DMA_FROM_DEVICE);

	return phy_addr;
}

/* Rx Path needs to be allocated by DP driver itself in the DDR RAM
   allocate 256*2k and provide as the RxIn pointer list */
DSL_DP_STATIC int dplib_setup__rx_buf_alloc(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const unsigned int rxin_ring_size,
	const unsigned int dma_packet_size_byte,
	struct dsl_dp_rx_buf_list_s *p_buf_list)
{
	unsigned int i;

	DSL_DP_FCT_TRACE;

	p_buf_list->p_rx_buffer = (void*)
		kmalloc(rxin_ring_size * dma_packet_size_byte, GFP_KERNEL);
	if (!p_buf_list->p_rx_buffer)
		return -ENOMEM;
	dpos_memset(p_buf_list->p_rx_buffer, 0, rxin_ring_size * dma_packet_size_byte);

	p_buf_list->p_buffer_list = (unsigned int*)
		kmalloc(rxin_ring_size * sizeof(unsigned int), GFP_KERNEL);
	if (!p_buf_list->p_buffer_list)
		{return -ENOMEM;}

	p_buf_list->buf_num = rxin_ring_size;
	for (i=0; i < rxin_ring_size; i++)
	{
		/* quickfix but not portable.
		   Use clarify_allocate_free_ptr mapping function instead */
		p_buf_list->p_buffer_list[i] =
			CPHYSADDR(p_buf_list->p_rx_buffer + (i * dma_packet_size_byte));
	}

	return 0;
}


DSL_DP_STATIC int dplib_setup__rx_buf_free(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_rx_buf_list_s *p_buf_list)
{
	void *p_tmp;

	DSL_DP_FCT_TRACE;

	p_buf_list->buf_num = 0;

	p_tmp = p_buf_list->p_buffer_list;
	p_buf_list->p_buffer_list = NULL;
	if (p_tmp) {kfree(p_tmp);}

	p_tmp = p_buf_list->p_rx_buffer;
	p_buf_list->p_rx_buffer = NULL;
	if (p_tmp) {kfree(p_tmp);}

	return 0;
}

DSL_DP_STATIC int dplib_setup__cbm_resource_get(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_plat_dma_s *p_dma,
	const unsigned int ep_id)
{
	int retval = 0;
	u32 tmp;
	struct cbm_dq_port_res cbm_res;
	struct dsl_dp_hif_soc_setup_dyn_s *p_dyn;

	DSL_DP_FCT_TRACE;

	if ((retval = cbm_dequeue_port_resources_get(
		p_plat_ctx->port_id, &cbm_res, 0)) < 0)
	{
		pr_err("DSL_DP(%s): cbm_dequeue_port_resources_get(port_id=%d) failed\n",
			__func__, p_plat_ctx->port_id);
		return -ENODEV;
	}
	if (cbm_res.num_deq_ports < ep_id + 1)
	{
		pr_err("DSL_DP(%s): cbm_dequeue_port_resources_get(port_id=%d): num_deq_ports=%d < %d + 1\n",
			__func__, p_plat_ctx->port_id, cbm_res.num_deq_ports, ep_id + 1);
		kfree(cbm_res.deq_info);
		return -ENODEV;
	}

	DSL_DP_DBG_PRINT(("DSL_DP(%s): p_plat_ctx->port_id=%d\n",
		__func__, p_plat_ctx->port_id));
	DSL_DP_DBG_PRINT(
		("\tcbm_buf_free_base=0x%08X, num_free_entries=%d, num_deq_ports=%d\n",
		(unsigned int)cbm_res.cbm_buf_free_base,
		cbm_res.num_free_entries, cbm_res.num_deq_ports));
	DSL_DP_DBG_PRINT(("\tport_no=%d, cbm_dq_port_base=0x%08X, num_desc=%d\n",
		cbm_res.deq_info[0].port_no,
		(unsigned int)cbm_res.deq_info[0].cbm_dq_port_base,
		cbm_res.deq_info[0].num_desc));

	/* keep CBM port no*/
	p_plat_ctx->cbm_pid = cbm_res.deq_info[0].port_no;

	/* TXIN */
	p_dyn = &p_plat_ctx->hif_soc_cfg[ep_id].txin.setup_dyn;
	tmp = (u32 __force)cbm_res.deq_info[0].cbm_dq_port_base;
	p_dyn->desc_base = RPHYSADDR(tmp);
	p_dyn->desc_num = cbm_res.deq_info[0].num_desc;
	p_dyn->hd_size_in_dw = DSL_DP_DESC_DW_SZ;

	/* TXOUT */
	p_dyn = &p_plat_ctx->hif_soc_cfg[ep_id].txout.setup_dyn;
	tmp = (u32 __force)cbm_res.cbm_buf_free_base;
	p_dyn->desc_base = RPHYSADDR(tmp);
	p_dyn->desc_num = cbm_res.num_free_entries;
	p_dyn->hd_size_in_dw = 1; /* fix */
	if (p_dyn->desc_num == 1) /* seems to be 1 !? shall be 32 */
		{p_dyn->desc_num = 32;}

	/* RXIN */
	p_dyn = &p_plat_ctx->hif_soc_cfg[ep_id].rxin.setup_dyn;
	p_dyn->desc_base = ltq_dma_chan_get_desc_phys_base(p_dma->dma_chan);
	p_dyn->desc_num = p_dma->ds_dnum;
	p_dyn->hd_size_in_dw = 1; /* fix */

	/* RXOUT */
	p_dyn = &p_plat_ctx->hif_soc_cfg[ep_id].rxout.setup_dyn;
	p_dyn->desc_base = ltq_dma_chan_get_desc_phys_base(p_dma->dma_chan);
	p_dyn->desc_num = p_dma->ds_dnum;
	p_dyn->hd_size_in_dw = DSL_DP_DESC_DW_SZ;

	/* ToDo - clarify if required
	p_soc_cfg->desc_dw_sz = 4; */

	kfree(cbm_res.deq_info);

	DSL_DP_DBG_PRINT(("DSL_DP(%s): p_plat_ctx->port_id=%d, p_dma->chan=%d\n",
		__func__, p_plat_ctx->port_id, p_dma->chan));
	p_dyn = &p_plat_ctx->hif_soc_cfg[ep_id].txin.setup_dyn;
	DSL_DP_DBG_PRINT(("\ttxin:  dbase=0x%08X dnum=%d, hd_size_in_dw=%d\n",
		p_dyn->desc_base, p_dyn->desc_num, p_dyn->hd_size_in_dw));
	p_dyn = &p_plat_ctx->hif_soc_cfg[ep_id].txout.setup_dyn;
	DSL_DP_DBG_PRINT(("\ttxout: dbase=0x%08X dnum=%d, hd_size_in_dw=%d\n",
		p_dyn->desc_base, p_dyn->desc_num, p_dyn->hd_size_in_dw));
	p_dyn = &p_plat_ctx->hif_soc_cfg[ep_id].rxin.setup_dyn;
	DSL_DP_DBG_PRINT(("\trxin:  dbase=0x%08X dnum=%d, hd_size_in_dw=%d\n",
		p_dyn->desc_base, p_dyn->desc_num, p_dyn->hd_size_in_dw));
	p_dyn = &p_plat_ctx->hif_soc_cfg[ep_id].rxout.setup_dyn;
	DSL_DP_DBG_PRINT(("\trxout: dbase=0x%08X dnum=%d, hd_size_in_dw=%d\n",
		p_dyn->desc_base, p_dyn->desc_num, p_dyn->hd_size_in_dw));

	return 0;
}




DSL_DP_STATIC int dplib_setup__umt_start(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_plat_umt_s *p_umt,
	struct dsl_dp_plat_dma_s *p_dma,
	const int b_mode_switch)
{
	DSL_DP_FCT_TRACE;

	/* NO mode switch: normal startup, do CBM port reset */
	if (!b_mode_switch)
		{cbm_port_quick_reset(p_plat_ctx->cbm_pid, CBM_PORT_F_DEQUEUE_PORT);}

	DSL_DP_DBG_PRINT(("DSL_DP(%s): ltq_umt_enable(p_umt->id=%d, p_plat_ctx->port_id=%d, 1)\n",
		__func__, p_umt->id, p_plat_ctx->port_id));
	ltq_umt_enable(p_umt->id, p_plat_ctx->port_id, 1);

	DSL_DP_DBG_PRINT(("DSL_DP(%s): ltq_dma_chan_on(dma_chan=0x%X)\n",
		__func__, p_dma->dma_chan));
	ltq_dma_chan_on(p_dma->dma_chan);

	return 0;
}

DSL_DP_STATIC int dplib_setup__umt_stop(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_plat_umt_s *p_umt,
	struct dsl_dp_plat_dma_s *p_dma)
{
	DSL_DP_FCT_TRACE;

	DSL_DP_DBG_PRINT(("DSL_DP(%s): ltq_dma_chan_off(dma_chan=0x%X)\n",
		__func__, p_dma->dma_chan));
	ltq_dma_chan_off(p_dma->dma_chan);

	DSL_DP_DBG_PRINT(("DSL_DP(%s): ltq_umt_enable(p_umt->id=%d, p_plat_ctx->port_id=%d, 0)\n",
		__func__, p_umt->id, p_plat_ctx->port_id));
	ltq_umt_enable(p_umt->id, p_plat_ctx->port_id, 0);

	return 0;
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
		if ((retval = dplib_setup__subif_open(p_plat_ctx))!= 0)
		{

			netif_carrier_off(p_dp_net_dev->p_net_dev);
#if AVM_JZ54433_AVOID_MULTIPLE_SUBIFS
			p_plat_ctx->sub_if.net_dev_cfg_state = 0;
#endif
			return retval;
		}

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
		(void)dplib_setup__subif_close(p_plat_ctx);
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
	p_plat_ctx->glb_plat_cfg.umt_period = DSL_DP_GLOBAL_CFG_UMT_PERIOD;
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

	p_hif_soc_cfg->num_ds_desc = DSL_DP_DS_DEF_DESC_NUM;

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

	p_hif_soc_cfg->num_ds_desc = 0;

	return 0;
}

/*
[  138.080000] ==> DSL_DP: ctx_setup__pmac_cfg_init() - enter
[  138.080000] ==> Egress: Flags=0x00000086 cfg=[0x5600601E 0x640000BE]
[  138.090000] ==> Igress: Flags=0x00001002 cfg=[0x34408010]
*/
DSL_DP_STATIC void dummy_dp_pmac_cfg_show(void)
{
	uint32_t *p_u32;
	struct dp_pmac_cfg pmac_cfg;

	dpos_memset(&pmac_cfg, 0, sizeof(struct dp_pmac_cfg));

	pmac_cfg.ig_pmac_flags = IG_PMAC_F_PRESENT | IG_PMAC_F_PMACHDR5;
	pmac_cfg.ig_pmac.tx_dma_chan = 0x34;
	pmac_cfg.ig_pmac.pmac = 1;
	pmac_cfg.ig_pmac.def_pmac_src_port = 1;
	pmac_cfg.ig_pmac.res_ing=0x10;

	pmac_cfg.eg_pmac_flags = EG_PMAC_F_PMAC | EG_PMAC_F_FCS | EG_PMAC_F_TCENA;
	pmac_cfg.eg_pmac.rx_dma_chan = 0x56;
	pmac_cfg.eg_pmac.pmac = 1;	/* EG_PMAC_F_PMAC */
	pmac_cfg.eg_pmac.tc_enable = 1;
	pmac_cfg.eg_pmac.fcs = 1;
	pmac_cfg.eg_pmac.res_dw1=0xF;
	pmac_cfg.eg_pmac.res1_dw0=0x3;
	pmac_cfg.eg_pmac.tc_enable = 1;
	pmac_cfg.eg_pmac.mpe1_flag = 1;
	pmac_cfg.eg_pmac.res_eg = 0x1F;

	p_u32 = (uint32_t *)&pmac_cfg.eg_pmac;
	printk("==> Egress: Flags=0x%08X cfg=[0x%08X 0x%08X]\n",
		pmac_cfg.eg_pmac_flags, p_u32[0], p_u32[1]);

	p_u32 = (uint32_t *)&pmac_cfg.ig_pmac;
	printk("==> Igress: Flags=0x%08X cfg=[0x%08X]\n",
		pmac_cfg.ig_pmac_flags, p_u32[0]);

	return;
}


DSL_DP_STATIC int ctx_setup__pmac_cfg_reset(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	struct dp_pmac_cfg *p_pmac_cfg = &p_plat_ctx->pmac_cfg;

	dpos_memset(p_pmac_cfg, 0, sizeof(struct dp_pmac_cfg));

	return 0;
}

/* configure the PMAC (TC Mode dependant)
*/
DSL_DP_STATIC int ctx_setup__pmac_cfg_init(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	enum dsl_dp_tc_mode_e e_tc_mode)
{
	unsigned int val;

	DSL_DP_FCT_TRACE;

	(void)ctx_setup__pmac_cfg_reset(p_plat_ctx);

	if (g_dp_pmac_cfg_eg)
	{
		dpos_memcpy(&p_plat_ctx->pmac_cfg.eg_pmac,
			&g_dp_glb_pmac_cfg.eg_pmac, sizeof(egress_pmac_t));
		p_plat_ctx->pmac_cfg.eg_pmac_flags = g_dp_glb_pmac_cfg.eg_pmac_flags;
	}
	else
	{
		/* EGRESS:
		   /sys/class/dsl_dp/dsl_dp_0/dev_cfg_pmac_egress
		   - flags=0x00000086,
		     --> EG_PMAC_F_FCS | EG_PMAC_F_PMAC | EG_PMAC_F_TCENA
		   - cfg=[0x00004000 0x04000000]
		     cfg0[0x00004000]
		     -->  0x00004000:  fcs = 1;         --> *flag: 0x002 EG_PMAC_F_FCS
		     -->  0x00002000:  pmac = 0;        --> *flag: 0x004 EG_PMAC_F_PMAC
		     cfg1[0x04000000]
		     -->  0x04000000:  tc_enable = 1;   --> *flag: 0x080 EG_PMAC_F_TCENA
		*/
		val = 0; /* eg_pmac.pmac */
		(void)pmac_setup__cfg_egress_set(p_plat_ctx, EG_PMAC_F_PMAC, 1, &val);
		DSL_DP_DEV_FCS_MODE_SET(p_plat_ctx, DSL_DP_GLOBAL_CFG_FCS_SWITCH);
		val = DSL_DP_DEV_FCS_MODE_GET(p_plat_ctx);
		if (e_tc_mode == e_tc_mode_atm)
			/* don't add an FCS in acc. TX path */
			(void)pmac_setup__cfg_egress_set(p_plat_ctx, EG_PMAC_F_FCS, 0, &val);
		else
			(void)pmac_setup__cfg_egress_set(p_plat_ctx, EG_PMAC_F_FCS, 1, &val);
		val = 1; /* eg_pmac.tc_enable */
		(void)pmac_setup__cfg_egress_set(p_plat_ctx, EG_PMAC_F_TCENA, 1, &val);
	}

	if (g_dp_pmac_cfg_ig)
	{
		dpos_memcpy(&p_plat_ctx->pmac_cfg.ig_pmac,
			&g_dp_glb_pmac_cfg.ig_pmac, sizeof(ingress_pmac_t));
		p_plat_ctx->pmac_cfg.ig_pmac_flags = g_dp_glb_pmac_cfg.ig_pmac_flags;
	}
	else
	{
		/* IGRESS:
		   /sys/class/dsl_dp/dsl_dp_0/dev_cfg_pmac_igress
		   - flags=0x0000FFCB,
		     --> IG_PMAC_F_ERR_DISC | IG_PMAC_F_PRESENT | IG_PMAC_F_SPID |
			 IG_PMAC_F_PMAPENA | IG_PMAC_F_PMAP |
			 IG_PMAC_F_PMACHDR1 ... IG_PMAC_F_PMACHDR8
		   - cfg=[0x07808000], pmac_hdr=[00 00 70 00 80 00 FF FF]
		     -->  0x00800000:  err_disc = 1;           --> *flag: 0x001 IG_PMAC_F_ERR_DISC
		     -->  0x00400000:  pmac = 0;               --> *flag: 0x002 IG_PMAC_F_PRESENT
		     -->  0x00008000:  def_pmac_src_port = 1;  --> *flag: 0x008 IG_PMAC_F_SPID
		     -->  0x00080000:  def_pmac_en_pmap = 0;   -->  flag: 0x040 IG_PMAC_F_PMAPENA
		     -->  0x00100000:  def_pmac_pmap = 0;      -->  flag: 0x080 IG_PMAC_F_PMAP
		*/

		val = 1; /* ig_pmac.err_disc */
		(void)pmac_setup__cfg_igress_set(p_plat_ctx, IG_PMAC_F_ERR_DISC, 1, &val);
		val = 0; /* ig_pmac.def_pmac_subifid */
		(void)pmac_setup__cfg_igress_set(p_plat_ctx, IG_PMAC_F_PRESENT, 1, &val);
		val = 1; /* ig_pmac.def_pmac_src_port */
		(void)pmac_setup__cfg_igress_set(p_plat_ctx, IG_PMAC_F_SPID, 1, &val);
#		if (DSL_DP_IFACE_UGW_VERS == 8)
		val = 1; /* ig_pmac.def_pmac_en_pmap */
		(void)pmac_setup__cfg_igress_set(p_plat_ctx, IG_PMAC_F_PMAPENA, 1, &val);
		val = 1; /* ig_pmac.def_pmac_pmap */
		(void)pmac_setup__cfg_igress_set(p_plat_ctx, IG_PMAC_F_PMAP, 1, &val);
#		else
		val = 0; /* ig_pmac.def_pmac_en_pmap */
		(void)pmac_setup__cfg_igress_set(p_plat_ctx, IG_PMAC_F_PMAPENA, 1, &val);
		val = 0; /* ig_pmac.def_pmac_pmap */
		(void)pmac_setup__cfg_igress_set(p_plat_ctx, IG_PMAC_F_PMAP, 1, &val);
#		endif
		val = 0x00; /* ig_pmac.def_pmac_hdr[0] */
		(void)pmac_setup__cfg_igress_set(p_plat_ctx, IG_PMAC_F_PMACHDR1, 1, &val);
		val = 0x00; /* ig_pmac.def_pmac_hdr[1] */
		(void)pmac_setup__cfg_igress_set(p_plat_ctx, IG_PMAC_F_PMACHDR2, 1, &val);
		/* val = DSL_DP_MASKED_SET(pid, DSL_DP_PMAC_SPPID); */
		val = 0x00 /* 0x70 */; /* ig_pmac.def_pmac_hdr[2] */
		(void)pmac_setup__cfg_igress_set(p_plat_ctx, IG_PMAC_F_PMACHDR3, 1, &val);
		val = 0x00; /* ig_pmac.def_pmac_hdr[3] */
		(void)pmac_setup__cfg_igress_set(p_plat_ctx, IG_PMAC_F_PMACHDR4, 1, &val);

		/* ig_pmac.def_pmac_hdr[4], Packet has NO FCS in ATM mode */
		val = (e_tc_mode == e_tc_mode_atm) ? 0 : 0x80;
		(void)pmac_setup__cfg_igress_set(p_plat_ctx, IG_PMAC_F_PMACHDR5, 1, &val);

		/* val = DSL_DP_MASKED_SET(0, DSL_DP_PMAC_FCS_INS); */
		val = 0x00; /* ig_pmac.def_pmac_hdr[5] */
		(void)pmac_setup__cfg_igress_set(p_plat_ctx, IG_PMAC_F_PMACHDR6, 1, &val);
		val = 0xFF; /* ig_pmac.def_pmac_hdr[6] */
		(void)pmac_setup__cfg_igress_set(p_plat_ctx, IG_PMAC_F_PMACHDR7, 1, &val);
		val = 0xFF; /* ig_pmac.def_pmac_hdr[7] */
		(void)pmac_setup__cfg_igress_set(p_plat_ctx, IG_PMAC_F_PMACHDR8, 1, &val);
	}
	/* dummy_dp_pmac_cfg_show(); */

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
   - PMAC setup (PTM/ATM dependent)
*/
DSL_DP_STATIC int cfg_state_set_startup_tc__const(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{

	DSL_DP_FCT_TRACE;

	if (dsl_dp_cfg_startup__atm_const(p_plat_ctx) != 0)
		{return -1;}
	if (ctx_setup__pmac_cfg_init(p_plat_ctx,
			DSL_DP_DEV_TC_MODE_GET(p_plat_ctx)) != 0)
		{return -1;}

	DSL_DP_CFG_STATE_TC_SET(p_plat_ctx, e_cfg_state_const);

	return 0;
}

/* TC Mode - reset constant config values
   - ATM setup
   - PMAC setup (PTM/ATM dependent)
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

	(void)ctx_setup__pmac_cfg_reset(p_plat_ctx);
	if (dsl_dp_cfg_shutdown__atm_const(p_plat_ctx) != 0)
		{return -1;}

	/* decrement state */
	DSL_DP_CFG_STATE_TC_SET(p_plat_ctx, (e_cfg_state_const - 1));

	return 0;
}

/* TC Mode - setup dynamic config values
   - register datapath
   - create net devive / ATM device
   - set PMAC (requires DMA setup!)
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

	if ((retval = dplib_setup__datapath_register(p_plat_ctx,
			DSL_DP_DEV_TC_MODE_GET(p_plat_ctx))) != 0)
		{goto CFG_STATE_SET_STARTUP_TC__DYNAMIC_PMI_OP_INST_EXIT;}

	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) == e_tc_mode_atm)
	{
		if ((retval = dsl_dp_cfg_startup__atm_dynamic(p_plat_ctx)) != 0)
			{goto CFG_STATE_SET_STARTUP_TC__DYNAMIC_DP_REG_EXIT;}
	}
	else
	{
		if ((retval = dplib_setup__netdev_create(p_plat_ctx)) != 0)
			{goto CFG_STATE_SET_STARTUP_TC__DYNAMIC_DP_REG_EXIT;}
	}

	if ((retval = dplib_setup__pmac_cfg_set(p_plat_ctx,
			&p_plat_ctx->dma_ctx[DSL_DP_EP_ID_GET(p_plat_ctx)])) != 0)
		{goto CFG_STATE_SET_STARTUP_TC__DYNAMIC_IF_REG_EXIT;}

	if (!retval)
		{DSL_DP_CFG_STATE_TC_SET(p_plat_ctx, e_cfg_state_dynamic);}

	return retval;

CFG_STATE_SET_STARTUP_TC__DYNAMIC_IF_REG_EXIT:
	if (DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) == e_tc_mode_atm)
		{(void)dsl_dp_cfg_shutdown__atm_dynamic(p_plat_ctx);}
	else
		{(void)dplib_setup__netdev_release(p_plat_ctx);}
CFG_STATE_SET_STARTUP_TC__DYNAMIC_DP_REG_EXIT:
	(void)dplib_setup__datapath_unregister(p_plat_ctx);
CFG_STATE_SET_STARTUP_TC__DYNAMIC_PMI_OP_INST_EXIT:
	for (i = 0; i < max_line; i++)
		{(void)drv_dsl_pmi_op_inst_close(i);}

	return retval;
}

/* TC mode -
   - release net device / ATM device
   - unregister datapath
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

	tmp = dplib_setup__datapath_unregister(p_plat_ctx);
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
	struct dsl_dp_plat_umt_s *p_umt = &p_plat_ctx->umt_ctx[DSL_DP_EP_ID_GET(p_plat_ctx)];
	struct dsl_dp_plat_dma_s *p_dma = &p_plat_ctx->dma_ctx[DSL_DP_EP_ID_GET(p_plat_ctx)];

	DSL_DP_FCT_TRACE;

	if (b_mode_switch == 1)
	{
		/* Mode Switch: only set task mask */
		if ((retval = dsl_dp_aca_device_start(
				p_plat_ctx, DSL_DP_EP_ID_GET(p_plat_ctx),
				DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx), 0, target_mask)) != 0)
			{return retval;}
	}

	if ((retval = dplib_setup__umt_start(
			p_plat_ctx, p_umt, p_dma, b_mode_switch)) != 0)
		{return retval;}

	DSL_DP_CFG_STATE_TC_SET(p_plat_ctx, e_cfg_state_dev_start);

	return retval;
}

DSL_DP_STATIC int cfg_state_set_shutdown_tc__dev_start(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const int b_mode_switch)
{
	int retval = 0;
	unsigned int target_mask = ACA_DIR_MASK_ALL_EN;
	struct dsl_dp_plat_umt_s *p_umt = &p_plat_ctx->umt_ctx[DSL_DP_EP_ID_GET(p_plat_ctx)];
	struct dsl_dp_plat_dma_s *p_dma = &p_plat_ctx->dma_ctx[DSL_DP_EP_ID_GET(p_plat_ctx)];

	DSL_DP_FCT_TRACE;

	/* check current state (see cfg_state_set_shutdown_tc__const) */
	if (DSL_DP_CFG_STATE_TC_GET(p_plat_ctx) != e_cfg_state_dev_start)
		{return 0;}

	if ((retval = dplib_setup__umt_stop(p_plat_ctx, p_umt, p_dma)) != 0)
		{return retval;}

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
   - setup module owner
   - set static platform and startup values
   - set static HIF values
*/
DSL_DP_STATIC int cfg_state_set_startup__const(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{

	DSL_DP_FCT_TRACE;

	/* ToDo - check state e_cfg_state_init --> e_cfg_state_const */

	p_plat_ctx->owner = THIS_MODULE;
	if (!p_plat_ctx->owner)
	{
		dpos_memset(p_plat_ctx->dsl_dp_mod.name, 0, MODULE_NAME_LEN);
		dpos_snprintf(p_plat_ctx->dsl_dp_mod.name, MODULE_NAME_LEN - 1, "%s",
			DRV_DSL_DP_DRV_NAME);
		p_plat_ctx->owner = &p_plat_ctx->dsl_dp_mod;
	}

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

	p_plat_ctx->owner = NULL;
	dpos_memset(p_plat_ctx->dsl_dp_mod.name, 0, MODULE_NAME_LEN);

	/* decrement state */
	DSL_DP_CFG_STATE_SET(p_plat_ctx, (e_cfg_state_const - 1));

	return 0;
}

/* setup dynamic config values
   - DMA / UMT setup
   - load and parse FW image
   - setup SOC RX buffer list */
DSL_DP_STATIC int cfg_state_set_startup__dynamic(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
	int retval = 0;
	unsigned int ep_id = DSL_DP_EP_ID_GET(p_plat_ctx);
#	if (DSL_DP_IFACE_UGW_VERS == 8)
	struct umt_set_mode umt_mode;
#	endif
	struct dsl_dp_pcie_ep_if_data_s *p_if_data =
		DSL_DP_GLB_PCIE_EP_IF_DATA_GET(DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx));
	struct dsl_dp_plat_umt_s *p_umt = &p_plat_ctx->umt_ctx[ep_id];
	struct dsl_dp_plat_dma_s *p_dma = &p_plat_ctx->dma_ctx[ep_id];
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
			DSL_DP_DMA_PACKET_SZ, p_buf_list)) != 0)
		{goto CFG_STATE_SET_STARTUP__DYNAMIC_FW_SETUP_EXIT;}

	/* set: p_plat_ctx->port_id --> required later */
	if ((retval = dplib_setup__dp_port_alloc(p_plat_ctx)) != 0)
		{goto CFG_STATE_SET_STARTUP__DYNAMIC_RX_BUF_EXIT;}
	/* set: p_dma->dma_chan --> required later */
	if ((retval = dplib_setup__umt_port_alloc(p_plat_ctx, p_umt, p_dma, p_if_data)) != 0)
		{goto CFG_STATE_SET_STARTUP__DYNAMIC_DP_PORT_EXIT;}
	/* require: p_plat_ctx->port_id (dp internal) */
	if ((retval = dplib_setup__dma_port_alloc(p_plat_ctx, p_dma, ep_id)) != 0)
		{goto CFG_STATE_SET_STARTUP__DYNAMIC_UMT_EXIT;}

	/* require: p_plat_ctx->port_id (dp internal) */

	if (cfg_state_set_startup_tc__dynamic(p_plat_ctx) != 0)
		{goto CFG_STATE_SET_STARTUP__DYNAMIC_DMA_EXIT;}

#	if (DSL_DP_IFACE_UGW_VERS == 8)
	memset(&umt_mode, 0x0, sizeof(struct umt_set_mode));
	umt_mode.umt_mode = UMT_SELFCNT_MODE;
	umt_mode.msg_mode = UMT_MSG0_MSG1;
	umt_mode.phy_dst = DSL_DP_ADDR_LOW_GET(p_umt->u_dst_phy);
	umt_mode.period = p_umt->period;
	umt_mode.enable = UMT_DISABLE;
	umt_mode.umt_ep_dst = DSL_DP_ADDR_LOW_GET(p_umt->u_dst_virt);
	if ((ltq_umt_set_mode(p_umt->id, p_plat_ctx->port_id, &umt_mode)) < 0)
	{
		pr_err("DSL_DP(%s): - ltq_umt_set_mode (ext) failed for port_id=%d\n",
			__func__, p_plat_ctx->port_id);
		retval = -ENODEV;
		goto CFG_STATE_SET_STARTUP_TC__DYNAMIC_EXIT;
	}
#	else
	if ((ltq_umt_set_mode(p_umt->id, p_plat_ctx->port_id, 0, 3,
			DSL_DP_ADDR_LOW_GET(p_umt->u_dst_phy), p_umt->period, 0)) < 0)
	{
		pr_err("DSL_DP(%s): - ltq_umt_set_mode failed for port_id=%d\n",
			__func__, p_plat_ctx->port_id);
		retval = -ENODEV;
		goto CFG_STATE_SET_STARTUP_TC__DYNAMIC_EXIT;
	}
#	endif

	if ((retval = dplib_setup__cbm_resource_get(p_plat_ctx, p_dma, ep_id)) != 0)
		{goto CFG_STATE_SET_STARTUP_TC__DYNAMIC_EXIT;}

	if ((retval = dsl_dp_aca_hif_setup(p_plat_ctx,
			ep_id, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx))) != 0)
		{goto CFG_STATE_SET_STARTUP_TC__DYNAMIC_EXIT;}

	DSL_DP_CFG_STATE_SET(p_plat_ctx, e_cfg_state_dynamic);

	return retval;

CFG_STATE_SET_STARTUP_TC__DYNAMIC_EXIT:
	(void)cfg_state_set_shutdown_tc__dynamic(p_plat_ctx);
CFG_STATE_SET_STARTUP__DYNAMIC_DMA_EXIT:
	(void)dplib_setup__dma_port_release(p_plat_ctx, p_dma);
CFG_STATE_SET_STARTUP__DYNAMIC_UMT_EXIT:
	(void)dplib_setup__umt_port_release(p_plat_ctx, p_umt);
CFG_STATE_SET_STARTUP__DYNAMIC_DP_PORT_EXIT:
	(void)dplib_setup__dp_port_release(p_plat_ctx);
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
	struct dsl_dp_plat_umt_s *p_umt = &p_plat_ctx->umt_ctx[ep_id];
	struct dsl_dp_plat_dma_s *p_dma = &p_plat_ctx->dma_ctx[ep_id];
	struct dsl_dp_rx_buf_list_s *p_buf_list = &p_plat_ctx->rx_buf_list[ep_id];
	struct dsl_dp_aca_fw_info_s *p_fw_info = &p_plat_ctx->aca_fw_info[ep_id];

	DSL_DP_FCT_TRACE;

	tmp = cfg_state_set_shutdown_tc__dynamic(p_plat_ctx);
	retval = (retval) ? retval : tmp;

	tmp = dplib_setup__dma_port_release(p_plat_ctx, p_dma);
	retval = (retval) ? retval : tmp;
	tmp = dplib_setup__umt_port_release(p_plat_ctx, p_umt);
	retval = (retval) ? retval : tmp;
	tmp = dplib_setup__dp_port_release(p_plat_ctx);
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
   - trigger UMT start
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
int cfg_state_set_startup__dev_run(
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
int cfg_state_set_shutdown__dev_run(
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
	dpos_memset(&g_dp_glb_pmac_cfg, 0x0, sizeof(struct dp_pmac_cfg));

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


int drv_dsl_dp_pmac_cfg_set(
	unsigned int dev_num,
	const int b_egress,
	const int flag,
	const unsigned int crtl,
	const unsigned int *p_val)
{
	int retval;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	DSL_DP_FCT_TRACE;

	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("DSL_DP(%s) - missing device\n", __func__);
		return -ENODEV;
	}
	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	if (DSL_DP_CFG_STATE_GET(p_plat_ctx) >= e_cfg_state_dynamic)
	{
		pr_err("DSL_DP(%s) - invalid dev[%02d] state=%d, cfg already set\n",
			__func__, dev_num, DSL_DP_CFG_STATE_GET(p_plat_ctx));
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		return -EINVAL;
	}

	if (b_egress)
		{retval = pmac_setup__cfg_egress_set(p_plat_ctx, flag, crtl,p_val);}
	else
		{retval = pmac_setup__cfg_igress_set(p_plat_ctx, flag, crtl,p_val);}

	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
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
	enum dsl_dp_cfg_state_e e_curr_state;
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

	if ((e_curr_state = DSL_DP_CFG_STATE_GET(p_plat_ctx)) >= e_cfg_state_dynamic)
	{
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		pr_err("DSL_DP(%s) - invalid state(applicable in: init, const) = %d\n",
			__func__, e_curr_state);
		return -1;
	}

	if (e_curr_state == e_cfg_state_const)
	{
		retval = ctx_setup__pmac_cfg_init(p_plat_ctx, DSL_DP_DEV_TC_MODE_GET(p_plat_ctx));
	}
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
