#ifndef _DRV_DSL_PMI_API_H
#define _DRV_DSL_PMI_API_H
/****************************************************************************

         Copyright (c) 2020 - 2022, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation
         Copyright (c) 2011 - 2016 Lantiq Beteiligungs-GmbH & Co. KG

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Phy Management Interface (PMI) Driver - Internal functional API of the driver.
*/

#ifdef __cplusplus
   extern "C" {
#endif

/* ==========================================================================
   includes
   ========================================================================== */

#include "drv_dsl_pmi_config.h"

#include "ifx_types.h"
#include "drv_dsl_pmi_osmap.h"
#include "drv_dsl_pmi_interface.h"
#include "drv_dsl_pmi_statistics.h"
#include "drv_dsl_pmi_reg_defines.h"
#include "dsl_pmi_msg_defines.h"

#include "drv_dsl_pmi_dbg_streams.h"
#include "drv_dsl_pmi_evt_ins.h"
#include "drv_dsl_pmi_tfw.h"

#if (DSL_PMI_SUPPORT_FW_DBG_BUF == 1)
#	include "drv_dsl_pmi_fw_dbg_buf.h"
#endif

#include "drv_dsl_pmi_fw_flash.h"

#if (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1)
#	if (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1)
		/* Forward declaration FTDI interface data */
#		if (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BIT_ACC)
			struct ftdi_if_s;
#		elif (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BYTE_ACC)
			struct dsl_spi_access_s;
#		endif
#	elif (DSL_PMI_SUPPORT_SPI_ACCESS_DIRECT == 1)
#		include "drv_dsl_pmi_linux_spi.h"
#	else
#		error "missing access type config"
#	endif
#endif


/* ==========================================================================
   Address masks and defines
   ========================================================================== */

/* PCIe Host address (external)

   To address an internal resource the corresponding APR register has to be set
   and the PCIe Host address must have the following form:

    3               2 2   2         1
   |1| | | | | | | |3|2| |0| | | | |5| | | | | | |8|7| | | | | | |0|
   +---------------+---------------+---------------+---------------+
   |  Base Addr Reg  | SEL |        Adress Offset                  |
   +---------------+---------------+---------------+---------------+
   Bit[31:23]: Base Address BAR[9:1] (PCIe access)
   Bit[22:20]: Selcets the Address Page Register[3:7]
   Bit[19: 0]: Offset
*/

/* PCIe address - BAR field */
#define PMI_VRX_ADDR32_BAR_MASK		0xFF800000
/* PCIe address - APR selection field */
#define PMI_VRX_ADDR32_APR_SEL_MASK	0x00700000
/* PCIe address - Offset field */
#define PMI_VRX_ADDR32_OFF_MASK		0x000FFFFF
/* get the APR Selection from the given PCIe address */
#define PMI_PCIE_ADDR_APR_SEL_GET(PCIE_ADDR, BASE_ADDR) \
		((((PCIE_ADDR) - (BASE_ADDR)) & PMI_VRX_ADDR32_APR_SEL_MASK) >> 20)

/* calculate a VRX address with the 24bit device address (without APR) */
static inline IFX_void_t *pmi_vrx_addr_calc(
	union pmi_addr_u vrx_addr,
	IFX_uint32_t dev_addr24)
{
	union pmi_addr_u tmp_addr;

	tmp_addr.l_addr = vrx_addr.l_addr +
		(dev_addr24 & (PMI_VRX_ADDR32_APR_SEL_MASK | PMI_VRX_ADDR32_OFF_MASK));

	return tmp_addr.p_addr;
}

/* calculate a VRX address with the 24bit device address (with APR) */
static inline IFX_void_t *pmi_vrx_apr_addr_calc(
	union pmi_addr_u vrx_addr,
	IFX_uint32_t apr_idx,
	IFX_uint32_t dev_addr24)
{
	union pmi_addr_u tmp_addr;

	tmp_addr.l_addr = vrx_addr.l_addr +
		(((apr_idx << 20) & PMI_VRX_ADDR32_APR_SEL_MASK) |
		 (dev_addr24 & PMI_VRX_ADDR32_OFF_MASK));

	return tmp_addr.p_addr;
}

/* PCIe Internal address (base address + addr page)

   The external PCIe address is traslatete to the internal PCIe 32 Bit address
   and will have the following form:

    3           2 2       2           1
   |1| | | | | |5|4| | | |0| | | | | |5| | | | | |8|7| | | | | | |0|
   +---------------+---------------+---------------+---------------+
   |Base Addr Reg|   APR   |        Adress Offset                  |
   +---------------+---------------+---------------+---------------+

   Bit[31:25]: Base Address BAR[8:2]
   Bit[24:20]: Address Page Register (APR[x])
   Bit[19: 0]: Offset
*/

/* Internal address + APR - BAR field */
#define PMI_INTERN_ADDR32_BAR_MASK	0xFE000000
/* Internal address - APR bonding flag */
#define PMI_INTERN_ADDR32_APR_BND_MASK	0x01000000
/* Internal address - device 24 bit address field */
#define PMI_INTERN_ADDR32_DEV_ADDR_MASK	0x00FFFFFF

#define DRV_PMI_ADDR_PCIE_TO_DEV24(PCIE_ADDR, BASE_ADDR) \
		(((PCIE_ADDR) - (BASE_ADDR)) & PMI_INTERN_ADDR32_DEV_ADDR_MASK)

/* Internal address - APR field */
#define PMI_INTERN_ADDR32_APR_MASK	0x01F00000
/* Internal address - Offset field */
#define PMI_INTERN_ADDR32_OFF_MASK	0x000FFFFF


/* 24 Bit Device Address

   Internally a 24 Bit address is enough to address all resources.

    3             2 2             1 1
   |1| | | | | | |4|3| | | | | | |6|5| | | | | | |8|7| | | | | | |0|
   +---------------+---------------+---------------+---------------+
   |             |B|        24 Bit device address                  |
   +---------------+---------------+---------------+---------------+
   Bit[23: 0]: 24 Bit device address
   Bit[24]: bonding device address
*/
/* Internal 24 bit address - Offset field */
#define PMI_DEVICE_ADDR24_OFF_MASK	0x000FFFFF
/* Internal 24 bit address - APR field */
#define PMI_DEVICE_ADDR24_APR_MASK	0x01F00000

/* Internal 24 bit address */
#define PMI_DEVICE_ADDR24_MASK \
	(PMI_DEVICE_ADDR24_APR_MASK | PMI_DEVICE_ADDR24_OFF_MASK)


/* get the APR from the given 24Bit device address */
#define PMI_DEVICE_ADDR24_APR_GET(DEVICE_ADDR24) \
	(((DEVICE_ADDR24) & PMI_DEVICE_ADDR24_APR_MASK) >> 20)


/* ACA address range: 0x00000000 - 0x002FFFFF
   no APR is requried to access this range */
#define PMI_DEVICE_ADDR24_ACA_RANGE_END	0x002FFFFF


/* PSS Address - Processor Sub System address space
   The PSS use a 32 Bit address space, where the highest nipple is used
   to select an address region.

    3             2 2         1       1
   |1| | | | | | |4|3| | | | |9| | | |5| | | | | |8|7| | | | | | |0|
   +---------------+---------------+---------------+---------------+
   |Region |       |         |      PSS Offset address             |
   +---------------+---------------+---------------+---------------+
   Bit[31:28]: PSS address region
   Bit[19: 0]: PSS address offset


   Note:
   Address region 0xF of ARC is mapped to the peripheral bus. Following address
   manipulation is implemented on the peripheral bus connection to the PSS crossbar
   to ease address decoding in hardware:
   If ARC generated peripheral address = 0xFYxx_xxxx, address give to PSS crossbar = 0xY0xx_xxxx,
   where Y = 0xB,0xC,0xD,0xE or 0xF

*/

/* identify an invalid PSS address */
#define PMI_PSS_ADDR_INVALID	0xFFFFFFFF

/* PSS Region within the 24Bit device address */
#define PMI_DEVICE_ADDR24_PSS_REGION_MASK	0x00F00000
/* PSS Offset within the 24Bit device address */
#define PMI_DEVICE_ADDR24_PSS_OFF_MASK		0x000FFFFF
#define PMI_DEVICE_ADDR24_PSS_MASK \
	(  PMI_DEVICE_ADDR24_PSS_REGION_MASK \
	 | PMI_DEVICE_ADDR24_PSS_OFF_MASK)

/*
   To translate a 24 bit device address to the PSS 32 Bit address
   the nipple bit[23:20] are used for the address region
*/

/* PSS Addr region */
#define PMI_PSS_ADDR32_REGION_MASK	0xF0000000
/* PSS Addr offset */
#define PMI_PSS_ADDR32_OFF_MASK		0x000FFFFF
#define PMI_PSS_ADDR32_MASK \
	(  PMI_PSS_ADDR32_REGION_MASK \
	 | PMI_PSS_ADDR32_OFF_MASK)

/* PSS Peripheral Addr region */
#define PMI_PSS_ADDR32_PER_REGION_MASK	0x0F000000



/* Used APR Register for the Basic register access */
#define PMI_DRV_APR_IDX_REG_ACC		PMI_DEV_ACC_APR_IDX_3
/* Used APR Register for the Message handling, bootup, FW download */
#define PMI_DRV_APR_IDX_MSG		PMI_DEV_ACC_APR_IDX_4
/* Used APR Register for incoming IOCTL Commands and misc operation */
#define PMI_DRV_APR_IDX_IOCTL		PMI_DEV_ACC_APR_IDX_5

/* Used APR Register for the Message handling, bootup, FW download */
#define PMI_DRV_APR_IDX_ICB		PMI_DEV_ACC_APR_IDX_6
/* Indication for the ICB Destination */
#define DRV_PMI_APR_ICB_DEST		0x00000010

/* APR7 Register - reserved (used by the ACA GENRISC FW) */
#define PMI_DRV_APR_IDX_ACA_GENRISC	PMI_DEV_ACC_APR_IDX_7_GENRISC


/* Used APR Register for device control and debug access */
#define PMI_DRV_APR_IDX_CTRL_USR	PMI_DEV_ACC_APR_IDX_3
/* Used APR Register for the device Mailbox Access (master) */
#define PMI_DRV_APR_IDX_MBOX_MASTER	PMI_DEV_ACC_APR_IDX_4
/* Used APR Register for device interrupt access (slave) */
#define PMI_DRV_APR_IDX_CTRL_INT	PMI_DEV_ACC_APR_IDX_5
/* Used APR Register for the device Mailbox Access (slave) */
#define PMI_DRV_APR_IDX_MBOX_SLAVE	PMI_DEV_ACC_APR_IDX_6



/* ==========================================================================
   defines
   ========================================================================== */
/** number of Periodic Threads (Active Polling)*/
#define DRV_PMI_N_PERIODIC_THREADS  1

/* ==========================================================================
   access macros
   ========================================================================== */

#define DRV_PMI_DEVICE_STATE_GET(P_DEV) (P_DEV)->dev_state
#define DRV_PMI_DEVICE_STATE_SET(P_DEV, NEW_STATE) \
	/*lint -e{717}*/ \
	do {(void)drv_pmi_dev_config_state_set((P_DEV), (NEW_STATE));} while (0)

#define DRV_PMI_FW_CNTRL_STATE_GET(P_DEV) (P_DEV)->fw_cntrl.dl_state
#define DRV_PMI_FW_CNTRL_STATE_SET(P_DEV, NEW_STATE) \
	/*lint -e{717}*/ \
	do {(P_DEV)->fw_cntrl.dl_state = (NEW_STATE);} while (0)

#define DRV_PMI_FW_CS_STATE_GET(P_DEV) (P_DEV)->fw_cntrl.cs_state
#define DRV_PMI_FW_CS_STATE_SET(P_DEV, NEW_STATE) \
	/*lint -e{717}*/ \
	do {(P_DEV)->fw_cntrl.cs_state = (NEW_STATE);} while (0)

#define DRV_PMI_FW_CS_STATE_SET_FREE(P_DEV) \
	DRV_PMI_FW_CS_STATE_SET(P_DEV, PMI_DRV_CS_STATUS_FREE)

#define DRV_PMI_FW_CS_STATE_SET_EXEC(P_DEV) \
	DRV_PMI_FW_CS_STATE_SET(P_DEV, PMI_DRV_CS_STATUS_EXEC)

#define DRV_PMI_FW_CS_STATE_SET_PENDING(P_DEV) \
	DRV_PMI_FW_CS_STATE_SET(P_DEV, PMI_DRV_CS_STATUS_PENDING)

#define DRV_PMI_FW_CS_STATE_ISFREE(P_DEV) \
	(((P_DEV)->fw_cntrl.cs_state == PMI_DRV_CS_STATUS_FREE) ? IFX_TRUE : IFX_FALSE)
#define DRV_PMI_FW_CS_STATE_ISPENDING(P_DEV) \
	(((P_DEV)->fw_cntrl.cs_state == PMI_DRV_CS_STATUS_PENDING) ? IFX_TRUE : IFX_FALSE)

#define DRV_PMI_PD_CNTRL_STATE_GET(P_DEV) (P_DEV)->pd_cntrl
#define DRV_PMI_PD_CNTRL_STATE_SET(P_DEV, NEW_STATE) \
	/*lint -e{717}*/ \
	do {(P_DEV)->pd_cntrl = (NEW_STATE);} while (0)

/* exit if less */
#define DRV_PMI_DEVICE_STATE_CHECK_EXIT_LE(P_DEV, DEV_STATE) \
	/*lint -e{717}*/ \
	do { \
		if ((P_DEV) == IFX_NULL) \
			{return PMI_ERR(RET_PMI_NODEV);} \
		if (DRV_PMI_DEVICE_STATE_GET(P_DEV) < (DEV_STATE)) \
			{return PMI_ERR(RET_PMI_OP_STATE_DEV);} \
	} while (0);
/* exit if not equal */
#define DRV_PMI_DEVICE_STATE_CHECK_EXIT_NE(P_DEV, DEV_STATE) \
	/*lint -e{717}*/ \
	do { \
		if ((P_DEV) == IFX_NULL) \
			{return PMI_ERR(RET_PMI_NODEV);} \
		if (DRV_PMI_DEVICE_STATE_GET(P_DEV) != (DEV_STATE)) \
			{return PMI_ERR(RET_PMI_OP_STATE_DEV);} \
	} while (0);


/* true if less */
#define DRV_PMI_DEVICE_STATE_CHECK_LE(P_DEV, DEV_STATE) \
	((DRV_PMI_DEVICE_STATE_GET(P_DEV) < (DEV_STATE)) ? 1 : 0)
/* true if greater */
#define DRV_PMI_DEVICE_STATE_CHECK_GR(P_DEV, DEV_STATE) \
	((DRV_PMI_DEVICE_STATE_GET(P_DEV) > (DEV_STATE)) ? 1 : 0)
/* true if equal */
#define DRV_PMI_DEVICE_STATE_CHECK_EQ(P_DEV, DEV_STATE) \
	((DRV_PMI_DEVICE_STATE_GET(P_DEV) == (DEV_STATE)) ? 1 : 0)
/* true if greater or equal */
#define DRV_PMI_DEVICE_STATE_CHECK_EG(P_DEV, DEV_STATE) \
	((DRV_PMI_DEVICE_STATE_GET(P_DEV) >= (DEV_STATE)) ? 1 : 0)
/* true if less or equal */
#define DRV_PMI_DEVICE_STATE_CHECK_EL(P_DEV, DEV_STATE) \
	((DRV_PMI_DEVICE_STATE_GET(P_DEV) <= (DEV_STATE)) ? 1 : 0)


#define DRV_PMI_INST_NUM_GET(P_INST) (P_INST)->instance
#define DRV_PMI_INST_NUM_SET(P_INST, NEW_INST_NUM) \
	/*lint -e{717}*/ \
	do {(P_INST)->instance = (NEW_INST_NUM);} while (0)

#define DRV_PMI_DEVICE_NUM_GET(P_DEV) (P_DEV)->dev_if.device_num
#define DRV_PMI_DEVICE_NUM_SET(P_DEV, NEW_DEV_NUM) \
	/*lint -e{717}*/ \
	do {(P_DEV)->dev_if.device_num = (NEW_DEV_NUM);} while (0)

#define DRV_PMI_DEVIF_NUM_GET(P_DEV) (P_DEV)->dev_if.pcie_devif_num
#define DRV_PMI_PCIE_DEVIF_NUM_SET(P_DEV, NEW_PCIE_DEVIF_NUM) \
	/*lint -e{717}*/ \
	do {(P_DEV)->dev_if.pcie_devif_num = (NEW_PCIE_DEVIF_NUM);} while (0)


#define DRV_PMI_BND_RDEV_NUM_GET(P_DEV) (P_DEV)->dev_if.bnd_info.bnd_rdev_num
#define DRV_PMI_BND_RDEV_NUM_SET(P_DEV, BND_RDEV_NUM) \
	/*lint -e{717}*/ \
	do {(P_DEV)->dev_if.bnd_info.bnd_rdev_num = ((BND_RDEV_NUM) & 0xFF);} while (0)

#define DRV_PMI_BND_TYPE_GET(P_DEV) (P_DEV)->dev_if.bnd_info.e_bnd_type
#define DRV_PMI_BND_TYPE_SET(P_DEV, NEW_BND_TYPE) \
	/*lint -e{717}*/ \
	do {(P_DEV)->dev_if.bnd_info.e_bnd_type = (NEW_BND_TYPE);} while (0)

#define DRV_PMI_BND_TYPE_ISMASTER(P_DEV) \
	(((P_DEV)->dev_if.bnd_info.e_bnd_type == e_bnd_dev_type_master) ? 1 : 0)
#define DRV_PMI_BND_TYPE_ISSLAVE(P_DEV) \
	(((P_DEV)->dev_if.bnd_info.e_bnd_type == e_bnd_dev_type_slave) ? 1 : 0)
#define DRV_PMI_BND_TYPE_ISNONBONDED(P_DEV) \
	(((P_DEV)->dev_if.bnd_info.e_bnd_type == e_bnd_dev_type_none) ? 1 : 0)

#define DRV_PMI_BND_RDEV_GET(P_DEV) (P_DEV)->dev_if.bnd_info.p_bnd_rdev
#define DRV_PMI_BND_RDEV_SET(P_DEV, P_BND_RDEV) \
	/*lint -e{717}*/ \
	do {(P_DEV)->dev_if.bnd_info.p_bnd_rdev = (P_BND_RDEV);} while (0)


/* Access the global interface information
*/
#define DSL_PMI_GLB_IF_NUM_ISVALID(IF_NUM) \
	(((IF_NUM) >= DSL_PMI_MAX_SUPPORTED_PCI_IF) ? 0 : 1)
#define DSL_PMI_GLB_IF_DATA_GET(IF_NUM) \
	(((IF_NUM) >= DSL_PMI_MAX_SUPPORTED_PCI_IF) ? IFX_NULL : &g_dsl_pmi_if_data[(IF_NUM)])
#define DSL_PMI_GLB_IF_DATA_ISVALID(IF_NUM) \
	(((IF_NUM) >= DSL_PMI_MAX_SUPPORTED_PCI_IF) ? 0 : \
		((g_dsl_pmi_if_data[(IF_NUM)].ctrl_flags & DRV_PMI_PCIE_IF_DATA_CNTRL__VALID) ? 1 : 0))
#define DSL_PMI_GLB_IF_DATA_STATE_SET(IF_NUM, NEW_STATE) \
		do {g_dsl_pmi_if_data[(IF_NUM)].if_state = (NEW_STATE);} while (0)
#define DSL_PMI_GLB_IF_DATA_STATE_ISUP(IF_NUM) \
	(((IF_NUM) >= DSL_PMI_MAX_SUPPORTED_PCI_IF) ? 0 : \
		((g_dsl_pmi_if_data[(IF_NUM)].if_state == e_dsl_pmi_if_up) ? 1 : 0))

/* Get / Set interface data per device
*/
#define DSL_PMI_DEV_IF_DATA_GET(P_DEVICE) (P_DEVICE)->dev_if.p_if_data
#define DSL_PMI_DEV_IF_DATA_SET(P_DEVICE, P_IF_DATA) \
		/*lint -e{717}*/ \
		do {(P_DEVICE)->dev_if.p_if_data = (P_IF_DATA);} while (0)

/* IF structure related data */
#define DSL_PMI_IF_DATA_ISVALID(P_IF_DATA) \
	(((P_IF_DATA)->ctrl_flags & DRV_PMI_PCIE_IF_DATA_CNTRL__VALID) ? 1 : 0)

#define DSL_PMI_IF_DATA_USE_CNT_GET(P_IF_DATA) (P_IF_DATA)->use_cnt
#define DSL_PMI_IF_DATA_USE_CNT_SET(P_IF_DATA, NEW_CNT) \
	/*lint -e{717}*/ \
	do {(P_IF_DATA)->use_cnt = (NEW_CNT);} while (0)
#define DSL_PMI_IF_DATA_INUSE(P_IF_DATA) \
	(((P_IF_DATA)->use_cnt > 0) ? 1 : 0)
#define DSL_PMI_IF_DATA_USE_CNT_INC(P_IF_DATA) \
	do {(P_IF_DATA)->use_cnt++;} while (0)
#define DSL_PMI_IF_DATA_USE_CNT_DEC(P_IF_DATA) \
	/*lint -e{717}*/ \
	do {if ((P_IF_DATA)->use_cnt > 0) {(P_IF_DATA)->use_cnt--;} \
		else {(P_IF_DATA)->use_cnt=0;}} while (0)

#define DSL_PMI_IF_DATA_CTRL_GET(P_IF_DATA) (P_IF_DATA)->ctrl_flags
#define DSL_PMI_IF_DATA_CTRL_SET(P_IF_DATA, NEW_CTRL) \
	/*lint -e{717}*/ \
	do {(P_IF_DATA)->ctrl_flags = (NEW_CTRL);} while (0)

#define DSL_PMI_IF_DATA_STATE_GET(P_IF_DATA) (P_IF_DATA)->if_state
#define DSL_PMI_IF_DATA_STATE_SET(P_IF_DATA, NEW_STATE) \
	/*lint -e{717}*/ \
	do {(P_IF_DATA)->if_state = (NEW_STATE);} while (0)


#define DRV_PMI_DEV_IF_STATE_GET(P_DEV_IF) (P_DEV_IF)->if_state
#define DRV_PMI_DEV_IF_STATE_SET(P_DEV_IF, NEW_STATE) \
	/*lint -e{717}*/ \
	do {(P_DEV_IF)->if_state = (NEW_STATE);} while (0)


#if (DSL_PMI_HAVE_PCIE_MODE == 1)

#	define DRV_PMI_DEV_PHY_ADDR_U(P_DEVICE) (P_DEVICE)->dev_if.p_if_data->pcie_if_data.u_phy_addr
#	define DRV_PMI_DEV_PHY_ADDR_P_GET(P_DEVICE) (P_DEVICE)->dev_if.p_if_data->pcie_if_data.u_phy_addr.p_addr
#	define DRV_PMI_DEV_PHY_ADDR_L_GET(P_DEVICE) (P_DEVICE)->dev_if.p_if_data->pcie_if_data.u_phy_addr.l_addr
#	define DRV_PMI_DEV_PHY_ADDR_LOW_GET(P_DEVICE) (P_DEVICE)->dev_if.p_if_data->pcie_if_data.u_phy_addr.low32

#	define DRV_PMI_DEV_VIRT_ADDR_U(P_DEVICE) (P_DEVICE)->dev_if.p_if_data->pcie_if_data.u_virt_addr
#	define DRV_PMI_DEV_VIRT_ADDR_P_GET(P_DEVICE) (P_DEVICE)->dev_if.p_if_data->pcie_if_data.u_virt_addr.p_addr
#	define DRV_PMI_DEV_VIRT_ADDR_L_GET(P_DEVICE) (P_DEVICE)->dev_if.p_if_data->pcie_if_data.u_virt_addr.l_addr
#	define DRV_PMI_DEV_VIRT_ADDR_LOW_GET(P_DEVICE) (P_DEVICE)->dev_if.p_if_data->pcie_if_data.u_virt_addr.low32

#	define DRV_PMI_IF_DATA_VIRT_ADDR_U(P_IF_DATA) (P_IF_DATA)->pcie_if_data.u_virt_addr
#	define DRV_PMI_IF_DATA_VIRT_ADDR_P_GET(P_IF_DATA) (P_IF_DATA)->pcie_if_data.u_virt_addr.p_addr
#	define DRV_PMI_IF_DATA_VIRT_ADDR_P_SET(P_IF_DATA, NEW_VIRT_ADDR_P) \
		/*lint -e{717}*/ \
		do {(P_IF_DATA)->pcie_if_data.u_virt_addr.p_addr = (NEW_VIRT_ADDR_P);} while (0)
#	define DRV_PMI_IF_DATA_VIRT_ADDR_L_GET(P_IF_DATA) (P_IF_DATA)->pcie_if_data.u_virt_addr.l_addr
#	define DRV_PMI_IF_DATA_VIRT_ADDR_L_SET(P_IF_DATA, NEW_VIRT_ADDR_L) \
		/*lint -e{717}*/ \
		do {(P_IF_DATA)->pcie_if_data.u_virt_addr.l_addr = (NEW_VIRT_ADDR_L);} while (0)
#	define DRV_PMI_IF_DATA_VIRT_ADDR_LOW_GET(P_IF_DATA) (P_IF_DATA)->pcie_if_data.u_virt_addr.low32
#	define DRV_PMI_IF_DATA_VIRT_ADDR_LOW_SET(P_IF_DATA, NEW_VIRT_ADDR_LOW) \
		/*lint -e{717}*/ \
		do {(P_IF_DATA)->pcie_if_data.u_virt_addr.low32 = (NEW_VIRT_ADDR_LOW);} while (0)
#	define DRV_PMI_IF_DATA_PHY_ADDR_P_GET(P_IF_DATA) (P_IF_DATA)->pcie_if_data.u_phy_addr.p_addr
#	define DRV_PMI_IF_DATA_PHY_ADDR_P_SET(P_IF_DATA, NEW_PHY_ADDR_P) \
		/*lint -e{717}*/ \
		do {(P_IF_DATA)->pcie_if_data.u_phy_addr.p_addr = (NEW_PHY_ADDR_P);} while (0)
#	define DRV_PMI_IF_DATA_PHY_ADDR_L_GET(P_IF_DATA) (P_IF_DATA)->pcie_if_data.u_phy_addr.l_addr
#	define DRV_PMI_IF_DATA_PHY_ADDR_L_SET(P_IF_DATA, NEW_PHY_ADDR_L) \
		/*lint -e{717}*/ \
		do {(P_IF_DATA)->pcie_if_data.u_phy_addr.l_addr = (NEW_PHY_ADDR_L);} while (0)
#	define DRV_PMI_IF_DATA_PHY_ADDR_LOW_GET(P_IF_DATA) (P_IF_DATA)->pcie_if_data.u_phy_addr.low32
#	define DRV_PMI_IF_DATA_PHY_ADDR_LOW_SET(P_IF_DATA, NEW_PHY_ADDR_LOW) \
		/*lint -e{717}*/ \
		do {(P_IF_DATA)->pcie_if_data.u_phy_addr.low32 = (NEW_PHY_ADDR_LOW);} while (0)


#	define DRV_PMI_IF_DATA_MEM_SIZE_GET(P_IF_DATA) (P_IF_DATA)->pcie_if_data.phy_mem_size__byte
#	define DRV_PMI_IF_DATA_MEM_SIZE_SET(P_IF_DATA, NEW_MEM_SIZE) \
		/*lint -e{717}*/ \
		do {(P_IF_DATA)->pcie_if_data.phy_mem_size__byte = (NEW_MEM_SIZE);} while (0)

#elif (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1)

#	define DRV_PMI_DEV_PHY_ADDR_U(P_DEVICE) (P_DEVICE)->dev_if.p_if_data->spi_if_data.u_phy_addr
#	define DRV_PMI_DEV_PHY_ADDR_P_GET(P_DEVICE) (P_DEVICE)->dev_if.p_if_data->spi_if_data.u_phy_addr.p_addr
#	define DRV_PMI_DEV_PHY_ADDR_L_GET(P_DEVICE) (P_DEVICE)->dev_if.p_if_data->spi_if_data.u_phy_addr.l_addr
#	define DRV_PMI_DEV_PHY_ADDR_LOW_GET(P_DEVICE) (P_DEVICE)->dev_if.p_if_data->spi_if_data.u_phy_addr.low32

#	define DRV_PMI_DEV_VIRT_ADDR_U(P_DEVICE) (P_DEVICE)->dev_if.p_if_data->spi_if_data.u_virt_addr
#	define DRV_PMI_DEV_VIRT_ADDR_P_GET(P_DEVICE) (P_DEVICE)->dev_if.p_if_data->spi_if_data.u_virt_addr.p_addr
#	define DRV_PMI_DEV_VIRT_ADDR_L_GET(P_DEVICE) (P_DEVICE)->dev_if.p_if_data->spi_if_data.u_virt_addr.l_addr
#	define DRV_PMI_DEV_VIRT_ADDR_LOW_GET(P_DEVICE) (P_DEVICE)->dev_if.p_if_data->spi_if_data.u_virt_addr.low32

#	define DRV_PMI_IF_DATA_VIRT_ADDR_U(P_IF_DATA) (P_IF_DATA)->spi_if_data.u_virt_addr
#	define DRV_PMI_IF_DATA_VIRT_ADDR_P_GET(P_IF_DATA) (P_IF_DATA)->spi_if_data.u_virt_addr.p_addr
#	define DRV_PMI_IF_DATA_VIRT_ADDR_P_SET(P_IF_DATA, NEW_VIRT_ADDR_P) \
		/*lint -e{717}*/ \
		do {(P_IF_DATA)->spi_if_data.u_virt_addr.p_addr = (NEW_VIRT_ADDR_P);} while (0)
#	define DRV_PMI_IF_DATA_VIRT_ADDR_L_GET(P_IF_DATA) (P_IF_DATA)->spi_if_data.u_virt_addr.l_addr
#	define DRV_PMI_IF_DATA_VIRT_ADDR_L_SET(P_IF_DATA, NEW_VIRT_ADDR_L) \
		/*lint -e{717}*/ \
		do {(P_IF_DATA)->spi_if_data.u_virt_addr.l_addr = (NEW_VIRT_ADDR_L);} while (0)
#	define DRV_PMI_IF_DATA_VIRT_ADDR_LOW_GET(P_IF_DATA) (P_IF_DATA)->spi_if_data.u_virt_addr.low32
#	define DRV_PMI_IF_DATA_VIRT_ADDR_LOW_SET(P_IF_DATA, NEW_VIRT_ADDR_LOW) \
		/*lint -e{717}*/ \
		do {(P_IF_DATA)->spi_if_data.u_virt_addr.low32 = (NEW_VIRT_ADDR_LOW);} while (0)
#	define DRV_PMI_IF_DATA_PHY_ADDR_P_GET(P_IF_DATA) (P_IF_DATA)->spi_if_data.u_phy_addr.p_addr
#	define DRV_PMI_IF_DATA_PHY_ADDR_P_SET(P_IF_DATA, NEW_PHY_ADDR_P) \
		/*lint -e{717}*/ \
		do {(P_IF_DATA)->spi_if_data.u_phy_addr.p_addr = (NEW_PHY_ADDR_P);} while (0)
#	define DRV_PMI_IF_DATA_PHY_ADDR_L_GET(P_IF_DATA) (P_IF_DATA)->spi_if_data.u_phy_addr.l_addr
#	define DRV_PMI_IF_DATA_PHY_ADDR_L_SET(P_IF_DATA, NEW_PHY_ADDR_L) \
		/*lint -e{717}*/ \
		do {(P_IF_DATA)->spi_if_data.u_phy_addr.l_addr = (NEW_PHY_ADDR_L);} while (0)
#	define DRV_PMI_IF_DATA_PHY_ADDR_LOW_GET(P_IF_DATA) (P_IF_DATA)->spi_if_data.u_phy_addr.low32
#	define DRV_PMI_IF_DATA_PHY_ADDR_LOW_SET(P_IF_DATA, NEW_PHY_ADDR_LOW) \
		/*lint -e{717}*/ \
		do {(P_IF_DATA)->spi_if_data.u_phy_addr.low32 = (NEW_PHY_ADDR_LOW);} while (0)

#	define DRV_PMI_IF_DATA_MEM_SIZE_GET(P_IF_DATA) (P_IF_DATA)->spi_if_data.phy_mem_size__byte
#	define DRV_PMI_IF_DATA_MEM_SIZE_SET(P_IF_DATA, NEW_MEM_SIZE) \
		/*lint -e{717}*/ \
		do {(P_IF_DATA)->spi_if_data.phy_mem_size__byte = (NEW_MEM_SIZE);} while (0)

#else
#	error "unknown PMI IF access mode"
#endif




#define DRV_PMI_LOCK_DEVICE_GET(P_DEV)\
		(void)pmios_lockget(&(P_DEV)->dev_lock)
#define DRV_PMI_LOCK_DEVICE_RELEASE(P_DEV)\
		(void)pmios_lockrelease(&(P_DEV)->dev_lock)

#define DRV_PMI_LOCK_DBST_DEVICE_GET(P_DEV)\
		(void)pmios_lockget(&(P_DEV)->dbst_lock)
#define DRV_PMI_LOCK_DBST_DEVICE_RELEASE(P_DEV)\
		(void)pmios_lockrelease(&(P_DEV)->dbst_lock)

#define DRV_PMI_DEVICE_IRQ_MODE_GET(P_DEV) (P_DEV)->irq_mode
#define DRV_PMI_DEVICE_IRQ_MODE_SET(P_DEV, NEW_MODE) \
	/*lint -e{717}*/ \
	do {(P_DEV)->irq_mode = (NEW_MODE);} while (0)

#define DRV_PMI_LOCK_DEVICE_IF_GET(P_DEV)\
		(void)pmios_lockget(&(P_DEV)->dev_if.if_lock)
#define DRV_PMI_LOCK_DEVICE_IF_RELEASE(P_DEV)\
		(void)pmios_lockrelease(&(P_DEV)->dev_if.if_lock)

#define DRV_PMI_LOCK_DEVICE_ACCESS_GET(P_DEV)\
		(void)pmios_lockget(&(P_DEV)->dev_lock); \
		(void)pmios_lockget(&(P_DEV)->dev_if.if_lock)
#define DRV_PMI_LOCK_DEVICE_ACCESS_RELEASE(P_DEV)\
		(void)pmios_lockrelease(&(P_DEV)->dev_if.if_lock); \
		(void)pmios_lockrelease(&(P_DEV)->dev_lock)

#define DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(P_DEV)\
	/*lint -e{717}*/ \
	do { \
		(void)pmios_lockget(&(P_DEV)->dev_if.if_lock); \
		pmios_device_irq_disable((P_DEV)); \
	} while (0)

#define DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(P_DEV)\
	/*lint -e{717}*/ \
	do { \
		pmios_device_irq_enable((P_DEV)); \
		(void)pmios_lockrelease(&(P_DEV)->dev_if.if_lock); \
	} while (0)


#define DRV_PMI_MB_CMD_MSGID_GET(P_DEV) (P_DEV)->cmd_msgid
#if 1
#define DRV_PMI_MB_CMD_MSGID_SET(P_DEV, NEW_VAL, DEV_NUM, INST_NUM, NEW_TAN) \
	/*lint -e{717} */ \
	do {(P_DEV)->cmd_msgid = (NEW_VAL);} while (0)
#else
#define DRV_PMI_MB_CMD_MSGID_SET(P_DEV, NEW_VAL, DEV_NUM, INST_NUM, NEW_TAN) \
	do { if ((P_DEV)->cmd_msgid != 0) \
		{PMI_USR_ERR(PMI, ("==> PMI[%02d::%02d] - cmd msgid o-wr  - curr=0x%04x --> new=0x%04X (TAN=0x%04X)\n", \
			(DEV_NUM), (INST_NUM), (P_DEV)->cmd_msgid, (NEW_VAL), (NEW_TAN)));}\
	else    {PMI_USR_ERR(PMI, ("==> PMI[%02d::%02d] - cmd msgid set   - curr=0x0000 --> new=0x%04X (TAN=0x%04X)\n", \
			(DEV_NUM), (INST_NUM), (NEW_VAL), (NEW_TAN)));}\
		(P_DEV)->cmd_msgid = (NEW_VAL);} while (0)
#endif

#if 1
#define DRV_PMI_MB_CMD_MSGID_RESET(P_DEV, DEV_NUM, INST_NUM, ERR_IND) \
	/*lint -e{717} */ \
	do {(P_DEV)->cmd_msgid = 0;} while (0)
#else
#define DRV_PMI_MB_CMD_MSGID_RESET(P_DEV, DEV_NUM, INST_NUM, ERR_IND) \
	do { \
		{PMI_INT_ERR(PMI, ("==> PMI[%02d::%02d] - cmd msgid reset - curr=0x%04x --> new=0x0000 (err_ind=%d)\n", \
			(DEV_NUM), (INST_NUM), (P_DEV)->cmd_msgid, (ERR_IND)));}\
		(P_DEV)->cmd_msgid = 0;} while (0)
#endif


#define DRV_PMI_MB_CMD_TAN_GET(P_DEV) (P_DEV)->tan
#define DRV_PMI_MB_CMD_TAN_SET(P_DEV, NEW_VAL) \
	/*lint -e{717} */ \
	do {(P_DEV)->tan = (NEW_VAL);} while (0)
#define DRV_PMI_MB_CMD_TAN_INC(P_DEV) \
	/*lint -e{717} */ \
	do{((P_DEV)->tan) = (((P_DEV)->tan) >= 0xFE) ? 0 : (((P_DEV)->tan) + 1);} while (0)


#define DRV_PMI_MB_EVT_TAN_GET(P_DEV) (P_DEV)->evt_tan
#define DRV_PMI_MB_EVT_TAN_SET(P_DEV, NEW_VAL) \
	/*lint -e{717} */ \
	do {(P_DEV)->evt_tan = (NEW_VAL);} while (0)
#define DRV_PMI_MB_EVT_TAN_INC(P_DEV) \
	/*lint -e{717} */ \
	do{((P_DEV)->evt_tan) = (((P_DEV)->evt_tan) >= 0xFF) ? 0 : (((P_DEV)->evt_tan) + 1);} while (0)


#define DRV_PMI_WAIT_COUNT_DEC(WAIT_CNT) \
	/*lint -e{717}*/ \
	do {\
		(WAIT_CNT) = ((DSL_PMI_G_CFG_BLOCK_TOUT == 0) ? ((WAIT_CNT) -1) : (WAIT_CNT));\
	} while (0)

#define DRV_PMI_MB_STATUS_GET(P_DEV) (P_DEV)->dev_if.mbox_status
#define DRV_PMI_MB_STATUS_SET(P_DEV, NEW_VAL) \
	/*lint -e{717} */ \
	do {(P_DEV)->dev_if.mbox_status = (NEW_VAL);} while (0)

#if 1
#define DRV_PMI_MB_STATUS_INC(P_DEV, DEV_NUM, INST_NUM) (P_DEV)->dev_if.mbox_status++
#else
#define DRV_PMI_MB_STATUS_INC(P_DEV, DEV_NUM, INST_NUM) \
	do { if ((P_DEV)->dev_if.mbox_status != 0) \
		{PMI_USR_ERR(PMI, ("==> PMI[%02d::%02d]: MB Inc overflow - curr=%d\n", \
			(DEV_NUM), (INST_NUM), (P_DEV)->dev_if.mbox_status));} \
		(P_DEV)->dev_if.mbox_status++;} while (0)
#endif

#if 1
#define DRV_PMI_MB_STATUS_DEC(P_DEV, DEV_NUM, INST_NUM) \
	/*lint -e{717} */ \
	do { (P_DEV)->dev_if.mbox_status = ((P_DEV)->dev_if.mbox_status == 0) ? 0 : ((P_DEV)->dev_if.mbox_status - 1); \
	} while (0)

#else
#define DRV_PMI_MB_STATUS_DEC(P_DEV, DEV_NUM, INST_NUM) \
	/*lint -e{717} */ \
	do { if ((P_DEV)->dev_if.mbox_status != 1) \
		{PMI_INT_ERR(PMI, ("==> PMI[%02d::%02d]: MB Dec -  corrupted - curr=%d\n", \
			(DEV_NUM), (INST_NUM), (P_DEV)->dev_if.mbox_status));} \
		(P_DEV)->dev_if.mbox_status = ((P_DEV)->dev_if.mbox_status == 0) ? 0 : ((P_DEV)->dev_if.mbox_status - 1); \
	} while (0)
#endif

#define DSL_PMI_DEV_CONFIG_BND_MASTER_ISSET(BND_INFO) \
	(((BND_INFO) & DSL_PMI_IOCTL_DEV_CONFIG_BND_MASTER) ? 1 : 0)

#define DSL_PMI_DEV_CONFIG_BND_SLAVE_ISSET(BND_INFO) \
	(((BND_INFO) & DSL_PMI_IOCTL_DEV_CONFIG_BND_SLAVE) ? 1 : 0)

#define DSL_PMI_DEV_CONFIG_BND_PARTNER_GET(BND_INFO) \
	(((BND_INFO) >> 16) & (DSL_PMI_IOCTL_DEV_CONFIG_BND_PARTNER >> 16))

#define DSL_PMI_DEV_CONFIG_BND_PARTNER_SET(BND_INFO, BND_PARTNER_DEV) \
	/*lint -e{717} */ \
	do {\
		(BND_INFO) = \
			(((BND_INFO) & ~DSL_PMI_IOCTL_DEV_CONFIG_BND_PARTNER) | \
			(((BND_PARTNER_DEV) << 16) & DSL_PMI_IOCTL_DEV_CONFIG_BND_PARTNER)); \
	}while (0)


/*
   Message Tracer Defines
*/

/* ON/OFF flag */
#define PMI_MTRACE_CNTRL_OFF	0x80000000

/* mtracer control fields: 0xMMEERRWW
   WW: control write command
   RR: control read command
   EE: control event message
   MM: misc settings
*/
#define PMI_MTRACE_TYPE_WR_CMD_MASK	0x000000FF
#define PMI_MTRACE_TYPE_RD_CMD_MASK	(0x000000FF << 8)
#define PMI_MTRACE_TYPE_EVT_MASK	(0x000000FF << 16)
#define PMI_MTRACE_TYPE_MISC_MASK	(0x000000FF << 24)

#define PMI_MTRACE_TYPE_WR_CMD_GET(MTRACE)	((MTRACE) & 0x000000FF)
#define PMI_MTRACE_TYPE_RD_CMD_GET(MTRACE)	(((MTRACE) >> 8) & 0x000000FF)
#define PMI_MTRACE_TYPE_EVT_GET(MTRACE)		(((MTRACE) >> 16) & 0x000000FF)
#define PMI_MTRACE_TYPE_MISC_GET(MTRACE)	(((MTRACE) >> 24) & 0x000000FF)


#define PMI_MTRACE_TYPE_DBG_LEVEL	0x07
#define PMI_MTRACE_TYPE_CMD		0x10
#define PMI_MTRACE_TYPE_ACK		0x20
#define PMI_MTRACE_TYPE_PAYL		0x80

#define PMI_MTRACE_MISC_OFF		0x80
#define PMI_MTRACE_MISC_TSTAMP		0x40
#define PMI_MTRACE_MISC_FORMAT		0x0F

#define PMI_MTRACE_MISC_FORMAT_CNTRL_VRX	0x01
#define PMI_MTRACE_MISC_FORMAT_PYTHON		0x02
#define PMI_MTRACE_MISC_FORMAT_RAW		0x03

#if (DSL_PMI_SUPPORT_MSG_TIME == 1)
#	define DRV_PMI_DEV_MSG_CNT_SET(P_DEVICE, NEW_CNT) \
		/*lint -e{717} */ \
		do {(P_DEVICE)->msg_tstat.msg_cnt = (NEW_CNT);} while (0)
#	define DRV_PMI_DEV_MSG_CNT_INC(P_DEVICE) \
		/*lint -e{717} */ \
		do {(P_DEVICE)->msg_tstat.msg_cnt++;} while (0)
#	define DRV_PMI_DEV_MSG_CNT_MAX_ACK_SET(P_DEVICE) \
		/*lint -e{717} */ \
		do {if ((P_DEVICE)->msg_tstat.msg_cnt > (P_DEVICE)->msg_tstat.msg_cnt_max_ack) \
			{(P_DEVICE)->msg_tstat.msg_cnt_max_ack = (P_DEVICE)->msg_tstat.msg_cnt;} \
		} while (0)
#	define DRV_PMI_DEV_MSG_CNT_MAX_TOUT_SET(P_DEVICE) \
		/*lint -e{717} */ \
		do {if ((P_DEVICE)->msg_tstat.msg_cnt > (P_DEVICE)->msg_tstat.msg_cnt_max_tout) \
			{(P_DEVICE)->msg_tstat.msg_cnt_max_tout = (P_DEVICE)->msg_tstat.msg_cnt;} \
		} while (0)
#	define DRV_PMI_DEV_MSG_CNT_MAX_DISC_SET(P_DEVICE) \
		/*lint -e{717} */ \
		do {if ((P_DEVICE)->msg_tstat.msg_cnt > (P_DEVICE)->msg_tstat.msg_cnt_max_disc) \
			{(P_DEVICE)->msg_tstat.msg_cnt_max_disc = (P_DEVICE)->msg_tstat.msg_cnt;} \
		} while (0)
#else
#	define DRV_PMI_DEV_MSG_CNT_SET(P_DEVICE, NEW_CNT)
#	define DRV_PMI_DEV_MSG_CNT_INC(P_DEVICE)
#	define DRV_PMI_DEV_MSG_CNT_MAX_ACK_SET(P_DEVICE)
#	define DRV_PMI_DEV_MSG_CNT_MAX_TOUT_SET(P_DEVICE)
#	define DRV_PMI_DEV_MSG_CNT_MAX_DISC_SET(P_DEVICE)
#endif

#if (DSL_PMI_SUPPORT_INST_TRACE == 1)
#	define DSL_PMI_INST_USE_CNT_GET(P_INST) (P_INST)->inst_trace.inst_use_cnt
#	define DSL_PMI_INST_USE_CNT_SET(P_INST, NEW_CNT) \
		/*lint -e{717}*/ \
		do {(P_INST)->inst_trace.inst_use_cnt = (NEW_CNT);} while (0)
#	define DSL_PMI_INST_USE_CNT_INC(P_INST) \
		do {(P_INST)->inst_trace.inst_use_cnt++;} while (0)
#	define DSL_PMI_INST_USE_CNT_DEC(P_INST) \
		/*lint -e{717}*/ \
		do {if ((P_INST)->inst_trace.inst_use_cnt > 0) {(P_INST)->inst_trace.inst_use_cnt--;} \
		else {(P_INST)->inst_trace.inst_use_cnt=0;}} while (0)
#	define DSL_PMI_INST_IOCTL_LAST_GET(P_INST) (P_INST)->inst_trace.inst_ioctl_last
#	define DSL_PMI_INST_IOCTL_LAST_SET(P_INST, CURR_IOCTL) \
		/*lint -e{717}*/ \
		do {(P_INST)->inst_trace.inst_ioctl_last = (CURR_IOCTL);} while (0)
#else
#	define DSL_PMI_INST_USE_CNT_GET(P_INST) ((IFX_uint_t)-1)
#	define DSL_PMI_INST_USE_CNT_SET(P_INST, NEW_CNT)
#	define DSL_PMI_INST_USE_CNT_INC(P_INST)
#	define DSL_PMI_INST_USE_CNT_DEC(P_INST)
#	define DSL_PMI_INST_IOCTL_LAST_GET(P_INST) 0
#	define DSL_PMI_INST_IOCTL_LAST_SET(P_INST, CURR_IOCTL)
#endif	/* #if (DSL_PMI_SUPPORT_INST_TRACE == 1) */

#if (DSL_PMI_SUPPORT_INST_TRACE_EXT == 1)
#	define DSL_PMI_INST_TASK_PID_GET(P_INST) (P_INST)->inst_trace.inst_task_pid
#	define DSL_PMI_INST_TASK_VID_GET(P_INST) (P_INST)->inst_trace.inst_task_vid

#	if defined(LINUX) && defined(__KERNEL__)
#		define DSL_PMI_INST_TASK_PID_SET(P_INST) \
			/*lint -e{717}*/ \
			do {if (PMI_G_CFG_DBG_CONTROL_INST_PID_ISSET) { \
				(P_INST)->inst_trace.inst_task_pid = (IFX_int_t)task_pid_nr(current);}} while (0)
#		define DSL_PMI_INST_TASK_VID_SET(P_INST) \
			/*lint -e{717}*/ \
			do {if (PMI_G_CFG_DBG_CONTROL_INST_PID_ISSET) { \
				(P_INST)->inst_trace.inst_task_vid = (IFX_int_t)task_pid_vnr(current);}} while (0)

#		define DSL_PMI_INST_TASK_NAME_SET(P_INST) \
			/*lint -e{717}*/ \
			do {if (PMI_G_CFG_DBG_CONTROL_INST_TNAME_ISSET) { \
				strncpy((P_INST)->inst_trace.inst_task_name, current->comm, strlen(current->comm)); \
				(P_INST)->inst_trace.inst_task_name[strlen(current->comm)] = '\0'; \
				(P_INST)->inst_trace.inst_task_name[31] = '\0';}} while (0)

#	else
#		define DSL_PMI_INST_TASK_PID_SET(P_INST) \
			/*lint -e{717}*/ \
			do { if (PMI_G_CFG_DBG_CONTROL_INST_PID_ISSET) { \
				(P_INST)->inst_trace.inst_task_pid = -1;}} while (0)
#		define DSL_PMI_INST_TASK_VID_SET(P_INST) \
			/*lint -e{717}*/ \
			do {if (PMI_G_CFG_DBG_CONTROL_INST_PID_ISSET) { \
				(P_INST)->inst_trace.inst_task_vid = -1;}} while (0)
#		define DSL_PMI_INST_TASK_NAME_SET(P_INST) \
			/*lint -e{717}*/ \
			do {if (PMI_G_CFG_DBG_CONTROL_INST_TNAME_ISSET) { \
				strncpy((P_INST)->inst_trace.inst_task_name, "not_avail", strlen("not_avail")); \
				(P_INST)->inst_trace.inst_task_name[strlen("not_avail")] = '\0';\
				(P_INST)->inst_trace.inst_task_name[31] = '\0';}} while (0)
#	endif	/* if defined(LINUX) && defined(__KERNEL__) */

#	define DSL_PMI_INST_TASK_NAME_GET(P_INST, P_DEST) \
		/*lint -e{717}*/ \
		do {if ((strlen((P_INST)->inst_trace.inst_task_name) > 0) && \
				  (strlen((P_INST)->inst_trace.inst_task_name) < 32)) \
			{strncpy(P_DEST, (P_INST)->inst_trace.inst_task_name, 32);} \
		else {strncpy(P_DEST, "not_set", 32);}} while (0)

#	define DSL_PMI_INST_INTERN_TASK_PID_SET(P_INST) \
		/*lint -e{717}*/ \
		do {if (PMI_G_CFG_DBG_CONTROL_INST_PID_ISSET) { \
			(P_INST)->inst_trace.inst_task_pid = 9999;}} while (0)
#	define DSL_PMI_INST_INTERN_TASK_VID_SET(P_INST) \
		/*lint -e{717}*/ \
		do {if (PMI_G_CFG_DBG_CONTROL_INST_PID_ISSET) { \
			(P_INST)->inst_trace.inst_task_vid = 9999;}} while (0)
#	define DSL_PMI_INST_INTERN_TASK_NAME_SET(P_INST, P_INTER_NAME) \
		/*lint -e{717}*/ \
		do {if (PMI_G_CFG_DBG_CONTROL_INST_TNAME_ISSET) { \
			strncpy((P_INST)->inst_trace.inst_task_name, (P_INTER_NAME), strlen((P_INTER_NAME))); \
			(P_INST)->inst_trace.inst_task_name[strlen((P_INTER_NAME))] = '\0';\
			(P_INST)->inst_trace.inst_task_name[31] = '\0';}} while (0)

#else	/* #if (DSL_PMI_SUPPORT_INST_TRACE_EXT == 1) */
#	define DSL_PMI_INST_TASK_PID_GET(P_INST) (-1)
#	define DSL_PMI_INST_TASK_VID_GET(P_INST) (-1)
#	define DSL_PMI_INST_TASK_PID_SET(P_INST)
#	define DSL_PMI_INST_TASK_VID_SET(P_INST)
#	define DSL_PMI_INST_TASK_NAME_SET(P_INST)
#	define DSL_PMI_INST_TASK_NAME_GET(P_INST, P_DEST)
#	define DSL_PMI_INST_INTERN_TASK_PID_SET(P_INST)
#	define DSL_PMI_INST_INTERN_TASK_VID_SET(P_INST)
#	define DSL_PMI_INST_INTERN_TASK_NAME_SET(P_INST, P_INTER_NAME)
#endif	/* #if (DSL_PMI_SUPPORT_INST_TRACE_EXT == 1) */


/* ==========================================================================
   Global defs - data and struct types
   ========================================================================== */


/** Device Context - forward declaration */
struct dsl_pmi_dev_context_s;

/** Device startup modes to select cold or warm start
\remarks
    Default is "WARM START"
*/
enum pmi_startup_mode_e
{
	/** COLD START - no run-check, download required */
	e_pmi_startup_cold_start,
	/** WARM START - check if device is already running */
	e_pmi_startup_warm_start
};

/** Device IRQ modes */
enum pmi_irq_mode_e
{
	/** passive polling: no poll thread, check for message responce is done on user action */
	e_pmi_irq_mode_passiv_poll,
	/** active polling: no interrupts, use a internal polling thread for message check */
	e_pmi_irq_mode_active_poll,
	/** interrupt mode: message available is reported via interrupts */
	e_pmi_irq_mode_interrupt
};

/** Bonding device types */
enum pmi_bonding_dev_type_e
{
	/** no bonding info set */
	e_bnd_dev_type_none = 0,
	/** device is bonding master */
	e_bnd_dev_type_master,
	/** device is bonding slave */
	e_bnd_dev_type_slave
};

/** Codeswap - free, no process pending */
#define PMI_DRV_CS_STATUS_FREE		0
/** Codeswap - execution, start trigger for processing */
#define PMI_DRV_CS_STATUS_EXEC		1
/** Codeswap - pending, process ongoing (wait for ACK) */
#define PMI_DRV_CS_STATUS_PENDING	2

/** FW Download device states */
enum pmi_dwld_states_e
{
	/** initial state */
	e_pmi_dwld_state_init = 0,
	/** load of the default pages done */
	e_pmi_dwld_state_init_load_done = 1,
	/** The previous load FW has been detected (mailbox descriptor) */
	e_pmi_dwld_state_init_fw_detect = 2,
	/** start trigger set done --> wait for P0 run */
	e_pmi_dwld_state_start_done = 3,
	/** P0 running, start up operation --> wait for P1 run */
	e_pmi_dwld_state_p0_run = 4,
	/** Device has reported boot init done */
	e_pmi_dwld_state_boot_init_done = 5,
	/** FW start trigger has been send */
	e_pmi_dwld_state_start_fw = 6,
	/** Startup complete (P0, P1, PP32 running) */
	e_pmi_dwld_state_complete = 7
};

/** State names of the download state machine */
#define DSL_PMI_DWLD_STATES_STR \
	{"INIT", "IMG_LOAD_DONE", "FW_DETECT", "START_DONE", "P0_RUN", "BOOT_INIT_DONE", "START_FW", "COMPLETE"}

struct pmi_msg_codeswap_req_s
{
	/** Byte offset from start of the Image File */
	IFX_uint32_t src_off;
	/** Absolute address on device memory */
	IFX_uint32_t dest_addr;
	/** Size of the page in Bytes */
	IFX_uint32_t page_size_byte;
};

/** FW Control - control struct for download and codeswap handling */
struct pmi_fw_cntrl_s
{
	/** index of the used image */
	IFX_uint_t img_num;
	/** current download status */
	enum pmi_dwld_states_e dl_state;

	/*
	   code-swap handling
	   - code-swap pending
	   - code-swap data
	*/

	/** current code swap processing status */
	IFX_uint_t cs_state;
	/** codes swap request */
	struct pmi_msg_codeswap_req_s cs_req;
};

/** FW Flash Loader operation states */
enum pmi_fw_fl_states_e
{
	e_pmi_fw_fl_state_not_set = 0,
	e_pmi_fw_fl_state_init = 1,
	e_pmi_fw_fl_state_ongoing = 2,
	e_pmi_fw_fl_state_transfered = 3,
	e_pmi_fw_fl_state_finished = 4,
};

/** FW Flash Loader data consistency */
enum pmi_fw_fl_validity_e
{
	e_pmi_fw_fl_validity_not_set = 0,
	e_pmi_fw_fl_validity_negative = 1,
	e_pmi_fw_fl_validity_positive = 2,
};

/** FW Flash Loader operation control struct */
struct pmi_fw_fl_cntrl_s
{
	enum pmi_fw_fl_validity_e e_fw_fl_valid;
	enum pmi_fw_fl_states_e e_fw_fl_state;
	struct pmi_fw_flash_buffer_cntrl_s buffer_cntrl;
};


/*
   ToDo: move to PCIe EP platform device definition
   Lock Control:
   Allows to control the get and release lock for the access.
   It allows to lock the access for several accesses
*/

/** Lock access - get the lock before access */
#define PCIE_EP_CB_LOCK_CNTRL_LOCK	0x1
/** Unlock access - release the lock after access */
#define PCIE_EP_CB_LOCK_CNTRL_UNLOCK	0x2
/** Lock/Unlock access - get and release the lock for the single access */
#define PCIE_EP_CB_LOCK_CNTRL_SINGLE \
	(PCIE_EP_CB_LOCK_CNTRL_LOCK | PCIE_EP_CB_LOCK_CNTRL_UNLOCK)


#if (DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)

/** Global callback functions from the PCIe Endpoint Driver (platform data version 2 and 3)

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
struct dsl_drv_pmi_pcie_callbacks_v1_s
{
	/** PCIe EP: disable PCIe interface user */
	IFX_int_t (*f_cb_pcie_if_user_down)(
		IFX_int_t pcie_if_num, IFX_uint_t lock_cntrl, IFX_uint_t apr_idx);
	/** PCIe EP: enable PCIe interface user */
	IFX_int_t (*f_cb_pcie_if_user_up)(
		IFX_int_t pcie_if_num, IFX_uint_t lock_cntrl, IFX_uint_t apr_idx);

	/** PCIe EP: PMI - generic function handler */
	IFX_int_t (*f_cb_pcie_pmi_operation)(
		IFX_int_t pcie_if_num, IFX_int_t dev_num, IFX_uint_t lock_cntrl,
		IFX_void_t *p_cb_op_data);
	/** PCIe EP: datapath - generic function handler */
	IFX_int_t (*f_cb_pcie_dp_operation)(
		IFX_int_t pcie_if_num, IFX_uint_t lock_cntrl,
		IFX_void_t *p_cb_op_data);
};


