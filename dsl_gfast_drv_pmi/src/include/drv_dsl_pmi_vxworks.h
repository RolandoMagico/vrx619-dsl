#ifndef _DRV_IVE_VXWORKS_H
#define _DRV_IVE_VXWORKS_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   This file contains the includes and the defines
   specific to the DevIO Implementation (OS Independant)

*/

#ifdef __cplusplus
extern "C"
{
#endif

/* ============================================================================
   Includes
   ========================================================================= */


/* ============================================================================
   Global Function (VxWorks) - declarations
   ========================================================================= */

extern int ive_module_create(void);
extern int ive_module_delete(void);
extern int ive_module_create_cfg_set(
	unsigned char  new_dbg_level);

#ifdef __cplusplus
}
#endif

#endif /* _DRV_IVE_VXWORKS_H */

