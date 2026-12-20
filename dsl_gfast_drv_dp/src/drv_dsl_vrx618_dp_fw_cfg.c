/****************************************************************************

         Copyright 2020, MaxLinear, Inc.
         Copyright 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   VRX618 Datapath Driver - ATM TC Layer FW configuration
*/

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/types.h>
#include <linux/interrupt.h>
#include <linux/spinlock.h>
#include <linux/list.h>
#include <linux/workqueue.h>

#include "vrx618_aca_dc_platform_data.h"

#include "drv_dsl_vrx618_dp_sys_info.h"
#include "drv_dsl_vrx618_dp_config.h"
#include "drv_dsl_vrx618_dp_osmap.h"
#include "drv_dsl_vrx618_dp.h"
#include "drv_dsl_vrx618_dp_atm.h"
#include "drv_dsl_vrx618_dp_fw_cfg.h"

#include "drv_dsl_vrx618_dp_fw_msg_include.h"

#ifdef DSL_DP_STATIC
#	undef DSL_DP_STATIC
#endif

#if defined(DSL_DP_DEBUG) && (DSL_DP_DEBUG == 1)
#	define DSL_DP_STATIC
#else
#	define DSL_DP_STATIC	DSL_DP_STATIC
#endif

#if defined(DSL_GFAST_PMI_OP_DEV_MSG_SEND)
#	define DRV_DSL_DP_SUPPORT_MSG_SEND_CB	1
#else
#	define DRV_DSL_DP_SUPPORT_MSG_SEND_CB	0
#endif

/* Required for FLM and LGM (DCDP based systems)
*/
#define DSL_DP_SUPPORT_DATA_PATH_CONFIGURE	0


#define DSL_DP_ATM_TODO_CHECK 0

#define DSL_DP_FW_MSG_LOCK_GET(P_FW_MSG_CTRL) \
		(void)down(&(P_FW_MSG_CTRL)->fw_msg_sem)
#define DSL_DP_FW_MSG_LOCK_RELEASE(P_FW_MSG_CTRL) \
		(void)up(&(P_FW_MSG_CTRL)->fw_msg_sem)
#define DSL_DP_FW_MSG_CTRL_GET(P_DP_PLAT_CTX, LINE_NUM)\
	((DSL_DP_LINE_NUM_CHECK(LINE_NUM) == -1) ? \
		NULL : (P_DP_PLAT_CTX)->line_info[LINE_NUM].p_fw_msg_ctrl)

/* Message struct to use the PMI message send callback */
struct dsl_gfast_pmi_msg_cb_s
{
	/* line number */
	int line_num;
	/* inter driver communication - PMI msg send operation */
	struct dsl_gfast_pmi_op_dev_msg_send_s op_msg_send;
	/* cmd buffer (send) */
	unsigned short cmd_payl[DSL_GFAST_PMI_OP_MAX_MSG_PAYL_LEN];
	/* ack buffer (receive) */
	unsigned short ack_payl[DSL_GFAST_PMI_OP_MAX_MSG_PAYL_LEN];
};

/* Basic control struct for message send */
struct dp_drv_fw_msg_ctrl_s
{
	unsigned int struct_size;
	/* entry struct for work_queue processing */
	struct work_struct fw_msg_work;
	/* head of operation list */
	struct list_head op_head;
	/* protect the FW message send data structure */
	spinlock_t fw_msg_lock;
	/* protect the FW message send data structure */
	struct semaphore fw_msg_sem;
	/* PMI message send callback */
	struct dsl_gfast_pmi_msg_cb_s pmi_msg_cb;
};

/* DSL FW Message send operation entry
*/
struct dp_drv_fw_msg_op_entry_s
{
	/* operation list entry */
	struct list_head op_entry;

	/* Datapath context ptr */
	struct dsl_dp_plat_ctx_s *p_plat_ctx;
	/* PCIe interface data */
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;
	/* FW message control */
	struct dp_drv_fw_msg_ctrl_s *p_fw_msg_ctrl;

	/* line number */
	int line_num;
	/* msg operation */
	unsigned int msg_op;

	/* PMI message send callback */
	struct dsl_gfast_pmi_msg_cb_s pmi_msg_cb;
};

#if (DRV_DSL_DP_SUPPORT_MSG_SEND_CB == 1)

static void fw_msg_set__op_dev_msg_send_setup(
	struct dsl_gfast_pmi_msg_cb_s *p_pmi_msg_cb)
{
	struct dsl_gfast_pmi_op_dev_msg_send_s *p_op_msg_send = &p_pmi_msg_cb->op_msg_send;

	dpos_memset(p_op_msg_send, 0x0, sizeof(struct dsl_gfast_pmi_op_dev_msg_send_s));
	dpos_memset(p_pmi_msg_cb->cmd_payl, 0x00, DSL_GFAST_PMI_OP_MAX_MSG_PAYL_LEN);

