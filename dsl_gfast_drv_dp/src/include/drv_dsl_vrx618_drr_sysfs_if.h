#ifndef _DRV_DSL_VRX618_DRR_SYSFS_IF_H
#define _DRV_DSL_VRX618_DRR_SYSFS_IF_H
/****************************************************************************

         Copyright (c) 2018 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   VRX618 DRR DP Add-on - Library SYSFS interface
*/

#include <linux/device.h>	/* struct device */

#ifdef __cplusplus
extern "C"
{
#endif

/** >> DRR SysFs interface >> */
extern int drv_dsl_drr_sysfs_register(struct device *dev);
extern int drv_dsl_drr_sysfs_unregister(struct device *dev);
/** << SysFs interface << */

#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_DSL_VRX618_DRR_SYSFS_IF_H */
