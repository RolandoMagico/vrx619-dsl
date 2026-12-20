/****************************************************************************

         Copyright (c) 2020 - 2021, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
	Phy Management Interface (PMI) Driver - ioctl function wrapper.
*/


/* ============================================================================
   Includes
   ========================================================================= */
#include "ifx_types.h"

#include "drv_dsl_pmi_config.h"
#include "drv_dsl_pmi_osmap.h"
#if defined(LINUX) && !defined(__KERNEL__)
#	include <linux/ioctl.h>
#endif
#include "drv_dsl_pmi_interface.h"
#include "drv_dsl_pmi_error.h"
#include "drv_dsl_pmi_debug.h"

#include "drv_dsl_pmi_api.h"
#include "drv_dsl_pmi_dev_access.h"
#include "drv_dsl_pmi_ioctl_fct.h"
#include "drv_dsl_pmi_builtin_test.h"
#include "drv_dsl_pmi_dbg_streams_api.h"
#include "drv_dsl_pmi_evt_ins_api.h"
#include "drv_dsl_pmi_tfw_api.h"

#if (DSL_PMI_SUPPORT_FW_DBG_BUF == 1)
#include "drv_dsl_pmi_fw_dbg_buf_api.h"
#endif

/* ============================================================================
   Local Macros & Definitions
   ========================================================================= */

#ifdef __GNUC__
#	define DSL_PMI_FCT_IS_NOT_USED __attribute__ ((unused))
#else
#	define DSL_PMI_FCT_IS_NOT_USED
#endif

#ifdef PMI_STATIC
#undef PMI_STATIC
#endif

#ifdef DSL_PMI_DEBUG
#define PMI_STATIC
#else
#define PMI_STATIC	static
#endif

/* ============================================================================
   Global variable definition
   ========================================================================= */

#ifdef GET_FIELD_3
#	undef GET_FIELD_3
#endif

#ifdef SEPARATOR
#	undef SEPARATOR
#endif

#ifdef NO_SEPARATOR
#	undef NO_SEPARATOR
#endif

/*
   Enumeration with init values only to check if a FIO command is multiple defined.
*/
/*lint -e{773*/
#define GET_FIELD_3(FIO_CMD, ARG_TYPE, CMD_DESCR, sep) FIO_CMD##_CHECK_E = ((_IOC_NR_PMI((FIO_CMD)))) sep
#define SEPARATOR  ,
#define NO_SEPARATOR

/*lint -e{778}*/
typedef enum
{
	DSL_PMI_IOCTL_INTERFACE_DRIVER_CMDS
} DSL_PMI_IOCTL_DRV_CMDS_CHECK_E;

/*lint -e{778}*/
typedef enum
{
	DSL_PMI_IOCTL_INTERFACE_DEV_CMDS
} DSL_PMI_IOCTL_DEV_CMDS_CHECK_E;

/*lint -e{778}*/
typedef enum
{
	DSL_PMI_IOCTL_INTERFACE_FW_CMDS
} DSL_PMI_IOCTL_OP_CMDS_CHECK_E;

/*lint -e{778}*/
typedef enum
{
	DSL_PMI_IOCTL_INTERFACE_DP_CMDS
} DSL_PMI_IOCTL_DP_CMDS_CHECK_E;

/*lint -e{778}*/
typedef enum
{
	DSL_PMI_IOCTL_INTERFACE_DRR_CMDS
} DSL_PMI_IOCTL_DRR_CMDS_CHECK_E;

/*lint -e{778}*/
typedef enum
{
	DSL_PMI_IOCTL_INTERFACE_TFW_CMDS
} DSL_PMI_IOCTL_TFW_CMDS_CHECK_E;

#undef GET_FIELD_3
#undef SEPARATOR
#undef NO_SEPARATOR

/*lint -e{773}*/
#define GET_FIELD_3(FIO_CMD, ARG_TYPE, CMD_DESCR, sep) case FIO_CMD##_CHECK_E sep
#define SEPARATOR :
#define NO_SEPARATOR :


static IFX_void_t pmi_check_compile(void) DSL_PMI_FCT_IS_NOT_USED;
/*lint -e{528}*/
/*
   Dummy function for compile check.
   The switch() operation is used to detect multiple values within the IOCTL defines.
*/
static IFX_void_t pmi_check_compile(void)
{
	DSL_PMI_IOCTL_DRV_CMDS_CHECK_E drv_cmd = FIO_DSL_PMI_DRV_CMD_LAST_CHECK_E;
	DSL_PMI_IOCTL_DEV_CMDS_CHECK_E dev_cmd = FIO_DSL_PMI_DEV_CMD_LAST_CHECK_E;
	DSL_PMI_IOCTL_OP_CMDS_CHECK_E  op_cmd  = FIO_DSL_PMI_OP_CMD_LAST_CHECK_E;
	DSL_PMI_IOCTL_DP_CMDS_CHECK_E  dp_cmd  = FIO_DSL_PMI_DP_CMD_LAST_CHECK_E;
	DSL_PMI_IOCTL_DRR_CMDS_CHECK_E drr_cmd = FIO_DSL_PMI_DRR_CMD_LAST_CHECK_E;
	DSL_PMI_IOCTL_TFW_CMDS_CHECK_E tfw_cmd = FIO_DSL_PMI_TFW_CMD_LAST_CHECK_E;

	switch(drv_cmd)
	{
	DSL_PMI_IOCTL_INTERFACE_DRIVER_CMDS
		break;
	default:
		break;
	}

	switch(dev_cmd)
	{
	DSL_PMI_IOCTL_INTERFACE_DEV_CMDS
		break;
	default:
		break;
	}

	switch(op_cmd)
	{
	DSL_PMI_IOCTL_INTERFACE_FW_CMDS
		break;
	default:
		break;
	}

	switch(dp_cmd)
	{
	DSL_PMI_IOCTL_INTERFACE_DP_CMDS
		break;
	default:
		break;
	}

	switch(drr_cmd)
	{
	DSL_PMI_IOCTL_INTERFACE_DRR_CMDS
		break;
	default:
		break;
	}

	switch(tfw_cmd)
	{
	DSL_PMI_IOCTL_INTERFACE_TFW_CMDS
		break;
	default:
		break;
	}

	return;
}

#undef GET_FIELD_3
#undef SEPARATOR
#undef NO_SEPARATOR

/* ============================================================================
   Local function definition
   ========================================================================= */

/*lint -e{715}*/
/*
   IOCTL Version get - returns the driver version.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DRV_VERSION_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_size_t str_size = pmios_strlen(&g_dsl_pmi_drv_whatversion[4]);
	struct dsl_pmi_ioctl_drv_version_s *p_args = &u_args->drv_version;

	p_args->versionid = (unsigned int)DSL_PMI_DRV_VERSION;

	/* avoid buffer overflow */
	str_size = (str_size >= (64-1)) ? (64-1) : str_size;
	pmios_strncpy(p_args->versionstr, &g_dsl_pmi_drv_whatversion[4], str_size);
	p_args->versionstr[str_size] = '\0';

	p_args->cntrl.nerror = IFX_SUCCESS;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drv_version_s);

	return IFX_SUCCESS;
}