	/* prepare msg send (via inter-driver-com) */
	p_op_msg_send->op_id = DSL_GFAST_PMI_OP_ID_CALC(
		DSL_GFAST_PMI_OP_DEV_MSG_SEND, sizeof(struct dsl_gfast_pmi_op_dev_msg_send_s));
	p_op_msg_send->cmd_msg.paylsize_byte = DSL_GFAST_PMI_OP_MAX_MSG_PAYL_LEN;
	p_op_msg_send->cmd_msg.ppayload = p_pmi_msg_cb->cmd_payl;
	p_op_msg_send->ack_msg.paylsize_byte = DSL_GFAST_PMI_OP_MAX_MSG_PAYL_LEN;
	p_op_msg_send->ack_msg.ppayload = p_pmi_msg_cb->ack_payl;

	return;
}

/* CB msg send wrapper */
static int fw_msg_send__pmi_cb(
	struct dsl_dp_pcie_ep_if_data_s *p_if_data,
	int pcie_if_num,
	int line_num,
	struct dsl_gfast_pmi_op_dev_msg_send_s *p_op_msg_send)
{
	int retval = 0;

	retval = p_if_data->pcie_cb_fct_v1.f_cb_pcie_pmi_operation(
		pcie_if_num, line_num, 0, (void*)p_op_msg_send);

	if ((retval != 0) ||
	    (p_op_msg_send->ack_msg.ret_code != 0) ||
	    (p_op_msg_send->cmd_msg.ret_code != 0))
	{
		pr_err("DSL_DP(%s) - cb msg send[0x%04X] failed (retval=%d, FW cmd=0x%04X ack=0x%04X)\n",
			__func__, p_op_msg_send->cmd_msg.msgid, retval,
			p_op_msg_send->cmd_msg.ret_code,
			p_op_msg_send->ack_msg.ret_code);
		if (p_op_msg_send->ack_msg.ret_code == 0xFFFF)
		{
			pr_err("DSL_DP(%s) - cb msg send - FW msg_id[0x%04X] unknown\n",
				__func__, p_op_msg_send->cmd_msg.msgid);
		}
		retval = (retval) ? retval : -1;
	}

	return retval;
}

/* Message ID for CMD_MODEM_FSM_STATE_Get
   XSM_CMD_MODEM_FSM_STATE_GET 0x0200u

   Requests information about the current
   state ofmodem state-machine.

   ./control_pmi -S 0x0200 -w "0xC"
*/
static int fw_msg_set__fsm_state_get(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_gfast_pmi_msg_cb_s *p_pmi_msg_cb,
	int line_num)
{
	struct dsl_gfast_pmi_op_dev_msg_send_s *p_op_msg_send = &p_pmi_msg_cb->op_msg_send;
	unsigned short *p_cmd_payl;

	DSL_DP_FCT_TRACE;

	/* callback setup */
	fw_msg_set__op_dev_msg_send_setup(p_pmi_msg_cb);
	p_pmi_msg_cb->line_num = line_num;

	/* msg header setup */
	p_op_msg_send->cmd_msg.msgid = 0x0200; /* XSM_CMD_MODEM_FSM_STATE_GET */
	p_op_msg_send->cmd_msg.control = 0x00D0; /* set source id */
	p_op_msg_send->cmd_msg.offset = 0;

	/* msg payload setup */
	p_op_msg_send->cmd_msg.paylsize_byte = 2;
	p_cmd_payl = p_op_msg_send->cmd_msg.ppayload;
	p_cmd_payl[0] = 0x000C;

	return 0;
}

/* Message ID for CMD_VERSION_INFO_Get
   MTK_CMD_VERSION_INFO_GET 0x1000u

   Requests version information from the modem.

   ./control_pmi -S 0x1000 -w "0xC"
*/
static int fw_msg_set__version_info_get(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_gfast_pmi_msg_cb_s *p_pmi_msg_cb,
	int line_num)
{
	struct dsl_gfast_pmi_op_dev_msg_send_s *p_op_msg_send = &p_pmi_msg_cb->op_msg_send;
	unsigned short *p_cmd_payl;

	DSL_DP_FCT_TRACE;

	fw_msg_set__op_dev_msg_send_setup(p_pmi_msg_cb);
	p_pmi_msg_cb->line_num = line_num;

	p_op_msg_send->cmd_msg.msgid = DP_FW_MSG__VERSION_INFO_GET;
	p_op_msg_send->cmd_msg.control = 0x00D0; /* set source id */
	p_op_msg_send->cmd_msg.offset = 0;

	p_op_msg_send->cmd_msg.paylsize_byte = 2;
	p_cmd_payl = p_op_msg_send->cmd_msg.ppayload;
	p_cmd_payl[0] = 0xC;

	return 0;
}


