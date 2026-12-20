#ifndef _DRV_DSL_PMI_DEV_ACCESS_H
#define _DRV_DSL_PMI_DEV_ACCESS_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Phy Management Interface (PMI) device access functions.
*/

#ifdef __cplusplus
   extern "C" {
#endif

#include "ifx_types.h"
#include "drv_dsl_pmi_config.h"
#include "dsl_pmi_msg_defines.h"
#include "drv_dsl_pmi_interface.h"
#include "drv_dsl_pmi_debug.h"
#include "drv_dsl_pmi_api.h"

/* ============================================================================
   Exports
   ========================================================================= */

/**
   Write to a Device Register.

\param
   p_device device context.
\param
   e_reg_type  selects the device register block
\param
   reg_idx device register index.
\param
   apr_idx selects the APR register to be used (if required)
\param
   reg_val new reg value to set.

\return
   0 if the cmd allowed in the current state
   -1 cmd not allowed in the current state.
*/
extern IFX_int_t dsl_pmi_dev_reg_set(
	struct dsl_pmi_dev_context_s *p_device,
	enum dsl_pmi_device_reg_type_e e_reg_type,
	IFX_uint_t reg_idx,
	IFX_uint_t apr_idx,
	IFX_uint32_t regval);

/**
   Read a Device Register

\param
   p_device device context.
\param
   e_reg_type  selects the device register block
\param
   reg_idx  device register index.
\param
   apr_idx selects the APR register to be used (if required)
\param
   p_reg_val  return pointer for the reg value.

\return
   0 if the cmd allowed in the current state
   -1 cmd not allowed in the current state.
*/
extern IFX_int_t dsl_pmi_dev_reg_get(
	struct dsl_pmi_dev_context_s *p_device,
	enum dsl_pmi_device_reg_type_e e_reg_type,
	IFX_uint_t reg_idx,
	IFX_uint_t apr_idx,
	IFX_uint32_t *p_regval);

/**
   Read single 32 bit value from the device.

\param
   pcie_apr_addr  source pcie address (ARP reg already set)
\param
   p_val32  returns the 32 bit value

\return
   0: success
   -1: error
*/
extern IFX_int_t dsl_pmi_dev_raw_read32(
	IFX_uint32_t *p_vrx_addr,
	IFX_uint32_t *p_val32 DSL_PMI_DBG_VAR_SEP
	DSL_PMI_DBG_VAR_DECL(IFX_ulong_t, virt_addr));

/**
   Write single 32 bit value to the device.

\param
   pcie_apr_addr  source pcie address (ARP reg already set)
\param
   val32  32 bit value to write

\return
   0: success
   -1: error
*/
extern IFX_int_t dsl_pmi_dev_raw_write32(
	IFX_uint32_t *p_vrx_addr,
	IFX_uint32_t val32 DSL_PMI_DBG_VAR_SEP
	DSL_PMI_DBG_VAR_DECL(IFX_ulong_t, virt_addr));


extern IFX_int_t dsl_pmi_devmem24_write16(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	IFX_uint_t apr_idx,
	IFX_uint_t count_16,
	IFX_uint16_t *p_data);

extern IFX_int_t dsl_pmi_devmem24_read16(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	IFX_uint_t apr_idx,
	IFX_uint_t count_16,
	IFX_uint16_t *p_data);

extern IFX_int_t dsl_pmi_devmem24_write32(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	IFX_uint_t apr_idx,
	IFX_uint_t count_32,
	IFX_uint32_t *p_data);

extern IFX_int_t dsl_pmi_devmem24_read32(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	IFX_uint_t apr_idx,
	IFX_uint_t count_32,
	IFX_uint32_t *p_data);

extern IFX_int_t dsl_pmi_devmem24_write32_io(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	IFX_uint_t apr_idx,
	IFX_uint_t count_32,
	IFX_uint32_t *p_data);

extern IFX_int_t dsl_pmi_devmem24_read32_io(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	IFX_uint_t apr_idx,
	IFX_uint_t count_32,
	IFX_uint32_t *p_data);


extern IFX_void_t dsl_pmi_dev_d2h_int_get(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t apr_idx,
	IFX_uint32_t *p_d2h_int_status);

extern IFX_void_t dsl_pmi_dev_d2h_int_clear(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t apr_idx,
	IFX_uint32_t int_status);

#define DSL_PMI_PSS_STATE_PSS0	0x0001
#define DSL_PMI_PSS_STATE_PSS1	0x0002
extern IFX_int_t dsl_pmi_device_run_state_get(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t *p_runstate);

extern IFX_int_t dsl_pmi_device_detect(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_dev_interface_s *p_dev_if);

extern IFX_int_t dsl_pmi_device_clock_cfg_set(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t apr_idx,
	IFX_int_t b_clk_up);

extern IFX_int_t dsl_pmi_device_fw_info_read(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_int32_t pss_addr_fw_info_block);

extern IFX_int_t dsl_pmi_device_mbox_addr_set(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t apr_idx);

extern IFX_int_t dsl_pmi_device_mbox_addr_release(
	struct dsl_pmi_dev_context_s *p_device);

#if (DSL_PMI_SUPPORT_DRR_ACCESS == 1)
extern IFX_int_t dsl_pmi_device_drr_addr_get(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t *fw_drr_dev_apr_addr24);
#endif

extern IFX_int_t dsl_pmi_device_reset(
	struct dsl_pmi_dev_context_s *p_device,
	enum dsl_pmi_ioctl_reset_mode_e e_rst_cmd);

extern IFX_int_t dsl_pmi_device_start(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t proc_sel);

extern IFX_int_t dsl_pmi_device_stop(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t proc_sel);

extern IFX_int_t dsl_pmi_dev_reg_raw_set(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t reg_addr,
	IFX_uint32_t regval);

extern IFX_int_t dsl_pmi_dev_reg_raw_get(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t reg_addr,
	IFX_uint32_t *p_regval);

extern IFX_int_t dsl_pmi_dev_mdidbg_rd(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr32,
	IFX_uint32_t dev_dest,
	IFX_int_t sel_pss,
	IFX_uint_t count_32,
	IFX_uint32_t *p_data);

extern IFX_int_t dsl_pmi_dev_mdidbg_wr(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr32,
	IFX_uint32_t dev_dest,
	IFX_int_t sel_pss,
	IFX_uint_t count_32,
	IFX_uint32_t *p_data);

extern IFX_int_t dsl_pmi_dev_msg_write(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_cmd);

extern IFX_int_t dsl_pmi_dev_mb_header_read(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dsl_fw_mb_ctrl_msg_hdr_s *p_mbox_h2d,
	struct pmi_dsl_fw_mb_ctrl_msg_hdr_s *p_mbox_d2h);

extern IFX_int_t dsl_pmi_dev_msg_read(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s **pp_msg);

extern IFX_int_t dsl_pmi_dev_msg_send(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_cmd,
	struct pmi_dev_msg_s *p_ack);

extern IFX_int_t dsl_pmi_page_req_status_get(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t *p_page_req_ctrl);

extern IFX_int_t dsl_pmi_page_req_status_set(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t page_req_ctrl);

extern IFX_void_t pmios_device_irq_disable(
	struct dsl_pmi_dev_context_s *p_device);

extern IFX_void_t pmios_device_irq_enable(
	struct dsl_pmi_dev_context_s *p_device);

#ifdef __cplusplus
}
#endif

#endif      /* #ifndef _DRV_DSL_PMI_DEV_ACCESS_H */