/*lint -e{715}*/
/*
   IOCTL Return/Error String get - returns the return/error string.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DRV_RETCODE_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_size_t str_size;
	const char *p_str = IFX_NULL;
	struct dsl_pmi_ioctl_drv_retcode_s *p_args = &u_args->dev_retcode;

	if ((p_args->bufsize <= 0) || (p_args->p_buffer == IFX_NULL))
	{
		return IFX_ERROR;
	}

	(void)dsl_pmi_drv_errorstr_get((const IFX_int_t)p_args->retcode, &p_str);

	if (!p_str)
	{
		return IFX_ERROR;
	}

	str_size = pmios_strlen(p_str);
	str_size = (str_size >= (p_args->bufsize - 1)) ? (p_args->bufsize - 1) : str_size;
	(void)pmios_cpy_to_user(p_args->p_buffer, p_str, (IFX_uint32_t)str_size);
	p_args->p_buffer[str_size] = '\0';
	p_args->bufsize = (unsigned int)str_size;

	p_args->cntrl.nerror = IFX_SUCCESS;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drv_retcode_s);

	return IFX_SUCCESS;
}

/*
   IOCTL PCIe IF Data Set - setup the PCIe interface data.
   (for testing and bringup)

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_PCIE_IF_DATA_SET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_ioctl_pcie_if_data_set_s *p_args = &u_args->pcie_if_data_set;

	retval = drv_pmi_pcie_if_data_set(p_instance->p_device, p_args);

	return retval;
}

/*
   IOCTL PCIe IF Data Get - returns the PCIe interface data.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_PCIE_IF_DATA_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_ioctl_pcie_if_data_get_s *p_args = &u_args->pcie_if_data_get;

	retval = drv_pmi_pcie_if_data_get(p_instance->p_device, p_args);
	p_args->cntrl.nerror = IFX_SUCCESS;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_pcie_if_data_set_s);
	return retval;

}
/*
   IOCTL Driver Config Set - setup the basic driver config.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DRV_CONFIG_SET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	struct dsl_pmi_ioctl_drv_config_set_s *p_args = &u_args->drv_config_set;

	if (   (p_args->drvcmd_last != DSL_PMI_IOCTL_DRV_CMD_LAST_ENTRY)
	    || (p_args->devcmd_last != DSL_PMI_IOCTL_DEV_CMD_LAST_ENTRY)
	    || (p_args->opcmd_last  != DSL_PMI_IOCTL_OP_CMD_LAST_ENTRY)
#	if (DSL_PMI_SUPPORT_DP_ACCESS == 1)
	    || (p_args->dpcmd_last  != DSL_PMI_IOCTL_DP_CMD_LAST_ENTRY)
#	endif
#	if (DSL_PMI_SUPPORT_DRR_ACCESS == 1)
	    || (p_args->drrcmd_last  != DSL_PMI_IOCTL_DRR_CMD_LAST_ENTRY)
#	endif
	   )
	{
		PMI_USR_ERR(PMI, ("ioctl CFG SET - interface mismatch" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_IF_MISMATCH);
	}

	return drv_pmi_driver_config_set(p_instance->p_device, p_args->n_used_devices);
}

/*lint -e{715}*/
/*
   IOCTL Driver Config Get - returns the basic driver config.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DRV_CONFIG_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	struct dsl_pmi_ioctl_drv_config_get_s *p_args = &u_args->drv_config_get;

	drv_pmi_driver_config_get(p_args);
	p_args->cntrl.nerror = IFX_SUCCESS;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drv_config_get_s);

	return IFX_SUCCESS;
}

/*lint -e{715}*/
/*
   IOCTL Driver Debug Level Set - set the driver debug levels.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DRV_DEBUGLEVEL_SET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	struct dsl_pmi_ioctl_drv_dbg_level_s *p_args = &u_args->drv_dbg_level;

	drv_pmi_dbglevel_set(p_args->level);

	return IFX_SUCCESS;
}

/*lint -e{715}*/
/*
   IOCTL Driver Debug Level Get - returns the driver debug levels.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DRV_DEBUGLEVEL_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	struct dsl_pmi_ioctl_drv_dbg_level_s *p_args = &u_args->drv_dbg_level;

	p_args->level = (unsigned int)drv_pmi_dbglevel_get();
	p_args->cntrl.nerror = IFX_SUCCESS;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drv_dbg_level_s);

	return IFX_SUCCESS;
}

/*
	IOCTL Thermal Zone Temperature get - returns the thermal zone temperature.

\remarks
	This is an ioctl function of the type.
	For a detailed description of the parameter and return values
	please have a look to the ioctl function definition
	\ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_THERMALZONE_TEMP_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_ioctl_dev_thermalzone_temp_s *p_args = &u_args->dev_thermalzone_temp;

	retval = (unsigned int)drv_pmi_thermal_zone_temperature_get(
			DRV_PMI_DEVICE_NUM_GET(p_instance->p_device), &p_args->temperature);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_thermalzone_temp_s);

	return retval;
}

/*
   IOCTL Device Config Set - do the device setup.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_CONFIG_SET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dev_config_s *p_args = &u_args->dev_config;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dev cfg set - missing device (PCIe Mode)" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	return drv_pmi_dev_config_set(p_instance->p_device, p_args);
}

/*
   IOCTL Device Config Get - returns the device setup.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_CONFIG_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dev_config_s *p_args = &u_args->dev_config;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dev cfg get - missing device (MEI Mode)" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_dev_config_get(p_instance->p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_config_s);

	return retval;
}

/*
   IOCTL Device Config Set - do the device setup.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_CONTROL_SET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dev_control_s *p_args = &u_args->dev_control;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dev control set - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	return drv_pmi_dev_control_set(p_instance->p_device, p_args);
}

/*
   IOCTL Device Config Get - returns the device setup (MEI Mode).

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_CONTROL_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dev_control_s *p_args = &u_args->dev_control;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dev control get - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_dev_control_get(p_instance->p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_control_s);

	return retval;
}

/*
   IOCTL Device Status Get - returns the device and driver status.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_STATUS_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dev_status_s *p_args = &u_args->dev_status;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dev status get - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_dev_status_get(p_instance->p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_status_s);

	return retval;
}

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_AUTOMSG_CTRL_SET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	struct dsl_pmi_ioctl_dev_auto_msg_ctrl_s *p_args = &u_args->dev_auto_msg_ctrl;

	if (!p_instance->p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dev automsg set - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	return drv_pmi_dev_automsg_set(p_instance, p_args);
}

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_AUTOMSG_CTRL_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_ioctl_dev_auto_msg_ctrl_s *p_args = &u_args->dev_auto_msg_ctrl;

	if (!p_instance->p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dev automsg set - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	retval = drv_pmi_dev_automsg_get(p_instance, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_auto_msg_ctrl_s);

	return retval;
}

/*lint -e{715}*/
/*
   IOCTL Set/Get global driver settings (for debugging).

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_GLB_CONFIG(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	struct dsl_pmi_ioctl_glb_config_s *p_args = &u_args->glb_config;

	if (p_args->ct_sleep_ms)
		DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS = (p_args->ct_sleep_ms < 10) ? 10 : p_args->ct_sleep_ms;

	if (p_args->ct_ptask_ms)
		DSL_PMI_G_CFG_POLL_CYCLE_TIME_MS = (p_args->ct_ptask_ms < 10) ? 10 : p_args->ct_ptask_ms;

	if (p_args->to_msg_send_ms)
	{
		DSL_PMI_G_CFG_MSG_TOUT_MS = (p_args->to_msg_send_ms < (DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS * 2)) ?
			(DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS * 2) : p_args->to_msg_send_ms;
	}
	if (p_args->to_fw_init_ms)
	{
		DSL_PMI_G_CFG_FW_INIT_TOUT_MS = (p_args->to_fw_init_ms < (DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS * 2)) ?
			(DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS * 2) : p_args->to_fw_init_ms;
	}
	if (p_args->wt_rst_ms)
		DSL_PMI_G_CFG_RESET_WAIT_MS = (p_args->wt_rst_ms < (DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS * 2)) ?
			(DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS * 2) : p_args->wt_rst_ms;

	DSL_PMI_G_CFG_BLOCK_TOUT = (p_args->to_block) ? 1 : 0;

	if (p_args->mtrace != ((unsigned int)(-1)))
	{
		IFX_uint32_t cfg = p_args->mtrace & ~(PMI_MTRACE_CNTRL_OFF);

		if (p_args->mtrace & PMI_MTRACE_CNTRL_OFF)
		{
			/* switch OFF first, then update config */
			DSL_PMI_G_CFG_MTRACE |= PMI_MTRACE_CNTRL_OFF;
			if (cfg)
			{
				DSL_PMI_G_CFG_MTRACE = (DSL_PMI_G_CFG_MTRACE & PMI_MTRACE_CNTRL_OFF) | cfg;
			}
		}
		else
		{
			/* update config first, then switch ON */
			if (cfg)
				DSL_PMI_G_CFG_MTRACE = (DSL_PMI_G_CFG_MTRACE & PMI_MTRACE_CNTRL_OFF) | cfg;
			DSL_PMI_G_CFG_MTRACE &= ~(PMI_MTRACE_CNTRL_OFF);
		}
	}

	if (p_args->osccfg != ((unsigned int)(-1)))
	{
		DSL_PMI_G_CFG_OSCCFG = p_args->osccfg;
	}

	if (p_args->force_dev_type != ((unsigned int)(-1)))
	{
		DSL_PMI_G_CFG_FORCED_DEV_TYPE = p_args->force_dev_type;
	}

	if (p_args->mbox_desc_locaction != ((unsigned int)(-1)))
	{
		DSL_PMI_G_CFG_MBOX_DESC_LOCATION = p_args->mbox_desc_locaction;
	}

	if (p_args->p0_start_address != ((unsigned int)(-1)))
	{
		DSL_PMI_G_CFG_P0_START_ADDR = p_args->p0_start_address;
	}
	if (p_args->fwdl_control != ((unsigned int)(-1)))
	{
		DSL_PMI_G_CFG_FWDL_CNTRL = (p_args->fwdl_control & DSL_PMI_IOCTL_FW_DL_CNTRL_ALL);
	}

	p_args->to_block = DSL_PMI_G_CFG_BLOCK_TOUT;
	p_args->to_msg_send_ms = DSL_PMI_G_CFG_MSG_TOUT_MS;
	p_args->to_fw_init_ms = DSL_PMI_G_CFG_FW_INIT_TOUT_MS;
	p_args->ct_ptask_ms = DSL_PMI_G_CFG_POLL_CYCLE_TIME_MS;
	p_args->wt_rst_ms = DSL_PMI_G_CFG_RESET_WAIT_MS;
	p_args->ct_sleep_ms = DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS;
	p_args->mtrace = DSL_PMI_G_CFG_MTRACE;
	p_args->osccfg = DSL_PMI_G_CFG_OSCCFG;
	p_args->force_dev_type = DSL_PMI_G_CFG_FORCED_DEV_TYPE;
	p_args->mbox_desc_locaction = DSL_PMI_G_CFG_MBOX_DESC_LOCATION;
	p_args->p0_start_address = DSL_PMI_G_CFG_P0_START_ADDR;
	p_args->fwdl_control = DSL_PMI_G_CFG_FWDL_CNTRL;
	p_args->cntrl.nerror = IFX_SUCCESS;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_glb_config_s);

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_WARMSTART(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dev_warmstart_s *p_args = &u_args->dev_warmstart;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dev warmstart - missing device (PCIe Mode)" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	DRV_PMI_DEVICE_STATE_CHECK_EXIT_LE(p_device, e_dsl_pmi_device_cfg_state_dev_init);

	retval = drv_pmi_dev_warmstart(p_instance->p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_warmstart_s);

	return retval;
}

