#ifndef _VRX618_DSL_PCIE_CALLBACK_DATA_H
#define _VRX618_DSL_PCIE_CALLBACK_DATA_H
/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   VRX618 PCIe Endpoint Driver - PCIe Endpoint Driver Global callback functions.

   This functions provide global access to shared resources used by different
   drivers (PMI, datapath driver).

*/

#ifdef __cplusplus
extern "C"
{
#endif

/* PCIe Endpoint Driver - Callback handling

   Version 0
      A structure containing all available callback functions is exchanged
     (obsulate - kept only for backward compatibility).

   Version 1
      Only 2 generic callback functions are provided:
      - callbacks from the PMI driver
      - callbacks from the datapath driver

      Those callback functions are implemented in the PCIe Endpoint driver in
      form of a wrapper function and they would map a requested operation to the
      corresponding PMI or datapath callback function.
      Therefore the PMI and/or the datapath driver have to registered the corresponding
      operation functions with in the PCIe Endpoint driver (while startup).
      If the callbacks are not registered an operation call returns a corresponding
      error code (operation not available).

      To call a PMI or datapath operation the corresponding callback function has
      to be called with the operation ID and matching argument structure.


*/


/** support callback version 1 */
#define DSL_GFAST_PCIE_CB_HAVE_VER1	1

/** Lock control - get the lock with the callback call */
#define DSL_GFAST_PCIE_CB_LOCK_CNTRL_GET	0x1
/** Lock control - release the lock with the callback call */
#define DSL_GFAST_PCIE_CB_LOCK_CNTRL_RELEASE	0x2


/* === Callback handling version 0 ==================
*/

/** PCIe global callback functions
   The PCIe Endpoint driver provides some function for global
   register access.
   The access can be controlled by the "lock_cntrl" argument which allows
   the lock/unlock the access.
*/
struct drv_pcie_ep_callbacks_s
{
	/** global access - common register read */
	int (*f_cb_reg_rd)(int pcie_if_num,
		unsigned int lock_cntrl, unsigned int apr_idx,
		unsigned int dev_addr24, unsigned int *p_regval);
	/** global access - common register write */
	int (*f_cb_reg_wr)(int pcie_if_num,
		unsigned int lock_cntrl, unsigned int apr_idx,
		unsigned int dev_addr24, unsigned int regval);
	/** global access - common register read modify write */
	int (*f_cb_reg_rd_mod_wr)(int pcie_if_num,
		unsigned int lock_cntrl, unsigned int apr_idx,
		unsigned int dev_addr24, unsigned int wr_mask, unsigned int *p_regval);

	/** global access - MSI_INT_MASK register read */
	int (*f_cb_reg_rd__msi_int_mask)(int pcie_if_num,
		unsigned int lock_cntrl, unsigned int apr_idx,
		unsigned int *p_regval);
	/** global access - MSI_INT_MASK register write */
	int (*f_cb_reg_wr__msi_int_mask)(int pcie_if_num,
		unsigned int lock_cntrl, unsigned int apr_idx,
		unsigned int regval);
	/** global access - MSI_INT_MASK register read modify write */
	int (*f_cb_reg_rd_mod_wr__msi_int_mask)(int pcie_if_num,
		unsigned int lock_cntrl, unsigned int apr_idx,
		unsigned int wr_mask, unsigned int *p_regval);

	/** global access - OSCCFG register read */
	int (*f_cb_reg_rd__osccfg)(int pcie_if_num,
		unsigned int lock_cntrl, unsigned int apr_idx,
		unsigned int *p_regval);
	/** global access - OSCCFG register write */
	int (*f_cb_reg_wr__osccfg)(int pcie_if_num,
		unsigned int lock_cntrl, unsigned int apr_idx,
		unsigned int regval);
	/** global access - OSCCFG register read modify write */
	int (*f_cb_reg_rd_mod_wr__osccfg)(int pcie_if_num,
		unsigned int lock_cntrl, unsigned int apr_idx,
		unsigned int wr_mask, unsigned int *p_regval);

	/** global access - ACA UMT message address get */
	unsigned int (*f_aca_umt_msg_addr_get)(void);
};

/* === Callback handling version 1 ==================
*/

/** Support DP tc mode */
#define DSL_GFAST_PCIEP_CB_HAVE_TC_MODE 	1


/* Common error/return codes
   Offset: 5000 */
/** Callback return code - callback is not registered */
#define DSL_GFAST_CB_ERR_NOT_REGISTERED		(-5001)
/** Callback return code - fatal error occured,
    cannot solved by the driver itself */
#define DSL_GFAST_CB_ERR_FATAL			(-5002)
/** Callback return code - callback operation requires/request a recovery */
#define DSL_GFAST_CB_RECOVERY_REQU		(-5003)

/* PMI Driver specific error/return codes
   Offset: 5100 */
/** Callback return code - PMI callback operation is unknown */
#define DSL_GFAST_PMI_OP_ERR_UNKNOWN		(-5101)
/** Callback return code - PMI fatal error occured,
    cannot solved by the driver itself */
#define DSL_GFAST_PMI_OP_ERR_FATAL		(-5102)
/** Callback return code - PMI callback operation requires/request a recovery */
#define DSL_GFAST_PMI_OP_RECOVERY_REQU		(-5103)

/* DP Driver specific error/return codes
   Offset: 5200 */
/** Callback return code - Datapath callback operation is unknown */
#define DSL_GFAST_DP_OP_ERR_UNKNOWN		(-5201)
/** Callback return code - Datapath fatal error occured,
    cannot solved by the driver itself */
#define DSL_GFAST_DP_OP_ERR_FATAL			(-5202)
/** Callback return code - Datapath callback operation requires/request a recovery */
#define DSL_GFAST_DP_OP_RECOVERY_REQU		(-5203)

/** PMI callback function type - generic PMI driver operation

\param
   pcie_if_num  selects the used PCIe interface
\param
   dev_num  selects the connected device
\param
   lock_cntrl  controls the synchronisation and protection of the operation.
\param
   p_cb_op_data  points to the given operation data

\return
   0: success
   =!0: error
*/
typedef int (*fct_cb_pmi_op)(
	int pcie_if_num, int dev_num, unsigned int lock_cntrl, void *p_cb_op_data);


/** Datapath callback function - generic datapath driver operation
\param
   pcie_if_num  selects the used PCIe interface
\param
   lock_cntrl  controls the synchronisation and protection of the operation.
\param
   p_cb_op_data  points to the given operation data

\return
   0: success
   =!0: error
*/
typedef int (*fct_cb_dp_op)(
	int pcie_if_num, unsigned int lock_cntrl, void *p_cb_op_data);


/** PCIe global callback functions (Version 1)

   This structurs provides callback functions which can be used by other modules.
\note
   Mostly the callback functions are not under the control of the PCIe EP driver.
   Therefore the PCIe EP driver provides only corresponding wrapper functions and
   the callback functions itself must be set from outside.
   If a callback function is not set, the wrapper function returns an
   corresponding error code (\ref DSL_GFAST_CB_ERR_NOT_REGISTERED).

   PMI driver related callbacks:
   For the device access in PCIe mode a indirect addressing is used. Therefore
   an address page registers (APR) are required and must be used for the address
   decoding. The VRX618 PMI driver is the responsible instance for control and
   manage the available APR register. Out from this the corresponding callback
   function must be provided by the PMI driver.

   Datapath driver related callbacks:
   The datapath driver is responsible to setup and control the driver configuration
   and settings. Therefore the driver provides callback functions to configure
   up/down the driver itself and to enter/exit DSL line showtime state within the
   datapath driver.

*/
struct drv_pcie_ep_callbacks_v1_s
{
	/** global access - ACA UMT message address get */
	unsigned int (*f_aca_umt_msg_addr_get)(void);

	/** PMI callback function - generic PMI driver operation */
	fct_cb_pmi_op f_cb_pmi_op;
	/** Datapath callback function - generic datapath driver operation */
	fct_cb_dp_op f_cb_dp_op;
};

/* === PMI Driver generic callback function definition
   Via the generic operation interface the PMI driver provides global
   operations to other modules.
*/

#define DSL_GFAST_PMI_OP_DATA_FCT_ID_GET(P_OP_DATA) \
	((P_OP_DATA)->op_id & 0x0000FFFF)

#define DSL_GFAST_PMI_OP_DATA_SIZE_GET(P_OP_DATA) \
	(((P_OP_DATA)->op_id & 0xFFFF0000) >> 16)

#define DSL_GFAST_PMI_OP_ID_CALC(CMD_ID, DATA_SIZE) \
	((((DATA_SIZE) & 0x0000FFFF) << 16) | ((CMD_ID) & 0x0000FFFF))


/** PCIe IF PMI callback handling - generic header */
struct dsl_gfast_pmi_op_hdr_s
{
	/** operation id
	    lo word: function id
	    hi word: struct size for verification */
	unsigned int op_id;
};

/* ------------------------------------
   PMI Driver - callback operation codes
*/

/** request PMI register read access */
#define DSL_GFAST_PMI_OP_DEV_REG_RD		0x0001
/** request PMI register write access */
#define DSL_GFAST_PMI_OP_DEV_REG_WR		0x0002
/** request PMI register read modify write access */
#define DSL_GFAST_PMI_OP_DEV_REG_RD_MOD_WR	0x0003

/** request PMI register MSI_INT_MASK read access */
#define DSL_GFAST_PMI_OP_MSI_INT_MASK_RD	0x0004
/** request PMI register MSI_INT_MASK write access */
#define DSL_GFAST_PMI_OP_MSI_INT_MASK_WR	0x0005
/** request PMI register MSI_INT_MASK read modify write access */
#define DSL_GFAST_PMI_OP_MSI_INT_MASK_RD_MOD_WR	0x0006

/** request PMI register OSCCFG read access */
#define DSL_GFAST_PMI_OP_OSCCFG_RD		0x0007
/** request PMI register OSCCFG write access */
#define DSL_GFAST_PMI_OP_OSCCFG_WR		0x0008
/** request PMI register OSCCFG read modify write access */
#define DSL_GFAST_PMI_OP_OSCCFG_RD_MOD_WR	0x0009


/** PCIe - PMI platform interface: register access data */
struct dsl_gfast_pmi_op_dev_reg_s
{
	/** operation id
	    lo word: function id
	    hi word: struct size for verification */
	unsigned int op_id;
	/** used apr_idx for the device access */
	unsigned int apr_idx;
	/** register 24bit device address */
	unsigned int dev_addr24;
	/** register value */
	unsigned int regval;
	/** register value (used for rd mod wr) */
	unsigned int wr_mask;
};


/** PMI Driver: open the intenal device instance
   - line number selects the device (part of the callback)
   - no further parameter */
#define DSL_GFAST_PMI_OP_DEV_OPEN	0x000A

/** PMI Driver: close the intenal device instance
   - line number selects the device (part of the callback)
   - no further parameter */
#define DSL_GFAST_PMI_OP_DEV_CLOSE	0x000B

/** PMI Driver: message send via the intenal device instance
   - line number selects the device (part of the callback)
   - message CMD and ACK buffer*/
#define DSL_GFAST_PMI_OP_DEV_MSG_SEND	0x000C

/** Maximum VRX618 Device Message payload size: depends on the VRX618 defines

   The max message size depends on the available mailbox size.
   MBox buffer size: 512
   MBox control/hdr:   8
   ---------------------
   ==> available message space: 512 - 8 = 504 byte
   +--------+------------...-----+
   |msg hdr | payload            |
   |(8 byte)| (496 byte)         |
   +--------+------------...-----+
*/
#define DSL_GFAST_PMI_OP_MAX_MSG_PAYL_LEN	496

/** PCIe - PMI platform interface: device message
   (similar / equal to the ioctl struct)
*/
struct dsl_gfast_pmi_op_dev_msg_s
{
	/** Msg ID concerning the message catalog */
	unsigned short msgid;
	/** Reserved for internal use */
	unsigned short control;
	/** Message offset field */
	unsigned short offset;
	/** Size of the payload (byte) */
	unsigned short paylsize_byte;
	/** Message response return code */
	unsigned short ret_code;
	/** Reserved */
	unsigned short resrv;
	/** Points to the message payload */
	unsigned short *ppayload;
};

/** PCIe - PMI platform interface: device message send
*/
struct dsl_gfast_pmi_op_dev_msg_send_s
{
	/** operation id
	    lo word: function id
	    hi word: struct size for verification */
	unsigned int op_id;

	/** command message */
	struct dsl_gfast_pmi_op_dev_msg_s cmd_msg;
	/** acknowledge message */
	struct dsl_gfast_pmi_op_dev_msg_s ack_msg;
};


/* === Datapath Driver generic callback function definition
   Via the generic operation interface the datapath driver provides global
   operations to other modules.
*/


#define DSL_GFAST_DP_OP_DATA_FCT_ID_GET(P_OP_DATA) \
	((P_OP_DATA)->op_id & 0x0000FFFF)

#define DSL_GFAST_DRR_CHECK_BIT(OP_ID) \
	((OP_ID) & 0x00000100)

#define DSL_GFAST_DP_OP_DATA_SIZE_GET(P_OP_DATA) \
	(((P_OP_DATA)->op_id & 0xFFFF0000) >> 16)

#define DSL_GFAST_DP_OP_ID_CALC(CMD_ID, DATA_SIZE) \
	((((DATA_SIZE) & 0x0000FFFF) << 16) | ((CMD_ID) & 0x0000FFFF))

/** PCIe IF datapath callback handling - generic header */
struct dsl_gfast_dp_op_hdr_s
{
	/** operation id
	    lo word: function id
	    hi word: struct size for verification */
	unsigned int op_id;
};


/* ------------------------------------
   DP Driver - callback operation codes
*/

/** get the current Datapath Driver configuration state */
#define DSL_GFAST_DP_OP_CFG_STATE_GET		0x1
/** set the given Datapath Driver configuration state */
#define DSL_GFAST_DP_OP_CFG_STATE_SET		0x2
/** get the current line showtime configuration */
#define DSL_GFAST_DP_OP_SHOWTIME_CFG_GET	0x3
/** set the given line showtime configuration */
#define DSL_GFAST_DP_OP_SHOWTIME_CFG_SET	0x4
/** request the ACA Host IF activation counter */
#define DSL_GFAST_DP_OP_HIF_ACT_CNT_GET		0x5
/** request the ACA Host IF host descriptor (HD) counter */
#define DSL_GFAST_DP_OP_HIF_HD_CNT_GET		0x6
/** control (shutdown) the traffic on datapath side */
#define DSL_GFAST_DP_OP_TRAFFIC_CNTRL		0x7
/** trigger a TC mode switch of the DP driver configuration */
#define DSL_GFAST_DP_OP_TC_MODE_SWITCH		0x8
/** get the current Datapath Driver TC configuration state */
#define DSL_GFAST_DP_OP_TC_CFG_STATE_GET	0x9
/** set the given Datapath Driver TC configuration state */
#define DSL_GFAST_DP_OP_TC_CFG_STATE_SET	0xA
/** get the current Datapath Driver FCS configuration state */
#define DSL_GFAST_DP_OP_FCS_CFG_GET			0xB
/** set the given Datapath Driver FCS configuration state */
#define DSL_GFAST_DP_OP_FCS_CFG_SET			0xC

/* ------------------------------------
   DRR Add-on - callback operation codes
*/

/** get DRR configuration */
#define DSL_GFAST_DRR_OP_CFG_GET		0x0101
/** set DRR configuration - Init/Release/Re-Config */
#define DSL_GFAST_DRR_OP_CFG_SET		0x0102
/** get DRR control */
#define DSL_GFAST_DRR_OP_CTRL_GET		0x0103
/** set DRR control - Start/Stop/Pause/Rewoke */
#define DSL_GFAST_DRR_OP_CTRL_SET		0x0104
/** read Queue Fill Level */
#define DSL_GFAST_DRR_OP_QFL_READ		0x0105
/** write Queue Fill Level */
#define DSL_GFAST_DRR_OP_QFL_WRITE		0x0106

/*
   Tc modes for PMI-DP inter-communication mapping
*/

/** DP cfg state INIT - reset and init structures */
#define DSL_GFAST_PCIEP_CB_CFG_STATE_INIT	0
/** DP cfg state CONST - setup constant values */
#define DSL_GFAST_PCIEP_CB_CFG_STATE_CONST	1
/** DP cfg state DYNAMIC - setup dynamic values */
#define DSL_GFAST_PCIEP_CB_CFG_STATE_DYNAMIC	2
/** DP cfg state WRITE - write cfg to the HW */
#define DSL_GFAST_PCIEP_CB_CFG_STATE_WRITE	3
/** DP cfg state START - start the ACA HW (temporary state --> RUN) */
#define DSL_GFAST_PCIEP_CB_CFG_STATE_DEV_START	4
/** DP cfg state RUN - ACA HW in run state */
#define DSL_GFAST_PCIEP_CB_CFG_STATE_DEV_RUN	5
/** DP cfg state FAIL - error occured (not configurable) */
#define DSL_GFAST_PCIEP_CB_CFG_STATE_FAIL	6

/** TC mode none */
#define DSL_GFAST_PCIEP_CB_TC_MODE_NONE 	0
/** PTM TC layer */
#define DSL_GFAST_PCIEP_CB_TC_MODE_PTM		1
/** PTM-Bonding TC layer */
#define DSL_GFAST_PCIEP_CB_TC_MODE_PTM_BND	2
/** ATM TC layer */
#define DSL_GFAST_PCIEP_CB_TC_MODE_ATM		3

/** Disable FCS on GRX */
#define DSL_GFAST_PCIEP_CB_FCS_OFF			0
/** Enable FCS on GRX */
#define DSL_GFAST_PCIEP_CB_FCS_ON			1

/** PMAC Egress direction */
#define DSL_GFAST_PCIEP_CB_EGRESS			0
/** PMAC Ingress direction */
#define DSL_GFAST_PCIEP_CB_INGRESS			1

/** ACA Host IF activation counter */
struct dsl_gfast_dp_op_cfg_state_s
{
	/** operation id
	    lo word: function id
	    hi word: struct size for verification */
	unsigned int op_id;
	/** returns the current or contains the new config state */
	unsigned int cfg_state;
	/** returns the current or contains the new tc mode */
	unsigned int tc_mode;
};


/** ACA Host IF activation counter */
struct dsl_gfast_dp_op_showtime_cfg_s
{
	/** operation id
	    lo word: function id
	    hi word: struct size for verification */
	unsigned int op_id;
	/** selects the line */
	unsigned int line_num;
	/** returns the current or contains the new showtime config */
	unsigned int st_state;
};

/** ACA Host IF activation counter */
struct dsl_gfast_dp_op_hif_act_cnt_s
{
	/** operation id
	    lo word: function id (see DSL_GFAST_DP_OP_HIF_ACT_CNT_GET)
	    hi word: struct size for verification */
	unsigned int op_id;
	/** Counts total acticvations.
	    Its heart bit counter, it keeps incrementing; indicate ACA is active */
	unsigned int total_act_cnt;
	/** Counts total TxIn acticvations */
	unsigned int txin_act_cnt;
	/** Counts total TxOut acticvations */
	unsigned int txout_act_cnt;
	/** Counts total RxIn acticvations */
	unsigned int rxin_act_cnt;
	/** Counts total RxOut acticvations */
	unsigned int rxout_act_cnt;
};

/** ACA Host IF host descriptor (HD) counter */
struct dsl_gfast_dp_op_hif_hd_cnt_s
{
	/** operation id
	    lo word: function id (see DSL_GFAST_DP_OP_HIF_HD_CNT_GET)
	    hi word: struct size for verification */
	unsigned int op_id;
	/** Counts total TxIn HD's  */
	unsigned int txin_hd_cnt;
	/** Counts total TxOut HD's  */
	unsigned int txout_hd_cnt;
	/** Counts total RxIn HD's  */
	unsigned int rxin_hd_cnt;
	/** Counts total RxOut HD's  */
	unsigned int rxout_hd_cnt;
};

/** DP FCS mode configuration */
struct dsl_gfast_dp_op_fcs_cfg_s
{
	/** operation id
	    lo word: function id
	    hi word: struct size for verification */
	unsigned int op_id;
	/** FCS operation mode */
	unsigned int fcs_mode;
	/** TBD: desc */
	unsigned int dir;
};

/** Shutdown the TX traffic */
#define DSL_GFAST_DP_OP_TRAFFIC_CNTRL_TX_SDOWN		0x00000001
/** Shutdown the RX traffic */
#define DSL_GFAST_DP_OP_TRAFFIC_CNTRL_RX_SDOWN		0x00000002
/** Return the number of lost buffers */
#define DSL_GFAST_DP_OP_TRAFFIC_CNTRL_LOST_BUF		0x00000004
/** Stop the ACA FW */
#define DSL_GFAST_DP_OP_TRAFFIC_CNTRL_ACA_FW_STOP	0x00000010

/** collects all operation */
#define DSL_GFAST_DP_OP_TRAFFIC_CNTRL_MASK_ALL \
	(  DSL_GFAST_DP_OP_TRAFFIC_CNTRL_TX_SDOWN \
	 | DSL_GFAST_DP_OP_TRAFFIC_CNTRL_RX_SDOWN \
	 | DSL_GFAST_DP_OP_TRAFFIC_CNTRL_LOST_BUF \
	 | DSL_GFAST_DP_OP_TRAFFIC_CNTRL_ACA_FW_STOP)

/** collects all operation TX/RX traffic stop */
#define DSL_GFAST_DP_OP_TRAFFIC_CNTRL_MASK_TX_RX \
	(  DSL_GFAST_DP_OP_TRAFFIC_CNTRL_TX_SDOWN \
	 | DSL_GFAST_DP_OP_TRAFFIC_CNTRL_RX_SDOWN \
	 | DSL_GFAST_DP_OP_TRAFFIC_CNTRL_LOST_BUF)


/** Datapath traffic control (shutdown) */
struct dsl_gfast_dp_op_traffic_ctrl_s
{
	/** operation id
	    lo word: function id (see DSL_GFAST_DP_OP_HIF_HD_CNT_GET)
	    hi word: struct size for verification */
	unsigned int op_id;
	/** selects the shutdown operations
	   0x00000001 shutdown TX direction
	   0x00000002 shutdown RX direction
	   0x00000004 request lost buffers
	   0x00000010 stop ACA FW */
	unsigned int op_mask;
	/** timeout [ms] for waiting for outstanding buffers */
	unsigned int timeout_ms;
	/** returns the number of lost TX buffers */
	unsigned int tx_buffer_lost;
	/** returns the number of lost RX buffers */
	unsigned int rx_buffer_lost;
};



/* ---------------------------------------
   DRR Add-on - callback operation defines
*/

/** DRR Add-on: DSL_GFAST_DRR_OP_CFG_SET - init operation */
#define DSL_GFAST_DRR_OP_CFG_INIT	0x00000001
/** DRR Add-on: DSL_GFAST_DRR_OP_CFG_SET - release operation */
#define DSL_GFAST_DRR_OP_CFG_RELEASE	0x00000002
/** DRR Add-on: DSL_GFAST_DRR_OP_CFG_SET - reconfig operation */
#define DSL_GFAST_DRR_OP_CFG_RECONFIG	0x00000003

/** DRR Add-on: DSL_GFAST_DRR_OP_CTRL_SET - start */
#define DSL_GFAST_DRR_OP_CTRL_START	0x00000001
/** DRR Add-on: DSL_GFAST_DRR_OP_CTRL_SET - stop */
#define DSL_GFAST_DRR_OP_CTRL_STOP	0x00000002
/** DRR Add-on: DSL_GFAST_DRR_OP_CTRL_SET - pause */
#define DSL_GFAST_DRR_OP_CTRL_PAUSE	0x00000003
/** DRR Add-on: DSL_GFAST_DRR_OP_CTRL_SET - rewoke */
#define DSL_GFAST_DRR_OP_CTRL_REWOKE	0x00000004

/** DRR Add-on: max length of the queue interface names */
#define DSL_GFAST_DRR_IFNAME_LEN_MAX	32
/** DRR Add-on: max number of values to report */
#define DSL_GFAST_DRR_NRM_MAX		4

/** DRR Add-on - Configuration struct */
struct dsl_gfast_drr_op_cfg_s
{
	/** operation id
	    lo word: function id (see DSL_GFAST_DRR_OP_CFG_GET)
	    hi word: struct size for verification */
	unsigned int op_id;
	/** selects operation mode:
	    0x00000001 init
	    0x00000002 release
	    0x00000003 reconfig */
	unsigned int op_mask;
	/** DRR instance number */
	unsigned int id;
	/** queues' interface name */
	char ifname[DSL_GFAST_DRR_IFNAME_LEN_MAX];
	/** reporting refresh rate [us] */
	unsigned int period_us;
	/** reporting FW destination memory address */
	unsigned int dest_address;
};

/** DRR Add-on - Control struct */
struct dsl_gfast_drr_op_ctrl_s
{
	/** operation id
	    lo word: function id (see DSL_GFAST_DRR_OP_CTRL_GET)
	    hi word: struct size for verification */
	unsigned int op_id;
	/** selects operation mode:
	    0x00000001 start
	    0x00000002 stop
	    0x00000003 pause
	    0x00000004 rewoke */
	unsigned int op_mask;
	/** DRR instance number */
	unsigned int id;
};

/** DRR Add-on - Queue Fill Level struct */
struct dsl_gfast_drr_op_qfl_s
{
	/** operation id
	    lo word: function id (see DSL_GFAST_DRR_OP_QFL_WRITE)
	    hi word: struct size for verification */
	unsigned int op_id;
	/** DRR instance number */
	unsigned int id;
	/** number of queues to be reported - resource metric size */
	unsigned int report_queues_no;
	/** reporting values */
	unsigned int values[DSL_GFAST_DRR_NRM_MAX];
};

#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _VRX618_DSL_PCIE_CALLBACK_DATA_H */