/** Register global callback functions within PCIe Endpoint Driver
   (platform data version 2 and 3)
*/
struct dsl_drv_pmi_pcie_register_cb_v1_s
{
	/** Callback to register the PMI related global OSCCFG access */
	int (*f_register_cb_pmi_operation)(
		int (*p_f_pmi_operation)(int, int, unsigned int, void *));

};

#endif /* DSL_PMI_PLATFORM_DATA_HAVE_V2_V3 */


/* Access control - initialized */
#define DRV_PMI_PCIE_APR_ACC__INIT	0x00010000
/* Access control - currenty locked */
#define DRV_PMI_PCIE_APR_ACC__LOCKED	0x00020000
/* Access control - APR register value is valid */
#define DRV_PMI_PCIE_APR_ACC__VALID	0x00000001

#define DRV_PMI_PCIE_APR_ACC_STATUS_SET(P_PCI_IF_DATA, APR_ACC_IDX, STATUS)\
	/*lint -e{717}*/ \
	do { \
		(P_PCI_IF_DATA)->apr_acc_ctrl[APR_ACC_IDX].status |= (STATUS); \
	} while (0)

#define DRV_PMI_PCIE_APR_ACC_STATUS_CLEAR(P_PCI_IF_DATA, APR_ACC_IDX, STATUS)\
	/*lint -e{717}*/ \
	do { \
		(P_PCI_IF_DATA)->apr_acc_ctrl[APR_ACC_IDX].status &= ~(STATUS); \
	} while (0)