/*lint -e{715}*/
/*
   IOCTL ICB config set.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_ICB_CFG_SET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval;
	struct dsl_pmi_ioctl_icb_config_s *p_args = &u_args->icb_config;

	retval = drv_pmi_glb_config_icb_set(p_instance, p_args);

	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_icb_config_s);

	return retval;
}

/*lint -e{715}*/
/*
   IOCTL ICB config get.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_ICB_CFG_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval;
	struct dsl_pmi_ioctl_icb_config_s *p_args = &u_args->icb_config;

	retval = drv_pmi_glb_config_icb_get(p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_icb_config_s);

	return retval;
}

/*lint -e{715}*/
/*
   IOCTL PSS Status get.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_PSS_STATUS_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_pss_status_s *p_args = &u_args->pss_status;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl pss status - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	DRV_PMI_DEVICE_STATE_CHECK_EXIT_LE(p_device, e_dsl_pmi_device_cfg_state_dev_init);

	retval = drv_pmi_pss_status_get(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_pss_status_s);

	return retval;
}


/*
   IOCTL Returns the Device Instance Status.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_INST_STATUS_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dev_inst_status_s *p_args = &u_args->dev_inst_status;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dev inst stat get - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_dev_inst_status_get(p_instance, p_device, p_args, 0);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_inst_status_s);

	return retval;
}

/*
   IOCTL ICB Status get.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_ICB_STATUS_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_icb_status_s *p_args = &u_args->icb_status;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl ICB status - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_icb_status_get(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_icb_status_s);

	return retval;
}
/*
IOCTL Reset the Device Configuration.

\remarks
This is an ioctl function of the type.
For a detailed description of the parameter and return values
please have a look to the ioctl function definition
\ref dsl_pmi_drv_ioctl_fct_f
*/

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_CONFIG_RESET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_cntrl_s *p_args = &u_args->cntrl;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dev inst stat get - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	retval = drv_pmi_device_cfg_reset(p_device);
	p_args->nerror = retval;

	return retval;
}

