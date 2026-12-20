#ifndef _DRV_DSL_VRX618_DRR_CALLBACK_IF_H
#define _DRV_DSL_VRX618_DRR_CALLBACK_IF_H
/****************************************************************************

         Copyright (c) 2018 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   VRX618 DRR DP Add-on - Callback interface
*/

#include <linux/netdevice.h>	/** struct net_device */

#ifdef __cplusplus
extern "C"
{
#endif

/** >> DRR Callback interface >> */

/** Callback type for DP function returning net_device pointer */
typedef struct net_device *(*p_dp_drr_callback_netdevice_get_t)(unsigned int dev_num);

extern p_dp_drr_callback_netdevice_get_t gp_dp_drr_callback_netdevice_get;
/** << DRR Callback interface << */

#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_DSL_VRX618_DRR_CALLBACK_IF_H */