/** PCIe interface - APR access control
*/
struct pmi_dev_pcie_apr_acc_ctrl_s
{
	/** Access status and control */
	IFX_uint_t status;
	/** APR Interface Lock - protect APR register changes */
	pmios_lock_t apr_lock;
};


/** Control struct for device register block access */
struct pmi_dev_reg_info_s
{
	/** register block device base address */
	IFX_uint_t reg_base_addr24;
	/** last register of these block */
	IFX_int_t reg_idx_last;
};

/** DSL GFAST PMI driver - PCIe interface data
   Provided by the PCIe Endpoint driver via a Platform device or set manualy via
   ioctl call.
*/
struct dsl_drv_pmi_pcie_if_data_s
{
	/** Platform device data version */
	IFX_uint_t vers_cntrl;
	/** Physical base address of the device */
	union pmi_addr_u u_phy_addr;
	/** Size of the physical memory range */
	IFX_uint_t phy_mem_size__byte;
	/** Virtual base address of the device */
	union pmi_addr_u u_virt_addr;
	/** Used IRQ */
	IFX_uint_t irq;
	/** PCIe vendor ID */
	IFX_uint32_t pci_vendor_id;
	/** PCIe device ID */
	IFX_uint32_t pci_device_id;
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED)
#if (DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
	/** PCIe global callback functions */
	struct dsl_drv_pmi_pcie_callbacks_v1_s pcie_cb_fct_v1;
	/** keeps the callbacks to register the PMI related functions */
	struct dsl_drv_pmi_pcie_register_cb_v1_s pcie_register_cb_v1;
