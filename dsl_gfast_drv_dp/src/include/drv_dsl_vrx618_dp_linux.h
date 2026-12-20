#ifndef _DRV_DSL_VRX618_DP_LINUX_H
#define _DRV_DSL_VRX618_DP_LINUX_H
/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   DSL G.Fast VRX618 Datapath Driver - DataPath Driver Linux interface
*/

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

extern struct device *dsl_dp_device_get(
		unsigned int dev_num);

#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_DSL_VRX618_DP_LINUX_H */