#if !defined(IPD_CMD_AAL5_VCC_CONFIGURE)
#	error "VRX618 DP Driver - ATM setup, missing FW msg define - IPD_CMD_AAL5_VCC_CONFIGURE"
#endif
/* Message ID for CMD_AAL5_VCC_Configure.
   IPD_CMD_AAL5_VCC_CONFIGURE 0x9117u

   # NumVcc = 1 (max 16, SAR_MAX_NUM_VCC)
   # VCC Entry[SAR_MAX_NUM_VCC]
      - Vpi = <vcc cfg>
      - Vci = <vcc cfg>
      - MuxMethod = <methode> (SAR_VC_MUX, SAR_LLC_ENCAP)
      - MpoaType = <type> (0: EoA without FCS, 1: EoA with FCS, 2: PPPoA, 3: IPoA)
      - IpVer = 0 (0: IPv4, 1: IPv6)
      - Action = 0 (default, no action)
      - VlanTabIndex = 0 (default, not used)
*/
static int fw_msg_set__aal5_vcc_cfg(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_gfast_pmi_msg_cb_s *p_pmi_msg_cb,
	int line_num)
{
#if (DRV_DSL_DP_SUPPORT_ATM == 1)
	int i, vcc_cnt = 0;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = &p_plat_ctx->atm_ctx;
	struct dsl_gfast_pmi_op_dev_msg_send_s *p_op_msg_send = &p_pmi_msg_cb->op_msg_send;
	T_IPD_CmdAal5VccConfigure *p_cmd_payl;

	DSL_DP_FCT_TRACE;

	/* callback setup */
	fw_msg_set__op_dev_msg_send_setup(p_pmi_msg_cb);
	p_pmi_msg_cb->line_num = line_num;

	/* FW msg header setup */
	p_op_msg_send->cmd_msg.msgid = IPD_CMD_AAL5_VCC_CONFIGURE;
	p_op_msg_send->cmd_msg.control = 0x00D0; /* set source id */
	p_op_msg_send->cmd_msg.offset = 0;

	/* FW msg payload setup */
	p_op_msg_send->cmd_msg.paylsize_byte = (unsigned short)sizeof(T_IPD_CmdAal5VccConfigure);
	p_cmd_payl = (T_IPD_CmdAal5VccConfigure *)p_op_msg_send->cmd_msg.ppayload;

	for (i = 0; i < DSL_DP_ATM_PVC_NUMBER; i++)
	{
		if (p_atm_ctx->atm_pvc[i].p_atm_vcc)
			{vcc_cnt++;}
	}
	if (vcc_cnt == 0)
	{
#		if (DSL_DP_ATM_TODO_CHECK == 1)
		/* no VCC found */
#		endif
		return -1;
	}
	p_cmd_payl->NumVcc = (unsigned short)vcc_cnt;

	for (i = 0; i < DSL_DP_ATM_PVC_NUMBER; i++)
	{
		if (p_atm_ctx->atm_pvc[i].p_atm_vcc)
		{
			p_cmd_payl->tVcc[i].Vpi =
				p_atm_ctx->atm_pvc[i].p_atm_vcc->vpi;
			p_cmd_payl->tVcc[i].Vci =
				p_atm_ctx->atm_pvc[i].p_atm_vcc->vci;
			p_cmd_payl->tVcc[i].MuxMethod =
				(p_atm_ctx->atm_pvc[i].mpoa_mode == e_mpoa_mode_vcmux) ?
					SAR_VC_MUX : SAR_LLC_ENCAP;
			/* 0D: EoA without FCS, 1D: EoA with FCS, 2D: PPPoA, 3D: IPoA */
			switch (p_atm_ctx->atm_pvc[i].mpoa_type)
			{
			case e_mpoa_type_eoa_wo_fcs:
				p_cmd_payl->tVcc[i].MpoaType = 0;
				break;
			case e_mpoa_type_eoa_w_fcs:
				p_cmd_payl->tVcc[i].MpoaType = 1;
				break;
			case e_mpoa_type_pppoa:
				p_cmd_payl->tVcc[i].MpoaType = 2;
				break;
			case e_mpoa_type_ipoa:
				p_cmd_payl->tVcc[i].MpoaType = 3;
				break;
			default:
				return -1;
			}
			p_cmd_payl->tVcc[i].IpVer = 0; /* IPv4 */
			if (p_cmd_payl->tVcc[i].MpoaType < 2)
			{
				if (p_cmd_payl->tVcc[i].MuxMethod == SAR_LLC_ENCAP)
					p_cmd_payl->tVcc[i].Action = DSL_DP_GLOBAL_CFG_ATM_VCC_ACTION_EOA_LLC;
				else
					p_cmd_payl->tVcc[i].Action = DSL_DP_GLOBAL_CFG_ATM_VCC_ACTION_EOA_VCMUX;
			}
			else
				{p_cmd_payl->tVcc[i].Action = 0;}
			p_cmd_payl->tVcc[i].VlanTabIndex = i; /* each VCC shall point to one VLAN entry */
		}
	}

	return 0;
#else
	DSL_DP_FCT_TRACE;

	pr_err("DSL_DP(%s) - ATM not supported\n", __func__);

	return -1;
#endif
}


#if !defined(IPD_CMD_AAL5_VLAN_CONFIGURE)
#	error "VRX618 DP Driver - ATM setup, missing FW msg define - IPD_CMD_AAL5_VLAN_CONFIGURE"
#endif

