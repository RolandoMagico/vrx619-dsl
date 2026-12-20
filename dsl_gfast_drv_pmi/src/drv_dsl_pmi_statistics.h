#ifndef _DRV_DSL_PMI_STATISTICS_H
#define _DRV_DSL_PMI_STATISTICS_H
/****************************************************************************

         Copyright (c) 2020 - 2021 MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Phy Management Interface (PMI) Driver - Statistics.
*/

#ifdef __cplusplus
   extern "C" {
#endif

#include "drv_dsl_pmi_config.h"

#if (DSL_PMI_SUPPORT_STATISTICS == 1)

#define PMI_STAT_INT_MSI0_INC(P_DEVICE)		((P_DEVICE)->dev_statistic.int_msi0++)
#define PMI_STAT_INT_MSI1_INC(P_DEVICE)		((P_DEVICE)->dev_statistic.int_msi1++)
#define PMI_STAT_INT_MSG0_INC(P_DEVICE)		((P_DEVICE)->dev_statistic.int_msg0++)
#define PMI_STAT_INT_MISC_INC(P_DEVICE)		((P_DEVICE)->dev_statistic.int_misc++)

#define PMI_STAT_RMSG_INC(P_DEVICE)		((P_DEVICE)->dev_statistic.recvmsg++)
#define PMI_STAT_RMSG_ERR_INC(P_DEVICE)		((P_DEVICE)->dev_statistic.recvmsgerr++)
#define PMI_STAT_RMSG_DISCARD_INC(P_DEVICE)	((P_DEVICE)->dev_statistic.recvmsgdiscard++)

#define PMI_STAT_CMD_INC(P_DEVICE)		((P_DEVICE)->dev_statistic.sendmsg++)
#define PMI_STAT_CMD_ERR_INC(P_DEVICE)		((P_DEVICE)->dev_statistic.sendmsgerr++)
#define PMI_STAT_ACK_DISCARD_INC(P_DEVICE)	((P_DEVICE)->dev_statistic.recvackdiscard++)
#define PMI_STAT_ACK_INC(P_DEVICE)		((P_DEVICE)->dev_statistic.recvack++)
#define PMI_STAT_EVT_INC(P_DEVICE)		((P_DEVICE)->dev_statistic.recvnfc++)
#define PMI_STAT_EVT_DIST_INC(P_DEVICE)		((P_DEVICE)->dev_statistic.recvnfcdist++)
#define PMI_STAT_EVT_DISCARD_INC(P_DEVICE)	((P_DEVICE)->dev_statistic.recvnfcdiscard++)
#define PMI_STAT_EVT_DIST_DISCARD_INC(P_DEVICE)	((P_DEVICE)->dev_statistic.recvnfcdistdiscard++)
#define PMI_STAT_EVT_TAN_MISMATCH_INC(P_DEVICE)	((P_DEVICE)->dev_statistic.recvnfctanmismatch++)
#define PMI_STAT_EVT_EXT_INSERT_INC(P_DEVICE)	((P_DEVICE)->dev_statistic.insextevt++)

#define PMI_STAT_FL_INC(P_DEVICE)		((P_DEVICE)->dev_statistic.fwload++)
#define PMI_STAT_FL_ERR_INC(P_DEVICE)		((P_DEVICE)->dev_statistic.fwloaderr++)
#define PMI_STAT_DL_INC(P_DEVICE)		((P_DEVICE)->dev_statistic.fwdl++)
#define PMI_STAT_DL_ERR_INC(P_DEVICE)		((P_DEVICE)->dev_statistic.fwdlerr++)

#define PMI_STAT_SW_RST_INC(P_DEVICE)		((P_DEVICE)->dev_statistic.drvswrst++)
#define PMI_STAT_HW_RST_INC(P_DEVICE)		((P_DEVICE)->dev_statistic.meihwrst++)

#else

#define PMI_STAT_INT_MSI0_INC(P_DEVICE)
#define PMI_STAT_INT_MSI1_INC(P_DEVICE)
#define PMI_STAT_INT_MSG0_INC(P_DEVICE)
#define PMI_STAT_INT_MISC_INC(P_DEVICE)

#define PMI_STAT_RMSG_INC(P_DEVICE)
#define PMI_STAT_RMSG_ERR_INC(P_DEVICE)
#define PMI_STAT_RMSG_DISCARD_INC(P_DEVICE)

#define PMI_STAT_CMD_INC(P_DEVICE)
#define PMI_STAT_CMD_ERR_INC(P_DEVICE)
#define PMI_STAT_ACK_INC(P_DEVICE)
#define PMI_STAT_ACK_DISCARD_INC(P_DEVICE)
#define PMI_STAT_EVT_INC(P_DEVICE)
#define PMI_STAT_EVT_DIST_INC(P_DEVICE)
#define PMI_STAT_EVT_DISCARD_INC(P_DEVICE)
#define PMI_STAT_EVT_DIST_DISCARD_INC(P_DEVICE)
#define PMI_STAT_EVT_TAN_MISMATCH_INC(P_DEVICE)
#define PMI_STAT_EVT_EXT_INSERT_INC(P_DEVICE)

#define PMI_STAT_DL_INC(P_DEVICE)
#define PMI_STAT_DL_ERR_INC(P_DEVICE)

#define PMI_STAT_SW_RST_INC(P_DEVICE)
#define PMI_STAT_HW_RST_INC(P_DEVICE)

#endif	/* #if (DSL_PMI_SUPPORT_STATISTICS == 1) */


#if (DSL_PMI_SUPPORT_STATISTICS == 1) && (DSL_PMI_SUPPORT_DBG_STREAMS == 1)

#define PMI_STAT_DBST_D2H_MSG_TOTAL_INC(P_DEVICE) \
	((P_DEVICE)->dbst_dev_statistic.dbst_d2h_msg_total++)
#define PMI_STAT_DBST_D2H_MSG_TOTAL_SIZE_INC(P_DEVICE, DATA_SIZE) \
	do {\
		(P_DEVICE)->dbst_dev_statistic.dbst_d2h_msg_total_size += (DATA_SIZE); \
	} while (0)
#define PMI_STAT_DBST_D2H_MSG_PROC_INC(P_DEVICE) \
	((P_DEVICE)->dbst_dev_statistic.dbst_d2h_msg_proc++)
#define PMI_STAT_DBST_D2H_MSG_PROC_SIZE_INC(P_DEVICE, DATA_SIZE) \
	do { \
		(P_DEVICE)->dbst_dev_statistic.dbst_d2h_msg_proc_size += (DATA_SIZE); \
	} while (0)

#define PMI_STAT_DBST_H2B_MSG_INC(P_DEVICE) \
	((P_DEVICE)->dbst_dev_statistic.dbst_h2b_msg++)
#define PMI_STAT_DBST_H2B_MSG_SIZE_INC(P_DEVICE, DATA_SIZE) \
	do { \
		(P_DEVICE)->dbst_dev_statistic.dbst_h2b_msg_size += (DATA_SIZE); \
	} while (0)
#define PMI_STAT_DBST_B2U_MSG_INC(P_DEVICE) \
	((P_DEVICE)->dbst_dev_statistic.dbst_b2u_msg++)
#define PMI_STAT_DBST_B2U_MSG_SIZE_INC(P_DEVICE, DATA_SIZE) \
	do { \
		(P_DEVICE)->dbst_dev_statistic.dbst_b2u_msg_size += (DATA_SIZE); \
	} while (0)

#define PMI_STAT_DBST_D2H_MSG_DISC_NOINIT_INC(P_DEVICE) \
	((P_DEVICE)->dbst_dev_statistic.dbst_d2h_msg_disc_noinit++)
#define PMI_STAT_DBST_D2H_MSG_DISC_NOINIT_SIZE_INC(P_DEVICE, DATA_SIZE) \
	do { \
		(P_DEVICE)->dbst_dev_statistic.dbst_d2h_msg_disc_noinit_size += (DATA_SIZE); \
	} while (0)
#define PMI_STAT_DBST_D2H_MSG_DISC_DISABLE_INC(P_DEVICE) \
	((P_DEVICE)->dbst_dev_statistic.dbst_d2h_msg_disc_disable++)
#define PMI_STAT_DBST_D2H_MSG_DISC_DISABLE_SIZE_INC(P_DEVICE, DATA_SIZE) \
	do { \
		(P_DEVICE)->dbst_dev_statistic.dbst_d2h_msg_disc_disable_size += (DATA_SIZE); \
	} while (0)

#define PMI_STAT_DBST_D2H_MSG_DISC_RD_ERR_INC(P_DEVICE) \
	((P_DEVICE)->dbst_dev_statistic.dbst_d2h_msg_disc_rd_err++)
#define PMI_STAT_DBST_D2H_MSG_DISC_RD_ERR_SIZE_INC(P_DEVICE, DATA_SIZE) \
	do { \
		(P_DEVICE)->dbst_dev_statistic.dbst_d2h_msg_disc_rd_err_size += (DATA_SIZE); \
	} while (0)
#define PMI_STAT_DBST_D2H_MSG_DISC_RD_CONFLICT_INC(P_DEVICE) \
	((P_DEVICE)->dbst_dev_statistic.dbst_d2h_msg_disc_rd_conflict++)
#define PMI_STAT_DBST_D2H_MSG_DISC_RD_CONFLICT_SIZE_INC(P_DEVICE, DATA_SIZE) \
	do { \
		(P_DEVICE)->dbst_dev_statistic.dbst_d2h_msg_disc_rd_conflict_size += (DATA_SIZE); \
	} while (0)

#define PMI_STAT_DBST_D2H_MSG_DISC_FIFO_FULL_INC(P_DEVICE) \
	((P_DEVICE)->dbst_dev_statistic.dbst_d2h_msg_disc_fifo_full++)
#define PMI_STAT_DBST_D2H_MSG_DISC_FIFO_FULL_SIZE_INC(P_DEVICE, DATA_SIZE) \
	do { \
		(P_DEVICE)->dbst_dev_statistic.dbst_d2h_msg_disc_fifo_full_size += (DATA_SIZE); \
	} while (0)
#define PMI_STAT_DBST_H2B_MSG_RING_OVER_WR_INC(P_DEVICE) \
	((P_DEVICE)->dbst_dev_statistic.dbst_h2b_msg_ring_over_wr++)
#define PMI_STAT_DBST_H2B_MSG_RING_OVER_WR_SIZE_INC(P_DEVICE, DATA_SIZE) \
	do { \
		(P_DEVICE)->dbst_dev_statistic.dbst_h2b_msg_ring_over_size += (DATA_SIZE); \
	} while (0)

#define PMI_STAT_DBST_CORRUPT_MSG_INC(P_DEVICE) \
	((P_DEVICE)->dbst_dev_statistic.dbst_corrupt_msg++)

#define PMI_STAT_DBST_DEV_OVERFLOW_INC(P_DEVICE) \
	((P_DEVICE)->dbst_dev_statistic.dbst_dev_overflow++)
#define PMI_STAT_DBST_DEV_OVERFLOW_GET(P_DEVICE) \
	((P_DEVICE)->dbst_dev_statistic.dbst_dev_overflow)

#define PMI_STAT_DBST_TAN_LOST_INC(P_DEVICE) \
	((P_DEVICE)->dbst_dev_statistic.dbst_tan_lost++)
#define PMI_STAT_DBST_TAN_LOST_GET(P_DEVICE) \
	((P_DEVICE)->dbst_dev_statistic.dbst_tan_lost)

#define PMI_STAT_DBST_FIFO_BUF_OVFL_INC(P_DEVICE) \
	((P_DEVICE)->dbst_dev_statistic.dbst_fifo_buf_ovfl++)
#define PMI_STAT_DBST_FIFO_BUF_OVFL_SEND_INC(P_DEVICE) \
	((P_DEVICE)->dbst_dev_statistic.dbst_fifo_buf_ovfl_send++)

#else

#define PMI_STAT_DBST_D2H_MSG_TOTAL_INC(P_DEVICE)
#define PMI_STAT_DBST_D2H_MSG_TOTAL_SIZE_INC(P_DEVICE, DATA_SIZE)
#define PMI_STAT_DBST_D2H_MSG_PROC_INC(P_DEVICE)
#define PMI_STAT_DBST_D2H_MSG_PROC_SIZE_INC(P_DEVICE, DATA_SIZE)

#define PMI_STAT_DBST_H2B_MSG_INC(P_DEVICE)
#define PMI_STAT_DBST_H2B_MSG_SIZE_INC(P_DEVICE, DATA_SIZE)
#define PMI_STAT_DBST_B2U_MSG_INC(P_DEVICE)
#define PMI_STAT_DBST_B2U_MSG_SIZE_INC(P_DEVICE, DATA_SIZE)

#define PMI_STAT_DBST_D2H_MSG_DISC_NOINIT_INC(P_DEVICE)
#define PMI_STAT_DBST_D2H_MSG_DISC_NOINIT_SIZE_INC(P_DEVICE, DATA_SIZE)
#define PMI_STAT_DBST_D2H_MSG_DISC_DISABLE_INC(P_DEVICE)
#define PMI_STAT_DBST_D2H_MSG_DISC_DISABLE_SIZE_INC(P_DEVICE, DATA_SIZE)

#define PMI_STAT_DBST_D2H_MSG_DISC_RD_ERR_INC(P_DEVICE)
#define PMI_STAT_DBST_D2H_MSG_DISC_RD_ERR_SIZE_INC(P_DEVICE, DATA_SIZE)
#define PMI_STAT_DBST_D2H_MSG_DISC_RD_CONFLICT_INC(P_DEVICE)
#define PMI_STAT_DBST_D2H_MSG_DISC_RD_CONFLICT_SIZE_INC(P_DEVICE, DATA_SIZE)

#define PMI_STAT_DBST_D2H_MSG_DISC_FIFO_FULL_INC(P_DEVICE)
#define PMI_STAT_DBST_D2H_MSG_DISC_FIFO_FULL_SIZE_INC(P_DEVICE, DATA_SIZE)
#define PMI_STAT_DBST_H2B_MSG_RING_OVER_WR_INC(P_DEVICE)
#define PMI_STAT_DBST_H2B_MSG_RING_OVER_WR_SIZE_INC(P_DEVICE, DATA_SIZE)

#define PMI_STAT_DBST_CORRUPT_MSG_INC(P_DEVICE)

#define PMI_STAT_DBST_DEV_OVERFLOW_INC(P_DEVICE)
#define PMI_STAT_DBST_DEV_OVERFLOW_GET(P_DEVICE)	(-1)
#define PMI_STAT_DBST_TAN_LOST_INC(P_DEVICE)
#define PMI_STAT_DBST_TAN_LOST_GET(P_DEVICE)	(-1)


#define PMI_STAT_DBST_FIFO_BUF_OVFL_INC(P_DEVICE)
#define PMI_STAT_DBST_FIFO_BUF_OVFL_SEND_INC(P_DEVICE)

#endif	/* #if (DSL_PMI_SUPPORT_STATISTICS == 1) && (DSL_PMI_SUPPORT_DBG_STREAMS == 1) */


#if (DSL_PMI_SUPPORT_STATISTICS == 1) && (DSL_PMI_SUPPORT_TFW == 1)

#define PMI_STAT_TFW_D2H_MSG_TOTAL_INC(P_DEVICE) \
	((P_DEVICE)->tfw_statistic.tfw_d2h_msg_total++)
#define PMI_STAT_TFW_D2H_MSG_TOTAL_SIZE_INC(P_DEVICE, DATA_SIZE) \
	do {\
		(P_DEVICE)->tfw_statistic.tfw_d2h_msg_total_size += (DATA_SIZE); \
	} while (0)
#define PMI_STAT_TFW_D2H_MSG_TOTAL_DISC_INC(P_DEVICE) \
	((P_DEVICE)->tfw_statistic.tfw_d2h_msg_total_disc++)
#define PMI_STAT_TFW_D2H_MSG_TOTAL_DISC_SIZE_INC(P_DEVICE, DATA_SIZE) \
	do {\
		(P_DEVICE)->tfw_statistic.tfw_d2h_msg_total_disc_size += (DATA_SIZE); \
	} while (0)

#define PMI_STAT_TFW_EVT_PROC_INC(P_DEVICE) \
	((P_DEVICE)->tfw_statistic.tfw_evt_proc++)
#define PMI_STAT_TFW_EVT_PROC_SIZE_INC(P_DEVICE, DATA_SIZE) \
	do {\
		(P_DEVICE)->tfw_statistic.tfw_evt_proc_size += (DATA_SIZE); \
	} while (0)
#define PMI_STAT_TFW_EVT_PROC_DISC_INC(P_DEVICE) \
	((P_DEVICE)->tfw_statistic.tfw_evt_proc_disc++)
#define PMI_STAT_TFW_EVT_PROC_DISC_SIZE_INC(P_DEVICE, DATA_SIZE) \
	do {\
		(P_DEVICE)->tfw_statistic.tfw_evt_proc_disc_size += (DATA_SIZE); \
	} while (0)

#define PMI_STAT_TFW_EVT_B2U_INC(P_DEVICE) \
	((P_DEVICE)->tfw_statistic.tfw_evt_b2u++)
#define PMI_STAT_TFW_EVT_B2U_SIZE_INC(P_DEVICE, DATA_SIZE) \
	do {\
		(P_DEVICE)->tfw_statistic.tfw_evt_b2u_size += (DATA_SIZE); \
	} while (0)

#define PMI_STAT_TFW_EVT_PROC_STOP_INC(P_DEVICE) \
	((P_DEVICE)->tfw_statistic.tfw_n_sect_ind_stop++)
#define PMI_STAT_TFW_EVT_PROC_START_INC(P_DEVICE) \
	((P_DEVICE)->tfw_statistic.tfw_n_sect_ind_start++)
#define PMI_STAT_TFW_EVT_PROC_FLUSH_INC(P_DEVICE) \
	((P_DEVICE)->tfw_statistic.tfw_n_sect_ind_flush++)

#else
#define PMI_STAT_TFW_D2H_MSG_TOTAL_INC(P_DEVICE)
#define PMI_STAT_TFW_D2H_MSG_TOTAL_SIZE_INC(P_DEVICE, DATA_SIZE)
#define PMI_STAT_TFW_D2H_MSG_TOTAL_DISC_INC(P_DEVICE)
#define PMI_STAT_TFW_D2H_MSG_TOTAL_DISC_SIZE_INC(P_DEVICE, DATA_SIZE)

#define PMI_STAT_TFW_EVT_PROC_INC(P_DEVICE)
#define PMI_STAT_TFW_EVT_PROC_SIZE_INC(P_DEVICE, DATA_SIZE)
#define PMI_STAT_TFW_EVT_PROC_DISC_INC(P_DEVICE)
#define PMI_STAT_TFW_EVT_PROC_DISC_SIZE_INC(P_DEVICE, DATA_SIZE)

#define PMI_STAT_TFW_EVT_B2U_INC(P_DEVICE)
#define PMI_STAT_TFW_EVT_B2U_SIZE_INC(P_DEVICE, DATA_SIZE)

#define PMI_STAT_TFW_EVT_PROC_STOP_INC(P_DEVICE)
#define PMI_STAT_TFW_EVT_PROC_START_INC(P_DEVICE)
#define PMI_STAT_TFW_EVT_PROC_FLUSH_INC(P_DEVICE)

#endif	/* #if (DSL_PMI_SUPPORT_STATISTICS == 1) && (DSL_PMI_SUPPORT_TFW == 1) */


#ifdef __cplusplus
}
#endif

#endif      /* #ifndef _DRV_DSL_PMI_STATISTICS_H */



