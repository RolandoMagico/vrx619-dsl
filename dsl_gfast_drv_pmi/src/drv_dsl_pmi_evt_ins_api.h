#ifndef _DRV_DSL_PMI_EVT_INS_API_H
#define _DRV_DSL_PMI_EVT_INS_API_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
Phy Management Interface (PMI) Driver - FW Debug Stream function (API).
*/

/** Set device insert event */
extern IFX_int_t drv_pmi_evt_ins_create(
	struct dsl_pmi_dev_context_s *p_device,
	const struct dsl_pmi_ioctl_evt_ins_create_s *p_ioctl_arg);

/** Release device insert event */
extern IFX_int_t drv_pmi_evt_ins_release(
	struct dsl_pmi_dev_context_s *p_device);

/** Start device insert event */
extern IFX_int_t drv_pmi_evt_ins_start(
	struct dsl_pmi_dev_context_s *p_device);

/** Stop device insert event */
extern IFX_int_t drv_pmi_evt_ins_stop(
	struct dsl_pmi_dev_context_s *p_device);

/** Pause device insert event */
extern IFX_int_t drv_pmi_evt_ins_pause(
	struct dsl_pmi_dev_context_s *p_device);

/** Resume device insert event */
extern IFX_int_t drv_pmi_evt_ins_resume(
	struct dsl_pmi_dev_context_s *p_device);

#endif /* #ifndef _DRV_DSL_PMI_EVT_INS_API_H */