/* Message ID for CMD_AAL5_Vlan_Configure.
   IPD_CMD_AAL5_VLAN_CONFIGURE 0x9118u

   #NumVlan = 0 (max 16, SAR_MAX_NUM_VCC)
   # VLAN Entry[SAR_MAX_NUM_VCC]:
      - VlanId = 0
      - VlanPrio = 0 (0-7)
*/
static int fw_msg_set__aal5_vlan_cfg(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_gfast_pmi_msg_cb_s *p_pmi_msg_cb,
	int line_num)
{
#if (DRV_DSL_DP_SUPPORT_ATM == 1)
	int i, vcc_cnt = 0;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = &p_plat_ctx->atm_ctx;
	struct dsl_gfast_pmi_op_dev_msg_send_s *p_op_msg_send = &p_pmi_msg_cb->op_msg_send;
	T_IPD_CmdAal5VlanConfigure *p_cmd_payl;

	DSL_DP_FCT_TRACE;

	/* callback setup */
	fw_msg_set__op_dev_msg_send_setup(p_pmi_msg_cb);
	p_pmi_msg_cb->line_num = line_num;

	/* FW msg header setup */
	p_op_msg_send->cmd_msg.msgid = IPD_CMD_AAL5_VLAN_CONFIGURE;
	p_op_msg_send->cmd_msg.control = 0x00D0; /* set source id */
	p_op_msg_send->cmd_msg.offset = 0;

	/*
	   FW msg payload setup
	   - use same number of entries like in VCC table, even if all zero
	*/
	p_op_msg_send->cmd_msg.paylsize_byte = (unsigned short)sizeof(T_IPD_CmdAal5VlanConfigure);
	p_cmd_payl = (T_IPD_CmdAal5VlanConfigure *)p_op_msg_send->cmd_msg.ppayload;

	for (i = 0; i < DSL_DP_ATM_PVC_NUMBER; i++)
	{
		if (p_atm_ctx->atm_pvc[i].p_atm_vcc)
			{vcc_cnt++;}
	}
	if (vcc_cnt == 0)
	{
#		if (DSL_DP_ATM_TODO_CHECK == 1)
		/* no VCC found */
#		endif
		return -1;
	}
	p_cmd_payl->NumVlan = vcc_cnt;

	return 0;
#else
	DSL_DP_FCT_TRACE;

	pr_err("DSL_DP(%s) - ATM not supported\n", __func__);

	return -1;
#endif
}


#if !defined(IPD_CMD_AAL5_QUEUE_CONFIGURE)
#	error "VRX618 DP Driver - ATM setup, missing FW msg define - IPD_CMD_AAL5_QUEUE_CONFIGURE"
#endif

/* Message ID for CMD_AAL5_Queue_Configure.
   IPD_CMD_AAL5_QUEUE_CONFIGURE 0x9116u

   # NumQid = 0 (default, max = 16, SAR_MAX_NUM_QOS_QUEUES)
   # QID Entry[SAR_MAX_NUM_QOS_QUEUES]
      - Qid 0 (0 -15)
      - Priority = 0 (0 - 15)
      - VccTabIndex = 0
*/
static int fw_msg_set__aal5_queue_cfg(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_gfast_pmi_msg_cb_s *p_pmi_msg_cb,
	int line_num)
{
#if (DRV_DSL_DP_SUPPORT_ATM == 1)
	int i, vcc_cnt = 0;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = &p_plat_ctx->atm_ctx;
	struct dsl_gfast_pmi_op_dev_msg_send_s *p_op_msg_send = &p_pmi_msg_cb->op_msg_send;
	T_IPD_CmdAal5QueueConfigure *p_cmd_payl;

	DSL_DP_FCT_TRACE;

	/* callback setup */
	fw_msg_set__op_dev_msg_send_setup(p_pmi_msg_cb);
	p_pmi_msg_cb->line_num = line_num;

	/* FW msg header setup */
	p_op_msg_send->cmd_msg.msgid = IPD_CMD_AAL5_QUEUE_CONFIGURE;
	p_op_msg_send->cmd_msg.control = 0x00D0; /* set source id */
	p_op_msg_send->cmd_msg.offset = 0;

	/* FW msg payload setup */
	p_op_msg_send->cmd_msg.paylsize_byte = (unsigned short)sizeof(T_IPD_CmdAal5QueueConfigure);
	p_cmd_payl = (T_IPD_CmdAal5QueueConfigure *)p_op_msg_send->cmd_msg.ppayload;

	for (i = 0; i < DSL_DP_ATM_PVC_NUMBER; i++)
	{
		if (p_atm_ctx->atm_pvc[i].p_atm_vcc)
			{vcc_cnt++;}
	}
	if (vcc_cnt == 0)
	{
#		if (DSL_DP_ATM_TODO_CHECK == 1)
		/* no VCC found */
#		endif
		return -1;
	}
	p_cmd_payl->NumQid = vcc_cnt;

	for (i = 0; i < DSL_DP_ATM_PVC_NUMBER; i++)
	{
		if (p_atm_ctx->atm_pvc[i].p_atm_vcc)
		{
			/* assign FW internal IDs and indices */
			p_cmd_payl->tQid[i].Qid = p_atm_ctx->atm_pvc[i].prio_queue_map[0];
			p_cmd_payl->tQid[i].Priority = i;
			p_cmd_payl->tQid[i].VccTabIndex = i;
		}
	}

	return 0;
#else
	DSL_DP_FCT_TRACE;

	pr_err("DSL_DP(%s) - ATM not supported\n", __func__);

	return -1;
#endif
}