/*lint -e{715}*/
/*
   IOCTL command last - this function should be never called.

   If the function is called, this is an indication for an
   build / compile mismatch between the driver and user application.
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DRV_CMD_LAST(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	PMI_USR_ERR(PMI, ("ioctl CMD LAST - DRV command exceeded" PMI_CRLF));
	return PMI_ERR(RET_PMI_IOCTL_INVAL_DRV_CMD);
}


/* ====================================================== */

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_STATISTIC_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
#if (DSL_PMI_SUPPORT_STATISTICS == 1)
	struct dsl_pmi_ioctl_dev_statistic_s *p_args = &u_args->dev_statistic;

	pmios_memcpy(p_args, &p_instance->p_device->dev_statistic, sizeof(struct dsl_pmi_ioctl_dev_statistic_s));
	p_args->cntrl.nerror = IFX_SUCCESS;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_statistic_s);
	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

/*
   IOCTL Device MDI Reg Set - write to the given MDI register.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_REG_SET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_ERROR;
	IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR;
	struct dsl_pmi_ioctl_dev_reg_s *p_args = &u_args->dev_reg;

	DRV_PMI_DEVICE_STATE_CHECK_EXIT_LE(p_instance->p_device, e_dsl_pmi_device_cfg_state_dev_init);

	if ((retval = dsl_pmi_dev_reg_set(p_instance->p_device,
		p_args->e_reg_type, p_args->reg_idx,
		apr_idx, (IFX_uint32_t)p_args->reg_value)) == IFX_SUCCESS)
	{
		p_args->cntrl.nerror = retval;
		p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_reg_s);
	}
	return retval;
}

/*lint -e{715}*/
/*
   IOCTL Device MDI Reg Get - read the given MDI register.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_REG_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = 0;
	IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR;
	IFX_uint32_t regval = 0xDEADBEEF;
	struct dsl_pmi_ioctl_dev_reg_s *p_args = &u_args->dev_reg;

	DRV_PMI_DEVICE_STATE_CHECK_EXIT_LE(p_instance->p_device,
			e_dsl_pmi_device_cfg_state_dev_init);

	if ((retval = dsl_pmi_dev_reg_get(p_instance->p_device,
		p_args->e_reg_type, p_args->reg_idx,
		apr_idx, &regval)) == IFX_SUCCESS)
	{
		p_args->reg_value = (unsigned int)regval;
		p_args->cntrl.nerror = IFX_SUCCESS;
		p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_reg_s);
	}

	return retval;
}

/*
   IOCTL Device MDI Debug Write - write data via MDI Debug access.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_MDIDBG_WRITE(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	return drv_pmi_dev_mdidbg_write(p_instance->p_device, &u_args->dev_mdi_dbg);
}

/*
   IOCTL Device MDI Debug Read - read data via MDI Debug access.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_MDIDBG_READ(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	return drv_pmi_dev_mdidbg_read(p_instance->p_device, &u_args->dev_mdi_dbg);
}

/*
   IOCTL Device Memory Write - write data via PCI access.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_MEM_WRITE(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	return drv_pmi_dev_mem_write(p_instance->p_device, 0, &u_args->dev_mem_access);
}

/*
   IOCTL Device Memory Read - read data via PCI access.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_MEM_READ(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	return drv_pmi_dev_mem_read(p_instance->p_device, 0, &u_args->dev_mem_access);
}

/*
   IOCTL Device Memory Write - write data via PCI access.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_MEM_WRITE_IO32(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	return drv_pmi_dev_mem_write(p_instance->p_device, 1, &u_args->dev_mem_access);
}

/*
   IOCTL Device Memory Read - read data via PCI access.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_MEM_READ_IO32(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	return drv_pmi_dev_mem_read(p_instance->p_device, 1, &u_args->dev_mem_access);
}

/*
   IOCTL Device FLASH Memory Read - read data via SPI access.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_FLASH_MEM_READ(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	return drv_pmi_dev_flash_mem_read(p_instance->p_device, &u_args->dev_mem_access);
}


/*
   IOCTL Device Reset - reset the device.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_RESET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint32_t dev_mask;
	struct dsl_pmi_ioctl_dev_reset_s *p_args = &u_args->dev_reset;

	dev_mask = (IFX_uint32_t)p_args->dev_mask;
	if (!dev_mask) {
		dev_mask = 0x1 << DRV_PMI_DEVICE_NUM_GET(p_instance->p_device);}

	retval = drv_pmi_dev_reset(&dev_mask, 0, (enum dsl_pmi_ioctl_reset_mode_e)u_args->dev_reset.resetcmd);

	p_args->dev_mask = dev_mask;
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_reset_s);
	return retval;
}

/*
   IOCTL Device FW Download - download the given FW to the selected devices.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_FW_DOWNLOAD(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint32_t dev_mask;
	struct dsl_pmi_ioctl_dev_fw_download_s *p_args = &u_args->dev_fw_download;

	/*
	   - interprete device mask
	   - exec FW download (parallel?) for all selected devices
	*/

	dev_mask = p_args->dev_mask;
	if (!dev_mask)
	{
		dev_mask = 0x1 << DRV_PMI_DEVICE_NUM_GET(p_instance->p_device);
	}

	retval = drv_pmi_fw_download(
		p_args->dl_cntrl, &dev_mask,
		p_args->fw_file.pfileimage, p_args->fw_file.filesize_byte,
		IFX_NULL, 0, p_args->fw_file_name);

	p_args->dev_mask = dev_mask;
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_fw_download_s);
	return retval;
}

