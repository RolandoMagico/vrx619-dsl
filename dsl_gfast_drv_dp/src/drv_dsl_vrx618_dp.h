#ifndef _DRV_DSL_VRX618_DP_H
#define _DRV_DSL_VRX618_DP_H
/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   VRX618 DP Emulation Driver - Driver to setup basic datapath (emulation)
*/

#ifdef __cplusplus
extern "C"
{
#endif

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/netdevice.h>
#include <linux/skbuff.h>

#include "drv_dsl_vrx618_dp_sys_info.h"

/* Datapath callback functions */
#include <net/datapath_api.h>

#include "drv_dsl_vrx618_dp_config.h"
#include "drv_dsl_vrx618_dp_osmap.h"
#include "drv_dsl_vrx618_dp_aca_fw_if.h"
#include "drv_dsl_vrx618_dp_if.h"
#include "drv_dsl_vrx618_dp_aca_fw.h"
#include "drv_dsl_vrx618_dp_atm.h"


#define DSL_DP_DEF_PCI_IF	0
#define DSL_DP_DEF_EP_ID	0
#define DSL_DP_DEF_DEV_NUM	0

#if defined(DSL_DP_DEBUG_LOG) && (DSL_DP_DEBUG_LOG == 1)
#	define DSL_DP_DBG_PRINT(print_message) \
		/*lint -e{717}*/ \
		do { printk print_message ; } while(0)
#else
#define DSL_DP_DBG_PRINT(print_message)
#endif


#define DSL_DP_ADDR_P_GET(U_DP_ADDR) (U_DP_ADDR).p_addr
#define DSL_DP_ADDR_L_GET(U_DP_ADDR) (U_DP_ADDR).l_addr
#define DSL_DP_ADDR_LOW_GET(U_DP_ADDR) (U_DP_ADDR).low32
#define DSL_DP_ADDR_P_SET(U_DP_ADDR, NEW_VIRT_ADDR_P) \
	/*lint -e{717}*/ \
	do {(U_DP_ADDR).p_addr = (NEW_VIRT_ADDR_P);} while (0)
#define DSL_DP_ADDR_LOW_SET(U_DP_ADDR, NEW_VIRT_ADDR_LOW) \
	/*lint -e{717}*/ \
	do {(U_DP_ADDR).low32 = (NEW_VIRT_ADDR_LOW);} while (0)

#define DSL_DP_DEV_NUM_CHECK_EXIT(DEV_NUM) \
	do {if ((unsigned int)(DEV_NUM) >= DRV_DSL_DP_MAX_DEVS) return -1;} while (0);
#define DSL_DP_DEV_NUM_CHECK(DEV_NUM) \
	(((unsigned int)(DEV_NUM) >= DRV_DSL_DP_MAX_DEVS) ? -1 : 0)
#define DSL_DP_GLB_DEV_CTX_GET(DEV_NUM)\
	((DSL_DP_DEV_NUM_CHECK((DEV_NUM)) == -1) ? NULL : &g_dsl_dp_plat_ctx[(DEV_NUM)])

#define DSL_DP_PCI_IF_NUM_CHECK_EXIT(PCI_IF_NUM) \
	do {if ((unsigned int)(PCI_IF_NUM) >= DRV_DSL_DP_MAX_PCI_IF) return -1;} while (0);
#define DSL_DP_PCI_IF_NUM_CHECK(PCI_IF_NUM) \
	(((unsigned int)(PCI_IF_NUM) >= DRV_DSL_DP_MAX_PCI_IF) ? -1 : (PCI_IF_NUM))
#define DSL_DP_GLB_PCIE_EP_IF_DATA_GET(PCI_IF_NUM)\
	((DSL_DP_PCI_IF_NUM_CHECK((PCI_IF_NUM)) == -1) ? NULL : &g_drv_dsl_dp_pcie_ep_if_data[(PCI_IF_NUM)])

/* PCIe interface data are valid */
#define DSL_DP_PCIE_IF_DATA_CNTRL__VALID	0x00000001
/* PCIe IF data: data are valid */
#define DSL_DP_PCIE_EP_IF_DATA_ISVALID(P_IF_DATA)\
	(((P_IF_DATA)->ctrl_flags & DSL_DP_PCIE_IF_DATA_CNTRL__VALID) ? 1 : 0)

#define DSL_DP_PCIE_VIRT_ADDR_U(P_IF_DATA) (P_IF_DATA)->u_virt_addr
#define DSL_DP_PCIE_VIRT_ADDR_P_GET(P_IF_DATA) (P_IF_DATA)->u_virt_addr.p_addr
#define DSL_DP_PCIE_VIRT_ADDR_L_GET(P_IF_DATA) (P_IF_DATA)->u_virt_addr.l_addr
#define DSL_DP_PCIE_VIRT_ADDR_LOW_GET(P_IF_DATA) (P_IF_DATA)->u_virt_addr.low32
#define DSL_DP_PCIE_VIRT_ADDR_P_SET(P_IF_DATA, NEW_VIRT_ADDR_P) \
	/*lint -e{717}*/ \
	do {(P_IF_DATA)->u_virt_addr.p_addr = (NEW_VIRT_ADDR_P);} while (0)
#define DSL_DP_PCIE_VIRT_ADDR_LOW_SET(P_IF_DATA, NEW_VIRT_ADDR_LOW) \
	/*lint -e{717}*/ \
	do {(P_IF_DATA)->u_virt_addr.low32 = (NEW_VIRT_ADDR_LOW);} while (0)

#define DSL_DP_PCIE_PHY_ADDR_U(P_IF_DATA) (P_IF_DATA)->u_phy_addr
#define DSL_DP_PCIE_PHY_ADDR_P_GET(P_IF_DATA) (P_IF_DATA)->u_phy_addr.p_addr
#define DSL_DP_PCIE_PHY_ADDR_L_GET(P_IF_DATA) (P_IF_DATA)->u_phy_addr.l_addr
#define DSL_DP_PCIE_PHY_ADDR_LOW_GET(P_IF_DATA) (P_IF_DATA)->u_phy_addr.low32
#define DSL_DP_PCIE_PHY_ADDR_P_SET(P_IF_DATA, NEW_PHY_ADDR_P) \
	/*lint -e{717}*/ \
	do {(P_IF_DATA)->u_phy_addr.p_addr = (NEW_PHY_ADDR_P);} while (0)
#define DSL_DP_PCIE_PHY_ADDR_LOW_SET(P_IF_DATA, NEW_PHY_ADDR_LOW) \
	/*lint -e{717}*/ \
	do {(P_IF_DATA)->u_phy_addr.low32 = (NEW_PHY_ADDR_LOW);} while (0)


/* PCIe IF data: get the PCIe memory size [byte] form the interface data */
#define DSL_DP_PCIE_MEM_SIZE_GET(P_IF_DATA) \
		(P_IF_DATA)->phy_mem_size__byte


#define DSL_DP_CTX_LOCK_GET(P_DP_PLAT_CTX) \
		down(&(P_DP_PLAT_CTX)->ctx_lock)
#define DSL_DP_CTX_LOCK_RELEASE(P_DP_PLAT_CTX) \
		up(&(P_DP_PLAT_CTX)->ctx_lock)


#define DSL_DP_EP_ID_CHECK_EXIT(EP_ID) \
	do {if ((unsigned int)(EP_ID) >= DSL_DP_MAX_EP) return -1;} while (0);
#define DSL_DP_EP_ID_CHECK(EP_ID) \
	(((unsigned int)(EP_ID) >= DSL_DP_MAX_EP) ? -1 : (EP_ID))


#define DSL_DP_LINE_NUM_CHECK_EXIT(LINE_NUM) \
	/*lint -e{717}*/ \
	do {if ((unsigned int)(LINE_NUM) >= DSL_DP_MAX_LINES) return -1;} while (0);
#define DSL_DP_LINE_NUM_CHECK(LINE_NUM) \
	(((LINE_NUM) >= DSL_DP_MAX_LINES) ? (int unsigned)-1 : (LINE_NUM))


#define DSL_DP_DEV_NUM_GET(P_DP_PLAT_CTX) \
		(P_DP_PLAT_CTX)->dev_num
#define DSL_DP_DEV_NUM_SET(P_DP_PLAT_CTX, DEV_NUM) \
	/*lint -e{717}*/ \
	do {(P_DP_PLAT_CTX)->dev_num = (DEV_NUM);} while (0)

#define DSL_DP_PCIE_IF_NUM_GET(P_DP_PLAT_CTX) \
		(P_DP_PLAT_CTX)->pcie_if_num
#define DSL_DP_PCIE_IF_NUM_SET(P_DP_PLAT_CTX, PCIE_IF_NUM) \
	/*lint -e{717}*/ \
	do {(P_DP_PLAT_CTX)->pcie_if_num = (PCIE_IF_NUM);} while (0)

#define DSL_DP_EP_ID_GET(P_DP_PLAT_CTX) \
		(P_DP_PLAT_CTX)->ep_id
#define DSL_DP_EP_ID_SET(P_DP_PLAT_CTX, EP_ID) \
	/*lint -e{717}*/ \
	do {(P_DP_PLAT_CTX)->ep_id = (EP_ID);} while (0)


#define DSL_DP_CFG_STATE_GET(P_DP_PLAT_CTX) \
		(P_DP_PLAT_CTX)->e_cfg_stat
#define DSL_DP_CFG_STATE_SET(P_DP_PLAT_CTX, NEW_STATE) \
	/*lint -e{717}*/ \
	do {(P_DP_PLAT_CTX)->e_cfg_stat = (NEW_STATE);} while (0)

#define DSL_DP_CFG_STATE_ISVALID(CFG_STATE) \
	((((CFG_STATE) < DSL_DP_CFG_STATE_FIRST) || ((CFG_STATE) > DSL_DP_CFG_STATE_LAST)) ? 0 : 1)


#define DSL_DP_CFG_STATE_TC_GET(P_DP_PLAT_CTX) \
		(P_DP_PLAT_CTX)->e_cfg_stat_tc
#define DSL_DP_CFG_STATE_TC_SET(P_DP_PLAT_CTX, NEW_STATE_TC) \
	/*lint -e{717}*/ \
	do {(P_DP_PLAT_CTX)->e_cfg_stat_tc = (NEW_STATE_TC);} while (0)


#define DSL_DP_DEV_TC_MODE_GET(P_DP_PLAT_CTX) \
		(P_DP_PLAT_CTX)->e_tc_mode
#define DSL_DP_DEV_TC_MODE_SET(P_DP_PLAT_CTX, NEW_MODE) \
	/*lint -e{717}*/ \
	do {(P_DP_PLAT_CTX)->e_tc_mode = (NEW_MODE);} while (0)

#define DSL_DP_DEV_TC_MODE_ISVALID(P_DP_PLAT_CTX) \
		(((P_DP_PLAT_CTX)->e_tc_mode != e_tc_mode_none) ? 1 : 0)

#define DSL_DP_TC_MODE_ISVALID(TC_MODE) \
	((((TC_MODE) < DSL_DP_TC_MODE_FIRST) || ((TC_MODE) > DSL_DP_TC_MODE_LAST)) ? 0 : 1)
#define DSL_DP_TC_MODE_VALIDATE(TC_MODE) \
	((((TC_MODE) < DSL_DP_TC_MODE_FIRST) || ((TC_MODE) > DSL_DP_TC_MODE_LAST)) ? \
		e_tc_mode_none : (TC_MODE))

#define DSL_DP_DEV_FCS_MODE_GET(P_DP_PLAT_CTX) \
		(P_DP_PLAT_CTX)->e_fcs_mode
#define DSL_DP_DEV_FCS_MODE_SET(P_DP_PLAT_CTX, NEW_MODE) \
	/*lint -e{717}*/ \
	do {(P_DP_PLAT_CTX)->e_fcs_mode = (NEW_MODE);} while (0)
#define DSL_DP_DEV_FCS_MODE_ISVALID(FCS_MODE) \
		((((FCS_MODE) < e_fcs_off) || ((FCS_MODE) > e_fcs_on)) ? 0 : 1)
#define DSL_DP_DEV_FCS_MODE_VALIDATE(FCS_MODE) \
		((((FCS_MODE) < e_fcs_off) || ((FCS_MODE) > e_fcs_on)) ? e_fcs_off : (FCS_MODE))

/* set mask bit */
#define DSL_DP_MASKED_SET(VAL, FLAGS)  (((VAL) & (FLAGS##_MASK)) << (FLAGS##_POS))

/* DMA packet size */
#define DSL_DP_DMA_PACKET_SZ 2048

/*
   PMAC configuration
*/
#define DSL_DP_PMAC_SIZE		8
/* DSL_DP_PMAC_SPPID */
#define DSL_DP_PMAC_SPPID_MASK		0xF
#define DSL_DP_PMAC_SPPID_POS		4
/* DSL_DP_PMAC_PMAP_EN */
#define DSL_DP_PMAC_PMAP_EN_MASK	0x1
#define DSL_DP_PMAC_PMAP_EN_POS		0x7
/* DSL_DP_PMAC_FCS_INS */
#define DSL_DP_PMAC_FCS_INS_MASK	0x1
#define DSL_DP_PMAC_FCS_INS_POS		0x7

/* Global Setup control
   0x00000001: skip HW write, for testing
   0x00000002: print HW write, log all register write operation
   0x00000010: print HW read, log all register read operation
   0x00000100: verify FW download
   0x10000000: trace misc
   0x20000000: trace netdev function calls
   0x40000000: trace function calls
   0x80000000: write to a simulation memory (no HW access)
*/

/* Setup control - skip register write operation (for testing) */
#define DSL_DP_SETUP_CNTRL_REG_WR_SKIP	0x00000001
/* Setup control - printout register wr information */
#define DSL_DP_SETUP_CNTRL_REG_WR_PRINT	0x00000002
/* Setup control - printout register rd information */
#define DSL_DP_SETUP_CNTRL_REG_RD_PRINT	0x00000010

/* Setup control - verify FW download */
#define DSL_DP_SETUP_CNTRL_FW_DL_VERIFY	0x00000100

/* Setup control - log net device transmit */
#define DSL_DP_SETUP_CNTRL_NETDEV_XMIT	0x00001000
/* Setup control - log net device receive */
#define DSL_DP_SETUP_CNTRL_NETDEV_RECV	0x00002000
/* Setup control - log net device receive + transmit */
#define DSL_DP_SETUP_CNTRL_NETDEV_RXTX \
	(DSL_DP_SETUP_CNTRL_NETDEV_XMIT | DSL_DP_SETUP_CNTRL_NETDEV_RECV)

/* Setup control - log net device buffer */
#define DSL_DP_SETUP_CNTRL_NETDEV_BUF		0x00004000
/* Setup control - log net device buffer data */
#define DSL_DP_SETUP_CNTRL_NETDEV_BUF_DATA	0x00008000

/* Setup control - log net device raw buffers */
#define DSL_DP_SETUP_CNTRL_NETDEV_RAW		0x00010000
/* Setup control - log net device corrupted buffers */
#define DSL_DP_SETUP_CNTRL_NETDEV_COR		0x00020000


/* Setup control - trace misc information */
#define DSL_DP_SETUP_CNTRL_TRACE_MISC           0x10000000
/* Setup control - trace net device function calls */
#define DSL_DP_SETUP_CNTRL_TRACE_NETDEV_FCT	0x20000000
/* Setup control - trace function calls */
#define DSL_DP_SETUP_CNTRL_TRACE_FCT		0x40000000
/* Setup control - simulation */
#define DSL_DP_SETUP_CNTRL_SIMULATON		0x80000000


#define DSL_DP_SETUP_CNTRL_REG_WR_ALL \
	(DSL_DP_SETUP_CNTRL_REG_WR_SKIP | DSL_DP_SETUP_CNTRL_REG_WR_PRINT)

#define DSL_DP_SETUP_CNTRL_ALL \
	(  DSL_DP_SETUP_CNTRL_REG_WR_SKIP \
	 | DSL_DP_SETUP_CNTRL_REG_WR_PRINT \
	 | DSL_DP_SETUP_CNTRL_REG_RD_PRINT \
	 | DSL_DP_SETUP_CNTRL_FW_DL_VERIFY \
	 | DSL_DP_SETUP_CNTRL_NETDEV_XMIT \
	 | DSL_DP_SETUP_CNTRL_NETDEV_RECV \
	 | DSL_DP_SETUP_CNTRL_NETDEV_BUF \
	 | DSL_DP_SETUP_CNTRL_NETDEV_BUF_DATA \
	 | DSL_DP_SETUP_CNTRL_NETDEV_RAW \
	 | DSL_DP_SETUP_CNTRL_NETDEV_COR \
	 | DSL_DP_SETUP_CNTRL_TRACE_MISC \
	 | DSL_DP_SETUP_CNTRL_TRACE_NETDEV_FCT \
	 | DSL_DP_SETUP_CNTRL_TRACE_FCT \
	 | DSL_DP_SETUP_CNTRL_SIMULATON)

/* Global Datapath driver config
   These settings are updated by the insmod arguments or directly via the
   sysfs while runtime.
*/
struct dsl_dp_global_cfg_s
{
	/* controls the setup */
	unsigned long setup_cntrl;
	/* used UMT period */
	unsigned long umt_period;
	/* selects the TX/RX IN/OUT processing */
	unsigned long aca_start_sel;
	/* location of the ACA FW interface structure */
	unsigned int aca_fw_if_loc;
	/* OSCCFG setup required for operation */
	unsigned int osccfg_op;
	/* Default TC mode (ATM, PTM, Bonding) */
	int def_tc_mode;
	/* Default FCS switch (OFF, ON) */
	int fcs_switch;
	/* TC mode ATM - mpoa type */
	int mpoa_type;
	/* TC mode ATM - mpoa pass through */
	int mpoa_pt;
	/* PVC VCC action bits for EoA with LLC */
	unsigned int vcc_action_eoa_llc;
	/* PVC VCC action bits for EoA with VCMUX */
	unsigned int vcc_action_eoa_vcmux;
	/* ACA FW: directory name */
	char aca_fw_dir_name[ACA_FW_FILE_NAME_LEN];
	/* ACA FW: file name */
	char aca_fw_file_name[ACA_FW_FILE_NAME_LEN];
};


#define DSL_DP_GLOBAL_CFG_SETUP_CNTRL		g_drv_dsl_dp_global_cfg.setup_cntrl
#define DSL_DP_GLOBAL_CFG_UMT_PERIOD 		g_drv_dsl_dp_global_cfg.umt_period
#define DSL_DP_GLOBAL_CFG_ACA_START_SEL		g_drv_dsl_dp_global_cfg.aca_start_sel
#define DSL_DP_GLOBAL_CFG_ACA_FW_IF_LOC		g_drv_dsl_dp_global_cfg.aca_fw_if_loc
#define DSL_DP_GLOBAL_CFG_OSCCFG_OP		g_drv_dsl_dp_global_cfg.osccfg_op
#define DSL_DP_GLOBAL_CFG_DEF_TC_MODE		g_drv_dsl_dp_global_cfg.def_tc_mode
#define DSL_DP_GLOBAL_CFG_FCS_SWITCH		g_drv_dsl_dp_global_cfg.fcs_switch
#define DSL_DP_GLOBAL_CFG_ACA_FW_DIR_NAME	g_drv_dsl_dp_global_cfg.aca_fw_dir_name
#define DSL_DP_GLOBAL_CFG_ACA_FW_FILE_NAME	g_drv_dsl_dp_global_cfg.aca_fw_file_name


#define DSL_DP_GLOBAL_CFG_ATM_MPOA_TYPE		g_drv_dsl_dp_global_cfg.mpoa_type
#define DSL_DP_GLOBAL_CFG_ATM_MPOA_PT		g_drv_dsl_dp_global_cfg.mpoa_pt
#define DSL_DP_GLOBAL_CFG_ATM_VCC_ACTION_EOA_LLC	g_drv_dsl_dp_global_cfg.vcc_action_eoa_llc
#define DSL_DP_GLOBAL_CFG_ATM_VCC_ACTION_EOA_VCMUX		g_drv_dsl_dp_global_cfg.vcc_action_eoa_vcmux

#define DSL_DP_SETUP_CNTRL_FLAG_ISSET(CNTRL_FLAG) \
	((DSL_DP_GLOBAL_CFG_SETUP_CNTRL & (CNTRL_FLAG)) ? 1 : 0)

#define DSL_DP_SETUP_CNTRL_RD_PRINT_ISSET \
	((DSL_DP_GLOBAL_CFG_SETUP_CNTRL & DSL_DP_SETUP_CNTRL_REG_RD_PRINT) ? 1 : 0)
#define DSL_DP_SETUP_CNTRL_WR_PRINT_ISSET \
	((DSL_DP_GLOBAL_CFG_SETUP_CNTRL & DSL_DP_SETUP_CNTRL_REG_WR_PRINT) ? 1 : 0)
#define DSL_DP_SETUP_CNTRL_WR_SKIP_ISSET \
	((DSL_DP_GLOBAL_CFG_SETUP_CNTRL & DSL_DP_SETUP_CNTRL_REG_WR_SKIP) ? 1 : 0)
#define DSL_DP_SETUP_CNTRL_FW_DL_VERIFY_ISSET \
	((DSL_DP_GLOBAL_CFG_SETUP_CNTRL & DSL_DP_SETUP_CNTRL_FW_DL_VERIFY) ? 1 : 0)

#define DSL_DP_SETUP_CNTRL_NETDEV_XMIT_ISSET \
	((DSL_DP_GLOBAL_CFG_SETUP_CNTRL & DSL_DP_SETUP_CNTRL_NETDEV_XMIT) ? 1 : 0)
#define DSL_DP_SETUP_CNTRL_NETDEV_RECV_ISSET \
	((DSL_DP_GLOBAL_CFG_SETUP_CNTRL & DSL_DP_SETUP_CNTRL_NETDEV_RECV) ? 1 : 0)
#define DSL_DP_SETUP_CNTRL_NETDEV_BUF_ISSET \
	((DSL_DP_GLOBAL_CFG_SETUP_CNTRL & DSL_DP_SETUP_CNTRL_NETDEV_BUF) ? 1 : 0)
#define DSL_DP_SETUP_CNTRL_NETDEV_BUF_DATA_ISSET \
	((DSL_DP_GLOBAL_CFG_SETUP_CNTRL & DSL_DP_SETUP_CNTRL_NETDEV_BUF_DATA) ? 1 : 0)

#define DSL_DP_SETUP_CNTRL_NETDEV_RAW_ISSET \
	((DSL_DP_GLOBAL_CFG_SETUP_CNTRL & DSL_DP_SETUP_CNTRL_NETDEV_RAW) ? 1 : 0)
#define DSL_DP_SETUP_CNTRL_NETDEV_COR_ISSET \
	((DSL_DP_GLOBAL_CFG_SETUP_CNTRL & DSL_DP_SETUP_CNTRL_NETDEV_COR) ? 1 : 0)

#define DSL_DP_SETUP_CNTRL_MISC_TRACE_ISSET \
	((DSL_DP_GLOBAL_CFG_SETUP_CNTRL & DSL_DP_SETUP_CNTRL_TRACE_MISC) ? 1 : 0)
#define DSL_DP_SETUP_CNTRL_NETDEV_FCT_TRACE_ISSET \
	((DSL_DP_GLOBAL_CFG_SETUP_CNTRL & DSL_DP_SETUP_CNTRL_TRACE_NETDEV_FCT) ? 1 : 0)
#define DSL_DP_SETUP_CNTRL_FCT_TRACE_ISSET \
	((DSL_DP_GLOBAL_CFG_SETUP_CNTRL & DSL_DP_SETUP_CNTRL_TRACE_FCT) ? 1 : 0)

#define DSL_DP_SETUP_CNTRL_SIMULATON_ISSET \
	((DSL_DP_GLOBAL_CFG_SETUP_CNTRL & DSL_DP_SETUP_CNTRL_SIMULATON) ? 1 : 0)

#if (DRV_DSL_DP_PLATFORM_DATA_VERSION_SUPPORTED & DRV_DSL_DP_PLATFORM_DATA_HAVE_V1)
/** Global used callback functions from the PCIe Endpoint driver
*/
struct dsl_dp_pcie_ep_callbacks_s
{
	/** global access - UMT msg address get */
	unsigned int (*f_aca_umt_msg_addr_get)(void);
	/** global access - OSCCFG register read modify write */
	int (*f_cb_reg_rd_mod_wr__osccfg)(int pcie_if_num,
		unsigned int lock_cntrl, unsigned int apr_idx,
		unsigned int wr_mask, unsigned int *p_regval);
};
#endif	/* #if (DRV_DSL_DP_PLATFORM_DATA_VERSION_SUPPORTED & DRV_DSL_DP_PLATFORM_DATA_HAVE_V1) */

#if (DRV_DSL_DP_PLATFORM_DATA_VERSION_SUPPORTED & DRV_DSL_DP_PLATFORM_DATA_HAVE_V2)

/** Register global callback functions within PCIe Endpoint Driver
   (platform data version 2)
*/
struct dsl_dp_pcie_register_cb_v1_s
{
	/** Callback to register the datapath related operation handler */
	int (*f_register_cb_dp_operation)(
		int (*p_f_dp_operation)(int, unsigned int, void *));

};


/** Global callback functions from the PCIe Endpoint Driver (platform data version 2)

   Shared resource access:
   For communication while startup and operation a communication between PMI and
   datapath driver is required.
   Therefore the PMI and datapath driver have to export functions to share the
   corresponding feature.
   The common part for sharing those functions is the PCIe endpoint driver.
   Therefore the other modules have to register their shared functions within the
   PCIe EP driver and the PCIe EP driver itself provides callback functions
   (wrapper) to call the registered shared functions.

   PMI driver shared functions:
   - basic device register via the Address Page Register (APR)
   - OSCCFG and MSI_INT_MASK register access

   Datapath Driver shared functions:
   - datapath driver configuration state set/get
   - line showtime configuration set/get.

*/
struct dsl_dp_pcie_ep_callbacks_v1_s
{
	/** PCIe EP: disable PCIe interface user */
	int (*f_cb_pcie_if_user_down)(
		int pcie_if_num, unsigned int lock_cntrl, unsigned int apr_idx);
	/** PCIe EP: enable PCIe interface user */
	int (*f_cb_pcie_if_user_up)(
		int pcie_if_num, unsigned int lock_cntrl, unsigned int apr_idx);

	/** PCIe EP: UMT msg address get */
	unsigned int (*f_cb_pcie_aca_umt_msg_addr_get)(void);

	/** PCIe EP: PMI - generic function handler */
	int (*f_cb_pcie_pmi_operation)(
		int pcie_if_num, int dev_num, unsigned int lock_cntrl, void *p_cb_op_data);
	/** PCIe EP: datapath - generic function handler */
	int (*f_cb_pcie_dp_operation)(
		int pcie_if_num, unsigned int lock_cntrl, void *p_cb_op_data);


};
#endif	/* #if (DRV_DSL_DP_PLATFORM_DATA_VERSION_SUPPORTED & DRV_DSL_DP_PLATFORM_DATA_HAVE_V2) */


/** Interface data from the PCIe Endpoint driver
*/
struct dsl_dp_pcie_ep_if_data_s
{
	/** control flags
	    - Bit[0]: Data are valid.
	    - Bit[1]: Data are set from outside (like simulation).
	    - Bit[2]: ioremap was not done by the PCIe EP).
	    - Bit[4]: bonding support.
	    - Bit[31]: simulation data */
	unsigned int ctrl_flags;
	/** current number of user */
	unsigned int use_cnt;

	/** Platform device data version */
	unsigned int vers_cntrl;
	/** PCIe vendor ID */
	unsigned int pci_vendor_id;
	/** PCIe device ID */
	unsigned int pci_device_id;

	/** Physical base address of the device */
	union dp_addr_u u_phy_addr;
	/** Size of the physical memory range */
	unsigned int phy_mem_size__byte;
	/** Virtual base address of the device */
	union dp_addr_u u_virt_addr;

#if (DRV_DSL_DP_PLATFORM_DATA_VERSION_SUPPORTED & DRV_DSL_DP_PLATFORM_DATA_HAVE_V1)
	/** PCIe endpoint global callback functions */
	struct dsl_dp_pcie_ep_callbacks_s pcie_cb_fct_v0;
#endif

#if (DRV_DSL_DP_PLATFORM_DATA_VERSION_SUPPORTED & DRV_DSL_DP_PLATFORM_DATA_HAVE_V2_V3)
	struct dsl_dp_pcie_ep_callbacks_v1_s pcie_cb_fct_v1;
	struct dsl_dp_pcie_register_cb_v1_s pcie_register_cb_v1;
#endif
};


/** DSL Datapath - TC mode
*/
enum dsl_dp_tc_mode_e
{
	/** TC mode not set */
	e_tc_mode_none = 0,
	/** TC mode PTM */
	e_tc_mode_ptm,
	/** TC mode PTM bonded */
	e_tc_mode_ptm_bnd,
	/** TC mode ATM */
	e_tc_mode_atm
};
#define DSL_DP_TC_MODE_FIRST		e_tc_mode_none
#define DSL_DP_TC_MODE_LAST		e_tc_mode_atm
#define DSL_DP_TC_MODE_STR \
	{"NONE", "PTM", "PTM_BND", "ATM"}


/** DSL Datapath - Packet types
*/
enum dsl_dp_pkt_type_e
{
	/** TC mode ATM - single packet */
	e_pkt_type_atm_single = 0,
	/** TC mode PTM - single packet */
	e_pkt_type_ptm_single,
	/** TC mode PTM - bonded */
	e_pkt_type_ptm_bonded,
	/** TC mode ATM - OAM packet */
	e_pkt_type_atm_oam
};
#define DSL_DP_PKT_TYPE_FIRST		e_pkt_type_atm_single
#define DSL_DP_PKT_TYPE_LAST    	e_pkt_type_atm_oam

/** DSL Datapath - configurtation states and startup control
*/
enum dsl_dp_cfg_state_e
{
	/** initial state */
	e_cfg_state_init = 0,
	/** load constant configuration */
	e_cfg_state_const,
	/** load dynamic configuration
	    - DAM/UMT setup
	    - ACA FW load and setup
	    - RX buffer setup
	    - Host Interface (HIF) param setup */
	e_cfg_state_dynamic,
	/** ACA FW and config write (download) */
	e_cfg_state_write,
	/** start ACA Device */
	e_cfg_state_dev_start,
	/** ACA Device running
	   (checked from the device: ACA FW in runstate) */
	e_cfg_state_dev_run,
	/** ACA Device failure */
	e_cfg_state_dev_fail
};
#define DSL_DP_CFG_STATE_FIRST		e_cfg_state_init
#define DSL_DP_CFG_STATE_LAST		e_cfg_state_dev_fail
/* Last state which can be configured by the SW. The next states are automatically
   set by the start-up procedure depending on the FW and device startup */
#define DSL_DP_CFG_STATE_LAST_ACT	e_cfg_state_dev_start
/* Device State Ready - FW is up and running, device ready */
#define DSL_DP_CFG_STATE_DEV_RDY	e_cfg_state_dev_run

#define DSL_DP_CFG_STATE_STR \
	{"INIT", "CONST", "DYNAMIC", "WRITE", "DEV_START", "DEV_RUN", "DEV_FAIL"}

/** DSL Datapath - FCS configuration modes */
enum dsl_dp_fcs_mode_e
{
	e_fcs_off = 0,
	e_fcs_on
};

/** DSL Datapath - data flow direction */
enum dsl_dp_cfg_dir_e
{
	e_cfg_egress = 0,
	e_cfg_ingress
};

/* forward decl. for the internal msg callback handling per line */
struct dp_drv_fw_msg_ctrl_s;

#define DSL_DP_MAX_NUM_LINES	2
/** Collects the information from the DSL/G.Fast line */
struct dsl_dp_line_info_s
{
	u32 line_state;
	struct dp_drv_fw_msg_ctrl_s *p_fw_msg_ctrl;
};

struct dsl_dp_plat_dma_s
{
	u32 chan; /* CHAN IID */
	u32 dma_chan; /* CONTROLLER/PORT/CHAN ID */
	u32 ds_dnum; /* DS descriptor number */
};

struct dsl_dp_plat_umt_s
{
	u32 id;
	u32 cbm_id;
	u32 period;
	union dp_addr_u u_dst_phy;
	union dp_addr_u u_dst_virt;
};

#define DSL_DP_OUTQ_PNUM		2

#define DSL_DP_PTM_PRIO_Q_NUM		8
#define DSL_DP_PTM_DESC_QID(QID)	(((QID) & 0xF) << 3)


struct dsl_dp_net_dev_s
{
	struct net_device *p_net_dev;
	struct rtnl_link_stats64 stats64;
	u32 prio_q_map[DSL_DP_PTM_PRIO_Q_NUM];
	u32 outq_map[DSL_DP_OUTQ_PNUM];

	/* statistics - statistic over the received prio */
	u32 prio_q_map_stat[DSL_DP_PTM_PRIO_Q_NUM];
	/* test prio - used for testing
	   if the def_prio is set, the calculated prio is replaced */
	int prio_test;

	/* spinlock_t ptm_lock; */
	/* struct completion comp; */

	dsl_dp_plat_ctx_t *p_plat_ctx;
};

struct dsl_dp_subif_s
{
	/** points to the private data for the net device setup */
	struct dsl_dp_net_dev_s *p_dp_net_dev;
	/** net device configuration status - registered and activ */
	int net_dev_cfg_state;

	/** */
	int subif_num;
	/* default mac address ? */
};

struct dsl_dp_rx_buf_list_s
{
	unsigned int buf_num;
	/* list of pointers to buf_num buffer-blocks in p_rx_buffer */
	unsigned int *p_buffer_list;
	/* MemBlock of buf_num Rx Buffers */
	void *p_rx_buffer;
};

struct dsl_dp_aca_dma_s
{
	unsigned int struct_size;

	u32 max_gpio;
	u32 adma_chans;

#if 0
struct dc_aca {
	bool initialized;
	spinlock_t	clk_lock;
	spinlock_t	rcu_lock;
	struct mutex	pin_lock;
	struct aca_fw_info fw_info;
	struct aca_hif_params *hif_params;
	u32 max_gpio;
	u32 adma_chans;
};
#endif
};


/** Host Interface - SOC setup (constant values)
*/
struct dsl_dp_hif_soc_setup_const_s
{
	/** RX/TX IN/OUT host descriptor size (fixed) */
	u32 byte_swap;
	/** RX/TX IN/OUT host descriptor number (fixed) */
	u32 host_desc_num;
	/** RX/TX IN/OUT packet descr size in DW */
	u32 pd_size_in_dw;
};

/** Host Interface - SOC setup (dynamic values, from the DMA setup)
   (for RX/TX IN/OUT)
*/
struct dsl_dp_hif_soc_setup_dyn_s
{
	/** RX/TX IN/OUT descriptor base */
	u32 desc_base;
	/** RX/TX IN/OUT number of descriptor */
	u32 desc_num;
	/** RX/TX IN/OUT host descr size in DW */
	u32 hd_size_in_dw;
};

/** Host Interface - SOC setup */
struct dsl_dp_hif_soc_setup_s
{
	/** Host Interface - SOC setup (constant values) */
	struct dsl_dp_hif_soc_setup_const_s setup_const;
	/** Host Interface - SOC setup (dynamic values) */
	struct dsl_dp_hif_soc_setup_dyn_s setup_dyn;
};

/** Host Interface - SOC config
  collects the settings for the ACA setup comming form the platform.
*/
struct dsl_dp_hif_soc_cfg_s
{
	/** number of DS descriptors (DMA setup, fix) */
	u32 num_ds_desc;

	/** Host Interface - TX_IN SOC setup */
	struct dsl_dp_hif_soc_setup_s txin;
	/** Host Interface - TX_OUT SOC setup */
	struct dsl_dp_hif_soc_setup_s txout;
	/** Host Interface - RX_IN SOC setup */
	struct dsl_dp_hif_soc_setup_s rxin;
	/** Host Interface - RX_OUT SOC setup */
	struct dsl_dp_hif_soc_setup_s rxout;
};

/** Platform specific configuration.
*/
struct dsl_dp_global_plat_cfg_s
{
	/** controls the startup (from global config) */
	unsigned long setup_cntrl;
	/** used UMT period (from global config) */
	unsigned long umt_period;
	/** selects the TX/RX IN/OUT processing (from global config) */
	unsigned long aca_start_sel;
};

/** keep dynamic data from the DP library */
struct dsl_dp_dyn_data_s
{
#	if (DSL_DP_IFACE_UGW_VERS == 8)
	/* instance number - 0 on our system */
	int dp_inst;
#if 0
	/* currently not used - the DP library interface accepts a NULL ptr for a default setup */
	/* dynamic data - dp_port_alloc_ext (new API function, UGW 8.x) */
	struct dp_port_data dyn__dp_port_data;
	/* dynamic data - dp_register_dev_ext (new API function, UGW 8.x) */
	struct dp_dev_data dyn__dp_dev_data;
	/* dynamic data - dp_register_subif_ext (new API function, UGW 8.x) */
	struct dp_subif_data dyn__dp_subif_data;
#endif
#	endif
};

struct dsl_dp_plat_ctx_s
{
	/* dev num */
	unsigned int dev_num;
	/* selects the PCIe interface */
	unsigned int pcie_if_num;
	/* used endpoint ID - fix */
	unsigned int ep_id;

	/* protect the context
	   - sema_init(&lockId->object, 1);
	   - down(&lockId->object);
	   - up(&lockId->object);
	*/
	struct semaphore ctx_lock;
	/* spinlock_t cfg_lock; */

	/* current TC mode */
	enum dsl_dp_tc_mode_e e_tc_mode;
	/* current FCS mode */
	enum dsl_dp_fcs_mode_e e_fcs_mode;

	/* keeps the current config state */
	enum dsl_dp_cfg_state_e e_cfg_stat;
	/* keeps the last reached successful config state
           (last successful state before error */
	enum dsl_dp_cfg_state_e e_cfg_stat_last;

	/* keeps the current config state of the TC Mode setup */
	enum dsl_dp_cfg_state_e e_cfg_stat_tc;


	/* Collects the information from the DSL/G.Fast line */
	struct dsl_dp_line_info_s line_info[DSL_DP_MAX_LINES];

	/* platform and global config */
	struct dsl_dp_global_plat_cfg_s glb_plat_cfg;
	/* HIF SOC configuration */
	struct dsl_dp_hif_soc_cfg_s hif_soc_cfg[DSL_DP_MAX_EP];
	/* ACA FW info - parsed in information */
	struct dsl_dp_aca_fw_info_s aca_fw_info[DSL_DP_MAX_EP];
	/* RX buffers */
	struct dsl_dp_rx_buf_list_s rx_buf_list[DSL_DP_MAX_EP];

#if (DRV_DSL_DP_SUPPORT_ATM == 1)
	/* contains the ATM context data */
	struct dsl_dp_atm_ctx_s atm_ctx;
#endif

	struct module *owner;
	struct module dsl_dp_mod;

	/* dynamic data from the DP library */
	struct dsl_dp_dyn_data_s dp_dyn_data;

	/* --------------------------------------
	   Setup of the platform configuration */

	/* setup PMAC */
	struct dp_pmac_cfg pmac_cfg;

	/* used sub-interface */
	struct dsl_dp_subif_s sub_if;
	/* used port ID */
	unsigned int port_id;
	/* cbm ID */
	unsigned int cbm_pid;

	/* UMT message address offset */
	unsigned int umt_msg_addr_off;
	/* UMT context */
	struct dsl_dp_plat_umt_s umt_ctx[DSL_DP_MAX_EP];
	/* DMA context */
	struct dsl_dp_plat_dma_s dma_ctx[DSL_DP_MAX_EP];
	/* ACA DMA config */
	struct dsl_dp_aca_dma_s aca_dma;

	/* Datapath Library - callbacks */
	dp_cb_t	f_dp_cb;

	/* -------------------------------------
	   ACA Host Interface Parameter (HIF) */
	struct dsl_dp_aca_hif_s aca_hif;
};


extern const char g_drv_dsl_dp_whatversion[];
extern struct dsl_dp_pcie_ep_if_data_s g_drv_dsl_dp_pcie_ep_if_data[DRV_DSL_DP_MAX_PCI_IF];
extern struct dsl_dp_plat_ctx_s g_dsl_dp_plat_ctx[DRV_DSL_DP_MAX_DEVS];
extern struct dsl_dp_global_cfg_s g_drv_dsl_dp_global_cfg;


/* global PMAC config (can be used for startup) */
extern int g_dp_pmac_cfg_eg;
extern int g_dp_pmac_cfg_ig;
extern struct dp_pmac_cfg g_dp_glb_pmac_cfg;

static inline u32 dsl_dp_rd32_dbg(
	unsigned int reg_off, void *p_virt_addr)
{
	u32 regval;
	union dp_addr_u addr_u;

	addr_u.p_addr = p_virt_addr;
	addr_u.low32 += reg_off;
	regval = readl(addr_u.p_addr);
	if (DSL_DP_SETUP_CNTRL_RD_PRINT_ISSET)
		{pr_info("\tRD32[0x%pX + 0x%06X] = 0x%08X\n", p_virt_addr, reg_off, regval);}

	return regval;
}


static inline u32 dsl_dp_rd32(
	unsigned int reg_off, void *p_virt_addr)
{
	u32 regval;
	union dp_addr_u addr_u;

	addr_u.p_addr = p_virt_addr;
	addr_u.low32 += reg_off;
	regval = readl(addr_u.p_addr);

	return regval;
}

static inline void dsl_dp_wr32_dbg(
	unsigned int reg_off, unsigned int val, void *p_virt_addr)
{
	union dp_addr_u addr_u;

	addr_u.p_addr = p_virt_addr;
	addr_u.low32 += reg_off;

	if (DSL_DP_SETUP_CNTRL_WR_PRINT_ISSET)
		{pr_info("\tWR32[0x%pX + 0x%06X] = 0x%08X\n", p_virt_addr, reg_off, val);}

	if (!DSL_DP_SETUP_CNTRL_WR_SKIP_ISSET)
		{writel(val, addr_u.p_addr);}

	return;
}

#define DSL_DP_WR32(REG_OFF, VALUE, P_VIRT_BASE_ADDR) \
	dsl_dp_wr32_dbg((unsigned int)(REG_OFF), (unsigned int)(VALUE), (P_VIRT_BASE_ADDR))

#define DSL_DP_RD32(REG_OFF, P_VIRT_BASE_ADDR) \
	dsl_dp_rd32_dbg((unsigned int)(REG_OFF), (P_VIRT_BASE_ADDR))

/* read-modify-write, read, clear the mask, set the value, write back */
#define DSL_DP_RD_MOD_WR(REG_OFF, VALUE, MASK, P_VIRT_BASE_ADDR) \
	DSL_DP_WR32((REG_OFF), \
		(((DSL_DP_RD32((REG_OFF), (P_VIRT_BASE_ADDR))) & ~(MASK)) | ((VALUE) & (MASK))), \
		(P_VIRT_BASE_ADDR))

/* read and clear the given mask and write the value */
#define DSL_DP_CLR_MASK_WR(REG_OFF, VALUE, MASK, P_VIRT_BASE_ADDR) \
	DSL_DP_WR32((REG_OFF), \
		(((DSL_DP_RD32((REG_OFF), (P_VIRT_BASE_ADDR))) & ~(MASK)) | (VALUE)), \
		(P_VIRT_BASE_ADDR))


/* read a register value (no log) */
#define DSL_DP_RD32_NLOG(REG_OFF, P_VIRT_BASE_ADDR) \
	dsl_dp_rd32((REG_OFF), (P_VIRT_BASE_ADDR))



#if (DSL_DP_SUPPORT_FCT_TRACE == 1)
#	define DSL_DP_FCT_TRACE \
		/*lint -e{717}*/ \
		do {if (DSL_DP_SETUP_CNTRL_FCT_TRACE_ISSET) {printk("==> DSL_DP: %s() - enter\n", __func__);}} while (0)
#	define DSL_DP_FCT_TRACE_NETDEV(CNTRL_FLAG) \
		/*lint -e{717}*/ \
		do {if ((DSL_DP_SETUP_CNTRL_NETDEV_FCT_TRACE_ISSET) && \
			(DSL_DP_SETUP_CNTRL_FLAG_ISSET((CNTRL_FLAG)))) \
			{printk("==> DSL_DP: %s() - enter\n", __func__);}} while (0)
#else
#	define DSL_DP_FCT_TRACE
#	define DSL_DP_FCT_TRACE_NETDEV(CNTRL_FLAG)
#endif

#if (DSL_DP_DEBUG_LOG == 1)
#	define DSL_DP_TRACE_MISC(print_message) \
		/*lint -e{717}*/ \
		do {if (DSL_DP_SETUP_CNTRL_MISC_TRACE_ISSET) \
			{printk print_message;}} while (0)
#else
#	define DSL_DP_TRACE_MISC(print_message)
#endif

extern void drv_dsl_dplib_net_dev_skb_trace(
	struct sk_buff *p_skb,
	const char *p_descr);

/* DSL Datapath driver - basic driver init */
extern int drv_dsl_dp_init__basic(void);

/* DSL Datapath driver - basic driver release */
extern void drv_dsl_dp_exit__basic(void);

/* DSL Datapath driver - setup device config */
extern int drv_dsl_dp_init__dev_cfg(
	unsigned int dev_num,
	unsigned int pcie_if_num,
	unsigned int ep_id,
	unsigned int fcs_mode);

/* DSL Datapath driver - device startup */
extern int drv_dsl_dp_cfg_startup(
	unsigned int dev_num,
	unsigned int pcie_if_num,
	enum dsl_dp_cfg_state_e e_cfg_state,
	enum dsl_dp_tc_mode_e e_tc_mode);

/* DSL Datapath driver - device shutdown */
extern int drv_dsl_dp_cfg_shutdown(
	unsigned int dev_num,
	unsigned int pcie_if_num,
	enum dsl_dp_cfg_state_e e_cfg_state);

/* DSL Datapath driver - shutdown all device */
extern int drv_dsl_dp_cfg_shutdown_all_devs(void);

/* DSL Datapath driver - startup TC config to given TC cfg state */
extern int drv_dsl_dp_cfg_tc_up(
	unsigned int dev_num,
	unsigned int pcie_if_num,
	enum dsl_dp_cfg_state_e e_cfg_state_tc,
	enum dsl_dp_tc_mode_e e_tc_mode);

/* DSL Datapath driver - shut down TC config to given TC cfg state */
extern int drv_dsl_dp_cfg_tc_down(
	unsigned int dev_num,
	unsigned int pcie_if_num,
	enum dsl_dp_cfg_state_e e_cfg_state_tc);

/* DSL Datapath driver - trigger a TC mode switch
   - shut down TC config to down-state
   - switch TC mode
   - startup TC state again (to current main config state)
*/
extern int drv_dsl_dp_cfg_tc_switch(
	unsigned int dev_num,
	unsigned int pcie_if_num,
	enum dsl_dp_tc_mode_e e_tc_mode);

/* DSL Datapath driver - returns the FW magic number to indicate the run-state
    Expect: ACA_HIF_INIT_MAGIC */
extern int drv_dsl_dp_device_magic_get(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	unsigned int *p_magic);

/* DSL Datapath driver - return Host Descriptor counter (TX/RX IN/OUT)
   (control_pmi -X 0x5C0E8 -c 4)
*/
extern int drv_dsl_dp_device_hd_cnt_get(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int n_cnt,
	unsigned int *p_cnt);

/* DSL Datapath driver - return Activation counter
   (control_pmi -X 0x5C0D4 -c 5)
*/
extern int drv_dsl_dp_device_act_cnt_get(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int n_cnt,
	unsigned int *p_cnt);

/* DSL Datapath driver - shutdown the data traffic
*/
extern int drv_dsl_dp_device_traffic_ctrl(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int op_mask,
	const unsigned int tout_ms,
	const unsigned int n_lost_cnt,
	unsigned int *p_lost_cnt);

/** DSL Datapath driver - starts the ACA device
*/
extern int drv_dsl_dp_aca_device_start(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int task_mask);

/** DSL Datapath driver - stops the ACA device
*/
extern int drv_dsl_dp_aca_device_stop(
	dsl_dp_plat_ctx_t *p_plat_ctx);

/** DSL Datapath driver - returns the start/stop status of the ACA device
*/
extern int drv_dsl_dp_aca_device_start_stop_stat_get(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	unsigned int *p_task_mask);

#define DSL_DP_LINE_CFG_SHOWTIME_EXIT	0
#define DSL_DP_LINE_CFG_SHOWTIME_ENTER	1
/** DSL Datapath driver - showtime enter/exit */
extern int drv_dsl_dp_line_cfg_showtime_set(
	unsigned int dev_num,
	const unsigned int line_num,
	const unsigned int b_showtime);

extern int drv_dsl_dp_line_cfg_showtime_get(
	unsigned int dev_num,
	const unsigned int n_lines,
	unsigned int *p_b_showtime);


extern int drv_dsl_dp_net_dev_prio_get(
	unsigned int dev_num,
	const unsigned int n_queues,
	unsigned int *p_queue_map);

extern int drv_dsl_dp_net_dev_prio_set(
	unsigned int dev_num,
	const unsigned int n_queues,
	const unsigned int *p_queue_map);

extern int drv_dsl_dp_net_dev_prio_test_get(
	unsigned int dev_num);

extern int drv_dsl_dp_net_dev_prio_test_set(
	unsigned int dev_num,
	const int prio_test);

extern int drv_dsl_dp_net_dev_prio_stat_get(
	unsigned int dev_num,
	const unsigned int n_queues,
	unsigned int *p_prio_q_map_stat);

extern int drv_dsl_dp_pmac_cfg_set(
	unsigned int dev_num,
	const int b_egress,
	const int flag,
	const unsigned int crtl,
	const unsigned int *p_val);

extern int drv_dsl_dp_dplib_send(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct net_device *p_net_dev,
	struct sk_buff *p_skb,
	int qid,
	enum dsl_dp_pkt_type_e e_pkt_type);

/** Datapath callback function - datapath driver config state set/get
\param
   pcie_if_num  selects the used PCIe interface
\param
   lock_cntrl  controls the synchronisation and protection of the access.
\param
   b_set  selects the config state set or get command
\param
   p_cfg_state  returns the current or contains the new config state
\param
   p_tc_mode returns the configured TC mode

\return
   0: success
   =!0: error
*/
extern int drv_dsl_dp_shared_cfg_state(
	int pcie_if_num,
	unsigned int lock_cntrl,
	int b_set,
	enum dsl_dp_cfg_state_e *p_cfg_state,
	enum dsl_dp_tc_mode_e *p_tc_mode);

/** Datapath callback function - line showtime configuration get/set

\param
   pcie_if_num  selects the used PCIe interface
\param
   line_num  selects the line
\param
   lock_cntrl  controls the synchronisation and protection of the operation.
\param
   b_set  selects the config set or get command
\param
   p_showtime  returns the current or contains the new showtime config

\return
   0: success
   =!0: error
*/
extern int drv_dsl_dp_shared_line_showtime_cfg(
	int pcie_if_num, int line_num,
	unsigned int lock_cntrl, int b_set, unsigned int *p_showtime);


/** Host Descriptor counter mapping - number of HD counter */
#define DSL_DP_ACA_NUM_HD_CNT	4
/** Host Descriptor counter mapping - TXIN */
#define DSL_DP_ACA_HD_TXIN_CNT_IDX	0
/** Host Descriptor counter mapping - TXOUT */
#define DSL_DP_ACA_HD_TXOUT_CNT_IDX	1
/** Host Descriptor counter mapping - RXIN */
#define DSL_DP_ACA_HD_RXIN_CNT_IDX	2
/** Host Descriptor counter mapping - RXOUT */
#define DSL_DP_ACA_HD_RXOUT_CNT_IDX	3

/** Datapath callback function - returns the host descriptor TX/RX counter form the ACA FW

\param
   pcie_if_num  selects the used PCIe interface
\param
   n_cnt  number of counter
\param
   p_cnt  returns the counter (array)

\return
   0: success
   =!0: error
*/
extern int drv_dsl_dp_shared_hd_cnt_get(
	int pcie_if_num,
	const unsigned int n_cnt, unsigned int *p_cnt);


/** activation counter mapping - number of counter */
#define DSL_DP_ACA_NUM_ACT_CNT	5
/** activation counter mapping - total */
#define DSL_DP_ACA_ACT_TOTAL_CNT_IDX	0
/** activation counter mapping - TXIN */
#define DSL_DP_ACA_ACT_TXIN_CNT_IDX	1
/** activation counter mapping - TXOUT */
#define DSL_DP_ACA_ACT_TXOUT_CNT_IDX	2
/** activation counter mapping - RXIN */
#define DSL_DP_ACA_ACT_RXIN_CNT_IDX	3
/** activation counter mapping - RXOUT */
#define DSL_DP_ACA_ACT_RXOUT_CNT_IDX	4

/** Datapath callback function - returns the activation counter form the ACA FW

\param
   pcie_if_num  selects the used PCIe interface
\param
   n_cnt  number of counter
\param
   p_cnt  returns the counter (array)

\return
   0: success
   =!0: error
*/
int drv_dsl_dp_shared_act_cnt_get(
	int pcie_if_num,
	const unsigned int n_cnt, unsigned int *p_cnt);


/** Traffic shutdown - number of lost counter */
#define DSL_DP_ACA_NUM_LOST_CNT	2
/** Traffic shutdown - TX descriptor lost counter */
#define DSL_DP_ACA_LOST_TX_CNT_IDX	0
/** Traffic shutdown - RX descriptor lost counter */
#define DSL_DP_ACA_LOST_RX_CNT_IDX	1

/** Datapath callback function - shutdown traffic
   - stop TX traffic, collect descriptors
   - stop RX traffic, collect descriptors

\param
   pcie_if_num  selects the used PCIe interface
\param
   op_mask  number of counter
\param
   tout_ms  number of counter
\param
   n_cnt  number of counter
\param
   p_cnt  returns the counter (array)

\return
   0: success
   =!0: error
*/
extern int drv_dsl_dp_shared_traffic_cntrl(
	int pcie_if_num,
	const unsigned int op_mask,
	const unsigned int tout_ms,
	const unsigned int n_lost_cnt, unsigned int *p_lost_cnt);


/** Datapath callback function - datapath driver TC config state set/get
\param
   pcie_if_num  selects the used PCIe interface
\param
   lock_cntrl  controls the synchronisation and protection of the access.
\param
   b_set  selects the config state set or get command
\param
   p_tc_cfg_state  returns the current or contains the new TC config state
\param
   p_tc_mode returns the configured TC mode

\return
   0: success
   =!0: error
*/
extern int drv_dsl_dp_shared_tc_cfg_state(
	int pcie_if_num,
	unsigned int lock_cntrl,
	int b_set,
	enum dsl_dp_cfg_state_e *p_tc_cfg_state,
	enum dsl_dp_tc_mode_e *p_tc_mode);

/** Datapath callback function - datapath driver TC mode switch

\param
   pcie_if_num  selects the used PCIe interface
\param
   lock_cntrl  controls the synchronisation and protection of the access.
\param
   p_tc_cfg_state  returns the the new TC config state
\param
   p_tc_mode returns the configured TC mode

\return
   0: success
   =!0: error
*/
extern int drv_dsl_dp_shared_tc_mode_switch(
	int pcie_if_num,
	unsigned int lock_cntrl,
	enum dsl_dp_cfg_state_e *p_tc_cfg_state,
	enum dsl_dp_tc_mode_e *p_tc_mode);

/** Datapath callback function - datapath driver FCS config set

\param
   pcie_if_num  selects the used PCIe interface
\param
   lock_cntrl  controls the synchronisation and protection of the access.
\param
   p_dir  	not impelemented(egress/ingress)
\param
   p_fcs_mode contain new fcs config

\return
   0: success
   =!0: error
*/
extern int drv_dsl_dp_shared_fcs_set(
	int pcie_if_num,
	int lock_cntrl,
	enum dsl_dp_cfg_dir_e *p_dir,
	enum dsl_dp_fcs_mode_e *p_fcs_mode);

/** Datapach callback function - net_device get

\param
   dev_num   Device number.

\return
   0: success
   =!0: error
*/
extern struct net_device* drv_dsl_dp_drr_netdevice_get(
	unsigned int dev_num);


/** PMI callback function - PMI instance open

\param
   line_num   Line number (PMI device num).

\return
   0: success
   =!0: error
*/
extern int drv_dsl_pmi_op_inst_open(
	int line_num);

/** PMI callback function - PMI instance close

\param
   line_num   Line number (PMI device num).

\return
   0: success
   =!0: error
*/
extern int drv_dsl_pmi_op_inst_close(
	int line_num);

/** PMI callback function - PMI message send

\param
   p_plat_ctx  points to the DP driver context
\param
   line_num   Line number (PMI device num).
\param
   msg_id  selects predefined messages (currently fixed to 0x1000)
\param
   wq_exec  selects direct or background execution
   0: direct msg send
   1: forward the operation to a work queue

\return
   0: success
   =!0: error
*/
extern int drv_dsl_pmi_op_dev_msg_send(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	int line_num,
	unsigned int msg_op,
	int wq_exec);




#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_DSL_VRX618_DP_H */