#if !defined(IPD_CMD_TRAFFIC_CONTROL)
#	error "VRX618 DP Driver - missing FW msg define - IPD_CMD_TRAFFIC_CONTROL"
#endif

/* DSL FW Msg: IPD_CMD_TRAFFIC_CONTROL
*/
static int fw_msg_set__traffic_control_set(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_gfast_pmi_msg_cb_s *p_pmi_msg_cb,
	int line_num,
	unsigned short rx_traffic_cfg)
{
	struct dsl_gfast_pmi_op_dev_msg_send_s *p_op_msg_send = &p_pmi_msg_cb->op_msg_send;
	T_IPD_CmdTrafficControl *p_cmd_payl;

	DSL_DP_FCT_TRACE;

	fw_msg_set__op_dev_msg_send_setup(p_pmi_msg_cb);
	p_pmi_msg_cb->line_num = line_num;

	p_op_msg_send->cmd_msg.msgid = IPD_CMD_TRAFFIC_CONTROL;
	p_op_msg_send->cmd_msg.control = 0x00D0; /* set source id */
	p_op_msg_send->cmd_msg.offset = 0;

	p_op_msg_send->cmd_msg.paylsize_byte = (unsigned short)sizeof(T_IPD_CmdTrafficControl);
	p_cmd_payl = (T_IPD_CmdTrafficControl *)p_op_msg_send->cmd_msg.ppayload;
	p_cmd_payl->RxControl = rx_traffic_cfg;

	return 0;
}

#if (DSL_DP_SUPPORT_DATA_PATH_CONFIGURE == 1)

#if !defined(IPD_CMD_DATA_PATH_CONFIGURE)
#	error "VRX618 DP Driver - missing FW msg define - IPD_CMD_DATA_PATH_CONFIGURE"
#endif
/* Message ID for CMD_DATA_PATH_Configure.
   IPD_CMD_DATA_PATH_CONFIGURE 0x8107u

   # Subif
*/
static int fw_msg_set__data_path_cfg(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_gfast_pmi_msg_cb_s *p_pmi_msg_cb,
	int line_num,
	int subif_num)
{
	struct dsl_gfast_pmi_op_dev_msg_send_s *p_op_msg_send = &p_pmi_msg_cb->op_msg_send;
	T_IPD_CmdDataPathConfigure *p_cmd_payl;

	DSL_DP_FCT_TRACE;

	fw_msg_set__op_dev_msg_send_setup(p_pmi_msg_cb);
	p_pmi_msg_cb->line_num = line_num;

	p_op_msg_send->cmd_msg.msgid = IPD_CMD_DATA_PATH_CONFIGURE;
	p_op_msg_send->cmd_msg.control = 0x00D0; /* set source id */
	p_op_msg_send->cmd_msg.offset = 0;

	p_op_msg_send->cmd_msg.paylsize_byte = (unsigned short)sizeof(T_IPD_CmdDataPathConfigure);
	p_cmd_payl = (T_IPD_CmdDataPathConfigure *)p_op_msg_send->cmd_msg.ppayload;
	p_cmd_payl->Subif = subif_num;

	return 0;
}
#endif	/* #if (DSL_DP_SUPPORT_DATA_PATH_CONFIGURE == 1) */

/* setup a message out from the driver context / configuration
*/
static int fw_msg_set__from_ctx(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_gfast_pmi_msg_cb_s *p_pmi_msg_cb,
	int line_num,
	unsigned int msg_op)
{
	int retval;

	DSL_DP_FCT_TRACE;

	switch (msg_op)
	{
	case DP_FW_MSG__MODEM_FSM_STATE_GET:
		retval = fw_msg_set__fsm_state_get(
			p_plat_ctx, p_pmi_msg_cb, line_num);
		break;
	case DP_FW_MSG__VERSION_INFO_GET:
		retval = fw_msg_set__version_info_get(
			p_plat_ctx, p_pmi_msg_cb, line_num);
		break;
	case DP_FW_MSG__AAL5_QUEUE_CFG:
		retval = fw_msg_set__aal5_queue_cfg(
			p_plat_ctx, p_pmi_msg_cb, line_num);
		break;
	case DP_FW_MSG__AAL5_VCC_CFG:
		retval = fw_msg_set__aal5_vcc_cfg(
			p_plat_ctx, p_pmi_msg_cb, line_num);
		break;
	case DP_FW_MSG__AAL5_VLAN_CFG:
		retval = fw_msg_set__aal5_vlan_cfg(
			p_plat_ctx, p_pmi_msg_cb, line_num);
		break;
	default:
		pr_err("DSL_DP(%s) - msg_op=%d not supported\n", __func__, msg_op);
		return -1;
	}

	if (retval != 0)
	{
		pr_err("DSL_DP(%s) - msg_op=%d failed\n", __func__, msg_op);
	}
	return retval;
}