#endif
#endif
};

/** DSL GFAST PMI driver - SPI interface data
   Set manualy via ioctl call.
*/
struct dsl_drv_pmi_spi_if_data_s
{
	/** Physical base address of the device */
	union pmi_addr_u u_phy_addr;
	/** Size of the physical memory range */
	IFX_uint_t phy_mem_size__byte;
	/** Virtual base address of the device */
	union pmi_addr_u u_virt_addr;

#if (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1)
#	if (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BIT_ACC)
	struct ftdi_if_s *p_ftdi_if;
#	elif (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BYTE_ACC)
	struct dsl_spi_access_s *p_spi_access_if;
#	endif
#endif
#if (DSL_PMI_SUPPORT_SPI_ACCESS_DIRECT == 1)
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev;
#endif
};

#define DRV_PMI_PCIE_IF_DATA_CNTRL__VALID	0x00000001
#define DRV_PMI_PCIE_IF_DATA_CNTRL__DRV_IOCTL	0x00000002
#define DRV_PMI_PCIE_IF_DATA_CNTRL__DRV_REMAP	0x00000004
#define DRV_PMI_PCIE_IF_DATA_CNTRL__BONDING	0x00000001


/** DSL GFAST PMI driver - PMI interface data
   - PCIe Mode: Provided by the PCIe Endpoint driver via a Platform device or
     set manualy via ioctl call.
   - FTDI Mode: set via ioctl call.
   - SPI Mode:
*/
struct dsl_drv_pmi_if_data_s
{
	/** control flags
	    - Bit[0]: Data are valid.
	    - Bit[1]: Data are set from PMI driver (user ioctl).
	    - Bit[2]: ioremap was done by the PMI driver (not by the PCIe EP).
	    - Bit[4]: bonding support
	*/
	IFX_uint_t ctrl_flags;
	/** current number of user */
	IFX_uint_t use_cnt;
	/** PCIe device interface state */
	enum dsl_pmi_device_if_cfg_state_e if_state;

	/** Address Page Register - access control (per PCIe interface) */
	struct pmi_dev_pcie_apr_acc_ctrl_s apr_acc_ctrl[PMI_DEV_APR_NUM_OF_REGS];

	/** Device register access:
	    Register block base address */
	struct pmi_dev_reg_info_s reg_info[DSL_PMI_IOCTL_DEV_REG_TYPE_LAST + 1];

#if (DSL_PMI_HAVE_PCIE_MODE == 1)
	struct dsl_drv_pmi_pcie_if_data_s pcie_if_data;
#endif

#if (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1)
	struct dsl_drv_pmi_spi_if_data_s spi_if_data;
#endif

};

struct pmi_msg_time_s
{
	IFX_time_t wr_time;
	IFX_time_t rd_time;
	IFX_time_t max_time;
	IFX_time_t min_time;

	/* count incoming msg after sending a command */
	IFX_uint32_t msg_cnt;
	/* incoming msg until ack */
	IFX_uint32_t msg_cnt_max_ack;
	/* incoming msg until timeout */
	IFX_uint32_t msg_cnt_max_tout;
	/* incoming msg until discarding delayed ack */
	IFX_uint32_t msg_cnt_max_disc;
};

/** Event data (user instance). */
struct pmi_user_cmd_data_s
{
	/** device message cmd */
	struct pmi_dev_msg_s cmd;
	/** device message ack */
	struct pmi_dev_msg_s ack;
};

/** Event data (user instance). */
struct pmi_user_evt_data_s
{
	/** user instance number */
	IFX_int_t inst_num;
	/** number of used event buffers */
	IFX_uint_t n_evt_buffers;
	/** control autonomous msg */
	IFX_uint32_t evt_cntrl;
	/** message FIFO */
	pmios_vfifo vfifo;
	/** list of open instances - next */
	struct pmi_user_evt_data_s *p_next;
	/** list of open instances - previous */
	struct pmi_user_evt_data_s *p_prev;
};

/** DSL FW: Mailbox descriptor */
struct pmi_dsl_fw_info_s
{
	/** if set, data are valid */
	IFX_int_t b_valid;

	/** page request control location */
	IFX_uint32_t h2d_page_req_cntrl_addr_pss;
	/** Host to device mailbox location (PSS address format) */
	IFX_uint32_t h2d_mb_addr_pss;
	/** Host to device mailbox size (byte) */
	IFX_uint32_t h2d_mb_size;
	/** Host to device mailbox message size (byte) */
	IFX_uint32_t h2d_mb_msg_size;

