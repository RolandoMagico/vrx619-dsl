/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Phy Management Interface (PMI) Driver - Error Strings
*/


#include "ifx_types.h"
#include "drv_dsl_pmi_interface.h"
#include "drv_dsl_pmi_error.h"

/* ============================================================================
   Mapping index table
   ========================================================================= */

#if defined(DSL_PMI_SUPPORT_ERROR_STR) && (DSL_PMI_SUPPORT_ERROR_STR == 1)

#undef PMI_RETCODE_3
#undef SEPARATOR
#undef NO_SEPARATOR

#define PMI_RETCODE_3(ERR_CODE, ERROR_VAL, ERR_DESCR, sep) ERR_CODE##_map sep
#define SEPARATOR  ,
#define NO_SEPARATOR

/* Enumeration over all return and error codes. */
enum  dsl_pmi_drv_return_codes_map_e
{
	DSL_PMI_DRV_ERROR_TABLE
};

#undef PMI_RETCODE_3
#undef SEPARATOR
#undef NO_SEPARATOR

#define PMI_RETCODE_3(ERR_CODE, ERROR_VAL, ERR_DESCR, sep) ERR_DESCR sep
#define SEPARATOR  ,
#define NO_SEPARATOR

/* IVE Driver Error Strings */
const IFX_char_t *dsl_pmi_drv_errorstr_long[] =
{
   DSL_PMI_DRV_ERROR_TABLE
};

#undef PMI_RETCODE_3
#undef SEPARATOR
#undef NO_SEPARATOR

#endif	/* #if defined(DSL_PMI_SUPPORT_ERROR_STR) && (DSL_PMI_SUPPORT_ERROR_STR == 1) */


/**
   IVE Driver Return Code Get - returns the description for the given return code.

*/
IFX_int_t dsl_pmi_drv_errorstr_get(
	const IFX_int_t ret_code,
	const IFX_char_t **pp_long_descr)
{
#if defined(DSL_PMI_SUPPORT_ERROR_STR) && (DSL_PMI_SUPPORT_ERROR_STR == 1)

	IFX_int_t   op_code = (ret_code < 0) ? -ret_code : ret_code;
	IFX_int_t   map_idx = (IFX_int_t)RET_PMI_SUCCESS_map;

	if (pp_long_descr == IFX_NULL)
	{
		return IFX_ERROR;
	}

	if (op_code >= RET_PMI_LAST)
	{
		*pp_long_descr = "invalid";
		return IFX_ERROR;
	}
	else if ((op_code > RET_PMI_MISC_FIRST) && (op_code < RET_PMI_LAST))
		map_idx = (op_code - RET_PMI_MISC_FIRST) + RET_PMI_MISC_FIRST_map;
	else if ((op_code > RET_PMI_FW_FL_FIRST) && (op_code < RET_PMI_FW_FL_LAST))
		map_idx = (op_code - RET_PMI_FW_FL_FIRST) + RET_PMI_FW_FL_FIRST_map;
	else if ((op_code > RET_PMI_DRR_ACC_FIRST) && (op_code < RET_PMI_DRR_ACC_LAST))
		map_idx = (op_code - RET_PMI_DRR_ACC_FIRST) + RET_PMI_DRR_ACC_FIRST_map;
	else if ((op_code > RET_PMI_DP_ACC_FIRST) && (op_code < RET_PMI_DP_ACC_LAST))
		map_idx = (op_code - RET_PMI_DP_ACC_FIRST) + RET_PMI_DP_ACC_FIRST_map;
	else if ((op_code > RET_PMI_MSG_FIRST) && (op_code < RET_PMI_MSG_LAST))
		map_idx = (op_code - RET_PMI_MSG_FIRST) + RET_PMI_MSG_FIRST_map;
	else if ((op_code > RET_PMI_TFW_FIRST) && (op_code < RET_PMI_TFW_LAST))
		map_idx = (op_code - RET_PMI_TFW_FIRST) + RET_PMI_TFW_FIRST_map;
	else if ((op_code > RET_PMI_DL_FIRST) && (op_code < RET_PMI_DL_LAST))
		map_idx = (op_code - RET_PMI_DL_FIRST) + RET_PMI_DL_FIRST_map;
	else if ((op_code > RET_PMI_OP_FIRST) && (op_code < RET_PMI_OP_LAST))
		map_idx = (op_code - RET_PMI_OP_FIRST) + RET_PMI_OP_FIRST_map;
	else if ((op_code > RET_PMI_CFG_FIRST) && (op_code < RET_PMI_CFG_LAST))
		map_idx = (op_code - RET_PMI_CFG_FIRST) + RET_PMI_CFG_FIRST_map;
	else if ((op_code > RET_PMI_IOCTL_FIRST) && (op_code < RET_PMI_IOCTL_LAST))
		map_idx = (op_code - RET_PMI_IOCTL_FIRST) + RET_PMI_IOCTL_FIRST_map;
	else if ((op_code > RET_PMI_COM_FIRST) && (op_code < RET_PMI_COM_LAST))
		map_idx = (op_code - RET_PMI_COM_FIRST) + RET_PMI_COM_FIRST_map;
	else if ((op_code == RET_PMI_SUCCESS)  || (op_code < RET_PMI_ERROR))
		map_idx = op_code;
	else
		{
			/** no valid error found within the the range */
			*pp_long_descr = "unknown";
			return IFX_ERROR;
		}

	if (map_idx >= RET_PMI_LAST_map)
	{
		*pp_long_descr = "not found";
		return IFX_ERROR;
	}
	*pp_long_descr = dsl_pmi_drv_errorstr_long[map_idx];

	return IFX_SUCCESS;

#else

	/* not supported */
	if (pp_long_descr != IFX_NULL)
	{
		*pp_long_descr = "err str not enabled";
	}
	return IFX_ERROR;

#endif	/* #if defined(DSL_PMI_SUPPORT_ERROR_STR) && (DSL_PMI_SUPPORT_ERROR_STR == 1) */
}