/* setup a DSL FW message send operation for the workqueue processing
   !!! interrupt level !!!

   - create an operation entry
   - add it to the list
   - trigger work queue execution
*/
static struct dp_drv_fw_msg_op_entry_s *fw_msg_send__wq_entry_alloc(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data,
	struct dp_drv_fw_msg_ctrl_s *p_fw_msg_ctrl)
{
	struct dp_drv_fw_msg_op_entry_s *p_fw_msg_op;

	DSL_DP_FCT_TRACE;

	p_fw_msg_op = (struct dp_drv_fw_msg_op_entry_s *)
		kmalloc(sizeof(struct dp_drv_fw_msg_op_entry_s), GFP_ATOMIC);
	if (!p_fw_msg_op)
	{
		pr_err("DSL_DP(%s) - work queue entry alloc failed\n", __func__);
		return NULL;
	}

	memset(p_fw_msg_op, 0x0, sizeof(struct dp_drv_fw_msg_op_entry_s));
	p_fw_msg_op->p_plat_ctx = p_plat_ctx;
	p_fw_msg_op->p_if_data = p_if_data;
	p_fw_msg_op->p_fw_msg_ctrl = p_fw_msg_ctrl;

	return p_fw_msg_op;
}

static void fw_msg_send__wq_entry_free(
	struct dp_drv_fw_msg_op_entry_s **pp_fw_msg_op)
{
	struct dp_drv_fw_msg_op_entry_s *p_fw_msg_op = NULL;

	if (pp_fw_msg_op)
	{
		p_fw_msg_op = *pp_fw_msg_op;
		*pp_fw_msg_op = NULL;
	}

	if (p_fw_msg_op)
		kfree(p_fw_msg_op);

	return;
}

static int fw_msg_send__wq_entry_add(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dp_drv_fw_msg_ctrl_s *p_fw_msg_ctrl,
	struct dp_drv_fw_msg_op_entry_s *p_fw_msg_op)
{
	DSL_DP_FCT_TRACE;

	spin_lock_bh(&p_fw_msg_ctrl->fw_msg_lock);
	list_add(&p_fw_msg_op->op_entry, &p_fw_msg_ctrl->op_head);
	spin_unlock_bh(&p_fw_msg_ctrl->fw_msg_lock);
	queue_work(system_wq, &p_fw_msg_ctrl->fw_msg_work);

	return 0;
}

/* Work queue function to send out a FW message
  - the message operation is stored in a linux list (added before)
  - send all available message operations from the list
*/
static void fw_msg_send__wq_exec(struct work_struct *work)
{
	int retval;
	struct list_head *p_curr;
	struct dp_drv_fw_msg_ctrl_s *p_fw_msg_ctrl;
	struct dp_drv_fw_msg_op_entry_s *p_fw_msg_op;

	DSL_DP_FCT_TRACE;

	/* container_of(pointer, container_type, container_field) */
	p_fw_msg_ctrl = container_of(work, struct dp_drv_fw_msg_ctrl_s, fw_msg_work);
	while (1)
	{
		p_fw_msg_op = NULL;
		spin_lock_bh(&p_fw_msg_ctrl->fw_msg_lock);
		if (list_empty(&p_fw_msg_ctrl->op_head))
		{
			spin_unlock_bh(&p_fw_msg_ctrl->fw_msg_lock);
			break;
		}
		p_curr = p_fw_msg_ctrl->op_head.next;
		p_fw_msg_op = list_entry(p_curr, struct dp_drv_fw_msg_op_entry_s, op_entry);
		list_del(p_curr);
		spin_unlock_bh(&p_fw_msg_ctrl->fw_msg_lock);

		if (!p_fw_msg_op)
			{break;}

		DSL_DP_FW_MSG_LOCK_GET(p_fw_msg_ctrl);
		if (p_fw_msg_op->msg_op)
		{
			/* if the msg operation is set, the setup of the message
			   has to be done her (setup from the context */
			if ((retval = fw_msg_set__from_ctx(
				p_fw_msg_op->p_plat_ctx, &p_fw_msg_op->pmi_msg_cb,
				p_fw_msg_op->line_num, p_fw_msg_op->msg_op)) != 0)
			{
				DSL_DP_FW_MSG_LOCK_RELEASE(p_fw_msg_ctrl);
				fw_msg_send__wq_entry_free(&p_fw_msg_op);
				continue;
			}
		}

		(void)fw_msg_send__pmi_cb(
			p_fw_msg_op->p_if_data,
			p_fw_msg_op->p_plat_ctx->pcie_if_num,
			p_fw_msg_op->pmi_msg_cb.line_num,
			&p_fw_msg_op->pmi_msg_cb.op_msg_send);
		DSL_DP_FW_MSG_LOCK_RELEASE(p_fw_msg_ctrl);
		fw_msg_send__wq_entry_free(&p_fw_msg_op);
	}

	return;
}