	/** page request control location
	    (not required, keep it to hold the start address) */
	IFX_uint32_t d2h_page_req_cntrl_addr_pss;
	/** Device to host mailbox location (PSS address format) */
	IFX_uint32_t d2h_mb_addr_pss;
	/** Device to host mailbox size (byte) */
	IFX_uint32_t d2h_mb_size;
	/** Device to host mailbox message size (byte) */
	IFX_uint32_t d2h_mb_msg_size;

#if (DSL_PMI_SUPPORT_DRR_ACCESS == 1)
	/** if set, data are valid */
	IFX_int_t b_drr_valid;
	/** DRR version and feature */
	IFX_uint32_t drr_ver_feat;
	/** DRR mailbox location */
	IFX_uint32_t drr_addr_pss;
#endif
};



/** Contains PCIe interface specific settings
*/
struct pmi_dev_if_pcie_s
{
	/* The message handling uses a fixed APR register
	   - the setup will be done after FW download and before dev_run state
	   - in bonding mode an additional APR is required for interrupt processing
	   - this setup musst be kept to allow external user to exchange their data
	     (see DRR feature)
	*/

	/* used APR (index) for mailbox handling */
	IFX_uint_t mbox_apr_idx;
	/* used APR value for mailbox handling */
	IFX_uint_t mbox_apr_val;

	/* APR device addr24 of the FW mailbox location
	   APR setup + memory dev addr24 */
	IFX_uint32_t fw_mbox__dev_apr_addr24;

	/* APR device addr24 of the H2D mailbox location
	   APR setup + memory dev addr24 */
	IFX_uint32_t fw_mbox_h2d__dev_apr_addr24;
	/* APR device addr24 of the H2D page request control location
	   APR setup + memory dev addr24 */
	IFX_uint32_t fw_page_req_cntrl_h2d__dev_apr_addr24;
	/* APR device addr24 of the H2D mailbox location
	   APR setup + memory dev addr24 */
	IFX_uint32_t fw_mbox_d2h__dev_apr_addr24;
};

/** Contains FTDI/SPI interface specific settings
*/
struct pmi_dev_if_spi_s
{
	/* Device addr24 of the FW mailbox location (no APR) */
	IFX_uint32_t fw_mbox__dev_addr24;

	/* Device addr24 of the H2D mailbox location (not APR) */
	IFX_uint32_t fw_mbox_h2d__dev_addr24;
	/* Device addr24 of the H2D page request control location (not APR) */
	IFX_uint32_t fw_page_req_cntrl_h2d__dev_addr24;
	/* Device addr24 of the H2D mailbox location (not APR) */
	IFX_uint32_t fw_mbox_d2h__dev_addr24;
};

/** Collects the bonding info */
struct pmi_dev_bnd_info_s
{
	/** number of the partner device */
	IFX_uint_t bnd_rdev_num;
	/** the interface bonding info */
	enum pmi_bonding_dev_type_e e_bnd_type;
	/** bonding remote partner device */
	struct dsl_pmi_dev_context_s *p_bnd_rdev;
};


/** Device Interface related data. */
struct dsl_pmi_dev_interface_s
{
	/** number of this device */
	IFX_uint8_t  device_num;
	/** device type (VRX618, VRX619, FINAX) */
	IFX_uint8_t  chip_type;
	/** chip version */
	IFX_uint8_t  chip_version;
	/** boot mode */
	IFX_uint8_t  boot_mode;
	/** Chip ID register */
	IFX_uint32_t  chip_id_reg;

	/** Interface Lock */
	pmios_lock_t if_lock;

	/** mailbox status - current outstanding ack messages */
	IFX_uint16_t mbox_status;
	IFX_uint16_t mbox_status_pad16;

	/** mailbox information */
	struct pmi_dsl_fw_info_s fw_info;

	/** the PCIe Device Interface number */
	IFX_int_t pcie_devif_num;
	/** the bonding info */
	struct pmi_dev_bnd_info_s bnd_info;
	/** points to the PMI interface data */
	struct dsl_drv_pmi_if_data_s *p_if_data;
	/** interface config state */
	enum dsl_pmi_device_if_cfg_state_e if_state;

#if (DSL_PMI_HAVE_PCIE_MODE == 1)
	/** PCIe Device interface - device mailbox access */
	struct pmi_dev_if_pcie_s dev_if_pcie;

#elif ((DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1))
	/** SPI Device interface - specific settings */
	struct pmi_dev_if_spi_s dev_if_spi;
#else
#	error "unknown Dev access mode"
#endif
};

/* forward declaration */
struct dsl_pmi_user_instance_s;

/** Global device related data */
struct dsl_pmi_dev_context_s
{
	/** device state */
	enum dsl_pmi_device_cfg_state_e dev_state;
	/** used startup mode */
	enum pmi_startup_mode_e startup_mode;
	/** used IRQ mode (passiv, activ polling or interrupts) */
	enum pmi_irq_mode_e irq_mode;

	/** Device Lock */
	pmios_lock_t dev_lock;

	/** support for select() */
	IFX_boolean_t b_evt_need_wakeup;
	/** event wakeup list */
	pmios_drv_select_queue_t evt_wakeup_list;

	/** Device Interface data */
	struct dsl_pmi_dev_interface_s dev_if;

	/** used for mailbox receive wakeup */
	IFX_boolean_t b_msg_recv_evt_need_wakeup;
	/** used for mailbox receive wakeup */
	pmios_event_t msg_recv_evt;

	/** used TAN */
	IFX_uint16_t tan;
	/** received ACK - expected CMD message ID */
	IFX_uint16_t cmd_msgid;

	/** current event TAN */
	IFX_uint16_t evt_tan;
	IFX_uint16_t evt_tan_pad;

	/** received ACK - user instance buffer */
	struct pmi_dev_msg_s *p_ackmsg_buffer;
	struct dsl_pmi_user_instance_s *p_inst_ack;

	/** received msg buffer */
	struct pmi_dev_msg_s msg_buffer;

	/** FW control - downlaod, code-swap handling */
	struct pmi_fw_cntrl_s fw_cntrl;

#if (DSL_PMI_SUPPORT_FLASH_PROGRAMMING == 1)
	/** FW Flash Loader control - file transfer to handover FW buffer */
	struct pmi_fw_fl_cntrl_s fw_fl_cntrl;
#endif

#if (DSL_PMI_SUPPORT_FW_DBG_BUF == 1)
	/** FW Debug Buffer */
	struct pmi_fw_dbg_buf_s fw_dbg_buf;
#endif

	/** Power Down control */
	IFX_uint_t pd_cntrl;

	/** msg tracer control */
	IFX_uint32_t mtrace;

	/** Active Polling - thread number */
	IFX_uint_t thr_num;

	/** IRQ number */
	IFX_uint_t irq_num;
	/** IRQ protection */
	IFX_uint_t irq_protection;

	/** first element of the list */
	IFX_boolean_t b_list_root;

	/** List of devices - for interrupt handling */
	struct dsl_pmi_dev_context_s *p_next_dev;

	/** configured open instances - event enabled */
	struct pmi_user_evt_data_s *p_evtlist_first;
	struct pmi_user_evt_data_s *p_evtlist_last;

	/** open instance - wakeup list */
	struct dsl_pmi_user_instance_s *p_wakeup_first;
	struct dsl_pmi_user_instance_s *p_wakeup_last;

#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	/** Debug Stream Device Lock */
	pmios_lock_t dbst_lock;
	/** Debug Stream Context */
	struct pmi_dbg_stream_context_s *p_dbst_ctx;
#endif

#if (DSL_PMI_SUPPORT_TFW == 1)
	/* support Transparent Forwarding (TFW) */
	/** TFW Device Lock */
	pmios_lock_t tfw_lock;
	/** TFW Context */
	struct pmi_tfw_context_s *p_tfw_ctx;
#endif

#if (DSL_PMI_SUPPORT_EVT_INSERT == 1)
	/** Event Insert Context */
	struct pmi_evt_ins_ctx_s *p_evt_ins_ctx;
#endif

#if (DSL_PMI_SUPPORT_STATISTICS == 1)
	struct dsl_pmi_ioctl_dev_statistic_s dev_statistic;
#	if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	struct dsl_pmi_dbst_dev_statistic_s dbst_dev_statistic;
#	endif
#	if (DSL_PMI_SUPPORT_TFW == 1)
	struct dsl_pmi_tfw_statistic_s tfw_statistic;
#	endif
#endif
#if (DSL_PMI_SUPPORT_MSG_TIME == 1)
	struct pmi_msg_time_s msg_tstat;
#endif

	/** open count */
	IFX_uint_t open_cnt;
	/** keep track of all open instances */
	struct dsl_pmi_user_instance_s *p_inst[DSL_PMI_MAX_OPEN];
};

/** Collects the msg protocol status and timing information
    (for testing and debugging)
*/
struct pmi_msg_prot_stat_s
{
	IFX_int_t processor_id;

	/** msg send - enter IOCTL */
	IFX_time_t ioctl_enter_ms;
	/** msg send - leave IOCTL */
	IFX_time_t ioctl_leave_ms;
	/** msg send - wait for send msg (mailbox free) */
	IFX_time_t cmd_wait_for_wr_ms;
	/** msg send - msg write (timeout, mailbox not free) */
	IFX_time_t cmd_wr_tout_ms;
	/** msg send - wait for send msg (msg written to mailbox) */
	IFX_time_t cmd_wr_ms;
	IFX_time_t cmd_wr_ms_raw;
	/** msg send - wait for ack received (wake-up) */
	IFX_time_t ack_wait_for_recv_ms;
	/** msg send - ack received (timeout - no ack) */
	IFX_time_t ack_recv_tout_ms;
	/** msg send - wait for ack received (msg available in the instance) */
	IFX_time_t ack_recv_ms;
	/** msg send - current msgid */
	IFX_uint16_t msgid;
	/** msg send - tan */
	IFX_uint16_t tan;

	/** mailbox status - before write state */
	IFX_uint16_t mb_status_wr;
};

/** Additional user instance information
   (for debugging and testing)
*/
struct dsl_pmi_user_inst_trace_s
{
	/** current user count */
	IFX_uint_t inst_use_cnt;
	/** last ioctl command */
	IFX_uint_t inst_ioctl_last;

#if (DSL_PMI_SUPPORT_INST_TRACE_EXT == 1)
	/** task pid */
	IFX_int_t inst_task_pid;
	/** task vid */
	IFX_int_t inst_task_vid;
	/** task name */
	IFX_char_t inst_task_name[32];
#endif
};

/**
   Dynamic IVE related data to handle multiple open().
   These structure contains all necessary data to handle the driver
   access per open.
*/
struct dsl_pmi_user_instance_s
{
	/** keeps the OS specific private data */
	void *p_inst_filp;

	/** instance */
	IFX_int_t instance;
	/** points to the device data struct */
	struct dsl_pmi_dev_context_s *p_device;
	/** lock the instance data */
	pmios_lock_t i_lock;

	/** used for mailbox/msg wakeup */
	IFX_boolean_t b_mbox_evt_need_wakeup;
	/** used for mailbox/msg wakeup */
	pmios_event_t mbox_evt;

	/** instance data: command message send */
	struct pmi_user_cmd_data_s cmd_data;
	/** instance data: event message handling */
	struct pmi_user_evt_data_s *p_evt_data;
#if (DSL_PMI_SUPPORT_MSG_PROT_TRACE == 1)
	/** message protocol status and timings (for debugging) */
	struct pmi_msg_prot_stat_s msg_prot_stat;
#endif

	/** list root prev */
	struct dsl_pmi_user_instance_s	*p_prev;
	/** list root next */
	struct dsl_pmi_user_instance_s	*p_next;

#if (DSL_PMI_SUPPORT_INST_TRACE == 1)
	/** instance trace information */
	struct dsl_pmi_user_inst_trace_s inst_trace;
#endif
};


/* ==========================================================================
   Global Variable Definitions
   ========================================================================== */

/** For testing - keep thread statistics
*/
struct dsl_pmi_thr_statistics_s
{
	/** max measured sleep time */
	IFX_time_t max_sleep_ms;
	/** max measured processing time */
	IFX_time_t max_process_ms;
	/** max measured loop time */
	IFX_time_t max_loop_ms;

	/** Sleep time - action pending */
	IFX_int32_t sleep_act_cnt;
	/** Sleep time - zero sleep */
	IFX_int32_t sleep_zero_cnt;
	/** Sleep time - half time sleep */
	IFX_int32_t sleep_half_cnt;
	/** Sleep time - full time sleep */
	IFX_int32_t sleep_full_cnt;
};

/**
   This struct collects the basic global config variables
*/
struct dsl_pmi_drv_global_config_s
{
	/** global debug level */
	volatile IFX_uint32_t  debug_level;
	/** global msg tracer control */
	volatile IFX_uint32_t mtrace;

	/** used number of devices (fix after first init) */
	volatile IFX_uint8_t  used_devices;

	/** OSCCFG value */
	volatile IFX_uint32_t  osccfg;
	/** force the device type to be used */
	volatile IFX_uint32_t  force_dev_type;
	/** force the run state for PSS0 and PSS1(warmstart, FW download) */
	volatile IFX_uint32_t  force_run_state;
	/** Mailbox descriptor location
	    (allows to overwrite the mailbox descriptor location) */
	volatile IFX_uint32_t mbox_desc_location;
	/** overwrite the default start address for the PSS0 controller */
	volatile IFX_uint32_t  p0_start_addr;
	/** decrement counter to protect "empty" IRQ requests form the OS */
	volatile IFX_int_t irq_protection_count;
	/** allows to overwrite the FW download control */
	volatile IFX_uint32_t  fwdl_cntrl;
	/** block the driver timeout for all "wait for responce"
	    0: timeout not blocked
	    1: timeout blocked */
	volatile IFX_uint_t  block_timeout;
	/** timeout for fw init done response */
	volatile IFX_uint_t  max_fw_init_timeout_ms;
	/** max waittime for message responce */
	volatile IFX_uint_t  msg_timeout_ms;
	/** wait time after reset command */
	volatile IFX_uint_t  reset_wait_ms;
	/** sleep time of the internal polling thread */
	volatile IFX_uint_t  poll_thr_cycle_time_ms;
	/** sleep time for timeout handling */
	volatile IFX_uint_t  sleep_cycle_time_ms;
	/** PSS selector for built in tests*/
	volatile IFX_uint_t test_pss_sel;
	/** Debug control */
	volatile IFX_uint_t dbg_control;
	/* FW directory name */
	volatile IFX_char_t fw_dir_name[DSL_PMI_FW_FILE_NAME_LEN_MAX];
	/* FW file name */
	volatile IFX_char_t fw_file_name[DSL_PMI_FW_FILE_NAME_LEN_MAX];
};

#define DSL_PMI_G_CFG_DBG_LEVEL			g_dsl_pmi_drv_global_config.debug_level
#define DSL_PMI_G_CFG_MTRACE			g_dsl_pmi_drv_global_config.mtrace
#define DSL_PMI_G_CFG_USED_DEVS			g_dsl_pmi_drv_global_config.used_devices
#define DSL_PMI_G_CFG_OSCCFG			g_dsl_pmi_drv_global_config.osccfg
#define DSL_PMI_G_CFG_FORCED_DEV_TYPE		g_dsl_pmi_drv_global_config.force_dev_type
#define DSL_PMI_G_CFG_FORCE_RUN_STATE		g_dsl_pmi_drv_global_config.force_run_state
#define DSL_PMI_G_CFG_MBOX_DESC_LOCATION	g_dsl_pmi_drv_global_config.mbox_desc_location
#define DSL_PMI_G_CFG_P0_START_ADDR		g_dsl_pmi_drv_global_config.p0_start_addr
#define DSL_PMI_G_CFG_IRQ_PROTECT_CNT		g_dsl_pmi_drv_global_config.irq_protection_count
#define DSL_PMI_G_CFG_FWDL_CNTRL		g_dsl_pmi_drv_global_config.fwdl_cntrl
#define DSL_PMI_G_CFG_BLOCK_TOUT		g_dsl_pmi_drv_global_config.block_timeout
#define DSL_PMI_G_CFG_FW_INIT_TOUT_MS		g_dsl_pmi_drv_global_config.max_fw_init_timeout_ms
#define DSL_PMI_G_CFG_MSG_TOUT_MS		g_dsl_pmi_drv_global_config.msg_timeout_ms
#define DSL_PMI_G_CFG_RESET_WAIT_MS		g_dsl_pmi_drv_global_config.reset_wait_ms
#define DSL_PMI_G_CFG_POLL_CYCLE_TIME_MS	g_dsl_pmi_drv_global_config.poll_thr_cycle_time_ms
#define DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS	g_dsl_pmi_drv_global_config.sleep_cycle_time_ms
#define DSL_PMI_G_CFG_TEST_PSS_SEL		g_dsl_pmi_drv_global_config.test_pss_sel
#define DSL_PMI_G_CFG_DBG_CONTROL		g_dsl_pmi_drv_global_config.dbg_control
#define DSL_PMI_G_CFG_FW_DIR_NAME		g_dsl_pmi_drv_global_config.fw_dir_name
#define DSL_PMI_G_CFG_FW_FILE_NAME		g_dsl_pmi_drv_global_config.fw_file_name

