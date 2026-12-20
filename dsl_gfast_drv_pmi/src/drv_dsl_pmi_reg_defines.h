#ifndef _DRV_DSL_PMI_REG_DEFINES_H
#define _DRV_DSL_PMI_REG_DEFINES_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Phy Management Interface (PMI) Driver Register definitions.
*/

#ifdef __cplusplus
extern "C"
{
#endif

/* ============================================================================
	Includes
	========================================================================= */
#include "ifx_types.h"
/* #include "drv_dsl_pmi_common_defs.h" */


/* =========================================
   MACRO definitions
*/

#define PMI_BIT00	(1u <<  0)
#define PMI_BIT01	(1u <<  1)
#define PMI_BIT02	(1u <<  2)
#define PMI_BIT03	(1u <<  3)
#define PMI_BIT04	(1u <<  4)
#define PMI_BIT05	(1u <<  5)
#define PMI_BIT06	(1u <<  6)
#define PMI_BIT07	(1u <<  7)
#define PMI_BIT08	(1u <<  8)
#define PMI_BIT09	(1u <<  9)
#define PMI_BIT10	(1u << 10)
#define PMI_BIT11	(1u << 11)
#define PMI_BIT12	(1u << 12)
#define PMI_BIT13	(1u << 13)
#define PMI_BIT14	(1u << 14)
#define PMI_BIT15	(1u << 15)
#define PMI_BIT16	(1u << 16)
#define PMI_BIT17	(1u << 17)
#define PMI_BIT18	(1u << 18)
#define PMI_BIT19	(1u << 19)
#define PMI_BIT20	(1u << 20)
#define PMI_BIT21	(1u << 21)
#define PMI_BIT22	(1u << 22)
#define PMI_BIT23	(1u << 23)
#define PMI_BIT24	(1u << 24)
#define PMI_BIT25	(1u << 25)
#define PMI_BIT26	(1u << 26)
#define PMI_BIT27	(1u << 27)
#define PMI_BIT28	(1u << 28)
#define PMI_BIT29	(1u << 29)
#define PMI_BIT30	(1u << 30)
#define PMI_BIT31	(1u << 31)


#define PMI_REG_MASKED_FLAGS_GET(REG, FLAG_NAME) \
	(((REG) & FLAG_NAME##_MASK) >> FLAG_NAME##_POS)

#define PMI_REG_MASKED_FLAGS_SET(REG, FLAG_VAL, FLAG_NAME) \
	/*lint -e{717}*/ \
	do {(REG) = \
		(((REG) & ~(FLAG_NAME##_MASK)) | \
		 (((FLAG_VAL) << FLAG_NAME##_POS) & FLAG_NAME##_MASK)); \
	} while (0)


/* ===========================================
   VRX618 - memory map
*/

/* DSL VRX618 - Clocking and Peripheral Interrupts register
   Access Address: BAR + base address
   BASE_ADDR:  0x00000000
   BLOCK_SIZE: 0x00008000 */
#define VRX618_CLK_REG_DEV_ADDR24	0x00000000
#define VRX618_CLK_REG_BLOCK_SIZE	0x00008000

/* DSL VRX618 - Reset Register
   Access Address: BAR + base address
   BASE_ADDR:  0x00008000
   BLOCK_SIZE: 0x00008000 */
#define VRX618_RESET_REG_DEV_ADDR24	0x00008000
#define VRX618_RESET_REG_BLOCK_SIZE	0x00008000

/* DSL VRX618 - Host Control Register
   Access Address: BAR + base address
   BASE_ADDR:  0x00010000
   BLOCK_SIZE: 0x00008000 */
#define VRX618_HOST_REG_DEV_ADDR24	0x00010000
#define VRX618_HOST_REG_BLOCK_SIZE	0x00008000

/* DSL VRX618 - EFuse Register
   Access Address: BAR + base address
   BASE_ADDR:  0x00018000
   BLOCK_SIZE: 0x00008000 */
#define VRX618_EFUSE_REG_DEV_ADDR24	0x00018000
#define VRX618_EFUSE_REG_BLOCK_SIZE	0x00008000

/* DSL VRX618 - GPIO Basic Function Register
   Access Address: BAR + base address
   BASE_ADDR:  0x00020000
   BLOCK_SIZE: 0x00000040 */
#define VRX618_GPIO_REG_DEV_ADDR24	0x00020000
#define VRX618_GPIO_REG_BLOCK_SIZE	0x00000040

/* DSL VRX618 - GPIO Bit Set Function Register
   Access Address: BAR + base address
   BASE_ADDR:  0x00020040
   BLOCK_SIZE: 0x00003FC0 */
#define VRX618_GPIO_BSET_REG_DEV_ADDR24	0x00020040
#define VRX618_GPIO_BSET_REG_BLOCK_SIZE	0x00003FC0

/* DSL VRX618 - Pad Control Register
   Access Address: BAR + base address
   BASE_ADDR:  0x00025000
   BLOCK_SIZE: 0x00001000 */
#define VRX618_PAD_CTRL_REG_DEV_ADDR24	0x00025000
#define VRX618_PAD_CTRL_REG_BLOCK_SIZE	0x00001000

/* DSL VRX618 - PCI Express Endpoint Controller Register
   BASE_ADDR:  0x00040000
   BLOCK_SIZE: 0x00004000 */
#define VRX618_PCIE_EP_REG_DEV_ADDR24	0x00040000
#define VRX618_PCIE_EP_REG_BLOCK_SIZE	0x00004000

/* DSL VRX618 - IPTC RGMII and ICB Register
   BASE_ADDR:  0x00078000
   BLOCK_SIZE: 0x00008000 */
#define VRX618_ICB_REG_DEV_ADDR24	0x00078000
#define VRX618_ICB_REG_BLOCK_SIZE	0x00008000

/* DSL VRX618 - MDI Register PSS[0]
   Access Address: BAR + APR + base address
   BASE_ADDR:  0x00B00000
   BLOCK_SIZE: 0x0000020 */
#define VRX618_MDI_REG_ME0_DEV_ADDR24	0x00B00000
#define VRX618_MDI_REG_ME0_BLOCK_SIZE	0x00000020

/* DSL VRX618 - MDI Register PSS[1]
   Access Address: BAR + APR + base address
   BASE_ADDR:  0x00B08000
   BLOCK_SIZE: 0x0000020 */
#define VRX618_MDI_REG_ME1_DEV_ADDR24	0x00B08000
#define VRX618_MDI_REG_ME1_BLOCK_SIZE	0x00000020

/* DSL VRX618 - PSS Register
   Access Address: BAR + APR + base address
   BASE_ADDR:  0x00F10000
   BLOCK_SIZE: 0x00001000 */
#define VRX618_PSS_REG_DEV_ADDR24	0x00F10000
#define VRX618_PSS_REG_BLOCK_SIZE	0x00001000

/* DSL VRX618 - PSS General Purpose Register
   Access Address: BAR + APR + base address
   BASE_ADDR:  0x00F10200
   BLOCK_SIZE: 0x00000010 */
#define VRX618_PSS_GPR_REG_DEV_ADDR24	0x00F10200
#define VRX618_PSS_GPR_REG_BLOCK_SIZE	0x00000010

/* ===========================================
   VRX618 - Register Defines
*/


/* OSCCFG default (UA Spec 1.4) */
#define DSL_OMI_OSCCFG_DEF	0x0A050FB8
/* OSCCFG activate (UA Spec 1.4) */
#define DSL_OMI_OSCCFG_ACT	0x0A0500B8


/* DSL VRX618 - Clocking and Peripheral Interrupts register
*/
/** DSL VRX618, Clocking and Peripheral Interrupts register - Index */
typedef enum
{
	/**  */
	e_clk_reg_osccfg = 0x00
}  dsl_pmi_clk_regs_e;
#define DSL_PMI_CLK_REG_IDX_FIRST	e_clk_reg_osccfg
#define DSL_PMI_CLK_REG_IDX_LAST	e_clk_reg_osccfg


/* Direct Access: Clocking and Peripheral Interrupts Registers
*/
#define DSL_PMI_CLK_REG(X)		(VRX618_CLK_REG_DEV_ADDR24 + (X))

/* FCSI Cmd Ctrl Config LC PLL Register */
#define DSL_PMI_CLK_REG_FCSI_CMD_PL	DSL_PMI_CLK_REG(0x100)
/* FCSI Control Write Data Interface LC PLL Register */
#define DSL_PMI_CLK_REG_FCSI_XBUF_PL	DSL_PMI_CLK_REG(0x104)
/* FCSI Control Read Data Interface LC PLL Register */
#define DSL_PMI_CLK_REG_FCSI_RBUF_PL	DSL_PMI_CLK_REG(0x108)

/* FCSI_CMD_PL - register format
*/
#define PMI_REG_FCSI_CMD_PL_ADDR
#define PMI_REG_FCSI_CMD_PL_ADDR_POS	0
#define PMI_REG_FCSI_CMD_PL_ADDR_MASK	(0x000000FF << PMI_REG_FCSI_CMD_PL_ADDR_POS)
#define PMI_REG_FCSI_CMD_PL_AIRLEN
#define PMI_REG_FCSI_CMD_PL_AIRLEN_POS	8
#define PMI_REG_FCSI_CMD_PL_AIRLEN_MASK	(0x0000000F << PMI_REG_FCSI_CMD_PL_AIRLEN_POS)
#define PMI_REG_FCSI_CMD_PL_AI
#define PMI_REG_FCSI_CMD_PL_AI_POS	12
#define PMI_REG_FCSI_CMD_PL_AI_MASK	(0x00000001 << PMI_REG_FCSI_CMD_PL_AI_POS)
#define PMI_REG_FCSI_CMD_PL_CMD
#define PMI_REG_FCSI_CMD_PL_CMD_POS	13
#define PMI_REG_FCSI_CMD_PL_CMD_MASK	(0x00000007 << PMI_REG_FCSI_CMD_PL_CMD_POS)

/* FCSI-Bus write access */
#define PMI_REG_FCSI_CMD_PL_CMD_WRITE	0x0
/* FCSI-Bus read access */
#define PMI_REG_FCSI_CMD_PL_CMD_READ	0x1
/* Reset the FCSI Controller and the FCSI-Bus registers */
#define PMI_REG_FCSI_CMD_PL_CMD_RST	0x2
/* Reset FCSI-Bus registers */
#define PMI_REG_FCSI_CMD_PL_CMD_RSTFCSI	0x3
/* Reset Transmit-FIFO */
#define PMI_REG_FCSI_CMD_PL_CMD_RSTXFIFO	0x4
/* Reset Receive-FIFO */
#define PMI_REG_FCSI_CMD_PL_CMD_RSTRFIFO	0x5



/* DSL VRX618 - Reset Register
*/
/** DSL VRX618, Reset Register - Index */
typedef enum
{
	/**  */
	/* 0x00 */ e_reset_reg_resrv_00 = 0x00,
	/* 0x04 */ e_reset_reg_resrv_04 = 0x01,
	/* 0x08 */ e_reset_reg_resrv_08 = 0x02,
	/* 0x0C */ e_reset_reg_resrv_0c = 0x03,
	/* 0x10 */ e_reset_reg_chip_rst_ctrl = 0x04,
	/* 0x14 */ e_reset_reg_me_rst_ctrl   = 0x05,
	/* 0x18 */ e_reset_reg_resrv_18 = 0x06,
	/* 0x1C */ e_reset_reg_resrv_1c = 0x07,
	/* 0x20 */ e_reset_reg_wd_stat  = 0x08,
	/* 0x24 */ e_reset_reg_resrv_24 = 0x09,
	/* 0x28 */ e_reset_reg_resrv_28 = 0x0A,
	/* 0x2C */ e_reset_reg_resrv_2c = 0x0B,
	/* 0x30 */ e_reset_reg_wd_cntl  = 0x0C,
	/* 0x34 */ e_reset_reg_resrv_34 = 0x0D,
	/* 0x38 */ e_reset_reg_resrv_38 = 0x0E,
	/* 0x3C */ e_reset_reg_resrv_3c = 0x0F,
	/* 0x40 */ e_reset_reg_ss0 = 0x10,
	/* 0x44 */ e_reset_reg_ss1 = 0x11,
	/* 0x48 */ e_reset_reg_ss2 = 0x12,
	/* 0x4C */ e_reset_reg_ss3 = 0x13
}  dsl_pmi_reset_regs_e;
#define DSL_PMI_RESET_REG_IDX_FIRST	e_reset_reg_resrv_00
#define DSL_PMI_RESET_REG_IDX_LAST	e_reset_reg_ss3

/* CHIP_RST_CTRL ===============================
*/

/* CHIP_RST_CTRL - Resets GPIOs and temperature sensor
   Note: HW automatically stops clock for few clock cycles during
         reset de-assertion */
#define PMI_HOST_RESET_CHIP_RST_CTRL_GPIO	PMI_BIT00

/* CHIP_RST_CTRL - Resets PMD (both frequency and time domain modules) */
#define PMI_HOST_RESET_CHIP_RST_CTRL_PMD	PMI_BIT01

/* CHIP_RST_CTRL - Resets IPTC */
#define PMI_HOST_RESET_CHIP_RST_CTRL_IPTC	PMI_BIT02

/* CHIP_RST_CTRL - Resets PSS (Processor Sub System)
   Note: HW automatically stops clock for few clock cycles during
         reset de-assertion */
#define PMI_HOST_RESET_CHIP_RST_CTRL_PSS	PMI_BIT03

/* CHIP_RST_CTRL - Reset I2C */
#define PMI_HOST_RESET_CHIP_RST_CTRL_I2C	PMI_BIT04

/* CHIP_RST_CTRL - Reset Peripheral SPIM */
#define PMI_HOST_RESET_CHIP_RST_CTRL_SPIM	PMI_BIT05

/* CHIP_RST_CTRL - Reset SPIS
   Note: HW automatically stops clock for few clock cycles during
         reset de-assertion */
#define PMI_HOST_RESET_CHIP_RST_CTRL_SPIS	PMI_BIT07

/* CHIP_RST_CTRL - Reset NTR (both CO and CPE logic) */
#define PMI_HOST_RESET_CHIP_RST_CTRL_NTR	PMI_BIT08

/*
   SPARE 22:9
   Bit 9 : RGMII mode. 0 for 3.3V and 1 for 2.5V mode
   Bit 10 : ABAR_EN. Used for ABAR enable as shown in Figure 14
*/

/* CHIP_RST_CTRL - ABAR_EN */
#define PMI_HOST_RESET_CHIP_RST_CTRL_ABAR_EN	PMI_BIT10

/* CHIP_RST_CTRL - ACA XBAR Reset
   Note: Self clearing by HW */
#define PMI_HOST_RESET_CHIP_RST_CTRL_AXBAR	PMI_BIT23
/* CHIP_RST_CTRL - Orion XBAR Reset
   Note: Self clearing by HW */
#define PMI_HOST_RESET_CHIP_RST_CTRL_OXBAR	PMI_BIT24

/* CHIP_RST_CTRL - Resets the on-chip memory module */
#define PMI_HOST_RESET_CHIP_RST_CTRL_OCM	PMI_BIT28

/* CHIP_RST_CTRL - Resets the ICB interface (Inter Chip Interface)
   Note: HW automatically stops clock for few clock cycles during
         reset de-assertion */
#define PMI_HOST_RESET_CHIP_RST_CTRL_ICB	PMI_BIT30

/* CHIP_RST_CTRL - Resets the xGMII interface
   Note: HW automatically stops clock for few clock cycles during
         reset de-assertion */
#define PMI_HOST_RESET_CHIP_RST_CTRL_XGMII	PMI_BIT31

/* Collect all flags for a device reset */
#define PMI_HOST_RESET_CHIP_RST_CTRL_ALL \
	(  PMI_HOST_RESET_CHIP_RST_CTRL_GPIO \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_PMD \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_IPTC \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_PSS \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_I2C \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_SPIM \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_SPIS \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_NTR \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_AXBAR \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_OXBAR \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_OCM \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_ICB \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_XGMII )

/* Collect all flags for a device reset - bonding master
   If the ICB link is already up, don't reset the ICB block
   skip: PMI_HOST_RESET_CHIP_RST_CTRL_ICB
*/
#define PMI_HOST_RESET_CHIP_RST_CTRL_ALL_BND_MASTER \
	(  PMI_HOST_RESET_CHIP_RST_CTRL_GPIO \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_PMD \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_IPTC \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_PSS \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_I2C \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_SPIM \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_SPIS \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_NTR \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_AXBAR \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_OXBAR \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_OCM \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_XGMII )

/* Collect all flags for a device reset - bonding slave
   Reset flags are not self-clearing --> ICB block cannot be reseted
   skip: PMI_HOST_RESET_CHIP_RST_CTRL_ICB
   must be kept: PMI_HOST_RESET_CHIP_RST_CTRL_ABAR_EN
*/
#define PMI_HOST_RESET_CHIP_RST_CTRL_ALL_BND_SLAVE \
	(  PMI_HOST_RESET_CHIP_RST_CTRL_GPIO \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_PMD \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_IPTC \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_PSS \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_I2C \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_SPIM \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_SPIS \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_NTR \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_ABAR_EN \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_AXBAR \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_OXBAR \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_OCM \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_XGMII )


/* Collect all flags for a device reset */
#define PMI_HOST_RESET_CHIP_RST_CTRL_ALL_SPI \
	(  PMI_HOST_RESET_CHIP_RST_CTRL_GPIO \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_PMD \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_IPTC \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_PSS \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_I2C \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_NTR \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_AXBAR \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_OXBAR \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_OCM \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_ICB \
	 | PMI_HOST_RESET_CHIP_RST_CTRL_XGMII )

/* ME_RST_CTRL =================================
*/
/* ME_RST_CTRL - AHOST_IF - Resets the ACA Host interface and ACA DMA */
#define PMI_HOST_RESET_ME_RST_CTRL_AHOST_IF	PMI_BIT05

/* ME_RST_CTRL - Chip Reset - Resets chip not including system interfaces.All resets controlled
   by this register are asserted for a few clock cycles and then de-asserted */
#define PMI_HOST_RESET_ME_RST_CTRL_CHIP		PMI_BIT31

/* DSL VRX618 - Host Control Register
*/

/** DSL VRX618, Host Control Register - Index */
typedef enum
{
	/**  */
	/* 0x00 */ e_host_reg_pcie_msi_intr_mode = 0x00, /* 1.3 only */
	/* 0x04 */ e_host_reg_msi_int_status = 0x01,
	/* 0x08 */ e_host_reg_msi_int_mask   = 0x02,
	/* 0x0C */ e_host_reg_resrv_0c = 0x03,
	/* ---- */
	/* 0x10 */ e_host_reg_abar = 0x04,
	/* 0x14 */ e_host_reg_apr3 = 0x05,
	/* 0x18 */ e_host_reg_apr4 = 0x06,
	/* 0x1C */ e_host_reg_apr5 = 0x07,
	/* 0x20 */ e_host_reg_apr6 = 0x08,
	/* 0x24 */ e_host_reg_apr7 = 0x09,
	/* 0x28 */ e_host_reg_iac  = 0x0A,
	/* 0x2C */ e_host_reg_resrv_2c   = 0x0B,
	/* ---- */
	/* 0x30 */ e_host_reg_me_dbg_sel = 0x0C,
	/* 0x34 */ e_host_reg_resrv_34   = 0x0D,
	/* 0x38 */ e_host_reg_resrv_38   = 0x0E,
	/* 0x3C */ e_host_reg_resrv_3C   = 0x0F,
	/* ---- */
	/* 0x40 */ e_host_reg_me_dsp_start_stop = 0x10,
	/* 0x44 */ e_host_reg_resrv_44   = 0x11,
	/* 0x48 */ e_host_reg_resrv_48   = 0x12,
	/* 0x4C */ e_host_reg_resrv_4C   = 0x13,
	/* ---- */
	/* 0x50 */ e_host_reg_me_m2d_ints = 0x14,
	/* 0x54 */ e_host_reg_me_m2d_intc = 0x15, /* 1.3. only */
	/* 0x58 */ e_host_reg_resrv_58    = 0x16,
	/* 0x5C */ e_host_reg_resrv_5C    = 0x17,
	/* ---- */
	/* 0x60 */ e_host_reg_me_icb2d_ints = 0x18,
	/* 0x64 */ e_host_reg_me_icb2d_intc = 0x19, /* 1.3. only */
	/* 0x68 */ e_host_reg_resrv_68      = 0x1A,
	/* 0x6C */ e_host_reg_resrv_6C      = 0x1B,
	/* ---- */
	/* 0x70 */ e_host_reg_me_icb2m_int = 0x1C,
	/* 0x74 */ e_host_reg_me_intc      = 0x1D,
	/* 0x78 */ e_host_reg_resrv_78     = 0x1E,
	/* 0x7C */ e_host_reg_resrv_7C     = 0x1F,
	/* ---- */
	/* 0x80 */ e_host_reg_aca_dma_int_tx_stat = 0x20,
	/* 0x84 */ e_host_reg_aca_dma_int_rx_stat = 0x21,
	/* 0x88 */ e_host_reg_aca_dma_tx_imer = 0x22,
	/* 0x8C */ e_host_reg_aca_dma_rx_imer = 0x23
} dsl_pmi_host_regs_e;
#define DSL_PMI_HOST_REG_IDX_FIRST	e_host_reg_pcie_msi_intr_mode
#define DSL_PMI_HOST_REG_IDX_LAST	e_host_reg_aca_dma_rx_imer


/* FW defined interrupt 0, Triggered by write to MSI_INT */
#define PMI_HOST_REG_MSI_INT_STATUS_MSI0	PMI_BIT00
/* FW defined interrupt 1, Triggered by write to MSI_INT */
#define PMI_HOST_REG_MSI_INT_STATUS_MSI1	PMI_BIT01
/* ICB interrupt, Triggered by write to ME_ICB2M_INT */
#define PMI_HOST_REG_MSI_INT_STATUS_MSG_0	PMI_BIT03
/* ACA XBar interrupt, Aggregated error reporting */
#define PMI_HOST_REG_MSI_INT_STATUS_ACA_XBAR	PMI_BIT04
/* Orion XBar interrupt, Aggregated error reporting */
#define PMI_HOST_REG_MSI_INT_STATUS_MOD_XBAR	PMI_BIT05
/* RO PLL Unlocked, Set when RO-PLL lock status toggles from locked to unlocked state */
#define PMI_HOST_REG_MSI_INT_STATUS_RO_PLL_UL	PMI_BIT06
/* LC PLL Unlocked, Set when LC-PLL lock status toggles from locked to unlocked state */
#define PMI_HOST_REG_MSI_INT_STATUS_LC_PLL_UL	PMI_BIT07
/* ACA DMA Tx, Interrupt from Tx channels of ACA DMA */
#define PMI_HOST_REG_MSI_INT_STATUS_ACA_DMA_TX	PMI_BIT08
/* ACA DMA Rx, Interrupt from Rx channels of ACA DMA */
#define PMI_HOST_REG_MSI_INT_STATUS_ACA_DMA_RX	PMI_BIT09
/* Host I/F data Tx out */
#define PMI_HOST_REG_MSI_INT_STATUS_HOSTIF_TX	PMI_BIT10
/* Host I/F data Rx out */
#define PMI_HOST_REG_MSI_INT_STATUS_HOSTIF_RX	PMI_BIT11
/* Host I/F data Management Rx out */
#define PMI_HOST_REG_MSI_INT_STATUS_HOSTIF_MRX	PMI_BIT12
/* Host I/F data Management Tx out */
#define PMI_HOST_REG_MSI_INT_STATUS_HOSTIF_MTX	PMI_BIT13

/* PMI Drv related interrupts */
#define PMI_HOST_REG_MSI_INT_STATUS_PMI \
	(  PMI_HOST_REG_MSI_INT_STATUS_MSI0 \
	 | PMI_HOST_REG_MSI_INT_STATUS_MSI1 \
	 | PMI_HOST_REG_MSI_INT_STATUS_MSG_0)

/* PMI Drv related message interrupts (direct connected) */
#define PMI_HOST_REG_MSI_INT_STATUS_PMI_MSG_DIRECT \
	(  PMI_HOST_REG_MSI_INT_STATUS_MSI0 \
	 | PMI_HOST_REG_MSI_INT_STATUS_MSI1)

/* PMI Drv related message interrupts (from bonded device) */
#define PMI_HOST_REG_MSI_INT_STATUS_PMI_MSG_BONDED \
	(PMI_HOST_REG_MSI_INT_STATUS_MSG_0)


/* collects all interrupts */
#define PMI_HOST_REG_MSI_INT_STATUS_ALL \
	(  PMI_HOST_REG_MSI_INT_STATUS_MSI0 \
	 | PMI_HOST_REG_MSI_INT_STATUS_MSI1 \
	 | PMI_HOST_REG_MSI_INT_STATUS_MSG_0 \
	 | PMI_HOST_REG_MSI_INT_STATUS_ACA_XBAR \
	 | PMI_HOST_REG_MSI_INT_STATUS_MOD_XBAR \
	 | PMI_HOST_REG_MSI_INT_STATUS_RO_PLL_UL \
	 | PMI_HOST_REG_MSI_INT_STATUS_LC_PLL_UL \
	 | PMI_HOST_REG_MSI_INT_STATUS_ACA_DMA_TX \
	 | PMI_HOST_REG_MSI_INT_STATUS_ACA_DMA_RX \
	 | PMI_HOST_REG_MSI_INT_STATUS_HOSTIF_TX \
	 | PMI_HOST_REG_MSI_INT_STATUS_HOSTIF_RX \
	 | PMI_HOST_REG_MSI_INT_STATUS_HOSTIF_MRX \
	 | PMI_HOST_REG_MSI_INT_STATUS_HOSTIF_MTX)


/* FW defined interrupt 0, Triggered by write to MSI_INT */
#define PMI_HOST_REG_MSI_INT_MASK_MSI0		PMI_BIT00
/* FW defined interrupt 1, Triggered by write to MSI_INT */
#define PMI_HOST_REG_MSI_INT_MASK_MSI1		PMI_BIT01
/* ICB interrupt, Triggered by write to ME_ICB2M_INT */
#define PMI_HOST_REG_MSI_INT_MASK_MSG_0		PMI_BIT03
/* ACA XBar interrupt, Aggregated error reporting */
#define PMI_HOST_REG_MSI_INT_MASK_ACA_XBAR	PMI_BIT04
/* Orion XBar interrupt, Aggregated error reporting */
#define PMI_HOST_REG_MSI_INT_MASK_MOD_XBAR	PMI_BIT05
/* RO PLL Unlocked, Set when RO-PLL lock status toggles from locked to unlocked state */
#define PMI_HOST_REG_MSI_INT_MASK_RO_PLL_UL	PMI_BIT06
/* LC PLL Unlocked, Set when LC-PLL lock status toggles from locked to unlocked state */
#define PMI_HOST_REG_MSI_INT_MASK_LC_PLL_UL	PMI_BIT07
/* ACA DMA Tx, Interrupt from Tx channels of ACA DMA */
#define PMI_HOST_REG_MSI_INT_MASK_ACA_DMA_TX	PMI_BIT08
/* ACA DMA Rx, Interrupt from Rx channels of ACA DMA */
#define PMI_HOST_REG_MSI_INT_MASK_ACA_DMA_RX	PMI_BIT09
/* Host I/F data Tx out */
#define PMI_HOST_REG_MSI_INT_MASK_HOSTIF_TX	PMI_BIT10
/* Host I/F data Rx out */
#define PMI_HOST_REG_MSI_INT_MASK_HOSTIF_RX	PMI_BIT11
/* Host I/F data Management Rx out */
#define PMI_HOST_REG_MSI_INT_MASK_HOSTIF_MRX	PMI_BIT12
/* Host I/F data Management Tx out */
#define PMI_HOST_REG_MSI_INT_MASK_HOSTIF_MTX	PMI_BIT13

/* PMI Drv related interrupts */
#define PMI_HOST_REG_MSI_INT_MASK_PMI \
	(  PMI_HOST_REG_MSI_INT_MASK_MSI0 \
	 | PMI_HOST_REG_MSI_INT_MASK_MSI1 \
	 | PMI_HOST_REG_MSI_INT_MASK_MSG_0)

/* collects all interrupts */
#define PMI_HOST_REG_MSI_INT_MASK_ALL \
	(  PMI_HOST_REG_MSI_INT_MASK_MSI0 \
	 | PMI_HOST_REG_MSI_INT_MASK_MSI1 \
	 | PMI_HOST_REG_MSI_INT_MASK_MSG_0 \
	 | PMI_HOST_REG_MSI_INT_MASK_ACA_XBAR \
	 | PMI_HOST_REG_MSI_INT_MASK_MOD_XBAR \
	 | PMI_HOST_REG_MSI_INT_MASK_RO_PLL_UL \
	 | PMI_HOST_REG_MSI_INT_MASK_LC_PLL_UL \
	 | PMI_HOST_REG_MSI_INT_MASK_ACA_DMA_TX \
	 | PMI_HOST_REG_MSI_INT_MASK_ACA_DMA_RX \
	 | PMI_HOST_REG_MSI_INT_MASK_HOSTIF_TX \
	 | PMI_HOST_REG_MSI_INT_MASK_HOSTIF_RX \
	 | PMI_HOST_REG_MSI_INT_MASK_HOSTIF_MRX \
	 | PMI_HOST_REG_MSI_INT_MASK_HOSTIF_MTX)


/* There are 5 APR available (see register APR[3-7])
   APR index 3 - 7 are selecting the corresponding APR register
   APR index < 3 are used for direct access
   APR7 is reserved for the IPTC Genrisc FW
*/
#define PMI_DEV_ACC_APR_IDX_ACA		0
#define PMI_DEV_ACC_APR_IDX_ACA_CTRL	1
#define PMI_DEV_ACC_APR_IDX_ORION	2
#define PMI_DEV_ACC_APR_IDX_3		3
#define PMI_DEV_ACC_APR_IDX_4		4
#define PMI_DEV_ACC_APR_IDX_5		5
#define PMI_DEV_ACC_APR_IDX_6		6
#define PMI_DEV_ACC_APR_IDX_7_GENRISC	7

#define PMI_DRV_APR_REG_IDX_FIRST	PMI_DEV_ACC_APR_IDX_3
#define PMI_DRV_APR_REG_IDX_LAST	PMI_DEV_ACC_APR_IDX_6
#define PMI_DRV_APR_REG_IDX_MAX		PMI_DEV_ACC_APR_IDX_7_GENRISC

/* number of used APR */
#define PMI_DEV_APR_NUM_OF_REGS	\
	((PMI_DRV_APR_REG_IDX_MAX - PMI_DRV_APR_REG_IDX_FIRST) + 1)

/* calculate the APR register index within the host register block */
#define PMI_DRV_APR_REG_IDX_GET(APR_IDX) \
		(e_host_reg_apr3 + ((APR_IDX) - 3))

/* calculate the APR register address offset within the host register block */
#define PMI_DRV_APR_REG_ADDR_OFF_GET(APR_IDX) \
		(PMI_DRV_APR_REG_IDX_GET((APR_IDX)) * sizeof(IFX_uint32_t))

#define PMI_DRV_APR_REG_IDX_VALID(APR_IDX)\
	((((APR_IDX) >= PMI_DRV_APR_REG_IDX_FIRST) && \
	  ((APR_IDX) <= PMI_DRV_APR_REG_IDX_LAST)) ? 1 : 0)


/* IAC - Bonding enabled */
#define PMI_HOST_REG_IAC_BE		PMI_BIT00
/* IAC - Bonding Address Phase */
#define PMI_HOST_REG_IAC_BAP		PMI_BIT01


#define PMI_HOST_REG_DBG_SEL_JTAG	0
#define PMI_HOST_REG_DBG_SEL_MEI	PMI_BIT00

/* ME_DSP_START_STOP - start ARC P0 */
#define PMI_HOST_REG_START_STOP_START0	PMI_BIT00
/* ME_DSP_START_STOP - start ARC P1 */
#define PMI_HOST_REG_START_STOP_START1	PMI_BIT01
/* ME_DSP_START_STOP - stop ARC P0 */
#define PMI_HOST_REG_START_STOP_STOP0	PMI_BIT30
/* ME_DSP_START_STOP - stop ARC P1 */
#define PMI_HOST_REG_START_STOP_STOP1	PMI_BIT31

#define PMI_HOST_REG_START_STOP_START_ALL \
	(PMI_HOST_REG_START_STOP_START0 | PMI_HOST_REG_START_STOP_START1)
#define PMI_HOST_REG_START_STOP_STOP_ALL \
	(PMI_HOST_REG_START_STOP_STOP0 | PMI_HOST_REG_START_STOP_STOP1)


/* Message 0 Interrupt to DSP */
#define PMI_HOST_REG_ME_M2D_INT_MSG_0	PMI_BIT00
/* Message 1 Interrupt to DSP */
#define PMI_HOST_REG_ME_M2D_INT_MSG_1	PMI_BIT01

#define PMI_HOST_REG_ME_M2D_INT_MSG_MASK \
	(PMI_HOST_REG_ME_M2D_INT_MSG_1 | PMI_HOST_REG_ME_M2D_INT_MSG_0)


/* General Purpose Register */
#define PMI_PSS_REG_GPR0   0x200
/* ARC P0 FW Start Address Register */
#define PMI_PSS_REG_GPR1   0x204
/* ARC P1 FW Start Address Register */
#define PMI_PSS_REG_GPR2   0x208
/*  BAR Shadow Register  */
#define PMI_PSS_REG_GPR3   0x20C

/* General Purpose Register - Bit 31 is used to signal P0 has been started */
#define PMI_PSS_REG_GPR0_P0_RDY		PMI_BIT31


/* DSL VRX618 - PSS GPR Register
*/

/** DSL VRX618, PSS General Purpose Register - Index */
typedef enum
{
	/** */
	e_pss_gpr_reg_gpr0 = 0x00,
	e_pss_gpr_reg_gpr1_arc0_fw_start = 0x01,
	e_pss_gpr_reg_gpr2_arc1_fw_start = 0x02,
	e_pss_gpr_reg_gpr3_bar_shadow = 0x03,
} dsl_pmi_pss_ctrl_gpr_regs_e;
#define DSL_PMI_PSS_GPR_REG_IDX_FIRST	e_pss_gpr_reg_gpr0
#define DSL_PMI_PSS_GPR_REG_IDX_LAST	e_pss_gpr_reg_gpr3_bar_shadow


/* DSL VRX618 - EFuse Register
*/

/** DSL VRX618, Boot Up Register - Index */
typedef enum
{
	/** */
	e_efuse_reg_resrv_00 = 0x00,
	e_efuse_reg_chipid   = 0x01,
	e_efuse_reg_resrv_08 = 0x02,
	e_efuse_reg_resrv_0C = 0x03,
} dsl_pmi_efuse_regs_e;
#define DSL_PMI_EFUSE_REG_IDX_FIRST	e_efuse_reg_resrv_00
#define DSL_PMI_EFUSE_REG_IDX_LAST	e_efuse_reg_resrv_0C

/*
   PMI EFUSE::chipid Register
*/
#define PMI_EFUSE_REG_CHIPID__PNUM_BPOS		12
#define PMI_EFUSE_REG_CHIPID__PNUM_MASK		(0xF << PMI_EFUSE_REG_CHIPID__PNUM_BPOS)
#define PMI_EFUSE_REG_CHIPID__PNUM_VRX618	0x6
#define PMI_EFUSE_REG_CHIPID__PNUM_VRX619	0x5
#define PMI_EFUSE_REG_CHIPID__PNUM_VRX620	0x4
#define PMI_EFUSE_REG_CHIPID__PNUM_VRX621	0x3
#define PMI_EFUSE_REG_CHIPID__PNUM_VNX101	0xF
#define PMI_EFUSE_REG_CHIPID__PNUM_VNX201	0xE
#define PMI_EFUSE_CHIPID_PNUM_GET(CHIPID) \
	(((CHIPID) & PMI_EFUSE_REG_CHIPID__PNUM_MASK) >> PMI_EFUSE_REG_CHIPID__PNUM_BPOS)

#define PMI_EFUSE_REG_CHIPID__VERSION_BPOS	28
#define PMI_EFUSE_REG_CHIPID__VERSION_MASK	(0xF << PMI_EFUSE_REG_CHIPID__VERSION_BPOS)
#define PMI_EFUSE_REG_CHIPID__VERSION_1_1	0x1
#define PMI_EFUSE_REG_CHIPID__VERSION_1_2	0x2
#define PMI_EFUSE_CHIPID_VERSION_GET(CHIPID) \
	(((CHIPID) & PMI_EFUSE_REG_CHIPID__VERSION_MASK) >> PMI_EFUSE_REG_CHIPID__VERSION_BPOS)


/* DSL VRX618 - GPIO Function Register
*/

/** DSL VRX618 - GPIO Function Register - Index */
typedef enum
{
	e_gpio_reg_out = 0x00,
	e_gpio_reg_in  = 0x01,
	e_gpio_reg_dir = 0x02,
	/* delimiter: */
	e_gpio_reg_last
} dsl_pmi_gpio_regs_e;
#define DSL_PMI_GPIO_REG_IDX_FIRST	e_gpio_reg_out
#define DSL_PMI_GPIO_REG_IDX_LAST	e_gpio_reg_last


/** DSL VRX618 - GPIO Function Register - Index */
typedef enum
{
	e_gpio_bset_reg_outset = 0x00,
	e_gpio_bset_reg_outclr  = 0x01,
	e_gpio_bset_reg_dirset = 0x02,
	e_gpio_bset_reg_dirclr = 0x03,
	/* delimiter: */
	e_gpio_bset_reg_last
} dsl_pmi_gpio_bset_regs_e;
#define DSL_PMI_GPIO_BSET_REG_IDX_FIRST	e_gpio_bset_reg_outset
#define DSL_PMI_GPIO_BSET_REG_IDX_LAST	e_gpio_bset_reg_last


/* GPIO_P14 GPIO Port 14 (IN/OUT/DIR) */
#define PMI_GPIO_REG_PORT14	PMI_BIT14
/* GPIO_P17 GPIO Port 17 (IN/OUT/DIR) */
#define PMI_GPIO_REG_PORT17	PMI_BIT17


/* DSL VRX618 - Pad Control Register
*/

/** DSL VRX618, Pad Control Register - Index */
typedef enum
{
	/**  */
	e_padctrl_reg_chipcfg  = 0x00,
	e_padctrl_reg_gpcfgr   = 0x01,
	e_padctrl_reg_resrv_08 = 0x02,
	e_padctrl_reg_resrv_0c = 0x03,
	e_padctrl_reg_g0_cfgr  = 0x04,
	e_padctrl_reg_g1_cfgr  = 0x05,
	e_padctrl_reg_g2_cfgr  = 0x06,
	e_padctrl_reg_g3_cfgr  = 0x07,
	e_padctrl_reg_g4_cfgr  = 0x08,
	e_padctrl_reg_g5_cfgr  = 0x09,
	e_padctrl_reg_resrv_28 = 0x0A,
	e_padctrl_reg_resrv_2c = 0x0B,
	e_padctrl_reg_ld_ctrl  = 0x0C,
	e_padctrl_reg_ld_data0 = 0x0D,
	e_padctrl_reg_ld_data1 = 0x0E,
	e_padctrl_reg_ld_data2 = 0x0F,
	e_padctrl_reg_ld_data3 = 0x10,
	e_padctrl_reg_ld_data4 = 0x11,
	e_padctrl_reg_ld_data5 = 0x12,
	e_padctrl_reg_ld_start = 0x13,
	e_padctrl_reg_ld_stat  = 0x14
} dsl_pmi_padctrl_regs_e;
#define DSL_PMI_PAD_CTRL_REG_IDX_FIRST	e_padctrl_reg_chipcfg
#define DSL_PMI_PAD_CTRL_REG_IDX_LAST	e_padctrl_reg_ld_stat

/*
   PMI PADControl::chipcfg Register
*/
#define PMI_PADCTRL_REG_CHIPCFG__PTXS0_BPOS	0
#define PMI_PADCTRL_REG_CHIPCFG__PTXS0_MASK	(0x7 << PMI_PADCTRL_REG_CHIPCFG__PTXS0_BPOS)
#define PMI_PADCTRL_REG_CHIPCFG__PTXS1_BPOS	4
#define PMI_PADCTRL_REG_CHIPCFG__PTXS1_MASK	(0x7 << PMI_PADCTRL_REG_CHIPCFG__PTXS1_BPOS)
#define PMI_PADCTRL_REG_CHIPCFG__BTCFG_BPOS	8
#define PMI_PADCTRL_REG_CHIPCFG__BTCFG_MASK	(0x3 << PMI_PADCTRL_REG_CHIPCFG__BTCFG_BPOS)
#define PMI_PADCTRL_REG_CHIPCFG__BTCFG_PCIE	0x00
#define PMI_PADCTRL_REG_CHIPCFG__BTCFG_FLASH	0x01
#define PMI_PADCTRL_REG_CHIPCFG__BTCFG_SPI	0x02
#define PMI_PADCTRL_REG_CHIPCFG__BTCFG_BOND	0x03
#define PMI_PADCTRL_REG_CHIPCFG__PLLAON_BPOS	11
#define PMI_PADCTRL_REG_CHIPCFG__PLLAON_MASK	(0x1 << PMI_PADCTRL_REG_CHIPCFG__PLLAON_BPOS)
#define PMI_PADCTRL_REG_CHIPCFG__JTSEL_BPOS	16
#define PMI_PADCTRL_REG_CHIPCFG__JTSEL_MASK	(0x1 << PMI_PADCTRL_REG_CHIPCFG__JTSEL_BPOS)
#define PMI_PADCTRL_REG_CHIPCFG__JTSEL_BSCAN	0x0
#define PMI_PADCTRL_REG_CHIPCFG__JTSEL_DEBUG	0x1
#define PMI_PADCTRL_REG_CHIPCFG__EFD_BPOS	31
#define PMI_PADCTRL_REG_CHIPCFG__EFD_MASK	(0x1 << PMI_PADCTRL_REG_CHIPCFG__EFD_BPOS)
#define PMI_PADCTRL_REG_CHIPCFG__EFD_PEND	0x0
#define PMI_PADCTRL_REG_CHIPCFG__EFD_COMPL	0x1

/* Boot Cfg: PCIe, Flash, SPI, Bonded */
#define PMI_PADCTRL_CHIPCFG_BTCFG_GET(CHIPCFG) \
	(((CHIPCFG) & PMI_PADCTRL_REG_CHIPCFG__BTCFG_MASK) >> PMI_PADCTRL_REG_CHIPCFG__BTCFG_BPOS)
#define PMI_CHIPCFG_BTCFG_ISPCIE(CHIPCFG) \
	(((((CHIPCFG) & PMI_PADCTRL_REG_CHIPCFG__BTCFG_MASK) >> PMI_PADCTRL_REG_CHIPCFG__BTCFG_BPOS) \
		== PMI_PADCTRL_REG_CHIPCFG__BTCFG_PCIE) ? 1 : 0)
#define PMI_CHIPCFG_BTCFG_ISFLASH(CHIPCFG) \
	(((((CHIPCFG) & PMI_PADCTRL_REG_CHIPCFG__BTCFG_MASK) >> PMI_PADCTRL_REG_CHIPCFG__BTCFG_BPOS) \
		== PMI_PADCTRL_REG_CHIPCFG__BTCFG_FLASH) ? 1 : 0)
#define PMI_CHIPCFG_BTCFG_ISSPI(CHIPCFG) \
	(((((CHIPCFG) & PMI_PADCTRL_REG_CHIPCFG__BTCFG_MASK) >> PMI_PADCTRL_REG_CHIPCFG__BTCFG_BPOS) \
		== PMI_PADCTRL_REG_CHIPCFG__BTCFG_SPI) ? 1 : 0)
#define PMI_CHIPCFG_BTCFG_ISBOND(CHIPCFG) \
	(((((CHIPCFG) & PMI_PADCTRL_REG_CHIPCFG__BTCFG_MASK) >> PMI_PADCTRL_REG_CHIPCFG__BTCFG_BPOS) \
		== PMI_PADCTRL_REG_CHIPCFG__BTCFG_BOND) ? 1 : 0)

/* Load fuse info complete */
#define PMI_CHIPCFG_EFD_ISCOMP(CHIPCFG) \
	(((((CHIPCFG) & PMI_PADCTRL_REG_CHIPCFG__EFD_MASK) >> PMI_PADCTRL_REG_CHIPCFG__EFD_BPOS) \
		== PMI_PADCTRL_REG_CHIPCFG__EFD_COMPL) ? 1 : 0)


/* DSL VRX618 - PCI Express Endpoint Controller Register
*/

/* Direct Access: PCI Express Endpoint Controller Register
*/
#define DSL_PMI_PCIE_EP_REG(X)		(VRX618_PCIE_EP_REG_DEV_ADDR24 + (X))

/* PCIe EP Reg - Device ID and Vendor ID Register. */
#define DSL_PMI_PCIE_EP_REG_VEND_ID	DSL_PMI_PCIE_EP_REG(0x0)
/* PCIe EP Reg - BAR0 register */
#define DSL_PMI_PCIE_EP_REG_BAR0	DSL_PMI_PCIE_EP_REG(0x10)


/* BAR0 register - register format
*/

#define DSL_PMI_PCIE_EP_REG_BAR0__START_BPOS	4
#define DSL_PMI_PCIE_EP_REG_BAR0__START_MASK	(0x0FFFFFFF << DSL_PMI_PCIE_EP_REG_BAR0__START_BPOS)

/* BAR0 - Bit[31..4] contains the base address, upper 10 bits are the BAR value */
#define DSL_PMI_PCIE_EP_REG_BAR0__BAR_POS	22
#define DSL_PMI_PCIE_EP_REG_BAR0__BAR_MASK	0xFFC00000
#define DSL_PMI_PCIE_EP_REG_BAR0_BAR_GET(BAR0_REG) \
	(((BAR0_REG) & DSL_PMI_PCIE_EP_REG_BAR0__BAR_MASK) >> DSL_PMI_PCIE_EP_REG_BAR0__BAR_POS)


/* DSL VRX618 - IPTC RGMII and ICB Register
*/

/* Direct Access: IPTC RGMII and ICB Register
*/
#define DSL_PMI_ICB_REG(X)		(VRX618_ICB_REG_DEV_ADDR24 + (X))

/* ICB Reg - ICB Link Status Register */
#define DSL_PMI_ICB_REG_ICB_LS		DSL_PMI_ICB_REG(0x0)
/* ICB Reg - xMII Interface Configuration Enable Register */
#define DSL_PMI_ICB_REG_XMII_CFG_EN	DSL_PMI_ICB_REG(0x80)
/* ICB Reg - xMII Interface Configuration Register */
#define DSL_PMI_ICB_REG_XMII_CFG	DSL_PMI_ICB_REG(0x100)
/* ICB Reg - RGMII PCDU Clock Delay Configuration Register */
#define DSL_PMI_ICB_REG_PCDU_CFG	DSL_PMI_ICB_REG(0x104)
/* ICB Reg - xMII Interface Receive Transmit Buffer Control Register */
#define DSL_PMI_ICB_REG_RTXB_CTL	DSL_PMI_ICB_REG(0x108)
/* ICB Reg - PCDU TX K Value */
#define DSL_PMI_ICB_REG_PCDU_TX_KVAL	DSL_PMI_ICB_REG(0x10C)
/* ICB Reg - PCDU TX M Required */
#define DSL_PMI_ICB_REG_PCDU_TX_MREQ	DSL_PMI_ICB_REG(0x110)
/* ICB Reg - PCDU TX M Blank */
#define DSL_PMI_ICB_REG_PCDU_TX_MBLK	DSL_PMI_ICB_REG(0x114)
/* ICB Reg - PCDU TX Delay Length */
#define DSL_PMI_ICB_REG_PCDU_TX_DELLEN	DSL_PMI_ICB_REG(0x118)
/* ICB Reg - PCDU RX K Value */
#define DSL_PMI_ICB_REG_PCDU_RX_KVAL	DSL_PMI_ICB_REG(0x11C)
/* ICB Reg - PCDU RX M Required */
#define DSL_PMI_ICB_REG_PCDU_RX_MREQ	DSL_PMI_ICB_REG(0x120)
/* ICB Reg - PCDU RX M Blank */
#define DSL_PMI_ICB_REG_PCDU_RX_MBLK	DSL_PMI_ICB_REG(0x124)
/* ICB Reg - PCDU RX Delay Length */
#define DSL_PMI_ICB_REG_PCDU_RX_DELLEN	DSL_PMI_ICB_REG(0x128)

/* ICB_LS - register format
*/
/* TX Status */
#define PMI_ICB_REG_ICB_LS__TX_STAT	PMI_BIT00
/* RX Status */
#define PMI_ICB_REG_ICB_LS__RX_STAT	PMI_BIT01
/* LINK is up (RX and TX) */
#define PMI_ICB_REG_ICB_LS_LINK_STAT \
	(PMI_ICB_REG_ICB_LS__TX_STAT | PMI_ICB_REG_ICB_LS__RX_STAT)

/* XMII_CFG_EN - register format
*/
/* xMII Interface Configuration Enable (HW version B0 onwards)
   When changing xMII configuration, this bit should be set to 1. After the
   configuration is done, this bit should be set to 0 for the changed
   settings to take effect. */
#define PMI_ICB_REG_XMII_CFG_EN__EN	PMI_BIT00
/* PCDU Configuration Enable (HW version B0 onwards)
   When changing PCDU configuration, this bit should be set to 1. After the
   configuration is done, this bit should be set to 0 for the changed
   settings to take effect. */
#define PMI_ICB_REG_XMII_CFG_EN__PEN	PMI_BIT01
/* ICB Configuration Enable (HW version B0 onwards)
   When changing PCDU configuration, this bit should be set to 1. After the
   configuration is done, this bit should be set to 0 for the changed
   settings to take effect. */
#define PMI_ICB_REG_XMII_CFG_EN__IEN	PMI_BIT02

/* XMII_CFG - register format
*/
/* xMII Interface Enable
   Constants
   0B DIS disable the interface
   1B EN enable the interface */
#define PMI_ICB_REG_XMII_CFG__EN	PMI_BIT14
/* ISOLATE xMII Interface
   Set to 0 for normal operation.
   In ISOLATE all xMII Ouput Pins are set to be disabled
   Constants
   0B EN Interface is active
   1B ISO Interface outputs are isolated */
#define PMI_ICB_REG_XMII_CFG__ISOL	PMI_BIT13
/* For powersave in case of linkdown signaled by MDIO, the clocks in the
   xMII module and in the xMII Interface can be switched off automatically.
   The automatic switching off can be enabled by setting this parameter to 0.
   Constants
   0B OFF No automatic disable in case of link down
   1B ON Disable clocks in case of link down and switch interface off */
#define PMI_ICB_REG_XMII_CFG__CLKDIS	PMI_BIT12

/* PCDU_CFG - register format
*/
/* Configure Transmit Clock Delay
   Configure the delay of TX_CLK_D versus TX_CLK in steps of 500ps. The total
   configured delay is TD=unsigned(TXDLY)*500ps. This value comes from pin-straps. */
#define PMI_ICB_REG_PCDU_CFG__TXDLY_MASK	(PMI_BIT02 | PMI_BIT01 | PMI_BIT00)
/* Configure Receive Clock Delay
   Configure the delay of RX_CLK_D versus RX_CLK in steps of 500 ps. The
   resulting delay is TD = unsigned(RXDLY) * 500ps. This value comes from pin-straps. */
#define PMI_ICB_REG_PCDU_CFG__RXDLY_MASK	(PMI_BIT09 | PMI_BIT08 | PMI_BIT07)
/* PCDU Delay Setting Mode
   Either directly using pin-straps or through register programming of M and K values.
   0: DELAY Setting clock delay directly from pin-straps
   1: MK Setting M, K values */
#define PMI_ICB_REG_PCDU_CFG__RXDLY	PMI_BIT10

/* PCDU_TX_KVAL - register format
*/
#define PMI_ICB_REG_PCDU_TX_KVAL_DEF	0x000000F2

/* PCDU_RX_KVAL - register format
*/
#define PMI_ICB_REG_PCDU_RX_KVAL_DEF	0x000000F2


/* DSL VRX618 - MDI Register PSS[0]
*/

/** DSL VRX618, MDI Register PSS[0] - Index */
typedef enum
{
	e_mdi_reg_me0_dbw_dat  = 0x00,
	e_mdi_reg_me0_db_add   = 0x01,
	e_mdi_reg_me0_db_cmd   = 0x02,
	e_mdi_reg_me0_db_status = 0x03,
	e_mdi_reg_me0_dbr_dat  = 0x04,
	e_mdi_reg_me0_db_res   = 0x05,
	e_mdi_reg_me0_resrv_18 = 0x06,
	e_mdi_reg_me0_resrv_1c = 0x07,
} dsl_pmi_mdi_regs_me0_e;
#define DSL_PMI_MDI_REG_ME0_IDX_FIRST	e_mdi_reg_me0_dbw_dat
#define DSL_PMI_MDI_REG_ME0_IDX_LAST	e_mdi_reg_me0_resrv_1c

/* The status register is used internaly to trigger the command execution */
#define E_MDI_REG_ME0_DB_EXEC e_mdi_reg_me0_db_status


/* DSL VRX618 - MDI Register PSS[1]
*/

/** DSL VRX618, MDI Register PSS[1] - Index */
typedef enum
{
	e_mdi_reg_me1_dbw_dat  = 0x00,
	e_mdi_reg_me1_db_add   = 0x01,
	e_mdi_reg_me1_db_cmd   = 0x02,
	e_mdi_reg_me1_db_status = 0x03,
	e_mdi_reg_me1_dbr_dat  = 0x04,
	e_mdi_reg_me1_db_res   = 0x05,
	e_mdi_reg_me1_resrv_18 = 0x06,
	e_mdi_reg_me1_resrv_1c = 0x07,
} dsl_pmi_mdi_regs_me1_e;
#define DSL_PMI_MDI_REG_ME1_IDX_FIRST	e_mdi_reg_me1_dbw_dat
#define DSL_PMI_MDI_REG_ME1_IDX_LAST	e_mdi_reg_me1_resrv_1c

/* The status register is used internaly to trigger the command execution */
#define E_MDI_REG_ME1_DB_EXEC e_mdi_reg_me1_db_status


/* Debug Command Mask */
#define PMI_MDI_REG_ME_DB_CMD__MASK		0x0000000F
/* Debug Command - WR command flag */
#define PMI_MDI_REG_ME_DB_CMD__WR		0x00000000
/* Debug Command - RD command flag */
#define PMI_MDI_REG_ME_DB_CMD__RD		0x00000004
/* Debug Command - memory        (00 00b) */
#define PMI_MDI_REG_ME_DB_CMD__MEM		0x00000000
/* Debug Command - CORE register (00 01b) */
#define PMI_MDI_REG_ME_DB_CMD__CORE		0x00000001
/* Debug Command - AUX register  (00 10b) */
#define PMI_MDI_REG_ME_DB_CMD__AUX		0x00000002

/*
   PMI MDI::ME0_DB_CMD Register
*/
/* Debug Command - write memory */
#define PMI_MDI_REG_ME_DB_CMD__WR_MEM \
	(PMI_MDI_REG_ME_DB_CMD__WR | PMI_MDI_REG_ME_DB_CMD__MEM)
/* Debug Command - write CORE register */
#define PMI_MDI_REG_ME_DB_CMD__WR_CORE \
	(PMI_MDI_REG_ME_DB_CMD__WR | PMI_MDI_REG_ME_DB_CMD__CORE)
/* Debug Command - write AUX register */
#define PMI_MDI_REG_ME_DB_CMD__WR_AUX \
	(PMI_MDI_REG_ME_DB_CMD__WR | PMI_MDI_REG_ME_DB_CMD__AUX)

/* Debug Command - read memory */
#define PMI_MDI_REG_ME_DB_CMD__RD_MEM \
	(PMI_MDI_REG_ME_DB_CMD__RD | PMI_MDI_REG_ME_DB_CMD__MEM)
/* Debug Command - read CORE register */
#define PMI_MDI_REG_ME_DB_CMD__RD_CORE \
	(PMI_MDI_REG_ME_DB_CMD__RD | PMI_MDI_REG_ME_DB_CMD__CORE)
/* Debug Command - read AUX register */
#define PMI_MDI_REG_ME_DB_CMD__RD_AUX \
	(PMI_MDI_REG_ME_DB_CMD__RD | PMI_MDI_REG_ME_DB_CMD__AUX)

/*
   PMI MDI::ME0_DB_STATUS Register
*/
/* Stalled Flag (0: normal operation, 1: operation stalled, pending) */
#define PMI_MDI_REG_ME_DB_STATUS__STALL		PMI_BIT00
/* Failure Flag (0: normal operation, 1 operation failed) */
#define PMI_MDI_REG_ME_DB_STATUS__ERROR		PMI_BIT01
/* Ready flag (0: not ready, 1: ready)  */
#define PMI_MDI_REG_ME_DB_STATUS__READY		PMI_BIT02
/* Run Flag (0: HALT, 1: RUN) */
#define PMI_MDI_REG_ME_DB_STATUS__RUN		PMI_BIT04
/* Reset Applied Flag */
#define PMI_MDI_REG_ME_DB_STATUS__RST_APPLY	PMI_BIT05

#define PMI_MDI_REG_ME_DB_STATUS_ALL \
	( PMI_MDI_REG_ME_DB_STATUS__STALL \
	| PMI_MDI_REG_ME_DB_STATUS__ERROR \
	| PMI_MDI_REG_ME_DB_STATUS__READY \
	| PMI_MDI_REG_ME_DB_STATUS__RUN \
	| PMI_MDI_REG_ME_DB_STATUS__RST_APPLY)

#define PMI_MDI_REG_ME_DB_STATUS_FAILED \
	( PMI_MDI_REG_ME_DB_STATUS__ERROR \
	| PMI_MDI_REG_ME_DB_STATUS__RST_APPLY)


/** DSL PMI - Device IF 32 bit register */
typedef IFX_uint32_t  dsl_pmi_reg32_t;
/** DSL PMI - Device IF 32 bit register (volatile) */
typedef volatile dsl_pmi_reg32_t dsl_pmi_vreg32_t;
/** register width of the 32 Bit PMI IF register */
#define DSL_PMI_REG_WIDTH  (sizeof(dsl_pmi_reg32_t))



#ifndef __PACKED__
#	if defined (__GNUC__) || defined (__GNUG__)
		/* GNU C or C++ compiler */
#		define __PACKED__ __attribute__ ((packed))
#	else
		/* Byte alignment adjustment */
#		pragma pack(push,1)
#		define __PACKED__      /* nothing */
#	endif
#	define __PACKED_DEFINED__ 1
#endif

/*
   Packed defines
*/

#ifdef __PACKED_DEFINED__
#	if !(defined (__GNUC__) || defined (__GNUG__))
#		pragma pack(pop)
#	endif
#	undef __PACKED__
#	undef __PACKED_DEFINED__
#endif

#ifdef __cplusplus
/* extern "C" */
}
#endif

#endif	/* #define _DRV_DSL_PMI_REG_DEFINES_H */


