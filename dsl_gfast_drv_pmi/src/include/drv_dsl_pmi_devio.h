#ifndef _DRV_DSL_PMI_DEVIO_H
#define _DRV_DSL_PMI_DEVIO_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   This file contains the includes and the defines specific to the
   DevIO Implementation (OS Independant)

*/

#ifdef __cplusplus
extern "C"
{
#endif

/* ============================================================================
   Includes
   ========================================================================= */


/* ============================================================================
   Global Function (DEVIO) - declarations
   ========================================================================= */

extern int dsl_pmi_module_create(void);
extern int dsl_pmi_module_delete(void);
extern int dsl_pmi_module_create_cfg_set(
	unsigned int new_dbg_level);

extern int dsl_pmi_module_ftdi_if_set(
	int ftdi_if_num, void* p_ftdi_if);

#ifdef __cplusplus
}
#endif

#endif /* _DRV_DSL_PMI_DEVIO_H */