/* Debug Control - Trace instance PID is set */
#define PMI_G_CFG_DBG_CONTROL_INST_PID_ISSET \
	((DSL_PMI_G_CFG_DBG_CONTROL & DSL_PMI_DEBUG_CONTROL_INST_PID) ? 1 : 0)
/* Debug Control - Trace instance task name is set */
#define PMI_G_CFG_DBG_CONTROL_INST_TNAME_ISSET \
	((DSL_PMI_G_CFG_DBG_CONTROL & DSL_PMI_DEBUG_CONTROL_INST_TNAME) ? 1 : 0)
/* Debug Control - function trace flag is set */
#define PMI_G_CFG_DBG_CONTROL_FCT_TRACE_ISSET \
	((DSL_PMI_G_CFG_DBG_CONTROL & DSL_PMI_DEBUG_CONTROL_FCT_TRACE) ? 1 : 0)


/** ICB configuration (Bonding)
*/
struct dsl_pmi_drv_icb_cfg_s
{
	/** ICB: setup control */
	unsigned int icb_cntrl;
	/** ICB: ICB link up timeout [ms] */
	unsigned int icb_link_up_timeout_ms;

	/** ICB: TX delay [ps] */
	unsigned int icb_tx_delay_ps;
	/** ICB: RX delay [ps] */
	unsigned int icb_rx_delay_ps;

	/** PCDU TX K Value */
	unsigned int pcdu_tx_kval;
	/** PCDU TX K Value */
	unsigned int pcdu_tx_mreq;
	/** PCDU TX M Blank */
	unsigned int pcdu_tx_mblk;
	/** PCDU TX Delay Length */
	unsigned int pcdu_tx_dellen;

	/** PCDU RX K Value */
	unsigned int pcdu_rx_kval;
	/** PCDU RX K Value */
	unsigned int pcdu_rx_mreq;
	/** PCDU RX M Blank */
	unsigned int pcdu_rx_mblk;
	/** PCDU RX Delay Length */
	unsigned int pcdu_rx_dellen;
};

#define DSL_PMI_G_CFG_ICB_CNTRL		g_dsl_pmi_drv_icb_cfg.icb_cntrl
#define DSL_PMI_G_CFG_ICB_LINK_UP_TO	g_dsl_pmi_drv_icb_cfg.icb_link_up_timeout_ms
#define DSL_PMI_G_CFG_ICB_TX_DELAY	g_dsl_pmi_drv_icb_cfg.icb_tx_delay_ps
#define DSL_PMI_G_CFG_ICB_RX_DELAY	g_dsl_pmi_drv_icb_cfg.icb_rx_delay_ps
#define DSL_PMI_G_CFG_ICB_TX_KVAL	g_dsl_pmi_drv_icb_cfg.pcdu_tx_kval
#define DSL_PMI_G_CFG_ICB_TX_MREQ	g_dsl_pmi_drv_icb_cfg.pcdu_tx_mreq
#define DSL_PMI_G_CFG_ICB_TX_MBLK	g_dsl_pmi_drv_icb_cfg.pcdu_tx_mblk
#define DSL_PMI_G_CFG_ICB_TX_DELLEN	g_dsl_pmi_drv_icb_cfg.pcdu_tx_dellen
#define DSL_PMI_G_CFG_ICB_RX_KVAL	g_dsl_pmi_drv_icb_cfg.pcdu_rx_kval
#define DSL_PMI_G_CFG_ICB_RX_MREQ	g_dsl_pmi_drv_icb_cfg.pcdu_rx_mreq
#define DSL_PMI_G_CFG_ICB_RX_MBLK	g_dsl_pmi_drv_icb_cfg.pcdu_rx_mblk
#define DSL_PMI_G_CFG_ICB_RX_DELLEN	g_dsl_pmi_drv_icb_cfg.pcdu_rx_dellen


/* Skip ICB Link setup TX delay config write */
#define PMI_G_CFG_ICB_CNTRL_TX_DEL_WR_SKIP_ISSET \
	((DSL_PMI_G_CFG_ICB_CNTRL & FIO_DSL_PMI_ICB_CNTRL_TX_DEL_CFG_WR_SKIP) ? 1 : 0)
/* Skip ICB Link setup TX delay config write */
#define PMI_G_CFG_ICB_CNTRL_RX_DEL_WR_SKIP_ISSET \
	((DSL_PMI_G_CFG_ICB_CNTRL & FIO_DSL_PMI_ICB_CNTRL_RX_DEL_CFG_WR_SKIP) ? 1 : 0)
/* Skip ICB Link setup clock enable */
#define PMI_G_CFG_ICB_CNTRL_CLK_ENABLE_SKIP_ISSET \
	((DSL_PMI_G_CFG_ICB_CNTRL & FIO_DSL_PMI_ICB_CNTRL_CLK_ENABLE_SKIP) ? 1 : 0)
/* Skip FCSI reset */
#define PMI_G_CFG_ICB_CNTRL_FCSI_RST_SKIP_ISSET \
	((DSL_PMI_G_CFG_ICB_CNTRL & FIO_DSL_PMI_ICB_CNTRL_FCSI_RST_SKIP) ? 1 : 0)
/* Skip Slave reset */
#define PMI_G_CFG_ICB_CNTRL_SLAVE_RST_SKIP_ISSET \
	((DSL_PMI_G_CFG_ICB_CNTRL & FIO_DSL_PMI_ICB_CNTRL_SLAVE_RST_SKIP) ? 1 : 0)

/* Ignore Link-Up check - mark ICB link as up on master side */
#define PMI_G_CFG_ICB_CNTRL_FORCE_UP_ISSET \
	((DSL_PMI_G_CFG_ICB_CNTRL & FIO_DSL_PMI_ICB_CNTRL_FORCE_ICB_LINK_UP) ? 1 : 0)
/* HW config: FCSI clock setup - select parallel termination (internal/external) */
#define PMI_G_CFG_ICB_CNTRL_INT_TERM_ISSET \
	((DSL_PMI_G_CFG_ICB_CNTRL & FIO_DSL_PMI_ICB_CNTRL_CLK_INT_TERM) ? 1 : 0)

/* ==========================================================================
   Exports
   ========================================================================== */

extern const char g_dsl_pmi_drv_whatversion[];

extern volatile IFX_int_t g_dsl_pmi_exit_activ;
extern IFX_int_t g_dsl_pmi_drv_config_locked;
extern struct dsl_drv_pmi_if_data_s g_dsl_pmi_if_data[];
extern struct dsl_pmi_dev_context_s *p_dsl_pmi_drv_dev_context[];
extern struct dsl_pmi_drv_global_config_s g_dsl_pmi_drv_global_config;
extern struct dsl_pmi_drv_icb_cfg_s g_dsl_pmi_drv_icb_cfg;
extern struct dsl_pmi_user_instance_s *p_dsl_pmi_drv_internal_inst_therm[];

#if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
extern volatile struct dsl_pmi_thr_statistics_s g_dsl_pmi_thr_statistics[];
#endif

PMI_PRN_MODULE_DECL(PMI);
PMI_PRN_MODULE_DECL(PMI_PCIE_ACC);
PMI_PRN_MODULE_DECL(PMI_REG);



/**
   Tranform 32Bit PSS --> Device24 address

\param
   pss_addr32  PSS 32 bit address to be tranformed to 24 bit device addr.

\return
   24 bit device address.
*/
extern IFX_uint32_t drv_pmi_addr_pss_to_dev24(
	IFX_uint32_t pss_addr32);

/**
   Tranform Device24 --> 32Bit PSS address
\param
   dev_addr24  device 24 bit address to be tranformed to 32 bit PSS addr.

\return
   32 bit PSS address.

*/
extern IFX_uint32_t drv_pmi_addr_dev24_to_pss(
	IFX_uint32_t dev_addr24);


/**
   Tranform device register --> 32Bit PSS address

\param
   p_device device context data.
\param
   e_reg_type  selects the register block (reg type).
\param
   reg_idx  selects the register with the selected register block.

\return
   valid: 32 bit PSS address.
   invalid: \ref PMI_PSS_ADDR_INVALID

*/
extern IFX_uint32_t drv_pmi_addr_reg_to_pss(
	struct dsl_pmi_dev_context_s *p_device,
	enum dsl_pmi_device_reg_type_e e_reg_type,
	IFX_uint_t reg_idx);

/**
   Get the driver global config lock.

\return
   0 global config locked.
   < 0 error occured.
*/
extern IFX_int_t drv_pmi_cfg_lock_get(void);

/**
   Release the driver global config lock.

\return
   0 global config unlocked.
   < 0 error occured.
*/
extern IFX_int_t drv_pmi_cfg_lock_release(void);

/**
   Set the driver debug levels

   Here we differ between "Log" and "Trace" printouts.
   - Log: used for printouts done out form interrupt context.
   - Trace: used for printouts done out from user context.

   Printout-Modules:
   - Common:  0x000000LT
   - MEI Acc: 0x0000LT00
   - MEI Reg: 0x00LT0000

\param
   all_levels collection of all Printout-Modules.

\return
   0 setup done
   < 0 error occured, already set or invalid number of devices.
*/
extern IFX_void_t drv_pmi_dbglevel_set(
	IFX_uint32_t prn_modules);

/**
   Get the driver debug levels

   Here we differ between "Log" and "Trace" printouts.
   - Log: used for printouts done out form interrupt context.
   - Trace: used for printouts done out from user context.

\return
   Collection of all Printout-Modules:
   - Common:  0x000000LT
   - MEI Acc: 0x0000LT00
   - MEI Reg: 0x00LT0000
*/
extern IFX_uint32_t drv_pmi_dbglevel_get(void);

/**
	Get the current thermal zone temperature

\return
	Current thermal zone temperature
*/
extern IFX_int_t drv_pmi_thermal_zone_temperature_get(
	IFX_uint8_t dev_num,
	IFX_int_t *p_temperature);

/**
   Initialize the driver config and setup data.

\param
   debug_level used debug level.

\return
   0 success
   < 0 error occured.
*/
extern IFX_int_t drv_pmi_set_startup_params(
	IFX_uint32_t debug_level);

/**
   Initialize the driver config and setup data.

\return
   0 success
   < 0 error occured.

\remarks
   Once at module init.
*/
extern IFX_int_t drv_pmi_basic_data_init(void);

/**
   Release the driver config and setup data.

\return
   0 success
   < 0 error occured.

\remarks
   Once at module exit.
*/
extern IFX_int_t drv_pmi_basic_data_release(void);

/**
   Reserve the global transfere buffer.

\param
   pp_buf returns the pointer to the internal buffer.
\param
   p_size_byte returns the size of the internal buffer.

\return
   0 success, buffer can be used.
   < 0 error occured.

\remarks
   For data transfere (MDI Debug, MEM Access, DL) a internal buffer will be used.
   The buffer will be protected while usage (don't forget to free it again)
*/
extern IFX_int_t drv_pmi_gtrans_buffer_lock(
	IFX_uint8_t **pp_buf,
	IFX_uint_t *p_size_byte);

/**
   Release the global transfere buffer.

\param
   pp_buf returns the pointer to the internal buffer.

\return
   0 success
   < 0 error occured.
*/
extern IFX_int_t drv_pmi_gtrans_buffer_release(
	IFX_uint8_t **pp_buf);

/**
   Delete and free the device control structure.

\param
   dev_num device number.

\return
   0 delete devices successful.
   -1 error for device delete.
*/
extern IFX_int_t drv_pmi_device_delete(
	IFX_uint8_t dev_num);

/**
   Create an user instance context.

\param
   pp_instance return pointer.
\param
   dev_num device number.

\return
   0 create devices successful.
   -1 error for device create.
*/
extern IFX_int_t drv_pmi_instance_open(
	struct dsl_pmi_user_instance_s **pp_instance,
	IFX_uint8_t dev_num);

/**
   Delete an user instance.

\param
   pp_instance return pointer.

\return
   0 create devices successful.
   -1 error for device create.
*/
extern IFX_int_t drv_pmi_instance_close(
	struct dsl_pmi_user_instance_s **pp_instance);

/**
   Check the given command aginst the current driver state.

\param
   p_instance user instance context data
\param
   cmd ioctl command to be checked
\param
   p_fio_args user ioctl arguments

\return
   0 if the cmd allowed in the current state
   -1 cmd not allowed in the current state.
*/
extern IFX_int_t drv_pmi_fio_driver_state_check(
	struct dsl_pmi_user_instance_s *p_instance,
	unsigned int cmd,
	union dsl_pmi_ioctl_args_u *p_fio_args);


/**
   Set the PCIe interface Data for the given PCIe interface
   (for testing and bringup)

\param
   p_device device context data.
\param
   p_args PCIe interface data.

\return
   0 setup done
   < 0 error occured, already set or invalid PCIe Device ID.
*/
extern IFX_int_t drv_pmi_pcie_if_data_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_pcie_if_data_set_s *p_args);

/**
   Returns the PCIe interface Data

\param
   p_device device context data.
\param
   p_args PCIe interface data.

\return
   0 setup done
   < 0 error occured.
*/
extern IFX_int_t drv_pmi_pcie_if_data_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_pcie_if_data_get_s *p_args);

/**
   Set the driver configuration
   - number of used devices
   - mark the config as "locked"

\param
   p_device device context data.
\param
   n_used_devs number of used devices to set.

\return
   0 setup done
   < 0 error occured, already set or invalid number of devices.
*/
extern IFX_int_t drv_pmi_driver_config_set(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint8_t n_used_devs);

/**
   Returs the current driver configuration
   - number of used devices

\param
   p_drv_cfg points to the return data struct.

\return
   none
*/
extern IFX_void_t drv_pmi_driver_config_get(
	struct dsl_pmi_ioctl_drv_config_get_s *p_drv_cfg);

/**
   Returns the device status

\param
   p_device device context data.
\param
   p_args device config user data.

\return
   0 setup done
   < 0 error occured, already set or physical device not detected.
*/
extern IFX_int_t drv_pmi_dev_status_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_status_s *p_args);

/**
   Get the PSS status

\param
   p_device device context data.
\param
   p_args device returns the PSS status information.

\return
   0 setup done
   < 0 error occured
*/
extern IFX_int_t drv_pmi_pss_status_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_pss_status_s *p_args);

/**
   Returns the device instance status

\param
   p_instance  user instance context data.
\param
   p_device device context data.
\param
   p_args device instance status.
\param
   b_cpy_local  internal call (don't copy to user).

\return
   0 setup done
   < 0 error occured, already set or physical device not detected.
*/
extern IFX_int_t drv_pmi_dev_inst_status_get(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_inst_status_s *p_args,
	IFX_boolean_t b_cpy_local);

/**
   Set the device configuration (PCIe Mode)
   - physical baseaddress
   - irq
   ==> detect the physical device.

\param
   p_device device context data.
\param
   p_args device config user arguments.

\return
   0 setup done
   < 0 error occured, already set or physical device not detected.
*/
extern IFX_int_t drv_pmi_dev_config_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_config_s *p_args);

/**
   Returns the device configuration (PCIe Mode)

\param
   p_device device context data.
\param
   p_args device config user data.

\return
   0 setup done
   < 0 error occured, already set or physical device not detected.
*/
extern IFX_int_t drv_pmi_dev_config_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_config_s *p_args);

/**
   Update the driver state of the given device
   - check APR setup:
     - release/get lock,
     - set APR value (fix, from FW info block)
   - update the device state

\param
   p_device device context data.
\param
   e_new_cfg_state new device config state.

\return
   0 setup done
   < 0 error occured, already set or physical device not detected.
*/
extern IFX_int_t drv_pmi_dev_config_state_set(
	struct dsl_pmi_dev_context_s *p_device,
	enum dsl_pmi_device_cfg_state_e e_new_cfg_state);

/**
   Set the device control settings
   - Msg Tracer

\param
   p_device device context data.
\param
   p_args device control user data.

\return
   0 setup done
   < 0 error occured
*/
extern IFX_int_t drv_pmi_dev_control_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_control_s *p_args);

/**
   Return the device control settings
   - Msg Tracer

\param
   p_device device context data.
\param
   p_args device control user data.

\return
   0 setup done
   < 0 error occured
*/
extern IFX_int_t drv_pmi_dev_control_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_control_s *p_args);

/**
   Trigger a warmstart
   - check if the device is already up and running
   - update driver state according to the device run-state.

\param
   p_device device context data.
\param
   p_args device returns the reached device state.

\return
   0 setup done
   < 0 error occured
*/
extern IFX_int_t drv_pmi_dev_warmstart(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_warmstart_s *p_args);