/*
   IOCTL Device FW Flash update - provide binary file for FLASH boot mode.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_FW_FLASH_UPDATE(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint32_t dev_mask;
	struct dsl_pmi_ioctl_dev_fw_flash_update_s *p_args = &u_args->dev_fw_flash;

	dev_mask = p_args->dev_mask;
	if (!dev_mask)
	{
		dev_mask = 0x1 << DRV_PMI_DEVICE_NUM_GET(p_instance->p_device);
	}

	retval = drv_pmi_fw_download(
		p_args->dl_cntrl, &dev_mask,
		p_args->fw_file.pfileimage, p_args->fw_file.filesize_byte,
		p_args->fw_flash_file.pfileimage, p_args->fw_flash_file.filesize_byte,
		IFX_NULL);

	p_args->dev_mask = dev_mask;
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_fw_flash_update_s);
	return retval;
}

/*
   IOCTL Return/Error String get - returns the return/error string.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_TEST_CNTRL(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_ioctl_dev_test_control_s *p_args = &u_args->drv_test_control;

	retval = drv_pmi_test_control(p_instance->p_device, p_args);

	return retval;
}


/*
   IOCTL Setup the Device Debug Stream configuration.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DBST_CFG_RELEASE(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dbst_cfg_release_s *p_args = &u_args->dbst_cfg_release;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dbst cfg release - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_dbst_dev_release(p_device, p_args);

	return retval;
}

/*
   IOCTL Reset the Device Debug Stream setup.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DBST_CFG_RESET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dbst_dev_reset_s *p_args = &u_args->dbst_dev_reset;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dbst dev reset - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_dbst_dev_reset(p_device, p_args);

	return retval;
}

/*
   IOCTL Setup the Device Debug Stream configuration.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DBST_DEV_CONFIG_SET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dbst_dev_config_s *p_args = &u_args->dbst_dev_config;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dbst dev cfg set - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_dbst_dev_cfg_set(p_device, p_args);

	return retval;
}

/*
   IOCTL Returns the Device Debug Stream configuration.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DBST_DEV_CONFIG_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dbst_dev_config_s *p_args = &u_args->dbst_dev_config;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dbst dev cfg get - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_dbst_dev_cfg_get(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dbst_dev_config_s);

	return retval;
}

/*
   IOCTL Start the Device Debug Streams.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DBST_DEV_START(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dbst_start_stop_s *p_args = &u_args->dbst_start_stop;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dbst dev start - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_dbst_dev_start(p_instance, p_device, p_args);

	return retval;
}

/*
   IOCTL Stop the Device Debug Streams.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DBST_DEV_STOP(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dbst_start_stop_s *p_args = &u_args->dbst_start_stop;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dbst dev stop - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_dbst_dev_stop(p_instance, p_device, p_args);

	return retval;
}

/*
   IOCTL Read out the debug stream data.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DBST_USER_DATA_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dbst_user_data_get_s *p_args = &u_args->dbst_user_data;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dbst user data get - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_dbst_dev_data_get(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dbst_user_data_get_s);

	return retval;
}

/*
   IOCTL Setup the FW Debug Stream configuration.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DBST_FW_CONFIG_SET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dbst_fw_config_s *p_args = &u_args->dbst_fw_config;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dbst FW cfg set - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_dbst_fw_cfg_set(p_device, p_args);

	return retval;
}

/*
   IOCTL Returns the FW Debug Stream configuration.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DBST_FW_CONFIG_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dbst_fw_config_s *p_args = &u_args->dbst_fw_config;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dbst FW cfg get - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_dbst_fw_cfg_get(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dbst_fw_config_s);

	return retval;
}

/*
   IOCTL Returns the Debug Stream statistics.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DBST_DEV_STATISTIC_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dbst_dev_statistic_s *p_args = &u_args->dbst_dev_statistic;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dbst dev stat get - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_dbst_dev_statistic_get(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dbst_dev_statistic_s);

	return retval;
}

/**
   IOCTL creates device insert message

   Documentation ToDo
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_EVT_INS_CREATE(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_evt_ins_create_s *p_args = &u_args->evt_ins_create;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl evt ins create - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	retval = drv_pmi_evt_ins_create(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_evt_ins_create_s);

	return retval;
}

/**
IOCTL starts device insert message

Documentation ToDo
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_EVT_INS_START(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_evt_ins_start_stop_s *p_args = &u_args->evt_ins_start_stop;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl evt ins start - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	retval = drv_pmi_evt_ins_start(p_device);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_evt_ins_start_stop_s);

	return retval;
}

/**
IOCTL stops device insert message

Documentation ToDo
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_EVT_INS_STOP(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_evt_ins_start_stop_s *p_args = &u_args->evt_ins_start_stop;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl evt ins start - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	retval = drv_pmi_evt_ins_stop(p_device);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_evt_ins_start_stop_s);

	return retval;
}


/**
IOCTL pauses device insert message

Documentation ToDo
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_EVT_INS_PAUSE(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_evt_ins_pause_resume_s *p_args = &u_args->evt_ins_pause_resume;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl evt ins pause - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	retval = drv_pmi_evt_ins_pause(p_device);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_evt_ins_pause_resume_s);

	return retval;
}

/**
IOCTL upauses device insert message

Documentation ToDo
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_EVT_INS_RESUME(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_evt_ins_pause_resume_s *p_args = &u_args->evt_ins_pause_resume;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl evt ins refuse - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	retval = drv_pmi_evt_ins_resume(p_device);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_evt_ins_pause_resume_s);

	return retval;
}

/**
IOCTL releases device insert message

Documentation ToDo
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_EVT_INS_RELEASE(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_evt_ins_release_s *p_args = &u_args->evt_ins_release;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl evt ins release - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	retval = drv_pmi_evt_ins_release(p_device);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_evt_ins_release_s);

	return retval;
}

/*
   IOCTL Returns the Event Status.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_EVT_STATUS_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dev_evt_status_s *p_args = &u_args->dev_evt_status;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dev evt stat get - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_dev_evt_status_get(p_device, p_args, 0);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_evt_status_s);

	return retval;
}

/*
   IOCTL Device Power Down - power down the device.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_POWER_DOWN(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint32_t dev_mask;
	struct dsl_pmi_ioctl_dev_power_down_s *p_args = &u_args->dev_power_down;

	dev_mask = (IFX_uint32_t)p_args->dev_mask;
	if (!dev_mask) {
		dev_mask = 0x1 << DRV_PMI_DEVICE_NUM_GET(p_instance->p_device);
	}

	retval = drv_pmi_dev_power_down(&dev_mask, 0);

	p_args->dev_mask = dev_mask;
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_power_down_s);
	return retval;
}

/*
   IOCTL Device FW Debug Buffer - setup debug buffer for FW.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_FW_DBG_BUF_SETUP(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_ioctl_dev_fw_dbg_buf_s *p_args = &u_args->dev_fw_dbg_buf;

#	if (DSL_PMI_SUPPORT_FW_DBG_BUF == 1)
	retval = pmi_fw_dbg_buf_setup(p_instance, p_args->buffer_size);
#	else
	retval = PMI_ERR(RET_PMI_NOT_BUILT_IN);
#	endif

	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_fw_dbg_buf_s);
	return retval;
}

/*
   IOCTL Device FW Debug Buffer - release debug buffer for FW.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_FW_DBG_BUF_RELEASE(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_ioctl_dev_fw_dbg_buf_s *p_args = &u_args->dev_fw_dbg_buf;

#	if (DSL_PMI_SUPPORT_FW_DBG_BUF == 1)
	retval = pmi_fw_dbg_buf_release(p_instance, IFX_NULL, 0);
#	else
	retval = PMI_ERR(RET_PMI_NOT_BUILT_IN);
#	endif

	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_fw_dbg_buf_s);
	return retval;
}

/*
   IOCTL Device FW Debug Buffer - enable/disable debug buffer for FW.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_FW_DBG_BUF_AVAILABILITY_SET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_ioctl_dev_fw_dbg_buf_s *p_args = &u_args->dev_fw_dbg_buf;

#	if (DSL_PMI_SUPPORT_FW_DBG_BUF == 1)
	IFX_boolean_t enable;

	enable = ((p_args->buffer_enabled == 0) ? IFX_FALSE : IFX_TRUE);

	retval = pmi_fw_dbg_buf_availability_set(p_instance, enable);
#	else
	retval = PMI_ERR(RET_PMI_NOT_BUILT_IN);
#	endif

	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_fw_dbg_buf_s);
	return retval;
}

/*
   IOCTL Device FW Debug Buffer - get status information of buffer for FW.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_FW_DBG_BUF_STATUS_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_ioctl_dev_fw_dbg_buf_s *p_args = &u_args->dev_fw_dbg_buf;

#	if (DSL_PMI_SUPPORT_FW_DBG_BUF == 1)
	retval = pmi_fw_dbg_buf_status_get(p_instance, &(p_args->buffer_size), &(p_args->buffer_enabled));
#	else
	retval = PMI_ERR(RET_PMI_NOT_BUILT_IN);
#	endif

	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_fw_dbg_buf_s);
	return retval;
}

/*lint -e{715}*/
/**
   IOCTL command last - this function should be never called.

   If the function is called, this is an indication for an
   build / compile mismatch between the driver and user application.
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DEV_CMD_LAST(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	PMI_USR_ERR(PMI, ("PMI[xx] ioctl CMD LAST - DEV command exceeded" PMI_CRLF));
	return PMI_ERR(RET_PMI_IOCTL_INVAL_DEV_CMD);
}

/* ====================================================== */

