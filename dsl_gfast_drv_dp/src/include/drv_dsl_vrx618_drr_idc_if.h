#ifndef _DRV_DSL_VRX618_DRR_IDC_IF_H
#define _DRV_DSL_VRX618_DRR_IDC_IF_H
/****************************************************************************

         Copyright (c) 2018 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   VRX618 DRR DP Add-on - Library IDC interface
*/

#if defined(SUPPORT_DRR_IDC_FEATURE) && (SUPPORT_DRR_IDC_FEATURE == 1)

#ifdef __cplusplus
extern "C"
{
#endif

/** >> DRR Inter-driver communication interface >> */

/** DRR Add-on handler for all callback functions */
extern int drr_fct_cb_drr_op(
	void *p_cb_op_data);

/** << Inter-driver communication interface << */

#ifdef __cplusplus
}
#endif

#endif /* defined(SUPPORT_DRR_IDC_FEATURE) && (SUPPORT_DRR_IDC_FEATURE == 1) */

#endif	/* #ifndef _DRV_DSL_VRX618_DRR_IDC_IF_H */
