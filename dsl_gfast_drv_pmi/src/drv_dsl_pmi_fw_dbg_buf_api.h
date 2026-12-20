#ifndef _DRV_DSL_PMI_FW_DBG_BUF_API_H
#define _DRV_DSL_PMI_FW_DBG_BUF_API_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Phy Management Interface (PMI) Driver - FW Debug Buffer functionality.
*/

#ifdef __cplusplus
   extern "C" {
#endif

#include "ifx_types.h"
#include "drv_dsl_pmi_debug.h"
#include "drv_dsl_pmi_api.h"

/**
   Setup the FW debug buffer.

\param
   p_instance   Instance context data

\param
   size   Buffer size in bytes

\return
   0 success
   < 0 error occured.
*/
extern IFX_int_t pmi_fw_dbg_buf_setup(
	struct dsl_pmi_user_instance_s *p_instance,
	IFX_uint32_t size);

/**
   Set availability of the debug buffer for FW.

\param
   p_instance   Instance context data

\param
   enable   (0 = disable; 1 = enable) Set availability of Debug Buffer

\return
   0 success
   < 0 error occured.
*/
extern IFX_int_t pmi_fw_dbg_buf_availability_set(
	struct dsl_pmi_user_instance_s *p_instance,
	unsigned int enable);

/**
   Trigger the FW debug buffer release for all available devices.

\return
   0 success
   < 0 error occured.
*/
extern IFX_int_t pmi_fw_dbg_buf_release_all(void);

/**
   Release the FW debug buffer.

\param
   p_instance   Instance context data
\param
   p_device   Device context data
\param
   b_force   force the release of the debug buffer.

\remarks
   When instance context in unknown try to procedd using device context.
   In other cases by default NULL.

\return
   0 success
   < 0 error occured.
*/
extern IFX_int_t pmi_fw_dbg_buf_release(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_dev_context_s *p_device,
	const int b_force);

/**
   Get status information of the FW debug buffer.

\param
   p_instance   Instance context data

\param
   p_size   Buffer size in bytes information

\param
   p_availability   (0 = disabled; 1 = enabled) Availability status of Debug Buffer

\return
   0 success
   < 0 error occured.
*/
extern IFX_int_t pmi_fw_dbg_buf_status_get(
	struct dsl_pmi_user_instance_s *p_instance,
	IFX_uint32_t *p_size,
	IFX_boolean_t *p_availability);

#ifdef __cplusplus
}
#endif

#endif      /* #ifndef _DRV_DSL_PMI_FW_DBG_BUF_API_H */
