#ifndef _DRV_DSL_VRX618_DP_ATM_H
#define _DRV_DSL_VRX618_DP_ATM_H
/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   VRX618 DP Emulation Driver - Driver to setup basic datapath (emulation)
*/

#ifdef __cplusplus
extern "C"
{
#endif

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/time.h>
#include <linux/spinlock.h>
#include <linux/netdevice.h>
#include <linux/atmdev.h>

#include "drv_dsl_vrx618_dp_sys_info.h"
#include "drv_dsl_vrx618_dp_config.h"

/** ATM_PORT_NUMBER */
#define DSL_DP_ATM_PORT_NUMBER	1
/** ATM_PVC_NUMBER */
#define DSL_DP_ATM_PVC_NUMBER	15

/** ATM_PRIO_Q_NUM */
#define DSL_DP_ATM_PRIO_Q_NUM	16

/** ATM default cell rate */
#define DSL_DP_ATM_DEF_CELL_RATE	320000

#define DSL_DP_ATM_CELL_SIZE		ATM_AAL0_SDU


/** check ATM Port range */
#define DSL_DP_ATM_PORT_ID_ISVALID(PORT_ID) \
	(((unsigned int)(PORT_ID) < DSL_DP_ATM_PORT_NUMBER) ? 1 : 0)

/** check ATM PVC range */
#define DSL_DP_ATM_PVC_ID_ISVALID(PVC_ID) \
	(((unsigned int)(PVC_ID) < DSL_DP_ATM_PVC_NUMBER) ? 1 : 0)

/** check ATM Prio Queue Number */
#define DSL_DP_ATM_PRIO_Q_NUM_ISVALID(PRIO_Q_NUM) \
	(((unsigned int)(PRIO_Q_NUM) < DSL_DP_ATM_PRIO_Q_NUM) ? 1 : 0)

#define DSL_DP_DESC_QID(QID) \
		(((QID) & 0xF) << 3)
#define DSL_DP_ATM_DESC_MPOA_PT(PT) \
		(((PT) & 0x1) << 2)
/* MPoA Type */
#define DSL_DP_ATM_DESC_MPOA_MD(MODE) \
		((MODE) & 0x3)
#define DSL_DP_ATM_DESC_SUBIF_ID(QID, PT, MODE) \
		(DSL_DP_DESC_QID(QID) | DSL_DP_ATM_DESC_MPOA_PT(PT) | DSL_DP_ATM_DESC_MPOA_MD(MODE))


/** DSL Datapath - Multi Protocol Over ATM (MPOA) mode
*/
enum dsl_dp_mpoa_mode_e
{
	/** MPOA mode Virtual Circuit Multiplexing (VC-MUX) */
	e_mpoa_mode_vcmux = 0,
	/** MPOA mode Logical Link Control (LLC) */
	e_mpoa_mode_llc = 1
};
#define DSL_DP_MPOA_MODE_FIRST	e_mpoa_mode_vcmux
#define DSL_DP_MPOA_MODE_LAST	e_mpoa_mode_llc
#define DSL_DP_MPOA_MODE_STR \
	{"VC-MUX", "LLC"}

/** DSL Datapath - Multi Protocol Over ATM (MPOA) type
*/
enum dsl_dp_mpoa_type_e
{
	/** MPOA type Eth over ATm without FCS (EOA_WO_FCS) */
	e_mpoa_type_eoa_wo_fcs = 0,
	/** MPOA type Eth over ATm with FCS (EOA_W_FCS) */
	e_mpoa_type_eoa_w_fcs = 1,
	/** MPOA type PPP over ATM (PPPOA) */
	e_mpoa_type_pppoa = 2,
	/** MPOA type IP over ATM (IPOA) */
	e_mpoa_type_ipoa = 3
};
#define DSL_DP_MPOA_TYPE_FIRST	e_mpoa_type_eoa_wo_fcs
#define DSL_DP_MPOA_TYPE_LAST	e_mpoa_type_ipoa
#define DSL_DP_MPOA_TYPE_STR \
	{"EOA_WO_FCS", "EOA_W_FCS", "PPPOA", "IPOA"}

/* ATM send: fixed used MPOA type (set -1 to use the VPC specific settings) */
#define DSL_DP_USED_MPOA_TYPE	-1
/* ATM send: fixed used MPOA pass through (set -1 to use the VPC specific settings) */
#define DSL_DP_USED_MPOA_PT	1


struct dsl_dp_atm_stats {
	__u64 aal5_rx_pkts;
	__u64 aal5_rx_bytes;
	__u64 aal5_rx_errors;
	__u64 aal5_rx_dropped;

	__u64 oam_rx_pkts;
	__u64 oam_rx_bytes;
	__u64 oam_rx_errors;
	__u64 oam_rx_dropped;

	__u64 aal5_tx_pkts;
	__u64 aal5_tx_bytes;
	__u64 aal5_tx_errors;
	__u64 aal5_tx_dropped;

	__u64 oam_tx_pkts;
	__u64 oam_tx_bytes;
	__u64 oam_tx_errors;
	__u64 oam_tx_dropped;
};

struct dsl_dp_uni_cell_header {
	unsigned int gfc:4;
	unsigned int vpi:8;
	unsigned int vci:16;
	unsigned int pti:3;
	unsigned int clp:1;
};

struct dsl_dp_atm_port_s {
	/** current ATM port ID */
	unsigned int atm_port_id;
	/** atm device configuration status - registered and activ
	    (at least one line in showtime) */
	int atm_dev_cfg_state;
	/** points to the ATM device */
	struct atm_dev *p_atm_dev;
	/** maximum cell rate */
	unsigned int tx_max_cell_rate;
	/** currently used cell rate */
	unsigned int tx_used_cell_rate;
#if 0
	struct atm_dev *dev;
	/* maximum cell rate */
	unsigned int tx_max_cell_rate;
	/* currently used cell rate */
	unsigned int tx_used_cell_rate;
#endif
};

/** Permanent Virtual Circuits (PVC) */
struct dsl_dp_atm_pvc_s {
	/** current PVC ID */
	unsigned int atm_pvc_id;
	/** opened VCC */
	struct atm_vcc *p_atm_vcc;
	/** net device associated with ATM VCC */
	struct net_device *p_net_dev;
	/** time when last user cell arrived */
	struct timespec64 access_time;

	int prio_queue_map[DSL_DP_ATM_PRIO_Q_NUM];
	unsigned int prio_tx_packets[DSL_DP_ATM_PRIO_Q_NUM];

	unsigned int atm_port; /* to which port the connection belongs */
	unsigned int sw_txq_tbl; /* Software TX Q used for this connection */
	int subif_id;
	int mpoa_type;
	int mpoa_mode;

	/** ATM statistics */
	struct dsl_dp_atm_stats pvc_atm_stats;


#if 0
	struct atm_vcc *vcc; /* opened VCC */
	struct net_device *dev; /* net device associated with atm VCC */
	struct timespec64 access_time; /* time when last user cell arrived */
	int prio_queue_map[ATM_PRIO_Q_NUM];
	unsigned int prio_tx_packets[ATM_PRIO_Q_NUM];
	struct atm_stats stats;
	unsigned int port; /* to which port the connection belongs */
	unsigned int sw_txq_tbl; /* Software TX Q used for this connection */
	int subif_id;
	int mpoa_type;
	int mpoa_mode;
#endif
};

struct dsl_dp_atm_ctx_s {


	unsigned int pvc_tbl; /* PVC opened status, one for one connection*/
	unsigned int sw_txq_tbl; /*including pvc and its sw tx queue */

	/* protect the ATM VCC setup */
	spinlock_t atm_ctx_lock;

	/** central net device */
	struct net_device *p_net_dev;
	/** ATM port context */
	struct dsl_dp_atm_port_s atm_port[DSL_DP_ATM_PORT_NUMBER];
	/** Permanent Virtual Circuits (PVC) */
	struct dsl_dp_atm_pvc_s atm_pvc[DSL_DP_ATM_PVC_NUMBER];

	/** ATM statistics */
	struct dsl_dp_atm_stats ctx_atm_stats;

#if 0
	struct dc_ep_dev *ep;
	struct tc_priv *tc_priv;
	int ep_id;
	struct ppe_fw fw;
/*x*/	struct atm_port port[ATM_PORT_NUMBER];
/*x*/	struct atm_pvc conn[ATM_PVC_NUMBER]; /*conn id is same as subif id*/
/*x*/	struct net_device *dev;
	struct device *pdev;
	u32 pvc_tbl; /* PVC opened status, one for one connection*/
	u32 sw_txq_tbl; /*including pvc and its sw tx queue */
	spinlock_t atm_lock;
	spinlock_t oam_lock;
	struct proc_dir_entry *proc_dir;
	struct atm_oam_llst oam_llst;
/*x*/	struct atm_stats stats;

	struct completion comp;
	int subif_id;
#endif
};


/* === interface ======
*/

/* forward declaration */
struct dsl_dp_plat_ctx_s;

/* DP Cfg Startup - setup const ATM values */
extern int dsl_dp_cfg_startup__atm_const(
	struct dsl_dp_plat_ctx_s *p_plat_ctx);

/* DP Cfg Shutdown - release const ATM values */
extern int dsl_dp_cfg_shutdown__atm_const(
	struct dsl_dp_plat_ctx_s *p_plat_ctx);

/* DP Cfg Startup - setup dynamic ATM values */
extern int dsl_dp_cfg_startup__atm_dynamic(
	struct dsl_dp_plat_ctx_s *p_plat_ctx);

/* DP Cfg Shutdown - release dynamic ATM values */
extern int dsl_dp_cfg_shutdown__atm_dynamic(
	struct dsl_dp_plat_ctx_s *p_plat_ctx);

/* DP Cfg Startup - write ATM values */
extern int dsl_dp_cfg_startup__atm_write(
	struct dsl_dp_plat_ctx_s *p_plat_ctx);

/* DP Cfg Shutdown - reset ATM values */
extern int dsl_dp_cfg_shutdown__atm_write(
	struct dsl_dp_plat_ctx_s *p_plat_ctx);

#if (DRV_DSL_DP_SUPPORT_ATM == 1)
/* ATM receive function (DP lib callback) */
extern int dsl_dp_dplib_callback__atm_rx_fn(
	struct net_device *p_rx_net_dev,
	struct net_device *p_tx_net_dev,
	struct sk_buff *p_skb,
	int len);

/* ATM subif qid get (DP lib callback) */
extern int dsl_dp_dplib_callback__atm_netif_subifid_fn(
	struct net_device *p_net_dev,
	struct sk_buff *p_skb,
	void *p_subif_data,
	unsigned char dst_mac[DSL_DP_MAX_ETH_ALEN],
	dp_subif_t *p_dp_subif,
	uint32_t flags);
#endif

/* DP Cfg Line state - showtime enter (ATM) */
extern int dsl_dp_line_cfg_showtime_enter__atm(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const unsigned int line_num,
	const unsigned int atm_port_num,
	const unsigned int tx_data_rate);

/* DP Cfg Line state - showtime exit (ATM) */
extern int dsl_dp_line_cfg_showtime_exit__atm(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const unsigned int line_num,
	const unsigned int atm_port_num);

extern int dsl_dp_net_dev_atm_prio_get(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const unsigned int n_queues,
	unsigned int *p_queue_map);

extern int dsl_dp_net_dev_atm_prio_set(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const unsigned int n_queues,
	unsigned int *p_queue_map);

/* DP setup - register MPOA callback */
int dsl_dp_atm_mpoa_register(void);
/* DP setup - unregister MPOA callback */
int dsl_dp_atm_mpoa_unregister(void);

#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_DSL_VRX618_DP_ATM_H */


