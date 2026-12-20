#ifndef _DRV_DSL_VRX618_DP_LINUX_SYSFS_H
#define _DRV_DSL_VRX618_DP_LINUX_SYSFS_H
/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Linux - VRX618 Datapath, sysfs interface
*/

#if defined(LINUX) && defined(__KERNEL__)

#ifdef __cplusplus
extern "C"
{
#endif

/* Linux Includes*/
#include <linux/kernel.h>
#ifdef MODULE
#	include <linux/module.h>
#endif
#include <linux/device.h>

extern int drv_dsl_dp_sysfs_register(struct device *dev);
extern int drv_dsl_dp_sysfs_unregister(struct device *dev);

#ifdef __cplusplus
}
#endif

#endif   /* #if defined(LINUX) && defined(__KERNEL__) */
#endif   /* _DRV_DSL_VRX618_DP_LINUX_SYSFS_H */

