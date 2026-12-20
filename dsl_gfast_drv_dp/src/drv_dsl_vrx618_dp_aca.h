#ifndef _DRV_DSL_VRX618_DP_ACA_H
#define _DRV_DSL_VRX618_DP_ACA_H
/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   DSL G.Fast VRX618 Datapath Driver - ACA defines and interface
*/

#ifdef __cplusplus
extern "C"
{
#endif

#include "drv_dsl_vrx618_dp_if.h"

#define NAMED_MASKED_FLAGS_DEF(FLAG_NAME) \
	(((FLAG_NAME##_DEF) << FLAG_NAME##_POS) & (FLAG_NAME##_MASK))

#define NAMED_MASKED_FLAGS(FLAG_VAL, FLAG_NAME) \
	(((FLAG_VAL) << FLAG_NAME##_POS) & FLAG_NAME##_MASK)

#define REG_MASKED_FLAGS_GET(REG, FLAG_NAME) \
	(((REG) & FLAG_NAME##_MASK) >> FLAG_NAME##_POS)

#if 1
#define REG_MASKED_FLAGS_SET(REG, FLAG_VAL, FLAG_NAME) \
	/*lint -e{717}*/ \
	do {(REG) = (\
		((REG) & ~(FLAG_NAME##_MASK)) | \
		(((FLAG_VAL) << FLAG_NAME##_POS) & FLAG_NAME##_MASK) ); \
	} while (0)
#else
#define REG_MASKED_FLAGS_SET(REG, FLAG_VAL, FLAG_NAME) \
	/*lint -e{717}*/ \
	do {(REG) = \
		(((REG) & ~(FLAG_NAME##_MASK)) | (NAMED_MASKED_FLAGS(FLAG_VAL, FLAG_NAME))); \
	} while (0)
#endif

extern int dsl_dp_aca_hif_setup(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int ep_id,
	const unsigned int pcie_if_num);

extern int dsl_dp_aca_hif_reset(
	dsl_dp_plat_ctx_t *p_plat_ctx);

extern int dsl_dp_aca_hw_write_aca_fw_prepare(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int ep_id,
	const unsigned int pcie_if_num);

extern int dsl_dp_aca_hw_write_dma_init(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int ep_id,
	const unsigned int pcie_if_num);

extern int dsl_dp_aca_hw_write_aca_fw(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int ep_id,
	const unsigned int pcie_if_num);

extern int dsl_dp_aca_hw_write_hif_rx_buf(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int ep_id,
	const unsigned int pcie_if_num);

extern int dsl_dp_aca_device_start(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int ep_id,
	const unsigned int pcie_if_num,
	const int b_start,
	const unsigned int target_mask);

extern int dsl_dp_aca_device_stop(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int pcie_if_num,
	const int b_rst,
	unsigned int *p_target_mask);

extern int dsl_dp_aca_device_xbar_shutdown(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int pcie_if_num);

extern int dsl_dp_aca_device_start_stop_stat_get(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int pcie_if_num,
	unsigned int *p_target_mask);

extern int dsl_dp_aca_device_magic_get(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int ep_id,
	const unsigned int pcie_if_num,
	unsigned int *p_magic);

/* host descriptor counter */
extern int dsl_dp_aca_device_hd_cnt_get(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int pcie_if_num,
	const unsigned int n_cnt,
	unsigned int *p_cnt);

/* activation counter */
extern int dsl_dp_aca_device_act_cnt_get(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int pcie_if_num,
	const unsigned int n_cnt,
	unsigned int *p_cnt);

/* control operation - stop HW upstream */
extern int dsl_dp_aca_op_cntrl_stop_hw_us(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int pcie_if_num,
	const unsigned int tout_ms,
	unsigned int *p_lost_cnt);


extern int dsl_dp_aca_op_cntrl_stop_hw_ds(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int pcie_if_num,
	const unsigned int tout_ms,
	unsigned int *p_lost_cnt);

extern unsigned int dsl_dp_aca_umt_msg_addr(void);

#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_DSL_VRX618_DP_ACA_H */