static int fw_cfg_basic_init(
	struct dp_drv_fw_msg_ctrl_s *p_fw_msg_ctrl)
{
	dpos_memset(p_fw_msg_ctrl, 0x0, sizeof(struct dp_drv_fw_msg_ctrl_s));
	spin_lock_init(&p_fw_msg_ctrl->fw_msg_lock);
	sema_init(&p_fw_msg_ctrl->fw_msg_sem, 1);
	INIT_WORK(&p_fw_msg_ctrl->fw_msg_work, fw_msg_send__wq_exec);
	INIT_LIST_HEAD(&p_fw_msg_ctrl->op_head);
	p_fw_msg_ctrl->struct_size = sizeof(struct dp_drv_fw_msg_ctrl_s);

	return 0;
}

static int fw_cfg_basic_release(
	struct dp_drv_fw_msg_ctrl_s *p_fw_msg_ctrl)
{
	if (p_fw_msg_ctrl->struct_size == sizeof(struct dp_drv_fw_msg_ctrl_s))
	{
		(void)cancel_work_sync(&p_fw_msg_ctrl->fw_msg_work);
	}
	dpos_memset(p_fw_msg_ctrl, 0x0, sizeof(struct dp_drv_fw_msg_ctrl_s));

	return 0;
}

#endif	/* #if defined(DSL_GFAST_PMI_OP_DEV_MSG_SEND) */


/* === Global API =================
*/

int dp_drv_fw_cfg_basic_init(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
#if (DRV_DSL_DP_SUPPORT_MSG_SEND_CB == 1)
	int i, retval = 0;
	struct dp_drv_fw_msg_ctrl_s *p_fw_msg_ctrl = NULL;

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	for (i = 0; i < DSL_DP_MAX_LINES; i++)
	{
		if (p_plat_ctx->line_info[i].p_fw_msg_ctrl != NULL)
		{
			retval = -1;
			continue;
		}
		p_fw_msg_ctrl = kmalloc(sizeof(struct dp_drv_fw_msg_ctrl_s), GFP_KERNEL);
		if (p_fw_msg_ctrl == NULL)
		{
			retval = -1;
			continue;
		}
		(void)fw_cfg_basic_init(p_fw_msg_ctrl);
		p_plat_ctx->line_info[i].p_fw_msg_ctrl = p_fw_msg_ctrl;
	}
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return retval;
#else
	return 0;
#endif
}

int dp_drv_fw_cfg_basic_release(
	struct dsl_dp_plat_ctx_s *p_plat_ctx)
{
#if (DRV_DSL_DP_SUPPORT_MSG_SEND_CB == 1)
	int i;
	struct dp_drv_fw_msg_ctrl_s *p_fw_msg_ctrl = NULL;

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	for (i = 0; i < DSL_DP_MAX_LINES; i++)
	{
		p_fw_msg_ctrl = p_plat_ctx->line_info[i].p_fw_msg_ctrl;
		p_plat_ctx->line_info[i].p_fw_msg_ctrl = NULL;
		if (p_fw_msg_ctrl == NULL)
			{continue;}
		(void)fw_cfg_basic_release(p_fw_msg_ctrl);
		kfree(p_fw_msg_ctrl);
	}
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return 0;

#else
	return 0;
#endif
}

int dp_drv_fw_msg_send__pmi_cb_traffic_ctrl(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	int line_num,
	unsigned short rx_traffic_cfg,
	int wq_exec)
{
#if (DRV_DSL_DP_SUPPORT_MSG_SEND_CB == 1)
	int retval;
	unsigned int pcie_if_num = p_plat_ctx->pcie_if_num;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;
	struct dp_drv_fw_msg_ctrl_s *p_fw_msg_ctrl;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!p_if_data->pcie_cb_fct_v1.f_cb_pcie_pmi_operation)
		{return -1;}
	if (!(p_fw_msg_ctrl = DSL_DP_FW_MSG_CTRL_GET(p_plat_ctx, line_num)))
		{return -1;}

	if (in_interrupt() || wq_exec)
	{
		struct dp_drv_fw_msg_op_entry_s *p_fw_msg_op = NULL;

		if ((p_fw_msg_op = fw_msg_send__wq_entry_alloc(
				p_plat_ctx, p_if_data, p_fw_msg_ctrl)) == NULL)
			{return -1;}
		(void)fw_msg_set__traffic_control_set(
			p_plat_ctx, &p_fw_msg_op->pmi_msg_cb,
			line_num, rx_traffic_cfg);

		/* msg setup done - no msg_op required */
		p_fw_msg_op->msg_op = 0 /* DP_FW_MSG__TRAFFIC_CONTROL_SET */;
		/* pass p_fw_msg_op to a queue */
		retval = fw_msg_send__wq_entry_add(
			p_plat_ctx, p_fw_msg_ctrl, p_fw_msg_op);
	}
	else
	{
		DSL_DP_FW_MSG_LOCK_GET(p_fw_msg_ctrl);
		(void)fw_msg_set__traffic_control_set(
			p_plat_ctx, &p_fw_msg_ctrl->pmi_msg_cb,
			line_num, rx_traffic_cfg);
		retval = fw_msg_send__pmi_cb(
			p_if_data, p_plat_ctx->pcie_if_num, line_num,
			&p_fw_msg_ctrl->pmi_msg_cb.op_msg_send);
		DSL_DP_FW_MSG_LOCK_RELEASE(p_fw_msg_ctrl);
	}

	return retval;