/*
   IOCTL Device Operation Message Send - send a message and wait for the responce.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_OP_MSG_SEND(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_ioctl_dev_message_send_s *p_args = &u_args->dev_message_send;

	retval = drv_pmi_usr_msg_send(p_instance, &p_args->wrmsg, &p_args->ackmsg, IFX_FALSE);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_message_send_s);

	return retval;
}

/**
   IOCTL Device Operation Message Write - send a message.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_OP_CMDMSG_WRITE(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_ioctl_dev_message_s *p_args = &u_args->dev_message;

	retval = drv_pmi_cmd_msg_write(p_instance, p_args, IFX_FALSE);

	return retval;
}

/**
   IOCTL Device Operation Ack Message Read - wait for and read an ACK.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_OP_ACKMSG_READ(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_ioctl_dev_message_s *p_args = &u_args->dev_message;

	retval = drv_pmi_ack_msg_read(p_instance, p_args, IFX_FALSE);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_message_s);

	return retval;
}

PMI_STATIC IFX_int_t fFIO_DSL_PMI_OP_AUTOMSG_READ(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_ioctl_dev_message_s *p_args = &u_args->dev_message;

	retval = drv_pmi_evt_msg_read(p_instance, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_message_s);

	return retval;
}

/*lint -e{715}*/
/*
   IOCTL command last - this function should be never called.

   If the function is called, this is an indication for an
   build / compile mismatch between the driver and user application.
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_OP_CMD_LAST(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	PMI_USR_ERR(PMI, ("ioctl CMD LAST - OP command exceeded" PMI_CRLF));
	return PMI_ERR(RET_PMI_IOCTL_INVAL_OP_CMD);
}



#if (DSL_PMI_SUPPORT_DP_ACCESS == 1)

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DP_DEV_CFG_STATE_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dp_dev_cfg_state_s *p_args = &u_args->dp_dev_cfg_state;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl dp_dev_cfg_state_get - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	retval = drv_pmi_dp_dev_cfg_state_get(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dp_dev_cfg_state_s);

	return retval;
}

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DP_DEV_CFG_STATE_SET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dp_dev_cfg_state_s *p_args = &u_args->dp_dev_cfg_state;

	retval = drv_pmi_dp_dev_cfg_state_set(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dp_dev_cfg_state_s);

	return retval;
}

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DP_SHOWTIME_STATE_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dp_showtime_cfg_s *p_args = &u_args->dp_showtime_cfg;

	retval = drv_pmi_dp_showtime_state_get(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dp_showtime_cfg_s);

	return retval;
}

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DP_SHOWTIME_STATE_SET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dp_showtime_cfg_s *p_args = &u_args->dp_showtime_cfg;

	retval = drv_pmi_dp_showtime_state_set(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dp_showtime_cfg_s);

	return retval;
}

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DP_HD_CNT_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dp_host_desc_cnt_s *p_args = &u_args->dp_host_desc_cnt;

	retval = drv_pmi_dp_hd_cnt_get(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dp_host_desc_cnt_s);

	return retval;
}

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DP_ACT_CNT_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dp_activation_cnt_s *p_args = &u_args->dp_activation_cnt;

	retval = drv_pmi_dp_act_cnt_get(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dp_activation_cnt_s);

	return retval;
}

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DP_TRAFFIC_CTRL(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dp_traffic_ctrl_s *p_args = &u_args->dp_traffic_ctrl;

	retval = drv_pmi_dp_traffic_ctrl(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dp_traffic_ctrl_s);

	return retval;
}

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DP_DEV_TC_MODE_SWITCH(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dp_dev_cfg_state_s *p_args = &u_args->dp_dev_cfg_state;

	retval = drv_pmi_dp_dev_tc_mode_switch(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dp_dev_cfg_state_s);

	return retval;
}

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DP_FCS_STATE_SET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_dp_fcs_cfg_s *p_args = &u_args->dp_fcs_cfg;

	retval = drv_pmi_dp_cfg_fcs_set(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dp_fcs_cfg_s);

	return retval;
}

/*lint -e{715}*/
/*
   IOCTL command last - this function should be never called.

   If the function is called, this is an indication for an
   build / compile mismatch between the driver and user application.
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DP_CMD_LAST(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	PMI_USR_ERR(PMI, ("ioctl CMD LAST - DP command exceeded" PMI_CRLF));
	return PMI_ERR(RET_PMI_IOCTL_INVAL_DP_CMD);
}

#endif	/* #if (DSL_PMI_SUPPORT_DP_ACCESS == 1) */

#if (DSL_PMI_SUPPORT_DRR_ACCESS == 1)

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DRR_CFG_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_drr_cfg_s *p_args = &u_args->drr_cfg;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl drr_cfg_get - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	retval = drv_pmi_drr_cfg_get(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drr_cfg_s);

	return retval;
}

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DRR_CFG_SET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_drr_cfg_s *p_args = &u_args->drr_cfg;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl drr_cfg_set - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	retval = drv_pmi_drr_cfg_set(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drr_cfg_s);

	return retval;
}

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DRR_CTRL_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_drr_ctrl_s *p_args = &u_args->drr_ctrl;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl drr_ctrl_get - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	retval = drv_pmi_drr_ctrl_get(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drr_ctrl_s);

	return retval;
}

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DRR_CTRL_SET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_drr_ctrl_s *p_args = &u_args->drr_ctrl;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl drr_ctrl_set - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	retval = drv_pmi_drr_ctrl_set(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drr_ctrl_s);

	return retval;
}

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DRR_QFL_READ(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_drr_qfl_s *p_args = &u_args->drr_qfl;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl drr_qfl_read - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	retval = drv_pmi_drr_qfl_read(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drr_qfl_s);

	return retval;
}

PMI_STATIC IFX_int_t fFIO_DSL_PMI_DRR_QFL_WRITE(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_drr_qfl_s *p_args = &u_args->drr_qfl;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl drr_qfl_write - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	retval = drv_pmi_drr_qfl_write(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_drr_qfl_s);

	return retval;
}

/*lint -e{715}*/
/*
   IOCTL command last - this function should be never called.

   If the function is called, this is an indication for an
   build / compile mismatch between the driver and user application.
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_DRR_CMD_LAST(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	PMI_USR_ERR(PMI, ("ioctl CMD LAST - DRR command exceeded" PMI_CRLF));
	return PMI_ERR(RET_PMI_IOCTL_INVAL_DRR_CMD);
}

#endif	/* #if (DSL_PMI_SUPPORT_DP_ACCESS == 1) */

