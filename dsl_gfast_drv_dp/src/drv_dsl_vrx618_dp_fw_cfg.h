#ifndef _DRV_DSL_VRX618_DP_ATM_FW_CFG_H
#define _DRV_DSL_VRX618_DP_ATM_FW_CFG_H
/****************************************************************************

         Copyright 2020, MaxLinear, Inc.
         Copyright 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   DSL G.Fast VRX618 Datapath Driver - ATM FW Configuration
*/

#ifdef __cplusplus
extern "C"
{
#endif

#include "drv_dsl_vrx618_dp_if.h"

/* current list of supported FW Messages */
#define DP_FW_MSG__MODEM_FSM_STATE_GET  0x0200
#define DP_FW_MSG__AAL5_QUEUE_CFG       0x9116
#define DP_FW_MSG__AAL5_VCC_CFG         0x9117
#define DP_FW_MSG__AAL5_VLAN_CFG        0x9118
#define DP_FW_MSG__VERSION_INFO_GET     0x1000
#define DP_FW_MSG__TRAFFIC_CONTROL_SET  0x8108


/** Basic init of the FW message send control.
   Prepare the control structure to send a DSL FW message per line.
   The message send callback (via the PMI driver) is a blocking call
   - use direct callback for send triggers from the user space
   - use a Linux work-queue for send triggers from interrupt level.

\param p_plat_ctx  points to the DP driver context

*/
extern int dp_drv_fw_cfg_basic_init(
	struct dsl_dp_plat_ctx_s *p_plat_ctx);


/** Release of the FW config module.
\param p_plat_ctx  points to the DP driver context
*/
extern int dp_drv_fw_cfg_basic_release(
	struct dsl_dp_plat_ctx_s *p_plat_ctx);


/** send a DSL FW Traffic Control message via the PMI inter-driver communication

   Required for FLM and LGM - impact for all systems!!!
   On the FLM and LGM platfrom the RX buffers are not under the control of the
   DP driver. To avoid an unexpected access to the buffers we have to ensure that
   no traffic will come in before the complete setup has been done.
   - the DSL FW will keep the traffic disabled after reaching showtime.
   - the DP will enable the traffic after the setup is complete.

\note
   Because this requires a change of the VRX618 DSL FW this would have impact to
   all the systems (also GRX550 based)

\param p_plat_ctx  points to the DP driver context
\param line_num  selects the DSL line number
\param rx_traffic_cfg  enable/disable traffic on DSL FW level
   0: disable RX traffic
   1: enable RX traffic
\param wq_exec  selects direct or background execution
   0: direct msg send
   1: forward the operation to a work queue

*/
extern int dp_drv_fw_msg_send__pmi_cb_traffic_ctrl(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	int line_num,
	unsigned short rx_traffic_cfg,
	int wq_exec);

/** send a DSL FW Datapath Config message via the PMI inter-driver communication

\attention
   This functionality is only required on FLM and LGM based systems
   The function here is only to have the same programming sequence and is a dummy function.

   PTM only (FLM and LGM): for the further packet processing the FLM and LGM
   system requires the subif information. To introduction will be done by the
   DSL FW (IPTC) and therefore the corresponding subif has to be configured.
   ATM - not required: in ATM the PVC information is used and this info is
   already available within the DSL FW.

\param p_plat_ctx  points to the DP driver context
\param line_num  selects the DSL line number
\param subif_num  subif which has to be configured
\param wq_exec  selects direct or background execution
   0: direct msg send
   1: forward the operation to a work queue

*/
extern int dp_drv_fw_msg_send__pmi_cb_datapath_cfg(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	int line_num,
	int subif_num,
	int wq_exec);


/** send a DSL FW message via the PMI inter-driver communication
   The setup of the message is generated out from the current configuration
   (from the DP driver context)
\param p_plat_ctx  points to the DP driver context
\param line_num  selects the DSL line number
\param msg_op  selects the msg send operation
\param wq_exec  selects direct or background execution
   0: direct msg send
   1: forward the operation to a work queue

*/
extern int dp_drv_fw_msg_send__pmi_cb_from_ctx(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	int line_num,
	unsigned int msg_op,
	int wq_exec);

#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_DSL_VRX618_DP_ATM_FW_CFG_H */


