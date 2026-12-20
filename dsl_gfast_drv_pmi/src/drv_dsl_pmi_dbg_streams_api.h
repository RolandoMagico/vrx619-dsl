#ifndef _DRV_DSL_PMI_DBG_STREAMS_API_H
#define _DRV_DSL_PMI_DBG_STREAMS_API_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Phy Management Interface (PMI) Driver - FW Debug Stream function (API).
*/

#ifdef __cplusplus
   extern "C" {
#endif

#include "ifx_types.h"

#include "drv_dsl_pmi_config.h"
#include "drv_dsl_pmi_osmap.h"
#include "drv_dsl_pmi_interface.h"
#include "dsl_pmi_msg_defines.h"
#include "drv_dsl_pmi_dbg_streams.h"
#include "drv_dsl_pmi_api.h"


/** Debug streams - basic data setup
   - init global lock
   - reset global status flags

\return
   0: success
   1: error
*/
extern IFX_int_t drv_pmi_dbst_basic_init(void);

/** Debug streams - basic data release
   - release global lock

\return
   0: success
   1: error
*/
extern IFX_int_t drv_pmi_dbst_basic_release(void);

/* Debug streams - device create
*/
extern IFX_int_t drv_pmi_dbst_dev_create(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_dev_config_s *p_ioctl_arg);

/* Debug streams - device release
*/
extern IFX_int_t drv_pmi_dbst_dev_release(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_cfg_release_s *p_ioctl_arg);

/* Debug streams - device reset
*/
extern IFX_int_t drv_pmi_dbst_dev_reset(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_dev_reset_s *p_ioctl_arg);

/* Debug streams - device start
*/
extern IFX_int_t drv_pmi_dbst_dev_start(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_start_stop_s *p_ioctl_arg);

/* Debug streams - device stop
*/
extern IFX_int_t drv_pmi_dbst_dev_stop(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_start_stop_s *p_ioctl_arg);

/* Debug streams - device config get
*/
extern IFX_int_t drv_pmi_dbst_dev_cfg_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_dev_config_s *p_ioctl_arg);

/* Debug streams - device config set
*/
extern IFX_int_t drv_pmi_dbst_dev_cfg_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_dev_config_s *p_ioctl_arg);

/* Debug streams - FW config get
*/
extern IFX_int_t drv_pmi_dbst_fw_cfg_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_fw_config_s *p_ioctl_arg);

/* Debug streams - FW config set
*/
extern IFX_int_t drv_pmi_dbst_fw_cfg_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_fw_config_s *p_ioctl_arg);

/* Debug streams - device statistics get
*/
extern IFX_int_t drv_pmi_dbst_dev_statistic_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_dev_statistic_s *p_ioctl_arg);

/* Debug streams - device data get
*/
extern IFX_int_t drv_pmi_dbst_dev_data_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_user_data_get_s *p_ioctl_arg);

extern IFX_int_t drv_pmi_dbst_dev_evt_process(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_msg);

#ifdef __cplusplus
}
#endif

#endif      /* #ifndef _DRV_DSL_PMI_DBG_STREAMS_API_H */


