#ifndef _DRV_DSL_VRX618_DP_SYS_INFO_H
#define _DRV_DSL_VRX618_DP_SYS_INFO_H
/****************************************************************************

         Copyright (c) 2016 - 2018 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/


/** \file
   DSL G.Fast VRX618 Datapath Driver - collect system info.
*/


#ifdef __cplusplus
	extern "C" {
#endif

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>


/** UGW version
   - UGW V8.x - DP liberary interface have been changed
*/
#ifndef VENDOR_ORIGINAL_CODE
#		define DSL_DP_IFACE_UGW_VERS	8
#else
#if !defined(DSL_DP_IFACE_UGW_VERS)
#	if (LINUX_VERSION_CODE < KERNEL_VERSION(4,9,0))
#		define DSL_DP_IFACE_UGW_VERS	7
#	else
#		define DSL_DP_IFACE_UGW_VERS	8
#	endif
#endif
#endif


#if (DSL_DP_IFACE_UGW_VERS == 8)
#	define DSL_DP_MAX_ETH_ALEN	DP_MAX_ETH_ALEN
#else
#	define DSL_DP_MAX_ETH_ALEN	MAX_ETH_ALEN
#endif

#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_DSL_VRX618_DP_SYS_INFO_H */


