#ifndef _DRV_DSL_PMI_TFW_API_H
#define _DRV_DSL_PMI_TFW_API_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Phy Management Interface (PMI) Driver - EOC Transparent Forwarding (TFW) (API).
*/

#ifdef __cplusplus
   extern "C" {
#endif

#include "ifx_types.h"

#include "drv_dsl_pmi_config.h"
#include "drv_dsl_pmi_osmap.h"
#include "drv_dsl_pmi_interface.h"
#include "drv_dsl_pmi_api.h"


/* TFW: release the TFW configuration
*/
extern IFX_int_t drv_pmi_tfw_dev_config_release(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_tfw_dev_cfg_release_s *p_dev_cfg_release);

/* TFW: set the given TFW configuration
*/
extern IFX_int_t drv_pmi_tfw_dev_config_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_tfw_dev_config_s *p_tfw_dev_config);

/* TFW: return the current TFW configuration
*/
extern IFX_int_t drv_pmi_tfw_dev_config_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_tfw_dev_config_s *p_tfw_dev_config);

/* TFW: return the current TFW Status
*/
extern IFX_int_t drv_pmi_tfw_status_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_tfw_status_s *p_tfw_status);

/* TFW: reset the current TFW configuration
*/
extern IFX_int_t drv_pmi_tfw_reset(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_tfw_reset_s *p_tfw_reset);

/* TFW: activate/deactive drv config for the TFW data transfer
*/
extern IFX_int_t drv_pmi_tfw_drv_data_trans_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_tfw_drv_data_trans_s *p_tfw_drv_data_trans);

/* TFW: return the available TFW data
*/
extern IFX_int_t drv_pmi_tfw_user_data_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_tfw_user_data_get_s *p_tfw_user_data_get);

/* TFW: return the current TFW statistics
*/
extern IFX_int_t drv_pmi_tfw_statistic_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_tfw_statistic_s *p_tfw_statistic);

/* TFW: process a EOC TFW datagram event
*/
extern IFX_int_t drv_pmi_tfw_evt_process(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_msg);

#ifdef __cplusplus
}
#endif

#endif      /* #ifndef _DRV_DSL_PMI_TFW_API_H */


