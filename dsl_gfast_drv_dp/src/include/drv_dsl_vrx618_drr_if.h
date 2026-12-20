#ifndef _DRV_DSL_VRX618_DRR_IF_H
#define _DRV_DSL_VRX618_DRR_IF_H
/****************************************************************************

         Copyright (c) 2018 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   VRX618 DRR DP Add-on - Library interface
*/

#ifdef __cplusplus
extern "C"
{
#endif

/** >> DRR main interface >> */

/** Get DRR configuration
 *
\param
   id   DRR instance number

\param
   p_ifname   Pointe to queues' interface name. NULL terminated 32 bytes size.

\param
   p_operation   pointer to last configuration operation

\param
   p_period_us  pointer to reporting rate in microseconds

\param
   p_dest_address  pointer to destination FW memory address for Queue Fill Levels

\return
   0: success
   =!0: error
*/
extern int drr_cfg_get(
	unsigned int id,
	char *p_ifname,
	unsigned int *p_operation,
	unsigned int *p_period_us,
	unsigned int *p_dest_address);

/** DRR Init
 *
\param
   id   DRR instance number

\param
   p_ifname   Pointe to queues' interface name. NULL terminated 32 bytes size.

\param
   period_us   Reporting rate in microseconds

\param
   dest_address   Destination FW memory address for Queue Fill Levels

\return
   0: success
   =!0: error
*/
extern int drr_init(
	unsigned int id,
	char *p_ifname,
	unsigned int period_us,
	unsigned int dest_address);

/** DRR Reconfig
 *
\remark Can be called if DRR already inited.

\param
   id   DRR instance number

\param
   p_ifname   Pointer to queues' interface name. NULL terminated 32 bytes size.

\param
   period_us  Reporting rate in microseconds

\param
   dest_address  Destination FW memory address for Queue Fill Levels

\return
   0: success
   =!0: error
*/
extern int drr_reconfig(
	unsigned int id,
	char *p_ifname,
	unsigned int period_us,
	unsigned int dest_address);

/** DRR Release
 *
\param
   id   DRR instance number

\return
   0: success
   =!0: error
*/
extern int drr_release(
	unsigned int id);


/** Get DRR control
 *
\param
   id   DRR instance number

\param
   p_operation   pointer to control operation

\return
   0: success
   =!0: error
*/
extern int drr_ctrl_get(
	unsigned int id,
	unsigned int *p_operation);

/** Start DRR
 *
\remark Should be called if DRR inited.

\param
   id   DRR instance number

\return
   0: success
   =!0: error
*/
extern int drr_ctrl_start(
	unsigned int id);

/** Stop DRR
 *
\remark Should be called if DRR started.

\param
   id   DRR instance number

\return
   0: success
   =!0: error
*/
extern int drr_ctrl_stop(
	unsigned int id);

/** Pause DRR
 *
\remark Should be called if DRR started.

\param
   id   DRR instance number

\return
   0: success
   =!0: error
*/
extern int drr_ctrl_pause(
	unsigned int id);

/** Rewoke DRR
 *
\remark Should be called only if DRR is paused.

\param
   id   DRR instance number

\return
   0: success
   =!0: error
*/
extern int drr_ctrl_rewoke(
	unsigned int id);

/** << DRR main interface << */

#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_DSL_VRX618_DRR_IF_H */
