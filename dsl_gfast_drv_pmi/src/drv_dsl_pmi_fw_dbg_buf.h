#ifndef _DRV_DSL_PMI_FW_DBG_BUF_H
#define _DRV_DSL_PMI_FW_DBG_BUF_H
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

/** FW Debug Buffer - control struct for debug buffer */
struct pmi_fw_dbg_buf_s
{
	/** Buffer current control state */
	IFX_boolean_t enabled;
	/** Physical base address of the buffer */
	IFX_void_t *p_base_addr;
	/** Size of the buffer in bytes */
	IFX_uint32_t size;
};

#ifdef __cplusplus
}
#endif

#endif      /* #ifndef _DRV_DSL_PMI_FW_DBG_BUF_H */