/** Calculate the register settings out from the given time delay [ps]
   and setup the values
\param
   b_rx_sel selects TX (0) or RX (1) setup
\param
   icb_del_ps ICB delay value (range 0 - 3500 ps)

\return
   0 setup done
   < 0 error occured
*/
extern IFX_int_t drv_pmi_icb_del_ps_calc_set(
	IFX_int_t b_rx_sel,
	IFX_int_t icb_del_ps);

/** Calculate the delay [ps] out from the register settings
   and setup the values
\param
   b_rx_sel selects TX (0) or RX (1) setup
\param
   k_val given register k value
\param
   m_val given register m value
\param
   blank given register blank value

\return
   0 setup done
   < 0 error occured
*/
IFX_int_t drv_pmi_icb_del_reg_calc_set(
	IFX_int_t b_rx_sel,
	IFX_uint_t k_val,
	IFX_uint_t m_val,
	IFX_uint_t blank);

/**
   Setup the Inter Chip Bus (ICB) configuration
   - calculate the register settings out from the given delays
   - if set update the RX/TX Delay settings on the device

\param
   p_instance user instance context data.
\param
   p_args contains the ICB settings.

\return
   0 setup done
   < 0 error occured
*/
extern IFX_int_t drv_pmi_glb_config_icb_set(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_ioctl_icb_config_s *p_args);

/**
   Returns the Inter Chip Bus (ICB) configuration

\remarks
   The calculated register settings can be read via the sys-fs

\param
   p_args returns the ICB settings.

\return
   0 setup done
   < 0 error occured
*/
extern IFX_int_t drv_pmi_glb_config_icb_get(
	struct dsl_pmi_ioctl_icb_config_s *p_args);

/** ICB Link Status Get

\remarks
   Bonding Master: check ICB link status

\param
   p_device  device context data.
\param
   p_icb_link_status  returns the detailed TX/RX link status [optional]

\return
   0 link down
   1 link up
   < 0 error occured.
*/
IFX_int_t drv_pmi_icb_link_status_get(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t *p_icb_link_status);

/** ICB Link Setup control - setup clock delays */
#define DRV_PMI_ICB_LINK_ENABLE_CLK_DELAY_SET	0x00000001
/** ICB Link Setup control - enable ICB clock */
#define DRV_PMI_ICB_LINK_ENABLE_CLK_ENABLE	0x00000002
/** ICB Link Setup control - ICB Slave reset (GPIO) */
#define DRV_PMI_ICB_LINK_ENABLE_SLAVE_RST	0x00000004

/** ICB Link Setup control - ICB Slave reset (GPIO) */
#define DRV_PMI_ICB_LINK_ENABLE_SLAVE_RST_ACT	0x00000010
/** ICB Link Setup control - ICB Slave reset (GPIO) */
#define DRV_PMI_ICB_LINK_ENABLE_SLAVE_RST_DEACT	0x00000020


/** ICB Link Setup control

\remarks
    Bonding Master:
    - set clock delays
    - enable ICB clock

\param
   p_device device context data.
\param
   link_enable_ctrl operation mask
   - 0x1: setup clock delays
   - 0x2: enable ICB clock

\return
   0 success
   < 0 error occured.
*/
extern IFX_int_t drv_pmi_icb_link_control(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t link_enable_ctrl);

/** ICB Address Config (IAC) setup

\remarks
   Bonding master: setup the address decoding to access the slave device.
   (Read modify write)

\param
   p_device device context data.
\param
   iac_val IAC config
   - enable bonding
   - ICB Adress Phase
\param
   iac_mask setup mask

\return
   0 success
   < 0 error occured.
*/
extern IFX_int_t drv_pmi_icb_address_cfg(
	struct dsl_pmi_dev_context_s *p_device,
	const IFX_uint32_t iac_val,
	const IFX_uint32_t iac_mask);

/** Bonding Slave - setup ICB address decoding

\param
   p_device device context data.

\return
   0 status returned
   < 0 error occured.
*/
extern IFX_int_t drv_pmi_bnd_slave_icb_addr_setup(
	struct dsl_pmi_dev_context_s *p_device);

/**
   Bonding/ICB status get

\param
   p_device device context data.
\param
   p_args ioctl user args.

\return
   0 status returned
   < 0 error occured.
*/
extern IFX_int_t drv_pmi_icb_status_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_icb_status_s *p_args);

/**
   Setup / update the autonomous message handling.
   There are 2 kinds of messages
   - device messages (evt, nfc, debug)
   - driver messages, generated by the driver

\param
   p_instance user instance context data.
\param
   p_args autonoums message user data.

\return
   0 setup done
   < 0 error occured, config error, mem alloc.
*/
extern IFX_int_t drv_pmi_dev_automsg_set(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_ioctl_dev_auto_msg_ctrl_s *p_args);

/**
   Returns the autonomous message handling settings.
   There are 2 kinds of messages
   - device messages (evt, nfc, debug)
   - driver messages, generated by the driver

\param
   p_instance user instance context data.
\param
   p_args autonoums message user data.

\return
   0 setup done
   < 0 error occured, config error.
*/
extern IFX_int_t drv_pmi_dev_automsg_get(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_ioctl_dev_auto_msg_ctrl_s *p_args);

/**
   Returns the device event status

\param
   p_device device context data.
\param
   p_args device event status.
\param
   b_cpy_local  internal call (don't copy to user).

\return
   0 setup done
   < 0 error occured, already set or physical device not detected.
*/
extern IFX_int_t drv_pmi_dev_evt_status_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_evt_status_s *p_args,
	IFX_boolean_t b_cpy_local);

/**
   Power down the selected device.

\param
   p_dev_mask device mask, each bit represents a device (bit 0 = device 0).
\param
   pd_cntrl specifies power down level.

\return
   0 success, all selected devices have been reset and powered down,
      \ref p_dev_mask will be zero.
   < 0 error occured, \ref p_dev_mask contains those devices where
      the operation failed.
*/
extern IFX_int_t drv_pmi_dev_power_down(
	IFX_uint32_t *p_dev_mask,
	IFX_uint_t pd_cntrl);

/**
   MDI Debug Write

\param
   p_device device context data.
\param
   p_args ioctl user args.

\return
   >0 number of written units (32 bit)
   < 0 error occured.

\remarks
   For data > 1 use the internal transfere buffer.
*/
extern IFX_int_t drv_pmi_dev_mdidbg_write(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_mdi_dbg_s *p_args);

/**
   MDI Debug Read.

\param
   p_device device context data.
\param
   p_args ioctl user args.

\return
   >0 number of read units (32 bit)
   < 0 error occured.

\remarks
   For data > 1 use the internal transfere buffer.
*/
extern IFX_int_t drv_pmi_dev_mdidbg_read(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_mdi_dbg_s *p_args);

/**
   Device Mem Write

\param
   p_device device context data.
\param
   b_io_access device access via IO 32 access functions.
\param
   p_args ioctl user args.

\return
   >0 number of written units (32 bit)
   < 0 error occured.

\remarks
   For data > 1 use the internal transfere buffer.
*/
extern IFX_int_t drv_pmi_dev_mem_write(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_int_t b_io_access,
	struct dsl_pmi_ioctl_dev_mem_access_s *p_args);

/**
   Device Mem Read.

\param
   p_device device context data.
\param
   b_io_access device access via IO 32 access functions.
\param
   p_args ioctl user args.

\return
   >0 number of read units (32 bit)
   < 0 error occured.

\remarks
   For data > 1 use the internal transfere buffer.
*/
extern IFX_int_t drv_pmi_dev_mem_read(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_int_t b_io_access,
	struct dsl_pmi_ioctl_dev_mem_access_s *p_args);

/**
   Device FLASH Mem Read.

\param
   p_device device context data.
\param
   p_args ioctl user args.

\return
   >0 number of read units (32 bit)
   < 0 error occured.

\remarks
   Use the internal transfere buffer.
*/
extern IFX_int_t drv_pmi_dev_flash_mem_read(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_mem_access_s *p_args);


/**
   Reset the selected device.

\param
   p_dev_mask device mask, each bit represents a device (bit 0 = device 0).
              return value: after a successful reset the bit will be cleared.
\param
   resetcmd reset command (activate, deactivate, reset(act, deact)).

\return
   0 success, all selected devices have been resetted, \ref p_dev_mask will be zero.
   < 0 error occured, \ref p_dev_mask contains those devices where the operation failed.
*/
extern IFX_int_t drv_pmi_dev_reset(
	IFX_uint32_t *p_dev_mask,
	IFX_uint_t rst_cntrl,
	enum dsl_pmi_ioctl_reset_mode_e e_rst_cmd);


/**
   Read a message
   - Check for ACK Msg (previous command)

\param
   p_instance  user instance context data.
\param
   p_ioctl_ack  points to the ioctl ack buffer
\param
   b_cpy_local  internal message send (don't copy to user).

\return
   0 Success
   < 0 error occured.
*/
extern IFX_int_t drv_pmi_ack_msg_read(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_ioctl_dev_message_s *p_ioctl_ack,
	IFX_boolean_t b_cpy_local);

/**
   Write a given device message to the device

\param
   p_instance  user instance context data
\param
   p_ioctl_cmd  points to the device message data.
\param
   b_cpy_local  internal message send (don't copy to user).

\return
   0 success
   < 0 error occured.
*/
extern IFX_int_t drv_pmi_cmd_msg_write(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_ioctl_dev_message_s *p_ioctl_cmd,
	IFX_boolean_t b_cpy_local);

/**
   Write a given device message to the device and wait for the ack.

\param
   p_instance user instance context data
\param
   p_ioctl_cmd points to the device cmd message data.
\param
   p_ioctl_ack points to the device ack message data.
\param
   b_msg_payl_local the payload buffer is local (don't copy from/to user)

\return
   0 success
   < 0 error occured.
*/
extern IFX_int_t drv_pmi_usr_msg_send(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_ioctl_dev_message_s *p_ioctl_cmd,
	struct dsl_pmi_ioctl_dev_message_s *p_ioctl_ack,
	IFX_boolean_t b_msg_payl_local);


/**
   Read an event message from the instance FIFO

\param
   p_instance user instance context data.
\param
   p_ioctl_msg points to the device message data.

\return
   = 0 no message available.
   > 0 payload length of the event message.
   < 0 error occured.
*/
extern IFX_int_t drv_pmi_evt_msg_read(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_ioctl_dev_message_s *p_ioctl_msg);

/**
   Firmware download.
   - Check state and reset the device.
   - Upload the images (depends on boot mode)
   - Start the device

\param
   dl_cntrl  control flags for the FW download
      0x01 skip CRC check
      0x01 skip device reset
      0x10 show FW header
\param
   p_dev_mask device mask, each bit represents a device (bit 0 = device 0).
              return value: after a successful download the bit will be cleared.
\param
   p_fw_image_data firmware image data.
\param
   fw_image_size_byte firmware image size.
\param
   p_flash_fw_image_data image data of flash firmware file
\param
   flash_fw_image_size_byte image size of flash firmware file
\param
	p_fw_file_name firmware file name

\remarks
   Existance of flash firmware image indicates FLASH boot mode.
	Non-existance of firmware image (NULL) indicates use of the firmware file
		name and FW load via the Kernel API (request_firmware()).

\return
   0 success
   < 0 error occured.
*/
extern IFX_int_t drv_pmi_fw_download(
	IFX_uint_t dl_cntrl,
	IFX_uint32_t *p_dev_mask,
	IFX_uint8_t *p_fw_image_data,
	IFX_uint_t fw_image_size_byte,
	IFX_uint8_t *p_flash_fw_image_data,
	IFX_uint_t flash_fw_image_size_byte,
	IFX_char_t *p_fw_file_name);

/**
	Firmware buffer allocate.

\param
	dev_num device number
\param
	mem_size_byte  size of the memory to by allocated
\param
	pp_fw_buf  points to the allocated memory

\return
	0: success
	<0: error
*/
IFX_int_t dsl_pmi_fw_img_buffer_alloc(
	const IFX_uint8_t dev_num,
	const IFX_uint_t mem_size_byte,
	IFX_uint8_t **pp_fw_buf);

#if (DSL_PMI_SUPPORT_MEMORY_PROTECTION == 1)
/** Memory allocations may need 4K alignment */
#define DSL_PMI_ROUNDUP4K(MEMSIZE) (MEMSIZE + 0x1000 - (MEMSIZE & 0xFFF))

/**
	Firmware buffer protect.

\param
	dev_num device number.
\param
	pp_fw_buf  points to the buffer to be protected
\param
	mem_size_byte  size of the buffer memory

\return
	0: success
	<0: error
*/
IFX_int_t dsl_pmi_fw_img_buffer_protect(
	const IFX_uint8_t dev_num,
	IFX_uint8_t **pp_fw_buf,
	const IFX_uint_t mem_size_byte);
#endif

/**
	Firmware buffer free.

\param
	dev_num device number.
\param
	pp_fw_buf  points to the allocated memory
\param
	fw_buf_size_byte  size of the memory to by freed

\return
	none
*/
IFX_void_t dsl_pmi_fw_img_buffer_free(
	const IFX_uint8_t dev_num,
	IFX_uint8_t **pp_fw_buf,
	IFX_uint_t fw_buf_size_byte);

/**
	Firmware file load.

\param
	dev_num  device number
\param
	p_dir_name  points to the directory name
\param
	p_file_name  points to the file name
\param
	fullname_len  length of the full name buffer
\param
	p_full_name  buffer to keep the full file name
\param
	p_data_size_byte  returns the number of loaded data [byte]
\param
	pp_buf  points to the loaded data

\remarks
	This function is OS specific and must be implemented as part of the
	PMI Driver OS layer.

\return
	0: success
	<0: error
*/
extern IFX_int_t dsl_pmi_fw_file_load(
	const IFX_uint8_t dev_num,
	const IFX_char_t *p_dir_name,
	const IFX_char_t *p_file_name,
	const IFX_uint_t fullname_len,
	IFX_char_t *p_full_name,
	IFX_uint_t *p_data_size_byte,
	IFX_uint8_t **pp_data);

/**
   Poll for interrupts (passiv polling).

\param
   p_device_list  list of IVE device data

\return
   Number of processed interrupts for this device
*/
extern IFX_int_t drv_pmi_process_irq_poll_passiv(void);

/**
   Stop IVE IRQ poll thread (active IRQ polling).

\param
   thr_num number of this thread.

\return
   0 stop of all IRQ poll thread successful.
   < 0 error occured.
*/
extern IFX_int_t drv_pmi_irqpoll_thr_stop(
	IFX_int_t thr_num);


/**
   Stop PMI IRQ poll thread (active IRQ polling).
   Trigger a shutdown at first (give the thread a chance for cleanup)
   If the shutdown fails trigger a delete

\param
   thr_num number of this thread.

\return
   0 stop of all IRQ poll thread successful.
   < 0 error occured.
*/
extern IFX_int_t drv_pmi_irqpoll_thr_shutdown(
	IFX_int_t thr_num);

/**
   Handles interrupts on IRQ level (multiple IVE chips can be assigned).

\param
   p_device_list  list of IVE device data

\return
   Number of processed interrupts for this device
*/
extern IFX_int_t drv_pmi_process_irq_isr(
	struct dsl_pmi_dev_context_s *p_device_list);



/** Insert the message direct to the user FIFO (no processing) */
#define DRV_PMI_DBG_EVT_INS_CTRL_NO_PROCESS	0
/** Insert the message and do the driver event processing */
#define DRV_PMI_DBG_EVT_INS_CTRL_PROCESS	1

/** For testing - allows to insert a event message
    (see: \ref DSL_PMI_SUPPORT_EVT_INSERT


\param
   p_device device context data.
\param
   p_evt_msg points to the event message to insert.
\param
   ins_ctrl insert control, see
      \ref DRV_PMI_DBG_EVT_INS_CTRL_NO_PROCESS
      \ref DRV_PMI_DBG_EVT_INS_CTRL_PROCESS

\return
   0: if insert was done successful
   <0: error occured.
*/
extern IFX_int_t drv_pmi_dbg_evt_ins_insert(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_evt_msg,
	IFX_uint_t ins_ctrl);

/** Map a return code from a callback function call to the PMI local code

\param
   dp_ret  return code from the callback function call.
\param
   retval  default return value for undefined dp_ret error codes

*/
extern IFX_int_t drv_pmi_cb_acc_ret_code_map(
	const IFX_int_t dp_ret,
	const IFX_int_t retval);

/** Map a return code from a DRR callback function call to the PMI local code

\param
   drr_ret  return code from the callback function call.
\param
   retval  default return value for undefined dp_ret error codes

*/
extern IFX_int_t drv_pmi_cb_drr_acc_ret_code_map(
	const IFX_int_t drr_ret,
	const IFX_int_t retval);

