/****************************************************************************

         Copyright (c) 2020 - 2021, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation
         Copyright (c) 2011 - 2016 Lantiq Beteiligungs-GmbH & Co. KG

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   DSL Phy Management Interface (PMI), Common Part
*/

#include "ifx_types.h"

#include "drv_dsl_pmi_config.h"
#include "drv_dsl_pmi_osmap.h"
#include "drv_dsl_pmi_debug.h"
#include "drv_dsl_pmi_interface.h"
#include "drv_dsl_pmi_error.h"
#include "drv_dsl_pmi_statistics.h"

#include "drv_dsl_pmi_ioctl_fct.h"
#include "drv_dsl_pmi_dev_access.h"
#include "drv_dsl_pmi_reg_defines.h"
#include "drv_dsl_pmi_api.h"
#include "drv_dsl_pmi_fw_dl.h"
#include "drv_dsl_pmi_fw_include.h"
#include "drv_dsl_pmi_dbg_streams_api.h"
#include "drv_dsl_pmi_tfw_api.h"

#if (DSL_PMI_SUPPORT_FW_DBG_BUF == 1)
#	include "drv_dsl_pmi_fw_dbg_buf_api.h"
#endif

#if (DSL_PMI_PLATFORM_DATA_VERSION_USED)
	/* Platform device - include PMI platform data */
#	include "vrx618_dsl_pcie_callback_data.h"
#endif

#ifdef __GNUC__
#	define DSL_PMI_FCT_IS_NOT_USED __attribute__ ((unused))
#else
#	define DSL_PMI_FCT_IS_NOT_USED
#endif

#ifdef PMI_STATIC
#undef PMI_STATIC
#endif

#ifdef PMI_DEBUG
#define PMI_STATIC
#else
#define PMI_STATIC	static
#endif

#define DRV_PMI_LOCK_GLB_CFG_GET \
		(void)pmios_lockget(&g_pmi_control_lock)
#define DRV_PMI_LOCK_GLB_CFG_RELEASE \
		(void)pmios_lockrelease(&g_pmi_control_lock)

#define DRV_PMI_LOCK_GLB_REG_GET \
		(void)pmios_lockget(&g_pmi_reg_acc_lock)
#define DRV_PMI_LOCK_GLB_REG_RELEASE \
		(void)pmios_lockrelease(&g_pmi_reg_acc_lock)

/* transmit window size for normal message handling
   current: transmit window = 1 --> only 1 msg can be pending */
#define PMI_CMD_TRANSMIT_WINDOW		1
#define PMI_GTRANS_BUF_SIZE_BYTE	0x400

#define PMI_EVT_FIFO_TAG	0x11223344

/* for testing only */
#define PMI_DRV_TEST_EVT_OVERFLOW	0

/* global buffer used for data transfere */
struct pmi_buffer_s
{
	IFX_uint8_t *p_data;
	IFX_uint_t size_byte;
	IFX_int_t use_count;
};

/* event messages - fifo header */
struct pmi_fifo_msg_hdr_s
{
	IFX_uint32_t tag;
	IFX_uint32_t time;
};

struct pmi_fifo_msg_s
{
	struct pmi_fifo_msg_hdr_s hdr;
	IFX_ulong_t data[1];
};

/* defines the boot command FW start message */
struct vrx618_cmd_boot_fw_start_msg_s
{
	struct pmi_dev_msg_hdr_s hdr;
	struct vrx618_cmd_boot_fw_start_s payload;
};

/* defines the boot command FW flash buffer get message */
struct vrx618_cmd_boot_flash_buffer_get_msg_s
{
	struct pmi_dev_msg_hdr_s hdr;
	struct vrx618_cmd_boot_flash_buffer_get_s payload;
};

/* defines the boot command FW flash control message */
struct vrx618_cmd_boot_flash_control_msg_s
{
	struct pmi_dev_msg_hdr_s hdr;
	struct vrx618_cmd_boot_flash_control_s payload;
};


#if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
/* Data struct for IVE Driver thread handling */
struct pmi_periodic_thr_data_s
{
	IFX_int_t thr_num;
	struct dsl_pmi_dev_context_s *p_device_list;

	pmios_event_t  evt_wakeup;
	volatile IFX_boolean_t  b_need_wakeup;
	volatile IFX_boolean_t  b_wakeup_call;
};

/* periodic thread data, statistics */
static struct pmi_periodic_thr_data_s pmi_periodic_thr_data[DRV_PMI_N_PERIODIC_THREADS];
static pmios_thr_ctrl_t pmios_thr_ctrl_irq[DRV_PMI_N_PERIODIC_THREADS];
volatile struct dsl_pmi_thr_statistics_s g_dsl_pmi_thr_statistics[DRV_PMI_N_PERIODIC_THREADS];

/* set if a message cmd is pending (wait for ack) */
static volatile IFX_uint8_t pmi_msg_pending[DSL_PMI_MAX_SUPPORTED_DEVICES];
/* set if an event has been received, expect additional ones (debug streams) */
static volatile IFX_uint8_t pmi_evt_poll_cnt[DSL_PMI_MAX_SUPPORTED_DEVICES];

/* Activ polling: device ports which have requested a wakeup (Wait for ACK) */
/* PMI_STATIC IFX_uint8_t ive_poll_wakeup_dev[DSL_PMI_MAX_SUPPORTED_DEVICES]; */
#endif   /* #if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1) */

/* Event Polling: default poll count */
#define DRV_PMI_EVT_POLL_CNT_DEF	10

#if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
#	define DSL_PMI_THR_STAT_MAX_SLEEP_SET(THR_NUM, CURR_VAL) \
		/*lint -e{717}*/ \
		do {if ((CURR_VAL) > g_dsl_pmi_thr_statistics[(THR_NUM)].max_sleep_ms) \
			{g_dsl_pmi_thr_statistics[(THR_NUM)].max_sleep_ms = (CURR_VAL);}} while (0)
#	define DSL_PMI_THR_STAT_MAX_PROCESS_SET(THR_NUM, CURR_VAL) \
		/*lint -e{717}*/ \
		do {if ((CURR_VAL) > g_dsl_pmi_thr_statistics[(THR_NUM)].max_process_ms) \
			{g_dsl_pmi_thr_statistics[(THR_NUM)].max_process_ms = (CURR_VAL);}} while (0)
#	define DSL_PMI_THR_STAT_MAX_LOOP_SET(THR_NUM, CURR_VAL) \
		/*lint -e{717}*/ \
		do {if ((CURR_VAL) > g_dsl_pmi_thr_statistics[(THR_NUM)].max_loop_ms) \
			{g_dsl_pmi_thr_statistics[(THR_NUM)].max_loop_ms = (CURR_VAL);}} while (0)

#	define DRV_PMI_THR_SLEEP_ACT_SET(THR_NUM, NEW_CNT) \
		/*lint -e{717} */ \
		do {g_dsl_pmi_thr_statistics[(THR_NUM)].sleep_act_cnt = (NEW_CNT);} while (0)
#	define DRV_PMI_THR_SLEEP_ACT_INC(THR_NUM) \
		/*lint -e{717} */ \
		do {g_dsl_pmi_thr_statistics[(THR_NUM)].sleep_act_cnt++;} while (0)
#	define DRV_PMI_THR_SLEEP_ZERO_CNT_SET(THR_NUM, NEW_CNT) \
		/*lint -e{717} */ \
		do {g_dsl_pmi_thr_statistics[(THR_NUM)].sleep_zero_cnt = (NEW_CNT);} while (0)
#	define DRV_PMI_THR_SLEEP_ZERO_CNT_INC(THR_NUM) \
		/*lint -e{717} */ \
		do {g_dsl_pmi_thr_statistics[(THR_NUM)].sleep_zero_cnt++;} while (0)
#	define DRV_PMI_THR_SLEEP_HALF_CNT_SET(THR_NUM, NEW_CNT) \
		/*lint -e{717} */ \
		do {g_dsl_pmi_thr_statistics[(THR_NUM)].sleep_half_cnt = (NEW_CNT);} while (0)
#	define DRV_PMI_THR_SLEEP_HALF_CNT_INC(THR_NUM) \
		/*lint -e{717} */ \
		do {g_dsl_pmi_thr_statistics[(THR_NUM)].sleep_half_cnt++;} while (0)
#	define DRV_PMI_THR_SLEEP_FULL_CNT_SET(THR_NUM, NEW_CNT) \
		/*lint -e{717} */ \
		do {g_dsl_pmi_thr_statistics[(THR_NUM)].sleep_full_cnt = (NEW_CNT);} while (0)
#	define DRV_PMI_THR_SLEEP_FULL_CNT_INC(THR_NUM) \
		/*lint -e{717} */ \
		do {g_dsl_pmi_thr_statistics[(THR_NUM)].sleep_full_cnt++;} while (0)

#	define DRV_PMI_MSG_PENDING_GET(DEV_NUM) pmi_msg_pending[(DEV_NUM)]
#	define DRV_PMI_MSG_PENDING_ISSET(DEV_NUM) ((pmi_msg_pending[(DEV_NUM)] > 0) ? 1 : 0)
#	define DRV_PMI_MSG_PENDING_SET(DEV_NUM, NEW_VAL) \
		/*lint -e{717}*/ \
		do {pmi_msg_pending[(DEV_NUM)] = (NEW_VAL);} while (0)
#	define DRV_PMI_MSG_PENDING_ADD(DEV_NUM, ADD_VAL) \
		/*lint -e{717}*/ \
		do {pmi_msg_pending[(DEV_NUM)] += (ADD_VAL);} while (0)
#	define DRV_PMI_MSG_PENDING_DEC(DEV_NUM) \
		/*lint -e{717}*/ \
		do {if (DRV_PMI_MSG_PENDING_ISSET(DEV_NUM)) \
			{pmi_msg_pending[(DEV_NUM)]--;} } while (0)

#	define DRV_PMI_EVT_POLL_CNT_GET(DEV_NUM) pmi_evt_poll_cnt[(DEV_NUM)]
#	define DRV_PMI_EVT_POLL_CNT_ISSET(DEV_NUM) ((pmi_evt_poll_cnt[(DEV_NUM)] > 0) ? 1 : 0)
#	define DRV_PMI_EVT_POLL_CNT_SET(DEV_NUM, NEW_VAL) \
		/*lint -e{717}*/ \
		do {pmi_evt_poll_cnt[(DEV_NUM)] = (NEW_VAL);} while (0)
#	define DRV_PMI_EVT_POLL_CNT_ADD(DEV_NUM, ADD_VAL) \
		/*lint -e{717}*/ \
		do {if (!DRV_PMI_EVT_POLL_CNT_ISSET(DEV_NUM)) \
			{pmi_evt_poll_cnt[(DEV_NUM)] += (ADD_VAL);} } while (0)
#	define DRV_PMI_EVT_POLL_CNT_DEC(DEV_NUM) \
		/*lint -e{717}*/ \
		do {if (DRV_PMI_EVT_POLL_CNT_ISSET(DEV_NUM)) \
			{pmi_evt_poll_cnt[(DEV_NUM)]--;} } while (0)

#else
#	define DSL_PMI_THR_STAT_MAX_SLEEP_SET(THR_NUM, CURR_VAL)
#	define DSL_PMI_THR_STAT_MAX_PROCESS_SET(THR_NUM, CURR_VAL)
#	define DSL_PMI_THR_STAT_MAX_LOOP_SET(THR_NUM, CURR_VAL)
#	define DRV_PMI_THR_SLEEP_ACT_SET(THR_NUM, NEW_CNT)
#	define DRV_PMI_THR_SLEEP_ACT_INC(THR_NUM)
#	define DRV_PMI_THR_SLEEP_ZERO_CNT_SET(THR_NUM, NEW_CNT)
#	define DRV_PMI_THR_SLEEP_ZERO_CNT_INC(THR_NUM)
#	define DRV_PMI_THR_SLEEP_HALF_CNT_SET(THR_NUM, NEW_CNT)
#	define DRV_PMI_THR_SLEEP_HALF_CNT_INC(THR_NUM)
#	define DRV_PMI_THR_SLEEP_FULL_CNT_SET(THR_NUM, NEW_CNT)
#	define DRV_PMI_THR_SLEEP_FULL_CNT_INC(THR_NUM)


#	define DRV_PMI_MSG_PENDING_GET(DEV_NUM) 0
#	define DRV_PMI_MSG_PENDING_ISSET(DEV_NUM) 0
#	define DRV_PMI_MSG_PENDING_SET(DEV_NUM, NEW_VAL)
#	define DRV_PMI_MSG_PENDING_ADD(DEV_NUM, ADD_VAL)
#	define DRV_PMI_MSG_PENDING_DEC(DEV_NUM)

#	define DRV_PMI_EVT_POLL_CNT_GET(DEV_NUM) 0
#	define DRV_PMI_EVT_POLL_CNT_ISSET(DEV_NUM) 0
#	define DRV_PMI_EVT_POLL_CNT_SET(DEV_NUM, NEW_VAL)
#	define DRV_PMI_EVT_POLL_CNT_ADD(DEV_NUM, ADD_VAL)
#	define DRV_PMI_EVT_POLL_CNT_DEC(DEV_NUM)

#endif	/* #if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1) */


#if (DSL_PMI_SUPPORT_MSG_PROT_TRACE == 1)

#	define DRV_PMI_MSG_PROT_STAT_RESET(P_INST) \
		/*lint -e{717} */ \
		do {pmios_memset(&(P_INST)->msg_prot_stat, 0x0, \
			sizeof(struct pmi_msg_prot_stat_s));} while (0)
#	define DRV_PMI_MSG_PROT_IOCTL_ENTER_SET(P_INST) \
		/*lint -e{717} */ \
		do {(P_INST)->msg_prot_stat.ioctl_enter_ms = \
			pmios_elapsedtimeget_ms(0);} while (0)
#	define DRV_PMI_MSG_PROT_IOCTL_LEAVE_SET(P_INST) \
		/*lint -e{717} */ \
		do {(P_INST)->msg_prot_stat.ioctl_leave_ms = \
			pmios_elapsedtimeget_ms((P_INST)->msg_prot_stat.ioctl_enter_ms);} while (0)
#	define DRV_PMI_MSG_PROT_CMD_WAIT_FOR_WR_SET(P_INST) \
		/*lint -e{717} */ \
		do {(P_INST)->msg_prot_stat.cmd_wait_for_wr_ms = \
			pmios_elapsedtimeget_ms((P_INST)->msg_prot_stat.ioctl_enter_ms);} while (0)
#	define DRV_PMI_MSG_PROT_CMD_WR_TOUT_SET(P_INST) \
		/*lint -e{717} */ \
		do {(P_INST)->msg_prot_stat.cmd_wr_tout_ms = \
			pmios_elapsedtimeget_ms((P_INST)->msg_prot_stat.ioctl_enter_ms);} while (0)
#	define DRV_PMI_MSG_PROT_CMD_WR_SET(P_INST) \
		/*lint -e{717} */ \
		do {(P_INST)->msg_prot_stat.cmd_wr_ms_raw = pmios_elapsedtimeget_ms(0);\
			(P_INST)->msg_prot_stat.cmd_wr_ms = \
			pmios_elapsedtimeget_ms((P_INST)->msg_prot_stat.ioctl_enter_ms);} while (0)
#	define DRV_PMI_MSG_PROT_ACK_WAIT_FOR_RECV_SET(P_INST) \
		/*lint -e{717} */ \
		do {(P_INST)->msg_prot_stat.ack_wait_for_recv_ms = \
			pmios_elapsedtimeget_ms((P_INST)->msg_prot_stat.ioctl_enter_ms);} while (0)
#	define DRV_PMI_MSG_PROT_ACK_RECV_TOUT_SET(P_INST) \
		/*lint -e{717} */ \
		do {(P_INST)->msg_prot_stat.ack_recv_tout_ms = \
			pmios_elapsedtimeget_ms((P_INST)->msg_prot_stat.ioctl_enter_ms);} while (0)
#	define DRV_PMI_MSG_PROT_ACK_RECV_SET(P_INST) \
		/*lint -e{717} */ \
		do {(P_INST)->msg_prot_stat.ack_recv_ms = \
			pmios_elapsedtimeget_ms((P_INST)->msg_prot_stat.ioctl_enter_ms);} while (0)
#	define DRV_PMI_MSG_PROT_MSGID_SET(P_INST, MSGID) \
		/*lint -e{717} */ \
		do {(P_INST)->msg_prot_stat.msgid = (IFX_uint16_t)((MSGID) & 0xFFFF);} while (0)
#	define DRV_PMI_MSG_PROT_TAN_SET(P_INST, TAN) \
		/*lint -e{717} */ \
		do {(P_INST)->msg_prot_stat.tan = (IFX_uint16_t)((TAN) & 0xFFFF);} while (0)
#	define DRV_PMI_MSG_PROT_MB_STAT_WR_SET(P_INST, MB_STATUS_WR) \
		/*lint -e{717} */ \
		do {(P_INST)->msg_prot_stat.mb_status_wr = (MB_STATUS_WR);} while (0)
#	define DRV_PMI_MSG_PROT_CORE_ID_SET(P_INST) \
		/*lint -e{717} */ \
		do {(P_INST)->msg_prot_stat.processor_id = pmios_smp_processor_id();} while (0)
#else

#	define DRV_PMI_MSG_PROT_STAT_RESET(P_INST)
#	define DRV_PMI_MSG_PROT_IOCTL_ENTER_SET(P_INST)
#	define DRV_PMI_MSG_PROT_IOCTL_LEAVE_SET(P_INST)
#	define DRV_PMI_MSG_PROT_CMD_WAIT_FOR_WR_SET(P_INST)
#	define DRV_PMI_MSG_PROT_CMD_WR_TOUT_SET(P_INST)
#	define DRV_PMI_MSG_PROT_CMD_WR_SET(P_INST)
#	define DRV_PMI_MSG_PROT_ACK_WAIT_FOR_RECV_SET(P_INST)
#	define DRV_PMI_MSG_PROT_ACK_RECV_TOUT_SET(P_INST)
#	define DRV_PMI_MSG_PROT_ACK_RECV_SET(P_INST)
#	define DRV_PMI_MSG_PROT_MSGID_SET(P_INST, MSGID)
#	define DRV_PMI_MSG_PROT_TAN_SET(P_INST, TAN)
#	define DRV_PMI_MSG_PROT_MB_STAT_WR_SET(P_INST, MB_STATUS_WR)
#	define DRV_PMI_MSG_PROT_CORE_ID_SET(P_INST)
#endif	/* #if (DSL_PMI_SUPPORT_MSG_TIME == 1) */


static pmios_lock_t g_pmi_control_lock;
static pmios_lock_t g_pmi_reg_acc_lock;
static struct dsl_pmi_dev_context_s *p_pmi_passiv_poll_list = IFX_NULL;
static struct pmi_buffer_s g_pmi_global_trans_buf;

/* ==========================================================================
   Global variables
   ========================================================================== */
const char g_dsl_pmi_drv_whatversion[] = DSL_PMI_DRV_WHAT_STR;
const IFX_uint_t g_dsl_pmi_drv_feature = 0
#	if (DSL_PMI_ERROR_PRINT == 1)
	| DSL_PMI_DRV_FEATURE_ERR_PRINT
#	endif
#	if (DSL_PMI_DEBUG_PRINT == 1)
	| DSL_PMI_DRV_FEATURE_DBG_PRINT
#	endif
#	if (DSL_PMI_SUPPORT_STATISTICS == 1)
	| DSL_PMI_DRV_FEATURE_STATISTICS
#	endif
#	if (DSL_PMI_SUPPORT_ERROR_STR == 1)
	| DSL_PMI_DRV_FEATURE_ERROR_STR
#	endif
#	if (DSL_PMI_SUPPORT_MSG_TIME == 1)
	| DSL_PMI_DRV_FEATURE_MSG_TIME
#	endif
#	if (DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS == 1)
	| DSL_PMI_DRV_FEATURE_BUILTIN_TESTS
#	endif
#	if (DSL_PMI_SUPPORT_EVT_INSERT == 1)
	| DSL_PMI_DRV_FEATURE_EVT_INSERT
#	endif
#	if (DSL_PMI_SUPPORT_TFW == 1)
	| DSL_PMI_DRV_FEATURE_TFW
#	endif
#	if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	| DSL_PMI_DRV_FEATURE_DBG_STREAMS
#	endif
#	if (DSL_PMI_SUPPORT_FW_DBG_BUF == 1)
	| DSL_PMI_DRV_FEATURE_FW_DBG_BUF
#	endif
#	if (DSL_PMI_SUPPORT_FLASH_PROGRAMMING == 1)
	| DSL_PMI_DRV_FEATURE_FLASH_PROGR
#	endif
#	if (DSL_PMI_SUPPORT_DRR_ACCESS == 1)
	| DSL_PMI_DRV_FEATURE_DRR_ACCESS
#	endif
#	if (DSL_PMI_SUPPORT_THERMAL == 1)
	| DSL_PMI_DRV_FEATURE_SUPPORT_THERMAL
#	endif
#	if (DSL_PMI_SUPPORT_DP_ACCESS == 1)
	| DSL_PMI_DRV_FEATURE_DP_ACCESS
#	endif
#	if (DSL_PMI_HAVE_PCIE_MODE == 1)
	| DSL_PMI_DRV_FEATURE_PCI_ACCESS_MODE
#	endif
#	if (DSL_PMI_HAVE_SPI_MODE == 1)
	| DSL_PMI_DRV_FEATURE_SPI_ACCESS_MODE
#	endif
#	if (DSL_PMI_HAVE_FLASH_MODE == 1)
	| DSL_PMI_DRV_FEATURE_FLASH_ACCESS_MODE
#	endif
#	if (DSL_PMI_SUPPORT_SPI_ACCESS_DIRECT == 1)
	| DSL_PMI_DRV_FEATURE_SPI_ACCESS_DIRECT
#	endif
#	if (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1)
	| DSL_PMI_DRV_FEATURE_SPI_ACCESS_FTDI
#	endif
	;

/* signals the rmmod/exit of the driver
   - reject further open
   - reject further ioctl's */
volatile IFX_int_t g_dsl_pmi_exit_activ = 0;

IFX_int_t g_dsl_pmi_drv_config_locked = 0;

/* collects all interface data (PCIe, FTDI, SPI) */
struct dsl_drv_pmi_if_data_s g_dsl_pmi_if_data[DSL_PMI_MAX_SUPPORTED_PCI_IF];

/* all DSL PMI devices (dynamic allocated) */
struct dsl_pmi_dev_context_s *p_dsl_pmi_drv_dev_context[DSL_PMI_MAX_SUPPORTED_DEVICES];
/* Array of internal open instances used for the inter driver communication */
struct dsl_pmi_user_instance_s *p_dsl_pmi_drv_internal_inst[DSL_PMI_MAX_SUPPORTED_DEVICES];
/* Array of internal open instances used for the temperature readout */
struct dsl_pmi_user_instance_s *p_dsl_pmi_drv_internal_inst_therm[DSL_PMI_MAX_SUPPORTED_DEVICES];


/* print module - common */
PMI_PRN_MODULE_CREATE(PMI, PMI_PRN_LOW);
/* print module - Low Level MEI access */
PMI_PRN_MODULE_CREATE(PMI_PCIE_ACC, PMI_PRN_LOW);
/* print module - MEI register access (Debug only) */
PMI_PRN_MODULE_CREATE(PMI_REG, PMI_PRN_LOW);

struct dsl_pmi_drv_global_config_s g_dsl_pmi_drv_global_config =
{
	PMI_PRN_OFF,
	DSL_PMI_GLB_MTRACE,
	DSL_PMI_USED_DEVICES_DEFAULT,
	DSL_OMI_OSCCFG_ACT,
	0x00000000,	/* force device type */
	0x00000000,	/* force the run state */
	PMI_DSL_FW_INFO_BLOCK_LOCATION,	/* overwrite mailbox descriptor location */
	0x00000001,	/* overwrite P0 Start address, set a invalid 32 bit address to switch overwrite off */
	DSL_PMI_IRQ_PROTECT_COUNT,
	DSL_PMI_IOCTL_FW_DL_EXEC_ALL,	/* FW Download control */
	0, /* block timeout */
	DSL_PMI_FW_INIT_TIMEOUT_MS,
	DSL_PMI_MSG_TIMEOUT_MS,
	DSL_PMI_RESET_WAIT_MS,
	DSL_PMI_POLL_THREAD_CYCLE_TIME_MS,
	DSL_PMI_SLEEP_CYCLE_TIME_MS,
	0, /* PSS0 Default for Builtin Tests*/
	0, /* debug control */
	{'\0'}, /* fw_dir_name */
	{'\0'}  /* fw_file_name */
};

struct dsl_pmi_drv_icb_cfg_s g_dsl_pmi_drv_icb_cfg =
{
	0,	/* setup control */
	0,	/* ICB link up timeout [ms] */
	PMI_ICB_REG_PCDU_TX_KVAL_DEF,
	0,	/* PCDU TX K Value */
	0,	/* PCDU TX M Blank */
	0,	/* PCDU TX Delay Length */
	PMI_ICB_REG_PCDU_RX_KVAL_DEF,
	0,	/* PCDU RX K Value */
	0,	/* PCDU RX M Blank */
	0	/* PCDU RX Delay Length */
};

#if (PMI_DRV_TEST_EVT_OVERFLOW == 1)
static volatile int fifo_full_flag = 0;
#endif

/* Global device mask (based on max devices) */
static IFX_uint32_t dsl_pmi_glb_dev_mask = 0;

/* ============================================================================
   Required functions from the device access layer
*/


/* ============================================================================
   Local function definitions
   ========================================================================= */

/*lint -e{715, 550}*/
PMI_STATIC IFX_void_t pmi_msg_show(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_msg,
	IFX_boolean_t b_cmd,
	IFX_time_t msg_time)
{
	IFX_boolean_t b_prn = IFX_FALSE;
	IFX_uint32_t dbg_level = PMI_PRN_OFF;
	IFX_uint8_t mt_info = 0, mt_misc = 0;
	const IFX_char_t *p_descr = b_cmd ? "cmd" : "ack";

	if ((p_device->mtrace & PMI_MTRACE_CNTRL_OFF) ||
	    (DSL_PMI_G_CFG_MTRACE & PMI_MTRACE_CNTRL_OFF))
		{return;}

	mt_misc = (IFX_uint8_t)PMI_MTRACE_TYPE_MISC_GET(p_device->mtrace);
	if (PMI_PMSG_CNTRL_IS_EVT(p_msg))
	{
		mt_info = (IFX_uint8_t)PMI_MTRACE_TYPE_EVT_GET(p_device->mtrace);
		/* evt and b_cmd=true --> inserted event*/
		p_descr = b_cmd ? "evt-ins" : "evt";
		b_prn = IFX_TRUE;
	}
	else
	{
		if (PMI_MSG_IS_WR_CMD(p_msg))
			{mt_info = (IFX_uint8_t)PMI_MTRACE_TYPE_WR_CMD_GET(p_device->mtrace);}
		else
			{mt_info = (IFX_uint8_t)PMI_MTRACE_TYPE_RD_CMD_GET(p_device->mtrace);}

		if (((mt_info & PMI_MTRACE_TYPE_CMD) && b_cmd) || ((mt_info & PMI_MTRACE_TYPE_ACK) && !b_cmd))
			b_prn = IFX_TRUE;
	}

	dbg_level = (IFX_uint32_t)(mt_info & PMI_MTRACE_TYPE_DBG_LEVEL);
	if ((dbg_level < 4) && (dbg_level > 0) && (b_prn == IFX_TRUE) )
	{
		IFX_int_t i, len16;

		len16 = (p_msg->hdr.length & 0x1) ? ((p_msg->hdr.length + 1)/2) : (p_msg->hdr.length / 2);
		switch (mt_misc & PMI_MTRACE_MISC_FORMAT)
		{
		case PMI_MTRACE_MISC_FORMAT_CNTRL_VRX:		/* control_ive*/
			PMI_INT_DBG(PMI, dbg_level,
				("mtrace[T %08X] %s: -n %d -S 0x%04X 0x%04X 0x%04X 0x%04X",
				(unsigned int)msg_time, p_descr, DRV_PMI_DEVICE_NUM_GET(p_device),
				p_msg->hdr.msgid, p_msg->hdr.cntrl, p_msg->hdr.offset, p_msg->hdr.length));
			if (mt_info & PMI_MTRACE_TYPE_PAYL)
			{
				PMI_INT_DBG(PMI, dbg_level, ("-w '" PMI_CRLF));
				for (i = 0; i < len16; i++)
				{
					PMI_INT_DBG(PMI, dbg_level, (" %04X", p_msg->payload[i]));
				}
			}
			PMI_INT_DBG(PMI, dbg_level, ("'" PMI_CRLF));
			break;
		case PMI_MTRACE_MISC_FORMAT_PYTHON:		/* python */
			PMI_INT_DBG(PMI, dbg_level,
				("mtrace[T %08X] %s[%02d]: [0x%04X, 0x%04X, 0x%04X, 0x%04X",
				(unsigned int)msg_time, p_descr, DRV_PMI_DEVICE_NUM_GET(p_device),
				p_msg->hdr.msgid, p_msg->hdr.cntrl, p_msg->hdr.offset, p_msg->hdr.length));
			if (mt_info & PMI_MTRACE_TYPE_PAYL)
			{
				for (i = 0; i < len16; i++)
				{
#				if defined(PMI_DRV_MTRACE_DBG_TEST) && (PMI_DRV_MTRACE_DBG_TEST == 1)
					PMI_INT_DBG(PMI, dbg_level, (", 0x%04X", i));
#				else
					PMI_INT_DBG(PMI, dbg_level, (", 0x%04X", p_msg->payload[i]));
#				endif
				}
			}
			PMI_INT_DBG(PMI, dbg_level, ("]" PMI_CRLF));
			break;
		case PMI_MTRACE_MISC_FORMAT_RAW:		/* raw format */
			PMI_INT_DBG(PMI, dbg_level,
				("mtrace[T %08X] %s[%02d]: 0x%04X 0x%04X 0x%04X 0x%04X ",
				(unsigned int)msg_time, p_descr, DRV_PMI_DEVICE_NUM_GET(p_device),
				p_msg->hdr.msgid, p_msg->hdr.cntrl, p_msg->hdr.offset, p_msg->hdr.length));
			if (mt_info & PMI_MTRACE_TYPE_PAYL)
			{
				for (i = 0; i < len16; i++)
				{
					PMI_INT_DBG(PMI, dbg_level, (" 0x%04X", p_msg->payload[i]));
				}
			}
			PMI_INT_DBG(PMI, dbg_level, (PMI_CRLF));
			break;
		default:	/* Msg details */
			PMI_INT_DBG(PMI, dbg_level,
				("mtrace[T %08X] %s[%02d]: msgid = 0x%04X cntrl = 0x%04X code = 0x%04X len = 0x%04X | ",
				(unsigned int)msg_time, p_descr, DRV_PMI_DEVICE_NUM_GET(p_device),
				p_msg->hdr.msgid, p_msg->hdr.cntrl, p_msg->hdr.offset, p_msg->hdr.length));
			if (mt_info & PMI_MTRACE_TYPE_PAYL)
			{
				for (i = 0; i < len16; i++)
				{
					PMI_INT_DBG(PMI, dbg_level, (" 0x%04X", p_msg->payload[i]));
				}
			}
			PMI_INT_DBG(PMI, dbg_level, (PMI_CRLF));
		}
	}

	return;
}


/**
   Unmap physical memory.

\param
   p_device device context data.

\return
   0 success
   < 0 error occured, unmapping failed.
*/
PMI_STATIC IFX_int_t pmi_phys2virt_unmap(
	struct dsl_pmi_dev_context_s *p_device)
{
	/* ToDo: pmi_phys2virt_unmap()
	   - not necessary if the ioremap is done outside (PCIe EP driver)
	   - only if ioremap is done by the PMI driver
	*/
	return IFX_SUCCESS;
}

#if (DSL_PMI_HAVE_PCIE_MODE == 1)

PMI_STATIC IFX_int_t pmi_phys2virt_map(
	struct dsl_pmi_dev_context_s *p_device,
	unsigned int phys_addr) DSL_PMI_FCT_IS_NOT_USED;

/**
   Map physical to virtual memory.

\param
   p_device device context data.
\param
   phys_addr physical address of the device.

\return
   0 success
   < 0 error occured, mapping failed.
*/
PMI_STATIC IFX_int_t pmi_phys2virt_map(
	struct dsl_pmi_dev_context_s *p_device,
	unsigned int phys_addr)
{
	/* ToDo: pmi_phys2virt_map()
	   - not necessary if the ioremap is done outside (PCIe EP driver)
	   - only if ioremap is done by the PMI driver
	*/
	return IFX_SUCCESS;
}
#endif	/* #if (DSL_PMI_HAVE_PCIE_MODE == 1) */

PMI_STATIC IFX_int_t pmi_dev_pcieif_mask_get(
	IFX_uint32_t *p_dev_mask,
	IFX_uint32_t *p_pcie_if_mask)
{
	IFX_int_t i, cnt = 0;
	IFX_uint32_t if_mask = 0, dev_mask = 0, tmp_mask = *p_dev_mask;
	struct dsl_pmi_dev_context_s *p_device;

	/* collect all devices and PCIe interfaces */
	for (i = 0; i < DSL_PMI_G_CFG_USED_DEVS; i++)
	{
		if (tmp_mask == 0)
			{break;}
		if (!(tmp_mask & (0x1 << i)))
			{continue;}
		if ((p_device = p_dsl_pmi_drv_dev_context[i]) != IFX_NULL)
		{
			if (DRV_PMI_DEVICE_STATE_CHECK_EG(p_device, e_dsl_pmi_device_cfg_state_dev_init))
			{
				dev_mask |= (IFX_uint32_t)(0x1 << i);
				if_mask |= ((IFX_uint32_t)(0x1 << DRV_PMI_DEVIF_NUM_GET(p_device)));
			}
		}
		tmp_mask &= ~(0x1 << i);
	}
	*p_dev_mask = dev_mask;
	if (p_pcie_if_mask == IFX_NULL)
		{return 0;}

	if (if_mask == 0)
	{
		*p_pcie_if_mask = if_mask;
		return 0;
	}

	/* check all PCIe interfaces */
	tmp_mask = if_mask;
	if_mask = 0;
	for (i = 0; i < DSL_PMI_MAX_SUPPORTED_PCI_IF; i++)
	{
		if (tmp_mask == 0)
			{break;}
		if (!(tmp_mask & (0x1 << i)))
			{continue;}

		if (DSL_PMI_GLB_IF_DATA_ISVALID(i))
		{
			cnt++;
			if_mask |= (0x1 << i);
		}
		tmp_mask &= ~(0x1 << i);
	}
	*p_pcie_if_mask = if_mask;

	return cnt;
}

PMI_STATIC IFX_int_t pmi_pcie_if_user_cntrl(
	IFX_uint32_t *p_if_mask,
	enum dsl_pmi_ioctl_pcie_if_cntrl_e e_pcie_if_cntrl)
{
	IFX_int_t retval = IFX_SUCCESS, i;
	IFX_uint32_t tmp_mask = *p_if_mask, failed_mask = 0;

	PMI_USR_DBG(PMI, PMI_PRN_HIGH,
		("PMI[--]: PCIe IF user cntrl - if_cntrl=%d (%s), if_mask=0x%08X" PMI_CRLF,
		e_pcie_if_cntrl,
		(e_pcie_if_cntrl == e_dsl_pmi_pci_if_user_up) ? "UP" :
			(e_pcie_if_cntrl == e_dsl_pmi_pci_if_user_down) ? "DOWN" : "OTHER",
		tmp_mask));

	for (i = 0; i < DSL_PMI_MAX_SUPPORTED_PCI_IF; i++)
	{
		if (tmp_mask == 0)
			{break;}
		if (!(tmp_mask & (0x1 << i)))
			{continue;}
		if (!(DSL_PMI_GLB_IF_DATA_ISVALID(i)) ||
		    !(DSL_PMI_GLB_IF_DATA_STATE_ISUP(i)))
		{
			failed_mask |= (0x1 << i);
			continue;
		}

		switch (e_pcie_if_cntrl)
		{
		case e_dsl_pmi_pci_if_user_down:
			retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
			if (retval != 0)
				{failed_mask |= (0x1 << i);}
		break;
		case e_dsl_pmi_pci_if_user_up:
			retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
			if (retval != 0)
				{failed_mask |= (0x1 << i);}
		break;
		default:
			failed_mask |= (0x1 << i);
		break;
		}

		tmp_mask &= ~(0x1 << i);
	}

	if (failed_mask)
	{
		PMI_USR_ERR(PMI,
			("PMI[--]: PCIe IF user cntrl - if_cntrl=%d (%s), if_mask=0x%08X, failed=0x%08X" PMI_CRLF,
			e_pcie_if_cntrl,
			(e_pcie_if_cntrl == e_dsl_pmi_pci_if_user_up) ? "UP" :
				(e_pcie_if_cntrl == e_dsl_pmi_pci_if_user_down) ? "DOWN" : "OTHER",
			*p_if_mask, failed_mask));
	}

	*p_if_mask &= failed_mask;

	return (failed_mask == 0) ? IFX_SUCCESS : IFX_ERROR;
}

/*
   Add a device to the end of device list.
*/
PMI_STATIC IFX_void_t pmi_device_add_to_list(
	struct dsl_pmi_dev_context_s **pp_list_root,
	struct dsl_pmi_dev_context_s *p_device)
{
	struct dsl_pmi_dev_context_s *p_curr_dev = *pp_list_root;

	if (p_curr_dev)
	{
		while (p_curr_dev->p_next_dev)
		{
			p_curr_dev = p_curr_dev->p_next_dev;
		}
		p_device->b_list_root = IFX_FALSE;
		p_curr_dev->p_next_dev = p_device;
	}
	else
	{
		/* root */
		p_device->b_list_root = IFX_TRUE;
		*pp_list_root = p_device;
	}

	return;
}

/*
   Remove a device of a device polling list.
*/
PMI_STATIC IFX_int_t pmi_device_remove_of_list(
	struct dsl_pmi_dev_context_s **pp_list_root,
	IFX_int_t dev_num)
{
	struct dsl_pmi_dev_context_s *p_curr_dev = *pp_list_root;
	struct dsl_pmi_dev_context_s *p_prev_dev = IFX_NULL;

	while (p_curr_dev)
	{
		if (DRV_PMI_DEVICE_NUM_GET(p_curr_dev) == dev_num)
		{
			/* Device found */
			if (p_prev_dev == IFX_NULL)
			{
				/* root */
				*pp_list_root = p_curr_dev->p_next_dev;
				p_curr_dev->p_next_dev = IFX_NULL;
			}
			else
			{
				p_prev_dev->p_next_dev = p_curr_dev->p_next_dev;
				p_curr_dev->p_next_dev = IFX_NULL;
			}
			return IFX_SUCCESS;
		}
		else
		{
			p_prev_dev = p_curr_dev;
			p_curr_dev = p_curr_dev->p_next_dev;
		}
	}
	PMI_USR_WRN(PMI, ("Device not found inside the polling list for removal!" PMI_CRLF));
	return IFX_SUCCESS;
}

/*
   Get or create a device control structure.
*/
PMI_STATIC IFX_int_t pmi_device_create(
	struct dsl_pmi_dev_context_s **pp_device,
	IFX_uint8_t dev_num)
{
	IFX_int_t retval = IFX_ERROR;
	struct dsl_pmi_dev_context_s *p_device = IFX_NULL;

	(void)drv_pmi_cfg_lock_get();
	p_device = p_dsl_pmi_drv_dev_context[dev_num];
	if (!p_device)
	{
		p_device = (struct dsl_pmi_dev_context_s *)
			pmios_memalloc(sizeof(struct dsl_pmi_dev_context_s));
		if (!p_device)
		{
			(void)drv_pmi_cfg_lock_release();
			PMI_USR_ERR(PMI, ("PMI[%02d]: create - can't mem alloc" PMI_CRLF, dev_num));
			retval = PMI_ERR(RET_PMI_MEM);
			goto PMI_DEVICE_CREATE_ERROR;
		}
		pmios_memset(p_device, 0x00, sizeof(struct dsl_pmi_dev_context_s));

		if (pmios_lockinit(&p_device->dev_lock, "PMI_DEV", dev_num) != IFX_SUCCESS)
		{
			(void)drv_pmi_cfg_lock_release();
			retval = PMI_ERR(RET_PMI_OS);
			goto PMI_DEVICE_CREATE_ERROR;
		}
		if (pmios_lockinit(&p_device->dev_if.if_lock, "PMI_IF", dev_num) != IFX_SUCCESS)
		{
			(void)pmios_lockdelete(&p_device->dev_lock);
			(void)drv_pmi_cfg_lock_release();
			retval = PMI_ERR(RET_PMI_OS);
			goto PMI_DEVICE_CREATE_ERROR;
		}

#		if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
		if (pmios_lockinit(&p_device->dbst_lock, "PMI_DBST", dev_num) != IFX_SUCCESS)
		{
			(void)pmios_lockdelete(&p_device->dev_if.if_lock);
			(void)pmios_lockdelete(&p_device->dev_lock);
			(void)drv_pmi_cfg_lock_release();
			retval = PMI_ERR(RET_PMI_OS);
			goto PMI_DEVICE_CREATE_ERROR;
		}
#		endif

#		if (DSL_PMI_SUPPORT_TFW == 1)
		if (pmios_lockinit(&p_device->tfw_lock, "PMI_TFW", dev_num) != IFX_SUCCESS)
		{
#			if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
			(void)pmios_lockdelete(&p_device->dbst_lock);
#			endif
			(void)pmios_lockdelete(&p_device->dev_if.if_lock);
			(void)pmios_lockdelete(&p_device->dev_lock);
			(void)drv_pmi_cfg_lock_release();
			retval = PMI_ERR(RET_PMI_OS);
			goto PMI_DEVICE_CREATE_ERROR;
		}
#		endif

		if (pmios_evt_init(&p_device->msg_recv_evt) != IFX_SUCCESS)
		{
#			if (DSL_PMI_SUPPORT_TFW == 1)
			(void)pmios_lockdelete(&p_device->tfw_lock);
#			endif
#			if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
			(void)pmios_lockdelete(&p_device->dbst_lock);
#			endif
			(void)pmios_lockdelete(&p_device->dev_if.if_lock);
			(void)pmios_lockdelete(&p_device->dev_lock);
			(void)drv_pmi_cfg_lock_release();
			retval = PMI_ERR(RET_PMI_OS);
			goto PMI_DEVICE_CREATE_ERROR;
		}

		(void)pmios_drv_select_queue_init(&p_device->evt_wakeup_list);
		p_device->b_evt_need_wakeup = IFX_FALSE;

		DRV_PMI_DEVICE_NUM_SET(p_device, dev_num);
		if (g_dsl_pmi_drv_config_locked == IFX_TRUE)
		{
			DRV_PMI_DEVICE_STATE_SET(p_device, e_dsl_pmi_device_cfg_state_drv_init);
		}
		else
		{
			DRV_PMI_DEVICE_STATE_SET(p_device, e_dsl_pmi_device_cfg_state_initial);
		}
		p_device->startup_mode = e_pmi_startup_cold_start;
		p_device->mtrace = DSL_PMI_G_CFG_MTRACE & ~(PMI_MTRACE_CNTRL_OFF);
#		if (DSL_PMI_SUPPORT_MSG_TIME == 1)
		p_device->msg_tstat.min_time = 0xFFFFFFFF;
#		endif
		p_dsl_pmi_drv_dev_context[dev_num] = p_device;
	}
	(void)drv_pmi_cfg_lock_release();

	*pp_device = p_device;

	return IFX_SUCCESS;

PMI_DEVICE_CREATE_ERROR:
	if (p_device)
		pmios_memfree(p_device);

	*pp_device = IFX_NULL;
	PMI_USR_ERR(PMI, ("PMI[%02d]: create - failed" PMI_CRLF, dev_num));
	return retval;
}

PMI_STATIC IFX_int_t pmi_dev_cfg_cleanup(
	struct dsl_pmi_dev_context_s *p_device)
{
	if (!p_device)
		return IFX_ERROR;

	if (DRV_PMI_DEVICE_STATE_CHECK_GR(p_device, e_dsl_pmi_device_cfg_state_dev_up))
	{
		(void)dsl_pmi_device_mbox_addr_release(p_device);
		p_device->dev_if.fw_info.d2h_mb_addr_pss = 0;
		p_device->dev_if.fw_info.d2h_mb_size = 0;
		p_device->dev_if.fw_info.h2d_mb_addr_pss = 0;
		p_device->dev_if.fw_info.h2d_mb_size = 0;
#	if (DSL_PMI_SUPPORT_DRR_ACCESS == 1)
		p_device->dev_if.fw_info.b_drr_valid = 0;
		p_device->dev_if.fw_info.drr_addr_pss = 0;
		p_device->dev_if.fw_info.drr_ver_feat = 0;
#	endif
	}
	(void)pmi_phys2virt_unmap(p_device);

	p_device->dev_if.chip_id_reg = 0;
	p_device->dev_if.boot_mode = 0;
	p_device->irq_num = 0;
	DRV_PMI_DEVICE_IRQ_MODE_SET(p_device, e_pmi_irq_mode_passiv_poll);
	p_device->startup_mode = e_pmi_startup_cold_start;
	if (g_dsl_pmi_drv_config_locked == IFX_TRUE)
	{
		DRV_PMI_DEVICE_STATE_SET(p_device, e_dsl_pmi_device_cfg_state_drv_init);
	}
	else
	{
		DRV_PMI_DEVICE_STATE_SET(p_device, e_dsl_pmi_device_cfg_state_initial);
	}

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t pmi_dev_wakeup_instlist_add(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_user_instance_s *p_inst)
{
	p_inst->p_next = IFX_NULL;
	p_inst->p_prev = IFX_NULL;

	if (p_device->p_wakeup_last)
	{
		/* list not empty */
		p_inst->p_prev = p_device->p_wakeup_last;
		p_device->p_wakeup_last->p_next = p_inst;
		p_device->p_wakeup_last = p_inst;
	}
	else
	{
		/* list empty */
		p_device->p_wakeup_last  = p_inst;
		p_device->p_wakeup_first = p_inst;
	}

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t pmi_dev_wakeup_instlist_remove(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_user_instance_s *p_inst)
{
	if (p_inst->p_prev)
		{p_inst->p_prev->p_next = p_inst->p_next;}
	else
		{p_device->p_wakeup_first = p_inst->p_next;}

	if (p_inst->p_next)
		{p_inst->p_next->p_prev = p_inst->p_prev;}
	else
		{p_device->p_wakeup_last = p_inst->p_prev;}

	p_inst->p_next = IFX_NULL;
	p_inst->p_prev = IFX_NULL;

	return IFX_SUCCESS;
}

PMI_STATIC IFX_void_t pmi_dev_wakeup_user(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_int_t b_force)
{
	struct dsl_pmi_user_instance_s *p_inst_curr = p_device->p_wakeup_first;

	if ((p_device->dev_if.mbox_status >= PMI_CMD_TRANSMIT_WINDOW) &&
	    (b_force == 0))
		{return;}

	while (p_inst_curr)
	{
		if (p_inst_curr->b_mbox_evt_need_wakeup == IFX_TRUE)
		{
			pmios_evt_wakeup(&p_inst_curr->mbox_evt);
			p_inst_curr->b_mbox_evt_need_wakeup = IFX_FALSE;
		}
		p_inst_curr = p_inst_curr->p_next;
	}

	return;
}

PMI_STATIC IFX_int_t pmi_evtlist_add(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_user_evt_data_s *p_evt_data)
{
	p_evt_data->p_next = IFX_NULL;
	p_evt_data->p_prev = IFX_NULL;

	if (p_device->p_evtlist_last)
	{
		/* list not empty */
		p_evt_data->p_prev = p_device->p_evtlist_last;
		p_device->p_evtlist_last->p_next = p_evt_data;
		p_device->p_evtlist_last = p_evt_data;
	}
	else
	{
		/* list empty */
		p_device->p_evtlist_last  = p_evt_data;
		p_device->p_evtlist_first = p_evt_data;
	}


	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t pmi_evtlist_remove(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_user_evt_data_s *p_evt_data)
{
	if (p_evt_data->p_prev)
		{p_evt_data->p_prev->p_next = p_evt_data->p_next;}
	else
		{p_device->p_evtlist_first = p_evt_data->p_next;}

	if (p_evt_data->p_next)
		{p_evt_data->p_next->p_prev = p_evt_data->p_prev;}
	else
		{p_device->p_evtlist_last = p_evt_data->p_prev;}

	p_evt_data->p_next = IFX_NULL;
	p_evt_data->p_prev = IFX_NULL;

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t pmi_evt_enable(
	struct dsl_pmi_user_instance_s *p_instance,
	IFX_uint32_t evt_cntrl,
	IFX_uint_t nbuffer)
{
	IFX_int_t bufsize;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct pmi_user_evt_data_s *p_evt_data = IFX_NULL;
	IFX_uint8_t *p_buf = IFX_NULL;

	bufsize = (IFX_int_t)(sizeof(struct pmi_user_evt_data_s) +
		nbuffer * (sizeof(struct pmi_fifo_msg_hdr_s) + sizeof(struct pmi_dev_msg_s)));

	PMI_USR_DBG(PMI, PMI_PRN_NORMAL, ("PMI[%02d]: evt enable - user = %d" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_INST_NUM_GET(p_instance)));

	if ((p_buf = (IFX_uint8_t *)pmios_memalloc((IFX_size_t)bufsize)) == IFX_NULL)
		{return PMI_ERR(RET_PMI_MEM);}

	pmios_memset(p_buf, 0x00, bufsize);
	/*lint -e{826}*/
	p_evt_data = (struct pmi_user_evt_data_s *)p_buf;
	/*lint -e{826}*/
	if (pmios_vfifo_init(
		&p_evt_data->vfifo,
		(IFX_ulong_t *)(p_buf + sizeof(struct pmi_user_evt_data_s)), /* start */
		(IFX_ulong_t *)(p_buf + bufsize), /* end */
		sizeof(struct pmi_dev_msg_s) + sizeof(struct pmi_fifo_msg_hdr_s) /* max element size */) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: evt enable - error vfifo init (user = %d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_INST_NUM_GET(p_instance)));

		pmios_memfree(p_buf);
		return PMI_ERR(RET_PMI_OS);
	}
	p_evt_data->inst_num = DRV_PMI_INST_NUM_GET(p_instance);

	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
	p_instance->p_evt_data = p_evt_data;
	if (pmi_evtlist_add(p_device, p_evt_data) != IFX_SUCCESS)
	{
		DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);

		p_instance->p_evt_data = IFX_NULL;
		pmios_vfifo_clear(&p_evt_data->vfifo);
		pmios_memfree(p_buf);

		PMI_USR_ERR(PMI, ("PMI[%02d]: evt enable - error vfifo add to list (user = %d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_INST_NUM_GET(p_instance)));

		return PMI_ERR(RET_PMI_INTERNAL);
	}
	p_evt_data->evt_cntrl = evt_cntrl;
	p_evt_data->n_evt_buffers = nbuffer;
	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t pmi_evt_disable(
	struct dsl_pmi_user_instance_s *p_instance)
{
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct pmi_user_evt_data_s *p_evt_data = p_instance->p_evt_data;

#if 0
	PMI_USR_DBG(PMI, PMI_PRN_LOW, ("PMI[%02d]: evt disable - user = %d" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_INST_NUM_GET(p_instance)));
#endif

	if (!p_evt_data)
		{return IFX_SUCCESS;}

	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
	p_instance->p_evt_data = IFX_NULL;
	p_evt_data->evt_cntrl = 0;
	(void)pmi_evtlist_remove(p_device, p_evt_data);
	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);

	pmios_vfifo_clear(&p_evt_data->vfifo);
	pmios_memfree(p_evt_data);

	return IFX_SUCCESS;
}

/*
   Reset the device structure of the given device.
*/
PMI_STATIC IFX_int_t pmi_device_reset_sw(
	struct dsl_pmi_dev_context_s *p_device,
	enum dsl_pmi_ioctl_reset_mode_e e_rst_cmd)
{
	struct pmi_user_evt_data_s *p_evt_data = IFX_NULL;

	if ((e_rst_cmd == e_dsl_pmi_reset) || (e_rst_cmd == e_dsl_pmi_reset_activate))
	{
		/*
		   Activate reset
		*/
		DRV_PMI_MB_STATUS_SET(p_device, 0);
		DRV_PMI_MB_EVT_TAN_SET(p_device, 0);
		DRV_PMI_FW_CNTRL_STATE_SET(p_device, e_pmi_dwld_state_init);
		DRV_PMI_PD_CNTRL_STATE_SET(p_device, 0);
		DRV_PMI_MSG_PENDING_SET(DRV_PMI_DEVICE_NUM_GET(p_device), 0);
		DRV_PMI_EVT_POLL_CNT_SET(DRV_PMI_DEVICE_NUM_GET(p_device), 0);
		p_evt_data = p_device->p_evtlist_first;
		while (p_evt_data)
		{
			PMI_USR_DBG(PMI, PMI_PRN_NORMAL, ("PMI[%02d][%02d]: SW reset - clear evt fifo" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), p_evt_data->inst_num));
			pmios_vfifo_clear(&p_evt_data->vfifo);
			p_evt_data = p_evt_data->p_next;
		}
	}

	if ((e_rst_cmd == e_dsl_pmi_reset) || (e_rst_cmd == e_dsl_pmi_reset_deactivate))
	{
		/*
		   Deactivate reset - nothing to do ?
		*/
	}

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t pmi_msg_evt_distribute(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_msg)
{
	IFX_int_t dist_cnt = 0, user_cnt = 0, msg_size = 0;
	IFX_time_t recvTime;
	struct pmi_user_evt_data_s *p_evt_data = p_device->p_evtlist_first;
	struct pmi_fifo_msg_s *p_fifo_msg = IFX_NULL;

	if (!p_evt_data)
	{
		PMI_INT_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: evt distribute - discard, no listen user "
			 "(msgid = 0x%04X, TAN = 0x%04X, RET = 0x%04X, LEN = 0x%04X)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device),
			p_msg->hdr.msgid, p_msg->hdr.cntrl, /* p_msg->hdr.ret_code */ 0xDEAD, p_msg->hdr.length));
		PMI_STAT_EVT_DISCARD_INC(p_device);

		return IFX_SUCCESS;
	}

	recvTime = pmios_elapsedtimeget_ms(0);
	while (p_evt_data)
	{
		if (!(p_evt_data->evt_cntrl & DSL_PMI_IOCTL_AUTO_CNTRL_DEV_ALL))
		{
			p_evt_data = p_evt_data->p_next;
			continue;
		}

		if ((p_msg->hdr.length & 0x1))
			{msg_size = sizeof(struct pmi_dev_msg_hdr_s) + p_msg->hdr.length + 1;}
		else
			{msg_size = sizeof(struct pmi_dev_msg_hdr_s) + p_msg->hdr.length;}
		/*lint -e{826}*/
		p_fifo_msg = (struct pmi_fifo_msg_s *)pmios_vfifo_write_element(
			&p_evt_data->vfifo, sizeof(struct pmi_fifo_msg_hdr_s) + msg_size);

		if (p_fifo_msg)
		{
			p_fifo_msg->hdr.tag = PMI_EVT_FIFO_TAG;
			p_fifo_msg->hdr.time = (IFX_uint32_t)recvTime;
			pmios_memcpy(p_fifo_msg->data, p_msg, msg_size);
			PMI_STAT_EVT_DIST_INC(p_device);
			dist_cnt++;
#			if (PMI_DRV_TEST_EVT_OVERFLOW == 1)
			PMI_INT_DBG(PMI, PMI_PRN_NORMAL,
				("--> PMI[%02d][%02d]: evt distribute msgid = 0x%04X, TAN = 0x%04X, LEN = 0x%04X, size = %d, recvt = 0x%X." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), p_evt_data->inst_num,
				p_msg->hdr.msgid, p_msg->hdr.cntrl, p_msg->hdr.length,
				msg_size, (unsigned int)recvTime));
#			endif
			}
		else
		{
#			if (PMI_DRV_TEST_EVT_OVERFLOW == 1)
			fifo_full_flag++;
#			endif

			PMI_INT_DBG(PMI, PMI_PRN_HIGH,
				("PMI[%02d][%02d]: evt distribute - discard, evt FIFO full "
				 "(msgid = 0x%04X, TAN = 0x%04X, OFF = 0x%04X, LEN = 0x%04X)." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), p_evt_data->inst_num,
				p_msg->hdr.msgid, p_msg->hdr.cntrl, p_msg->hdr.offset, p_msg->hdr.length));

			PMI_STAT_EVT_DIST_DISCARD_INC(p_device);
		}
		p_evt_data = p_evt_data->p_next;
		user_cnt++;
	}

	if (dist_cnt == 0)
	{
		if (user_cnt == 0)
		{
			PMI_INT_DBG(PMI, PMI_PRN_HIGH,
				("PMI[%02d]: evt distribute - discard, no enabled user "
				 "(msgid = 0x%04X, TAN = 0x%04X, RET = 0x%04X, LEN = 0x%04X)." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device),
				p_msg->hdr.msgid, p_msg->hdr.cntrl, /* p_msg->hdr.ret_code */ 0xDEAD, p_msg->hdr.length));
		}
		PMI_STAT_EVT_DISCARD_INC(p_device);
	}

	if (dist_cnt && p_device->b_evt_need_wakeup)
	{
		pmios_drv_select_queue_wakeup(
			&p_device->evt_wakeup_list, PMIOS_SEL_WAKEUP_TYPE_RD);
	}

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t pmi_next_fifo_elem_peek(
	struct pmi_user_evt_data_s *p_evt_data,
	struct pmi_fifo_msg_s **pp_fifo_msg)
{
	IFX_int8_t b_empty = 1;
	IFX_uint32_t msgsize_byte = 0;
	struct pmi_fifo_msg_s *p_fifo_msg = IFX_NULL;

	b_empty = pmios_vfifo_is_empty(&p_evt_data->vfifo);
	if (b_empty)
	{
		*pp_fifo_msg = IFX_NULL;
		return 0;
	}

	/*lint -e{826}*/
	p_fifo_msg = (struct pmi_fifo_msg_s *)pmios_vfifo_peek_element(&p_evt_data->vfifo, &msgsize_byte);
	if (p_fifo_msg && msgsize_byte)
	{
		if (p_fifo_msg->hdr.tag != PMI_EVT_FIFO_TAG)
		{
			/* fifo corrupted */
			PMI_INT_ERR(PMI, ("PMI[--][%02d]: evt fifo peek - corrupted." PMI_CRLF,
			p_evt_data->inst_num));

			*pp_fifo_msg = IFX_NULL;
			return IFX_ERROR;
		}
		*pp_fifo_msg = p_fifo_msg;
		return (IFX_int_t)msgsize_byte;
	}
	else
	{
		*pp_fifo_msg = IFX_NULL;
		return 0;
	}
}

static IFX_int_t pmi_msg_evt_modem_ready_process(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_evt_msg)
{
	DSL_PMI_DBG_VAR_DEFINE(struct vrx618_evt_modem_ready_s,
		*p_mdm_rdy, (struct vrx618_evt_modem_ready_s *)p_evt_msg->payload);

	if ((DRV_PMI_FW_CNTRL_STATE_GET(p_device) != e_pmi_dwld_state_complete) ||
	    (DRV_PMI_DEVICE_STATE_GET(p_device) != e_dsl_pmi_device_cfg_state_dev_op))
	{
		PMI_INT_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: evt_modem_ready, result=0x%04X, "
			"DL state=%d, Dev state=%d - goto operation." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_mdm_rdy->result_code,
			DRV_PMI_FW_CNTRL_STATE_GET(p_device), DRV_PMI_DEVICE_STATE_GET(p_device)));

		DRV_PMI_FW_CNTRL_STATE_SET(p_device, e_pmi_dwld_state_complete);
		DRV_PMI_DEVICE_STATE_SET(p_device, e_dsl_pmi_device_cfg_state_dev_op);
	}
	else
	{
		PMI_INT_DBG(PMI, PMI_PRN_LOW,
			("PMI[%02d]: evt_modem_ready"
			 " - result = 0x%04X, DL state = %d, Dev state = %d." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_mdm_rdy->result_code,
			DRV_PMI_FW_CNTRL_STATE_GET(p_device), DRV_PMI_DEVICE_STATE_GET(p_device)));
	}

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t pmi_msg_evt_boot_init_ready_process(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_evt_msg)
{
	DSL_PMI_DBG_VAR_DEFINE(struct vrx618_evt_boot_init_ready_s,
		*p_boot_init_rdy, (struct vrx618_evt_boot_init_ready_s *)p_evt_msg->payload);

	if (DRV_PMI_FW_CNTRL_STATE_GET(p_device) == e_pmi_dwld_state_p0_run)
	{
		PMI_INT_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: boot_init_ready goto dev_start"
			" - result=0x%04X, DL state=%d, Dev state=%d." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_boot_init_rdy->result_code,
			DRV_PMI_FW_CNTRL_STATE_GET(p_device), DRV_PMI_DEVICE_STATE_GET(p_device)));

		DRV_PMI_FW_CNTRL_STATE_SET(p_device, e_pmi_dwld_state_boot_init_done);
	}
	else
	{
		PMI_INT_ERR(PMI, ("PMI[%02d]: boot_init_ready with errors"
			 " - result = 0x%04X, DL state = %d, Dev state = %d." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_boot_init_rdy->result_code,
			DRV_PMI_FW_CNTRL_STATE_GET(p_device), DRV_PMI_DEVICE_STATE_GET(p_device)));
	}

	return IFX_SUCCESS;
}


/* VRX618_ACK_BOOT_FW_START */
PMI_STATIC IFX_int_t pmi_msg_ack_dwld_boot_fw_start_process(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_msg)
{
	if (DRV_PMI_FW_CNTRL_STATE_GET(p_device) == e_pmi_dwld_state_start_fw)
	{
		PMI_INT_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: ACK_BOOT_FW_START[0x%04X] - download complete"
			" - DL state=%d, Dev state=%d." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_msg->hdr.msgid,
			DRV_PMI_FW_CNTRL_STATE_GET(p_device), DRV_PMI_DEVICE_STATE_GET(p_device)));

		DRV_PMI_FW_CNTRL_STATE_SET(p_device, e_pmi_dwld_state_complete);
	}
	else
	{
		PMI_INT_ERR(PMI, ("PMI[%02d]: ACK_BOOT_FW_START[0x%04X] - not expected"
			 " - DL state = %d, Dev state = %d." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_msg->hdr.msgid,
			DRV_PMI_FW_CNTRL_STATE_GET(p_device), DRV_PMI_DEVICE_STATE_GET(p_device)));
	}

	if (p_device->b_msg_recv_evt_need_wakeup == IFX_TRUE)
		{pmios_evt_wakeup(&p_device->msg_recv_evt);}

	return IFX_SUCCESS;
}

#if (DSL_PMI_SUPPORT_FLASH_PROGRAMMING == 1)
/* VRX618_ACK_BOOT_FLASH_CONTROL */
PMI_STATIC IFX_int_t pmi_msg_ack_dwld_boot_flash_control_process(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_msg)
{
	if (p_device->fw_fl_cntrl.e_fw_fl_state == e_pmi_fw_fl_state_transfered)
	{
		PMI_INT_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: ACK_BOOT_FLASH_CONTROL[0x%04X] - Flash Load complete"
			" - DL state=%d, Dev state=%d." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_msg->hdr.msgid,
			DRV_PMI_FW_CNTRL_STATE_GET(p_device), DRV_PMI_DEVICE_STATE_GET(p_device)));

		p_device->fw_fl_cntrl.e_fw_fl_state = e_pmi_fw_fl_state_finished;
	}
	else
	{
		PMI_INT_ERR(PMI, ("PMI[%02d]: ACK_BOOT_FLASH_CONTROL[0x%04X] - not expected"
			 " - DL state = %d, Dev state = %d." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_msg->hdr.msgid,
			DRV_PMI_FW_CNTRL_STATE_GET(p_device), DRV_PMI_DEVICE_STATE_GET(p_device)));
	}

	if (p_device->b_msg_recv_evt_need_wakeup == IFX_TRUE)
		{pmios_evt_wakeup(&p_device->msg_recv_evt);}

	return IFX_SUCCESS;
}

/* VRX618_ACK_BOOT_FLASH_BUFFER_GET */
PMI_STATIC IFX_int_t pmi_msg_ack_dwld_boot_flash_buffer_get_process(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_msg)
{
	struct vrx618_ack_boot_flash_buffer_get_s *p_buffer_info = (struct vrx618_ack_boot_flash_buffer_get_s *)p_msg->payload;

	if (p_device->fw_fl_cntrl.e_fw_fl_state == e_pmi_fw_fl_state_ongoing)
	{
		PMI_INT_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: VRX618_ACK_BOOT_FLASH_BUFFER_GET[0x%04X] - got buffer info"
			" - DL state=%d, Dev state=%d." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_msg->hdr.msgid,
			DRV_PMI_FW_CNTRL_STATE_GET(p_device), DRV_PMI_DEVICE_STATE_GET(p_device)));

		p_device->fw_fl_cntrl.buffer_cntrl.base_addr = (p_buffer_info->base_addr.Lsw & 0x0000FFFF) |
						((p_buffer_info->base_addr.Msw << 16) & 0xFFFF0000);
		p_device->fw_fl_cntrl.buffer_cntrl.wr_cnt_addr = (p_buffer_info->wr_cnt_addr.Lsw & 0x0000FFFF) |
						((p_buffer_info->wr_cnt_addr.Msw << 16) & 0xFFFF0000);
		p_device->fw_fl_cntrl.buffer_cntrl.rd_cnt_addr = (p_buffer_info->rd_cnt_addr.Lsw & 0x0000FFFF) |
						((p_buffer_info->rd_cnt_addr.Msw << 16) & 0xFFFF0000);
		p_device->fw_fl_cntrl.buffer_cntrl.sector_size = (p_buffer_info->sector_size.Lsw & 0x0000FFFF) |
						((p_buffer_info->sector_size.Msw << 16) & 0xFFFF0000);
		p_device->fw_fl_cntrl.buffer_cntrl.sectors_num = p_buffer_info->sectors_num;
	}
	else
	{
		PMI_INT_ERR(PMI, ("PMI[%02d]: VRX618_ACK_BOOT_FLASH_BUFFER_GET[0x%04X] - not expected"
			 " - DL state = %d, Dev state = %d." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_msg->hdr.msgid,
			DRV_PMI_FW_CNTRL_STATE_GET(p_device), DRV_PMI_DEVICE_STATE_GET(p_device)));

		p_device->fw_fl_cntrl.e_fw_fl_state = e_pmi_fw_fl_state_init;
		p_device->fw_fl_cntrl.buffer_cntrl.base_addr = 0;
		p_device->fw_fl_cntrl.buffer_cntrl.wr_cnt_addr = 0;
		p_device->fw_fl_cntrl.buffer_cntrl.rd_cnt_addr = 0;
		p_device->fw_fl_cntrl.buffer_cntrl.sector_size = 0;
		p_device->fw_fl_cntrl.buffer_cntrl.sectors_num = 0;
	}

	if (p_device->fw_fl_cntrl.buffer_cntrl.base_addr > 0 &&
	    p_device->fw_fl_cntrl.buffer_cntrl.wr_cnt_addr > 0 &&
	    p_device->fw_fl_cntrl.buffer_cntrl.rd_cnt_addr > 0 &&
	    p_device->fw_fl_cntrl.buffer_cntrl.sector_size > 0 &&
	    p_device->fw_fl_cntrl.buffer_cntrl.sectors_num > 0)
	{
		p_device->fw_fl_cntrl.e_fw_fl_valid = e_pmi_fw_fl_validity_positive;
	}
	else
	{
		p_device->fw_fl_cntrl.e_fw_fl_valid = e_pmi_fw_fl_validity_negative;
	}
	if (p_device->b_msg_recv_evt_need_wakeup == IFX_TRUE)
		{pmios_evt_wakeup(&p_device->msg_recv_evt);}

	return IFX_SUCCESS;
}
#endif /* #if (DSL_PMI_SUPPORT_FLASH_PROGRAMMING == 1) */

/* Page request processing
   - check if CS is pending
   - load page
   - trigger transfer done to FW
*/
PMI_STATIC IFX_int_t pmi_msg_evt_page_req_process(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_evt_msg)
{
	IFX_int_t retval;
	IFX_uint_t page_req_ctrl = 0xFFFFFFFF;
	T_PSWH_EvtBootDownloadPage *p_dl_page = (T_PSWH_EvtBootDownloadPage *)p_evt_msg->payload;
	struct pmi_msg_code_page_req_s page_req;

	if ((retval = dsl_pmi_page_req_status_get(p_device, &page_req_ctrl)) != IFX_SUCCESS)
	{
		PMI_INT_ERR(PMI, ("PMI[%02d]: evt_page_req_process - error get status." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return retval;
	}
	if (page_req_ctrl != PMI_DSL_FW_PAGE_REQ_ONGOING)
	{
		PMI_INT_ERR(PMI, ("PMI[%02d]: evt_page_req_process - page req pending (ctrl=0x%X)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), page_req_ctrl));
		return PMI_ERR(RET_PMI_DL_PR_PENDING);
	}

	page_req.src_off = ((p_dl_page->SourceOffset.Msw << 16) | p_dl_page->SourceOffset.Lsw);
	page_req.dest_addr = ((p_dl_page->DestAddress.Msw << 16) | p_dl_page->DestAddress.Lsw);
	page_req.page_size_byte = ((p_dl_page->PageSize.Msw << 16) | p_dl_page->PageSize.Lsw);
	if ((retval = pmi_dwld_page_req_process(p_device, &page_req)) != IFX_SUCCESS)
	{
		/* error page request
		   --> ToDo: driver event - page request error
		*/
		return retval;
	}

	/* trigger FW */
	page_req_ctrl = PMI_DSL_FW_PAGE_REQ_DONE;
	if ((retval = dsl_pmi_page_req_status_set(p_device, page_req_ctrl)) != IFX_SUCCESS)
	{
		PMI_INT_ERR(PMI, ("PMI[%02d]: evt_page_req_process - error set status." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return retval;
	}

	return IFX_SUCCESS;
}

/*
   Event Processing
*/
PMI_STATIC IFX_int_t pmi_msg_read__evt_process(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_msg,
	IFX_boolean_t b_ext_insert)
{
	IFX_int_t retval = IFX_SUCCESS, msg_dist = 1;

#if (DSL_PMI_SUPPORT_MSG_TIME == 1)
	pmi_msg_show(p_device, p_msg, b_ext_insert, p_device->msg_tstat.rd_time);
#else
	pmi_msg_show(p_device, p_msg, b_ext_insert, 0);
#endif

	if (PMI_PMSG_HDR_TAN_GET(&p_msg->hdr) != (DRV_PMI_MB_EVT_TAN_GET(p_device) & 0xFFu))
	{
		PMI_STAT_EVT_TAN_MISMATCH_INC(p_device);
		DRV_PMI_MB_EVT_TAN_SET(p_device, PMI_PMSG_HDR_TAN_GET(&p_msg->hdr));
	}
	DRV_PMI_MB_EVT_TAN_INC(p_device);

	switch(p_msg->hdr.msgid)
	{
	case PSWH_EVT_PAGE_DOWNLOAD_REQUEST:
		retval = pmi_msg_evt_page_req_process(p_device, p_msg);
		msg_dist = 0;
		break;
#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	case VRX618_EVT_DBG_DEBUG_STREAM:
		/* ToDo - clarify in which case a dbg stream event should be
		   distrubuted like a normal event */
		retval = drv_pmi_dbst_dev_evt_process(p_device, p_msg);
		msg_dist = 0;
		/* DBG Stream event - add additional cycles */
		if (DRV_PMI_DEVICE_IRQ_MODE_GET(p_device) == e_pmi_irq_mode_active_poll)
			{DRV_PMI_EVT_POLL_CNT_ADD(
				DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_EVT_POLL_CNT_DEF);}
		break;
#endif
#if (DSL_PMI_SUPPORT_TFW == 1)
	case VRX618_EVT_EOC_DATAGRAM_RECEIVE:
		retval = drv_pmi_tfw_evt_process(p_device, p_msg);
		/* if the TFW is not configured distribute the event as normal event */
		msg_dist = (retval == PMI_ERR(RET_PMI_CFG_NOINIT)) ? 1 : 0;
		/* EOC Datagram event - add additional cycles */
		if (DRV_PMI_DEVICE_IRQ_MODE_GET(p_device) == e_pmi_irq_mode_active_poll)
			{DRV_PMI_EVT_POLL_CNT_ADD(
				DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_EVT_POLL_CNT_DEF);}
		break;
#endif
	case VRX618_EVT_MODEM_READY:
		retval = pmi_msg_evt_modem_ready_process(p_device, p_msg);
		msg_dist = 1;
		break;
	case VRX618_EVT_BOOT_INIT_READY:
		retval = pmi_msg_evt_boot_init_ready_process(p_device, p_msg);
		msg_dist = 0;
		break;
	default:
		break;
	}

	PMI_STAT_EVT_INC(p_device);
	if (msg_dist == 1)
	{
		if (DRV_PMI_DEVICE_STATE_CHECK_EG(p_device, e_dsl_pmi_device_cfg_state_dev_op))
		{
			retval = pmi_msg_evt_distribute(p_device, p_msg);
		}
		else
		{
			PMI_STAT_EVT_DIST_DISCARD_INC(p_device);
			PMI_INT_WRN(PMI, ("PMI[%02d]: evt_process - invalid dev state (msgid=0x%X)." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), p_msg->hdr.msgid));
		}
	}
	p_msg->hdr.msgid = 0x0000;

	return 0;
}

/*
    ACK Processing
*/
PMI_STATIC IFX_int_t pmi_msg_read__ack_process(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_msg)
{
	struct dsl_pmi_user_instance_s *p_inst_ack = IFX_NULL;
	if ( (p_msg->hdr.msgid == DRV_PMI_MB_CMD_MSGID_GET(p_device)) &&
	     (PMI_PMSG_HDR_TAN_GET(&p_msg->hdr) == (DRV_PMI_MB_CMD_TAN_GET(p_device) & 0xFFu)))
	{
		/* matching ack - clear waiting user */
#		if (DSL_PMI_SUPPORT_MSG_TIME == 1)
		pmi_msg_show(p_device, p_msg, IFX_FALSE, (p_device->msg_tstat.rd_time - p_device->msg_tstat.wr_time));
		{
			IFX_time_t elapsed = 0;
			if (p_device->msg_tstat.rd_time >= p_device->msg_tstat.wr_time)
			{
				elapsed = p_device->msg_tstat.rd_time - p_device->msg_tstat.wr_time;
			}
			else
			{
				elapsed = (0xFFFFFFFF - (unsigned int)p_device->msg_tstat.wr_time) +
					(unsigned int)p_device->msg_tstat.rd_time;
			}
			if (elapsed > p_device->msg_tstat.max_time)
				{p_device->msg_tstat.max_time = elapsed;}
			if (elapsed < p_device->msg_tstat.min_time)
				{p_device->msg_tstat.min_time = elapsed;}
		}
#		else
		pmi_msg_show(p_device, p_msg, IFX_FALSE, 0);
#		endif
		DRV_PMI_MB_CMD_MSGID_RESET(p_device, DRV_PMI_DEVICE_NUM_GET(p_device), 99, 0);
		p_device->p_ackmsg_buffer = IFX_NULL;
		p_inst_ack = p_device->p_inst_ack;
		p_device->p_inst_ack = IFX_NULL;
		DRV_PMI_MB_STATUS_DEC(p_device, DRV_PMI_DEVICE_NUM_GET(p_device), 99);
		PMI_STAT_ACK_INC(p_device);
		DRV_PMI_DEV_MSG_CNT_MAX_ACK_SET(p_device);

#		if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
		if (DRV_PMI_DEVICE_IRQ_MODE_GET(p_device) == e_pmi_irq_mode_active_poll)
			{DRV_PMI_MSG_PENDING_DEC(DRV_PMI_DEVICE_NUM_GET(p_device));}
#		endif

		switch(p_msg->hdr.msgid)
		{
		case VRX618_ACK_BOOT_FW_START:
			(void)pmi_msg_ack_dwld_boot_fw_start_process(p_device, p_msg);
			break;
#		if (DSL_PMI_SUPPORT_FLASH_PROGRAMMING == 1)
		case VRX618_ACK_BOOT_FLASH_BUFFER_GET:
			(void)pmi_msg_ack_dwld_boot_flash_buffer_get_process(p_device, p_msg);
			break;
		case VRX618_ACK_BOOT_FLASH_CONTROL:
			(void)pmi_msg_ack_dwld_boot_flash_control_process(p_device, p_msg);
			break;
#		endif
		default:
			/* wakup waiting user */
			if (p_inst_ack != IFX_NULL)
			{
				if (p_inst_ack->b_mbox_evt_need_wakeup == IFX_TRUE)
				{
					pmios_evt_wakeup(&p_inst_ack->mbox_evt);
					p_inst_ack->b_mbox_evt_need_wakeup = IFX_FALSE;
				}
			}
			break;
		}
		pmi_dev_wakeup_user(p_device, 0);
	}
	else
	{
#		if (DSL_PMI_SUPPORT_MSG_TIME == 1)
		pmi_msg_show(p_device, p_msg, IFX_FALSE, p_device->msg_tstat.rd_time);
#		else
		pmi_msg_show(p_device, p_msg, IFX_FALSE, 0);
#		endif

		/* unexpected ack */
		PMI_STAT_ACK_DISCARD_INC(p_device);
		DRV_PMI_DEV_MSG_CNT_MAX_DISC_SET(p_device);
		if (DRV_PMI_MB_CMD_MSGID_GET(p_device) == 0x0000)
		{
			PMI_INT_ERR(PMI,
				("PMI[%02d]: msg read - discard msg (msgid = 0x%04X, cntrl = 0x%04X, time=%lu), no waiting user)." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), p_msg->hdr.msgid, p_msg->hdr.cntrl,
				pmios_elapsedtimeget_ms(0)));
			/* retval = PMI_ERR(RET_IVE_MSG_DISCARD); */
			return IFX_SUCCESS;
		}
		else
		{
			if (p_msg->hdr.msgid != DRV_PMI_MB_CMD_MSGID_GET(p_device))
			{
				PMI_INT_ERR(PMI, ("PMI[%02d]: msg read - discard msg (msgid = 0x%04X expected 0x%04X)." PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device), p_msg->hdr.msgid, DRV_PMI_MB_CMD_MSGID_GET(p_device)));
				/* retval = PMI_ERR(RET_IVE_MSG_MSGID_MISSMATCH); */
				return IFX_SUCCESS;
			}

			if (PMI_PMSG_HDR_TAN_GET(&p_msg->hdr) != (DRV_PMI_MB_CMD_TAN_GET(p_device) & 0xFFu))
			{
				PMI_INT_ERR(PMI, ("PMI[%02d]: msg read - discard msg (msgid = 0x%04X TAN = %d, expected %d)." PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device), p_msg->hdr.msgid,
					PMI_PMSG_HDR_TAN_GET(&p_msg->hdr), (DRV_PMI_MB_CMD_TAN_GET(p_device) & 0xFF)));
				/* retval = PMI_ERR(RET_IVE_MSG_TAN_MISSMATCH); */
				return IFX_SUCCESS;
			}
		}
	}

	return IFX_SUCCESS;
}

/*
   Try to read a message form the device.
   - ACK Msg (previous command)
   - Autonomous Msg (distribute)

\remarks
   Interrupt Level: use no locks
*/
PMI_STATIC IFX_int_t pmi_msg_read(
	struct dsl_pmi_dev_context_s *p_device)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct pmi_dev_msg_s *p_msg = IFX_NULL;

	retval = dsl_pmi_dev_msg_read(p_device, &p_msg);
	if (retval <= 0) {
		PMI_STAT_RMSG_ERR_INC(p_device);
		return retval;
	}
	PMI_STAT_RMSG_INC(p_device);

	if (PMI_PMSG_CNTRL_IS_EVT(p_msg))
	{
#		if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
		if (DRV_PMI_DEVICE_IRQ_MODE_GET(p_device) == e_pmi_irq_mode_active_poll)
			{DRV_PMI_EVT_POLL_CNT_ADD(
				DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_EVT_POLL_CNT_DEF);}
#		endif

		DRV_PMI_DEV_MSG_CNT_INC(p_device);
		return pmi_msg_read__evt_process(p_device, p_msg, IFX_FALSE);
	}

	return pmi_msg_read__ack_process(p_device, p_msg);
}


#if (DSL_PMI_SUPPORT_IRQ == 1)

/*
   Parse all devices and search for the list root for this IRQ.
*/
PMI_STATIC IFX_void_t pmi_irq_device_list_get(
	IFX_uint_t irq_num,
	struct dsl_pmi_dev_context_s **pp_device_list)
{
	IFX_uint_t dev_num;
	struct dsl_pmi_dev_context_s *p_device = IFX_NULL;

	for (dev_num =0; dev_num < DSL_PMI_G_CFG_USED_DEVS; dev_num++)
	{
		if ( (p_device = p_dsl_pmi_drv_dev_context[dev_num]) != IFX_NULL)
		{
			if ((DRV_PMI_DEVICE_STATE_CHECK_EG(p_device, e_dsl_pmi_device_cfg_state_dev_init)) &&
			    (p_device->irq_num == irq_num) && (p_device->b_list_root))
			{
				break;
			}
			else
			{
				p_device = IFX_NULL;
			}
		}
	}
	*pp_device_list = p_device;

	return;
}
#endif	/* #if (DSL_PMI_SUPPORT_IRQ == 1) */

/*
   Add a device to the corresponding IRQ list:
   - add the device to the list.
   - if the device is the first (root) then register the ISR.
*/
PMI_STATIC IFX_int_t pmi_irq_device_add(
	struct dsl_pmi_dev_context_s *p_device)
{
#if (DSL_PMI_SUPPORT_IRQ == 1)
	struct dsl_pmi_dev_context_s *p_device_list = IFX_NULL;

	pmi_irq_device_list_get(p_device->irq_num, &p_device_list);
	pmi_device_add_to_list(&p_device_list, p_device);

	if (p_device->b_list_root)
	{
		return dsl_pmi_register_isr(p_device->irq_num, p_device_list);
	}

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif

}

/*
   Process a device interrupt.
\remarks
   Interrupt Level: use no locks
*/
PMI_STATIC IFX_int_t pmi_dev_interrupt_process(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t process_mask)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_INT;
	IFX_uint32_t int_act = 0, int_clear = 0, int_act_master = 0;
	struct dsl_pmi_dev_context_s *p_device_master = IFX_NULL;
	/*
	   - get interrupt status
	   - call corresponding action
	*/

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		/* interrupt check - no APR required on the master device */
		if (!(p_device_master = DRV_PMI_BND_RDEV_GET(p_device)))
		{
			PMI_INT_ERR(PMI,
				("PMI[%02d]: interrupt - slave, missing master" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
			return PMI_ERR(RET_PMI_INTERNAL);
		}
		dsl_pmi_dev_d2h_int_get(p_device_master, PMI_DEV_ACC_APR_IDX_ACA, &int_act_master);
		apr_idx = PMI_DRV_APR_IDX_CTRL_INT;
	}
	else
	{
		apr_idx = PMI_DEV_ACC_APR_IDX_ACA;
	}

	dsl_pmi_dev_d2h_int_get(p_device, apr_idx, &int_act);
	int_act &= process_mask;
	if (int_act == 0)
		{return IFX_SUCCESS;}

	if (int_act & PMI_HOST_REG_MSI_INT_STATUS_MSI0)
	{
		PMI_INT_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: interrupt - MSI 0" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		int_clear |= PMI_HOST_REG_MSI_INT_STATUS_MSI0;
		PMI_STAT_INT_MSI0_INC(p_device);
	}

	if (int_act & PMI_HOST_REG_MSI_INT_STATUS_MSI1)
	{
		PMI_INT_DBG(PMI, PMI_PRN_LOW,
			("PMI[%02d]: interrupt - MSI 1" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		int_clear |= PMI_HOST_REG_MSI_INT_STATUS_MSI1;
		PMI_STAT_INT_MSI1_INC(p_device);
	}

	if (int_act & PMI_HOST_REG_MSI_INT_STATUS_MSG_0)
	{
		if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
		{
			PMI_INT_ERR(PMI,
				("PMI[%02d]: interrupt - MSG 0 on slave device" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
			int_clear |= PMI_HOST_REG_MSI_INT_STATUS_MSG_0;
			PMI_STAT_INT_MSG0_INC(p_device);
		}
		else
		{
			PMI_INT_DBG(PMI, PMI_PRN_LOW,
				("PMI[%02d]: interrupt - MSG 0 (process by slave)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
		}
	}

	(void)dsl_pmi_dev_d2h_int_clear(p_device, apr_idx, int_clear);
	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		if (int_act_master & PMI_HOST_REG_MSI_INT_STATUS_MSG_0)
		{
			PMI_INT_DBG(PMI, PMI_PRN_LOW,
				("PMI[%02d]: interrupt - MSG 0" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));

			PMI_STAT_INT_MSG0_INC(p_device_master);
			(void)dsl_pmi_dev_d2h_int_clear(p_device_master, 0,
				PMI_HOST_REG_MSI_INT_STATUS_MSG_0);
		}
	}

	if (int_act & PMI_HOST_REG_MSI_INT_STATUS_PMI_MSG_DIRECT)
	{
		/* msg_read clears the Mbx internal MsgAvail flag, which is
		polled by FW in order to send the next message. Therefore the
		IntStatus but should be cleared first, otherwise next message
		might be ignored. */
		IFX_int_t retmsg = pmi_msg_read(p_device);
		if (retmsg < 0)
			{retval = retmsg;}
	}

	return retval;
}

/*
   Poll for interrupts.
*/
PMI_STATIC IFX_int_t pmi_process_irq_poll(
	struct dsl_pmi_dev_context_s *p_device_list,
	IFX_int_t *p_action_pending)
{
	IFX_int_t int_cnt = 0, loop_cnt = 0;
	IFX_int_t action_pending = 0, first_run = 1;

	struct dsl_pmi_dev_context_s *p_device = IFX_NULL;

	if (g_dsl_pmi_exit_activ)
		{return PMI_ERR(RET_PMI_CFG_SHUTDOWN);}

	do
	{
		action_pending = 0;
		p_device = p_device_list;
		while(p_device && !g_dsl_pmi_exit_activ)
		{
			DRV_PMI_LOCK_DEVICE_GET(p_device);
#			if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
			if (first_run == 0)
			{
				/* next runs - process only devs with pending action */
				if ((!DRV_PMI_MSG_PENDING_ISSET(DRV_PMI_DEVICE_NUM_GET(p_device))) &&
				    (!DRV_PMI_EVT_POLL_CNT_ISSET(DRV_PMI_DEVICE_NUM_GET(p_device))))
				{
					DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
					p_device = p_device->p_next_dev;
					continue;
				}
			}
#			endif

			if ((DRV_PMI_DEVICE_STATE_CHECK_EG(p_device, e_dsl_pmi_device_cfg_state_dev_run)) &&
			    (DRV_PMI_DEVICE_STATE_CHECK_EL(p_device, e_dsl_pmi_device_cfg_state_dev_op)))
			{
				DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
				(void)pmi_dev_interrupt_process(p_device, 0xFFFFFFFF);
				DRV_PMI_EVT_POLL_CNT_DEC(DRV_PMI_DEVICE_NUM_GET(p_device));
				DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);
			}
			action_pending += DRV_PMI_MSG_PENDING_GET(DRV_PMI_DEVICE_NUM_GET(p_device));
			action_pending += DRV_PMI_EVT_POLL_CNT_GET(DRV_PMI_DEVICE_NUM_GET(p_device));
			DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
			p_device = p_device->p_next_dev;
		}	/* while(p_device) */

		if (first_run == 1)
		{
			first_run = 0;
			/* do a second loop if messages are pending */
			loop_cnt = (action_pending > 0) ? 1 : 0;
		}
		else
		{
			if (loop_cnt > 0)
				{loop_cnt--;}
		}
	} while ((loop_cnt > 0) && !g_dsl_pmi_exit_activ);

	if (p_action_pending)
		{*p_action_pending = action_pending;}

	return int_cnt;
}

#if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
/*
   Wakeup the given polling thread.
*/
PMI_STATIC IFX_int_t pmi_periodic_thr_wakeup(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint8_t msg_cnt)
{
	if (DRV_PMI_DEVICE_IRQ_MODE_GET(p_device) != e_pmi_irq_mode_active_poll)
		{return IFX_SUCCESS;}

	if (p_device->thr_num >= DRV_PMI_N_PERIODIC_THREADS)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: - periodic thr[%02d] wakeup, max thr exeeded." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_device->thr_num));

		return PMI_ERR(RET_PMI_CFG_PERIODIC_THR);
	}

	if (pmios_thr_ctrl_irq[p_device->thr_num].bValid == IFX_FALSE)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: - periodic thr[%02d] wakeup, thr not valid." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_device->thr_num));

		return PMI_ERR(RET_PMI_CFG_PERIODIC_THR);
	}

	DRV_PMI_MSG_PENDING_ADD(DRV_PMI_DEVICE_NUM_GET(p_device), msg_cnt);
	pmios_evt_wakeup(&pmi_periodic_thr_data[p_device->thr_num].evt_wakeup);

	return IFX_SUCCESS;
}

#if (DSL_PMI_SUPPORT_MSG_TIME == 1)
#define PMI_DRV_CURR_TIME_GET(CURR, REF_TIME) \
	/*lint -e{717}*/ \
	do {(CURR) = pmios_elapsedtimeget_ms((REF_TIME));} while (0)
#else
#define PMI_DRV_CURR_TIME_GET(CURR, REF_TIME)
#endif


#define PMI_DRV_POLL_ZERO_SLEEP		10

/*
   IVE IRQ poll thread (active IRQ polling).
*/
PMI_STATIC IFX_int_t pmi_periodic_thr_fct(
	pmios_thr_params_t *p_params)
{
	IFX_int_t action_pending = 0, zero_sleep_cnt = 0;
	IFX_uint32_t cycle_time_ms = DSL_PMI_G_CFG_POLL_CYCLE_TIME_MS;
	struct pmi_periodic_thr_data_s *p_thr_data = (struct pmi_periodic_thr_data_s *)p_params->nArg1;
	pmios_event_t *p_evt = IFX_NULL;
#if (DSL_PMI_SUPPORT_MSG_TIME == 1)
	IFX_time_t t_start_loop, t_start_process;
	IFX_time_t t_end_process, t_end_sleep, t_end_loop;
#endif

	if (p_thr_data == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_ISR_TERM);}

	p_evt = &p_thr_data->evt_wakeup;
	DRV_PMI_THR_SLEEP_ACT_SET(p_thr_data->thr_num, 0);
	DRV_PMI_THR_SLEEP_ZERO_CNT_SET(p_thr_data->thr_num, 0);
	DRV_PMI_THR_SLEEP_HALF_CNT_SET(p_thr_data->thr_num, 0);
	DRV_PMI_THR_SLEEP_FULL_CNT_SET(p_thr_data->thr_num, 0);
	zero_sleep_cnt = PMI_DRV_POLL_ZERO_SLEEP;
	while(!p_params->bShutDown && !g_dsl_pmi_exit_activ)
	{
		PMI_DRV_CURR_TIME_GET(t_start_loop, 0);
		if (action_pending > 0)
		{
			DRV_PMI_THR_SLEEP_ACT_INC(p_thr_data->thr_num);
			if ((zero_sleep_cnt > 0))
			{
				cycle_time_ms = 0;
				zero_sleep_cnt--;
				DRV_PMI_THR_SLEEP_ZERO_CNT_INC(p_thr_data->thr_num);
			}
			else
			{
				cycle_time_ms = (DSL_PMI_G_CFG_POLL_CYCLE_TIME_MS / 2);
				zero_sleep_cnt = PMI_DRV_POLL_ZERO_SLEEP;
				DRV_PMI_THR_SLEEP_HALF_CNT_INC(p_thr_data->thr_num);
			}
		}
		else
		{
			/* clarify - if dbg stream enable --> cycle / 2 */
			cycle_time_ms = DSL_PMI_G_CFG_POLL_CYCLE_TIME_MS;
			zero_sleep_cnt = PMI_DRV_POLL_ZERO_SLEEP;
			DRV_PMI_THR_SLEEP_FULL_CNT_INC(p_thr_data->thr_num);
		}

		/* during a shutdown this is woken up immediately and doesn't sleep */
		(void)pmios_evt_wait_timeout(
			p_evt, cycle_time_ms /* ms */, (IFX_int32_t*)IFX_NULL);
		PMI_DRV_CURR_TIME_GET(t_end_sleep, t_start_loop);

		PMI_DRV_CURR_TIME_GET(t_start_process, 0);
		(void)pmi_process_irq_poll(p_thr_data->p_device_list, &action_pending);
		PMI_DRV_CURR_TIME_GET(t_end_process, t_start_process);
		PMI_DRV_CURR_TIME_GET(t_end_loop, t_start_loop);

#		if (DSL_PMI_SUPPORT_MSG_TIME == 1)
		DSL_PMI_THR_STAT_MAX_SLEEP_SET(p_thr_data->thr_num, t_end_sleep);
		DSL_PMI_THR_STAT_MAX_PROCESS_SET(p_thr_data->thr_num, t_end_process);
		DSL_PMI_THR_STAT_MAX_LOOP_SET(p_thr_data->thr_num, t_end_loop);
#		endif
	}

	return IFX_SUCCESS;
}
#endif   /* #if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1) */

/*
   Add/Start device to the Device IRQ poll thread (active IRQ polling).
*/
PMI_STATIC IFX_int_t pmi_periodic_thr_device_add(
	IFX_int_t thr_num,
	struct dsl_pmi_dev_context_s *p_device)
{
#if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
	if (thr_num >= DRV_PMI_N_PERIODIC_THREADS)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: - periodic thr[%02d] add, max thr exeeded." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), thr_num));
		return PMI_ERR(RET_PMI_CFG_PERIODIC_THR);
	}

	if (pmios_thr_ctrl_irq[thr_num].bValid == IFX_FALSE)
	{
		IFX_char_t name[32] = {0};

		if (pmios_evt_init(&pmi_periodic_thr_data[thr_num].evt_wakeup) != IFX_SUCCESS)
		{
			PMI_USR_ERR(PMI, ("PMI[%02d]: - periodic thr[%02d] add, create event." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), thr_num));
			return PMI_ERR(RET_PMI_OS);
		}
		pmi_periodic_thr_data[thr_num].b_need_wakeup = IFX_FALSE;
		pmi_periodic_thr_data[thr_num].thr_num = thr_num;

		pmios_sprintf(name, "pmi_isr_%d", thr_num);
		if (pmios_thr_init(
			&pmios_thr_ctrl_irq[thr_num],
			name,
			pmi_periodic_thr_fct,
			DSL_PMI_POLL_THREAD_STACK_SIZE,
			DSL_PMI_POLL_THREAD_PRIORITY,
			(IFX_ulong_t)&pmi_periodic_thr_data[thr_num],
			0) != IFX_SUCCESS)
		{
			PMI_USR_ERR(PMI, ("PMI[%02d]: periodic thr[%02d] start." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), thr_num));
			(void)pmios_evt_delete(&pmi_periodic_thr_data[thr_num].evt_wakeup);
			return PMI_ERR(RET_PMI_CFG_PERIODIC_THR);
		}
	}

	p_device->thr_num = (IFX_uint_t)thr_num;
	pmi_device_add_to_list(&pmi_periodic_thr_data[thr_num].p_device_list, p_device);

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1) */
}

/* Send out a boot FW start
   !the ACK would be discarded - no user handling!

  !!! must be protected outside !!!
*/
PMI_STATIC IFX_int_t pmi_dwld_cmd_boot_fw_start_send(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_int_t bootup_seq)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct vrx618_cmd_boot_fw_start_msg_s cmd;

	if (bootup_seq < 0)
		{return bootup_seq;}
	/* only for bootup sequence "1" we have to send the FW start */
	if (bootup_seq != PMI_DSL_FW_BOOTUP_SEQ_1)
		{return PMI_ERR(RET_PMI_INTERNAL);}

	cmd.hdr.msgid = VRX618_CMD_BOOT_FW_START;
	cmd.hdr.cntrl = 0x00B0;
	cmd.hdr.offset = 0;
	cmd.hdr.length = 2 /* sizeof(struct vrx618_cmd_boot_fw_start_s) */;

#if (DSL_PMI_HAVE_PCIE_MODE == 1)
	cmd.payload.page_swap_type = VRX618_CMD_BOOT_FW_START_CS_HOST;
#else
	cmd.payload.page_swap_type = VRX618_CMD_BOOT_FW_START_CS_FLASH;
#endif

	DRV_PMI_MB_CMD_TAN_INC(p_device);
	PMI_PMSG_HDR_TAN_SET(&cmd.hdr, DRV_PMI_MB_CMD_TAN_GET(p_device));

	/* protect against polling thread and/or IRQ */
	DRV_PMI_MB_CMD_MSGID_SET(p_device, cmd.hdr.msgid,
		DRV_PMI_DEVICE_NUM_GET(p_device), 88, cmd.hdr.cntrl);
	p_device->p_ackmsg_buffer = IFX_NULL;
	if ((retval =  dsl_pmi_dev_msg_write(p_device, (struct pmi_dev_msg_s *)&cmd)) > 0)
	{
		DRV_PMI_FW_CNTRL_STATE_SET(p_device, e_pmi_dwld_state_start_fw);
#		if (DSL_PMI_SUPPORT_MSG_TIME == 1)
		pmi_msg_show(p_device, (struct pmi_dev_msg_s *)&cmd, IFX_TRUE, p_device->msg_tstat.wr_time);
#		else
		pmi_msg_show(p_device, (struct pmi_dev_msg_s *)&cmd, IFX_TRUE, 0);
#		endif

		DRV_PMI_MB_STATUS_INC(p_device, DRV_PMI_DEVICE_NUM_GET(p_device), 88);
		PMI_STAT_CMD_INC(p_device);

#		if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
		(void)pmi_periodic_thr_wakeup(p_device, 1);
#		endif
	}
	else
	{
		DRV_PMI_MB_CMD_MSGID_RESET(p_device, DRV_PMI_DEVICE_NUM_GET(p_device), 88, 1);
		PMI_STAT_CMD_ERR_INC(p_device);
	}

	return (retval < 0) ? retval : IFX_SUCCESS;
}

#if (DSL_PMI_SUPPORT_MSG_PROT_TRACE == 1)
static IFX_int_t pmi_inst_mbox_info(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_dev_context_s *p_device,
	int b_send)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_time_t curr_time;
	struct pmi_dsl_fw_mb_ctrl_msg_hdr_s mbox_h2d, mbox_d2h;
	struct pmi_dev_msg_s *p_ack = &p_instance->cmd_data.ack;
	struct pmi_dev_msg_s *p_cmd = &p_instance->cmd_data.cmd;

	curr_time = pmios_elapsedtimeget_ms(0);
	retval = dsl_pmi_dev_mb_header_read(
		p_device, &mbox_h2d, &mbox_d2h);

	PMI_USR_ERR(PMI, ("PMI[%02d::%02d]: inst_mbox_info - %s timeout (time=%lu, coreId=%d)" PMI_CRLF
		"  wait for: cmd_msgid=0x%04X,  tan=0x%04X, inst:%02d" PMI_CRLF
		"  inst CMD:     msgid=0x%04X cntrl=0x%04X" PMI_CRLF
		"       ACK:     msgid=0x%04X cntrl=0x%04X" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_INST_NUM_GET(p_instance),
		b_send ? "SEND" : "RECV", curr_time, pmios_smp_processor_id(),
		DRV_PMI_MB_CMD_MSGID_GET(p_device), DRV_PMI_MB_CMD_TAN_GET(p_device),
		((p_device->p_inst_ack) ? DRV_PMI_INST_NUM_GET(p_device->p_inst_ack) : -1),
		p_cmd->hdr.msgid, p_cmd->hdr.cntrl, p_ack->hdr.msgid, p_ack->hdr.cntrl));

	if (retval == IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d::%02d]: inst_mbox_info - %s timeout" PMI_CRLF
			"  MB H2D (cmd): cntrl=0x%04X, pad=0x%04x | msgid=0x%04X, cntrl=0x%04X" PMI_CRLF
			"  MB D2H (ack): cntrl=0x%04X, pad=0x%04x | msgid=0x%04X, cntrl=0x%04X" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_INST_NUM_GET(p_instance),
			b_send ? "SEND" : "RECV",
			mbox_h2d.mb_msg_ctrl.ctrl, mbox_h2d.mb_msg_ctrl.pad,
			mbox_h2d.msg_hdr.msgid, mbox_h2d.msg_hdr.cntrl,
			mbox_d2h.mb_msg_ctrl.ctrl, mbox_d2h.mb_msg_ctrl.pad,
			mbox_d2h.msg_hdr.msgid, mbox_d2h.msg_hdr.cntrl));
	}

	return retval;
}

static void pmi_msg_prot_stat_show(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_dev_context_s *p_device)
{
	struct pmi_msg_prot_stat_s *p_stat = &p_instance->msg_prot_stat;

	PMI_USR_ERR(PMI, ("PMI[%02d::%02d]: msg protocol status show (coreId=%d)" PMI_CRLF
		"  Msg:   msgid=0x%04X tan=0x%04X (mb_status_wr=%d)" PMI_CRLF
		"  IOCTL: enter_ms=%10lu leave_ms=%10lu" PMI_CRLF
		"  CMD:   wait_for_write_ms=%10lu, wr_ms  =%10lu -- wr_tout_ms  =%10lu (wr_ms_raw =%10lu)" PMI_CRLF
		"  ACK:   wait_for_recv_ms =%10lu, recv_ms=%10lu -- recv_tout_ms=%10lu" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_INST_NUM_GET(p_instance), p_stat->processor_id,
		p_stat->msgid, p_stat->tan, p_stat->mb_status_wr,
		p_stat->ioctl_enter_ms, p_stat->ioctl_leave_ms,
		p_stat->cmd_wait_for_wr_ms, p_stat->cmd_wr_ms, p_stat->cmd_wr_tout_ms, p_stat->cmd_wr_ms_raw,
		p_stat->ack_wait_for_recv_ms, p_stat->ack_recv_ms, p_stat->ack_recv_tout_ms));
}

static void pmi_msg_prot_stat(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_dev_context_s *p_device,
	IFX_int_t inst_num)
{
	IFX_uint_t i;
	struct dsl_pmi_user_instance_s *p_inst = IFX_NULL;

	if (inst_num == -1)
	{
		for (i = 0; i < DSL_PMI_MAX_OPEN; i++)
		{
			p_inst = p_device->p_inst[i];
			if (p_inst)
				{pmi_msg_prot_stat_show(p_inst, p_device);}
		}
		return;
	}

	if (DRV_PMI_INST_NUM_GET(p_instance) == inst_num)
	{
		p_inst = p_instance;
	}
	else
	{
		if ((inst_num >= 0) && (inst_num < DSL_PMI_MAX_OPEN))
		{
			p_inst = p_device->p_inst[inst_num];
		}
	}

	if (p_inst)
		{pmi_msg_prot_stat_show(p_inst, p_device);}

	return;
}
#endif /* #if (DSL_PMI_SUPPORT_MSG_PROT_TRACE == 1) */

/* wait for the outstanding ACK for the given instance

   Note: clear only the own data in case of timeout.
*/
PMI_STATIC IFX_int_t pmi_wait_for_ack(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t transmit_window)
{
	IFX_int32_t addon_cnt = 0, timeout;
	IFX_uint_t wait_cnt = 0, wait_time_ms = 0;
	IFX_uint32_t sleep_cycle_time_ms = DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS;
	IFX_time_t start_time, elapsed_time_ms;
	struct pmi_dev_msg_s *p_ack = &p_instance->cmd_data.ack;

	wait_time_ms = DSL_PMI_G_CFG_MSG_TOUT_MS;
	wait_cnt = wait_time_ms / sleep_cycle_time_ms;
	start_time = pmios_elapsedtimeget_ms(0);
	while ((wait_cnt > 0) && (!g_dsl_pmi_exit_activ))
	{
		DRV_PMI_LOCK_DEVICE_GET(p_device);
		if (DRV_PMI_DEVICE_IRQ_MODE_GET(p_device) == e_pmi_irq_mode_passiv_poll)
		{
			DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
			(void)pmi_dev_interrupt_process(p_device, PMI_HOST_REG_MSI_INT_STATUS_PMI);
			DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);
		}
		DRV_PMI_LOCK_DEVICE_RELEASE(p_device);

		if (p_ack->hdr.msgid != 0x0000)
			{break;}

		/* wait for ack */
		timeout = 0;
		p_instance->b_mbox_evt_need_wakeup = IFX_TRUE;
		/* during a shutdown this is woken up immediately and doesn't sleep */
		(void)pmios_evt_wait_timeout(
			&p_instance->mbox_evt, sleep_cycle_time_ms /* ms */, &timeout);
		p_instance->b_mbox_evt_need_wakeup = IFX_FALSE;
		if (!timeout)
			{addon_cnt++;}

		DRV_PMI_WAIT_COUNT_DEC(wait_cnt);

		if (!wait_cnt && addon_cnt)
		{
			elapsed_time_ms = pmios_elapsedtimeget_ms(start_time);
			if ((IFX_uint32_t)elapsed_time_ms < wait_time_ms)
			{
				if ((IFX_uint32_t)elapsed_time_ms > (wait_time_ms / 2))
					elapsed_time_ms = (wait_time_ms / 2);
				wait_cnt = (IFX_uint32_t)elapsed_time_ms / sleep_cycle_time_ms;
			}
		}
	}

	if (g_dsl_pmi_exit_activ)
		{return PMI_ERR(RET_PMI_CFG_SHUTDOWN);}

	if (p_ack->hdr.msgid != 0x0000)
		{return IFX_SUCCESS;}

	DRV_PMI_MSG_PROT_ACK_RECV_TOUT_SET(p_instance);
	elapsed_time_ms = pmios_elapsedtimeget_ms(start_time);

	DRV_PMI_LOCK_DEVICE_GET(p_device);
	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);

#	if (DSL_PMI_SUPPORT_MSG_PROT_TRACE == 1)
	(void)pmi_inst_mbox_info(p_instance, p_device, 0);
#	endif
	if (p_device->p_inst_ack == p_instance)
	{
		/* Timeout - clear MBox only in case of the own instance */
		DRV_PMI_MB_CMD_MSGID_RESET(p_device,
			DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_INST_NUM_GET(p_instance), 1);
		p_device->p_ackmsg_buffer = IFX_NULL;
		p_device->p_inst_ack = IFX_NULL;
		DRV_PMI_MB_STATUS_DEC(p_device, DRV_PMI_DEVICE_NUM_GET(p_device),
			DRV_PMI_INST_NUM_GET(p_instance));
#		if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
		if (DRV_PMI_DEVICE_IRQ_MODE_GET(p_device) == e_pmi_irq_mode_active_poll)
			{DRV_PMI_MSG_PENDING_DEC(DRV_PMI_DEVICE_NUM_GET(p_device));}
#		endif
		pmi_dev_wakeup_user(p_device, 0);
	}
	DRV_PMI_DEV_MSG_CNT_MAX_TOUT_SET(p_device);

	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);
	DRV_PMI_LOCK_DEVICE_RELEASE(p_device);

	if ((IFX_uint32_t)elapsed_time_ms < wait_time_ms)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: wait msg - wait time violation (requ = %d, wait = %d [ms], added = %d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), wait_time_ms, (int)elapsed_time_ms, addon_cnt));
	}


	/* DRV_PMI_MB_STATUS_DEC(p_device); */
	return PMI_ERR(RET_PMI_MSG_TIMEOUT);
}

/* wait for the mailbox
*/
PMI_STATIC IFX_int_t pmi_wait_for_mailbox(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t transmit_window)
{
	IFX_int32_t addon_cnt = 0, timeout;
	IFX_uint_t wait_cnt = 0, wait_time_ms = 0;
	IFX_uint32_t sleep_cycle_time_ms = DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS;
	IFX_time_t start_time, elapsed_time_ms;

	wait_time_ms = DSL_PMI_G_CFG_MSG_TOUT_MS *
		((p_device->open_cnt < DSL_PMI_MAX_OPEN) ? p_device->open_cnt : 2);

	wait_cnt = wait_time_ms / sleep_cycle_time_ms;
	start_time = pmios_elapsedtimeget_ms(0);

	/*
	  !!! Device lock is already locked outside !!!
	  --> add instance to wakeup list
	*/
	(void)pmi_dev_wakeup_instlist_add(p_device, p_instance);

	while ((wait_cnt > 0) && (!g_dsl_pmi_exit_activ))
	{
		if (DRV_PMI_DEVICE_IRQ_MODE_GET(p_device) == e_pmi_irq_mode_passiv_poll)
		{
			DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
			(void)pmi_dev_interrupt_process(p_device, PMI_HOST_REG_MSI_INT_STATUS_PMI);
			DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);
		}

		if (DRV_PMI_MB_STATUS_GET(p_device) < transmit_window)
			{break;}

		/* release dev lock while sleep for other processing */
		DRV_PMI_LOCK_DEVICE_RELEASE(p_device);

		timeout = 0;
		p_instance->b_mbox_evt_need_wakeup = IFX_TRUE;
		/* during a shutdown this is woken up immediately and doesn't sleep */
		(void)pmios_evt_wait_timeout(
			&p_instance->mbox_evt, sleep_cycle_time_ms /* ms */, &timeout);
		p_instance->b_mbox_evt_need_wakeup = IFX_FALSE;

		if (!timeout)
			{addon_cnt++;}
		DRV_PMI_WAIT_COUNT_DEC(wait_cnt);

		if (!wait_cnt && addon_cnt)
		{
			elapsed_time_ms = pmios_elapsedtimeget_ms(start_time);
			if ((IFX_uint32_t)elapsed_time_ms < wait_time_ms)
			{
				if ((IFX_uint32_t)elapsed_time_ms > (wait_time_ms / 2))
					elapsed_time_ms = (wait_time_ms / 2);
				wait_cnt = (IFX_uint32_t)elapsed_time_ms / sleep_cycle_time_ms;
			}
		}
		DRV_PMI_LOCK_DEVICE_GET(p_device);
	}

	/* remove instance from wakeup list */
	(void)pmi_dev_wakeup_instlist_remove(p_device, p_instance);

	if (g_dsl_pmi_exit_activ)
		{return PMI_ERR(RET_PMI_CFG_SHUTDOWN);}

	if (DRV_PMI_MB_STATUS_GET(p_device) < transmit_window)
		{return IFX_SUCCESS;}

	elapsed_time_ms = pmios_elapsedtimeget_ms(start_time);
	if ((IFX_uint32_t)elapsed_time_ms < wait_time_ms)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: wait msg - wait time violation (requ = %d, wait = %d [ms], added = %d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), wait_time_ms, (int)elapsed_time_ms, addon_cnt));
	}

#if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
	if (DRV_PMI_DEVICE_IRQ_MODE_GET(p_device) == e_pmi_irq_mode_active_poll)
	{
		DRV_PMI_MSG_PENDING_DEC(DRV_PMI_DEVICE_NUM_GET(p_device));
	}
#endif

#	if (DSL_PMI_SUPPORT_MSG_PROT_TRACE == 1)
	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
	(void)pmi_inst_mbox_info(p_instance, p_device, 1);
	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);
#	endif

	return PMI_ERR(RET_PMI_MSG_TIMEOUT);
}


/* Setup the Device Register access
*/
PMI_STATIC IFX_int_t pmi_dev_reg_info_set(
	struct dsl_drv_pmi_if_data_s *p_if_data)
{
	struct pmi_dev_reg_info_s *p_reg_info = IFX_NULL;

	p_reg_info = &p_if_data->reg_info[e_dsl_pmi_reg_type_reset];
	p_reg_info->reg_base_addr24 = VRX618_RESET_REG_DEV_ADDR24;
	p_reg_info->reg_idx_last = DSL_PMI_RESET_REG_IDX_LAST;

	p_reg_info = &p_if_data->reg_info[e_dsl_pmi_reg_type_hostctrl];
	p_reg_info->reg_base_addr24 = VRX618_HOST_REG_DEV_ADDR24;
	p_reg_info->reg_idx_last = DSL_PMI_HOST_REG_IDX_LAST;

	p_reg_info = &p_if_data->reg_info[e_dsl_pmi_reg_type_efuse];
	p_reg_info->reg_base_addr24 = VRX618_EFUSE_REG_DEV_ADDR24;
	p_reg_info->reg_idx_last = DSL_PMI_EFUSE_REG_IDX_LAST;

	p_reg_info = &p_if_data->reg_info[e_dsl_pmi_reg_type_gpio];
	p_reg_info->reg_base_addr24 = VRX618_GPIO_REG_DEV_ADDR24;
	p_reg_info->reg_idx_last = DSL_PMI_GPIO_REG_IDX_LAST;

	p_reg_info = &p_if_data->reg_info[e_dsl_pmi_reg_type_gpio_bset];
	p_reg_info->reg_base_addr24 = VRX618_GPIO_BSET_REG_DEV_ADDR24;
	p_reg_info->reg_idx_last = DSL_PMI_GPIO_BSET_REG_IDX_LAST;

	p_reg_info = &p_if_data->reg_info[e_dsl_pmi_reg_type_padctrl];
	p_reg_info->reg_base_addr24 = VRX618_PAD_CTRL_REG_DEV_ADDR24;
	p_reg_info->reg_idx_last = DSL_PMI_PAD_CTRL_REG_IDX_LAST;

	p_reg_info = &p_if_data->reg_info[e_dsl_pmi_reg_type_mdi0];
	p_reg_info->reg_base_addr24 = VRX618_MDI_REG_ME0_DEV_ADDR24;
	p_reg_info->reg_idx_last = DSL_PMI_MDI_REG_ME0_IDX_LAST;

	p_reg_info = &p_if_data->reg_info[e_dsl_pmi_reg_type_mdi1];
	p_reg_info->reg_base_addr24 = VRX618_MDI_REG_ME1_DEV_ADDR24;
	p_reg_info->reg_idx_last = DSL_PMI_MDI_REG_ME1_IDX_LAST;

	p_reg_info = &p_if_data->reg_info[e_dsl_pmi_reg_type_pss_gpr];
	p_reg_info->reg_base_addr24 = VRX618_PSS_GPR_REG_DEV_ADDR24;
	p_reg_info->reg_idx_last = DSL_PMI_PSS_GPR_REG_IDX_LAST;

	return IFX_SUCCESS;
}



/*
   Request the PCIe IF data:
   - check config valid
   - increment use count
*/
PMI_STATIC IFX_int_t pmi_glb_if_data_get(
	IFX_uint_t pcie_devif_num,
	struct dsl_drv_pmi_if_data_s **pp_if_data)
{
#if (DSL_PMI_HAVE_PCIE_MODE == 1) || (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1)
	IFX_int_t retval = IFX_ERROR;
	struct dsl_drv_pmi_if_data_s *p_if_data = IFX_NULL;

	if (!DSL_PMI_GLB_IF_NUM_ISVALID(pcie_devif_num))
	{
		*pp_if_data = IFX_NULL;
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	(void)drv_pmi_cfg_lock_get();
	p_if_data = DSL_PMI_GLB_IF_DATA_GET(pcie_devif_num);

	if ((p_if_data != IFX_NULL) && (DSL_PMI_IF_DATA_ISVALID(p_if_data)))
	{
		DSL_PMI_IF_DATA_USE_CNT_INC(p_if_data);
		retval = IFX_SUCCESS;
	}
	else
	{
		p_if_data = IFX_NULL;
		retval = PMI_ERR(RET_PMI_OP_PCI_MISSING);
	}
	(void)drv_pmi_cfg_lock_release();

	*pp_if_data = p_if_data;

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_HAVE_PCIE_MODE == 1) */
}

/*
   Give back the PCIe IF data:
   - check config valid
   - decrement use count
*/
PMI_STATIC IFX_int_t pmi_pcie_if_data_put(
	struct dsl_drv_pmi_if_data_s **pp_if_data)
{
#if (DSL_PMI_HAVE_PCIE_MODE == 1)
	IFX_int_t retval = IFX_ERROR;
	struct dsl_drv_pmi_if_data_s *p_if_data = *pp_if_data;

	if (p_if_data == IFX_NULL)
		{return PMI_ERR(RET_PMI_INTERNAL);}

	(void)drv_pmi_cfg_lock_get();
	if (DSL_PMI_IF_DATA_ISVALID(p_if_data))
	{
		DSL_PMI_IF_DATA_USE_CNT_DEC(p_if_data);
		retval = IFX_SUCCESS;
	}
	else
	{
		retval = PMI_ERR(RET_PMI_OP_PCI_MISSING);
	}
	(void)drv_pmi_cfg_lock_release();

	*pp_if_data = IFX_NULL;

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_HAVE_PCIE_MODE == 1) */
}


/* Sample Clock 528 MHz */
#define DSL_PMI_ICB_SAMPLE_CLK	528
/* k_val for delays > 1000 ps */
#define DSL_PMI_ICB_K_VAL_DEL_HIGH	80
/* k_val for delays <= 1000 ps */
#define DSL_PMI_ICB_K_VAL_DEL_LOW	400

/* Delay in ps
   Range: 0 - 3500
   Steps: 100ps */
static IFX_int_t pmi_icb_delay2reg_calc_ps(
	IFX_uint_t delay_ps,
	IFX_uint_t *p_k_val,
	IFX_uint_t *p_m_val,
	IFX_uint_t *p_blank)
{
	IFX_uint_t k_val, m_val, blank;

	if (delay_ps == 0)
	{
		*p_k_val = 0;
		*p_m_val = 0;
		*p_blank = 0;

		return IFX_SUCCESS;
	}
	k_val = (delay_ps <= 1000) ? DSL_PMI_ICB_K_VAL_DEL_LOW : DSL_PMI_ICB_K_VAL_DEL_HIGH;
	m_val = (k_val * delay_ps * DSL_PMI_ICB_SAMPLE_CLK) / (1000 * 1000);
	blank = (IFX_uint_t)m_val/20;

	*p_k_val = k_val;
	*p_m_val = m_val;
	*p_blank = blank;

	return IFX_SUCCESS;
}

static IFX_int_t pmi_icb_reg2delay_calc_ps(
	IFX_uint_t k_val,
	IFX_uint_t m_val,
	IFX_uint_t *p_delay_ps)
{
	IFX_uint_t delay_ps;

	if (k_val == 0)
	{
		*p_delay_ps = 0;
		return IFX_SUCCESS;
	}
	delay_ps = (m_val * 1000 * 1000) / (k_val * DSL_PMI_ICB_SAMPLE_CLK);
	*p_delay_ps = delay_ps;

	return IFX_SUCCESS;
}

/* Master: Check and wait for ICB link to be up

   Wait for ICB link to be up by polling ICB Link Status register (both Tx and Rx should be active)
*/
static IFX_int_t pmi_bnd_master__icb_link_isup(
	struct dsl_pmi_dev_context_s *p_dev_master,
	IFX_uint_t timeout_ms,
	IFX_uint_t *p_link_status)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t wait_cnt = 0, sleep_cycle_time_ms = DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS;
	IFX_uint_t dev_addr24;
	IFX_uint32_t regval = 0;

	dev_addr24 = DSL_PMI_ICB_REG_ICB_LS;
	if ((retval = dsl_pmi_devmem24_read32(p_dev_master,
			dev_addr24, PMI_DRV_APR_IDX_CTRL_USR, 1, &regval)) != IFX_SUCCESS)
		{return retval;}

	if ((regval & PMI_ICB_REG_ICB_LS_LINK_STAT) != PMI_ICB_REG_ICB_LS_LINK_STAT)
	{
		wait_cnt = timeout_ms / sleep_cycle_time_ms;
		while(wait_cnt > 0)
		{
			pmios_sleep_ms(sleep_cycle_time_ms);

			if ((retval = dsl_pmi_devmem24_read32(p_dev_master,
					dev_addr24, PMI_DRV_APR_IDX_CTRL_USR, 1, &regval)) != IFX_SUCCESS)
				{break;}
			if ((regval & PMI_ICB_REG_ICB_LS_LINK_STAT) == PMI_ICB_REG_ICB_LS_LINK_STAT)
				{break;}
			if (wait_cnt)
				{wait_cnt--;}
		}
	}

	if (retval != IFX_SUCCESS)
		{return retval;}

	PMI_USR_DBG(PMI, PMI_PRN_LOW,
		("PMI[%02d]: icb_link_isup - Status TX_UP=%d, RX_UP=%d" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_dev_master),
		(regval & PMI_ICB_REG_ICB_LS__TX_STAT) ? 1 : 0,
		(regval & PMI_ICB_REG_ICB_LS__RX_STAT) ? 1 : 0));

	if (p_link_status)
		{*p_link_status = regval;}

	return ((regval & PMI_ICB_REG_ICB_LS_LINK_STAT) == PMI_ICB_REG_ICB_LS_LINK_STAT) ? 1 : 0;
}

/* Master: Program the clock delays in PCDU of ICB master
   Currently use register values from g_dsl_pmi_drv_icb_cfg (default or sysfs)

   Sequence:
   - disable register usage (for value change)
   - enable register usage
   - update PDU RX/TX settings
   - enable register usage

   Todo: Extend the device config interface:
   - get user argument (delay, etc)
     --> calculate the register values internally
*/
static IFX_int_t pmi_bnd_master__icb_link_clk_delay_set(
	struct dsl_pmi_dev_context_s *p_dev_master)
{
	IFX_int_t retval = IFX_SUCCESS, tmp;
	IFX_uint_t dev_addr24;
	IFX_uint32_t regval = 0;

	if (PMI_G_CFG_ICB_CNTRL_TX_DEL_WR_SKIP_ISSET &&
	    PMI_G_CFG_ICB_CNTRL_RX_DEL_WR_SKIP_ISSET)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: icb_link_clk_delay_set - skipped TX and RX delay setup" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_dev_master)));
		return IFX_SUCCESS;
	}

	/*
	   disable register usage (for value change)
	   enable register usage
	*/
	dev_addr24 = DSL_PMI_ICB_REG_XMII_CFG_EN;
	regval = PMI_ICB_REG_XMII_CFG_EN__IEN;
	tmp = dsl_pmi_devmem24_write32(p_dev_master,
		dev_addr24, PMI_DRV_APR_IDX_CTRL_USR, 1, &regval);
	retval = (retval == IFX_SUCCESS) ? tmp : retval;

	dev_addr24 = DSL_PMI_ICB_REG_PCDU_CFG;
	regval = PMI_ICB_REG_PCDU_CFG__RXDLY;
	tmp = dsl_pmi_devmem24_write32(p_dev_master,
		dev_addr24, PMI_DRV_APR_IDX_CTRL_USR, 1, &regval);
	retval = (retval == IFX_SUCCESS) ? tmp : retval;

	/*
	   update PDU TX settings
	*/
	if (PMI_G_CFG_ICB_CNTRL_TX_DEL_WR_SKIP_ISSET)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: icb_link_clk_delay_set - skipped TX delay setup" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_dev_master)));
	}
	else
	{
		dev_addr24 = DSL_PMI_ICB_REG_PCDU_TX_KVAL;
		regval = DSL_PMI_G_CFG_ICB_TX_KVAL;
		tmp = dsl_pmi_devmem24_write32(p_dev_master,
			dev_addr24, PMI_DRV_APR_IDX_CTRL_USR, 1, &regval);
		retval = (retval == IFX_SUCCESS) ? tmp : retval;

		dev_addr24 = DSL_PMI_ICB_REG_PCDU_TX_MREQ;
		regval = DSL_PMI_G_CFG_ICB_TX_MREQ;
		tmp = dsl_pmi_devmem24_write32(p_dev_master,
			dev_addr24, PMI_DRV_APR_IDX_CTRL_USR, 1, &regval);
		retval = (retval == IFX_SUCCESS) ? tmp : retval;

		dev_addr24 = DSL_PMI_ICB_REG_PCDU_TX_MBLK;
		regval = DSL_PMI_G_CFG_ICB_TX_MBLK;
		tmp = dsl_pmi_devmem24_write32(p_dev_master,
			dev_addr24, PMI_DRV_APR_IDX_CTRL_USR, 1, &regval);
		retval = (retval == IFX_SUCCESS) ? tmp : retval;

		dev_addr24 = DSL_PMI_ICB_REG_PCDU_TX_DELLEN;
		regval = DSL_PMI_G_CFG_ICB_TX_DELLEN;
		tmp = dsl_pmi_devmem24_write32(p_dev_master,
			dev_addr24, PMI_DRV_APR_IDX_CTRL_USR, 1, &regval);
		retval = (retval == IFX_SUCCESS) ? tmp : retval;
	}

	/*
	   update PDU RX settings
	*/
	if (PMI_G_CFG_ICB_CNTRL_RX_DEL_WR_SKIP_ISSET)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: icb_link_clk_delay_set - skipped RX delay setup" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_dev_master)));
	}
	else
	{
		dev_addr24 = DSL_PMI_ICB_REG_PCDU_RX_KVAL;
		regval = DSL_PMI_G_CFG_ICB_RX_KVAL;
		tmp = dsl_pmi_devmem24_write32(p_dev_master,
			dev_addr24, PMI_DRV_APR_IDX_CTRL_USR, 1, &regval);
		retval = (retval == IFX_SUCCESS) ? tmp : retval;

		dev_addr24 = DSL_PMI_ICB_REG_PCDU_RX_MREQ;
		regval = DSL_PMI_G_CFG_ICB_RX_MREQ;
		tmp = dsl_pmi_devmem24_write32(p_dev_master,
			dev_addr24, PMI_DRV_APR_IDX_CTRL_USR, 1, &regval);
		retval = (retval == IFX_SUCCESS) ? tmp : retval;

		dev_addr24 = DSL_PMI_ICB_REG_PCDU_RX_MBLK;
		regval = DSL_PMI_G_CFG_ICB_RX_MBLK;
		tmp = dsl_pmi_devmem24_write32(p_dev_master,
			dev_addr24, PMI_DRV_APR_IDX_CTRL_USR, 1, &regval);
		retval = (retval == IFX_SUCCESS) ? tmp : retval;

		dev_addr24 = DSL_PMI_ICB_REG_PCDU_RX_DELLEN;
		regval = DSL_PMI_G_CFG_ICB_RX_DELLEN;
		tmp = dsl_pmi_devmem24_write32(p_dev_master,
			dev_addr24, PMI_DRV_APR_IDX_CTRL_USR, 1, &regval);
		retval = (retval == IFX_SUCCESS) ? tmp : retval;
	}

	/*
	   enable register usage (for value change)
	*/
	dev_addr24 = DSL_PMI_ICB_REG_XMII_CFG_EN;
	regval = 0;
	tmp = dsl_pmi_devmem24_write32(p_dev_master,
		dev_addr24, PMI_DRV_APR_IDX_CTRL_USR, 1, &regval);
	retval = (retval == IFX_SUCCESS) ? tmp : retval;

	if (retval != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: icb_link_clk_delay_set failed (ret=%d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_dev_master), retval));
	}

	return retval;
}

/* FCSI address 0x55: 0x9A6F
   Bit0: clock enable
   Bit3: select parallel termination (50 Ohm)
         0: use external resistor
         1: use internal resistor
*/
#define PMI_FCSI_REG_ICB_CLK_ADDR	0x55
#define PMI_FCSI_REG_ICB_CLK_DEF	0x9A66
#define PMI_FCSI_REG_ICB_CLK_ENABLE	0x0001
#define PMI_FCSI_REG_ICB_CLK_INT_TERM	0x0008


/* Master: Enable ICB slave's reference clock
   (by writing to Vega's Central slice (FCSI address 0x55))
*/
static IFX_int_t pmi_bnd_master__icb_link_clk_enable(
	struct dsl_pmi_dev_context_s *p_dev_master)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t dev_addr24;
	IFX_uint32_t regval = 0;

	if (PMI_G_CFG_ICB_CNTRL_CLK_ENABLE_SKIP_ISSET)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: icb_link_clk_enable - skipped" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_dev_master)));
		return IFX_SUCCESS;
	}

	/* reset of the FCSI controller is done outside - part of the driver startup */

	/* setup write cmd */
	regval = 0;
	dev_addr24 = DSL_PMI_CLK_REG_FCSI_CMD_PL;
	PMI_REG_MASKED_FLAGS_SET(regval,
		PMI_REG_FCSI_CMD_PL_CMD_WRITE, PMI_REG_FCSI_CMD_PL_CMD);
	PMI_REG_MASKED_FLAGS_SET(regval,
		PMI_FCSI_REG_ICB_CLK_ADDR, PMI_REG_FCSI_CMD_PL_ADDR);
	if ((retval = dsl_pmi_devmem24_write32(p_dev_master,
		dev_addr24, PMI_DRV_APR_IDX_CTRL_USR, 1, &regval)) == IFX_SUCCESS)
	{
		/* write data --> triggers the FCSI cmd execution */
		dev_addr24 = DSL_PMI_CLK_REG_FCSI_XBUF_PL;
		regval = PMI_FCSI_REG_ICB_CLK_DEF | PMI_FCSI_REG_ICB_CLK_ENABLE;
		if (PMI_G_CFG_ICB_CNTRL_INT_TERM_ISSET)
			{regval |= PMI_FCSI_REG_ICB_CLK_INT_TERM;}
		retval = dsl_pmi_devmem24_write32(p_dev_master,
			dev_addr24, PMI_DRV_APR_IDX_CTRL_USR, 1, &regval);
	}
	/* ToDo - wait ? */

	if (retval != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: icb_link_clk_enable failed (ret=%d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_dev_master), retval));
	}
	return retval;
}

static IFX_int_t pmi_dev_gpio_dir_set(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t apr_idx,
	IFX_uint32_t gpio_port,
	const IFX_int_t b_dir_out)
{
	return dsl_pmi_dev_reg_set(p_device,
		e_dsl_pmi_reg_type_gpio_bset,
		(b_dir_out == 1) ? e_gpio_bset_reg_dirset : e_gpio_bset_reg_dirclr,
		apr_idx, gpio_port);
}

static IFX_int_t pmi_dev_gpio_val_set(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t apr_idx,
	IFX_uint32_t gpio_port,
	const IFX_int_t b_val)
{
	return dsl_pmi_dev_reg_set(p_device,
		e_dsl_pmi_reg_type_gpio_bset,
		(b_val == 1) ? e_gpio_bset_reg_outset : e_gpio_bset_reg_outclr,
		apr_idx, gpio_port);
}

/* Power Down config - GPIO Port 17 is used to reset the ICB slave */
#define PMI_GPIO_REG_PORT17_ICB_SLAVE_RST	PMI_GPIO_REG_PORT17

/* Master: Activate Reset for the ICB slave via the GPIO17
   Reset is low active
*/
static IFX_int_t pmi_bnd_master__icb_slave_rst_activate(
	struct dsl_pmi_dev_context_s *p_dev_master)
{
	IFX_int_t retval = IFX_SUCCESS, tmp_ret;
	const IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR;

	if (PMI_G_CFG_ICB_CNTRL_SLAVE_RST_SKIP_ISSET)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: icb_slave_rst activate - skipped" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_dev_master)));
		return IFX_SUCCESS;
	}

	/* Setup GPIO Port 17:
	   Val=HIGH, Dir=OUT --> no ICB Slave reset
	*/
	tmp_ret = pmi_dev_gpio_val_set(p_dev_master, apr_idx,
			PMI_GPIO_REG_PORT17_ICB_SLAVE_RST, 1);
	retval = retval ? retval : tmp_ret;
	tmp_ret = pmi_dev_gpio_dir_set(p_dev_master, apr_idx,
			PMI_GPIO_REG_PORT17_ICB_SLAVE_RST, 1);
	retval = retval ? retval : tmp_ret;
	pmios_sleep_ms(10);

	/* Reset Slave Activate:
	   Val = LOW, Dir=OUT --> ICB Slave in reset
	*/
	tmp_ret = pmi_dev_gpio_val_set(p_dev_master, apr_idx,
			PMI_GPIO_REG_PORT17_ICB_SLAVE_RST, 0);
	retval = retval ? retval : tmp_ret;
	pmios_sleep_ms(5);

	if (retval != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: icb_slave_rst - activate with errors (ret=%d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_dev_master), retval));
	}
	else
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: icb_slave_rst - activate done!" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_dev_master)));
	}

	return retval;
}

/* Master: Deactivate Reset for the ICB slave via the GPIO17
   Reset is low active
*/
static IFX_int_t pmi_bnd_master__icb_slave_rst_deactivate(
	struct dsl_pmi_dev_context_s *p_dev_master)
{
	IFX_int_t retval = IFX_SUCCESS, tmp_ret;
	const IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR;

	if (PMI_G_CFG_ICB_CNTRL_SLAVE_RST_SKIP_ISSET)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: icb_slave_rst deactivate - skipped" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_dev_master)));
		return IFX_SUCCESS;
	}

	/* From: Reset Slave Activate:
	   Val = LOW, Dir=OUT --> ICB Slave in reset
	*/


	/* Reset Slave deactivate
	   Val = HIGH, Dir=OUT --> no ICB Slave reset
	*/
	pmios_sleep_ms(5);
	tmp_ret = pmi_dev_gpio_val_set(p_dev_master, apr_idx,
			PMI_GPIO_REG_PORT17_ICB_SLAVE_RST, 1);
	retval = retval ? retval : tmp_ret;
	pmios_sleep_ms(10);

	/* Reset power-up/reset settings
	   Dir = IN, Val = LOW --> internal pullup, no ICB Slave reset
	*/
	tmp_ret = pmi_dev_gpio_dir_set(p_dev_master, apr_idx,
			PMI_GPIO_REG_PORT17_ICB_SLAVE_RST, 0);
	retval = retval ? retval : tmp_ret;
	tmp_ret = pmi_dev_gpio_val_set(p_dev_master, apr_idx,
			PMI_GPIO_REG_PORT17_ICB_SLAVE_RST, 0);
	retval = retval ? retval : tmp_ret;

	if (retval != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: icb_slave_rst - deactivate with errors (ret=%d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_dev_master), retval));
	}
	else
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: icb_slave_rst - deactivate done!" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_dev_master)));
	}

	return retval;
}

/* Master: Reset the ICB slave via the GPIO17
   Reset is low active
   GPIO17: power-up/reset setup - dir=in, level=low
           --> pullup would keep the signal on high
   Sequence:
   - set level=high, dir=out --> no reset
   - toggle pin: high --> low --> high
   - reset settings: dir=in, level=low
*/
static IFX_int_t pmi_bnd_master__icb_slave_rst(
	struct dsl_pmi_dev_context_s *p_dev_master)
{
	IFX_int_t retval = IFX_SUCCESS, tmp_ret;

	if (PMI_G_CFG_ICB_CNTRL_SLAVE_RST_SKIP_ISSET)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: icb_slave_rst - skipped" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_dev_master)));
		return IFX_SUCCESS;
	}

	/* activate ICB Slave reset */
	tmp_ret = pmi_bnd_master__icb_slave_rst_activate(p_dev_master);
	retval = retval ? retval : tmp_ret;
	/* deactivate ICB Slave reset */
	tmp_ret = pmi_bnd_master__icb_slave_rst_deactivate(p_dev_master);
	retval = retval ? retval : tmp_ret;

	return retval;
}


/* Master: Configure and bringup the ICB link to the slave device

   # check if the ICB link is up (ICB Link Status Register)
     --> configure the interface

   # configure the ICB link:
     - Enable ICB slave's reference clock by writing to Vega's Central slice (FCSI address 0x55)
     - Program the clock delays in PCDU of ICB master (IPTC UAS)
     - Enable the clocks and clock muxes of the ICB module in ICB master (IPTC UAS)
     - Set BE bit in IAC register of ICB master

   --> Wait for ICB link to be up by polling ICB Link Status register (both Tx and Rx should be active)

*/
static IFX_int_t pmi_bnd_master__icb_link_enable(
	struct dsl_pmi_dev_context_s *p_dev_master,
	const IFX_uint_t force_op_mask)
{
	IFX_int_t retval = IFX_SUCCESS, link_up = 0;
	IFX_uint_t tmp_mask = force_op_mask;

	if ((link_up = pmi_bnd_master__icb_link_isup(p_dev_master, 0, IFX_NULL)) < 0)
		{return link_up;}
	if ((link_up == 1) && (tmp_mask == 0))
		{return IFX_SUCCESS;}
	if ((tmp_mask & DRV_PMI_ICB_LINK_ENABLE_CLK_DELAY_SET) || (link_up == 0))
	{
		/* setup the clock delay settings on the master device */
		if ((retval = drv_pmi_icb_link_control(p_dev_master,
				DRV_PMI_ICB_LINK_ENABLE_CLK_DELAY_SET)) != IFX_SUCCESS)
			{return retval;}
	}
	tmp_mask &= ~DRV_PMI_ICB_LINK_ENABLE_CLK_DELAY_SET;

	if ((link_up = pmi_bnd_master__icb_link_isup(p_dev_master, 0, IFX_NULL)) < 0)
		{return link_up;}
	if ((link_up == 1) && (tmp_mask == 0))
		{return IFX_SUCCESS;}
	if ((tmp_mask & DRV_PMI_ICB_LINK_ENABLE_CLK_ENABLE) || (link_up == 0))
	{
		/* enable the clock out from master to slave */
		if ((retval = drv_pmi_icb_link_control(p_dev_master,
				DRV_PMI_ICB_LINK_ENABLE_CLK_ENABLE)) != IFX_SUCCESS)
			{return retval;}
	}
	tmp_mask &= ~DRV_PMI_ICB_LINK_ENABLE_CLK_ENABLE;

	/* give more time */
	if ((link_up = pmi_bnd_master__icb_link_isup(p_dev_master,
		(DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS * 2), IFX_NULL)) < 0)
		{return link_up;}
	if ((link_up == 1) && (tmp_mask == 0))
		{return IFX_SUCCESS;}
	if ((tmp_mask & DRV_PMI_ICB_LINK_ENABLE_SLAVE_RST) || (link_up == 0))
	{
		/* reset the slave directly */
		if ((retval = drv_pmi_icb_link_control(p_dev_master,
				DRV_PMI_ICB_LINK_ENABLE_SLAVE_RST)) != IFX_SUCCESS)
			{return retval;}
	}
	tmp_mask &= ~DRV_PMI_ICB_LINK_ENABLE_SLAVE_RST;

	/* give more time */
	if ((link_up = pmi_bnd_master__icb_link_isup(p_dev_master,
		(DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS * 2), IFX_NULL)) < 0)
		{return link_up;}
	if (link_up == 1)
		{return IFX_SUCCESS;}

	if (PMI_G_CFG_ICB_CNTRL_FORCE_UP_ISSET)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: icb_access_enable_master - force link up" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_dev_master)));
		return IFX_SUCCESS;
	}
	return (link_up == 0) ? PMI_ERR(RET_PMI_CFG_ICB_DOWN) : link_up;
}


/* BAR register maks */
#define PMI_BAR_REG_MASK	0x3FF
#define PMI_BAR_REG_POS		22

/* ICB: bonding slave, 32 MB address space --> use only the upper 7 bits */
#define PMI_ABAR_REG_MASK_ICB	0x3F8

/* Configure to access on the slave device

   Program the ABAR register in ICB slave device
   Reset the crossbars in ICB slave device using CHIP_RST_CTRL register
*/
static IFX_int_t pmi_bnd_slave__icb_addr_setup(
	struct dsl_pmi_dev_context_s *p_dev_slave,
	struct dsl_pmi_dev_context_s *p_dev_master,
	struct dsl_drv_pmi_if_data_s *p_if_data)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR;
	IFX_uint32_t abar_reg = 0, bar0_reg = 0, reg_val = 0;

	/* get BAR cfg from master PCIe Config */
	retval = dsl_pmi_devmem24_read32(p_dev_master,
		DSL_PMI_PCIE_EP_REG_BAR0, apr_idx, 1, &bar0_reg);

	/* ABAR for ICB: 32 MB address space, upper 7 bits of the BAR
	   Phy Addr [31:22] = BAR[9:0]
	   --> for ICB ABAR[9:0] = BAR[9:3] */
	abar_reg = ((DRV_PMI_IF_DATA_PHY_ADDR_LOW_GET(p_if_data) >> PMI_BAR_REG_POS) & PMI_ABAR_REG_MASK_ICB);
	if (abar_reg != DSL_PMI_PCIE_EP_REG_BAR0_BAR_GET(bar0_reg))
	{
		/* warning - BAR / ABAR mismatch*/
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: dev_icb_access_enable_slave - BAR/ABAR (0x%08X/0x%08X) mismatch" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_dev_slave),
			DSL_PMI_PCIE_EP_REG_BAR0_BAR_GET(bar0_reg), abar_reg));
	}
	else
	{
		PMI_USR_DBG(PMI, PMI_PRN_NORMAL,
			("PMI[%02d]: dev_icb_access_enable_slave - ABAR=0x%08X" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_dev_slave), abar_reg));
	}

	/* setup ABAR on slave */
	if ((retval = dsl_pmi_dev_reg_set(p_dev_slave,
			e_dsl_pmi_reg_type_hostctrl, e_host_reg_abar,
			apr_idx, abar_reg)) != IFX_SUCCESS)
		{return retval;}

	/* trigger xBar reset */
	reg_val  = PMI_HOST_RESET_CHIP_RST_CTRL_AXBAR | PMI_HOST_RESET_CHIP_RST_CTRL_OXBAR;
	reg_val |= PMI_HOST_RESET_CHIP_RST_CTRL_ABAR_EN;
	if ((retval = dsl_pmi_dev_reg_set(p_dev_slave,
			e_dsl_pmi_reg_type_reset, e_reset_reg_chip_rst_ctrl,
			apr_idx, reg_val)) != IFX_SUCCESS)
		{return retval;}
	pmios_sleep_ms(1);

	return retval;
}

/* Enable ICB/bonding access on master and slave devcie
   - starting point is the slave setup
   - master must already exists
   M: enable ICB link
   M: enable bonding access (address decoding)
   S: setup address cfg
   M: enable full address decoding in Orion Xbar
     (by setting BAP bit in IAC register)
   S: BAP
*/
static IFX_int_t pmi_bnd_slave__icb_access_enable(
	struct dsl_pmi_dev_context_s *p_dev_slave,
	struct dsl_drv_pmi_if_data_s *p_if_data)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_dev_master = DRV_PMI_BND_RDEV_GET(p_dev_slave);

	if (p_dev_master == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_INVALID);}
	if (!DRV_PMI_BND_TYPE_ISMASTER(p_dev_master))
		{return PMI_ERR(RET_PMI_CFG_INVALID);}

	DRV_PMI_LOCK_DEVICE_GET(p_dev_master);
	if ((retval = pmi_bnd_master__icb_link_enable(p_dev_master, 0)) != IFX_SUCCESS)
	{
		DRV_PMI_LOCK_DEVICE_RELEASE(p_dev_master);
		return retval;
	}
	DRV_PMI_LOCK_DEVICE_RELEASE(p_dev_master);

	if ((retval = drv_pmi_icb_address_cfg(p_dev_master,
			PMI_HOST_REG_IAC_BE, PMI_HOST_REG_IAC_BE)) != IFX_SUCCESS)
		{return retval;}
	if ((retval = pmi_bnd_slave__icb_addr_setup(
				p_dev_slave, p_dev_master, p_if_data)) != IFX_SUCCESS)
		{return retval;}
	if ((retval = drv_pmi_icb_address_cfg(p_dev_master,
			PMI_HOST_REG_IAC_BAP, PMI_HOST_REG_IAC_BAP)) != IFX_SUCCESS)
		{return retval;}
	/* clarify - set BAP on slave without read-modify-write */
	if ((retval = drv_pmi_icb_address_cfg(p_dev_slave,
			PMI_HOST_REG_IAC_BAP, PMI_HOST_REG_IAC_BAP)) != IFX_SUCCESS)
		{return retval;}
	/*
	IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR;
	IFX_uint32_t reg_val = 0;
	reg_val |= PMI_HOST_REG_IAC_BAP;
	if ((retval = dsl_pmi_dev_reg_set(p_dev_slave,
			e_dsl_pmi_reg_type_hostctrl, e_host_reg_iac,
			apr_idx, reg_val)) == IFX_SUCCESS)
		{return retval;}
	*/

	return retval;
}

/* Check the driver setup and config:
   # Master
   - Slave still not exist or not configured
   # Slave
   - Master device must exist and configured (dev_up, device access)
   - both must use the same PCIe interface
*/
static IFX_int_t pmi_bnd_dev_cfg_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_config_s *p_dev_cfg)
{
	IFX_uint_t bnd_dev_num;
	struct dsl_pmi_dev_context_s *p_bnd_dev = IFX_NULL;

	DRV_PMI_BND_TYPE_SET(p_device, e_bnd_dev_type_none);
	if (!(p_dev_cfg->bnd_info & DSL_PMI_IOCTL_DEV_CONFIG_BND_TYPES))
		{return IFX_SUCCESS;}

	bnd_dev_num = (p_dev_cfg->bnd_info & DSL_PMI_IOCTL_DEV_CONFIG_BND_PARTNER) >> 16;
	if ((bnd_dev_num >= DSL_PMI_G_CFG_USED_DEVS) ||
	    (bnd_dev_num == (unsigned int)DRV_PMI_DEVICE_NUM_GET(p_device)))
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: dev_bnd_cfg_set - bnd_dev_num=%d invalid" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), bnd_dev_num));

		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	p_bnd_dev = p_dsl_pmi_drv_dev_context[bnd_dev_num];
	switch (p_dev_cfg->bnd_info & DSL_PMI_IOCTL_DEV_CONFIG_BND_TYPES)
	{
	case DSL_PMI_IOCTL_DEV_CONFIG_BND_MASTER:
		DRV_PMI_BND_TYPE_SET(p_device, e_bnd_dev_type_master);
		DRV_PMI_BND_RDEV_NUM_SET(p_device, bnd_dev_num);
		if (p_bnd_dev != IFX_NULL)
		{
			if (DRV_PMI_DEVICE_STATE_CHECK_LE(p_bnd_dev, e_dsl_pmi_device_cfg_state_dev_init))
			{
				DRV_PMI_BND_TYPE_SET(p_device, e_bnd_dev_type_master);
				DRV_PMI_BND_RDEV_NUM_SET(p_device, bnd_dev_num);
				DRV_PMI_BND_RDEV_SET(p_device, p_bnd_dev);
			}
			else
			{
				PMI_USR_ERR(PMI,
					("PMI[%02d]: dev_bnd_cfg_set - bnd_dev_num=%d already exists" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device), bnd_dev_num));
				return PMI_ERR(RET_PMI_EXISTS);
			}
		}
		break;
	case DSL_PMI_IOCTL_DEV_CONFIG_BND_SLAVE:
		if (p_bnd_dev == IFX_NULL)
		{
			PMI_USR_ERR(PMI,
				("PMI[%02d]: dev_bnd_cfg_set - master dev[%02d] not exist" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), bnd_dev_num));
			return PMI_ERR(RET_PMI_CFG_NOINIT);
		}

		if (DRV_PMI_DEVICE_STATE_CHECK_LE(p_bnd_dev, e_dsl_pmi_device_cfg_state_dev_up))
		{
			PMI_USR_ERR(PMI,
				("PMI[%02d]: dev_bnd_cfg_set - master dev[%02d] state=%d invalid" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), bnd_dev_num,
				DRV_PMI_DEVICE_STATE_GET(p_bnd_dev)));
			return PMI_ERR(RET_PMI_CFG_STATE);
		}
		if ((DRV_PMI_BND_RDEV_NUM_GET(p_bnd_dev) != DRV_PMI_DEVICE_NUM_GET(p_device)) ||
		    (DRV_PMI_BND_TYPE_GET(p_bnd_dev) != DSL_PMI_IOCTL_DEV_CONFIG_BND_MASTER))
		{
			PMI_USR_ERR(PMI,
				("PMI[%02d]: dev_bnd_cfg_set - master dev[%02d] type=%d, slave=%d != curr=%d" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), bnd_dev_num,
				DRV_PMI_BND_TYPE_GET(p_bnd_dev),
				DRV_PMI_BND_RDEV_NUM_GET(p_bnd_dev), DRV_PMI_DEVICE_NUM_GET(p_device)));
			return PMI_ERR(RET_PMI_CFG_INVALID);
		}
		DRV_PMI_BND_RDEV_NUM_SET(p_device, bnd_dev_num);
		DRV_PMI_BND_TYPE_SET(p_device, e_bnd_dev_type_slave);
		DRV_PMI_BND_RDEV_SET(p_device, p_bnd_dev);
		/* set remote device on master */
		DRV_PMI_BND_RDEV_SET(p_bnd_dev, p_device);
		break;
	default:
		PMI_USR_ERR(PMI,
			("PMI[%02d]: dev_bnd_cfg_set - unknown bnd_info=%d" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_dev_cfg->bnd_info));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	return IFX_SUCCESS;
}

/* Reset the central FCSI LC PLL controller

Note:
   This reset would switch off the 36 MHz clock output (for the slave device).
   The switch off of the clock while the slave is already running corrupts
   the slave and no access would be possible anymore


   Master:
      b_startup == 1: don't skip the reset
      b_startup == 0: Skip reset if the ICB link is already established
   Non-Bonded, Slave: reset with each soft reset and start-up
*/
PMI_STATIC IFX_int_t pmi_fcsi_lc_pll_reset(
	struct dsl_pmi_dev_context_s *p_device,
	const int b_startup)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t dev_addr24;
	IFX_uint32_t regval = 0;

	if ((DRV_PMI_BND_TYPE_ISMASTER(p_device)) && (b_startup == 0) &&
	    (!PMI_G_CFG_ICB_CNTRL_FCSI_RST_SKIP_ISSET))
	{
		/* Check ICB link */
		if ((retval = pmi_bnd_master__icb_link_isup(
				p_device, 0, &regval)) < 0)
			{return retval;}
		if (retval == 1)
		{
			PMI_USR_DBG(PMI, PMI_PRN_HIGH,
				("PMI[%02d]: fcsi_lc_pll_reset - skipped, ICB link already up (startup=%d)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), b_startup));
			return IFX_SUCCESS;
		}
	}

	/*
	   reset the central FCSI LC PLL controller
	*/
	PMI_USR_DBG(PMI, PMI_PRN_HIGH,
		("PMI[%02d]: fcsi_lc_pll_reset - exec (startup=%d)" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), b_startup));

	regval = 0;
	dev_addr24 = DSL_PMI_CLK_REG_FCSI_CMD_PL;
	PMI_REG_MASKED_FLAGS_SET(regval,
		PMI_REG_FCSI_CMD_PL_CMD_RST, PMI_REG_FCSI_CMD_PL_CMD);
	if ((retval = dsl_pmi_devmem24_write32(p_device,
		dev_addr24, PMI_DRV_APR_IDX_CTRL_USR, 1, &regval)) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: fcsi_lc_pll_reset failed (ret=%d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), retval));
		return retval;
	}

	/* ToDo - wait ? */

	return retval;
}

/*
   Clarify: set basic settings necessary for startup.
   - FCSI Reset:
     - Non-bonded, bonding slave: reset FCSI
     - Non-bonded: disable ICB clock
     - Bonding master: reset only if the ICB link is not up.
   - CURTSYS-1250: keep the Slave in reset before we activate the clock
*/
PMI_STATIC IFX_int_t pmi_device_startup_cfg_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_dev_interface_s *p_dev_if,
	const int b_startup)
{
	IFX_uint32_t regval = 0;
	IFX_uint_t dev_addr24;
	IFX_int_t retval;

	retval = pmi_fcsi_lc_pll_reset(p_device, b_startup);

	if ((DRV_PMI_BND_TYPE_ISMASTER(p_device)) && (b_startup == 1))
	{
		IFX_int_t rettmp;

		rettmp = drv_pmi_icb_link_control(p_device,
			DRV_PMI_ICB_LINK_ENABLE_SLAVE_RST_ACT);
		retval = retval ? retval : rettmp;

		rettmp = drv_pmi_icb_link_control(p_device,
			(  DRV_PMI_ICB_LINK_ENABLE_CLK_DELAY_SET
			 | DRV_PMI_ICB_LINK_ENABLE_CLK_ENABLE
			 | DRV_PMI_ICB_LINK_ENABLE_SLAVE_RST_DEACT) );
		retval = retval ? retval : rettmp;
	}

	if (DRV_PMI_BND_TYPE_ISNONBONDED(p_device))
	{
		/* CURTSYS-3043: In non-bonding case disable the clock out put to avoid a disturbance */
		dev_addr24 = DSL_PMI_ICB_REG_XMII_CFG;
		if ((retval = dsl_pmi_devmem24_read32(p_device,
			dev_addr24, PMI_DRV_APR_IDX_CTRL_USR, 1, &regval)) != IFX_SUCCESS)
		{return retval;}

		if (regval & (PMI_ICB_REG_XMII_CFG__EN | PMI_ICB_REG_XMII_CFG__ISOL))
		{
			regval &= ~(PMI_ICB_REG_XMII_CFG__EN | PMI_ICB_REG_XMII_CFG__ISOL);

			dsl_pmi_devmem24_write32(p_device,
				dev_addr24, PMI_DRV_APR_IDX_CTRL_USR, 1, &regval);
		}
	}

	return retval;
}

/*
   - check device state, interface state
   - get bootmode, chipid, ... ?
*/
PMI_STATIC IFX_int_t pmi_device_startup_cfg_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_dev_interface_s *p_dev_if)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t regval = 0, boot_mode = 0xFFFFFFFF;
	IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR;

	if (DRV_PMI_DEV_IF_STATE_GET(&p_device->dev_if) != e_dsl_pmi_if_up)
		{return PMI_ERR(RET_PMI_OP_NO_HW);}

	if ((retval = dsl_pmi_dev_reg_get(p_device,
			e_dsl_pmi_reg_type_padctrl, e_padctrl_reg_chipcfg,
			apr_idx, &regval)) != IFX_SUCCESS)
		{return retval;}

	switch (boot_mode = PMI_PADCTRL_CHIPCFG_BTCFG_GET(regval))
	{
#if (DSL_PMI_HAVE_PCIE_MODE == 1)
	case PMI_PADCTRL_REG_CHIPCFG__BTCFG_PCIE:
		p_device->dev_if.boot_mode = PMI_PADCTRL_REG_CHIPCFG__BTCFG_PCIE;
		break;
#endif

#if (DSL_PMI_HAVE_FLASH_MODE == 1)
	case PMI_PADCTRL_REG_CHIPCFG__BTCFG_FLASH:
		p_device->dev_if.boot_mode = PMI_PADCTRL_REG_CHIPCFG__BTCFG_FLASH;
		break;
#else
#	if (DSL_PMI_HAVE_PCIE_MODE == 1) || (DSL_PMI_SIMULATION == 1)
	/* simulation - simulate warmstart */
	case PMI_PADCTRL_REG_CHIPCFG__BTCFG_FLASH:
		p_device->dev_if.boot_mode = PMI_PADCTRL_REG_CHIPCFG__BTCFG_PCIE;
		break;
#	endif
#endif

#if (DSL_PMI_HAVE_SPI_MODE == 1)
	case PMI_PADCTRL_REG_CHIPCFG__BTCFG_SPI:
		p_device->dev_if.boot_mode = PMI_PADCTRL_REG_CHIPCFG__BTCFG_SPI;
		break;
#endif

#if (DSL_PMI_HAVE_PCIE_MODE == 1)
	case PMI_PADCTRL_REG_CHIPCFG__BTCFG_BOND:
		p_device->dev_if.boot_mode = PMI_PADCTRL_REG_CHIPCFG__BTCFG_BOND;
		break;
#endif

	default:
		p_device->dev_if.boot_mode = 0xFF;
		retval = PMI_ERR(RET_PMI_OP_HW_CFG);
	}

	return retval;
}

/* get PSS (IPTC and PMD) run-state
*/
PMI_STATIC IFX_int_t pmi_device_state_update(
	struct dsl_pmi_dev_context_s *p_device,
	enum dsl_pmi_device_cfg_state_e *p_curr_state)
{
	IFX_uint_t runstate=0;

	(void)dsl_pmi_device_run_state_get(p_device, &runstate);
	if ((runstate != 0x3) & (DSL_PMI_G_CFG_FORCE_RUN_STATE))
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: pmi_device_state_update - "
			 "PSS0 (IPTC) = %s, PSS1 (PMD) = %s --> overwrite = 0x%X" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device),
			(runstate & DSL_PMI_PSS_STATE_PSS0) ? "RUN" : "HALT",
			(runstate & DSL_PMI_PSS_STATE_PSS1) ? "RUN" : "HALT",
			DSL_PMI_G_CFG_FORCE_RUN_STATE));
		runstate = DSL_PMI_G_CFG_FORCE_RUN_STATE;
	}

	switch (runstate)
	{
	case 0x1:
		if (DRV_PMI_FW_CNTRL_STATE_GET(p_device) >= e_pmi_dwld_state_p0_run)
			{*p_curr_state = e_dsl_pmi_device_cfg_state_dev_run;}
		else
			{*p_curr_state = e_dsl_pmi_device_cfg_state_dev_up;}
	break;
	case 0x3:
		*p_curr_state = e_dsl_pmi_device_cfg_state_dev_run;
	break;
	default:
		*p_curr_state = e_dsl_pmi_device_cfg_state_dev_init;
		PMI_USR_DBG(PMI, PMI_PRN_NORMAL,
			("PMI[%02d]: pmi_device_state_update - PSS0 (IPTC) = %s, PSS1 (PMD) = %s" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device),
			(runstate & 0x1) ? "RUN" : "HALT",
			(runstate & 0x2) ? "RUN" : "HALT"));
	}

	return IFX_SUCCESS;
}


/*
   Set the device configuration
   PCIe Mode
   - physical baseaddress (BAR)
   - irq

   ==> detect the physical device.
*/
PMI_STATIC IFX_int_t pmi_dev_cfg_set__internal(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_config_s *p_dev_cfg)
{
	IFX_int_t retval = IFX_SUCCESS;
	enum dsl_pmi_device_cfg_state_e startup_dev_state = e_dsl_pmi_device_cfg_state_initial;
	struct dsl_drv_pmi_if_data_s *p_if_data = IFX_NULL;

	DRV_PMI_LOCK_DEVICE_GET(p_device);
	if (!DRV_PMI_DEVICE_STATE_CHECK_EQ(p_device, e_dsl_pmi_device_cfg_state_drv_init))
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: dev cfg set - invalid cfg state" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));

		DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
		return PMI_ERR(RET_PMI_OP_STATE_DEV);
	}

	retval = pmi_glb_if_data_get(p_dev_cfg->pcie_devif_num, &p_if_data);
	if ((retval != IFX_SUCCESS) || (p_if_data == IFX_NULL))
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: dev cfg set - IF Data not found (devif = %d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_dev_cfg->pcie_devif_num));
		DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
		return retval;
	}
	DRV_PMI_PCIE_DEVIF_NUM_SET(p_device, p_dev_cfg->pcie_devif_num);
	DSL_PMI_DEV_IF_DATA_SET(p_device, p_if_data);


	if ((retval = pmi_bnd_dev_cfg_set(p_device, p_dev_cfg)) != IFX_SUCCESS)
	{
		DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
		return retval;
	}

	/*
	   - take over settings
	   - setup register access
	   - detect device
	*/

	p_device->irq_num = p_dev_cfg->n_irq;
	DRV_PMI_DEVICE_STATE_SET(p_device, e_dsl_pmi_device_cfg_state_dev_init);

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		/* The bonding setup is triggerd by slave device (while dev init):
		    - enable the bonding link on the master
		    - enable bonding slave access (BAR on the Slave)
		*/
		if ((retval = pmi_bnd_slave__icb_access_enable(p_device, p_if_data)) != IFX_SUCCESS)
		{
			PMI_USR_ERR(PMI, ("PMI[%02d]: dev config set - ICB bonding Link enable failed (ret=%d)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), retval));
			goto PMI_DEV_CFG_SET_ERROR;
		}
	}

	if ((retval = dsl_pmi_device_detect(p_device, &p_device->dev_if)) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: dev config set - HW detect failed" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		goto PMI_DEV_CFG_SET_ERROR;
	}
	DRV_PMI_DEVICE_STATE_SET(p_device, e_dsl_pmi_device_cfg_state_dev_up);
	(void)dsl_pmi_device_clock_cfg_set(p_device, PMI_DRV_APR_IDX_CTRL_USR, 1);

	/* request interface settings from the device (clarify if necessary) */
	(void)pmi_device_startup_cfg_get(p_device, &p_device->dev_if);
	/* update and set interface settings to the device (clarify if necessary) */
	(void)pmi_device_startup_cfg_set(p_device, &p_device->dev_if, 1);

	switch (p_device->irq_num)
	{
	case 0:
		DRV_PMI_DEVICE_IRQ_MODE_SET(p_device, e_pmi_irq_mode_passiv_poll);
		break;
	case 99:
#	if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
		DRV_PMI_DEVICE_IRQ_MODE_SET(p_device, e_pmi_irq_mode_active_poll);
#	else
		PMI_USR_ERR(PMI, ("PMI[%02d]: dev config set - periodic threads not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		retval = PMI_ERR(RET_PMI_NOT_BUILT_IN);
		goto PMI_DEV_CFG_SET_ERROR;
#	endif
		break;
	default:
#	if (DSL_PMI_HAVE_PCIE_MODE == 1) && (DSL_PMI_SUPPORT_IRQ == 1)
		DRV_PMI_DEVICE_IRQ_MODE_SET(p_device, e_pmi_irq_mode_interrupt);
#	else
		PMI_USR_ERR(PMI, ("PMI[%02d]: dev config set - interrupts only in PCIe mode" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		retval = PMI_ERR(RET_PMI_NOT_SUPPORTED);
		goto PMI_DEV_CFG_SET_ERROR;
#	endif
	}

	switch (p_device->dev_if.boot_mode)
	{
	case PMI_PADCTRL_REG_CHIPCFG__BTCFG_PCIE:
	case PMI_PADCTRL_REG_CHIPCFG__BTCFG_BOND:
#	if (DSL_PMI_HAVE_PCIE_MODE == 1)
		if (p_dev_cfg->autostart == 1)
			p_device->startup_mode = e_pmi_startup_warm_start;
		else
			p_device->startup_mode = e_pmi_startup_cold_start;
#	else
		PMI_USR_ERR(PMI, ("dev config set [%02d] - bootmode = 0x%X (PCIe|BND) not valid - not compiled in" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_device->dev_if.boot_mode));
		retval = PMI_ERR(RET_PMI_OP_HW_CFG);
		goto PMI_DEV_CFG_SET_ERROR;
#	endif
		break;

	case PMI_PADCTRL_REG_CHIPCFG__BTCFG_SPI:
	case PMI_PADCTRL_REG_CHIPCFG__BTCFG_FLASH:
#	if (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1)
		if (p_dev_cfg->autostart == 1)
			p_device->startup_mode = e_pmi_startup_warm_start;
		else
			p_device->startup_mode = e_pmi_startup_cold_start;
#	else
		PMI_USR_ERR(PMI, ("dev config set [%02d] - bootmode = 0x%X (SPI|FLASH) not valid - not compiled in" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_device->dev_if.boot_mode));
		retval = PMI_ERR(RET_PMI_OP_HW_CFG);
		goto PMI_DEV_CFG_SET_ERROR;
#	endif
		break;
	default:
		PMI_USR_ERR(PMI, ("dev config set [%02d] - bootmode = 0x%X invalid" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_device->dev_if.boot_mode));
		retval = PMI_ERR(RET_PMI_OP_HW_CFG);
		goto PMI_DEV_CFG_SET_ERROR;
	}

	if (p_device->startup_mode == e_pmi_startup_warm_start)
	{
		/* parse/detect the VRX618 device state (FW) */
		(void)pmi_device_state_update(p_device, &startup_dev_state);
		if ((startup_dev_state == e_dsl_pmi_device_cfg_state_dev_run) ||
		    (startup_dev_state == e_dsl_pmi_device_cfg_state_dev_op))
		{
			if (dsl_pmi_device_fw_info_read(
					p_device, DSL_PMI_G_CFG_MBOX_DESC_LOCATION) == IFX_SUCCESS)
				{startup_dev_state = e_dsl_pmi_device_cfg_state_dev_op;}
			else
				{startup_dev_state = DRV_PMI_DEVICE_STATE_GET(p_device);}
		}
	}
	else
	{
		startup_dev_state = DRV_PMI_DEVICE_STATE_GET(p_device);
	}


	switch(DRV_PMI_DEVICE_IRQ_MODE_GET(p_device))
	{
	case e_pmi_irq_mode_passiv_poll:
		pmi_device_add_to_list(&p_pmi_passiv_poll_list, p_device);
		break;

	case e_pmi_irq_mode_active_poll:
		/* use only one thread */
#		define PMI_USED_POLL_THREAD_NUM  0
		retval = pmi_periodic_thr_device_add(PMI_USED_POLL_THREAD_NUM, p_device);
		break;
#	if (DSL_PMI_HAVE_PCIE_MODE == 1) && (DSL_PMI_SUPPORT_IRQ == 1)
	case e_pmi_irq_mode_interrupt:
		retval = pmi_irq_device_add(p_device);
		break;
#	endif
	default:
		PMI_USR_ERR(PMI, ("PMI[%02d]: dev config set - invalid int mode" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		retval = PMI_ERR(RET_PMI_NOT_SUPPORTED);
		goto PMI_DEV_CFG_SET_ERROR;
	}   /* switch(DRV_PMI_DEVICE_IRQ_MODE_GET(p_device)) */

	DRV_PMI_DEVICE_STATE_SET(p_device, startup_dev_state);
	DRV_PMI_LOCK_DEVICE_RELEASE(p_device);

	/* register the ThermalZone just now,
		before that any device access is not possible */
#if (DSL_PMI_SUPPORT_THERMAL == 1)
	/* register here all the temperature devices just here, as access is granted now */
	dsl_pmi_thermal_device_init(DRV_PMI_DEVICE_NUM_GET(p_device));
#endif

	return retval;


PMI_DEV_CFG_SET_ERROR:
	(void)pmi_dev_cfg_cleanup(p_device);

	DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
	return retval;
}

#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
PMI_STATIC IFX_int_t pmi_glb_reg_rd(
	IFX_int_t pcie_if_num,
	IFX_uint_t lock_cntrl,
	IFX_uint_t apr_idx,
	IFX_uint32_t dev_addr24,
	IFX_uint32_t *p_regval)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint32_t apr_val;
	union pmi_addr_u vrx_addr, vrx_addr_apr;
	struct dsl_drv_pmi_if_data_s *p_if_data = IFX_NULL;

	if ((apr_idx < PMI_DRV_APR_REG_IDX_FIRST) || (apr_idx > PMI_DRV_APR_REG_IDX_LAST))
		{return PMI_ERR(RET_PMI_INVAL_ARGS);}

	retval = pmi_glb_if_data_get(pcie_if_num, &p_if_data);
	if ((retval != IFX_SUCCESS) || (p_if_data == IFX_NULL))
		{return retval;}

	if (lock_cntrl & 0x1)
		{DRV_PMI_LOCK_GLB_REG_GET;}

	apr_val = PMI_DEVICE_ADDR24_APR_GET(dev_addr24);
	if (apr_idx == PMI_DRV_APR_IDX_ICB)
		{apr_val |= DRV_PMI_APR_ICB_DEST;}
	if (apr_val < 3)
	{
		/* if addresses are < 0x00300000, don't use APR at all */
		apr_idx = 0;
		vrx_addr.p_addr = pmi_vrx_addr_calc(
			DRV_PMI_IF_DATA_VIRT_ADDR_U(p_if_data), dev_addr24);
	}
	else
	{
		/* set APR (always on the master device) */
		vrx_addr_apr.p_addr = pmi_vrx_addr_calc(
			DRV_PMI_IF_DATA_VIRT_ADDR_U(p_if_data),
			(VRX618_HOST_REG_DEV_ADDR24 + PMI_DRV_APR_REG_ADDR_OFF_GET(apr_idx)));

		(void)dsl_pmi_dev_raw_write32(vrx_addr_apr.p_addr, apr_val
			DSL_PMI_DBG_VAR_SEP DSL_PMI_DBG_VAR_USE(DRV_PMI_IF_DATA_VIRT_ADDR_L_GET(p_if_data)));
		vrx_addr.p_addr = pmi_vrx_apr_addr_calc(
			DRV_PMI_IF_DATA_VIRT_ADDR_U(p_if_data), apr_idx, dev_addr24);
	}
	(void)dsl_pmi_dev_raw_read32(vrx_addr.p_addr, p_regval
		DSL_PMI_DBG_VAR_SEP DSL_PMI_DBG_VAR_USE(DRV_PMI_IF_DATA_VIRT_ADDR_L_GET(p_if_data)));

	if (lock_cntrl & 0x2)
		{DRV_PMI_LOCK_GLB_REG_RELEASE;}

	(void)pmi_pcie_if_data_put(&p_if_data);

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t pmi_glb_reg_wr(
	IFX_int_t pcie_if_num,
	IFX_uint_t lock_cntrl,
	IFX_uint_t apr_idx,
	IFX_uint32_t dev_addr24,
	IFX_uint32_t regval)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint32_t apr_val;
	union pmi_addr_u vrx_addr, vrx_addr_apr;
	struct dsl_drv_pmi_if_data_s *p_if_data = IFX_NULL;

	if ((apr_idx < PMI_DRV_APR_REG_IDX_FIRST) || (apr_idx > PMI_DRV_APR_REG_IDX_LAST))
		{return PMI_ERR(RET_PMI_INVAL_ARGS);}

	retval = pmi_glb_if_data_get(pcie_if_num, &p_if_data);
	if ((retval != IFX_SUCCESS) || (p_if_data == IFX_NULL))
		{return retval;}

	if (lock_cntrl & 0x1)
		{DRV_PMI_LOCK_GLB_REG_GET;}

	apr_val = PMI_DEVICE_ADDR24_APR_GET(dev_addr24);
	if (apr_idx == PMI_DRV_APR_IDX_ICB)
		{apr_val |= DRV_PMI_APR_ICB_DEST;}
	if (apr_val < 3)
	{
		/* if addresses are < 0x00300000, don't use APR at all */
		apr_idx = 0;
		vrx_addr.p_addr = pmi_vrx_addr_calc(
			DRV_PMI_IF_DATA_VIRT_ADDR_U(p_if_data), dev_addr24);
	}
	else
	{
		/* set APR (always on the master device) */
		vrx_addr_apr.p_addr = pmi_vrx_addr_calc(
			DRV_PMI_IF_DATA_VIRT_ADDR_U(p_if_data),
			(VRX618_HOST_REG_DEV_ADDR24 + PMI_DRV_APR_REG_ADDR_OFF_GET(apr_idx)));
		(void)dsl_pmi_dev_raw_write32(vrx_addr_apr.p_addr, apr_val
			DSL_PMI_DBG_VAR_SEP DSL_PMI_DBG_VAR_USE(DRV_PMI_IF_DATA_VIRT_ADDR_L_GET(p_if_data)));
		vrx_addr.p_addr = pmi_vrx_apr_addr_calc(
			DRV_PMI_IF_DATA_VIRT_ADDR_U(p_if_data), apr_idx, dev_addr24);
	}
	(void)dsl_pmi_dev_raw_write32(vrx_addr.p_addr, regval
		DSL_PMI_DBG_VAR_SEP DSL_PMI_DBG_VAR_USE(DRV_PMI_IF_DATA_VIRT_ADDR_L_GET(p_if_data)));

	if (lock_cntrl & 0x2)
		{DRV_PMI_LOCK_GLB_REG_RELEASE;}

	(void)pmi_pcie_if_data_put(&p_if_data);

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t pmi_glb_reg_rd_mod_wr(
	IFX_int_t pcie_if_num,
	IFX_uint_t lock_cntrl,
	IFX_uint_t apr_idx,
	IFX_uint32_t dev_addr24,
	IFX_uint32_t wr_mask,
	IFX_uint32_t *p_regval)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint32_t apr_val, regval;
	union pmi_addr_u vrx_addr, vrx_addr_apr;
	struct dsl_drv_pmi_if_data_s *p_if_data = IFX_NULL;

	if ((apr_idx < PMI_DRV_APR_REG_IDX_FIRST) || (apr_idx > PMI_DRV_APR_REG_IDX_LAST))
		{return PMI_ERR(RET_PMI_INVAL_ARGS);}

	retval = pmi_glb_if_data_get(pcie_if_num, &p_if_data);
	if ((retval != IFX_SUCCESS) || (p_if_data == IFX_NULL))
		{return retval;}

	if (lock_cntrl & 0x1)
		{DRV_PMI_LOCK_GLB_REG_GET;}

	apr_val = PMI_DEVICE_ADDR24_APR_GET(dev_addr24);
	if (apr_idx == PMI_DRV_APR_IDX_ICB)
		{apr_val |= DRV_PMI_APR_ICB_DEST;}


	PMI_USR_DBG(PMI, PMI_PRN_HIGH,
		("PMI PCIe_IF[0x%2d]: Glb Reg RD/WR - dev_addr24=0x--%06X, val=0x%08X (mask=0x%08X)" PMI_CRLF,
		pcie_if_num, dev_addr24, *p_regval, wr_mask));

	if (apr_val < 3)
	{
		/* if addresses are < 0x00300000, don't use APR at all */
		apr_idx = 0;
		vrx_addr.p_addr = pmi_vrx_addr_calc(
			DRV_PMI_IF_DATA_VIRT_ADDR_U(p_if_data), dev_addr24);
	}
	else
	{
		/* set APR (always on the master device) */
		vrx_addr_apr.p_addr = pmi_vrx_addr_calc(
			DRV_PMI_IF_DATA_VIRT_ADDR_U(p_if_data),
			(VRX618_HOST_REG_DEV_ADDR24 + PMI_DRV_APR_REG_ADDR_OFF_GET(apr_idx)));
		(void)dsl_pmi_dev_raw_write32(vrx_addr_apr.p_addr, apr_val
			DSL_PMI_DBG_VAR_SEP DSL_PMI_DBG_VAR_USE(DRV_PMI_IF_DATA_VIRT_ADDR_L_GET(p_if_data)));
		vrx_addr.p_addr = pmi_vrx_apr_addr_calc(
			DRV_PMI_IF_DATA_VIRT_ADDR_U(p_if_data), apr_idx, dev_addr24);
	}

	PMI_USR_DBG(PMI, PMI_PRN_LOW,
		("PMI[xx-%02d]: Glb Reg RD/WR vrx_addr32[0x%08lX] APR[%d]=0x%X - val=0x%08X, mask=0x%08X " PMI_CRLF,
		pcie_if_num, vrx_addr.l_addr, apr_idx, apr_val, *p_regval, wr_mask));

	(void)dsl_pmi_dev_raw_read32(vrx_addr.p_addr, &regval
		DSL_PMI_DBG_VAR_SEP DSL_PMI_DBG_VAR_USE(DRV_PMI_IF_DATA_VIRT_ADDR_L_GET(p_if_data)));
	regval = (regval & ~wr_mask) | (*p_regval & wr_mask);
	(void)dsl_pmi_dev_raw_write32(vrx_addr.p_addr, regval
		DSL_PMI_DBG_VAR_SEP DSL_PMI_DBG_VAR_USE(DRV_PMI_IF_DATA_VIRT_ADDR_L_GET(p_if_data)));

	if (lock_cntrl & 0x2)
		{DRV_PMI_LOCK_GLB_REG_RELEASE;}

	*p_regval = regval;
	(void)pmi_pcie_if_data_put(&p_if_data);

	return IFX_SUCCESS;
}


PMI_STATIC IFX_int_t pmi_glb_reg_rd__msi_int_mask(
	IFX_int_t pcie_if_num,
	IFX_uint_t lock_cntrl,
	IFX_uint_t apr_idx,
	IFX_uint32_t *p_regval)
{
	IFX_uint32_t dev_addr24 = VRX618_HOST_REG_DEV_ADDR24 +
		(e_host_reg_msi_int_mask * sizeof(IFX_uint32_t));

	return pmi_glb_reg_rd(
		pcie_if_num, lock_cntrl, apr_idx, dev_addr24, p_regval);
}

PMI_STATIC IFX_int_t pmi_glb_reg_wr__msi_int_mask(
	IFX_int_t pcie_if_num,
	IFX_uint_t lock_cntrl,
	IFX_uint_t apr_idx,
	IFX_uint32_t regval)
{
	IFX_uint32_t dev_addr24 = VRX618_HOST_REG_DEV_ADDR24 +
		(e_host_reg_msi_int_mask * sizeof(IFX_uint32_t));

	return pmi_glb_reg_wr(
		pcie_if_num, lock_cntrl, apr_idx, dev_addr24, regval);
}

PMI_STATIC IFX_int_t pmi_glb_reg_rd_mod_wr__msi_int_mask(
	IFX_int_t pcie_if_num,
	IFX_uint_t lock_cntrl,
	IFX_uint_t apr_idx,
	IFX_uint32_t wr_mask,
	IFX_uint32_t *p_regval)
{
	IFX_uint32_t dev_addr24 = VRX618_HOST_REG_DEV_ADDR24 +
		(e_host_reg_msi_int_mask * sizeof(IFX_uint32_t));

	return pmi_glb_reg_rd_mod_wr(
		pcie_if_num, lock_cntrl, apr_idx, dev_addr24, wr_mask, p_regval);
}

PMI_STATIC IFX_int_t pmi_glb_reg_rd__osccfg(
	IFX_int_t pcie_if_num,
	IFX_uint_t lock_cntrl,
	IFX_uint_t apr_idx,
	IFX_uint32_t *p_regval)
{
	IFX_uint32_t dev_addr24 = VRX618_CLK_REG_DEV_ADDR24 +
		(e_clk_reg_osccfg * sizeof(IFX_uint32_t));

	return pmi_glb_reg_rd(
		pcie_if_num, lock_cntrl, apr_idx, dev_addr24, p_regval);
}

PMI_STATIC IFX_int_t pmi_glb_reg_wr__osccfg(
	IFX_int_t pcie_if_num,
	IFX_uint_t lock_cntrl,
	IFX_uint_t apr_idx,
	IFX_uint32_t regval)
{
	IFX_uint32_t dev_addr24 = VRX618_CLK_REG_DEV_ADDR24 +
		(e_clk_reg_osccfg * sizeof(IFX_uint32_t));

	return pmi_glb_reg_wr(
		pcie_if_num, lock_cntrl, apr_idx, dev_addr24, regval);
}

PMI_STATIC IFX_int_t pmi_glb_reg_rd_mod_wr__osccfg(
	IFX_int_t pcie_if_num,
	IFX_uint_t lock_cntrl,
	IFX_uint_t apr_idx,
	IFX_uint32_t wr_mask,
	IFX_uint32_t *p_regval)
{
	IFX_uint32_t dev_addr24 = VRX618_CLK_REG_DEV_ADDR24 +
		(e_clk_reg_osccfg * sizeof(IFX_uint32_t));

	return pmi_glb_reg_rd_mod_wr(
		pcie_if_num, lock_cntrl, apr_idx, dev_addr24, wr_mask, p_regval);
}

PMI_STATIC unsigned int pmi_dp_cfg_state_pmi2pciep(
		const unsigned int pmi_cfg_state)
{
#if defined(DSL_GFAST_PCIEP_CB_CFG_STATE_INIT)
	unsigned int pciep_cfg_state = DSL_GFAST_PCIEP_CB_CFG_STATE_INIT;

	switch (pmi_cfg_state)
	{
		case PMI_DP_ACC_DEV_CFG_STATE_INIT:
			pciep_cfg_state = DSL_GFAST_PCIEP_CB_CFG_STATE_INIT;
			break;
		case PMI_DP_ACC_DEV_CFG_STATE_CONST:
			pciep_cfg_state = DSL_GFAST_PCIEP_CB_CFG_STATE_CONST;
			break;
		case PMI_DP_ACC_DEV_CFG_STATE_DYNAMIC:
			pciep_cfg_state = DSL_GFAST_PCIEP_CB_CFG_STATE_DYNAMIC;
			break;
		case PMI_DP_ACC_DEV_CFG_STATE_WRITE:
			pciep_cfg_state = DSL_GFAST_PCIEP_CB_CFG_STATE_WRITE;
			break;
		case PMI_DP_ACC_DEV_CFG_STATE_DEV_START:
			pciep_cfg_state = DSL_GFAST_PCIEP_CB_CFG_STATE_DEV_START;
			break;
		case PMI_DP_ACC_DEV_CFG_STATE_DEV_RUN:
			pciep_cfg_state = DSL_GFAST_PCIEP_CB_CFG_STATE_DEV_RUN;
			break;
		case PMI_DP_ACC_DEV_CFG_STATE_FAIL:
		default:
			pciep_cfg_state = DSL_GFAST_PCIEP_CB_CFG_STATE_INIT;
			break;
	}
	return pciep_cfg_state;
#else
	/* CFG States not defined in the callback header - 1by1 mapping */
	return pmi_cfg_state;
#endif	/* #if defined(PMI_DP_ACC_DEV_CFG_STATE_INIT) */
}

PMI_STATIC unsigned int pmi_dp_cfg_state_pciep2pmi(
		const unsigned int pciep_cfg_state)
{
#if defined(DSL_GFAST_PCIEP_CB_CFG_STATE_INIT)
	unsigned int pmi_cfg_state = PMI_DP_ACC_DEV_CFG_STATE_INIT;
	switch (pciep_cfg_state)
	{
		case DSL_GFAST_PCIEP_CB_CFG_STATE_INIT:
			pmi_cfg_state = PMI_DP_ACC_DEV_CFG_STATE_INIT;
			break;
		case DSL_GFAST_PCIEP_CB_CFG_STATE_CONST:
			pmi_cfg_state = PMI_DP_ACC_DEV_CFG_STATE_CONST;
			break;
		case DSL_GFAST_PCIEP_CB_CFG_STATE_DYNAMIC:
			pmi_cfg_state = PMI_DP_ACC_DEV_CFG_STATE_DYNAMIC;
			break;
		case DSL_GFAST_PCIEP_CB_CFG_STATE_WRITE:
			pmi_cfg_state = PMI_DP_ACC_DEV_CFG_STATE_WRITE;
			break;
		case DSL_GFAST_PCIEP_CB_CFG_STATE_DEV_START:
			pmi_cfg_state = PMI_DP_ACC_DEV_CFG_STATE_DEV_START;
			break;
		case DSL_GFAST_PCIEP_CB_CFG_STATE_DEV_RUN:
			pmi_cfg_state = PMI_DP_ACC_DEV_CFG_STATE_DEV_RUN;
			break;
		case DSL_GFAST_PCIEP_CB_CFG_STATE_FAIL:
		default:
			pmi_cfg_state = PMI_DP_ACC_DEV_CFG_STATE_FAIL;
			break;
	}
	return pmi_cfg_state;
#else
	/* CFG States not defined in the callback header - 1by1 mapping */
	return pciep_cfg_state;
#endif	/* #if defined(PMI_DP_ACC_DEV_CFG_STATE_INIT) */
}

#if defined(DSL_GFAST_PCIEP_CB_HAVE_TC_MODE) && (DSL_GFAST_PCIEP_CB_HAVE_TC_MODE == 1)
PMI_STATIC unsigned int pmi_pmi2pciep_tc_mode_map(
		const unsigned int pmi_tc_mode)
{
	unsigned int pciep_tc_mode;
	switch (pmi_tc_mode)
	{
		case PMI_DP_ACC_DEV_CFG_TC_MODE_PTM:
			pciep_tc_mode = DSL_GFAST_PCIEP_CB_TC_MODE_PTM;
			break;
		case PMI_DP_ACC_DEV_CFG_TC_MODE_PTM_BND:
			pciep_tc_mode = DSL_GFAST_PCIEP_CB_TC_MODE_PTM_BND;
			break;
		case PMI_DP_ACC_DEV_CFG_TC_MODE_ATM:
			pciep_tc_mode = DSL_GFAST_PCIEP_CB_TC_MODE_ATM;
			break;
		case PMI_DP_ACC_DEV_CFG_TC_MODE_NONE:
		default:
			pciep_tc_mode = DSL_GFAST_PCIEP_CB_TC_MODE_NONE;
			break;
	}
	return pciep_tc_mode;
}

PMI_STATIC IFX_int_t pmi_pciep2pmi_tc_mode_map(
		const unsigned int pciep_tc_mode)
{
	unsigned int pmi_tc_mode;

	switch (pciep_tc_mode)
	{
		case DSL_GFAST_PCIEP_CB_TC_MODE_PTM:
			pmi_tc_mode = PMI_DP_ACC_DEV_CFG_TC_MODE_PTM;
			break;
		case DSL_GFAST_PCIEP_CB_TC_MODE_PTM_BND:
			pmi_tc_mode = PMI_DP_ACC_DEV_CFG_TC_MODE_PTM_BND;
			break;
		case DSL_GFAST_PCIEP_CB_TC_MODE_ATM:
			pmi_tc_mode = PMI_DP_ACC_DEV_CFG_TC_MODE_ATM;
			break;
		case DSL_GFAST_PCIEP_CB_TC_MODE_NONE:
		default:
			pmi_tc_mode = PMI_DP_ACC_DEV_CFG_TC_MODE_NONE;
			break;
	}
	return pmi_tc_mode;
}
#endif /* #if defined(DSL_GFAST_PCIEP_CB_HAVE_TC_MODE) && (... == 1) */

#if defined(DSL_GFAST_DP_OP_FCS_CFG_SET)
PMI_STATIC unsigned int pmi_pmi2pciep_fcs_mode_map(
		const unsigned int pmi_fcs_mode)
{
	unsigned int pciep_fcs_mode;
	switch (pmi_fcs_mode)
	{
		case PMI_DP_ACC_DEV_CFG_FCS_OFF:
			pciep_fcs_mode = DSL_GFAST_PCIEP_CB_FCS_OFF;
			break;
		case PMI_DP_ACC_DEV_CFG_FCS_ON:
			pciep_fcs_mode = DSL_GFAST_PCIEP_CB_FCS_ON;
			break;
		default:
			pciep_fcs_mode = pmi_fcs_mode;
			break;
	}
	return pciep_fcs_mode;
}

PMI_STATIC IFX_int_t pmi_pciep2pmi_fcs_mode_map(
		const unsigned int pciep_fcs_mode)
{
	unsigned int pmi_fcs_mode;

	switch (pciep_fcs_mode)
	{
		case DSL_GFAST_PCIEP_CB_FCS_OFF:
			pmi_fcs_mode = PMI_DP_ACC_DEV_CFG_FCS_OFF;
			break;
		case DSL_GFAST_PCIEP_CB_FCS_ON:
			pmi_fcs_mode = PMI_DP_ACC_DEV_CFG_FCS_ON;
			break;
		default:
			pmi_fcs_mode = pciep_fcs_mode;
			break;
	}
	return pmi_fcs_mode;
}
#endif /* #if defined(DSL_GFAST_DP_OP_FCS_CFG_SET) */
#endif /* #if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */

PMI_STATIC IFX_void_t dsl_pmi_fw_cfg_set(void)
{
	/* set the FW subdirectory name (default Linux firmware directory
		path is /lib/firmware - not supposed to be changed) */
	pmios_strncpy((IFX_char_t *)DSL_PMI_G_CFG_FW_DIR_NAME,
		FW_DEF_DIR_NAME, (DSL_PMI_FW_FILE_NAME_LEN_MAX - 1));
	DSL_PMI_G_CFG_FW_DIR_NAME[DSL_PMI_FW_FILE_NAME_LEN_MAX - 1] = '\0';

	/* set the FW file name */
	pmios_strncpy((IFX_char_t *)DSL_PMI_G_CFG_FW_FILE_NAME,
		FW_DEF_FILE_NAME, (DSL_PMI_FW_FILE_NAME_LEN_MAX - 1));
	DSL_PMI_G_CFG_FW_FILE_NAME[DSL_PMI_FW_FILE_NAME_LEN_MAX - 1] = '\0';

	return;
}

/* Create an user instance context.
*/
static IFX_int_t pmi_instance_create(
	struct dsl_pmi_user_instance_s **pp_instance,
	IFX_uint8_t dev_num)
{
	struct dsl_pmi_user_instance_s *p_instance = IFX_NULL;

	p_instance = (struct dsl_pmi_user_instance_s *)
		pmios_memalloc(sizeof(struct dsl_pmi_user_instance_s));
	if (!p_instance)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: instance create - can't mem alloc" PMI_CRLF, dev_num));
		return PMI_ERR(RET_PMI_MEM);
	}

	pmios_memset(p_instance, 0x00, sizeof(struct dsl_pmi_user_instance_s));
	if (pmios_lockinit(&p_instance->i_lock, "PMI_INST", dev_num) != IFX_SUCCESS)
	{
		pmios_memfree(p_instance);
		return PMI_ERR(RET_PMI_OS);
	}
	if (pmios_evt_init(&p_instance->mbox_evt) != IFX_SUCCESS)
	{
		pmios_lockdelete(&p_instance->i_lock);
		pmios_memfree(p_instance);
		return PMI_ERR(RET_PMI_OS);
	}
	*pp_instance = p_instance;

	return IFX_SUCCESS;
}

/*
   Delete an user instance.
*/
static IFX_int_t pmi_instance_release(
	struct dsl_pmi_user_instance_s **pp_instance)
{
	struct dsl_pmi_user_instance_s *p_instance = IFX_NULL;

	if (pp_instance == IFX_NULL)
	{
		PMI_USR_ERR(PMI, ("PMI[xx]: instance close - invalid args" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	p_instance = *pp_instance;
	if (p_instance == IFX_NULL)
	{
		PMI_USR_ERR(PMI, ("PMI[xx]: instance close - missing data" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	*pp_instance = IFX_NULL;

	PMI_USR_DBG(PMI, PMI_PRN_LOW, ("PMI[xx-%02d]: instance close (inst_use_cnt=%d)" PMI_CRLF,
		p_instance->instance, DSL_PMI_INST_USE_CNT_GET(p_instance)));

	(void)pmios_lockget(&p_instance->i_lock);
	(void)pmi_evt_disable(p_instance);
	p_instance->p_device = IFX_NULL;
	(void)pmios_evt_delete(&p_instance->mbox_evt);
	(void)pmios_lockrelease(&p_instance->i_lock);

	(void)pmios_lockdelete(&p_instance->i_lock);

	pmios_memfree(p_instance);
	return IFX_SUCCESS;
}

/* add the given instance to the device instance list.
*/
static IFX_int_t pmi_instance_add_to_dev(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_user_instance_s *p_instance)
{
	IFX_int_t i;

	DRV_PMI_LOCK_DEVICE_GET(p_device);
	if (p_device->open_cnt > DSL_PMI_MAX_OPEN)
	{
		DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
		PMI_USR_ERR(PMI, ("PMI[%02d]: instance add to dev - max open limit (%d) exceeded" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), DSL_PMI_MAX_OPEN));

		return PMI_ERR(RET_PMI_CREATE);
	}

	for (i = 0; i < DSL_PMI_MAX_OPEN; i++)
	{
		if (p_device->p_inst[i] == IFX_NULL)
		{
			p_device->p_inst[i] = p_instance;
			p_device->open_cnt++;
			p_instance->p_device = p_device;
			DRV_PMI_INST_NUM_SET(p_instance, i);
			DRV_PMI_LOCK_DEVICE_RELEASE(p_device);

			return IFX_SUCCESS;
		}
	}
	DRV_PMI_LOCK_DEVICE_RELEASE(p_device);

	PMI_USR_ERR(PMI, ("PMI[%02d]: instance add to dev - open_cnt=%d missmatch" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), p_device->open_cnt));

	return PMI_ERR(RET_PMI_INTERNAL);
}

/* remove the given instance from the device instance list.
*/
static IFX_int_t pmi_instance_remove_from_dev(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_user_instance_s *p_instance)
{
	DRV_PMI_LOCK_DEVICE_GET(p_device);
	if (DRV_PMI_INST_NUM_GET(p_instance) < DSL_PMI_MAX_OPEN)
	{
		if (p_device->p_inst[DRV_PMI_INST_NUM_GET(p_instance)] != p_instance)
		{
			/* Warning - internal, print missmatch */
			PMI_USR_ERR(PMI, ("PMI[%02d]: instance remove from dev - own=%d != traced=%d" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device),
				DRV_PMI_INST_NUM_GET(p_instance),
				(p_device->p_inst[DRV_PMI_INST_NUM_GET(p_instance)] == IFX_NULL) ?
					-1 : DRV_PMI_INST_NUM_GET(p_device->p_inst[DRV_PMI_INST_NUM_GET(p_instance)])));
		}
		p_device->p_inst[DRV_PMI_INST_NUM_GET(p_instance)] = IFX_NULL;
	}
	if (p_device->open_cnt > 0)
		{p_device->open_cnt--;}
	DRV_PMI_LOCK_DEVICE_RELEASE(p_device);

	return IFX_SUCCESS;
}

static IFX_int_t basic_data_init__glb_if_data(void)
{

#if (DSL_PMI_PLATFORM_DATA_VERSION_USED) && (DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
	IFX_int_t i;
	for (i = 0; i < DSL_PMI_MAX_SUPPORTED_PCI_IF; i++)
	{
		pmios_memset(&g_dsl_pmi_if_data[i].pcie_if_data.pcie_cb_fct_v1, 0x0,
			sizeof(struct dsl_drv_pmi_pcie_callbacks_v1_s));
		pmios_memset(&g_dsl_pmi_if_data[i].pcie_if_data.pcie_register_cb_v1, 0x0,
			sizeof(struct dsl_drv_pmi_pcie_register_cb_v1_s));
	}
#endif

#if (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1)
	/* check for SPI/FLASH specific init */
#endif
	return 0;
}

/*
	Enable all internal PMI features that are dependent on the working firmware.
	This function must be called after successful FW download.
*/
PMI_STATIC IFX_int_t pmi_fw_dependent_features_enable(
	IFX_uint32_t n_dev_mask)
{
	IFX_int_t retval = IFX_SUCCESS;

#if (DSL_PMI_SUPPORT_THERMAL == 1)
	IFX_int_t i;
	struct dsl_pmi_dev_context_s *p_device = IFX_NULL;

	for (i = 0; i < DSL_PMI_G_CFG_USED_DEVS; i++)
	{
		if (n_dev_mask != 0 && !(n_dev_mask & (0x1 << i)))
		{
			continue;
		}

		if (!p_dsl_pmi_drv_dev_context[i])
		{
			continue;
		}

		p_device = p_dsl_pmi_drv_dev_context[i];
		dsl_pmi_thermal_device_register(DRV_PMI_DEVICE_NUM_GET(p_device));
	}
#endif

	return retval;
}

/*
	Disable all internal PMI features that are dependent on the working firmware.
	This function must be called on power down, before device reset.
*/
PMI_STATIC IFX_int_t pmi_fw_dependent_features_disable(
	IFX_uint32_t n_dev_mask)
{
	IFX_int_t retval = IFX_SUCCESS;

#if (DSL_PMI_SUPPORT_THERMAL == 1)
	IFX_int_t i;
	struct dsl_pmi_dev_context_s *p_device = IFX_NULL;

	for (i = 0; i < DSL_PMI_G_CFG_USED_DEVS; i++)
	{
		if (n_dev_mask != 0 && !(n_dev_mask & (0x1 << i)))
		{
			continue;
		}

		if (!p_dsl_pmi_drv_dev_context[i])
		{
			continue;
		}

		p_device = p_dsl_pmi_drv_dev_context[i];
		dsl_pmi_thermal_device_unregister(DRV_PMI_DEVICE_NUM_GET(p_device));
	}
#endif

	return retval;
}

/* ============================================================================
   Global function definitions
   ========================================================================= */

/* Translate 32Bit PSS --> Device24 address */
IFX_uint32_t drv_pmi_addr_pss_to_dev24(
	IFX_uint32_t pss_addr32)
{
	if ((pss_addr32 & PMI_PSS_ADDR32_REGION_MASK) == 0xF0000000)
	{
		return (((pss_addr32 & PMI_PSS_ADDR32_OFF_MASK) |
			 ((pss_addr32 & PMI_PSS_ADDR32_PER_REGION_MASK) >> 4)) & PMI_DEVICE_ADDR24_PSS_MASK);
	}
	else
	{
		return (((pss_addr32 & PMI_PSS_ADDR32_OFF_MASK) |
			 ((pss_addr32 & PMI_PSS_ADDR32_REGION_MASK) >> 8)) & PMI_DEVICE_ADDR24_PSS_MASK);
	}
}

/* Translate Device24 --> 32Bit PSS address */
IFX_uint32_t drv_pmi_addr_dev24_to_pss(
	IFX_uint32_t dev_addr24)
{
	if (((dev_addr24 & PMI_DEVICE_ADDR24_PSS_REGION_MASK) >> 20) > 0xA)
	{
		return ((0xF0000000 | (dev_addr24 & PMI_DEVICE_ADDR24_PSS_OFF_MASK) |
			 ((dev_addr24 & PMI_DEVICE_ADDR24_PSS_REGION_MASK) << 4)) & PMI_PSS_ADDR32_MASK);
	}
	else
	{
		return (((dev_addr24 & PMI_DEVICE_ADDR24_PSS_OFF_MASK) |
			 ((dev_addr24 & PMI_DEVICE_ADDR24_PSS_REGION_MASK) << 8)) & PMI_PSS_ADDR32_MASK);
	}
}


IFX_uint32_t drv_pmi_addr_reg_to_pss(
	struct dsl_pmi_dev_context_s *p_device,
	enum dsl_pmi_device_reg_type_e e_reg_type,
	IFX_uint_t reg_idx)
{
	IFX_uint32_t pss_addr, dev_addr24;
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);
	struct pmi_dev_reg_info_s *p_reg_info = IFX_NULL;

	if ((e_reg_type < DSL_PMI_IOCTL_DEV_REG_TYPE_FIRST) ||
            (e_reg_type > DSL_PMI_IOCTL_DEV_REG_TYPE_LAST))
		{return PMI_PSS_ADDR_INVALID;}

	p_reg_info = &p_if_data->reg_info[e_reg_type];
	dev_addr24 = p_reg_info->reg_base_addr24 + (reg_idx * sizeof(IFX_uint32_t));
	pss_addr = drv_pmi_addr_dev24_to_pss(dev_addr24);

	return pss_addr;
}

IFX_int_t drv_pmi_cfg_lock_get(void)
{
	DRV_PMI_LOCK_GLB_CFG_GET;
	return IFX_SUCCESS;
}

IFX_int_t drv_pmi_cfg_lock_release(void)
{
	DRV_PMI_LOCK_GLB_CFG_RELEASE;
	return IFX_SUCCESS;
}

/*
   Set the driver debug levels
*/
IFX_void_t drv_pmi_dbglevel_set(
	IFX_uint32_t prn_modules)
{
	if (prn_modules & 0x0000000F)
	{
		PMI_PRN_USR_LEVEL_SET(PMI, (prn_modules & 0x0F));
	}
	if (prn_modules & 0x000000F0)
	{
		PMI_PRN_INT_LEVEL_SET(PMI, ((prn_modules >> 4) & 0x0F));
	}

	if (prn_modules & 0x00000F00)
	{
		PMI_PRN_USR_LEVEL_SET(PMI_PCIE_ACC, ((prn_modules >> 8) & 0x0F));
	}
	if (prn_modules & 0x0000F000)
	{
		PMI_PRN_INT_LEVEL_SET(PMI_PCIE_ACC, ((prn_modules >> 12) & 0x0F));
	}

	if (prn_modules & 0x000F0000)
	{
		PMI_PRN_USR_LEVEL_SET(PMI_REG, ((prn_modules >> 16) & 0x0F));
	}
	if (prn_modules & 0x00F00000)
	{
		PMI_PRN_INT_LEVEL_SET(PMI_REG, ((prn_modules >> 20) & 0x0F));
	}

	DSL_PMI_G_CFG_DBG_LEVEL =
		   PMI_PRN_USR_LEVEL_GET(PMI)
		| (PMI_PRN_INT_LEVEL_GET(PMI)) << 4
		| (PMI_PRN_USR_LEVEL_GET(PMI_PCIE_ACC)) <<  8
		| (PMI_PRN_INT_LEVEL_GET(PMI_PCIE_ACC)) << 12
		| (PMI_PRN_USR_LEVEL_GET(PMI_REG)) << 16
		| (PMI_PRN_INT_LEVEL_GET(PMI_REG)) << 20;

	return;
}


/*
   Get the driver debug levels
*/
IFX_uint32_t drv_pmi_dbglevel_get(void)
{
	DSL_PMI_G_CFG_DBG_LEVEL =
		   PMI_PRN_USR_LEVEL_GET(PMI)
		| (PMI_PRN_INT_LEVEL_GET(PMI)) << 4
		| (PMI_PRN_USR_LEVEL_GET(PMI_PCIE_ACC)) <<  8
		| (PMI_PRN_INT_LEVEL_GET(PMI_PCIE_ACC)) << 12
		| (PMI_PRN_USR_LEVEL_GET(PMI_REG)) << 16
		| (PMI_PRN_INT_LEVEL_GET(PMI_REG)) << 20;

	return DSL_PMI_G_CFG_DBG_LEVEL;
}


/*
   Initialize the driver config and setup data.
*/
IFX_int_t drv_pmi_set_startup_params(
	IFX_uint32_t debug_level)
{
	drv_pmi_dbglevel_set(debug_level);
	dsl_pmi_fw_cfg_set();
	return IFX_SUCCESS;
}

/*
   Initialize the driver config and setup data.
*/
IFX_int_t drv_pmi_basic_data_init(void)
{
	IFX_int_t i, j, retval = IFX_SUCCESS;

	g_dsl_pmi_drv_config_locked = 0;
	dsl_pmi_glb_dev_mask = 0;
	p_pmi_passiv_poll_list = IFX_NULL;

	pmios_memset(p_dsl_pmi_drv_dev_context, 0x00,
		sizeof(void*) * DSL_PMI_MAX_SUPPORTED_DEVICES);
	pmios_memset(g_dsl_pmi_if_data, 0x00,
		sizeof(struct dsl_drv_pmi_if_data_s) * DSL_PMI_MAX_SUPPORTED_PCI_IF);
	pmios_memset(p_dsl_pmi_drv_internal_inst, 0x00,
		sizeof(struct dsl_pmi_user_instance_s *) * DSL_PMI_MAX_SUPPORTED_DEVICES);
	pmios_memset(p_dsl_pmi_drv_internal_inst_therm, 0x00,
		sizeof(struct dsl_pmi_user_instance_s *) * DSL_PMI_MAX_SUPPORTED_DEVICES);

#if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
	pmios_memset(pmi_periodic_thr_data, 0x00, sizeof(struct pmi_periodic_thr_data_s) * DRV_PMI_N_PERIODIC_THREADS);
	pmios_memset(pmios_thr_ctrl_irq, 0x00, sizeof(pmios_thr_ctrl_t) * DRV_PMI_N_PERIODIC_THREADS);
	pmios_memset((void *)pmi_msg_pending, 0x00, sizeof(IFX_uint8_t) * DSL_PMI_MAX_SUPPORTED_DEVICES);
	pmios_memset((void *)pmi_evt_poll_cnt, 0x00, sizeof(IFX_uint8_t) * DSL_PMI_MAX_SUPPORTED_DEVICES);
#endif

	pmios_memset(&g_pmi_global_trans_buf, 0x00, sizeof(struct pmi_buffer_s));
	g_pmi_global_trans_buf.p_data = (IFX_uint8_t *)pmios_memalloc(PMI_GTRANS_BUF_SIZE_BYTE);
	if (!g_pmi_global_trans_buf.p_data)
		{return PMI_ERR(RET_PMI_MEM);}
	g_pmi_global_trans_buf.size_byte = PMI_GTRANS_BUF_SIZE_BYTE;
	pmios_memset(g_pmi_global_trans_buf.p_data, 0x00, PMI_GTRANS_BUF_SIZE_BYTE);
	pmios_memset(&g_pmi_control_lock, 0x00, sizeof(pmios_lock_t));
	pmios_memset(&g_pmi_reg_acc_lock, 0x00, sizeof(pmios_lock_t));
	if (pmios_lockinit(&g_pmi_control_lock, "PMI_GLB", -1) != IFX_SUCCESS)
		{return PMI_ERR(RET_PMI_OS);}
	if (pmios_lockinit(&g_pmi_reg_acc_lock, "PMI_GLB_REG", -1) != IFX_SUCCESS)
		{return PMI_ERR(RET_PMI_OS);}

	for (i = 0; i < DSL_PMI_MAX_SUPPORTED_PCI_IF; i++)
	{
		struct pmi_dev_pcie_apr_acc_ctrl_s *p_apr_acc_ctrl;

		for (j = 0; j < PMI_DEV_APR_NUM_OF_REGS; j++)
		{
			p_apr_acc_ctrl = &g_dsl_pmi_if_data[i].apr_acc_ctrl[j];
			p_apr_acc_ctrl->status = 0;
			if (pmios_lockinit(&p_apr_acc_ctrl->apr_lock, "APR_ACC", j) != IFX_SUCCESS)
				{return PMI_ERR(RET_PMI_OS);}
			DRV_PMI_PCIE_APR_ACC_STATUS_SET(&g_dsl_pmi_if_data[i], i, DRV_PMI_PCIE_APR_ACC__INIT);
		}
		(void)pmi_dev_reg_info_set(DSL_PMI_GLB_IF_DATA_GET(i));
	}

#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	if ((retval = drv_pmi_dbst_basic_init()) != IFX_SUCCESS)
		{return retval;}
#endif

	for (i = 0; i < DSL_PMI_MAX_SUPPORTED_DEVICES; i++)
		{dsl_pmi_glb_dev_mask |= (0x1 << i);}

	(void)basic_data_init__glb_if_data();

	return retval;
}

/*
   Release the driver config and setup data.
*/
IFX_int_t drv_pmi_basic_data_release(void)
{
	IFX_int_t i, j;
	(void)drv_pmi_cfg_lock_get();
	g_dsl_pmi_drv_config_locked = IFX_FALSE;
	(void)drv_pmi_cfg_lock_release();

#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	(void)drv_pmi_dbst_basic_release();
#endif

	for (i = 0; i < DSL_PMI_MAX_SUPPORTED_PCI_IF; i++)
	{
		struct pmi_dev_pcie_apr_acc_ctrl_s *p_apr_acc_ctrl;

		for (j = 0; j < PMI_DEV_APR_NUM_OF_REGS; j++)
		{
			p_apr_acc_ctrl = &g_dsl_pmi_if_data[i].apr_acc_ctrl[j];
			(void)pmios_lockdelete(&p_apr_acc_ctrl->apr_lock);
			p_apr_acc_ctrl->status = 0;
		}
	}

	(void)pmios_lockdelete(&g_pmi_control_lock);
	(void)pmios_lockdelete(&g_pmi_reg_acc_lock);

	if (g_pmi_global_trans_buf.p_data)
	{
		pmios_memfree(g_pmi_global_trans_buf.p_data);
	}

	return IFX_SUCCESS;
}

/*
   Reserve the global transfere buffer.
*/
IFX_int_t drv_pmi_gtrans_buffer_lock(
	IFX_uint8_t **pp_buf,
	IFX_uint_t *p_size_byte)
{
	(void)drv_pmi_cfg_lock_get();

	g_pmi_global_trans_buf.use_count++;
	*pp_buf = g_pmi_global_trans_buf.p_data;
	*p_size_byte = g_pmi_global_trans_buf.size_byte;

	return IFX_SUCCESS;
}

/*
   Release the global transfere buffer.
*/
IFX_int_t drv_pmi_gtrans_buffer_release(
	IFX_uint8_t **pp_buf)
{
	*pp_buf = IFX_NULL;
	g_pmi_global_trans_buf.use_count--;

	(void)drv_pmi_cfg_lock_release();

	return IFX_SUCCESS;
}

/*
   Delete and free the device control structure.
*/
IFX_int_t drv_pmi_device_delete(
	IFX_uint8_t dev_num)
{
	struct dsl_pmi_dev_context_s *p_device = IFX_NULL;

	(void)drv_pmi_cfg_lock_get();
	p_device = p_dsl_pmi_drv_dev_context[dev_num];
	p_dsl_pmi_drv_dev_context[dev_num] = IFX_NULL;
	(void)drv_pmi_cfg_lock_release();

	if (p_device)
	{
		if (DRV_PMI_DEVICE_STATE_CHECK_EG(p_device, e_dsl_pmi_device_cfg_state_dev_init))
		{
			(void)pmi_phys2virt_unmap(p_device);
		}
		(void)pmi_pcie_if_data_put(&DSL_PMI_DEV_IF_DATA_GET(p_device));

		(void)pmios_evt_delete(&p_device->msg_recv_evt);
#		if (DSL_PMI_SUPPORT_TFW == 1)
		(void)pmios_lockdelete(&p_device->tfw_lock);
#		endif
#		if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
		(void)pmios_lockdelete(&p_device->dbst_lock);
#		endif
		(void)pmios_lockdelete(&p_device->dev_if.if_lock);
		(void)pmios_lockdelete(&p_device->dev_lock);

		pmios_memfree(p_device);
	}

	return IFX_SUCCESS;
}

/* Delete an user instance.
*/
IFX_int_t drv_pmi_instance_close(
	struct dsl_pmi_user_instance_s **pp_instance)
{
	if (pp_instance == IFX_NULL)
		{return PMI_ERR(RET_PMI_INTERNAL);}
	if (*pp_instance == IFX_NULL)
		{return PMI_ERR(RET_PMI_INTERNAL);}

	if ((*pp_instance)->p_device)
		{(void)pmi_instance_remove_from_dev(
			(*pp_instance)->p_device, *pp_instance);}

	return pmi_instance_release(pp_instance);
}

/*
   Create an user instance context.
*/
IFX_int_t drv_pmi_instance_open(
	struct dsl_pmi_user_instance_s **pp_instance,
	IFX_uint8_t dev_num)
{
	IFX_int_t retval = IFX_ERROR;
	struct dsl_pmi_dev_context_s *p_device = IFX_NULL;
	struct dsl_pmi_user_instance_s *p_instance = IFX_NULL;

	if ((retval = pmi_device_create(&p_device, dev_num)) != IFX_SUCCESS)
	{
		retval = PMI_ERR(RET_PMI_OP_OPEN);
		goto PMI_INSTANCE_OPEN_ERROR;
	}

	DRV_PMI_LOCK_DEVICE_GET(p_device);
	if (p_device->open_cnt > DSL_PMI_MAX_OPEN)
	{
		DRV_PMI_LOCK_DEVICE_RELEASE(p_device);

		PMI_USR_ERR(PMI, ("PMI[%02d]: instance open - max open limit (%d) exceeded" PMI_CRLF,
			dev_num, DSL_PMI_MAX_OPEN));
		return PMI_ERR(RET_PMI_CREATE);
	}
	DRV_PMI_LOCK_DEVICE_RELEASE(p_device);

	retval = pmi_instance_create(&p_instance, dev_num);
	if ((retval != IFX_SUCCESS) || (p_instance == IFX_NULL))
		{goto PMI_INSTANCE_OPEN_ERROR;}

	if ((retval = pmi_instance_add_to_dev(p_device, p_instance)) != IFX_SUCCESS)
		{goto PMI_INSTANCE_OPEN_ERROR;}

	*pp_instance = p_instance;

	return IFX_SUCCESS;

PMI_INSTANCE_OPEN_ERROR:
	if (p_instance)
		{(void)pmi_instance_release(&p_instance);}

	PMI_USR_ERR(PMI, ("PMI[%02d]: instance open - failed" PMI_CRLF, dev_num));

	return retval;
}

/*
   Check the given command aginst the current driver state.
*/
IFX_int_t drv_pmi_fio_driver_state_check(
	struct dsl_pmi_user_instance_s *p_instance,
	unsigned int cmd,
	union dsl_pmi_ioctl_args_u *p_fio_args)
{
	IFX_uint_t type = _IOC_TYPE_PMI(cmd);

	if (!p_instance)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}
	else if (!p_instance->p_device)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}

	switch(type)
	{
	case DSL_PMI_IOC_TYPE_DRV:
		/* each command allowed */
		break;
	case DSL_PMI_IOC_TYPE_DEV:
		DRV_PMI_DEVICE_STATE_CHECK_EXIT_LE(p_instance->p_device, e_dsl_pmi_device_cfg_state_drv_init);
		break;
	case DSL_PMI_IOC_TYPE_OP:
		DRV_PMI_DEVICE_STATE_CHECK_EXIT_NE(p_instance->p_device, e_dsl_pmi_device_cfg_state_dev_op);
		break;
#	if (DSL_PMI_SUPPORT_DP_ACCESS == 1)
	case DSL_PMI_IOC_TYPE_DP:
		DRV_PMI_DEVICE_STATE_CHECK_EXIT_NE(p_instance->p_device, e_dsl_pmi_device_cfg_state_dev_op);
		break;
#	endif
#	if (DSL_PMI_SUPPORT_DRR_ACCESS == 1)
	case DSL_PMI_IOC_TYPE_DRR:
		DRV_PMI_DEVICE_STATE_CHECK_EXIT_NE(p_instance->p_device, e_dsl_pmi_device_cfg_state_dev_op);
		break;
#	endif
	case DSL_PMI_IOC_TYPE_TFW:
		DRV_PMI_DEVICE_STATE_CHECK_EXIT_NE(p_instance->p_device, e_dsl_pmi_device_cfg_state_dev_op);
		break;
	default:
		return PMI_ERR(RET_PMI_IOCTL_INVAL_TYPE);
	}

	return IFX_SUCCESS;
}

#if (DSL_PMI_HAVE_SPI_MODE == 1) && (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1)
#	if (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BIT_ACC)
	extern IFX_int_t dsl_pmi_ftdi_if_ctx_get(
		IFX_int_t ftdi_if_num, struct ftdi_if_s **pp_ftdi_if);
#	elif (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BYTE_ACC)
	extern IFX_int_t dsl_pmi_ftdi_spi_if_ctx_get(
		IFX_int_t ftdi_if_num, struct dsl_spi_access_s **pp_spi_access_if);
#	endif
#endif

/*
   Set the PCIe interface Data for the given PCIe interface
   (for testing and bringup)
*/
/* ToDo - should be PCIe independant */
IFX_int_t drv_pmi_pcie_if_data_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_pcie_if_data_set_s *p_args)
{
	struct dsl_drv_pmi_if_data_s *p_if_data = IFX_NULL;
	union pmi_addr_u u_virt = {0}, u_phy = {0};

	if (!DSL_PMI_GLB_IF_NUM_ISVALID(p_args->pcie_devif_num))
		{return PMI_ERR(RET_PMI_INVAL_ARGS);}

	if (p_args->p_phy_addr)
		{u_phy.p_addr = p_args->p_phy_addr;}
	else
		{u_phy.low32 = p_args->phy_addr;}

	if (p_args->p_virt_addr)
		{u_virt.p_addr = p_args->p_virt_addr;}
	else
		{u_virt.low32 = p_args->virt_addr;}

#if (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1)

	if ((u_phy.low32 & 0x3) || (p_args->phy_mem_size__byte == 0))
		{return PMI_ERR(RET_PMI_INVAL_ARGS);}
	if (u_virt.low32 & 0x3)
		{return PMI_ERR(RET_PMI_INVAL_ARGS);}
#else
	/* PCIe Mode based checks - addr = 0 not allowed */
	if ((u_phy.low32 == 0) || (u_phy.low32 & 0x3) ||
	    (p_args->phy_mem_size__byte == 0))
		{return PMI_ERR(RET_PMI_INVAL_ARGS);}
	/* ToDo - virt_addr == 0 --> do ioremap within the driver
	   currently not supported */
	if ((u_virt.low32 == 0) || (u_virt.low32 & 0x3))
		{return PMI_ERR(RET_PMI_INVAL_ARGS);}
#endif

	(void)drv_pmi_cfg_lock_get();
	p_if_data = DSL_PMI_GLB_IF_DATA_GET(p_args->pcie_devif_num);

	if ((p_if_data == IFX_NULL) ||
		((p_if_data != IFX_NULL) && (DSL_PMI_IF_DATA_INUSE(p_if_data))))
	{
		(void)drv_pmi_cfg_lock_release();
		if (p_if_data == IFX_NULL)
			{return PMI_ERR(RET_PMI_INTERNAL);}
		else
			{return PMI_ERR(RET_PMI_BUSY);}
	}

#if (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1)
#	if (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1)
	/* The FTDI interface musst be already set from outside
	   Take over the FTDI Device context */
	{
#		if (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BIT_ACC)
		IFX_int_t retval = IFX_SUCCESS;
		struct ftdi_if_s *p_ftdi_if = IFX_NULL;

		if ((retval = dsl_pmi_ftdi_if_ctx_get(
				p_args->pcie_devif_num, &p_ftdi_if)) != IFX_SUCCESS)
		{
			(void)drv_pmi_cfg_lock_release();
			return retval;
		}
		p_if_data->spi_if_data.p_ftdi_if = p_ftdi_if;
#		elif (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BYTE_ACC)
		IFX_int_t retval = IFX_SUCCESS;
		struct dsl_spi_access_s *p_spi_access_if = IFX_NULL;

		if ((retval = dsl_pmi_ftdi_spi_if_ctx_get(
				p_args->pcie_devif_num, &p_spi_access_if)) != IFX_SUCCESS)
		{
			(void)drv_pmi_cfg_lock_release();
			return retval;
		}
		p_if_data->spi_if_data.p_spi_access_if = p_spi_access_if;
#		else
		(void)drv_pmi_cfg_lock_release();
		return PMI_ERR(RET_PMI_NOT_BUILTIN);
#		endif
	}
#	elif (DSL_PMI_SUPPORT_SPI_ACCESS_DIRECT == 1)
	/* The SPI Peripheral Device must be registered and found
	   Take over the SPI Device context */
	{
		IFX_int_t retval = IFX_SUCCESS;
		struct drv_pmi_spi_dev_s *p_pmi_spi_dev = IFX_NULL;

		if ((retval = dsl_pmi_spi_if_ctx_get(
				p_args->pcie_devif_num, &p_pmi_spi_dev)) != IFX_SUCCESS)
		{
			(void)drv_pmi_cfg_lock_release();
			return retval;
		}
		p_if_data->spi_if_data.p_pmi_spi_dev = p_pmi_spi_dev;
	}
#	endif
#endif

	DSL_PMI_IF_DATA_USE_CNT_SET(p_if_data, 0);
	DSL_PMI_IF_DATA_CTRL_SET(p_if_data, DRV_PMI_PCIE_IF_DATA_CNTRL__VALID);
	DSL_PMI_IF_DATA_STATE_SET(p_if_data, e_dsl_pmi_if_init);

	DRV_PMI_IF_DATA_PHY_ADDR_P_SET(p_if_data, u_phy.p_addr);
	DRV_PMI_IF_DATA_VIRT_ADDR_P_SET(p_if_data, u_virt.p_addr);
	DRV_PMI_IF_DATA_MEM_SIZE_SET(p_if_data, p_args->phy_mem_size__byte);

#if (DSL_PMI_HAVE_PCIE_MODE == 1)
	p_if_data->pcie_if_data.irq = p_args->irq;
	p_if_data->pcie_if_data.pci_vendor_id = p_args->pci_vendor_id;
	p_if_data->pcie_if_data.pci_device_id = p_args->pci_device_id;
#endif	/* #if (DSL_PMI_HAVE_PCIE_MODE == 1) */

	(void)drv_pmi_cfg_lock_release();

	return IFX_SUCCESS;
}

/*
   Returns the PCIe interface Data
*/
IFX_int_t drv_pmi_pcie_if_data_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_pcie_if_data_get_s *p_args)
{
	struct dsl_drv_pmi_if_data_s *p_if_data = IFX_NULL;

	if (!DSL_PMI_GLB_IF_NUM_ISVALID(p_args->pcie_devif_num))
		{return PMI_ERR(RET_PMI_INVAL_ARGS);}

	(void)drv_pmi_cfg_lock_get();
	p_if_data = DSL_PMI_GLB_IF_DATA_GET(p_args->pcie_devif_num);

	if (p_if_data)
	{
		p_args->ctrl_flags = DSL_PMI_IF_DATA_CTRL_GET(p_if_data);
		p_args->use_count = DSL_PMI_IF_DATA_USE_CNT_GET(p_if_data);

		p_args->phy_addr = DRV_PMI_IF_DATA_PHY_ADDR_LOW_GET(p_if_data);
		p_args->p_phy_addr = DRV_PMI_IF_DATA_PHY_ADDR_P_GET(p_if_data);
		p_args->phy_mem_size__byte = DRV_PMI_IF_DATA_MEM_SIZE_GET(p_if_data);
		p_args->virt_addr = DRV_PMI_IF_DATA_VIRT_ADDR_LOW_GET(p_if_data);
		p_args->p_virt_addr = DRV_PMI_IF_DATA_VIRT_ADDR_P_GET(p_if_data);

#if (DSL_PMI_HAVE_PCIE_MODE == 1)
		p_args->irq = p_if_data->pcie_if_data.irq;
		p_args->pci_vendor_id = p_if_data->pcie_if_data.pci_vendor_id;
		p_args->pci_device_id = p_if_data->pcie_if_data.pci_device_id;
#endif	/* #if (DSL_PMI_HAVE_PCIE_MODE == 1) */
	}

	(void)drv_pmi_cfg_lock_release();

	return IFX_SUCCESS;

}

/*
   Set the driver configuration
   - number of used devices
   - mark the config as "locked"
*/
IFX_int_t drv_pmi_driver_config_set(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint8_t n_used_devs)
{
	IFX_int_t retval = IFX_SUCCESS;

	if (n_used_devs > DSL_PMI_MAX_SUPPORTED_DEVICES)
	{
		PMI_USR_ERR(PMI, ("PMI[xx]: drv cfg set - max. device number exceeded" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	(void)drv_pmi_cfg_lock_get();

	if (g_dsl_pmi_drv_config_locked == IFX_TRUE)
	{
		PMI_USR_ERR(PMI, ("PMI[xx]: drv cfg set - already set" PMI_CRLF));
		(void)drv_pmi_cfg_lock_release();
		return PMI_ERR(RET_PMI_CFG_STATE);
	}

	retval = dsl_pmi_register_devices(n_used_devs);
	if (retval != IFX_SUCCESS)
	{
		(void)drv_pmi_cfg_lock_release();
		return retval;
	}
	DSL_PMI_G_CFG_USED_DEVS = n_used_devs;
	g_dsl_pmi_drv_config_locked = IFX_TRUE;
	DRV_PMI_DEVICE_STATE_SET(p_device, e_dsl_pmi_device_cfg_state_drv_init);

	(void)drv_pmi_cfg_lock_release();

	return IFX_SUCCESS;
}

/*
   Returs the current driver configuration
   - number of used devices
*/
IFX_void_t drv_pmi_driver_config_get(
	struct dsl_pmi_ioctl_drv_config_get_s *p_drv_cfg)
{
	(void)drv_pmi_cfg_lock_get();

	p_drv_cfg->features = g_dsl_pmi_drv_feature;
	p_drv_cfg->locked = (g_dsl_pmi_drv_config_locked) ? 1 : 0;
	p_drv_cfg->n_max_devices = DSL_PMI_MAX_SUPPORTED_DEVICES;
	p_drv_cfg->n_default_devices = DSL_PMI_USED_DEVICES_DEFAULT;
	p_drv_cfg->n_used_devices = DSL_PMI_G_CFG_USED_DEVS;

	(void)drv_pmi_cfg_lock_release();

	return;
}

/*
   Returns the device status
*/
IFX_int_t drv_pmi_dev_status_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_status_s *p_args)
{
	pmios_memset(p_args, 0x0, sizeof(struct dsl_pmi_ioctl_dev_status_s));
	p_args->dev_num = (unsigned int)DRV_PMI_DEVICE_NUM_GET(p_device);
	p_args->devstate = DRV_PMI_DEVICE_STATE_GET(p_device);
	p_args->ifstate = DRV_PMI_DEV_IF_STATE_GET(&p_device->dev_if);
	p_args->pd_cntrl = DRV_PMI_PD_CNTRL_STATE_GET(p_device);

	p_args->chip_id = (unsigned int)p_device->dev_if.chip_id_reg;
	p_args->bootmode = (unsigned int)p_device->dev_if.boot_mode;

	p_args->d2h_mbox_addr = (unsigned int)p_device->dev_if.fw_info.d2h_mb_addr_pss;
	p_args->d2h_mbox_size = (unsigned int)p_device->dev_if.fw_info.d2h_mb_size;
	p_args->h2d_mbox_addr = (unsigned int)p_device->dev_if.fw_info.h2d_mb_addr_pss;
	p_args->h2d_mbox_size = (unsigned int)p_device->dev_if.fw_info.h2d_mb_size;

	return IFX_SUCCESS;
}

/* Get the PSS status
*/
IFX_int_t drv_pmi_pss_status_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_pss_status_s *p_args)
{
	IFX_int_t retval;
	IFX_uint_t runstate=0;

	/*
	   Get the run state of both PSS
	*/
	DRV_PMI_LOCK_DEVICE_ACCESS_GET(p_device);

	if (DRV_PMI_DEV_IF_STATE_GET(&p_device->dev_if) != e_dsl_pmi_if_up)
		{retval = PMI_ERR(RET_PMI_OP_NO_HW);}
	else
		{retval = dsl_pmi_device_run_state_get(p_device, &runstate);}
	DRV_PMI_LOCK_DEVICE_ACCESS_RELEASE(p_device);
	if (retval != IFX_SUCCESS)
	{
		p_args->pss0_info.e_pss_state = e_dsl_pmi_pss_state_unknown;
		p_args->pss1_info.e_pss_state = e_dsl_pmi_pss_state_unknown;
		return retval;
	}
	p_args->pss0_info.e_pss_state = (runstate & DSL_PMI_PSS_STATE_PSS0) ?
		e_dsl_pmi_pss_state_run : e_dsl_pmi_pss_state_halt;
	p_args->pss1_info.e_pss_state = (runstate & DSL_PMI_PSS_STATE_PSS1) ?
		e_dsl_pmi_pss_state_run : e_dsl_pmi_pss_state_halt;

	/* Additional Infos ? */

	return IFX_SUCCESS;
}

/* Returns the device instance status
*/
IFX_int_t drv_pmi_dev_inst_status_get(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_inst_status_s *p_args,
	IFX_boolean_t b_cpy_local)
{
	IFX_uint_t i, inst_cnt = 0;
	struct dsl_pmi_user_instance_s *p_inst;
	struct dsl_pmi_ioctl_inst_data_s inst_data;

	p_args->dev_num = DRV_PMI_DEVICE_NUM_GET(p_device);
	p_args->own_inst = DRV_PMI_INST_NUM_GET(p_instance);
	p_args->n_open = p_device->open_cnt;

	DRV_PMI_LOCK_DEVICE_GET(p_device);
	for (i = 0; i < DSL_PMI_MAX_OPEN; i++)
	{
		if (p_device->p_inst[i])
		{
			if (inst_cnt < p_args->n_inst_data)
			{
				pmios_memset(&inst_data, 0,
					sizeof(struct dsl_pmi_ioctl_inst_data_s));
				p_inst = p_device->p_inst[i];
				inst_data.inst_num = DRV_PMI_INST_NUM_GET(p_inst);
				inst_data.ioctl_last = DSL_PMI_INST_IOCTL_LAST_GET(p_inst);
				inst_data.use_cnt = DSL_PMI_INST_USE_CNT_GET(p_inst);
				inst_data.task_pid = DSL_PMI_INST_TASK_PID_GET(p_inst);
				inst_data.task_vid = DSL_PMI_INST_TASK_VID_GET(p_inst);
				DSL_PMI_INST_TASK_NAME_GET(p_inst, inst_data.task_name);

				(void)pmios_memcpy(
					(char *)inst_data.inst_cmd_buf,
					&p_inst->cmd_data.cmd,
					sizeof(inst_data.inst_cmd_buf));
				(void)pmios_memcpy(
					(char *)inst_data.inst_ack_buf,
					&p_inst->cmd_data.ack,
					sizeof(inst_data.inst_ack_buf));
				if (p_inst->p_evt_data != IFX_NULL)
				{
					inst_data.inst_evt_data.inst_num =
						DRV_PMI_INST_NUM_GET(p_inst);
					inst_data.inst_evt_data.n_evt_buffers =
						p_inst->p_evt_data->n_evt_buffers;
					inst_data.inst_evt_data.evt_ctrl =
						p_inst->p_evt_data->evt_cntrl;
					inst_data.inst_evt_data.fifo_count =
						pmios_vfifo_get_count(&p_inst->p_evt_data->vfifo);
				}

				if (b_cpy_local == IFX_TRUE)
				{
					(void)pmios_memcpy(
						(char *)&p_args->p_inst_data[inst_cnt],
						&inst_data,
						sizeof(struct dsl_pmi_ioctl_inst_data_s));
				}
				else
				{
					(void)pmios_cpy_to_user(
						(char *)&p_args->p_inst_data[inst_cnt],
						&inst_data,
						sizeof(struct dsl_pmi_ioctl_inst_data_s));
				}
			}
			inst_cnt++;
		}
	}
	DRV_PMI_LOCK_DEVICE_RELEASE(p_device);

	return IFX_SUCCESS;
}

/*
   Set the device configuration (PCIe Mode)
*/
IFX_int_t drv_pmi_dev_config_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_config_s *p_args)
{
	return pmi_dev_cfg_set__internal(p_device, p_args);
}

/*
   Returns the device configuration (PCIe Mode)
*/
IFX_int_t drv_pmi_dev_config_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_config_s *p_args)
{
	DRV_PMI_LOCK_DEVICE_GET(p_device);
	if (DRV_PMI_DEVICE_STATE_CHECK_EG(p_device, e_dsl_pmi_device_cfg_state_dev_init))
	{
		p_args->base_addr = DRV_PMI_DEV_PHY_ADDR_LOW_GET(p_device);
		p_args->n_irq = p_device->irq_num;
		p_args->pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);
		p_args->bnd_info = (unsigned int)(DRV_PMI_BND_TYPE_GET(p_device)) |
			((DRV_PMI_BND_RDEV_NUM_GET(p_device) << 16) & DSL_PMI_IOCTL_DEV_CONFIG_BND_PARTNER);
	}
	else
	{
		p_args->base_addr = 0xFFFFFFFF;
		p_args->n_irq = 0xFFFFFFFF;
		p_args->pcie_devif_num = 0xFFFFFFFF;
		p_args->bnd_info = 0;
	}
	DRV_PMI_LOCK_DEVICE_RELEASE(p_device);

	return IFX_SUCCESS;
}

IFX_int_t drv_pmi_dev_config_state_set(
	struct dsl_pmi_dev_context_s *p_device,
	enum dsl_pmi_device_cfg_state_e e_new_cfg_state)
{
	IFX_int_t retval;
	IFX_int_t apr_idx = DRV_PMI_BND_TYPE_ISSLAVE(p_device) ?
				PMI_DRV_APR_IDX_MBOX_SLAVE : PMI_DRV_APR_IDX_MBOX_MASTER;

	switch(e_new_cfg_state)
	{
	case e_dsl_pmi_device_cfg_state_initial:
	case e_dsl_pmi_device_cfg_state_dev_ooo:
	case e_dsl_pmi_device_cfg_state_drv_init:
	case e_dsl_pmi_device_cfg_state_dev_init:
	case e_dsl_pmi_device_cfg_state_dev_up:
		if (DRV_PMI_DEVICE_STATE_CHECK_GR(
			p_device, e_dsl_pmi_device_cfg_state_dev_up))
		{
			/* release mbox APR lock */
			(void)dsl_pmi_device_mbox_addr_release(p_device);
		}
		break;
	case e_dsl_pmi_device_cfg_state_dev_run:
	case e_dsl_pmi_device_cfg_state_dev_op:
		if (DRV_PMI_DEVICE_STATE_CHECK_LE(
			p_device, e_dsl_pmi_device_cfg_state_dev_run))
		{
			/* setup and lock APR for mbox */
			if ((retval = dsl_pmi_device_mbox_addr_set(
					p_device, apr_idx)) != IFX_SUCCESS)
				{return retval;}
		}
		break;
	case e_dsl_pmi_device_cfg_state_dev_reset:
		/* check APR setup --> release APR lock */
		(void)dsl_pmi_device_mbox_addr_release(p_device);
		break;
	default:
		return IFX_ERROR;
	}
	p_device->dev_state = e_new_cfg_state;

	return IFX_SUCCESS;
}

IFX_int_t drv_pmi_dev_control_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_control_s *p_args)
{
	IFX_uint32_t cfg = p_args->mtrace & ~(PMI_MTRACE_CNTRL_OFF);

	if (p_args->mtrace != ((unsigned int)-1))
	{
		if (p_args->mtrace & PMI_MTRACE_CNTRL_OFF)
		{
			/* switch OFF first, then update config */
			p_device->mtrace |= PMI_MTRACE_CNTRL_OFF;
			if (cfg)
			{
				p_device->mtrace = (p_device->mtrace & PMI_MTRACE_CNTRL_OFF) | cfg;
			}
		}
		else
		{
			/* update config first, then switch ON */
			if (cfg)
				p_device->mtrace = (p_device->mtrace & PMI_MTRACE_CNTRL_OFF) | cfg;
			p_device->mtrace &= ~(PMI_MTRACE_CNTRL_OFF);
		}
	}

	return IFX_SUCCESS;
}

IFX_int_t drv_pmi_dev_control_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_control_s *p_args)
{
	p_args->mtrace = p_device->mtrace;
	return IFX_SUCCESS;
}

IFX_int_t drv_pmi_dev_warmstart(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_warmstart_s *p_args)
{
	enum dsl_pmi_device_cfg_state_e startup_dev_state = e_dsl_pmi_device_cfg_state_initial;

	DRV_PMI_LOCK_DEVICE_ACCESS_GET(p_device);

	if (DRV_PMI_DEVICE_STATE_CHECK_EL(p_device, e_dsl_pmi_device_cfg_state_dev_op))
	{
		/* parse/detect the VRX618 device state (FW) */
		(void)pmi_device_state_update(p_device, &startup_dev_state);
		if ((startup_dev_state == e_dsl_pmi_device_cfg_state_dev_run) ||
		    (startup_dev_state == e_dsl_pmi_device_cfg_state_dev_op))
		{
			if (dsl_pmi_device_fw_info_read(
					p_device, DSL_PMI_G_CFG_MBOX_DESC_LOCATION) == IFX_SUCCESS)
				{startup_dev_state = e_dsl_pmi_device_cfg_state_dev_op;}
			else
				{startup_dev_state = DRV_PMI_DEVICE_STATE_GET(p_device);}
		}
		DRV_PMI_DEVICE_STATE_SET(p_device, startup_dev_state);
	}
	else
	{
		startup_dev_state = DRV_PMI_DEVICE_STATE_GET(p_device);
	}
	DRV_PMI_LOCK_DEVICE_ACCESS_RELEASE(p_device);

	p_args->devstate = startup_dev_state;

	return (startup_dev_state == e_dsl_pmi_device_cfg_state_dev_op) ? IFX_SUCCESS : PMI_ERR(RET_PMI_OP_FAILED);
}

/* calculate the register settings out from the given delay
   and setup the values
*/
IFX_int_t drv_pmi_icb_del_ps_calc_set(
	IFX_int_t b_rx_sel,
	IFX_int_t icb_del_ps)
{
	IFX_uint_t del_cfg[3];

	icb_del_ps = (icb_del_ps > FIO_DSL_PMI_ICB_CNTRL_DELAY_PS_MAX) ?
		FIO_DSL_PMI_ICB_CNTRL_DELAY_PS_MAX :
			((icb_del_ps / FIO_DSL_PMI_ICB_CNTRL_DELAY_PS_STEP) *
			 FIO_DSL_PMI_ICB_CNTRL_DELAY_PS_STEP);

	(void)pmi_icb_delay2reg_calc_ps(
		icb_del_ps, &del_cfg[0], &del_cfg[1], &del_cfg[2]);

	if (b_rx_sel == 1)
	{
		DSL_PMI_G_CFG_ICB_RX_DELAY = icb_del_ps;
		DSL_PMI_G_CFG_ICB_RX_KVAL = del_cfg[0];
		DSL_PMI_G_CFG_ICB_RX_MREQ = del_cfg[1];
		DSL_PMI_G_CFG_ICB_RX_MBLK = del_cfg[2];
		/* DSL_PMI_G_CFG_ICB_RX_DELLEN */
	}
	else
	{
		DSL_PMI_G_CFG_ICB_TX_DELAY = icb_del_ps;
		DSL_PMI_G_CFG_ICB_TX_KVAL = del_cfg[0];
		DSL_PMI_G_CFG_ICB_TX_MREQ = del_cfg[1];
		DSL_PMI_G_CFG_ICB_TX_MBLK = del_cfg[2];
		/* DSL_PMI_G_CFG_ICB_TX_DELLEN */
	}

	return IFX_SUCCESS;
}


/* calculate the delay [ps] out from the register settings
   and setup the values
*/
IFX_int_t drv_pmi_icb_del_reg_calc_set(
	IFX_int_t b_rx_sel,
	IFX_uint_t k_val,
	IFX_uint_t m_val,
	IFX_uint_t blank)
{
	IFX_uint_t icb_del_ps;

	(void)pmi_icb_reg2delay_calc_ps(k_val, m_val, &icb_del_ps);

	if (b_rx_sel == 1)
	{
		DSL_PMI_G_CFG_ICB_RX_DELAY = icb_del_ps;
		DSL_PMI_G_CFG_ICB_RX_KVAL = k_val;
		DSL_PMI_G_CFG_ICB_RX_MREQ = m_val;
		DSL_PMI_G_CFG_ICB_RX_MBLK = blank;
		/* DSL_PMI_G_CFG_ICB_RX_DELLEN */
	}
	else
	{
		DSL_PMI_G_CFG_ICB_TX_DELAY = icb_del_ps;
		DSL_PMI_G_CFG_ICB_TX_KVAL = k_val;
		DSL_PMI_G_CFG_ICB_TX_MREQ = m_val;
		DSL_PMI_G_CFG_ICB_TX_MBLK = blank;
		/* DSL_PMI_G_CFG_ICB_TX_DELLEN */
	}

	return IFX_SUCCESS;
}

/* Collect all flags for normal operation */
#define FIO_DSL_PMI_ICB_CNTRL_OP_MASK \
	(  FIO_DSL_PMI_ICB_CNTRL_TX_DEL_CFG_WR_SKIP \
	 | FIO_DSL_PMI_ICB_CNTRL_RX_DEL_CFG_WR_SKIP \
	 | FIO_DSL_PMI_ICB_CNTRL_CLK_ENABLE_SKIP \
	 | FIO_DSL_PMI_ICB_CNTRL_FCSI_RST_SKIP \
	 | FIO_DSL_PMI_ICB_CNTRL_SLAVE_RST_SKIP \
	 | FIO_DSL_PMI_ICB_CNTRL_FORCE_ICB_LINK_UP \
	 | FIO_DSL_PMI_ICB_CNTRL_CLK_INT_TERM)

/* Setup the Inter Chip Bus (ICB) configuration
   - calculate the register settings out from the given delays
*/
IFX_int_t drv_pmi_glb_config_icb_set(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_ioctl_icb_config_s *p_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = IFX_NULL;

	/* takeover user given values */
	DSL_PMI_G_CFG_ICB_CNTRL = p_args->icb_cntrl & FIO_DSL_PMI_ICB_CNTRL_OP_MASK;
	DSL_PMI_G_CFG_ICB_LINK_UP_TO = p_args->icb_linkup_tout_ms;

	(void)drv_pmi_icb_del_ps_calc_set(0, p_args->icb_tx_del_ps);
	(void)drv_pmi_icb_del_ps_calc_set(1, p_args->icb_rx_del_ps);

	if (p_args->icb_cntrl & FIO_DSL_PMI_ICB_CNTRL_SET_RX_TX_DELAYS)
	{
		if (p_instance)
			{p_device = p_instance->p_device;}
		if (!p_device)
		{
			PMI_USR_ERR(PMI,
				("Dev[--] glb_config_icb_set - missing device for delay update" PMI_CRLF));
			return PMI_ERR(RET_PMI_CFG_NOINIT);
		}

		if (!DRV_PMI_BND_TYPE_ISMASTER(p_device) ||
		    (DRV_PMI_DEVICE_STATE_CHECK_LE(p_device, e_dsl_pmi_device_cfg_state_dev_up)))
		{
			PMI_USR_ERR(PMI,
				("Dev[%02d] glb_config_icb_set - device not bnd master or invalid state (%d < %d)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_DEVICE_STATE_GET(p_device),
				e_dsl_pmi_device_cfg_state_dev_up));
			return PMI_ERR(RET_PMI_CFG_INVALID);
		}

		DRV_PMI_LOCK_DEVICE_ACCESS_GET(p_device);
		if (DRV_PMI_DEV_IF_STATE_GET(&p_device->dev_if) != e_dsl_pmi_if_up)
		{
			PMI_USR_ERR(PMI,
				("Dev[%02d] glb_config_icb_set - update dev (TX=%d, RX=%d) failed, no HW access" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device),
				DSL_PMI_G_CFG_ICB_TX_DELAY, DSL_PMI_G_CFG_ICB_RX_DELAY));
			retval = PMI_ERR(RET_PMI_OP_NO_HW);
		}
		else
		{
			PMI_USR_DBG(PMI, PMI_PRN_HIGH,
				("Dev[%02d] glb_config_icb_set - update dev (TX=%d, RX=%d)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device),
				DSL_PMI_G_CFG_ICB_TX_DELAY, DSL_PMI_G_CFG_ICB_RX_DELAY));
			retval = pmi_bnd_master__icb_link_clk_delay_set(p_device);
		}
		DRV_PMI_LOCK_DEVICE_ACCESS_RELEASE(p_device);
		if (retval != IFX_SUCCESS)
			{return retval;}
	}
	p_args->icb_cntrl &= FIO_DSL_PMI_ICB_CNTRL_OP_MASK;

	return IFX_SUCCESS;
}

/* Returns the Inter Chip Bus (ICB) configuration
*/
IFX_int_t drv_pmi_glb_config_icb_get(
	struct dsl_pmi_ioctl_icb_config_s *p_args)
{
	/* takeover user given values */
	p_args->icb_cntrl = DSL_PMI_G_CFG_ICB_CNTRL;
	p_args->icb_linkup_tout_ms = DSL_PMI_G_CFG_ICB_LINK_UP_TO;
	p_args->icb_tx_del_ps = DSL_PMI_G_CFG_ICB_TX_DELAY;
	p_args->icb_rx_del_ps = DSL_PMI_G_CFG_ICB_RX_DELAY;

	return IFX_SUCCESS;
}

/* ICB Link Status Get
*/
IFX_int_t drv_pmi_icb_link_status_get(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t *p_icb_link_status)
{
	struct dsl_pmi_dev_context_s *p_dev_master;

	p_dev_master = (DRV_PMI_BND_TYPE_ISSLAVE(p_device)) ?
		DRV_PMI_BND_RDEV_GET(p_device) : p_device;
	if (p_dev_master == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_INVALID);}
	if (!DRV_PMI_BND_TYPE_ISMASTER(p_dev_master))
		{return PMI_ERR(RET_PMI_CFG_INVALID);}

	return pmi_bnd_master__icb_link_isup(p_dev_master, 0, p_icb_link_status);
}

/* ICB Link Setup control
   - setup clock delays
   - enable ICB clock
*/
IFX_int_t drv_pmi_icb_link_control(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t link_enable_ctrl)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_dev_master;

	p_dev_master = (DRV_PMI_BND_TYPE_ISSLAVE(p_device)) ?
		DRV_PMI_BND_RDEV_GET(p_device) : p_device;
	if (p_dev_master == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_INVALID);}
	if (!DRV_PMI_BND_TYPE_ISMASTER(p_dev_master))
		{return PMI_ERR(RET_PMI_CFG_INVALID);}

	if (link_enable_ctrl & DRV_PMI_ICB_LINK_ENABLE_CLK_DELAY_SET)
	{
		if ((retval = pmi_bnd_master__icb_link_clk_delay_set(p_dev_master)) != IFX_SUCCESS)
			{return retval;}
	}
	if (link_enable_ctrl & DRV_PMI_ICB_LINK_ENABLE_CLK_ENABLE)
	{
		if ((retval = pmi_bnd_master__icb_link_clk_enable(p_dev_master)) != IFX_SUCCESS)
			{return retval;}
	}
	if (link_enable_ctrl & DRV_PMI_ICB_LINK_ENABLE_SLAVE_RST)
	{
		if ((retval = pmi_bnd_master__icb_slave_rst(p_dev_master)) != IFX_SUCCESS)
			{return retval;}
	}

	if (link_enable_ctrl & DRV_PMI_ICB_LINK_ENABLE_SLAVE_RST_ACT)
	{
		if ((retval = pmi_bnd_master__icb_slave_rst_activate(p_dev_master)) != IFX_SUCCESS)
			{return retval;}
	}
	if (link_enable_ctrl & DRV_PMI_ICB_LINK_ENABLE_SLAVE_RST_DEACT)
	{
		if ((retval = pmi_bnd_master__icb_slave_rst_deactivate(p_dev_master)) != IFX_SUCCESS)
			{return retval;}
	}

	return retval;
}

/* ICB Address config setup
   - enable bonding
   - ICB Adress Phase
*/
IFX_int_t drv_pmi_icb_address_cfg(
	struct dsl_pmi_dev_context_s *p_device,
	const IFX_uint32_t iac_val,
	const IFX_uint32_t iac_mask)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR;
	IFX_uint32_t regval = 0;

	if ((retval = dsl_pmi_dev_reg_get(p_device,
		e_dsl_pmi_reg_type_hostctrl, e_host_reg_iac,
		apr_idx, &regval)) == IFX_SUCCESS)
	{
		regval = (regval & ~iac_mask) | (iac_val & iac_mask);
		if ((retval = dsl_pmi_dev_reg_set(p_device,
				e_dsl_pmi_reg_type_hostctrl, e_host_reg_iac,
				apr_idx, regval)) == IFX_SUCCESS)
			{return retval;}
	}

	PMI_USR_ERR(PMI,
		("Dev[%02d] icb_address_cfg - set IAC=0x%02X, mask=0x%X (ret=%d) failed" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), iac_val, iac_mask, retval));

	return retval;
}

/* Bonding Slave - setup ICB address decoding
*/
IFX_int_t drv_pmi_bnd_slave_icb_addr_setup(
	struct dsl_pmi_dev_context_s *p_dev_slave)
{
	if (!DRV_PMI_BND_TYPE_ISSLAVE(p_dev_slave))
		{return PMI_ERR(RET_PMI_INTERNAL);}
	if (DRV_PMI_BND_RDEV_GET(p_dev_slave) == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_INVALID);}

	return pmi_bnd_slave__icb_addr_setup(
		p_dev_slave, DRV_PMI_BND_RDEV_GET(p_dev_slave),
		DSL_PMI_DEV_IF_DATA_GET(p_dev_slave));
}


/* Bonding/ICB Status Get
*/
IFX_int_t drv_pmi_icb_status_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_icb_status_s *p_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t regval = 0, apr_idx = PMI_DRV_APR_IDX_CTRL_USR;
	struct dsl_pmi_dev_context_s *p_dev_slave, *p_dev_master;


	if (DRV_PMI_BND_TYPE_ISMASTER(p_device))
	{
		p_dev_master = p_device;
		p_dev_slave = DRV_PMI_BND_RDEV_GET(p_device);
	}
	else
	{
		p_dev_slave = p_device;
		p_dev_master = DRV_PMI_BND_RDEV_GET(p_device);
	}

	if ((p_dev_master == IFX_NULL) || (p_dev_slave == IFX_NULL))
		{return PMI_ERR(RET_PMI_CFG_INVALID);}

	p_args->dev_num_master = DRV_PMI_DEVICE_NUM_GET(p_dev_master);
	p_args->dev_num_slave = DRV_PMI_DEVICE_NUM_GET(p_dev_slave);

	DRV_PMI_DEVICE_STATE_CHECK_EXIT_LE(p_dev_master, e_dsl_pmi_device_cfg_state_dev_init);

	/* Master: get ICB/Bonding config */
	regval = 0;
	if ((retval = dsl_pmi_dev_reg_get(p_dev_master,
			e_dsl_pmi_reg_type_hostctrl, e_host_reg_iac,
			apr_idx, &regval)) != IFX_SUCCESS)
		{return retval;}
	if (regval & PMI_HOST_REG_IAC_BE)
		{p_args->icb_master_status |= DSL_PMI_IOCTL_ICB_MASTER_BND_ENABLE;}
	if (regval & PMI_HOST_REG_IAC_BAP)
		{p_args->icb_master_status |= DSL_PMI_IOCTL_ICB_MASTER_BND_ADDR_PHASE;}

	/* Master: check ICB link status */
	regval = 0;
	if ((retval = pmi_bnd_master__icb_link_isup(p_dev_master, 0, &regval)) < 0)
		{return retval;}
	if (regval & PMI_ICB_REG_ICB_LS__TX_STAT)
		{p_args->icb_link_status |= DSL_PMI_IOCTL_ICB_LINK_TX_STAT;}
	if (regval & PMI_ICB_REG_ICB_LS__RX_STAT)
		{p_args->icb_link_status |= DSL_PMI_IOCTL_ICB_LINK_RX_STAT;}

	p_args->icb_slave_status = (unsigned int)-1;
	if (DRV_PMI_DEVICE_STATE_CHECK_LE(p_dev_slave, e_dsl_pmi_device_cfg_state_dev_init))
		{return PMI_ERR(RET_PMI_OP_STATE_DEV);}
	if (retval != 1)	/* link not up, no access to remote device */
		{return IFX_SUCCESS;}

	/* Slave: check ABAR setup */
	regval = 0;
	if ((retval = dsl_pmi_dev_reg_get(p_dev_slave,
			e_dsl_pmi_reg_type_hostctrl, e_host_reg_abar,
			apr_idx, &regval)) != IFX_SUCCESS)
		{return retval;}
	p_args->icb_slave_status = regval;

	return IFX_SUCCESS;
}

/*
   Setup / update the autonomous message handling.
   There are 2 kinds of messages
   - device messages (evt, nfc, debug)
   - driver messages, generated by the driver
*/
IFX_int_t drv_pmi_dev_automsg_set(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_ioctl_dev_auto_msg_ctrl_s *p_args)
{
	IFX_uint32_t evt_cntrl, n_buffers;
	struct pmi_user_evt_data_s *p_evt_data = p_instance->p_evt_data;

	evt_cntrl = (IFX_uint32_t)
		((p_args->devicemsg_mask & DSL_PMI_IOCTL_AUTO_CNTRL_DEV_ALL) |
		((p_args->drivermsg_mask & DSL_PMI_IOCTL_AUTO_CNTRL_DRV_ALL) << 16));

	if (p_evt_data)
	{
		/* already done - update control flags */
		p_evt_data->evt_cntrl = evt_cntrl;
		return IFX_SUCCESS;
	}

	if (p_args->n_evt_buffers == 0)
		{n_buffers = DSL_PMI_MAX_EVT_BUF_PER_DEV;}
	else if (p_args->n_evt_buffers > (DSL_PMI_MAX_EVT_BUF_PER_DEV * 4))
		{n_buffers = DSL_PMI_MAX_EVT_BUF_PER_DEV * 4;}
	else
		{n_buffers = p_args->n_evt_buffers;}

	if (evt_cntrl)
		return pmi_evt_enable(p_instance, evt_cntrl, n_buffers);
	else
		return pmi_evt_disable(p_instance);
}

/*
   Returns the autonomous message handling settings.
   There are 2 kinds of messages
   - device messages (evt, nfc, debug)
   - driver messages, generated by the driver
*/
IFX_int_t drv_pmi_dev_automsg_get(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_ioctl_dev_auto_msg_ctrl_s *p_args)
{
	IFX_uint32_t evt_cntrl = 0;

	if (p_instance->p_evt_data)
	{
		evt_cntrl = p_instance->p_evt_data->evt_cntrl;
		p_args->n_evt_buffers = p_instance->p_evt_data->n_evt_buffers;
	}

	p_args->devicemsg_mask = (unsigned int)(evt_cntrl & DSL_PMI_IOCTL_AUTO_CNTRL_DEV_ALL);
	p_args->drivermsg_mask = (unsigned int)((evt_cntrl >> 16) & DSL_PMI_IOCTL_AUTO_CNTRL_DRV_ALL);

	return IFX_SUCCESS;
}


/*
   Returns the device event status

*/
IFX_int_t drv_pmi_dev_evt_status_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_evt_status_s *p_args,
	IFX_boolean_t b_cpy_local)
{
	IFX_uint_t user_cnt = 0;
	struct pmi_user_evt_data_s *p_evt_data;
	struct dsl_pmi_ioctl_inst_evt_data_s inst_evt_data;

	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
	p_evt_data = p_device->p_evtlist_first;
	while (p_evt_data)
	{
		if ((user_cnt < p_args->n_inst_evt_data) &&
		    (p_args->p_inst_evt_data != IFX_NULL))
		{
			inst_evt_data.inst_num = p_evt_data->inst_num;
			inst_evt_data.n_evt_buffers = p_evt_data->n_evt_buffers;
			inst_evt_data.evt_ctrl = p_evt_data->evt_cntrl;
			inst_evt_data.fifo_count = pmios_vfifo_get_count(&p_evt_data->vfifo);
			if (b_cpy_local == IFX_TRUE)
			{
				(void)pmios_memcpy(
					(char *)&p_args->p_inst_evt_data[user_cnt],
					&inst_evt_data,
					sizeof(struct dsl_pmi_ioctl_inst_evt_data_s));
			}
			else
			{
				(void)pmios_cpy_to_user(
					(char *)&p_args->p_inst_evt_data[user_cnt],
					&inst_evt_data,
					sizeof(struct dsl_pmi_ioctl_inst_evt_data_s));
			}
		}
		user_cnt++;
		p_evt_data = p_evt_data->p_next;
	}
	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);

	p_args->dev_num = DRV_PMI_DEVICE_NUM_GET(p_device);
	p_args->n_evt_user = user_cnt;

	return IFX_SUCCESS;
}


/* Power Down config - GPIO Port 14 is controlling the line driver */
#define PMI_GPIO_REG_PORT14_PWR_DOWN	PMI_GPIO_REG_PORT14

/*
   Power down the selected device.

   - reset all selected devices
   - reset OSCCFG to its reset value
     (previous changed to the operation default by the reset command)
   - Configure power down:
     --> GPIO14 = 1 --> line driver
*/
IFX_int_t drv_pmi_dev_power_down(
	IFX_uint32_t *p_dev_mask,
	IFX_uint_t pd_cntrl)
{
	IFX_int_t retval = IFX_SUCCESS, i;
	IFX_uint32_t work_mask, tmp_mask = 0, failed_mask = 0;
	const IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR;

	tmp_mask = dsl_pmi_glb_dev_mask;
	(void)pmi_dev_pcieif_mask_get(&tmp_mask, IFX_NULL);

	failed_mask = (*p_dev_mask & ~tmp_mask);
	work_mask = *p_dev_mask & tmp_mask;
	if (!work_mask)
	{
		PMI_USR_ERR(PMI, ("Power Down - reset, no remaining devices (failed = 0x%08X)" PMI_CRLF,
			failed_mask));
		*p_dev_mask = failed_mask;
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	PMI_USR_DBG(PMI, PMI_PRN_HIGH,
		("Power Down - selected devices = 0x%08X (deselect = 0x%08X)" PMI_CRLF,
			work_mask, failed_mask));
	tmp_mask = work_mask;

	(void)pmi_fw_dependent_features_disable(tmp_mask);

	if ((retval = drv_pmi_dev_reset(&tmp_mask, 0, e_dsl_pmi_reset)) != IFX_SUCCESS)
	{
		failed_mask |= tmp_mask;
		work_mask &= ~tmp_mask;

		PMI_USR_ERR(PMI, ("Power Down - reset failed "
			"(requested = 0x%08X, failed = 0x%08X)" PMI_CRLF,
			*p_dev_mask, failed_mask));
	}
	if (!work_mask)
	{
		PMI_USR_ERR(PMI, ("Power Down - reset failed, no remaining devices "
			"(requested = 0x%08X, failed = 0x%08X)" PMI_CRLF,
			*p_dev_mask, failed_mask));
		*p_dev_mask = failed_mask;
		return retval;
	}

#if (DSL_PMI_HAVE_PCIE_MODE == 1)
	for (i = 0; i < DSL_PMI_G_CFG_USED_DEVS; i++)
	{
		IFX_int_t tmp_ret;
		struct dsl_pmi_dev_context_s *p_device;

		if (!(work_mask & (0x1 << i)))
			{continue;}

		p_device = p_dsl_pmi_drv_dev_context[i];
		if (p_device == IFX_NULL)
		{
			failed_mask |= (IFX_uint32_t)(0x1 << i);
			continue;
		}
		if (!DRV_PMI_DEVICE_STATE_CHECK_EG(p_device, e_dsl_pmi_device_cfg_state_dev_up))
		{
			failed_mask |= (IFX_uint32_t)(0x1 << i);
			continue;
		}

		DRV_PMI_LOCK_DEVICE_GET(p_device);

		/* reset OSCCFG register to its reset value */
		tmp_ret = pmi_glb_reg_wr__osccfg(
			DRV_PMI_DEVIF_NUM_GET(p_device),
			0x3, apr_idx, DSL_OMI_OSCCFG_DEF);

		/* set GPIO value */
		if (tmp_ret == IFX_SUCCESS)
		{
			tmp_ret = pmi_dev_gpio_val_set(p_device, apr_idx,
				PMI_GPIO_REG_PORT14_PWR_DOWN, 1);
		}
		/* set GPIO direction */
		if (tmp_ret == IFX_SUCCESS)
		{
			tmp_ret = pmi_dev_gpio_dir_set(p_device, apr_idx,
				PMI_GPIO_REG_PORT14_PWR_DOWN, 1);
		}

		if (tmp_ret == IFX_SUCCESS)
		{
			DRV_PMI_PD_CNTRL_STATE_SET(p_device, 1);
		}
		else
		{
			PMI_USR_ERR(PMI,
				("Power Down - dev[%02d] power down GPIO Port config failed (ret=%d)" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device), tmp_ret));
			DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
			failed_mask |= (IFX_uint32_t)(0x1 << i);
			retval = (retval != IFX_SUCCESS) ? retval : tmp_ret;
		}

		DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
	}
#else
	return PMI_ERR(RET_PMI_NOT_SUPPORTED);
#endif /* #if (DSL_PMI_HAVE_PCIE_MODE == 1) */

	if (failed_mask)
	{
		PMI_USR_ERR(PMI,
			("Power Down - with error, requested = 0x%08X, failed = 0x%08X" PMI_CRLF,
				*p_dev_mask, failed_mask));

		/* reset failed devices to bring them back into a dedicated state */
		tmp_mask = failed_mask;
		(void)drv_pmi_dev_reset(&tmp_mask, 0, e_dsl_pmi_reset);
	}
	else
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("Power Down - done, selected = 0x%08X" PMI_CRLF,
				*p_dev_mask));
	}

	*p_dev_mask = failed_mask;

	return retval;
}



/*
   MDI Debug Write
*/
IFX_int_t drv_pmi_dev_mdidbg_write(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_mdi_dbg_s *p_args)
{
	IFX_int_t retval = 0, cnt_32 = 0;
	IFX_uint_t  buf_size_byte = 0, cp_size_32, remain_size_32, dbg_addr;
	IFX_uint32_t  tmpBuf;
	IFX_uint8_t* p_buf = IFX_NULL;
	IFX_uint32_t* p_user_buf = IFX_NULL;

	if(p_args->datasize_32 > 1)
	{
		(void)drv_pmi_gtrans_buffer_lock(&p_buf, &buf_size_byte);
	}
	else
	{
		buf_size_byte = sizeof(IFX_uint32_t);
		p_buf  = (IFX_uint8_t *)&tmpBuf;
	}

	PMI_USR_DBG(PMI, PMI_PRN_LOW,
		("PMI[%02d::%d]: dev_mdidbg_write - dbg_addr=0x%08X, size_32=0x%X (dest=%d)" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), p_args->pss_sel,
		p_args->dbg_addr, p_args->datasize_32, p_args->dbg_dest));

	remain_size_32 = p_args->datasize_32;
	dbg_addr = (IFX_uint32_t)p_args->dbg_addr;
	p_user_buf = (IFX_uint32_t *)p_args->pdata_32;
	while(remain_size_32 > 0)
	{
		cp_size_32 = (remain_size_32 > (buf_size_byte / sizeof(IFX_uint32_t))) ?
			(buf_size_byte / sizeof(IFX_uint32_t)) : remain_size_32;
		(void)pmios_cpy_from_user(p_buf, (char *)p_user_buf, sizeof(IFX_uint32_t) * cp_size_32);

		DRV_PMI_LOCK_DEVICE_IF_GET(p_device);
		retval = dsl_pmi_dev_mdidbg_wr(
			p_device, dbg_addr, (IFX_uint32_t)p_args->dbg_dest, p_args->pss_sel,
			cp_size_32, (IFX_uint32_t *)p_buf);
		DRV_PMI_LOCK_DEVICE_IF_RELEASE(p_device);

		if((retval < 0) || (retval < (IFX_int_t)cp_size_32))
			{break;}
		cnt_32 += retval;
		remain_size_32 -= cp_size_32;
		if (p_args->dbg_dest == DSL_PMI_IOCTL_DEBUG_MEM)
			{dbg_addr += (cp_size_32 * sizeof(IFX_uint32_t));}
		else
			{dbg_addr += cp_size_32;}
		p_user_buf += cp_size_32;
	}

	if(p_args->datasize_32 > 1)
		{(void)drv_pmi_gtrans_buffer_release(&p_buf);}

	return (retval >= 0) ? cnt_32 : retval;
}

/* only for testing and time measurement */
#define PMI_MDI_DBG_READ_TIME_MEASURE	0
/*
   MDI Debug Read.
*/
IFX_int_t drv_pmi_dev_mdidbg_read(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_mdi_dbg_s *p_args)
{
	IFX_int_t retval = 0, cnt_32 = 0;
	IFX_uint_t  buf_size_byte = 0, cp_size_32, remain_size_32, dbg_addr;
	IFX_uint32_t  tmpBuf;
	IFX_uint8_t* p_buf = IFX_NULL;
	IFX_uint32_t* p_user_buf = IFX_NULL;

#if (PMI_MDI_DBG_READ_TIME_MEASURE == 1)
	IFX_time_t enter_t, start_t, next_t;
#endif

#if (PMI_MDI_DBG_READ_TIME_MEASURE == 1)
	enter_t = pmios_elapsedtimeget_ms(0);
#endif

	/* ToDo: map debug destination */
	if(p_args->datasize_32 > 1)
	{
		(void)drv_pmi_gtrans_buffer_lock(&p_buf, &buf_size_byte);
	}
	else
	{
		buf_size_byte = sizeof(IFX_uint32_t);
		p_buf  = (IFX_uint8_t *)&tmpBuf;
	}

	PMI_USR_DBG(PMI, PMI_PRN_LOW,
		("PMI[%02d::%d]: dev_mdidbg_read - dbg_addr=0x%08X, size_32=0x%X (dest=%d)" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), p_args->pss_sel,
		p_args->dbg_addr, p_args->datasize_32, p_args->dbg_dest));

	remain_size_32 = p_args->datasize_32;
	dbg_addr = (IFX_uint32_t)p_args->dbg_addr;
	p_user_buf = (IFX_uint32_t *)p_args->pdata_32;
	while(remain_size_32 > 0)
	{
#		if (PMI_MDI_DBG_READ_TIME_MEASURE == 1)
		start_t = pmios_elapsedtimeget_ms(0);
#		endif

		cp_size_32 = (remain_size_32 > (buf_size_byte / sizeof(IFX_uint32_t))) ?
			(buf_size_byte / sizeof(IFX_uint32_t)) : remain_size_32;

		DRV_PMI_LOCK_DEVICE_IF_GET(p_device);
		retval = dsl_pmi_dev_mdidbg_rd(
			p_device, dbg_addr, (IFX_uint32_t)p_args->dbg_dest, p_args->pss_sel,
			cp_size_32, (IFX_uint32_t *)p_buf);
		DRV_PMI_LOCK_DEVICE_IF_RELEASE(p_device);

#		if (PMI_MDI_DBG_READ_TIME_MEASURE == 1)
		next_t = pmios_elapsedtimeget_ms(start_t);
		PMIOS_PRINT_USR_DBG("drv_pmi_dev_mdidbg_read(.., %d, ..) - time = %d" PMI_CRLF,
			cp_size_32, next_t);
#		endif

		if(retval != (IFX_int_t)cp_size_32)
			{break;}
		else
		{
			(void)pmios_cpy_to_user((char *)p_user_buf, p_buf, sizeof(IFX_uint32_t) * cp_size_32);
			cnt_32 += retval;
			remain_size_32 -= cp_size_32;
			if (p_args->dbg_dest == DSL_PMI_IOCTL_DEBUG_MEM)
				{dbg_addr += (cp_size_32 * sizeof(IFX_uint32_t));}
			else
				{dbg_addr += cp_size_32;}
			p_user_buf += cp_size_32;
		}

#		if (PMI_MDI_DBG_READ_TIME_MEASURE == 1)
		next_t = pmios_elapsedtimeget_ms(start_t);
		PMIOS_PRINT_USR_DBG("drv_pmi_dev_mdidbg_read(...) + cpy_to_usr - time = %d" PMI_CRLF, next_t);
#		endif
	}

	if(p_args->datasize_32 > 1)
		{(void)drv_pmi_gtrans_buffer_release(&p_buf);}

	if(retval >= 0)
	{
		p_args->cntrl.nerror = IFX_SUCCESS;
		p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_mdi_dbg_s);
	}

#	if (PMI_MDI_DBG_READ_TIME_MEASURE == 1)
	next_t = pmios_elapsedtimeget_ms(enter_t);
	PMIOS_PRINT_USR_DBG("drv_pmi_dev_mdidbg_read(...) leave = %d (cnt_32 = %d)" PMI_CRLF, next_t, p_args->datasize_32);
#	endif

	return (retval >= 0) ? cnt_32 : retval;
}

/*
   Device Mem Write
*/
IFX_int_t drv_pmi_dev_mem_write(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_int_t b_io_access,
	struct dsl_pmi_ioctl_dev_mem_access_s *p_args)
{
	IFX_int_t retval = 0;
	IFX_uint_t  buf_size_byte = 0, cp_size_32, remain_size_32;
	IFX_uint32_t  dev_addr24;
	IFX_uint32_t  tmpBuf;
	IFX_uint8_t* p_buf = IFX_NULL;
	IFX_uint32_t* p_user_buf = IFX_NULL;

	DRV_PMI_DEVICE_STATE_CHECK_EXIT_LE(p_device, e_dsl_pmi_device_cfg_state_dev_init);

	/* if (Address + Size > 24Bit Max Address) -> leave with error RET_PMI_INVAL_ARGS */
	if ((p_args->datasize_32 > 0x01000000) ||
		(p_args->mem_addr > 0x01000000) ||
		(p_args->datasize_32 + p_args->mem_addr > 0x01000000))
		return PMI_ERR(RET_PMI_INVAL_ARGS);

	if(p_args->datasize_32 > 1)
	{
		(void)drv_pmi_gtrans_buffer_lock(&p_buf, &buf_size_byte);
	}
	else
	{
		buf_size_byte = sizeof(IFX_uint32_t);
		p_buf  = (IFX_uint8_t *)&tmpBuf;
	}

/* ToDo: clarify
   - direct copy from user to the destination
*/
	PMI_USR_DBG(PMI, PMI_PRN_LOW,
		("PMI[%02d]: dev_mem_write - dest addr=0x%08X, size_32=0x%X" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), p_args->mem_addr, p_args->datasize_32));

	remain_size_32 = p_args->datasize_32;
	dev_addr24 = (IFX_uint32_t)p_args->mem_addr;
	p_user_buf = (IFX_uint32_t *)p_args->pdata_32;
	while(remain_size_32 > 0)
	{
		cp_size_32 = (remain_size_32 > (buf_size_byte / sizeof(IFX_uint32_t))) ?
			(buf_size_byte / sizeof(IFX_uint32_t)) : remain_size_32;
		(void)pmios_cpy_from_user(p_buf, (char *)p_user_buf, sizeof(IFX_uint32_t) * cp_size_32);

		DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
		if (b_io_access == 1)
		{
			retval = dsl_pmi_devmem24_write32_io(
				p_device, dev_addr24, PMI_DRV_APR_IDX_CTRL_USR,
				cp_size_32, (IFX_uint32_t *)p_buf);
		}
		else
		{
			retval = dsl_pmi_devmem24_write32(
				p_device, dev_addr24, PMI_DRV_APR_IDX_CTRL_USR,
				cp_size_32, (IFX_uint32_t *)p_buf);
		}
		DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);

		if(retval != IFX_SUCCESS)
			{break;}
		remain_size_32 -= cp_size_32;
		dev_addr24 += (cp_size_32 * sizeof(IFX_uint32_t));
		p_user_buf += cp_size_32;
	}

	if(p_args->datasize_32 > 1)
		{(void)drv_pmi_gtrans_buffer_release(&p_buf);}

	return (retval >= 0) ? p_args->datasize_32 : retval;
}

/* only for testing and time measurement */
#define PMI_MEM_READ_TIME_MEASURE	0
/*
   Device Mem Read.
*/
IFX_int_t drv_pmi_dev_mem_read(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_int_t b_io_access,
	struct dsl_pmi_ioctl_dev_mem_access_s *p_args)
{
	IFX_int_t retval = 0, cnt_32 = 0;
	IFX_uint_t  buf_size_byte = 0, cp_size_32, remain_size_32;
	IFX_uint32_t  dev_addr24;
	IFX_uint32_t  tmpBuf;
	IFX_uint8_t* p_buf = IFX_NULL;
	IFX_uint32_t* p_user_buf = IFX_NULL;
#if (PMI_MEM_READ_TIME_MEASURE == 1)
	IFX_time_t enter_t, start_t, next_0_t, next_1_t;
#endif
	DRV_PMI_DEVICE_STATE_CHECK_EXIT_LE(p_device, e_dsl_pmi_device_cfg_state_dev_init);

	/* if (Address + Size > 24Bit Max Address) -> leave with error RET_PMI_INVAL_ARGS */
	if ((p_args->datasize_32 > 0x01000000) ||
		(p_args->mem_addr > 0x01000000) ||
		(p_args->datasize_32 + p_args->mem_addr > 0x01000000))
		return PMI_ERR(RET_PMI_INVAL_ARGS);

#if (PMI_MEM_READ_TIME_MEASURE == 1)
	enter_t = pmios_elapsedtimeget_ms(0);
#endif

	PMI_USR_DBG(PMI, PMI_PRN_LOW,
		("PMI[%02d]: dev_mem_read - dest addr=0x%08X, size_32=0x%X" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), p_args->mem_addr, p_args->datasize_32));

	if(p_args->datasize_32 > 1)
	{
		(void)drv_pmi_gtrans_buffer_lock(&p_buf, &buf_size_byte);
	}
	else
	{
		buf_size_byte = sizeof(IFX_uint32_t);
		p_buf  = (IFX_uint8_t *)&tmpBuf;
	}

	/* ToDo: clarify - translate 32Bit FW addr --> 24Bit device addr*/
	dev_addr24 = (IFX_uint32_t)p_args->mem_addr;
	remain_size_32 = p_args->datasize_32;
	p_user_buf = (IFX_uint32_t *)p_args->pdata_32;
	while(remain_size_32 > 0)
	{
#		if (PMI_MEM_READ_TIME_MEASURE == 1)
		start_t = pmios_elapsedtimeget_ms(0);
#		endif

		cp_size_32 = (remain_size_32 > (buf_size_byte / sizeof(IFX_uint32_t))) ?
			(buf_size_byte / sizeof(IFX_uint32_t)) : remain_size_32;

		DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
		if (b_io_access == 1)
		{
			retval = dsl_pmi_devmem24_read32_io(
				p_device, dev_addr24, PMI_DRV_APR_IDX_CTRL_USR,
				(IFX_uint32_t)cp_size_32, (IFX_uint32_t *)p_buf);
		}
		else
		{
			retval = dsl_pmi_devmem24_read32(
				p_device, dev_addr24, PMI_DRV_APR_IDX_CTRL_USR,
				(IFX_uint32_t)cp_size_32, (IFX_uint32_t *)p_buf);
		}
		DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);

#		if (PMI_MEM_READ_TIME_MEASURE == 1)
		next_0_t = pmios_elapsedtimeget_ms(start_t);
#		endif

#if 0 /* MemRead does not return the number of read values, but success only */
		if (retval != (IFX_int_t)cp_size_32)
			{break;}
		else
#endif
		{
			(void)pmios_cpy_to_user((char *)p_user_buf, p_buf, sizeof(IFX_uint32_t) * cp_size_32);
			cnt_32 += cp_size_32;
			remain_size_32 -= cp_size_32;
			dev_addr24 += (cp_size_32 * sizeof(IFX_uint32_t));
			p_user_buf += cp_size_32;
		}

#		if (PMI_MEM_READ_TIME_MEASURE == 1)
		next_1_t = pmios_elapsedtimeget_ms(start_t);
		PMIOS_PRINT_USR_DBG("drv_pmi_dev_mem_read: dsl_pmi_devmem24_read32(.., %d, ..) - time = %d" PMI_CRLF,
			cp_size_32, next_0_t);
		PMIOS_PRINT_USR_DBG(
			"drv_pmi_dev_mem_read: dsl_pmi_devmem24_read32 + cpy_to_usr - time = %d" PMI_CRLF,
			next_1_t);
#		endif
	}

	if(p_args->datasize_32 > 1)
		{(void)drv_pmi_gtrans_buffer_release(&p_buf);}

	if(retval >= 0)
	{
		p_args->cntrl.nerror = IFX_SUCCESS;
		p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_mem_access_s);
	}


#	if (PMI_MEM_READ_TIME_MEASURE == 1)
	next_0_t = pmios_elapsedtimeget_ms(enter_t);
	PMIOS_PRINT_USR_DBG("drv_pmi_dev_mem_read: leave = %d (cnt_32 = %d)" PMI_CRLF,
		next_0_t, p_args->datasize_32);
#	endif
	return (retval >= 0) ? cnt_32 : retval;
}

PMI_STATIC __maybe_unused IFX_int_t drv_pmi_pcie_if_usr_cntrl(
	IFX_uint32_t dev_mask,
	enum dsl_pmi_ioctl_pcie_if_cntrl_e e_pcie_if_cntrl)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint32_t if_mask = 0, failed_mask, tmp_mask = dev_mask;

	(void)pmi_dev_pcieif_mask_get(&tmp_mask, &if_mask);
	if (if_mask == 0)
	{
		PMI_USR_WRN(PMI,
			("PMI[--]: PCIe IF user cntrl - no PCIe interface found (dev_mask=0x%08X, found=0x%08X)" PMI_CRLF,
			dev_mask, tmp_mask));

		return IFX_SUCCESS;
	}

	failed_mask = if_mask;
	retval = pmi_pcie_if_user_cntrl(&failed_mask, e_pcie_if_cntrl);

	return retval;
}

/*
   Reset the selected device.
*/
IFX_int_t drv_pmi_dev_reset(
	IFX_uint32_t *p_dev_mask,
	IFX_uint_t rst_cntrl,
	enum dsl_pmi_ioctl_reset_mode_e e_rst_cmd)
{
	IFX_int_t retval = IFX_SUCCESS, i;
	IFX_uint32_t dev_mask, mask_all = 0, if_mask = 0;
	struct dsl_pmi_dev_context_s *p_device;

	mask_all = dsl_pmi_glb_dev_mask;
	(void)pmi_dev_pcieif_mask_get(&mask_all, &if_mask);
	dev_mask = *p_dev_mask & mask_all;

	for (i = 0; i < DSL_PMI_G_CFG_USED_DEVS; i++)
	{
		if (dev_mask == 0)
			{break;}
		if ((dev_mask & ((IFX_uint32_t)(0x1 << i))) == 0)
			{continue;}

		p_device = p_dsl_pmi_drv_dev_context[i];

		/* check PCIe IF --> shutdown datapath driver and traffic
		   Note: do not lock the device here !!!
		   In case the Datapath Driver is sending PMI messages we run into a deadlock
		   if we lock the device also here.
		*/
		if ((e_rst_cmd == e_dsl_pmi_reset) || (e_rst_cmd == e_dsl_pmi_reset_activate))
		{
			if (if_mask & ((IFX_uint32_t)(0x1 << DRV_PMI_DEVIF_NUM_GET(p_device))))
			{
				/* in case of a bonding setup - skip reset DP for slave */
				if (!DRV_PMI_BND_TYPE_ISSLAVE(p_device))
				{
#					if (DSL_PMI_SUPPORT_DP_ACCESS == 1)
					struct dsl_pmi_ioctl_dp_dev_cfg_state_s dp_dev_cfg_state;

					pmios_memset(&dp_dev_cfg_state, 0x0, sizeof(struct dsl_pmi_ioctl_dp_dev_cfg_state_s));
					dp_dev_cfg_state.dp_dev_cfg_state = PMI_DP_ACC_DEV_CFG_STATE_INIT;
					dp_dev_cfg_state.dp_dev_tc_mode = PMI_DP_ACC_DEV_CFG_TC_MODE_PTM;
					retval = drv_pmi_dp_dev_cfg_state_set(p_device, &dp_dev_cfg_state);
					if ((retval != 0) || (dp_dev_cfg_state.dp_op_nerror != 0))
					{
						PMI_USR_ERR(PMI, ("PMI[%02d]: dev_reset - DP[%d] (shutdown) cfg state set failed "
							"(ret=%d, dp_ret=%d)" PMI_CRLF,
							DRV_PMI_DEVICE_NUM_GET(p_device), dp_dev_cfg_state.dp_pcie_devif_num,
							retval, dp_dev_cfg_state.dp_op_nerror));
					}
#					else
					PMI_USR_DBG(PMI, PMI_PRN_HIGH,
						("PMI[%02d]: dev_reset - PCIe DevIf[%d] shutdown skipped, not built-in" PMI_CRLF,
							DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_DEVIF_NUM_GET(p_device)));
#					endif
					/* reset only once, clear the PCIe IF */
					if_mask &= ~((IFX_uint32_t)(0x1 << DRV_PMI_DEVIF_NUM_GET(p_device)));
				}
			}
			else
			{
				PMI_USR_DBG(PMI, PMI_PRN_HIGH,
					("PMI[%02d]: dev_reset - DP traffic control, no PCIe IF found (if_mask=0x%08X)" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device), if_mask));
			}
		}

		DRV_PMI_LOCK_DEVICE_GET(p_device);
		DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);

		if ((e_rst_cmd == e_dsl_pmi_reset) || (e_rst_cmd == e_dsl_pmi_reset_activate))
		{
			PMI_STAT_SW_RST_INC(p_device);
			(void)pmi_device_reset_sw(p_device, e_dsl_pmi_reset_activate);
			retval = dsl_pmi_device_reset(p_device, e_dsl_pmi_reset_activate);
		}

		if ((e_rst_cmd == e_dsl_pmi_reset) || (e_rst_cmd == e_dsl_pmi_reset_deactivate))
		{
			retval = dsl_pmi_device_reset(p_device, e_dsl_pmi_reset_deactivate);
			(void)pmi_device_reset_sw(p_device, e_dsl_pmi_reset_deactivate);
			(void)pmi_device_startup_cfg_set(p_device, &p_device->dev_if, 0);
		}

		DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);
		DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
		if (retval == IFX_SUCCESS)
			{dev_mask &= ~((IFX_uint32_t)(0x1 << i));}
	}
	dev_mask |= (*p_dev_mask & ~mask_all);
	*p_dev_mask = dev_mask;

	return (dev_mask) ? PMI_ERR(RET_PMI_OP_FAILED) : IFX_SUCCESS;
}

/*
   Read a message
   - Check for ACK Msg (previous command)
*/
IFX_int_t drv_pmi_ack_msg_read(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_ioctl_dev_message_s *p_ioctl_ack,
	IFX_boolean_t b_cpy_local)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint16_t cp_size;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct pmi_dev_msg_s *p_ack = &p_instance->cmd_data.ack;

	if (p_ack->hdr.msgid == 0x0000)
	{
		retval = pmi_wait_for_ack(p_instance, p_device, PMI_CMD_TRANSMIT_WINDOW);

		if ((p_ack->hdr.msgid == 0x0000) || (retval < 0))
		{
			PMI_USR_ERR(PMI,
				("PMI[%02d::%02d]: msg usr read - mailbox status error "
				 "(timeout, cmd_msgid=0x%04X, ack_msgid=0x%04X, ret=%d)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_INST_NUM_GET(p_instance),
				p_instance->cmd_data.cmd.hdr.msgid, p_ack->hdr.msgid, retval));

			p_ioctl_ack->ret_code = PMI_MSG_ERR_DRIVER(PMI_MSG_ERR_CODE_DRV_TIMEOUT);
			p_ioctl_ack->paylsize_byte = 0;
			return PMI_ERR(RET_PMI_MSG_NO_RESP);
		}
	}

	DRV_PMI_MSG_PROT_ACK_WAIT_FOR_RECV_SET(p_instance);

	if (!p_ioctl_ack->paylbufsize_byte)
		{p_ioctl_ack->paylbufsize_byte = p_ioctl_ack->paylsize_byte;}
	if (p_ioctl_ack->paylbufsize_byte & 0x1)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d::%02d]: msg usr read - invalid buffer size (%s, buffer size = %d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_INST_NUM_GET(p_instance),
			((p_ioctl_ack->paylbufsize_byte & 0x1) ? "16bit unaligned" : "aligned"),
			p_ioctl_ack->paylbufsize_byte));
		p_ioctl_ack->ret_code = PMI_MSG_ERR_DRIVER(PMI_MSG_ERR_CODE_DRV_MSG_PARAM);
		return PMI_ERR(RET_PMI_MSG_BUFF_SIZE_INVAL);
	}

	p_ioctl_ack->msgid = p_ack->hdr.msgid;
	p_ioctl_ack->control = p_ack->hdr.cntrl;
	p_ioctl_ack->offset  = p_ack->hdr.offset;
	p_ioctl_ack->ret_code = PMI_PMSG_RET_CODE_GET(p_ack);

	/* copy to user - must be 16 bit aligned to catch byte payload (endianess) */
	cp_size = (p_ack->hdr.length & 0x1) ? p_ack->hdr.length + 1 : p_ack->hdr.length;
	if ((p_ioctl_ack->paylbufsize_byte >= cp_size) &&
	    (p_ioctl_ack->ppayload != IFX_NULL))
	{
		p_ioctl_ack->paylsize_byte = p_ack->hdr.length;
		if (p_ack->hdr.length > 0)
		{
			if (b_cpy_local == IFX_TRUE)
			{
				(void)pmios_memcpy(
					(char *)p_ioctl_ack->ppayload, &p_ack->payload[0], cp_size);
			}
			else
			{
				(void)pmios_cpy_to_user(
					(char *)p_ioctl_ack->ppayload, &p_ack->payload[0], cp_size);
			}
		}
	}
	else
	{
		p_ioctl_ack->paylsize_byte = 0;
		if (p_ack->hdr.length > 0)
		{
			if (p_ioctl_ack->ret_code == 0)
				{p_ioctl_ack->ret_code = PMI_MSG_ERR_DRIVER(PMI_MSG_ERR_CODE_DRV_MSG_PARAM);}

			PMI_USR_ERR(PMI, ("PMI[%02d::%02d]: msg usr read - discard payload "
				"(msgid = 0x%04X, length = %d, buf_size = %d, cp_size = %d - %s)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_INST_NUM_GET(p_instance),
				p_ack->hdr.msgid, p_ack->hdr.length,
				p_ioctl_ack->paylbufsize_byte, cp_size,
				((p_ack->hdr.length & 0x1) ? "16bit unaligned" : "aligned")));
		}
	}

	DRV_PMI_MSG_PROT_ACK_RECV_SET(p_instance);

	return IFX_SUCCESS;
}

/*
   Write a given device message to the device
*/
IFX_int_t drv_pmi_cmd_msg_write(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_ioctl_dev_message_s *p_ioctl_cmd,
	IFX_boolean_t b_cpy_local)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct pmi_dev_msg_s *p_cmd = &p_instance->cmd_data.cmd;

	DRV_PMI_MSG_PROT_STAT_RESET(p_instance);
	DRV_PMI_MSG_PROT_IOCTL_ENTER_SET(p_instance);
	DRV_PMI_MSG_PROT_CORE_ID_SET(p_instance);

	if ((p_ioctl_cmd->paylsize_byte > (p_device->dev_if.fw_info.h2d_mb_msg_size - sizeof(struct pmi_dev_msg_hdr_s))) ||
	    (p_ioctl_cmd->paylsize_byte > PMI_MAX_DEV_MSG_PAYLOAD_SIZE)
	    /* || (p_ioctl_cmd->paylsize_byte & 0x1) */)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: msg write - invalid payload size = %d (max = %d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_ioctl_cmd->paylsize_byte,
			(p_device->dev_if.fw_info.h2d_mb_msg_size - (IFX_uint_t)sizeof(struct pmi_dev_msg_hdr_s))));

		p_ioctl_cmd->ret_code = PMI_MSG_ERR_DRIVER(PMI_MSG_ERR_CODE_DRV_MSG_PARAM);
		return PMI_ERR(RET_PMI_MSG_USER_HDR_INFO);
	}

	if (p_ioctl_cmd->paylsize_byte && !p_ioctl_cmd->ppayload)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: msg write - missing payload data (payload size = %d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_ioctl_cmd->paylsize_byte));
		p_ioctl_cmd->ret_code = PMI_MSG_ERR_DRIVER(PMI_MSG_ERR_CODE_DRV_MSG_PARAM);
		return PMI_ERR(RET_PMI_MSG_USER_HDR_INFO);
	}

	/* for backward compatibility - take the payload size if the buffer size is not set */
	if (!p_ioctl_cmd->paylbufsize_byte)
		{p_ioctl_cmd->paylbufsize_byte = p_ioctl_cmd->paylsize_byte;}
	if ((p_ioctl_cmd->paylsize_byte > p_ioctl_cmd->paylbufsize_byte) ||
	    (p_ioctl_cmd->paylbufsize_byte & 0x1))
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: msg write - invalid buffer size (%s)"
			"(buffer size = %d, payload size = %d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device),
			((p_ioctl_cmd->paylbufsize_byte & 0x1) ? "16bit unaligned" : "aligned"),
			p_ioctl_cmd->paylbufsize_byte, p_ioctl_cmd->paylsize_byte));
		p_ioctl_cmd->ret_code = PMI_MSG_ERR_DRIVER(PMI_MSG_ERR_CODE_DRV_MSG_PARAM);
		return PMI_ERR(RET_PMI_MSG_BUFF_SIZE_INVAL);
	}

	p_cmd->hdr.msgid = p_ioctl_cmd->msgid;
	p_cmd->hdr.cntrl = p_ioctl_cmd->control;
	p_cmd->hdr.offset = (p_ioctl_cmd->offset & PMI_OFFSET_TX_OFF_MASK);
	p_cmd->hdr.length = p_ioctl_cmd->paylsize_byte;
	if (b_cpy_local == IFX_TRUE)
	{
		(void)pmios_memcpy(&p_cmd->payload[0], (char *)p_ioctl_cmd->ppayload, p_ioctl_cmd->paylbufsize_byte);
	}
	else
	{
		(void)pmios_cpy_from_user(&p_cmd->payload[0], (char *)p_ioctl_cmd->ppayload, p_ioctl_cmd->paylbufsize_byte);
	}

	DRV_PMI_LOCK_DEVICE_GET(p_device);
	if (DRV_PMI_MB_STATUS_GET(p_device) >= PMI_CMD_TRANSMIT_WINDOW)
	{
		retval = pmi_wait_for_mailbox(p_instance, p_device, PMI_CMD_TRANSMIT_WINDOW);
		if ((DRV_PMI_MB_STATUS_GET(p_device) >= PMI_CMD_TRANSMIT_WINDOW) || (retval < 0))
		{
#if DSL_PMI_ERROR_PRINT
			IFX_uint16_t tmp_mb_status = DRV_PMI_MB_STATUS_GET(p_device);
#endif

			DRV_PMI_MSG_PROT_CMD_WR_TOUT_SET(p_instance);

			DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
			DRV_PMI_MB_CMD_MSGID_RESET(p_device, DRV_PMI_DEVICE_NUM_GET(p_device),
				DRV_PMI_INST_NUM_GET(p_instance), 1);
			p_device->p_ackmsg_buffer = IFX_NULL;
			p_device->p_inst_ack = IFX_NULL;
			DRV_PMI_MB_STATUS_DEC(p_device, DRV_PMI_DEVICE_NUM_GET(p_device),
				DRV_PMI_INST_NUM_GET(p_instance));
			DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);
			DRV_PMI_LOCK_DEVICE_RELEASE(p_device);

			PMI_USR_ERR(PMI, ("msg write [%02d::%02d] - mailbox status error timeout"
				"( - reset MB_Status=%d, retval=%d)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_INST_NUM_GET(p_instance),
				tmp_mb_status, retval));
			p_ioctl_cmd->ret_code = PMI_MSG_ERR_DRIVER(PMI_MSG_ERR_CODE_DRV_TIMEOUT);
			return retval;
		}
	}

	/*
	   Mailbox is available (device lock owned)
	*/
	DRV_PMI_MSG_PROT_MB_STAT_WR_SET(p_instance, DRV_PMI_MB_STATUS_GET(p_device));
	DRV_PMI_MB_CMD_TAN_INC(p_device);
	PMI_PMSG_HDR_TAN_SET(&p_cmd->hdr, DRV_PMI_MB_CMD_TAN_GET(p_device));
	if (p_ioctl_cmd->offset & DSL_PMI_IOCTL_MSG_SEND_OFFSET_PAYL_U8)
		{p_cmd->hdr.offset |= PMI_OFFSET_TX_PAYL_U8;}

	p_instance->cmd_data.ack.hdr.msgid = 0;
	p_ioctl_cmd->control = p_cmd->hdr.cntrl;


	/* protect against polling thread and/or IRQ */
	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
	DRV_PMI_MB_CMD_MSGID_SET(p_device, p_cmd->hdr.msgid,
		DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_INST_NUM_GET(p_instance), p_cmd->hdr.cntrl);
	p_device->p_ackmsg_buffer = &p_instance->cmd_data.ack;
	p_device->p_inst_ack = p_instance;


	DRV_PMI_MSG_PROT_CMD_WAIT_FOR_WR_SET(p_instance);
	DRV_PMI_MSG_PROT_MSGID_SET(p_instance, p_cmd->hdr.msgid);
	DRV_PMI_MSG_PROT_TAN_SET(p_instance, p_cmd->hdr.cntrl);

	if ((retval =  dsl_pmi_dev_msg_write(p_device, p_cmd)) > 0)
	{
		DRV_PMI_MSG_PROT_CMD_WR_SET(p_instance);
#		if (DSL_PMI_SUPPORT_MSG_TIME == 1)
		pmi_msg_show(p_device, p_cmd, IFX_TRUE, p_device->msg_tstat.wr_time);
#		else
		pmi_msg_show(p_device, p_cmd, IFX_TRUE, 0);
#		endif

		DRV_PMI_MB_STATUS_INC(p_device, DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_INST_NUM_GET(p_instance));
		PMI_STAT_CMD_INC(p_device);
		DRV_PMI_DEV_MSG_CNT_SET(p_device, 0);

#		if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
		(void)pmi_periodic_thr_wakeup(p_device, 1);
#		endif
	}
	else
	{
		DRV_PMI_MSG_PROT_CMD_WR_SET(p_instance);
		p_ioctl_cmd->ret_code = PMI_MSG_ERR_DRIVER(PMI_MSG_ERR_CODE_DRV_INTERNAL);
		DRV_PMI_MB_CMD_MSGID_RESET(p_device, DRV_PMI_DEVICE_NUM_GET(p_device),
			DRV_PMI_INST_NUM_GET(p_instance), 1);
		p_device->p_ackmsg_buffer = IFX_NULL;
		p_device->p_inst_ack = IFX_NULL;
		PMI_STAT_CMD_ERR_INC(p_device);
	}
	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);
	DRV_PMI_LOCK_DEVICE_RELEASE(p_device);

	return (retval < 0) ? retval : IFX_SUCCESS;
}

/*
   Write a given device message to the device and wait for the ack.
*/
IFX_int_t drv_pmi_usr_msg_send(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_ioctl_dev_message_s *p_ioctl_cmd,
	struct dsl_pmi_ioctl_dev_message_s *p_ioctl_ack,
	IFX_boolean_t b_msg_payl_local)
{
	IFX_int_t retval = IFX_SUCCESS;

	if (g_dsl_pmi_exit_activ)
		{return PMI_ERR(RET_PMI_CFG_SHUTDOWN); }

	retval = drv_pmi_cmd_msg_write(p_instance, p_ioctl_cmd, b_msg_payl_local);
	if (retval < 0)
	{
		p_ioctl_ack->ret_code = p_ioctl_cmd->ret_code;
		p_ioctl_cmd->cntrl.nerror = retval;
		p_ioctl_ack->cntrl.nerror = PMI_ERR(RET_PMI_ERROR);

		DRV_PMI_MSG_PROT_IOCTL_LEAVE_SET(p_instance);
#		if (DSL_PMI_SUPPORT_MSG_PROT_TRACE == 1)
		if (retval != IFX_SUCCESS)
			{pmi_msg_prot_stat(p_instance, p_instance->p_device, -1);}
#		endif
		return retval;
	}

	retval = drv_pmi_ack_msg_read(p_instance, p_ioctl_ack, b_msg_payl_local);
	if (retval < 0)
	{
		p_ioctl_ack->cntrl.nerror = retval;
		DRV_PMI_MSG_PROT_IOCTL_LEAVE_SET(p_instance);
#		if (DSL_PMI_SUPPORT_MSG_PROT_TRACE == 1)
		if (retval != IFX_SUCCESS)
			{pmi_msg_prot_stat(p_instance, p_instance->p_device, -1);}
#		endif
		return retval;
	}
	DRV_PMI_MSG_PROT_IOCTL_LEAVE_SET(p_instance);

	return retval;
}

/*
   Read an event message from the instance FIFO
*/
IFX_int_t drv_pmi_evt_msg_read(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_ioctl_dev_message_s *p_ioctl_msg)
{
	IFX_int_t retval = IFX_SUCCESS, elemsize = 0, cp_size;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct pmi_user_evt_data_s *p_evt_data = p_instance->p_evt_data;
	struct pmi_fifo_msg_s *p_fifo_msg = IFX_NULL;
	struct pmi_dev_msg_s *p_msg = IFX_NULL;

	if (!p_evt_data)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: evt read - instance = %d, not enabled - config invalid" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_INST_NUM_GET(p_instance)));

		retval = PMI_ERR(RET_PMI_CFG_INVALID);
		goto PMI_EVT_MSG_READ_FIFO_ERR;
	}

	elemsize = pmi_next_fifo_elem_peek(p_evt_data, &p_fifo_msg);
	if (elemsize == 0)
	{
		if (DRV_PMI_DEVICE_IRQ_MODE_GET(p_device) == e_pmi_irq_mode_passiv_poll)
		{
			DRV_PMI_LOCK_DEVICE_GET(p_device);
			DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
			(void)pmi_dev_interrupt_process(p_device, PMI_HOST_REG_MSI_INT_STATUS_PMI);
			DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);
			DRV_PMI_LOCK_DEVICE_RELEASE(p_device);

			elemsize = pmi_next_fifo_elem_peek(p_evt_data, &p_fifo_msg);
		}
	}

	if (elemsize < 0)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d][%02d]: evt read - fifo peek failed (instance=%d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_evt_data->inst_num, DRV_PMI_INST_NUM_GET(p_instance)));

		retval = PMI_ERR(RET_PMI_INTERNAL);
		goto PMI_EVT_MSG_READ_FIFO_ERR;
	}

	if (elemsize < (IFX_int_t)(sizeof(struct pmi_fifo_msg_hdr_s) + sizeof(struct pmi_dev_msg_hdr_s)))
	{
		if (elemsize == 0)
		{
#			if (PMI_DRV_TEST_EVT_OVERFLOW == 1)
			if (fifo_full_flag != 0)
			{
				PMI_USR_ERR(PMI, ("PMI[%02d][%02d]: evt read - read 0 while fifo full (instance=%d)" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device), p_evt_data->inst_num,
					DRV_PMI_INST_NUM_GET(p_instance)));
			}
#			endif
			p_ioctl_msg->paylsize_byte = 0;
			return IFX_SUCCESS;
		}
		else
		{
			PMI_USR_ERR(PMI, ("PMI[%02d][%02d]: evt read - fifo peek invalid (instance=%d, to less data)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), p_evt_data->inst_num,
				DRV_PMI_INST_NUM_GET(p_instance)));

			retval = PMI_ERR(RET_PMI_INTERNAL);
			goto PMI_EVT_MSG_READ_CLEAR_FIFO;
		}
	}
	else
	{
		/*lint -e{826}*/
		p_msg = (struct pmi_dev_msg_s *)p_fifo_msg->data;
#		if (PMI_DRV_TEST_EVT_OVERFLOW == 1)
		PMI_INT_DBG(PMI, PMI_PRN_NORMAL,
			("<-- PMI[%02d][%02d]: evt read msgid = 0x%04X, TAN = 0x%04X, LEN = 0x%04X (tag = 0x%08X, recvt = 0x%X." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_evt_data->inst_num,
			p_msg->hdr.msgid, p_msg->hdr.cntrl, p_msg->hdr.length,
			p_fifo_msg->hdr.tag, p_fifo_msg->hdr.time));
		if (fifo_full_flag != 0)
			{fifo_full_flag--;}
#		endif
		cp_size = (p_msg->hdr.length & 0x1) ? p_msg->hdr.length + 1 : p_msg->hdr.length;
		if (elemsize != (IFX_int_t)(sizeof(struct pmi_fifo_msg_hdr_s) + sizeof(struct pmi_dev_msg_hdr_s) + cp_size) )
		{
			/* corrupted message */
			PMI_USR_ERR(PMI, ("PMI[%02d][%02d]: evt read - msg corrupted (instance=%d)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), p_evt_data->inst_num, DRV_PMI_INST_NUM_GET(p_instance)));

			retval = PMI_ERR(RET_PMI_INTERNAL);
			goto PMI_EVT_MSG_READ_CLEAR_FIFO;
		}
		else
		{
			if (!p_ioctl_msg->paylbufsize_byte)
				{p_ioctl_msg->paylbufsize_byte = p_ioctl_msg->paylsize_byte;}
			if (p_ioctl_msg->paylbufsize_byte < cp_size)
			{
				/* corrupted message */
				PMI_USR_ERR(PMI, ("PMI[%02d][%02d]: evt read - msg corrupted len (instance=%d)" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device), p_evt_data->inst_num, DRV_PMI_INST_NUM_GET(p_instance)));
				retval = PMI_ERR(RET_PMI_INTERNAL);
			}
			p_ioctl_msg->msgid = p_msg->hdr.msgid;
			p_ioctl_msg->control = p_msg->hdr.cntrl;
			p_ioctl_msg->offset  = p_msg->hdr.offset;
			p_ioctl_msg->ret_code = PMI_PMSG_RET_CODE_GET(p_msg);
			p_ioctl_msg->paylsize_byte = p_msg->hdr.length;
			/* ToDo: check length */
			(void)pmios_cpy_to_user((char *)p_ioctl_msg->ppayload, &p_msg->payload[0], cp_size);
			p_ioctl_msg->cntrl.nerror = IFX_SUCCESS;
			p_ioctl_msg->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_message_s);
		}
	}

PMI_EVT_MSG_READ_CLEAR_FIFO:
	DRV_PMI_LOCK_DEVICE_GET(p_device);
	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
	(void)pmios_vfifo_read_element(&p_evt_data->vfifo, (IFX_uint32_t *)&elemsize);
	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);
	DRV_PMI_LOCK_DEVICE_RELEASE(p_device);

	if (retval == IFX_SUCCESS)
		return IFX_SUCCESS;

PMI_EVT_MSG_READ_FIFO_ERR:
	/* ToDo: error - reset fifo */
	p_ioctl_msg->paylsize_byte = 0;
	return retval;
}

#if (DSL_PMI_SUPPORT_FLASH_PROGRAMMING == 1)

/* Send out a boot FW flash control - trigger FW to stard handover procedure
   !the ACK would be discarded - no user handling!

  !!! must be protected outside !!!
*/
PMI_STATIC IFX_int_t pmi_dwld_fw_fl_cmd_boot_flash_control_send(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint16_t control_type,
	IFX_uint16_t image_idx,
	IFX_uint_t image_size_byte,
	IFX_uint32_t address)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct vrx618_cmd_boot_flash_control_msg_s cmd;

	cmd.hdr.msgid = VRX618_CMD_BOOT_FLASH_CONTROL;
	cmd.hdr.cntrl = 0x00B0;
	cmd.hdr.offset = 0;
	cmd.hdr.length = sizeof(struct vrx618_cmd_boot_flash_control_s);
	cmd.payload.control_type = control_type;
	cmd.payload.image_idx = image_idx;
	cmd.payload.image_size_byte.Lsw = (image_size_byte & 0x0000FFFF);
	cmd.payload.image_size_byte.Msw = ((image_size_byte >> 16) & 0x0000FFFF);
	cmd.payload.address.Lsw = (address & 0x0000FFFF);
	cmd.payload.address.Msw = ((address >> 16) & 0x0000FFFF);

	DRV_PMI_MB_CMD_TAN_INC(p_device);
	PMI_PMSG_HDR_TAN_SET(&cmd.hdr, DRV_PMI_MB_CMD_TAN_GET(p_device));

	/* protect against polling thread and/or IRQ */
	DRV_PMI_MB_CMD_MSGID_SET(p_device, cmd.hdr.msgid,
		DRV_PMI_DEVICE_NUM_GET(p_device), 88, cmd.hdr.cntrl);
	p_device->p_ackmsg_buffer = IFX_NULL;
	if ((retval =  dsl_pmi_dev_msg_write(p_device, (struct pmi_dev_msg_s *)&cmd)) > 0)
	{
#		if (DSL_PMI_SUPPORT_MSG_TIME == 1)
		pmi_msg_show(p_device, (struct pmi_dev_msg_s *)&cmd, IFX_TRUE, p_device->msg_tstat.wr_time);
#		else
		pmi_msg_show(p_device, (struct pmi_dev_msg_s *)&cmd, IFX_TRUE, 0);
#		endif

		DRV_PMI_MB_STATUS_INC(p_device, DRV_PMI_DEVICE_NUM_GET(p_device), 88);
		PMI_STAT_CMD_INC(p_device);

#		if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
		(void)pmi_periodic_thr_wakeup(p_device, 1);
#		endif
	}
	else
	{
		DRV_PMI_MB_CMD_MSGID_RESET(p_device, DRV_PMI_DEVICE_NUM_GET(p_device), 88, 1);
		PMI_STAT_CMD_ERR_INC(p_device);
	}

	return (retval < 0) ? retval : IFX_SUCCESS;
}

/* Send out a boot FW flash buffer get

  !!! must be protected outside !!!
*/
PMI_STATIC IFX_int_t pmi_dwld_fw_fl_cmd_boot_flash_buffer_get_send(
	struct dsl_pmi_dev_context_s *p_device)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct vrx618_cmd_boot_flash_buffer_get_msg_s cmd;

	cmd.hdr.msgid = VRX618_CMD_BOOT_FLASH_BUFFER_GET;
	cmd.hdr.cntrl = 0x00B0;
	cmd.hdr.offset = 0;
	cmd.hdr.length = sizeof(struct vrx618_cmd_boot_flash_buffer_get_s);
	cmd.payload.num_read = sizeof(struct vrx618_ack_boot_flash_buffer_get_s);

	DRV_PMI_MB_CMD_TAN_INC(p_device);
	PMI_PMSG_HDR_TAN_SET(&cmd.hdr, DRV_PMI_MB_CMD_TAN_GET(p_device));

	/* protect against polling thread and/or IRQ */
	DRV_PMI_MB_CMD_MSGID_SET(p_device, cmd.hdr.msgid,
		DRV_PMI_DEVICE_NUM_GET(p_device), 88, cmd.hdr.cntrl);
	p_device->p_ackmsg_buffer = IFX_NULL;
	if ((retval =  dsl_pmi_dev_msg_write(p_device, (struct pmi_dev_msg_s *)&cmd)) > 0)
	{
		p_device->fw_fl_cntrl.e_fw_fl_state = e_pmi_fw_fl_state_ongoing;
#		if (DSL_PMI_SUPPORT_MSG_TIME == 1)
		pmi_msg_show(p_device, (struct pmi_dev_msg_s *)&cmd, IFX_TRUE, p_device->msg_tstat.wr_time);
#		else
		pmi_msg_show(p_device, (struct pmi_dev_msg_s *)&cmd, IFX_TRUE, 0);
#		endif

		DRV_PMI_MB_STATUS_INC(p_device, DRV_PMI_DEVICE_NUM_GET(p_device), 88);
		PMI_STAT_CMD_INC(p_device);

#		if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
		(void)pmi_periodic_thr_wakeup(p_device, 1);
#		endif
	}
	else
	{
		DRV_PMI_MB_CMD_MSGID_RESET(p_device, DRV_PMI_DEVICE_NUM_GET(p_device), 88, 1);
		PMI_STAT_CMD_ERR_INC(p_device);
	}

	return (retval < 0) ? retval : IFX_SUCCESS;
}

/* Request setup for a flash read operation */
#define PMI_SPI_FLASH_OP_RD	0
/* Request setup for a flash write operation */
#define PMI_SPI_FLASH_OP_WR	1

/* Flash Read from an address:
   The read location is selected by a file index (read a flash file).
   To read from a given address the index must be set to a default value */
#define PMI_SPI_FLASH_READ_IDX_ADDR_INDICATION	0x00FF

/**
 * entry function of flash load operation
 *
 * \remarks
 *    called per device
 */
PMI_STATIC IFX_int_t drv_pmi_fw_fl_process(
	IFX_uint_t dl_cntrl,
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint16_t image_idx,
	IFX_uint_t img_num,
	IFX_uint_t flash_file_size_byte)
{
	IFX_int_t retval = IFX_ERROR;
	IFX_uint_t wait_cnt = 0, sleep_cycle_time_ms = DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS;

	p_device->fw_fl_cntrl.e_fw_fl_state = e_pmi_fw_fl_state_init;

	wait_cnt = DSL_PMI_G_CFG_FW_INIT_TOUT_MS / sleep_cycle_time_ms;
	while (wait_cnt > 0)
	{
		if (DRV_PMI_DEVICE_IRQ_MODE_GET(p_device) == e_pmi_irq_mode_passiv_poll)
		{
			DRV_PMI_LOCK_DEVICE_GET(p_device);
			DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
			(void)pmi_dev_interrupt_process(p_device, 0xFFFFFFFF);
			DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);
			DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
		}

		DRV_PMI_LOCK_DEVICE_ACCESS_GET(p_device);
		if (DRV_PMI_FW_CNTRL_STATE_GET(p_device) == e_pmi_dwld_state_boot_init_done)
		{
			if (p_device->fw_fl_cntrl.e_fw_fl_state == e_pmi_fw_fl_state_init)
			{
				(void)pmi_dwld_fw_fl_cmd_boot_flash_buffer_get_send(p_device);
			}
			else if (p_device->fw_fl_cntrl.e_fw_fl_state == e_pmi_fw_fl_state_ongoing)
			{
				if (p_device->fw_fl_cntrl.e_fw_fl_valid == e_pmi_fw_fl_validity_positive)
				{
					retval = pmi_fw_flash_file_transfer_prepare(
							p_device,
							&(p_device->fw_fl_cntrl.buffer_cntrl));

					if (retval != IFX_SUCCESS)
					{
						p_device->fw_fl_cntrl.e_fw_fl_state = e_pmi_fw_fl_state_finished;
					}
					else
					{
						(void)pmi_dwld_fw_fl_cmd_boot_flash_control_send(
								p_device,
								PMI_SPI_FLASH_OP_WR,
								image_idx,
								flash_file_size_byte,
								0 /* unused on write op */);

						/* transfer data to handover buffer */
						retval = pmi_dwld_fw_fl_transfer(
								p_device,
								img_num);

						if (retval != IFX_SUCCESS)
						{
							p_device->fw_fl_cntrl.e_fw_fl_state = e_pmi_fw_fl_state_finished;
						}
						else
						{
							/* now wait for ACK_BOOT_FLASH_CONTROL */
							p_device->fw_fl_cntrl.e_fw_fl_state = e_pmi_fw_fl_state_transfered;
						}
					}
				}
				else
				{
					PMI_USR_ERR(PMI, ("PMI[%02d]: got invalid handover buffer data!" PMI_CRLF,
						 DRV_PMI_DEVICE_NUM_GET(p_device)));

					p_device->fw_fl_cntrl.e_fw_fl_state = e_pmi_fw_fl_state_finished;
					retval = PMI_ERR(RET_PMI_FW_FL_DATA_INVALID);
				}
			}
			else if (p_device->fw_fl_cntrl.e_fw_fl_state == e_pmi_fw_fl_state_finished)
			{
				DRV_PMI_LOCK_DEVICE_ACCESS_RELEASE(p_device);
				break;
			}
		}
		DRV_PMI_LOCK_DEVICE_ACCESS_RELEASE(p_device);

		p_device->b_msg_recv_evt_need_wakeup = IFX_TRUE;
		(void)pmios_evt_wait_timeout(
			&p_device->msg_recv_evt, sleep_cycle_time_ms, (IFX_int32_t*)IFX_NULL);
		p_device->b_msg_recv_evt_need_wakeup = IFX_FALSE;
		DRV_PMI_WAIT_COUNT_DEC(wait_cnt);
	}

	return retval;
}

PMI_STATIC IFX_int_t drv_pmi_fw_fl_mem_read_via_ioctl(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_mem_access_s *p_args)
{
	IFX_int_t retval = 0, cnt_32 = 0;
	IFX_uint_t buf_size_byte = 0, cp_size_32, remain_size_32;
	IFX_uint32_t tmpBuf;
	IFX_uint8_t* p_buf = IFX_NULL;
	IFX_uint32_t* p_user_buf = IFX_NULL;
#if (PMI_MEM_READ_TIME_MEASURE == 1)
	IFX_time_t enter_t, start_t, next_0_t, next_1_t;
	enter_t = pmios_elapsedtimeget_ms(0);
#endif

	PMI_USR_DBG(PMI, PMI_PRN_LOW,
		("PMI[%02d]: drv_pmi_fw_fl_mem_read_via_ioctl - dest addr=0x%08X, size_32=0x%X" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), p_args->mem_addr, p_args->datasize_32));

	if(p_args->datasize_32 > 1)
	{
		(void)drv_pmi_gtrans_buffer_lock(&p_buf, &buf_size_byte);
	}
	else
	{
		buf_size_byte = sizeof(IFX_uint32_t);
		p_buf  = (IFX_uint8_t *)&tmpBuf;
	}

	remain_size_32 = p_args->datasize_32;
	p_user_buf = (IFX_uint32_t *)p_args->pdata_32;
	while(remain_size_32 > 0)
	{
#		if (PMI_MEM_READ_TIME_MEASURE == 1)
		start_t = pmios_elapsedtimeget_ms(0);
#		endif

		cp_size_32 = (remain_size_32 > (buf_size_byte / sizeof(IFX_uint32_t))) ?
			(buf_size_byte / sizeof(IFX_uint32_t)) : remain_size_32;

		/* transfer data from handover buffer */
		retval = pmi_fw_flash_mem_read(
				p_device,
				&(p_device->fw_fl_cntrl.buffer_cntrl),
				cp_size_32,
				p_buf);

#		if (PMI_MEM_READ_TIME_MEASURE == 1)
		next_0_t = pmios_elapsedtimeget_ms(start_t);
#		endif

		(void)pmios_cpy_to_user((char *)p_user_buf, p_buf, sizeof(IFX_uint32_t) * cp_size_32);
		cnt_32 += cp_size_32;
		remain_size_32 -= cp_size_32;
		p_user_buf += cp_size_32;

#		if (PMI_MEM_READ_TIME_MEASURE == 1)
		next_1_t = pmios_elapsedtimeget_ms(start_t);
		PMIOS_PRINT_USR_DBG("drv_pmi_fw_fl_mem_read_via_ioctl: pmi_fw_flash_mem_read(.., %d, ...) - time = %d" PMI_CRLF,
			cp_size_32, next_0_t);
		PMIOS_PRINT_USR_DBG(
			"drv_pmi_fw_fl_mem_read_via_ioctl: pmi_fw_flash_mem_read + cpy_to_usr - time = %d" PMI_CRLF,
			next_1_t);
#		endif
	}

	if(p_args->datasize_32 > 1)
		{(void)drv_pmi_gtrans_buffer_release(&p_buf);}

	if(retval >= 0)
	{
		p_args->cntrl.nerror = IFX_SUCCESS;
		p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_mem_access_s);
	}

#	if (PMI_MEM_READ_TIME_MEASURE == 1)
	next_0_t = pmios_elapsedtimeget_ms(enter_t);
	PMIOS_PRINT_USR_DBG("drv_pmi_fw_fl_mem_read_via_ioctl: leave = %d (cnt_32 = %d)" PMI_CRLF,
		next_0_t, p_args->datasize_32);
#	endif
	return (retval >= 0) ? cnt_32 : retval;
}

/**
 * entry function of flash read operation
 *
 * \remarks
 *    called per device
 */
PMI_STATIC IFX_int_t drv_pmi_fw_fl_mem_read(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_mem_access_s *p_args,
	IFX_boolean_t b_internal,
	IFX_uint32_t address,
	IFX_uint_t size_byte,
	IFX_uint32_t *p_data)
{
	IFX_int_t retval = IFX_ERROR;
	IFX_uint_t wait_cnt = 0, sleep_cycle_time_ms = DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS;

	DRV_PMI_LOCK_DEVICE_ACCESS_GET(p_device);
	if (DRV_PMI_DEVICE_STATE_GET(p_device) < e_dsl_pmi_device_cfg_state_dev_up ||
	    DRV_PMI_FW_CNTRL_STATE_GET(p_device) < e_pmi_dwld_state_boot_init_done)
	{
		DRV_PMI_LOCK_DEVICE_ACCESS_RELEASE(p_device);
		return PMI_ERR(RET_PMI_OP_STATE_DEV);
	}
	DRV_PMI_LOCK_DEVICE_ACCESS_RELEASE(p_device);

	p_device->fw_fl_cntrl.e_fw_fl_state = e_pmi_fw_fl_state_init;

	wait_cnt = DSL_PMI_G_CFG_FW_INIT_TOUT_MS / sleep_cycle_time_ms;
	while (wait_cnt > 0)
	{
		if (DRV_PMI_DEVICE_IRQ_MODE_GET(p_device) == e_pmi_irq_mode_passiv_poll)
		{
			DRV_PMI_LOCK_DEVICE_GET(p_device);
			DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
			(void)pmi_dev_interrupt_process(p_device, 0xFFFFFFFF);
			DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);
			DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
		}

		DRV_PMI_LOCK_DEVICE_ACCESS_GET(p_device);
		if (p_device->fw_fl_cntrl.e_fw_fl_state == e_pmi_fw_fl_state_init)
		{
			(void)pmi_dwld_fw_fl_cmd_boot_flash_buffer_get_send(p_device);
		}
		else if (p_device->fw_fl_cntrl.e_fw_fl_state == e_pmi_fw_fl_state_ongoing)
		{
			if (p_device->fw_fl_cntrl.e_fw_fl_valid == e_pmi_fw_fl_validity_positive)
			{
				retval = pmi_fw_flash_file_transfer_prepare(
						p_device,
						&(p_device->fw_fl_cntrl.buffer_cntrl));

				if (retval != IFX_SUCCESS)
				{
					p_device->fw_fl_cntrl.e_fw_fl_state = e_pmi_fw_fl_state_finished;
				}
				else
				{
					if (b_internal)
					{
					(	void)pmi_dwld_fw_fl_cmd_boot_flash_control_send(
								p_device,
								PMI_SPI_FLASH_OP_RD,
								PMI_SPI_FLASH_READ_IDX_ADDR_INDICATION,
								size_byte,
								address);

						/* transfer data from handover buffer */
						retval = pmi_fw_flash_mem_read(
								p_device,
								&(p_device->fw_fl_cntrl.buffer_cntrl),
								size_byte,
								(IFX_uint8_t *)p_data);
					}
					/* handle IOctl */
					else
					{
						(void)pmi_dwld_fw_fl_cmd_boot_flash_control_send(
								p_device,
								PMI_SPI_FLASH_OP_RD,
								PMI_SPI_FLASH_READ_IDX_ADDR_INDICATION,
								p_args->datasize_32,
								p_args->mem_addr);

						retval = drv_pmi_fw_fl_mem_read_via_ioctl(
								p_device,
								p_args);
					}

					if (retval >= IFX_SUCCESS)
					{
						p_device->fw_fl_cntrl.e_fw_fl_state = e_pmi_fw_fl_state_finished;
					}
					else
					{
						/* now wait for ACK_BOOT_FLASH_CONTROL */
						p_device->fw_fl_cntrl.e_fw_fl_state = e_pmi_fw_fl_state_transfered;
					}
				}
			}
			else
			{
				PMI_USR_ERR(PMI, ("PMI[%02d]: got invalid handover buffer data!" PMI_CRLF,
					 DRV_PMI_DEVICE_NUM_GET(p_device)));

				p_device->fw_fl_cntrl.e_fw_fl_state = e_pmi_fw_fl_state_finished;
				retval = PMI_ERR(RET_PMI_FW_FL_DATA_INVALID);
			}
		}
		else if (p_device->fw_fl_cntrl.e_fw_fl_state == e_pmi_fw_fl_state_finished)
		{
			DRV_PMI_LOCK_DEVICE_ACCESS_RELEASE(p_device);
			break;
		}
		DRV_PMI_LOCK_DEVICE_ACCESS_RELEASE(p_device);

		p_device->b_msg_recv_evt_need_wakeup = IFX_TRUE;
		(void)pmios_evt_wait_timeout(
			&p_device->msg_recv_evt, sleep_cycle_time_ms, (IFX_int32_t*)IFX_NULL);
		p_device->b_msg_recv_evt_need_wakeup = IFX_FALSE;
		DRV_PMI_WAIT_COUNT_DEC(wait_cnt);
	}

	return retval;
}

#endif /* #if (DSL_PMI_SUPPORT_FLASH_PROGRAMMING == 1) */

IFX_int_t drv_pmi_dev_flash_mem_read(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_mem_access_s *p_args)
{
#if (DSL_PMI_SUPPORT_FLASH_PROGRAMMING == 1)
	DRV_PMI_DEVICE_STATE_CHECK_EXIT_LE(p_device, e_dsl_pmi_device_cfg_state_dev_init);

	/* if (Address + Size > 24Bit Max Address) -> leave with error RET_PMI_INVAL_ARGS */
	if (p_args->datasize_32 + p_args->mem_addr > 0x01000000)
		return PMI_ERR(RET_PMI_INVAL_ARGS);

	return drv_pmi_fw_fl_mem_read(p_device, p_args, IFX_FALSE, 0, 0, IFX_NULL);
#else
	p_args->cntrl.nerror = IFX_ERROR;
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif /* #if (DSL_PMI_SUPPORT_FLASH_PROGRAMMING == 1) */
}

/*
   Firmware download.
	- load the FW file if the given image buffer is NULL
   - set and check the new FW image
   - Check state and reset the device.
   - Upload the image (initial pages)
   - Start the device
   - Bootup sequence:
     - process page requests (if required)
     - wait for  (P0)
     - wait for  (P1)
     - wait for  (PP32)
   - Register FW dependent features

*/
IFX_int_t drv_pmi_fw_download(
	IFX_uint_t dl_cntrl,
	IFX_uint32_t *p_dev_mask,
	IFX_uint8_t *p_fw_image_data,
	IFX_uint_t fw_image_size_byte,
	IFX_uint8_t *p_flash_fw_image_data,
	IFX_uint_t flash_fw_image_size_byte,
	IFX_char_t *p_fw_file_name)
{
	IFX_int_t retval = IFX_SUCCESS, i;
	IFX_uint_t wait_cnt = 0, sleep_cycle_time_ms = DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS;
	IFX_uint32_t work_mask, tmp_mask = 0, failed_mask = 0;
	IFX_uint_t img_num = PMI_DEF_IMAGE_NUM;
	enum dsl_pmi_device_cfg_state_e curr_state;
	struct dsl_pmi_dev_context_s *p_device = IFX_NULL;

	if (p_dev_mask == IFX_NULL)
	{
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	dl_cntrl |= (DSL_PMI_G_CFG_FWDL_CNTRL & DSL_PMI_IOCTL_FW_DL_CNTRL_ALL);

	if ((retval = pmi_dwld_image_setup(
		(IFX_uint8_t)img_num, dl_cntrl, p_fw_image_data,
		fw_image_size_byte, p_fw_file_name, IFX_TRUE)) != IFX_SUCCESS)
	{
		return retval;
	}

	if (p_flash_fw_image_data != IFX_NULL)
	{
		if ((retval = pmi_dwld_image_setup(
			PMI_FW_FL_IMAGE_NUM, dl_cntrl, p_flash_fw_image_data,
			flash_fw_image_size_byte, p_fw_file_name, IFX_TRUE)) != IFX_SUCCESS)
		{
			return retval;
		}
	}

	tmp_mask = dsl_pmi_glb_dev_mask;
	(void)pmi_dev_pcieif_mask_get(&tmp_mask, IFX_NULL);

	failed_mask = (*p_dev_mask & ~tmp_mask);
	work_mask = *p_dev_mask & tmp_mask;
	if (!work_mask)
	{
		PMI_USR_ERR(PMI,
			("Download - reset, no remaining devices (failed = 0x%08X)" PMI_CRLF,
				failed_mask));
		goto DRV_PMI_FW_DOWNLOAD_END;
	}

	tmp_mask = work_mask;
	PMI_USR_DBG(PMI, PMI_PRN_HIGH,
		("Download - selected devices = 0x%08X (deselect = 0x%08X)" PMI_CRLF,
			work_mask, failed_mask));

	/*
	   Reset selected devices
	*/
	if (dl_cntrl & DSL_PMI_IOCTL_FW_DL_RST_SKIP)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("Download - skip reset (selected devices = 0x%08X)" PMI_CRLF,
			work_mask));
	}
	else
	{
		PMI_USR_DBG(PMI, PMI_PRN_NORMAL,
			("Download - reset selected devices = 0x%08X" PMI_CRLF, tmp_mask));
		if ((retval = drv_pmi_dev_reset(&tmp_mask, 0, e_dsl_pmi_reset)) != IFX_SUCCESS)
		{
			PMI_USR_ERR(PMI, ("Download - reset failed for 0x%08X" PMI_CRLF, tmp_mask));
			failed_mask |= tmp_mask;
			work_mask &= ~tmp_mask;
		}
	}

	/*
	   Upload FW image to selected devices
	*/
	if (!work_mask)
	{
		PMI_USR_ERR(PMI, ("Download - transfere, no remaining devices (failed = 0x%08X)" PMI_CRLF,
			failed_mask));
		goto DRV_PMI_FW_DOWNLOAD_END;
	}
	tmp_mask = work_mask;
	PMI_USR_DBG(PMI, PMI_PRN_NORMAL,
		("Download - transfer image to selected devices(mask=0x%08X)" PMI_CRLF, tmp_mask));
	for (i = 0; i < DSL_PMI_G_CFG_USED_DEVS; i++)
	{
		IFX_int_t tmp;

		if (!(tmp_mask & (0x1 << i)))
			{continue;}

		if (!p_dsl_pmi_drv_dev_context[i])
			{continue;}

		p_device = p_dsl_pmi_drv_dev_context[i];
		if (DRV_PMI_DEVICE_STATE_CHECK_LE(p_device, e_dsl_pmi_device_cfg_state_drv_init))
		{
			PMI_USR_ERR(PMI, ("Download[%02d] - invalid device state (%d)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), DRV_PMI_DEVICE_STATE_GET(p_device)));
			if (!retval)
				{retval =  PMI_ERR(RET_PMI_OP_STATE_DEV);}
			continue;
		}

		PMI_USR_DBG(PMI, PMI_PRN_NORMAL,
			("Download[%02d] - image load start" PMI_CRLF, DRV_PMI_DEVICE_NUM_GET(p_device)));
		if ((tmp = pmi_dwld_image_load(p_device, (IFX_uint8_t)img_num)) != IFX_SUCCESS)
		{
			PMI_USR_ERR(PMI, ("Download[%02d] - image load failed, retval = %d" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), tmp));

			PMI_STAT_DL_ERR_INC(p_device);
			if (!retval)
				retval =  tmp;
			continue;
		}
		p_device->fw_cntrl.img_num = img_num;
		DRV_PMI_FW_CNTRL_STATE_SET(p_device, e_pmi_dwld_state_init_load_done);
		tmp_mask &= ~((IFX_uint32_t)(0x1 << i));
	}
	failed_mask |= tmp_mask;
	work_mask &= ~tmp_mask;
	if (!work_mask)
	{
		PMI_USR_ERR(PMI, ("Download - dev start, no remaining devices (failed = 0x%08X)" PMI_CRLF,
			failed_mask));
		goto DRV_PMI_FW_DOWNLOAD_END;
	}
	tmp_mask = work_mask;

	if (dl_cntrl & DSL_PMI_IOCTL_FW_DL_DEV_START_SKIP)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("Download - skip device start (selected devices = 0x%08X)" PMI_CRLF,
			work_mask));
		goto DRV_PMI_FW_DOWNLOAD_END;
	}

	/*
	   Start all selected devices
	*/
	for (i = 0; i < DSL_PMI_G_CFG_USED_DEVS; i++)
	{
		IFX_int_t tmp;

		if (!(tmp_mask & (0x1 << i)))
			{continue;}

		if (!p_dsl_pmi_drv_dev_context[i])
			{continue;}

		p_device = p_dsl_pmi_drv_dev_context[i];
		DRV_PMI_LOCK_DEVICE_ACCESS_GET(p_device);
		if ((tmp = pmi_dwld_device_start(p_device, (IFX_uint8_t)img_num)) != IFX_SUCCESS)
		{
			PMI_STAT_DL_ERR_INC(p_device);
			DRV_PMI_LOCK_DEVICE_ACCESS_RELEASE(p_device);
			if (!retval)
				{retval = tmp;}
			continue;
		}
		DRV_PMI_LOCK_DEVICE_ACCESS_RELEASE(p_device);
		tmp_mask &= ~((IFX_uint32_t)(0x1 << i));
	}
	failed_mask |= tmp_mask;
	work_mask &= ~tmp_mask;

	if (!work_mask)
	{
		PMI_USR_ERR(PMI, ("Download - dev response, no remaining devices (failed = 0x%08X)" PMI_CRLF, failed_mask));
		goto DRV_PMI_FW_DOWNLOAD_END;
	}
	tmp_mask = work_mask;

	/*
	   Check responsce for all selected devices
	*/
	wait_cnt = (IFX_uint_t)(DSL_PMI_G_CFG_FW_INIT_TOUT_MS /
		(sleep_cycle_time_ms > 0) ? sleep_cycle_time_ms : DSL_PMI_SLEEP_CYCLE_TIME_MS);
	while ((wait_cnt > 0) && (tmp_mask))
	{
		struct dsl_pmi_dev_context_s *p_tmp = IFX_NULL;

		for (i = 0; i < DSL_PMI_G_CFG_USED_DEVS; i++)
		{
			if (!(tmp_mask & (0x1 << i)))
				{continue;}

			if (!p_dsl_pmi_drv_dev_context[i])
				{continue;}

			p_device = p_dsl_pmi_drv_dev_context[i];
			DRV_PMI_LOCK_DEVICE_ACCESS_GET(p_device);
			curr_state = DRV_PMI_DEVICE_STATE_GET(p_device);
			if (curr_state < e_dsl_pmi_device_cfg_state_dev_run)
			{
				(void)pmi_device_state_update(p_device, &curr_state);
				if ((curr_state == e_dsl_pmi_device_cfg_state_dev_run) ||
				    (curr_state == e_dsl_pmi_device_cfg_state_dev_op))
					{DRV_PMI_DEVICE_STATE_SET(p_device, curr_state);}
			}
			DRV_PMI_LOCK_DEVICE_ACCESS_RELEASE(p_device);

			if (DRV_PMI_DEVICE_IRQ_MODE_GET(p_device) == e_pmi_irq_mode_passiv_poll)
			{
				DRV_PMI_LOCK_DEVICE_GET(p_device);
				DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
				(void)pmi_dev_interrupt_process(p_device, 0xFFFFFFFF);
				DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);
				DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
			}

			DRV_PMI_LOCK_DEVICE_ACCESS_GET(p_device);
			if (DRV_PMI_FW_CNTRL_STATE_GET(p_device) == e_pmi_dwld_state_boot_init_done)
			{
				if (dl_cntrl & DSL_PMI_IOCTL_FW_DL_BOOT_INIT_REACH)
				{
					DRV_PMI_LOCK_DEVICE_ACCESS_RELEASE(p_device);
					tmp_mask &= ~((IFX_uint32_t)(0x1 << i));
					continue;
				}
				else if (p_flash_fw_image_data != IFX_NULL)
				{
					DRV_PMI_LOCK_DEVICE_ACCESS_RELEASE(p_device);

#				if (DSL_PMI_SUPPORT_FLASH_PROGRAMMING == 1)
					retval = drv_pmi_fw_fl_process(
							dl_cntrl,
							p_device,
							0, /* default image index */
							PMI_FW_FL_IMAGE_NUM,
							flash_fw_image_size_byte);

					if (retval != IFX_SUCCESS)
						{failed_mask |= ((IFX_uint32_t)(0x1 << i));}

					/* ignore failure - remove from dev mask anyway */
					tmp_mask &= ~((IFX_uint32_t)(0x1 << i));
#				else
					retval = PMI_ERR(RET_PMI_NOT_BUILT_IN);
					failed_mask |= ((IFX_uint32_t)(0x1 << i));
#				endif

					continue;
				}

				retval = pmi_dwld_cmd_boot_fw_start_send(
					p_device, pmi_dwld_image_bootup_seq_get(p_device, (IFX_uint8_t)img_num));
			}
			DRV_PMI_LOCK_DEVICE_ACCESS_RELEASE(p_device);

			if (DRV_PMI_DEVICE_STATE_CHECK_EQ(p_device, e_dsl_pmi_device_cfg_state_dev_op))
			{
				PMI_STAT_DL_INC(p_device);
				tmp_mask &= ~((IFX_uint32_t)(0x1 << i));
			}
			else
			{
				p_tmp = p_device;
			}
		}

		if (tmp_mask)
		{
			if (p_tmp)
			{
				p_tmp->b_msg_recv_evt_need_wakeup = IFX_TRUE;
				(void)pmios_evt_wait_timeout(
					&p_tmp->msg_recv_evt, sleep_cycle_time_ms, (IFX_int32_t*)IFX_NULL);
				p_tmp->b_msg_recv_evt_need_wakeup = IFX_FALSE;
			}
			DRV_PMI_WAIT_COUNT_DEC(wait_cnt);
		}
	}
	failed_mask |= tmp_mask;
	work_mask &= ~tmp_mask;

	if (tmp_mask)
	{
		PMI_USR_ERR(PMI, ("download - no response from selected devices = 0x%08X" PMI_CRLF, tmp_mask));
		if (!retval) {retval = PMI_ERR(RET_PMI_DL_NO_RESPONSE);}
		goto DRV_PMI_FW_DOWNLOAD_END;
	}

DRV_PMI_FW_DOWNLOAD_END:

	if (failed_mask)
	{
		PMI_USR_ERR(PMI,
			("%s - with error, requested = 0x%08X, failed = 0x%08X" PMI_CRLF,
			 p_flash_fw_image_data != IFX_NULL ? "FW Flash Load" : "Regular FW Download",
			*p_dev_mask, failed_mask));
		tmp_mask = failed_mask;
		for (i = 0; i < DSL_PMI_G_CFG_USED_DEVS; i++)
		{
			if (!(tmp_mask & (0x1 << i)))
				{continue;}

			if (!p_dsl_pmi_drv_dev_context[i])
				{continue;}

			p_device = p_dsl_pmi_drv_dev_context[i];
			PMI_USR_ERR(PMI, ("PMI[%02d]: %s - dev_state=%d, dl_state=%d" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device),
				p_flash_fw_image_data != IFX_NULL ? "FW Flash Load" : "Regular FW Download",
				DRV_PMI_DEVICE_STATE_GET(p_device),
				DRV_PMI_FW_CNTRL_STATE_GET(p_device)));
		}
	}
	else
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("%s - done, selected = 0x%08X" PMI_CRLF,
			 p_flash_fw_image_data != IFX_NULL ? "FW Flash Load" : "Regular FW Download",
			*p_dev_mask));
	}

	/* check use count --> release */
	/* (void)pmi_dwld_image_release(img_num); */
	*p_dev_mask = failed_mask;

	(void)pmi_fw_dependent_features_enable(*p_dev_mask);

	return retval;
}

/*
   Poll for interrupts (passiv polling).
*/
IFX_int_t drv_pmi_process_irq_poll_passiv(void)
{
	return pmi_process_irq_poll(p_pmi_passiv_poll_list, IFX_NULL);
}

/**
   Stop PMI IRQ poll thread (active IRQ polling).
*/
IFX_int_t drv_pmi_irqpoll_thr_stop(
	IFX_int_t thr_num)
{
#if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
	if (thr_num < DRV_PMI_N_PERIODIC_THREADS)
	{
		if (pmios_thr_ctrl_irq[thr_num].bValid == IFX_TRUE)
		{
			(void)pmios_thr_delete(&pmios_thr_ctrl_irq[thr_num], PMIOS_THREAD_DELETE_WAIT_FOREVER);
			(void)pmios_evt_delete(&pmi_periodic_thr_data[thr_num].evt_wakeup);
		}
	}

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

/**
   Stop PMI IRQ poll thread (active IRQ polling).
*/
IFX_int_t drv_pmi_irqpoll_thr_shutdown(
	IFX_int_t thr_num)
{
#if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
	if (thr_num < DRV_PMI_N_PERIODIC_THREADS)
	{
		if (pmios_thr_ctrl_irq[thr_num].bValid == IFX_TRUE)
		{
			PMI_USR_DBG(PMI, PMI_PRN_HIGH,
				("PMI[--]: shutdown polling thread[%02d]" PMI_CRLF, thr_num));
			if (pmios_thr_shutdown(&pmios_thr_ctrl_irq[thr_num],
				(DSL_PMI_G_CFG_MSG_TOUT_MS * 2)) != IFX_SUCCESS)
			{
				PMI_USR_DBG(PMI, PMI_PRN_HIGH,
					("PMI[--]: delete polling thread[%02d]" PMI_CRLF, thr_num));
				(void)pmios_thr_delete(&pmios_thr_ctrl_irq[thr_num], DSL_PMI_G_CFG_MSG_TOUT_MS);
			}
			(void)pmios_evt_delete(&pmi_periodic_thr_data[thr_num].evt_wakeup);
		}
	}

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}



/**
   Handles interrupts on IRQ level (multiple IVE chips can be assigned).

\param
   p_device_list  list of IVE device data

\return
   Number of processed interrupts for this device
*/
IFX_int_t drv_pmi_process_irq_isr(
	struct dsl_pmi_dev_context_s *p_device_list)
{
#if (DSL_PMI_SUPPORT_IRQ == 1)
	IFX_int_t int_cnt = 0;
	struct dsl_pmi_dev_context_s *p_device = p_device_list;

	while(p_device)
	{
		if ((DRV_PMI_DEVICE_STATE_CHECK_EG(p_device, e_dsl_pmi_device_cfg_state_dev_run)) &&
		    (DRV_PMI_DEVICE_STATE_CHECK_EL(p_device, e_dsl_pmi_device_cfg_state_dev_op)))
		{
			(void)pmi_dev_interrupt_process(p_device, 0xFFFFFFFF);
		}
		p_device = p_device->p_next_dev;
	}

	return int_cnt;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

/* Insert the message direct to the user FIFO (no processing) */
#define DRV_PMI_DBG_EVT_INS_CTRL_NO_PROCESS	0
/* Insert the message and do the driver event processing */
#define DRV_PMI_DBG_EVT_INS_CTRL_PROCESS	1

/* For testing - allows to insert a event message
*/
IFX_int_t drv_pmi_dbg_evt_ins_insert(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_evt_msg,
	IFX_uint_t ins_ctrl)
{
#if (DSL_PMI_SUPPORT_EVT_INSERT == 1)
	IFX_uint_t i;

	if (PMI_PMSG_CNTRL_IS_EVT(p_evt_msg))
	{
		DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
		PMI_STAT_EVT_EXT_INSERT_INC(p_device);
		if (ins_ctrl == DRV_PMI_DBG_EVT_INS_CTRL_PROCESS)
		{
			(void)pmi_msg_read__evt_process(p_device, p_evt_msg, IFX_TRUE);
		}
		else
		{
			/* b_cmd=true --> mark inserted event */
#			if (DSL_PMI_SUPPORT_MSG_TIME == 1)
			pmi_msg_show(p_device, p_evt_msg, IFX_TRUE, pmios_elapsedtimeget_ms(0));
#			else
			pmi_msg_show(p_device, p_evt_msg, IFX_TRUE, 0);
#			endif
			(void)pmi_msg_evt_distribute(p_device, p_evt_msg);
		}
		DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);

		return IFX_SUCCESS;
	}

	PMI_USR_DBG(PMI, PMI_PRN_NORMAL,
		("[%02d] dbg_evt_ins_insert: failed msg: 0x%04X 0x%04X 0x%04X 0x%04X -",
			DRV_PMI_DEVICE_NUM_GET(p_device),
			p_evt_msg->hdr.msgid, p_evt_msg->hdr.cntrl,
			p_evt_msg->hdr.offset, p_evt_msg->hdr.length));

	for (i = 0; i < (IFX_uint_t)(p_evt_msg->hdr.length & 0x3FFF)/2; i++)
	{
		PMI_USR_DBG(PMI, PMI_PRN_NORMAL,(" 0x%04X", p_evt_msg->payload[i]));
	}
	PMI_USR_DBG(PMI, PMI_PRN_NORMAL, (PMI_CRLF));

	/* ToDo check return error */
	return IFX_SUCCESS /* return PMI_ERR(RET_PMI_INVAL_ARGS) */;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

IFX_int_t drv_pmi_cb_acc_ret_code_map(
	const IFX_int_t dp_ret,
	const IFX_int_t retval)
{
	if (dp_ret == 0)
		{return IFX_SUCCESS;}

#if (DSL_PMI_SUPPORT_DP_ACCESS == 1)
#	if defined(DSL_GFAST_CB_ERR_NOT_REGISTERED)
	if (dp_ret == DSL_GFAST_CB_ERR_NOT_REGISTERED)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}
#	endif
#	if defined(DSL_GFAST_DP_OP_ERR_UNKNOWN)
	if (dp_ret == DSL_GFAST_DP_OP_ERR_UNKNOWN)
		{return PMI_ERR(RET_PMI_CB_DP_OP_UNKNOWN);}
#	endif
#	if defined(DSL_GFAST_PMI_OP_ERR_UNKNOWN)
	if (dp_ret == DSL_GFAST_PMI_OP_ERR_UNKNOWN)
		{return PMI_ERR(RET_PMI_CB_PMI_OP_UNKNOWN);}
#	endif
#	if defined(DSL_GFAST_DP_OP_ERR_FATAL)
	if (dp_ret == DSL_GFAST_DP_OP_ERR_FATAL)
		{return PMI_ERR(RET_PMI_DP_ACC_OP_FATAL);}
#	endif
#	if defined(DSL_GFAST_DP_OP_RECOVERY_REQU)
	if (dp_ret == DSL_GFAST_DP_OP_RECOVERY_REQU)
		{return PMI_ERR(RET_PMI_DP_ACC_OP_RECOVERY_REQ);}
#	endif

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

IFX_int_t drv_pmi_cb_drr_acc_ret_code_map(
	const IFX_int_t drr_ret,
	const IFX_int_t retval)
{
	if (drr_ret == 0)
		{return IFX_SUCCESS;}

#if (DSL_PMI_SUPPORT_DRR_ACCESS == 1)
	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

/* Device configuration cleanup */
IFX_int_t drv_pmi_device_cfg_reset(
	struct dsl_pmi_dev_context_s *p_device)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_int_t dev_num = DRV_PMI_DEVICE_NUM_GET(p_device);

	/* Detect if device is master and if there is a slave running*/
	if (DRV_PMI_BND_TYPE_ISMASTER(p_device) &&
		DRV_PMI_BND_RDEV_GET(p_device))
	{
		if (DRV_PMI_DEVICE_STATE_CHECK_GR(DRV_PMI_BND_RDEV_GET(p_device),
			e_dsl_pmi_device_cfg_state_drv_init))
		{
			PMI_USR_ERR(PMI,
				("PMI[%02d]: device_cfg_reset - cannot clean master while slave is still running" PMI_CRLF,
				dev_num));
			return PMI_ERR(RET_PMI_CFG_STATE);
		}
	}
	/* Only cleanup if device is past drv_init state */
	if (DRV_PMI_DEVICE_STATE_CHECK_GR(p_device, e_dsl_pmi_device_cfg_state_drv_init))
	{
		DRV_PMI_LOCK_DEVICE_GET(p_device);
		switch (DRV_PMI_DEVICE_IRQ_MODE_GET(p_device))
		{
		case e_pmi_irq_mode_passiv_poll:
			(void)pmi_device_remove_of_list(&p_pmi_passiv_poll_list, dev_num);
			break;

		case e_pmi_irq_mode_active_poll:
			(void)pmi_device_remove_of_list(
				&pmi_periodic_thr_data[p_device->thr_num].p_device_list, dev_num);
			break;
#		if (DSL_PMI_HAVE_PCIE_MODE == 1) && (DSL_PMI_SUPPORT_IRQ == 1)
		case e_pmi_irq_mode_interrupt:
		{
			struct dsl_pmi_dev_context_s *p_device_list = IFX_NULL;
			/*ToDo when IRQ support: unregister IRQ for the device before removal*/
			pmi_irq_device_list_get(p_device->irq_num, &p_device_list);
			(void)pmi_device_remove_of_list(&p_device_list, dev_num);
			break;
		}
#		endif
		default:
			PMI_USR_ERR(PMI, ("PMI[%02d]: device_cfg_reset - invalid IRQ mode = %d" PMI_CRLF,
				dev_num, DRV_PMI_DEVICE_IRQ_MODE_GET(p_device)));
			return PMI_ERR(RET_PMI_INTERNAL);
		}
		retval = pmi_dev_cfg_cleanup(p_device);
		DRV_PMI_DEV_IF_STATE_SET(&p_device->dev_if, e_dsl_pmi_if_down);
		DRV_PMI_DEVICE_STATE_SET(p_device, e_dsl_pmi_device_cfg_state_drv_init);
		DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
	}
	return retval;
}

IFX_int_t drv_pmi_dev_state_ooo_all(
	IFX_int_t b_ooo)
{
	IFX_int_t dev_num, retval = IFX_SUCCESS, tmp;
	enum dsl_pmi_device_cfg_state_e e_dest_state;
	struct dsl_pmi_dev_context_s *p_device = IFX_NULL;

	e_dest_state = b_ooo ?
		e_dsl_pmi_device_cfg_state_dev_ooo : e_dsl_pmi_device_cfg_state_drv_init;

	/*
	   Set two device loops to not isolate slave devices
	*/

	/* Slave loop */
	for (dev_num = 0; dev_num < DSL_PMI_G_CFG_USED_DEVS; dev_num++)
	{
		if (!p_dsl_pmi_drv_dev_context[dev_num])
			{continue;}
		p_device = p_dsl_pmi_drv_dev_context[dev_num];
		if (!DRV_PMI_BND_TYPE_ISSLAVE(p_device) ||
		    DRV_PMI_DEVICE_STATE_CHECK_EQ(p_device, e_dsl_pmi_device_cfg_state_initial))
			{continue;}
		if (DRV_PMI_DEVICE_STATE_GET(p_device) == e_dest_state)
			{continue;}

		if (e_dest_state == e_dsl_pmi_device_cfg_state_dev_ooo)
		{
			tmp = drv_pmi_device_cfg_reset(p_device);
			retval = (retval == IFX_SUCCESS) ? tmp : retval;
		}
		DRV_PMI_DEVICE_STATE_SET(p_device, e_dest_state);
	}
	/* Master loop */
	for (dev_num = 0; dev_num < DSL_PMI_G_CFG_USED_DEVS; dev_num++)
	{
		if (!p_dsl_pmi_drv_dev_context[dev_num])
			{continue;}
		p_device = p_dsl_pmi_drv_dev_context[dev_num];

		if (DRV_PMI_BND_TYPE_ISSLAVE(p_device) ||
		    DRV_PMI_DEVICE_STATE_CHECK_EQ(p_device, e_dsl_pmi_device_cfg_state_initial))
			{continue;}
		if (DRV_PMI_DEVICE_STATE_GET(p_device) == e_dest_state)
			{continue;}

		if (e_dest_state == e_dsl_pmi_device_cfg_state_dev_ooo)
		{
			tmp = drv_pmi_device_cfg_reset(p_device);
			retval = (retval == IFX_SUCCESS) ? tmp : retval;
		}
		DRV_PMI_DEVICE_STATE_SET(p_device, e_dest_state);
	}

	return retval;
}

IFX_void_t drv_pmi_dev_wakeup_all(void)
{
	IFX_int_t dev_num;
	struct dsl_pmi_dev_context_s *p_device = IFX_NULL;

	for (dev_num = 0; dev_num < DSL_PMI_G_CFG_USED_DEVS; dev_num++)
	{
		if (!p_dsl_pmi_drv_dev_context[dev_num])
			{continue;}
		p_device = p_dsl_pmi_drv_dev_context[dev_num];

		/* wakeup waiting cmd/ack user */
		pmi_dev_wakeup_user(p_device, 1);

		/* wakeup evt user */
		if (p_device->p_evtlist_first && p_device->b_evt_need_wakeup)
		{
			pmios_drv_select_queue_wakeup(
				&p_device->evt_wakeup_list, PMIOS_SEL_WAKEUP_TYPE_RD);
		}

		#if (DSL_PMI_SUPPORT_TFW == 1)
		if (p_device->p_tfw_ctx)
		{
			if (p_device->p_tfw_ctx->b_tfw_evt_need_wakeup)
				{pmios_evt_wakeup(&p_device->p_tfw_ctx->tfw_evt);}
		}
		#endif
		#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
		/* clarify if wakeup is required
		*/
		#endif
	}

	return;
}


IFX_int_t drv_pmi_internal_inst_close_all(IFX_int_t b_lock)
{
	IFX_int_t retval = IFX_SUCCESS, tmpret, i;
	struct dsl_pmi_user_instance_s *p_instance = IFX_NULL;

	if (b_lock) {(void)drv_pmi_cfg_lock_get();}
	for (i = 0; i < DSL_PMI_G_CFG_USED_DEVS; i++)
	{
		if ((p_instance = p_dsl_pmi_drv_internal_inst[i]))
		{
			p_dsl_pmi_drv_internal_inst[i] = IFX_NULL;
			tmpret = drv_pmi_instance_close(&p_instance);
			retval = (retval) ? retval : tmpret;
		}
	}
	if (b_lock) {(void)drv_pmi_cfg_lock_release();}

	return retval;
}

IFX_int_t drv_pmi_internal_inst_therm_close_all(IFX_int_t b_lock)
{
	IFX_int_t retval = IFX_SUCCESS, tmpret, i;
	struct dsl_pmi_user_instance_s *p_instance = IFX_NULL;

	if (b_lock) {(void)drv_pmi_cfg_lock_get();}
	for (i = 0; i < DSL_PMI_G_CFG_USED_DEVS; i++)
	{
		if ((p_instance = p_dsl_pmi_drv_internal_inst_therm[i]))
		{
			p_dsl_pmi_drv_internal_inst_therm[i] = IFX_NULL;
			tmpret = drv_pmi_instance_close(&p_instance);
			retval = (retval) ? retval : tmpret;
		}
	}
	if (b_lock) {(void)drv_pmi_cfg_lock_release();}

	return retval;
}

#if (DSL_PMI_SUPPORT_DP_ACCESS == 1)

IFX_int_t drv_pmi_dp_dev_cfg_state_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dp_dev_cfg_state_s *p_dp_dev_cfg_state)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
#	if defined(DSL_GFAST_DP_OP_CFG_STATE_GET)
	IFX_int_t retval = IFX_SUCCESS, dp_ret = 0;
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if (p_if_data == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}
	if (DRV_PMI_DEVICE_STATE_CHECK_LE(p_device, e_dsl_pmi_device_cfg_state_dev_init))
		{return PMI_ERR(RET_PMI_OP_STATE_DEV);}

	p_dp_dev_cfg_state->dp_pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);
	if (p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation)
	{
		struct dsl_gfast_dp_op_cfg_state_s cfg_state;

		pmios_memset(&cfg_state, 0x0, sizeof(struct dsl_gfast_dp_op_cfg_state_s));
		cfg_state.op_id = DSL_GFAST_DP_OP_ID_CALC(
			DSL_GFAST_DP_OP_CFG_STATE_GET, sizeof(struct dsl_gfast_dp_op_cfg_state_s));
		dp_ret = p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation(
			DRV_PMI_DEVIF_NUM_GET(p_device),
			PCIE_EP_CB_LOCK_CNTRL_SINGLE, &cfg_state);

		retval = drv_pmi_cb_acc_ret_code_map(dp_ret, PMI_ERR(RET_PMI_DP_ACC_OP_CFG_GET));
		p_dp_dev_cfg_state->dp_op_nerror = dp_ret;
		p_dp_dev_cfg_state->dp_dev_cfg_state = pmi_dp_cfg_state_pciep2pmi(cfg_state.cfg_state);
#		if defined(DSL_GFAST_PCIEP_CB_HAVE_TC_MODE) && (DSL_GFAST_PCIEP_CB_HAVE_TC_MODE == 1)
		p_dp_dev_cfg_state->dp_dev_tc_mode = pmi_pciep2pmi_tc_mode_map(cfg_state.tc_mode);
#		else
		p_dp_dev_cfg_state->dp_dev_tc_mode = PMI_DP_ACC_DEV_CFG_TC_MODE_NONE;
#		endif
	}
	else
	{
		retval = PMI_ERR(RET_PMI_DP_ACC_OP_NOINIT);
	}

	return retval;
#	else
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
#	endif	/* defined(DSL_GFAST_DP_OP_CFG_STATE_GET) */
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */
}

IFX_int_t drv_pmi_dp_dev_cfg_state_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dp_dev_cfg_state_s *p_dp_dev_cfg_state)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
#	if defined(DSL_GFAST_DP_OP_CFG_STATE_SET)
	IFX_int_t retval = IFX_SUCCESS, dp_ret = 0;
	unsigned int dp_dev_tc_mode = p_dp_dev_cfg_state->dp_dev_tc_mode;
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if (p_if_data == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}
	if (DRV_PMI_DEVICE_STATE_GET(p_device) != e_dsl_pmi_device_cfg_state_dev_op)
		{return PMI_ERR(RET_PMI_OP_STATE_DEV);}

	p_dp_dev_cfg_state->dp_pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);
	if (p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation)
	{
		struct dsl_gfast_dp_op_cfg_state_s cfg_state;

		pmios_memset(&cfg_state, 0x0, sizeof(struct dsl_gfast_dp_op_cfg_state_s));
		cfg_state.op_id = DSL_GFAST_DP_OP_ID_CALC(
			DSL_GFAST_DP_OP_CFG_STATE_SET,
			sizeof(struct dsl_gfast_dp_op_cfg_state_s));
		cfg_state.cfg_state =
			pmi_dp_cfg_state_pmi2pciep(p_dp_dev_cfg_state->dp_dev_cfg_state);
#		if defined(DSL_GFAST_PCIEP_CB_HAVE_TC_MODE) && (DSL_GFAST_PCIEP_CB_HAVE_TC_MODE == 1)
		/* Inform the DP driver about the Bonding setup
		   --> DP: open master and slave for sending the traffic control */
		if ((dp_dev_tc_mode == PMI_DP_ACC_DEV_CFG_TC_MODE_PTM) &&
		    (p_device->dev_if.bnd_info.e_bnd_type != e_bnd_dev_type_none))
			{dp_dev_tc_mode = PMI_DP_ACC_DEV_CFG_TC_MODE_PTM_BND;}
		cfg_state.tc_mode = pmi_pmi2pciep_tc_mode_map(dp_dev_tc_mode);
#		endif
		dp_ret = p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation(
			DRV_PMI_DEVIF_NUM_GET(p_device),
			PCIE_EP_CB_LOCK_CNTRL_SINGLE, &cfg_state);
		retval = drv_pmi_cb_acc_ret_code_map(dp_ret, PMI_ERR(RET_PMI_DP_ACC_OP_CFG_SET));
		p_dp_dev_cfg_state->dp_op_nerror = dp_ret;
		p_dp_dev_cfg_state->dp_dev_cfg_state = pmi_dp_cfg_state_pciep2pmi(cfg_state.cfg_state);
#		if defined(DSL_GFAST_PCIEP_CB_HAVE_TC_MODE) && (DSL_GFAST_PCIEP_CB_HAVE_TC_MODE == 1)
		p_dp_dev_cfg_state->dp_dev_tc_mode = pmi_pciep2pmi_tc_mode_map(cfg_state.tc_mode);
		#else
		p_dp_dev_cfg_state->dp_dev_tc_mode = PMI_DP_ACC_DEV_CFG_TC_MODE_NONE;
#		endif
	}
	else
	{
		retval = PMI_ERR(RET_PMI_DP_ACC_OP_NOINIT);
	}

	return retval;
#	else
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
#	endif	/* defined(DSL_GFAST_DP_OP_CFG_STATE_SET) */
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */
}

IFX_int_t drv_pmi_dp_showtime_state_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dp_showtime_cfg_s *p_dp_showtime_cfg)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
#	if defined(DSL_GFAST_DP_OP_SHOWTIME_CFG_GET)
	IFX_int_t retval = IFX_SUCCESS, dp_ret = 0;
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if (p_if_data == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}
	if (DRV_PMI_DEVICE_STATE_CHECK_LE(p_device, e_dsl_pmi_device_cfg_state_dev_init))
		{return PMI_ERR(RET_PMI_OP_STATE_DEV);}

	p_dp_showtime_cfg->dp_pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);
	if (p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation)
	{
		struct dsl_gfast_dp_op_showtime_cfg_s st_cfg;

		pmios_memset(&st_cfg, 0x0, sizeof(struct dsl_gfast_dp_op_showtime_cfg_s));
		st_cfg.op_id = DSL_GFAST_DP_OP_ID_CALC(
			DSL_GFAST_DP_OP_SHOWTIME_CFG_GET,
			sizeof(struct dsl_gfast_dp_op_showtime_cfg_s));
		st_cfg.line_num = DRV_PMI_DEVICE_NUM_GET(p_device) /* line */;
		dp_ret = p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation(
			DRV_PMI_DEVIF_NUM_GET(p_device),
			PCIE_EP_CB_LOCK_CNTRL_SINGLE, &st_cfg);
		retval = drv_pmi_cb_acc_ret_code_map(dp_ret, PMI_ERR(RET_PMI_DP_ACC_OP_STIME_GET));
		p_dp_showtime_cfg->dp_op_nerror = dp_ret;
		p_dp_showtime_cfg->dp_showtime_cfg = st_cfg.st_state;
	}
	else
	{
		retval = PMI_ERR(RET_PMI_DP_ACC_OP_NOINIT);
	}

	return retval;
#	else
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
#	endif
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */
}

IFX_int_t drv_pmi_dp_showtime_state_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dp_showtime_cfg_s *p_dp_showtime_cfg)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
#	if defined(DSL_GFAST_DP_OP_SHOWTIME_CFG_SET)
	IFX_int_t retval = IFX_SUCCESS, dp_ret = 0;
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if (p_if_data == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}
	if (DRV_PMI_DEVICE_STATE_GET(p_device) != e_dsl_pmi_device_cfg_state_dev_op)
		{return PMI_ERR(RET_PMI_OP_STATE_DEV);}

	p_dp_showtime_cfg->dp_pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);
	if (p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation)
	{
		struct dsl_gfast_dp_op_showtime_cfg_s st_cfg;

		pmios_memset(&st_cfg, 0x0, sizeof(struct dsl_gfast_dp_op_showtime_cfg_s));
		st_cfg.op_id = DSL_GFAST_DP_OP_ID_CALC(
			DSL_GFAST_DP_OP_SHOWTIME_CFG_SET,
			sizeof(struct dsl_gfast_dp_op_showtime_cfg_s));
		st_cfg.line_num = DRV_PMI_DEVICE_NUM_GET(p_device) /* line */;
		st_cfg.st_state = p_dp_showtime_cfg->dp_showtime_cfg;
		dp_ret = p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation(
			DRV_PMI_DEVIF_NUM_GET(p_device),
			PCIE_EP_CB_LOCK_CNTRL_SINGLE, &st_cfg);
		retval = drv_pmi_cb_acc_ret_code_map(dp_ret, PMI_ERR(RET_PMI_DP_ACC_OP_STIME_SET));
		p_dp_showtime_cfg->dp_op_nerror = dp_ret;
		p_dp_showtime_cfg->dp_showtime_cfg = st_cfg.st_state;
	}
	else
	{
		retval = PMI_ERR(RET_PMI_DP_ACC_OP_NOINIT);
	}
	return retval;
#	else
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
#	endif
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */
}

IFX_int_t drv_pmi_dp_hd_cnt_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dp_host_desc_cnt_s *p_dp_host_desc_cnt)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
#	if defined(DSL_GFAST_DP_OP_HIF_HD_CNT_GET)
	IFX_int_t retval = IFX_SUCCESS, dp_ret = 0;
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if (p_if_data == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}
	if (DRV_PMI_DEVICE_STATE_CHECK_LE(p_device, e_dsl_pmi_device_cfg_state_dev_init))
		{return PMI_ERR(RET_PMI_OP_STATE_DEV);}

	if (p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation)
	{
		struct dsl_gfast_dp_op_hif_hd_cnt_s hd_cnt;

		pmios_memset(&hd_cnt, 0x0, sizeof(struct dsl_gfast_dp_op_hif_hd_cnt_s));
		hd_cnt.op_id = DSL_GFAST_DP_OP_ID_CALC(
			DSL_GFAST_DP_OP_HIF_HD_CNT_GET,
			sizeof(struct dsl_gfast_dp_op_hif_hd_cnt_s));
		dp_ret = p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation(
			DRV_PMI_DEVIF_NUM_GET(p_device),
			PCIE_EP_CB_LOCK_CNTRL_SINGLE, &hd_cnt);

		retval = drv_pmi_cb_acc_ret_code_map(dp_ret, PMI_ERR(RET_PMI_DP_ACC_OP_HD_CNT_GET));
		p_dp_host_desc_cnt->dp_op_nerror = dp_ret;
		p_dp_host_desc_cnt->pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);
		p_dp_host_desc_cnt->txin_hd_cnt  = hd_cnt.txin_hd_cnt;
		p_dp_host_desc_cnt->txout_hd_cnt = hd_cnt.txout_hd_cnt;
		p_dp_host_desc_cnt->rxin_hd_cnt  = hd_cnt.rxin_hd_cnt;
		p_dp_host_desc_cnt->rxout_hd_cnt = hd_cnt.rxout_hd_cnt;
	}
	else
	{
		retval = PMI_ERR(RET_PMI_DP_ACC_OP_NOINIT);
	}

	return retval;
#	else
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
#	endif
#else
#	if (0) /* ToDo - clarify if it is required --> move it to the simulation */
	/* in case of simulation return success */
	p_dp_host_desc_cnt->dp_op_nerror = 0;
	p_dp_host_desc_cnt->pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);
	p_dp_host_desc_cnt->txin_hd_cnt  = 0;
	p_dp_host_desc_cnt->txout_hd_cnt = 0;
	p_dp_host_desc_cnt->rxin_hd_cnt  = 0;
	p_dp_host_desc_cnt->rxout_hd_cnt = 0;
	return IFX_SUCCESS;
#	endif

	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */
}

IFX_int_t drv_pmi_dp_act_cnt_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dp_activation_cnt_s *p_dp_activation_cnt)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
#	if defined(DSL_GFAST_DP_OP_HIF_ACT_CNT_GET)
	IFX_int_t retval = IFX_SUCCESS, dp_ret = 0;
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if (p_if_data == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}
	if (DRV_PMI_DEVICE_STATE_CHECK_LE(p_device, e_dsl_pmi_device_cfg_state_dev_init))
		{return PMI_ERR(RET_PMI_OP_STATE_DEV);}

	if (p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation)
	{
		struct dsl_gfast_dp_op_hif_act_cnt_s act_cnt;

		pmios_memset(&act_cnt, 0x0, sizeof(struct dsl_gfast_dp_op_hif_act_cnt_s));
		act_cnt.op_id = DSL_GFAST_DP_OP_ID_CALC(
			DSL_GFAST_DP_OP_HIF_ACT_CNT_GET,
			sizeof(struct dsl_gfast_dp_op_hif_act_cnt_s));

		dp_ret = p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation(
			DRV_PMI_DEVIF_NUM_GET(p_device),
			PCIE_EP_CB_LOCK_CNTRL_SINGLE, &act_cnt);
		retval = drv_pmi_cb_acc_ret_code_map(dp_ret, PMI_ERR(RET_PMI_DP_ACC_OP_ACT_CNT_GET));

		p_dp_activation_cnt->dp_op_nerror = dp_ret;
		p_dp_activation_cnt->pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);
		p_dp_activation_cnt->total_act_cnt  = act_cnt.total_act_cnt;
		p_dp_activation_cnt->txin_act_cnt   = act_cnt.txin_act_cnt;
		p_dp_activation_cnt->txout_act_cnt  = act_cnt.txout_act_cnt;
		p_dp_activation_cnt->rxin_act_cnt   = act_cnt.rxin_act_cnt;
		p_dp_activation_cnt->rxout_act_cnt  = act_cnt.rxout_act_cnt;
	}
	else
	{
		retval = PMI_ERR(RET_PMI_DP_ACC_OP_NOINIT);
	}

	return retval;
#	else
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
#	endif
#else
#	if (0) /* ToDo - clarify if it is required --> move it to the simulation */
	/* in case of simulation return success */
	p_dp_activation_cnt->dp_op_nerror = 0;
	p_dp_activation_cnt->pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);
	p_dp_activation_cnt->total_act_cnt  = 0;
	p_dp_activation_cnt->txin_act_cnt   = 0;
	p_dp_activation_cnt->txout_act_cnt  = 0;
	p_dp_activation_cnt->rxin_act_cnt   = 0;
	p_dp_activation_cnt->rxout_act_cnt  = 0;
	return IFX_SUCCESS;
#	endif
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */
}

/* Datapath Driver Access - traffic control (shutdown).
*/
IFX_int_t drv_pmi_dp_traffic_ctrl(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dp_traffic_ctrl_s *p_dp_traffic_ctrl)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
#	if defined(DSL_GFAST_DP_OP_TRAFFIC_CNTRL)
	IFX_int_t retval = IFX_SUCCESS, dp_ret = 0;
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if (p_if_data == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}
	if (DRV_PMI_DEVICE_STATE_CHECK_LE(p_device, e_dsl_pmi_device_cfg_state_dev_init))
		{return PMI_ERR(RET_PMI_OP_STATE_DEV);}

	if (p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation)
	{
		struct dsl_gfast_dp_op_traffic_ctrl_s traffic_ctrl;

		pmios_memset(&traffic_ctrl, 0x0, sizeof(struct dsl_gfast_dp_op_traffic_ctrl_s));
		traffic_ctrl.op_id = DSL_GFAST_DP_OP_ID_CALC(
			DSL_GFAST_DP_OP_TRAFFIC_CNTRL,
			sizeof(struct dsl_gfast_dp_op_traffic_ctrl_s));

		traffic_ctrl.op_mask = p_dp_traffic_ctrl->op_mask;
		traffic_ctrl.timeout_ms = p_dp_traffic_ctrl->timeout_ms; /* todo */

		dp_ret = p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation(
			DRV_PMI_DEVIF_NUM_GET(p_device),
			PCIE_EP_CB_LOCK_CNTRL_SINGLE, &traffic_ctrl);
		retval = drv_pmi_cb_acc_ret_code_map(dp_ret, PMI_ERR(RET_PMI_DP_ACC_OP_TRAFFIC_CTRL));

		p_dp_traffic_ctrl->dp_op_nerror = dp_ret;
		p_dp_traffic_ctrl->pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);
		p_dp_traffic_ctrl->tx_buffer_lost = traffic_ctrl.tx_buffer_lost;
		p_dp_traffic_ctrl->rx_buffer_lost = traffic_ctrl.rx_buffer_lost;
	}
	else
	{
		retval = PMI_ERR(RET_PMI_DP_ACC_OP_NOINIT);
	}

	return retval;
#	else
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
#	endif
#else
#	if (0) /* ToDo - clarify if it is required --> move it to the simulation */
	/* in case of simulation return success */
	p_dp_traffic_ctrl->dp_op_nerror = 0;
	p_dp_traffic_ctrl->pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);
	p_dp_traffic_ctrl->tx_buffer_lost = 0;
	p_dp_traffic_ctrl->rx_buffer_lost = 0;
	return IFX_SUCCESS;
#	endif
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */
}

/*
   Datapath Driver Access - trigger a TC mode switch.
   The TC mode related setup is configured down and configured up again
   with the new TC mode.
*/
IFX_int_t drv_pmi_dp_dev_tc_mode_switch(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dp_dev_cfg_state_s *p_dp_dev_cfg_state)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
#	if defined(DSL_GFAST_DP_OP_TC_MODE_SWITCH) && \
	   defined(DSL_GFAST_PCIEP_CB_HAVE_TC_MODE) && (DSL_GFAST_PCIEP_CB_HAVE_TC_MODE == 1)
	IFX_int_t retval = IFX_SUCCESS, dp_ret = 0;
	unsigned int dp_dev_tc_mode = p_dp_dev_cfg_state->dp_dev_tc_mode;
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if (p_if_data == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}
	if (DRV_PMI_DEVICE_STATE_GET(p_device) < e_dsl_pmi_device_cfg_state_dev_up)
		{return PMI_ERR(RET_PMI_OP_STATE_DEV);}

	p_dp_dev_cfg_state->dp_pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);

	if (p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation)
	{
		struct dsl_gfast_dp_op_cfg_state_s cfg_state;

		pmios_memset(&cfg_state, 0x0, sizeof(struct dsl_gfast_dp_op_cfg_state_s));
		cfg_state.op_id = DSL_GFAST_DP_OP_ID_CALC(
			DSL_GFAST_DP_OP_TC_MODE_SWITCH,
			sizeof(struct dsl_gfast_dp_op_cfg_state_s));
		/* Inform the DP driver about the Bonding setup
		   --> DP: open master and slave for sending the traffic control */
		if ((dp_dev_tc_mode == PMI_DP_ACC_DEV_CFG_TC_MODE_PTM) &&
		    (p_device->dev_if.bnd_info.e_bnd_type != e_bnd_dev_type_none))
			{dp_dev_tc_mode = PMI_DP_ACC_DEV_CFG_TC_MODE_PTM_BND;}
		cfg_state.tc_mode = pmi_pmi2pciep_tc_mode_map(dp_dev_tc_mode);
		dp_ret = p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation(
			DRV_PMI_DEVIF_NUM_GET(p_device),
			PCIE_EP_CB_LOCK_CNTRL_SINGLE, &cfg_state);
		retval = drv_pmi_cb_acc_ret_code_map(dp_ret, PMI_ERR(RET_PMI_DP_ACC_OP_CFG_SET));
		p_dp_dev_cfg_state->dp_op_nerror = dp_ret;
		p_dp_dev_cfg_state->dp_dev_cfg_state = pmi_dp_cfg_state_pciep2pmi(cfg_state.cfg_state);
		p_dp_dev_cfg_state->dp_dev_tc_mode = pmi_pciep2pmi_tc_mode_map(cfg_state.tc_mode);
	}
	else
	{
		retval = PMI_ERR(RET_PMI_DP_ACC_OP_NOINIT);
	}

	return retval;
#	else
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
#	endif
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */
}

IFX_int_t drv_pmi_dp_cfg_fcs_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dp_fcs_cfg_s *p_dp_dev_fcs_cfg)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
#	if defined(DSL_GFAST_DP_OP_FCS_CFG_SET)
	IFX_int_t retval = IFX_SUCCESS;
	IFX_int_t dp_ret = 0;
	struct dsl_gfast_dp_op_fcs_cfg_s cfg_state;
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if (p_if_data == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}
	if (DRV_PMI_DEVICE_STATE_GET(p_device) < e_dsl_pmi_device_cfg_state_dev_up)
		{return PMI_ERR(RET_PMI_OP_STATE_DEV);}

	p_dp_dev_fcs_cfg->pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);
	if (p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation)
	{
		pmios_memset(&cfg_state, 0x0, sizeof(struct dsl_gfast_dp_op_fcs_cfg_s));
		cfg_state.op_id = DSL_GFAST_DP_OP_ID_CALC(
			DSL_GFAST_DP_OP_FCS_CFG_SET,
			sizeof(struct dsl_gfast_dp_op_cfg_state_s));
		cfg_state.fcs_mode = pmi_pmi2pciep_fcs_mode_map(p_dp_dev_fcs_cfg->dp_dev_fcs_state);
		dp_ret = p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation(
			DRV_PMI_DEVIF_NUM_GET(p_device),
			PCIE_EP_CB_LOCK_CNTRL_SINGLE, &cfg_state);
		retval = drv_pmi_cb_acc_ret_code_map(dp_ret, PMI_ERR(RET_PMI_DP_ACC_OP_CFG_SET));
		p_dp_dev_fcs_cfg->dp_op_nerror = dp_ret;
		p_dp_dev_fcs_cfg->dp_dev_fcs_state = pmi_pciep2pmi_fcs_mode_map(cfg_state.fcs_mode);
	}
	else
	{
		retval = PMI_ERR(RET_PMI_DP_ACC_OP_NOINIT);
	}

	return retval;
#	else
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
#	endif
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */
}

#endif	/* #if (DSL_PMI_SUPPORT_DP_ACCESS == 1) */

#if (DSL_PMI_SUPPORT_DRR_ACCESS == 1)
#define pmios_min	min

IFX_int_t drv_pmi_drr_cfg_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_drr_cfg_s *p_drr_cfg)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
#	if defined(DSL_GFAST_DRR_OP_CFG_GET)
	IFX_int_t retval = IFX_SUCCESS, drr_ret = 0;
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if (p_if_data == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}
	if (DRV_PMI_DEVICE_STATE_CHECK_LE(p_device, e_dsl_pmi_device_cfg_state_dev_init))
		{return PMI_ERR(RET_PMI_OP_STATE_DEV);}

	if (p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation)
	{
		struct dsl_gfast_drr_op_cfg_s drr_cfg;

		pmios_memset(&drr_cfg, 0x0, sizeof(struct dsl_gfast_drr_op_cfg_s));
		drr_cfg.op_id = DSL_GFAST_DP_OP_ID_CALC(
			DSL_GFAST_DRR_OP_CFG_GET,
			sizeof(struct dsl_gfast_drr_op_cfg_s));
		drr_ret = p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation(
			DRV_PMI_DEVIF_NUM_GET(p_device),
			PCIE_EP_CB_LOCK_CNTRL_SINGLE, &drr_cfg);
		retval = drv_pmi_cb_drr_acc_ret_code_map(drr_ret, PMI_ERR(RET_PMI_DRR_ACC_OP_CFG_GET));
		p_drr_cfg->drr_op_nerror  = drr_ret;
		p_drr_cfg->pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);
		p_drr_cfg->id = drr_cfg.id;
		p_drr_cfg->op_mask = drr_cfg.op_mask;
		pmios_strncpy(p_drr_cfg->ifname, drr_cfg.ifname,
			pmios_min(DSL_GFAST_DRR_IFNAME_LEN_MAX, DSL_PMI_DRR_IFNAME_LEN_MAX));
		p_drr_cfg->period_us = drr_cfg.period_us;
		p_drr_cfg->dest_address = drr_cfg.dest_address;
	}
	else
	{
		retval = PMI_ERR(RET_PMI_DP_ACC_OP_NOINIT);
	}

	return retval;
#	else
	return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
#	endif /* #if defined(DSL_GFAST_DRR_OP_CFG_GET) */
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif /* (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */
}

IFX_int_t drv_pmi_drr_cfg_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_drr_cfg_s *p_drr_cfg)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
#	if defined(DSL_GFAST_DRR_OP_CFG_SET)
	IFX_int_t retval = IFX_SUCCESS, drr_ret = 0;
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if (p_if_data == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}
	if (DRV_PMI_DEVICE_STATE_CHECK_LE(p_device, e_dsl_pmi_device_cfg_state_dev_init))
		{return PMI_ERR(RET_PMI_OP_STATE_DEV);}

	if (p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation)
	{
		struct dsl_gfast_drr_op_cfg_s drr_cfg;

		pmios_memset(&drr_cfg, 0x0, sizeof(struct dsl_gfast_drr_op_cfg_s));
		drr_cfg.op_id = DSL_GFAST_DP_OP_ID_CALC(
			DSL_GFAST_DRR_OP_CFG_SET,
			sizeof(struct dsl_gfast_drr_op_cfg_s));
		drr_cfg.id = p_drr_cfg->id;
		drr_cfg.op_mask = p_drr_cfg->op_mask;
		pmios_strncpy(drr_cfg.ifname, p_drr_cfg->ifname,
			pmios_min(DSL_GFAST_DRR_IFNAME_LEN_MAX, DSL_PMI_DRR_IFNAME_LEN_MAX));
		drr_cfg.period_us = p_drr_cfg->period_us;
		if (p_drr_cfg->dest_address == 0)
		{
			if ((retval = dsl_pmi_device_drr_addr_get
					(p_device, &drr_cfg.dest_address)) != IFX_SUCCESS)
				{return retval;}
		}
		else
		{
			drr_cfg.dest_address = p_drr_cfg->dest_address;
		}

		drr_ret = p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation(
			DRV_PMI_DEVIF_NUM_GET(p_device),
			PCIE_EP_CB_LOCK_CNTRL_SINGLE, &drr_cfg);
		retval = drv_pmi_cb_drr_acc_ret_code_map(drr_ret, PMI_ERR(RET_PMI_DRR_ACC_OP_CFG_SET));

		/** returns Configuration after proceeded */
		p_drr_cfg->drr_op_nerror  = drr_ret;
		p_drr_cfg->pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);
		p_drr_cfg->id = drr_cfg.id;
		p_drr_cfg->op_mask = drr_cfg.op_mask;
		pmios_strncpy(p_drr_cfg->ifname, drr_cfg.ifname,
			pmios_min(DSL_GFAST_DRR_IFNAME_LEN_MAX, DSL_PMI_DRR_IFNAME_LEN_MAX));
		p_drr_cfg->period_us = drr_cfg.period_us;
		p_drr_cfg->dest_address = drr_cfg.dest_address;
	}
	else
	{
		retval = PMI_ERR(RET_PMI_DP_ACC_OP_NOINIT);
	}

	return retval;
#	else
	return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
#	endif /* defined(DSL_GFAST_DRR_OP_CFG_SET) */
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */
}

IFX_int_t drv_pmi_drr_ctrl_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_drr_ctrl_s *p_drr_ctrl)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
#	if defined(DSL_GFAST_DRR_OP_CTRL_SET)

	IFX_int_t retval = IFX_SUCCESS, drr_ret = 0;
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if (p_if_data == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}
	if (DRV_PMI_DEVICE_STATE_CHECK_LE(p_device, e_dsl_pmi_device_cfg_state_dev_init))
		{return PMI_ERR(RET_PMI_OP_STATE_DEV);}

	if (p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation)
	{
		struct dsl_gfast_drr_op_ctrl_s drr_ctrl;

		pmios_memset(&drr_ctrl, 0x0, sizeof(struct dsl_gfast_drr_op_ctrl_s));
		drr_ctrl.op_id = DSL_GFAST_DP_OP_ID_CALC(
			DSL_GFAST_DRR_OP_CTRL_GET,
			sizeof(struct dsl_gfast_drr_op_ctrl_s));
		drr_ret = p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation(
			DRV_PMI_DEVIF_NUM_GET(p_device),
			PCIE_EP_CB_LOCK_CNTRL_SINGLE, &drr_ctrl);
		retval = drv_pmi_cb_drr_acc_ret_code_map(drr_ret, PMI_ERR(RET_PMI_DRR_ACC_OP_CTRL_GET));
		p_drr_ctrl->drr_op_nerror  = drr_ret;
		p_drr_ctrl->pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);
		p_drr_ctrl->id = drr_ctrl.id;
		p_drr_ctrl->op_mask = drr_ctrl.op_mask;
	}
	else
	{
		retval = PMI_ERR(RET_PMI_DP_ACC_OP_NOINIT);
	}

	return retval;
#	else
	return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
#	endif /* defined(DSL_GFAST_DRR_OP_CTRL_SET) */
#else
	return PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
#endif	/* (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */
}

IFX_int_t drv_pmi_drr_ctrl_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_drr_ctrl_s *p_drr_ctrl)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
#	if defined(DSL_GFAST_DRR_OP_CTRL_SET)
	IFX_int_t retval = IFX_SUCCESS, drr_ret = 0;
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if (p_if_data == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}
	if (DRV_PMI_DEVICE_STATE_CHECK_LE(p_device, e_dsl_pmi_device_cfg_state_dev_init))
		{return PMI_ERR(RET_PMI_OP_STATE_DEV);}

	if (p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation)
	{
		struct dsl_gfast_drr_op_ctrl_s drr_ctrl;

		pmios_memset(&drr_ctrl, 0x0, sizeof(struct dsl_gfast_drr_op_ctrl_s));
		drr_ctrl.op_id = DSL_GFAST_DP_OP_ID_CALC(
			DSL_GFAST_DRR_OP_CTRL_SET,
			sizeof(struct dsl_gfast_drr_op_ctrl_s));

		drr_ctrl.id = p_drr_ctrl->id;
		drr_ctrl.op_mask = p_drr_ctrl->op_mask;

		drr_ret = p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation(
			DRV_PMI_DEVIF_NUM_GET(p_device),
			PCIE_EP_CB_LOCK_CNTRL_SINGLE, &drr_ctrl);
		retval = drv_pmi_cb_drr_acc_ret_code_map(drr_ret, PMI_ERR(RET_PMI_DRR_ACC_OP_CTRL_SET));

		/** returns Control after proceeded */
		p_drr_ctrl->drr_op_nerror  = drr_ret;
		p_drr_ctrl->pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);
		p_drr_ctrl->id = drr_ctrl.id;
		p_drr_ctrl->op_mask = drr_ctrl.op_mask;
	}
	else
	{
		retval = PMI_ERR(RET_PMI_DP_ACC_OP_NOINIT);
	}

	return retval;
#	else
	return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
#	endif /* defined(DSL_GFAST_DRR_OP_CTRL_SET) */
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */
}

IFX_int_t drv_pmi_drr_qfl_read(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_drr_qfl_s *p_drr_qfl)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
#	if defined(DSL_GFAST_DRR_OP_CTRL_SET)

	IFX_int_t retval = IFX_SUCCESS, drr_ret = 0;
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if (p_if_data == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}
	if (DRV_PMI_DEVICE_STATE_CHECK_LE(p_device, e_dsl_pmi_device_cfg_state_dev_init))
		{return PMI_ERR(RET_PMI_OP_STATE_DEV);}

	if (p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation)
	{
		struct dsl_gfast_drr_op_qfl_s drr_qfl;

		pmios_memset(&drr_qfl, 0x0, sizeof(struct dsl_gfast_drr_op_qfl_s));
		drr_qfl.op_id = DSL_GFAST_DP_OP_ID_CALC(
			DSL_GFAST_DRR_OP_QFL_READ,
			sizeof(struct dsl_gfast_drr_op_qfl_s));
		drr_qfl.id = p_drr_qfl->id;
		drr_ret = p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation(
			DRV_PMI_DEVIF_NUM_GET(p_device),
			PCIE_EP_CB_LOCK_CNTRL_SINGLE, &drr_qfl);
		retval = drv_pmi_cb_drr_acc_ret_code_map(drr_ret, PMI_ERR(RET_PMI_DRR_ACC_OP_QFL_READ));
		p_drr_qfl->drr_op_nerror = drr_ret;
		p_drr_qfl->pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);
		p_drr_qfl->id = drr_qfl.id;
		p_drr_qfl->report_queues_no = drr_qfl.report_queues_no;
		pmios_memcpy(p_drr_qfl->values, drr_qfl.values,
			sizeof(unsigned int) * pmios_min(DSL_GFAST_DRR_NRM_MAX, DSL_PMI_DRR_NRM_MAX));
	}
	else
	{
		retval = PMI_ERR(RET_PMI_DP_ACC_OP_NOINIT);
	}

	return retval;
#	else
	return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
#	endif /* defined(DSL_GFAST_DRR_OP_CTRL_SET) */
#else
	return PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
#endif	/* (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */
}

IFX_int_t drv_pmi_drr_qfl_write(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_drr_qfl_s *p_drr_qfl)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
#	if defined(DSL_GFAST_DRR_OP_CTRL_SET)

	IFX_int_t retval = IFX_SUCCESS, drr_ret = 0;
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if (p_if_data == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}
	if (DRV_PMI_DEVICE_STATE_CHECK_LE(p_device, e_dsl_pmi_device_cfg_state_dev_init))
		{return PMI_ERR(RET_PMI_OP_STATE_DEV);}

	if (p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation)
	{
		struct dsl_gfast_drr_op_qfl_s drr_qfl;

		pmios_memset(&drr_qfl, 0x0, sizeof(struct dsl_gfast_drr_op_qfl_s));
		drr_qfl.op_id = DSL_GFAST_DP_OP_ID_CALC(
			DSL_GFAST_DRR_OP_QFL_WRITE,
			sizeof(struct dsl_gfast_drr_op_qfl_s));
		drr_qfl.id = p_drr_qfl->id;
		drr_qfl.report_queues_no = p_drr_qfl->report_queues_no;
		pmios_memcpy(drr_qfl.values, p_drr_qfl->values,
			sizeof(unsigned int) * pmios_min(DSL_GFAST_DRR_NRM_MAX, DSL_PMI_DRR_NRM_MAX));
		drr_ret = p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation(
			DRV_PMI_DEVIF_NUM_GET(p_device),
			PCIE_EP_CB_LOCK_CNTRL_SINGLE, &drr_qfl);
		retval = drv_pmi_cb_drr_acc_ret_code_map(drr_ret, PMI_ERR(RET_PMI_DRR_ACC_OP_QFL_WRITE));
		p_drr_qfl->drr_op_nerror  = drr_ret;
		p_drr_qfl->pcie_devif_num = DRV_PMI_DEVIF_NUM_GET(p_device);
		p_drr_qfl->id = drr_qfl.id;
	}
	else
	{
		retval = PMI_ERR(RET_PMI_DP_ACC_OP_NOINIT);
	}

	return retval;
#	else
	return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
#	endif /* defined(DSL_GFAST_DRR_OP_CTRL_SET) */
#else
	return PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
#endif	/* (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */
}

#endif  /* #if (DSL_PMI_SUPPORT_DRR_ACCESS == 1) */

IFX_int_t drv_pmi_thermal_zone_temperature_get(
	IFX_uint8_t dev_num,
	IFX_int_t *p_temperature)
{
#if (DSL_PMI_SIMULATION == 1)
#if (DSL_PMI_SUPPORT_THERMAL == 1)
	return dsl_pmi_thermal_zone_get_temp(dev_num, p_temperature);
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif /* (DSL_PMI_SUPPORT_THERMAL == 1) */
#else
	return PMI_ERR(RET_PMI_NOT_SUPPORTED);
#endif /* (DSL_PMI_SIMULATION == 1) */
}

/* PMI shared function - device register read */
int drv_pmi_shared_dev_reg_rd(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, unsigned int apr_idx,
	unsigned int dev_addr24, unsigned int *p_regval)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
	/* todo - add device num */
	return pmi_glb_reg_rd(pcie_if_num,
		lock_cntrl, apr_idx, dev_addr24, p_regval);
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

/* PMI shared function - device register write */
int drv_pmi_shared_dev_reg_wr(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, unsigned int apr_idx,
	unsigned int dev_addr24, unsigned int regval)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
	return pmi_glb_reg_wr(pcie_if_num,
		lock_cntrl, apr_idx, dev_addr24, regval);
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

/* PMI shared function - device register read-modify-write */
int drv_pmi_shared_dev_reg_rd_mod_wr(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, unsigned int apr_idx,
	unsigned int dev_addr24, unsigned int wr_mask, unsigned int *p_regval)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
	return pmi_glb_reg_rd_mod_wr(pcie_if_num,
		lock_cntrl, apr_idx, dev_addr24, wr_mask, p_regval);
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}


/* PMI shared function - MSI_INT_MASK register read */
int drv_pmi_shared_msi_int_mask_rd(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, unsigned int apr_idx,
	unsigned int *p_regval)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
	return pmi_glb_reg_rd__msi_int_mask(pcie_if_num,
		lock_cntrl, apr_idx, p_regval);
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}


/* PMI shared function - MSI_INT_MASK register write */
int drv_pmi_shared_msi_int_mask_wr(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, unsigned int apr_idx,
	unsigned int regval)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
	return pmi_glb_reg_wr__msi_int_mask(pcie_if_num,
		lock_cntrl, apr_idx, regval);
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}


/* PMI shared function - MSI_INT_MASK register read-modify-write */
int drv_pmi_shared_msi_int_mask_rd_mod_wr(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, unsigned int apr_idx,
	unsigned int wr_mask, unsigned int *p_regval)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
	return pmi_glb_reg_rd_mod_wr__msi_int_mask(pcie_if_num,
		lock_cntrl, apr_idx, wr_mask, p_regval);
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}


/* PMI shared function - OSCCFG register read */
int drv_pmi_shared_osccfg_rd(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, unsigned int apr_idx,
	unsigned int *p_regval)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
	return pmi_glb_reg_rd__osccfg(pcie_if_num,
		lock_cntrl, apr_idx, p_regval);
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}


/* PMI shared function - OSCCFG register write */
int drv_pmi_shared_osccfg_wr(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, unsigned int apr_idx,
	unsigned int regval)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
	return pmi_glb_reg_wr__osccfg(pcie_if_num,
		lock_cntrl, apr_idx, regval);
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}


/* PMI shared function - OSCCFG register read-modify-write */
int drv_pmi_shared_osccfg_rd_mod_wr(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, unsigned int apr_idx,
	unsigned int wr_mask, unsigned int *p_regval)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
	return pmi_glb_reg_rd_mod_wr__osccfg(pcie_if_num,
		lock_cntrl, apr_idx, wr_mask, p_regval);
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

/* PMI shared function - open the intenal device instance
*/
int drv_pmi_shared_internal_dev_open(
	int pcie_if_num, int dev_num, unsigned int lock_cntrl)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_user_instance_s *p_instance = IFX_NULL;

	if (dev_num >= DSL_PMI_G_CFG_USED_DEVS)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - shared internal open, invalid device num %d" PMI_CRLF,
			dev_num));
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	(void)drv_pmi_cfg_lock_get();
	/* check if the requested device already exists
	   --> lets do the device_create by the normal sequence
	   --> if not return error */
	if (!p_dsl_pmi_drv_dev_context[dev_num])
	{
		(void)drv_pmi_cfg_lock_release();
		PMI_USR_ERR(PMI, ("DSL PMI - shared internal open, dev[%02d] still not exists" PMI_CRLF,
			dev_num));
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}

	/* check if the internal instance is already open
	   --> if yes return success */
	if (p_dsl_pmi_drv_internal_inst[dev_num])
	{
		(void)drv_pmi_cfg_lock_release();
		return IFX_SUCCESS;
	}
	(void)drv_pmi_cfg_lock_release();

	retval = drv_pmi_instance_open(&p_instance, (IFX_uint8_t)dev_num);
	if (retval)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - shared internal open, can't create dev[%d] instance (ret=%d)" PMI_CRLF,
			dev_num, retval));
		return PMI_ERR(RET_PMI_CREATE);
	}

	(void)drv_pmi_cfg_lock_get();
	/* ensure that the instance was not created by another task */
	if (p_dsl_pmi_drv_internal_inst[dev_num])
	{
		(void)drv_pmi_cfg_lock_release();
		(void)drv_pmi_instance_close(&p_instance);
		return IFX_SUCCESS;
	}

	DSL_PMI_INST_USE_CNT_SET(p_instance, 0);
	DSL_PMI_INST_INTERN_TASK_PID_SET(p_instance);
	DSL_PMI_INST_INTERN_TASK_VID_SET(p_instance);
	DSL_PMI_INST_INTERN_TASK_NAME_SET(p_instance, "cb_internal");

	p_dsl_pmi_drv_internal_inst[dev_num] = p_instance;
	(void)drv_pmi_cfg_lock_release();

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */
}

/* PMI shared function - open the intenal device instance
*/
int drv_pmi_internal_dev_therm_open(
	int dev_num)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_user_instance_s *p_instance = IFX_NULL;

	if (dev_num >= DSL_PMI_G_CFG_USED_DEVS)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - shared internal thermal open, invalid device num %d" PMI_CRLF,
			dev_num));
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	/* check if the requested device already exists
	   --> lets do the device_create by the normal sequence
	   --> if not return error */
	if (!p_dsl_pmi_drv_dev_context[dev_num])
	{
		PMI_USR_ERR(PMI, ("DSL PMI - shared internal thermal open, dev[%02d] still not exists" PMI_CRLF,
			dev_num));
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}

	/* check if the internal instance is already open
	   --> if yes return success */
	if (p_dsl_pmi_drv_internal_inst_therm[dev_num])
	{
		return IFX_SUCCESS;
	}

	retval = drv_pmi_instance_open(&p_instance, (IFX_uint8_t)dev_num);
	if (retval)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - shared internal thermal open, can't create dev[%d] instance (ret=%d)" PMI_CRLF,
			dev_num, retval));
		return PMI_ERR(RET_PMI_CREATE);
	}

	/* ensure that the instance was not created by another task */
	if (p_dsl_pmi_drv_internal_inst_therm[dev_num])
	{
		(void)drv_pmi_instance_close(&p_instance);
		return IFX_SUCCESS;
	}

	DSL_PMI_INST_USE_CNT_SET(p_instance, 0);
	DSL_PMI_INST_INTERN_TASK_PID_SET(p_instance);
	DSL_PMI_INST_INTERN_TASK_VID_SET(p_instance);
	DSL_PMI_INST_INTERN_TASK_NAME_SET(p_instance, "cb_thermal");

	p_dsl_pmi_drv_internal_inst_therm[dev_num] = p_instance;

	return IFX_SUCCESS;
}

/* PMI shared function - close the intenal device instance
*/
int drv_pmi_shared_internal_dev_close(
	int pcie_if_num, int dev_num, unsigned int lock_cntrl)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
	IFX_int_t retval = IFX_ERROR;
	struct dsl_pmi_user_instance_s *p_instance = IFX_NULL;

	if (dev_num >= DSL_PMI_G_CFG_USED_DEVS)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - shared internal close, invalid device num %d" PMI_CRLF,
			dev_num));
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	(void)drv_pmi_cfg_lock_get();
	if (!p_dsl_pmi_drv_internal_inst[dev_num])
	{
		(void)drv_pmi_cfg_lock_release();
		return IFX_SUCCESS;
	}
	p_instance = p_dsl_pmi_drv_internal_inst[dev_num];
	p_dsl_pmi_drv_internal_inst[dev_num] = IFX_NULL;
	(void)drv_pmi_cfg_lock_release();

	if (p_instance)
		{retval = drv_pmi_instance_close(&p_instance);}

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */
}


/* PMI shared function - message send via the intenal device instance
*/
int drv_pmi_shared_internal_dev_msg_send(
	int pcie_if_num, int dev_num, unsigned int lock_cntrl,
	struct dsl_pmi_ioctl_dev_message_send_s *p_ioctl_arg)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_user_instance_s *p_instance = IFX_NULL;

	if (dev_num >= DSL_PMI_G_CFG_USED_DEVS)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - shared internal send, invalid device num %d" PMI_CRLF,
			dev_num));
		p_ioctl_arg->cntrl.nerror = PMI_ERR(RET_PMI_INVAL_ARGS);
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	(void)drv_pmi_cfg_lock_get();
	if (g_dsl_pmi_exit_activ)
	{
		(void)drv_pmi_cfg_lock_release();
		return PMI_ERR(RET_PMI_CFG_SHUTDOWN);
	}

	/* check if the internal instance is already open
	   --> if no return error */
	p_instance = p_dsl_pmi_drv_internal_inst[dev_num];
	if (!p_instance)
	{
		(void)drv_pmi_cfg_lock_release();
		PMI_USR_ERR(PMI, ("DSL PMI - shared internal send, dev[%02d]: dev not open" PMI_CRLF,
			dev_num));
		return PMI_ERR(RET_PMI_NODEV);
	}
	(void)drv_pmi_cfg_lock_release();

	(void)pmios_lockget(&p_instance->i_lock);
	DSL_PMI_INST_USE_CNT_INC(p_instance);
	if ((retval = drv_pmi_usr_msg_send(
		p_instance, &p_ioctl_arg->wrmsg, &p_ioctl_arg->ackmsg, IFX_TRUE)) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - shared internal send, dev[%02d]: send failed (ret=%d)" PMI_CRLF,
			dev_num, retval));
	}
	DSL_PMI_INST_USE_CNT_DEC(p_instance);
	(void)pmios_lockrelease(&p_instance->i_lock);

	p_ioctl_arg->cntrl.nerror = retval;

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3) */
}

int pmi_fw_temp_read_msg_send(
	struct dsl_pmi_user_instance_s *p_instance,
	int *p_temperature)
{
/* thermal sensor reports sometimes a special value */
#define VRX618_TEMP_UNAVAILABLE 250
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_ioctl_dev_message_s wrmsg;
	struct dsl_pmi_ioctl_dev_message_s ackmsg;
	struct vrx618_cmd_temp_read cmd;
	struct vrx618_ack_temp_read ack;
	struct dsl_pmi_dev_context_s *p_device = IFX_NULL;

	p_device = p_instance->p_device;

	pmios_memset(&wrmsg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_message_s));
	pmios_memset(&ackmsg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_message_s));
	pmios_memset(&cmd, 0x0, sizeof(struct vrx618_cmd_temp_read));
	pmios_memset(&ack, 0x0, sizeof(struct vrx618_ack_temp_read));
	
	cmd.NumRead = sizeof(struct vrx618_ack_temp_read);

	wrmsg.msgid = VRX618_CMD_TEMP_READ;
	wrmsg.control = 0x00D0;
	wrmsg.offset = 0;
	wrmsg.paylsize_byte = sizeof(struct vrx618_cmd_temp_read);
	wrmsg.ppayload = (unsigned short *)&cmd;
	ackmsg.paylsize_byte = sizeof(ack);
	ackmsg.ppayload = (unsigned short *)&ack;
	if ((retval = drv_pmi_usr_msg_send(
		p_instance, &wrmsg, &ackmsg, IFX_TRUE)) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI,
			("PMI[%02d]: %s - send msg buffer configuration failed (ret=%d)!" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), __func__,
			retval));
		return retval;
	}

	/* check for FW error */
	/* return in milli °C, FW provide 0.5°C */
	if ((int)ack.TempTop != (int)VRX618_TEMP_UNAVAILABLE)
		*p_temperature = ack.TempTop * 500;

	return retval;
}