#else
	DSL_DP_FCT_TRACE;
	/* error - Inter-Driver-Com - msg send not supported */
	return -1;

#endif
}

int dp_drv_fw_msg_send__pmi_cb_datapath_cfg(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	int line_num,
	int subif_num,
	int wq_exec)
{
#if (DSL_DP_SUPPORT_DATA_PATH_CONFIGURE == 1)

#if (DRV_DSL_DP_SUPPORT_MSG_SEND_CB == 1)
	int retval;
	unsigned int pcie_if_num = p_plat_ctx->pcie_if_num;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;
	struct dp_drv_fw_msg_ctrl_s *p_fw_msg_ctrl;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!p_if_data->pcie_cb_fct_v1.f_cb_pcie_pmi_operation)
		{return -1;}
	if (!(p_fw_msg_ctrl = DSL_DP_FW_MSG_CTRL_GET(p_plat_ctx, line_num)))
		{return -1;}

	if (in_interrupt() || wq_exec)
	{
		struct dp_drv_fw_msg_op_entry_s *p_fw_msg_op = NULL;

		if ((p_fw_msg_op = fw_msg_send__wq_entry_alloc(
				p_plat_ctx, p_if_data, p_fw_msg_ctrl)) == NULL)
			{return -1;}
		(void)fw_msg_set__data_path_cfg(
			p_plat_ctx, &p_fw_msg_op->pmi_msg_cb,
			line_num, subif_num);

		/* msg setup done - no msg_op required */
		p_fw_msg_op->msg_op = 0 /* DP_FW_MSG__TRAFFIC_CONTROL_SET */;
		retval = fw_msg_send__wq_entry_add(
			p_plat_ctx, p_fw_msg_ctrl, p_fw_msg_op);
	}
	else
	{
		DSL_DP_FW_MSG_LOCK_GET(p_fw_msg_ctrl);
		(void)fw_msg_set__data_path_cfg(
			p_plat_ctx, &p_fw_msg_ctrl->pmi_msg_cb,
			line_num, subif_num);
		retval = fw_msg_send__pmi_cb(
			p_if_data, p_plat_ctx->pcie_if_num, line_num,
			&p_fw_msg_ctrl->pmi_msg_cb.op_msg_send);
		DSL_DP_FW_MSG_LOCK_RELEASE(p_fw_msg_ctrl);
	}

	return retval;

#else
	DSL_DP_FCT_TRACE;
	/* error - Inter-Driver-Com - msg send not supported */
	return -1;
#endif	/* #if (DRV_DSL_DP_SUPPORT_MSG_SEND_CB == 1) */

#else
	/* not required for GRX based systems - dummy call, return success
	*/
	return 0;
#endif	/* #if (DSL_DP_SUPPORT_DATA_PATH_CONFIGURE == 1) */
}


int dp_drv_fw_msg_send__pmi_cb_from_ctx(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	int line_num,
	unsigned int msg_op,
	int wq_exec)
{
#if (DRV_DSL_DP_SUPPORT_MSG_SEND_CB == 1)
	int retval;
	unsigned int pcie_if_num = p_plat_ctx->pcie_if_num;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;
	struct dp_drv_fw_msg_ctrl_s *p_fw_msg_ctrl;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!p_if_data->pcie_cb_fct_v1.f_cb_pcie_pmi_operation)
		{return -1;}
	if (!(p_fw_msg_ctrl = DSL_DP_FW_MSG_CTRL_GET(p_plat_ctx, line_num)))
		{return -1;}

	if (in_interrupt() || wq_exec)
	{
		struct dp_drv_fw_msg_op_entry_s *p_fw_msg_op = NULL;

		if ((p_fw_msg_op = fw_msg_send__wq_entry_alloc(
				p_plat_ctx, p_if_data, p_fw_msg_ctrl)) == NULL)
			{return -1;}

		/* the message setup and send will be done via the worker queue
		   --> set the line number and the msg_op within the control struct. */
		p_fw_msg_op->msg_op = msg_op;
		p_fw_msg_op->line_num = line_num;
		/* pass p_fw_msg_op to a queue */
		retval = fw_msg_send__wq_entry_add(
			p_plat_ctx, p_fw_msg_ctrl, p_fw_msg_op);
	}
	else
	{
		DSL_DP_FW_MSG_LOCK_GET(p_fw_msg_ctrl);
		if ((retval = fw_msg_set__from_ctx(
			p_plat_ctx, &p_fw_msg_ctrl->pmi_msg_cb,
			line_num, msg_op)) == 0)
		{
			retval = fw_msg_send__pmi_cb(
				p_if_data,
				p_plat_ctx->pcie_if_num,
				line_num,
				&p_fw_msg_ctrl->pmi_msg_cb.op_msg_send);
		}
		DSL_DP_FW_MSG_LOCK_RELEASE(p_fw_msg_ctrl);
	}

	return retval;

#else
	DSL_DP_FCT_TRACE;
	/* error - Inter-Driver-Com - msg send not supported */
	return -1;
#endif
}


