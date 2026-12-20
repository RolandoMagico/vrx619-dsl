#ifndef _DRV_DSL_PMI_LINUX_SYSFS_H
#define _DRV_DSL_PMI_LINUX_SYSFS_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Linux - sysfs interface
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

extern int drv_dsl_gfast_pmi_sysfs_register(struct device *dev);
extern int drv_dsl_gfast_pmi_sysfs_unregister(struct device *dev);

#ifdef __cplusplus
}
#endif

#endif   /* #if defined(LINUX) && defined(__KERNEL__) */
#endif   /* _DRV_DSL_PMI_LINUX_SYSFS_H */