/*
   IOCTL Release the Device TFW configuration.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_TFW_DEV_CONFIG_RELEASE(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_tfw_dev_cfg_release_s *p_args = &u_args->tfw_dev_cfg_release;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl TFW release - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_tfw_dev_config_release(p_device, p_args);
	p_args->cntrl.nerror = retval;

	return retval;
}

/*
   IOCTL Setup the Device TFW configuration.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_TFW_DEV_CONFIG_SET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_tfw_dev_config_s *p_args = &u_args->tfw_dev_config;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl TFW config set - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_tfw_dev_config_set(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_tfw_dev_config_s);

	return retval;
}

/*
   IOCTL Return the Device TFW configuration.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_TFW_DEV_CONFIG_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_tfw_dev_config_s *p_args = &u_args->tfw_dev_config;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl TFW config get - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_tfw_dev_config_get(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_tfw_dev_config_s);

	return retval;
}

/*
   IOCTL Return the Device TFW configuration.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_TFW_STATUS_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_tfw_status_s *p_args = &u_args->tfw_status;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl TFW Status get - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_tfw_status_get(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_tfw_status_s);

	return retval;
}

/*
   IOCTL Reset the TFW handling.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_TFW_RESET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_tfw_reset_s *p_args = &u_args->tfw_reset;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl TFW Reset - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_tfw_reset(p_device, p_args);
	p_args->cntrl.nerror = retval;

	return retval;
}

/*
   Driver configuration: IOCTL Enable/disable image download.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_TFW_DRV_DATA_TRANS_SET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_tfw_drv_data_trans_s *p_args = &u_args->tfw_drv_data_trans;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl TFW drv data transfer set - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_tfw_drv_data_trans_set(p_device, p_args);
	p_args->cntrl.nerror = retval;

	return retval;
}

/*
   IOCTL returns the TFW datagram data (window).

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_TFW_USER_DATA_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_tfw_user_data_get_s *p_args = &u_args->tfw_user_data_get;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl TFW user data get - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_tfw_user_data_get(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_tfw_user_data_get_s);

	return retval;
}

/*
   IOCTL returns the TFW statistics.

\remarks
   This is an ioctl function of the type.
   For a detailed description of the parameter and return values
   please have a look to the ioctl function definition
   \ref dsl_pmi_drv_ioctl_fct_f
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_TFW_STATISTIC_GET(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_device = p_instance->p_device;
	struct dsl_pmi_ioctl_tfw_statistic_s *p_args = &u_args->tfw_statistic;

	if (!p_device)
	{
		PMI_USR_ERR(PMI, ("ioctl TFW statistic get - missing device" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}
	retval = drv_pmi_tfw_statistic_get(p_device, p_args);
	p_args->cntrl.nerror = retval;
	p_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_tfw_statistic_s);

	return retval;
}

/*lint -e{715}*/
/*
   IOCTL command last - this function should be never called.

   If the function is called, this is an indication for an
   build / compile mismatch between the driver and user application.
*/
PMI_STATIC IFX_int_t fFIO_DSL_PMI_TFW_CMD_LAST(
	struct dsl_pmi_user_instance_s *p_instance,
	union dsl_pmi_ioctl_args_u *u_args)
{
#if (DSL_PMI_SUPPORT_TFW == 1)
	PMI_USR_ERR(PMI, ("ioctl CMD LAST - TFW command exceeded" PMI_CRLF));
	return PMI_ERR(RET_PMI_IOCTL_INVAL_TFW_CMD);
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}


/* ============================================================================
   Global function definition
   ========================================================================= */

/** checks the ioctl cmd.
   - type and ioctl cmd number valid, size in range.

\param
   cmd user ioctl command

\return
   0 cmd is valid.
   -1 cmd is invalid.
*/
IFX_int_t dsl_pmi_fio_cmd_check(unsigned int cmd)
{

	IFX_uint_t type = _IOC_TYPE_PMI(cmd);
	IFX_uint_t nr = _IOC_NR_PMI(cmd);
	IFX_uint_t size = _IOC_SIZE_PMI(cmd);

	if (size > sizeof(union dsl_pmi_ioctl_args_u))
		return PMI_ERR(RET_PMI_IOCTL_INVAL_SIZE);

	switch(type)
	{
	case DSL_PMI_IOC_TYPE_DRV:
		if(nr >= DSL_PMI_IOCTL_DRV_CMD_LAST_ENTRY)
			return PMI_ERR(RET_PMI_IOCTL_INVAL_DRV_CMD);
		break;
	case DSL_PMI_IOC_TYPE_DEV:
		if(nr >= DSL_PMI_IOCTL_DEV_CMD_LAST_ENTRY)
			return PMI_ERR(RET_PMI_IOCTL_INVAL_DEV_CMD);
		break;
	case DSL_PMI_IOC_TYPE_OP:
		if(nr >= DSL_PMI_IOCTL_OP_CMD_LAST_ENTRY)
			return PMI_ERR(RET_PMI_IOCTL_INVAL_OP_CMD);
		break;
#	if (DSL_PMI_SUPPORT_DP_ACCESS == 1)
	case DSL_PMI_IOC_TYPE_DP:
		if(nr >= DSL_PMI_IOCTL_DP_CMD_LAST_ENTRY)
			return PMI_ERR(RET_PMI_IOCTL_INVAL_DP_CMD);
		break;
#	endif
#	if (DSL_PMI_SUPPORT_DRR_ACCESS == 1)
	case DSL_PMI_IOC_TYPE_DRR:
		if(nr >= DSL_PMI_IOCTL_DRR_CMD_LAST_ENTRY)
			return PMI_ERR(RET_PMI_IOCTL_INVAL_DRR_CMD);
		break;
#	endif
	case DSL_PMI_IOC_TYPE_TFW:
		if(nr >= DSL_PMI_IOCTL_TFW_CMD_LAST_ENTRY)
			return PMI_ERR(RET_PMI_IOCTL_INVAL_TFW_CMD);
		break;

	default:
		return PMI_ERR(RET_PMI_IOCTL_INVAL_TYPE);
	}

	return IFX_SUCCESS;
}

#undef GET_FIELD_3
#undef SEPARATOR
#undef NO_SEPARATOR

#define GET_FIELD_3(FIO_CMD, ARG_TYPE, CMD_DESCR, sep) {(FIO_CMD), sizeof(ARG_TYPE), f##FIO_CMD} sep
#define SEPARATOR  ,
#define NO_SEPARATOR

/* IOCTL Function Table: driver functions (state >= e_dsl_pmi_device_cfg_state_initial) */
struct dsl_pmi_ioctl_fct_table_entry_s g_dsl_pmi_ioctl_fct_table_drv_cmds[DSL_PMI_IOCTL_DRV_CMD_LAST_ENTRY + 1] =
{
	DSL_PMI_IOCTL_INTERFACE_DRIVER_CMDS
};

