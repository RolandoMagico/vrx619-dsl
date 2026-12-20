#ifndef _DRV_DSL_PMI_IOCTL_FCT_H
#define _DRV_DSL_PMI_IOCTL_FCT_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Phy Management Interface (PMI) Driver - ioctl function wrapper.
*/

#ifdef __cplusplus
extern "C"
{
#endif

/* ============================================================================
   Includes
   ========================================================================= */

#include "ifx_types.h"
#include "drv_dsl_pmi_interface.h"
#include "drv_dsl_pmi_api.h"


/* ============================================================================
   Macros & Definitions
   ========================================================================= */

/** common ioctl function type */

/**
   IOCTL Function type.

\param
   p_instance points to the user open instance.
\param
   ioctl_cmd ioctl command to execute
\param
   u_args points to the given ioctl args.

\return
   >= 0 ioctl call successful
   < 0 error in ioctl call

\remarks
   The size of the data to be returned can be set within the ioctl control sturct.
   If the size is not set, the upper layer will setup at least the basic control
   struct to return the error code and return length.
*/
typedef IFX_int_t (*dsl_pmi_drv_ioctl_fct_f)(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args);

/** ioctl function table */
struct dsl_pmi_ioctl_fct_table_entry_s
{
	IFX_uint_t ioctl_cmd;
	IFX_uint_t argsize_byte;
	dsl_pmi_drv_ioctl_fct_f ioctl_fct;
};


/* ============================================================================
   exports
   ========================================================================= */

extern struct dsl_pmi_ioctl_fct_table_entry_s g_dsl_pmi_ioctl_fct_table_drv_cmds[];
extern struct dsl_pmi_ioctl_fct_table_entry_s g_dsl_pmi_ioctl_fct_table_dev_cmds[];
extern struct dsl_pmi_ioctl_fct_table_entry_s g_dsl_pmi_ioctl_fct_table_op_cmds[];
extern struct dsl_pmi_ioctl_fct_table_entry_s g_dsl_pmi_ioctl_fct_table_dp_cmds[];

extern IFX_int_t dsl_pmi_fio_cmd_check(unsigned int cmd);

extern IFX_int_t dsl_pmi_fio_cmd_exec(
	struct dsl_pmi_user_instance_s *p_instance,
	IFX_uint_t cmd,
	union dsl_pmi_ioctl_args_u *p_fio_args);

/* Dummy function - used to check for multiple ioctl defines */
extern IFX_void_t dsl_pmi_check_compile(void);

#ifdef __cplusplus
/* extern "C" */
}
#endif

#endif	/* #ifndef _DRV_DSL_PMI_IOCTL_FCT_H */