/**
   Register the additional devices after config is locked.

\remarks
   This function is OS specific and must be implemented as part of the PMI Driver OS layer.

\param
   n_devices number of devices.

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t dsl_pmi_register_devices(
	IFX_uint8_t n_used_devs);


/**
   Register the additional devices after config is locked.

\remarks
   This function is OS specific and must be implemented as part of the PMI Driver OS layer.

\param
   n_devices number of devices.

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t dsl_pmi_register_isr(
	IFX_uint_t irq_num,
	struct dsl_pmi_dev_context_s *p_device);


/* === Datapath Driver Access =========================
   To control the datapath the PMI driver get the posibillity to access the
   Datapath driver.
   - Both the PMI and the Datapath driver are using the same PCIe IF. The PCIe IF
     number is used for identification on both sides.
   - For access the datapath driver the corresponding wrapper functions of the
     PCIe EP driver are used (callback functions received from the platform device).
   - The datapath driver must registered the access functions within the PCIe EP
     driver to fill the wrapper functions.
*/


/**
   Datapath Driver Access - get the current config state.

\remarks
   -
\param
   p_device  device context data.
\param
   p_dp_dev_cfg_state  returns the datapath config state.

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_dp_dev_cfg_state_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dp_dev_cfg_state_s *p_dp_dev_cfg_state);

/**
   Datapath Driver Access - set the datapath driver config state.

\remarks
   Therefore the xDSL/G.Fast FW must have been loaded (OSCCFG required)
   - Only allowed if the PMI device is in "Operation" state (6)
   - If bonding is used only allowed on the master device.

\param
   p_device  device context data.
\param
   p_dp_dev_cfg_state  contains the new datapath config state.

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_dp_dev_cfg_state_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dp_dev_cfg_state_s *p_dp_dev_cfg_state);

/**
   Datapath Driver Access - get the showtime configuration from the datapath driver.

\remarks
   Only if the PMI device is in "Operation" state (6) showtime is possible.

\param
   p_device  device context data.
\param
   p_dp_showtime_cfg  returns the showtime configuration from the datapath drv.

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_dp_showtime_state_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dp_showtime_cfg_s *p_dp_showtime_cfg);


/**
   Datapath Driver Access - set the showtime configuration within the datapath driver.

\remarks
   Only if the PMI device is in "Operation" state (6) showtime is possible.

\param
   p_device  device context data.
\param
   p_dp_showtime_cfg  contains the showtime configuration.

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_dp_showtime_state_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dp_showtime_cfg_s *p_dp_showtime_cfg);


/**
   Datapath Driver Access - returns the host descriptor counter for RX/TX IN/OUT.

\remarks
   Only possible if the PMI device is in "Operation" state (6)

\param
   p_device  device context data.
\param
   p_dp_host_desc_cnt  returns the host descriptor counters.

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_dp_hd_cnt_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dp_host_desc_cnt_s *p_dp_host_desc_cnt);

/**
   Datapath Driver Access - returns the activation counter.

\remarks
   Only possible if the PMI device is in "Operation" state (6)

\param
   p_device  device context data.
\param
   p_dp_activation_cnt  returns the activation counters.

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_dp_act_cnt_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dp_activation_cnt_s *p_dp_activation_cnt);

/**
   Datapath Driver Access - traffic control (shutdown).

\remarks
   Only possible if the PMI device is in "Operation" state (6) an the
   datapath driver in run state.

\param
   p_device  device context data.
\param
   p_dp_traffic_ctrl  provides the shutdown operation and returns the result.

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_dp_traffic_ctrl(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dp_traffic_ctrl_s *p_dp_traffic_ctrl);

/**
   Datapath Driver Access - trigger a TC mode switch.
   The TC mode related setup is configured down and configured up again
   with the new TC mode.

\remarks
   - If bonding is used only allowed on the master device.

\param
   p_device  device context data.
\param
   p_dp_dev_cfg_state  contains the new TC mode.

\return
   = 0 if success, current datapath driver operation state and TC mode
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_dp_dev_tc_mode_switch(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dp_dev_cfg_state_s *p_dp_dev_cfg_state);

/**
   Datapath Driver Access - set the FCS mode for the datapath driver.

\param
   p_device  device context data.
\param
   p_dp_dev_fcs_cfg  contains the fcs configuration.

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_dp_cfg_fcs_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dp_fcs_cfg_s *p_dp_dev_fcs_cfg);

/**
   Dynamic Rate Reporting Access - config get.

\param
   p_device  device context data.
\param
   p_drr_cfg  provides the config operation and returns the result.

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_drr_cfg_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_drr_cfg_s *p_drr_cfg);

/**
   Dynamic Rate Reporting Access - config set.

\param
   p_device  device context data.
\param
   p_drr_cfg  provides the config operation and returns the result.

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_drr_cfg_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_drr_cfg_s *p_drr_cfg);

/**
   Dynamic Rate Reporting Access - Control get

\param
   p_device  device context data.
\param
   p_drr_ctrl  provides the control operation

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_drr_ctrl_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_drr_ctrl_s *p_drr_ctrl);

/**
   Dynamic Rate Reporting Access - Control set

\param
   p_device  device context data.
\param
   p_drr_ctrl  provides the control operation

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_drr_ctrl_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_drr_ctrl_s *p_drr_ctrl);

/**
   Dynamic Rate Reporting Access - Queue Fill Level read.

\param
   p_device  device context data.
\param
   p_drr_qfl  provides the data and returns the result.

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_drr_qfl_read(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_drr_qfl_s *p_drr_qfl);

/**
   Dynamic Rate Reporting Access - Queue Fill Level write.

\param
   p_device  device context data.
\param
   p_drr_qfl  provides the data and returns the result.

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_drr_qfl_write(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_drr_qfl_s *p_drr_qfl);

/**
   Device configuration reset.

\remarks
   Cleanup of all device related configuration, regressing to initial state
   where the device was only registered.

\param
   p_device  device context data.

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_device_cfg_reset(
	struct dsl_pmi_dev_context_s *p_device);

/**
   Set all device to the Out-of-Order/Init state.

\remarks
   Toggle all devices between Out-of-Order and drv_init device state.
   If any device was previously configurated, it will cleanup all
   configuration before entering Out-of-Order state.
\remarks
   The change will be done in 2 loops:
   - in a first loop for all slave devices (not isolate the slaves) and
   - in a second loop for all non-slave devices
\param
   b_ooo  If set, shutdown all the devices to the OOO state
          If 0 release the OOO state.

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_dev_state_ooo_all(
	IFX_int_t b_ooo);


/**
   Wakeup all waiting user.

\remarks
   Used before shutdown / remove of the driver

\return
   none.
*/
extern IFX_void_t drv_pmi_dev_wakeup_all(void);

/**
   Close all internal open instances (inter driver communication).

\param
   b_lock if set use the global config lock to protect changes
          If not out side protection necessary

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_internal_inst_close_all(IFX_int_t b_lock);

/**
   Close all internal open instances of the thermal support.

\param
   b_lock if set use the global config lock to protect changes
          If not out side protection necessary

\return
   = 0 if success
   < 0 in case of error.
*/
extern IFX_int_t drv_pmi_internal_inst_therm_close_all(IFX_int_t b_lock);

/* === PMI shared functions

   Each driver module would be responsible for dedicated actions.
   The PMI driver is responsible for the common device access via the PCIe
   interface especially if the Address Page Registers are involved.

   To allow other modules access to the device, the PMI driver exports the
   corresponding PMI shared functions via the PCIe EP driver.

   Therefore the PMI driver registers his shared functions within the PCIe EP
   driver and other modules can use them via callback functions provided by
   the PCIe EP driver.
   If a shared module specific function is still not the callback function
   would return -1.

   Further modules which provides shared functions are:
   - datapath driver
*/

/** PMI shared function - device register read

\param
   pcie_if_num  selects the used PCIe interface
\param
   dev_num  selects the connected device
\param
   lock_cntrl  controls the synchronisation and protection of the access.
\param
   apr_idx  used apr_idx for the device access
\param
   dev_addr24 register 24bit device address
\param
   p_regval  returns the register value

\return
   0: success
   =!0: error
*/
extern int drv_pmi_shared_dev_reg_rd(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, unsigned int apr_idx,
	unsigned int dev_addr24, unsigned int *p_regval);

/** PMI shared function - device register write

\param
   pcie_if_num  selects the used PCIe interface
\param
   dev_num  selects the connected device
\param
   lock_cntrl  controls the synchronisation and protection of the access.
\param
   apr_idx  used apr_idx for the device access
\param
   dev_addr24 register 24bit device address
\param
   regval  register value to set

\return
   0: success
   =!0: error
*/
extern int drv_pmi_shared_dev_reg_wr(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, unsigned int apr_idx,
	unsigned int dev_addr24, unsigned int regval);

/** PMI shared function - device register read-modify-write

\param
   pcie_if_num  selects the used PCIe interface
\param
   dev_num  selects the connected device
\param
   lock_cntrl  controls the synchronisation and protection of the access.
\param
   apr_idx  used apr_idx for the device access
\param
   dev_addr24 register 24bit device address
\param
   wr_mask  selects the bits for update
\param
   p_regval  provides the set value and returns the modified value

\return
   0: success
   =!0: error
*/
extern int drv_pmi_shared_dev_reg_rd_mod_wr(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, unsigned int apr_idx,
	unsigned int dev_addr24, unsigned int wr_mask, unsigned int *p_regval);

/** PMI shared function - MSI_INT_MASK register read

\param
   pcie_if_num  selects the used PCIe interface
\param
   dev_num  selects the connected device
\param
   lock_cntrl  controls the synchronisation and protection of the access.
\param
   apr_idx  used apr_idx for the device access
\param
   p_regval  returns the register value

\return
   0: success
   =!0: error
*/
extern int drv_pmi_shared_msi_int_mask_rd(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, unsigned int apr_idx,
	unsigned int *p_regval);

/** PMI shared function - MSI_INT_MASK register write

\param
   pcie_if_num  selects the used PCIe interface
\param
   dev_num  selects the connected device
\param
   lock_cntrl  controls the synchronisation and protection of the access.
\param
   apr_idx  used apr_idx for the device access
\param
   regval  register value to set

\return
   0: success
   =!0: error
*/
extern int drv_pmi_shared_msi_int_mask_wr(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, unsigned int apr_idx,
	unsigned int regval);

/** PMI shared function - MSI_INT_MASK register read-modify-write

\param
   pcie_if_num  selects the used PCIe interface
\param
   dev_num  selects the connected device
\param
   lock_cntrl  controls the synchronisation and protection of the access.
\param
   apr_idx  used apr_idx for the device access
\param
   wr_mask  selects the bits for update
\param
   p_regval  provides the set value and returns the modified value

\return
   0: success
   =!0: error
*/
extern int drv_pmi_shared_msi_int_mask_rd_mod_wr(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, unsigned int apr_idx,
	unsigned int wr_mask, unsigned int *p_regval);

/** PMI shared function - OSCCFG register read

\param
   pcie_if_num  selects the used PCIe interface
\param
   dev_num  selects the connected device
\param
   lock_cntrl  controls the synchronisation and protection of the access.
\param
   apr_idx  used apr_idx for the device access
\param
   p_regval  returns the register value

\return
   0: success
   =!0: error
*/
extern int drv_pmi_shared_osccfg_rd(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, unsigned int apr_idx,
	unsigned int *p_regval);

/** PMI shared function - OSCCFG register write

\param
   pcie_if_num  selects the used PCIe interface
\param
   dev_num  selects the connected device
\param
   lock_cntrl  controls the synchronisation and protection of the access.
\param
   apr_idx  used apr_idx for the device access
\param
   regval  register value to set

\return
   0: success
   =!0: error
*/
extern int drv_pmi_shared_osccfg_wr(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, unsigned int apr_idx,
	unsigned int regval);

/** PMI shared function - OSCCFG register read-modify-write

\param
   pcie_if_num  selects the used PCIe interface
\param
   dev_num  selects the connected device
\param
   lock_cntrl  controls the synchronisation and protection of the access.
\param
   apr_idx  used apr_idx for the device access
\param
   wr_mask  selects the bits for update
\param
   p_regval  provides the set value and returns the modified value

\return
   0: success
   =!0: error
*/
extern int drv_pmi_shared_osccfg_rd_mod_wr(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, unsigned int apr_idx,
	unsigned int wr_mask, unsigned int *p_regval);

/** PMI shared function - open the intenal device instance

\param
   pcie_if_num  selects the used PCIe interface
\param
   dev_num  selects the connected device
\param
   lock_cntrl  controls the synchronisation and protection of the access.

\return
   0: success
   =!0: error
*/
extern int drv_pmi_shared_internal_dev_open(
	int pcie_if_num, int dev_num, unsigned int lock_cntrl);

/** PMI shared function - close the intenal device instance

\param
   pcie_if_num  selects the used PCIe interface
\param
   dev_num  selects the connected device
\param
   lock_cntrl  controls the synchronisation and protection of the access.

\return
   0: success
   =!0: error
*/
extern int drv_pmi_shared_internal_dev_close(
	int pcie_if_num, int dev_num, unsigned int lock_cntrl);

/** PMI shared function - open the internal thermal device instance

\param
   dev_num  selects the connected device

\return
   0: success
   =!0: error
*/
extern int drv_pmi_internal_dev_therm_open(
	int dev_num);

#if (DSL_PMI_SUPPORT_THERMAL == 1)
/** PMI - get current temperature

\param
	dev_num  selects the connected device

\return
	0: success
	=!0: error
*/
IFX_int_t dsl_pmi_thermal_zone_get_temp(
	IFX_uint8_t dev_num,
	IFX_int_t *p_temperature);

/** PMI - initialize all thermal devices 

\param
   dev_num  selects the connected device

\return
   0: success
   =!0: error
*/
extern IFX_int_t dsl_pmi_thermal_device_init(
	const IFX_uint8_t dev_num);

/** PMI - register thermal device

\param
	dev_num  selects the connected device

\return
	0: success
	=!0: error
*/
extern IFX_void_t dsl_pmi_thermal_device_register(
	const IFX_uint8_t dev_num);

/** PMI - unregister thermal device

\param
	dev_num  selects the connected device

\return
	0: success
	=!0: error
*/
extern IFX_void_t dsl_pmi_thermal_device_unregister(
	const IFX_uint8_t dev_num);
#endif /* (DSL_PMI_SUPPORT_THERMAL == 1) */

/** PMI shared function - message send via the intenal device instance

\param
   pcie_if_num  selects the used PCIe interface
\param
   dev_num  selects the connected device
\param
   lock_cntrl  controls the synchronisation and protection of the access.
\param
   p_ioctl_arg  message send information (msgid, len, payload, etc)

\return
   0: success
   =!0: error
*/
extern int drv_pmi_shared_internal_dev_msg_send(
	int pcie_if_num, int dev_num, unsigned int lock_cntrl,
	struct dsl_pmi_ioctl_dev_message_send_s *p_ioctl_arg);

/**
   Sends dedicated FW image file into FW handover buffer

\param
   p_device   Pointer to device context data

\param
   p_fw_flash_buffer_cntrl   Pointer FW handover buffer struct

\param
   p_data   Pointer to image file data

\param
   size_byte   Size of flash file in bytes

\return
   0 success
   < 0 error occured.
*/
extern int pmi_fw_flash_file_transfer(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_fw_flash_buffer_cntrl_s *p_fw_flash_buffer_cntrl,
	unsigned char *p_data,
	unsigned int size_byte);

/**
   Resets handover buffer's read/write counters

\param
   p_device   Pointer to device context data

\param
   p_fw_flash_buffer_cntrl   Pointer FW handover buffer struct

\return
   0 success
   < 0 error occured.
*/
extern int pmi_fw_flash_file_transfer_prepare(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_fw_flash_buffer_cntrl_s *p_fw_flash_buffer_cntrl);

/**
   Reads FW image file data from FW handover buffer

\param
   p_device   Pointer to device context data
\param
   p_fw_flash_buffer_cntrl   Pointer FW handover buffer struct
\param
   size_byte   Size of user's buffer in bytes
\param
   p_data   Pointer to user's buffer

\return
   0 success
   < 0 error occured.
*/
extern int pmi_fw_flash_mem_read(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_fw_flash_buffer_cntrl_s *p_fw_flash_buffer_cntrl,
	unsigned int size_byte,
	unsigned char *p_data);

/**
   Reads FW data for temperature information

\param
   p_instance   user instance context data.
\param
   p_temperature   Pointer to return the temperature.

\return
   0 success
   < 0 error occured.
*/
extern int pmi_fw_temp_read_msg_send(
	struct dsl_pmi_user_instance_s *p_instance,
	int *p_temperature);
#ifdef __cplusplus
}
#endif

#endif      /* #ifndef _DRV_DSL_PMI_API_H */