/* IOCTL Function Table: device functions (state >= e_dsl_pmi_device_cfg_state_drv_init) */
struct dsl_pmi_ioctl_fct_table_entry_s g_dsl_pmi_ioctl_fct_table_dev_cmds[DSL_PMI_IOCTL_DEV_CMD_LAST_ENTRY + 1] =
{
	DSL_PMI_IOCTL_INTERFACE_DEV_CMDS
};

/* IOCTL Function Table: operation functions (state == e_dsl_pmi_device_cfg_state_dev_op) */
struct dsl_pmi_ioctl_fct_table_entry_s g_dsl_pmi_ioctl_fct_table_op_cmds[DSL_PMI_IOCTL_OP_CMD_LAST_ENTRY + 1] =
{
	DSL_PMI_IOCTL_INTERFACE_FW_CMDS
};

#if (DSL_PMI_SUPPORT_DP_ACCESS == 1)
/* IOCTL Function Table: datapath functions (state == e_dsl_pmi_device_cfg_state_dev_op) */
struct dsl_pmi_ioctl_fct_table_entry_s g_dsl_pmi_ioctl_fct_table_dp_cmds[DSL_PMI_IOCTL_DP_CMD_LAST_ENTRY + 1] =
{
	DSL_PMI_IOCTL_INTERFACE_DP_CMDS
};
#endif

#if (DSL_PMI_SUPPORT_DRR_ACCESS == 1)
/* IOCTL Function Table: Dynamic Rate Reporting functions (state == e_dsl_pmi_device_cfg_state_dev_op) */
struct dsl_pmi_ioctl_fct_table_entry_s g_dsl_pmi_ioctl_fct_table_drr_cmds[DSL_PMI_IOCTL_DRR_CMD_LAST_ENTRY + 1] =
{
	DSL_PMI_IOCTL_INTERFACE_DRR_CMDS
};
#endif

/* IOCTL Function Table: EOC Transparent forwarding (state == e_dsl_pmi_device_cfg_state_dev_op) */
struct dsl_pmi_ioctl_fct_table_entry_s g_dsl_pmi_ioctl_fct_table_tfw_cmds[DSL_PMI_IOCTL_TFW_CMD_LAST_ENTRY + 1] =
{
	DSL_PMI_IOCTL_INTERFACE_TFW_CMDS
};


#undef GET_FIELD_3
#undef SEPARATOR
#undef NO_SEPARATOR

/** execute an ioctl command.

\param
   p_instance points to the user instance data.
\param
   cmd ioctl command.
\param
   p_fio_args command arguments.

\return
   0 command execution successful
   -1 error in execution and the operation code is set in the arg struct.
*/
IFX_int_t dsl_pmi_fio_cmd_exec(
	struct dsl_pmi_user_instance_s *p_instance,
	IFX_uint_t cmd,
	union dsl_pmi_ioctl_args_u *p_fio_args)
{
	IFX_int_t cmd_retval = -1;
	IFX_uint_t type = _IOC_TYPE_PMI(cmd);
	IFX_uint_t nr = _IOC_NR_PMI(cmd);

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

/*
	PMI_USR_DBG(PMI, PMI_PRN_LOW, ("ioctl cmd[Type '%c'(%02X) - 0x%02X] - exec" PMI_CRLF,
		(IFX_char_t)type, type, nr));
*/

	pmios_memset(&p_fio_args->cntrl, 0x00, sizeof(struct dsl_pmi_ioctl_cntrl_s));
	switch (type)
	{
	case DSL_PMI_IOC_TYPE_DRV:
		cmd_retval = g_dsl_pmi_ioctl_fct_table_drv_cmds[nr].ioctl_fct(p_instance, p_fio_args);
		break;
	case DSL_PMI_IOC_TYPE_DEV:
		if (!p_instance->p_device)
		{
			PMI_USR_ERR(PMI, ("ioctl cmd[Type '%c'(%02X) - 0x%02X] - missing device" PMI_CRLF,
				(IFX_char_t)type, type, nr));
			return PMI_ERR(RET_PMI_CFG_INVALID);
		}
		cmd_retval = g_dsl_pmi_ioctl_fct_table_dev_cmds[nr].ioctl_fct(p_instance, p_fio_args);
		break;
	case DSL_PMI_IOC_TYPE_OP:
		if (!p_instance->p_device)
		{
			PMI_USR_ERR(PMI, ("ioctl cmd[Type '%c'(%02X) - 0x%02X] - missing device" PMI_CRLF,
				(IFX_char_t)type, type, nr));
			return PMI_ERR(RET_PMI_CFG_INVALID);
		}
		cmd_retval = g_dsl_pmi_ioctl_fct_table_op_cmds[nr].ioctl_fct(p_instance, p_fio_args);
		break;
#	if (DSL_PMI_SUPPORT_DP_ACCESS == 1)
	case DSL_PMI_IOC_TYPE_DP:
		if (!p_instance->p_device)
		{
			PMI_USR_ERR(PMI, ("ioctl cmd[Type '%c'(%02X) - 0x%02X] - missing device" PMI_CRLF,
				(IFX_char_t)type, type, nr));
			return PMI_ERR(RET_PMI_CFG_INVALID);
		}
		cmd_retval = g_dsl_pmi_ioctl_fct_table_dp_cmds[nr].ioctl_fct(p_instance, p_fio_args);
		break;
#	endif
#	if (DSL_PMI_SUPPORT_DRR_ACCESS == 1)
	case DSL_PMI_IOC_TYPE_DRR:
		if (!p_instance->p_device)
		{
			PMI_USR_ERR(PMI, ("ioctl cmd[Type '%c'(%02X) - 0x%02X] - missing device" PMI_CRLF,
				(IFX_char_t)type, type, nr));
			return PMI_ERR(RET_PMI_CFG_INVALID);
		}
		cmd_retval = g_dsl_pmi_ioctl_fct_table_drr_cmds[nr].ioctl_fct(p_instance, p_fio_args);
		break;
#	endif
	case DSL_PMI_IOC_TYPE_TFW:
		if (!p_instance->p_device)
		{
			PMI_USR_ERR(PMI, ("ioctl cmd[Type '%c'(%02X) - 0x%02X] - missing device" PMI_CRLF,
				(IFX_char_t)type, type, nr));
			return PMI_ERR(RET_PMI_CFG_INVALID);
		}
		if (nr >= sizeof(g_dsl_pmi_ioctl_fct_table_tfw_cmds) / sizeof(g_dsl_pmi_ioctl_fct_table_tfw_cmds[0]))
		{
			break;
		}
		cmd_retval = g_dsl_pmi_ioctl_fct_table_tfw_cmds[nr].ioctl_fct(p_instance, p_fio_args);
		break;
	default:
		cmd_retval = PMI_ERR(RET_PMI_IOCTL_INVAL_TYPE);
	}

	if (p_fio_args->cntrl.nlength == 0)
	{
		p_fio_args->cntrl.nerror = cmd_retval;
		p_fio_args->cntrl.nlength = sizeof(struct dsl_pmi_ioctl_cntrl_s);
	}

	return cmd_retval;
}


