#ifndef _DRV_DSL_VRX618_DP_REG_DEFINES_H
#define _DRV_DSL_VRX618_DP_REG_DEFINES_H
/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   VRX618 Register Defines - Register Description for Clocking and Peripheral Interrupts
*/

#ifdef __cplusplus
extern "C"
{
#endif

#include <linux/bitops.h>


/* ======================================
   VRX618 Memory Map
*/
#define DSL_DP_MMAP_CLK_PER_BASE	0x00000000
#define DSL_DP_MMAP_HOST_REG_BASE	0x00010000
#define DSL_DP_MMAP_MEM_BASE_IPTC	0x00E00000

/* ======================================
   VRX618 Host Register
*/
#define DSL_DP_MMAP_HOST_REG(X)		(DSL_DP_MMAP_HOST_REG_BASE + (X))
#define DSL_DP_HOST_REG_APR7		DSL_DP_MMAP_HOST_REG(0x24)


/* ======================================
   PCIe - xBar Address decoding

   The internal modem address is generated out from the selected APR register (index)
   The APR value [4:0] replace the address[24:20].
   In resulting xBar address the BAR field will be reduced

          3               2 2   2 1     1 1
          1               3 2   0 9     6 5             8 7       3     0
         +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
   PCIe  |    BAR          | APR |        address offset                 |
   Addr  |                 | IDX |                                       |
         +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
                              |
                              |
                              |             |                |
                              +---------->  +----------------+
                            +-------------  |                | APR 3
                            |               +----------------+
                            |               |                | APR 4
                            |               +----------------+
                            |               |                | APR ...
                            |
                            |
                        ---------
          3           2 2       2 1     1 1
          1           5 4       0 9     6 5             8 7       3     0
         +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
   xBar  |    BAR      | APR Reg |        address offset                 |
   Addr  |             |  value  |                                       |
         +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/

#define DSL_DP_PCIE_ADDR_OFF_POS	0
#define DSL_DP_PCIE_ADDR_OFF_MASK	0x000FFFFF
#define DSL_DP_PCIE_ADDR_APR_IDX_POS	20
#define DSL_DP_PCIE_ADDR_APR_IDX_MASK	0x07
#define DSL_DP_PCIE_ADDR_BAR_POS	23
#define DSL_DP_PCIE_ADDR_BAR_MASK	0x1FF

#define DSL_DP_XBAR_ADDR_OFF_POS	0
#define DSL_DP_XBAR_ADDR_OFF_MASK	0x000FFFFF
#define DSL_DP_XBAR_ADDR_APR_VAL_POS	20
#define DSL_DP_XBAR_ADDR_APR_VAL_MASK	0x1F
#define DSL_DP_XBAR_ADDR_BAR_POS	25
#define DSL_DP_XBAR_ADDR_BAR_MASK	0x07F

#define DSL_DP_XBAR_ADDR_ARP_VAL_GET(XBAR_ADDR) \
	(((XBAR_ADDR) >> DSL_DP_XBAR_ADDR_APR_VAL_POS) & DSL_DP_XBAR_ADDR_APR_VAL_MASK)



/* ===========================================
   Clocking and Peripheral Interrupts register
*/

#define DSL_DP_MMAP_CLK_PER_REG(X)	(DSL_DP_MMAP_CLK_PER_BASE + (X))
#define DSL_DP_CLK_PER_REG_OSCCFG	DSL_DP_MMAP_CLK_PER_REG(0x00)

/* Core Clock Switch
   0: HS Core Clock is connected to CORE_CLK output of PLLA
   1: LS Core Clock is connected to Peripheral clock */
#define CLK_PER_OSCCFG__SWCK		BIT(31)
/* Peripheral Clock Switch
   0: HS Peripheral Clock is connected to PER_CLK output of PLLA
   1: SS Peripheral Clock is connected to ALT_PER_CLK output of PLLC
      (for speed sorted devices only) */
#define CLK_PER_OSCCFG__PERS		BIT(30)
/* XAUI mode enable - Enables or disables XAUI mode clocking */
#define CLK_PER_OSCCFG__XAUI		BIT(28)
/* Host I/F and ACA DMA Power Down - Cuts the clock input to the Host i/f and ACA DMA
   0: CLKIN_ACTIVE Clock input is active
   1: POWER_DOWN Power Down (no clock) */
#define CLK_PER_OSCCFG__HOSTIFPD	BIT(27)
/* ACA Xbar Power Down - Cuts the clock input to the ACA Xbar */
#define CLK_PER_OSCCFG__ACAXPD		BIT(26)
/* Temperature Sensor Power Down
   Not used. Temperature sensor is powered down using GPIOPD */
#define CLK_PER_OSCCFG__TSPD		BIT(25)
/* GPIO Power Down */
#define CLK_PER_OSCCFG__GPIOPD		BIT(24)
/* Orion Xbar Power Down */
#define CLK_PER_OSCCFG__OXPD		BIT(23)
/* On-Chip Memory Power Down */
#define CLK_PER_OSCCFG__OCMPD		BIT(22)
/* PCIe and SGMII AXI Power Down */
#define CLK_PER_OSCCFG__PSAD		BIT(19)
/* Power Down NTR logic - Controls the power up signal to NTR logic (both CO and CPE) */
#define CLK_PER_OSCCFG__PDN		BIT(18)
/* Power Down PLLA */
#define CLK_PER_OSCCFG__PDA		BIT(17)
/* AFE I/F Power Down - Cuts the clock input to the AFEIF_CLK domain when enabled */
#define CLK_PER_OSCCFG__APD		BIT(16)
/* PSS Peripheral Half-clock Power Down */
#define CLK_PER_OSCCFG__HPPPD		BIT(15)
/* PSS Peripheral clock Power Down */
#define CLK_PER_OSCCFG__PPPD		BIT(14)
/* Core Power Down */
#define CLK_PER_OSCCFG__CPD		BIT(13)
/* Core Half-clock Power Down */
#define CLK_PER_OSCCFG__HCPD		BIT(12)
/* IPTC Peripheral Clock Power Down */
#define CLK_PER_OSCCFG__IPD		BIT(11)
/* IPTC Peripheral Half Clock Power Down */
#define CLK_PER_OSCCFG__HIPD		BIT(10)
/* PMD Peripheral Clock Power Down */
#define CLK_PER_OSCCFG__PPD		BIT(9)
/* PMD Peripheral Half Clock Power Down */
#define CLK_PER_OSCCFG__HPPD		BIT(8)
/* SPI Master Core Clock Power Down */
#define CLK_PER_OSCCFG__SPIM1PD		BIT(7)
/* SPI Slave Core Clock Power Down */
#define CLK_PER_OSCCFG__SPIS1PD		BIT(6)
/* I2C Core Clock Power Down */
#define CLK_PER_OSCCFG__I2CPD		BIT(5)
/* xGMII Core Clock Power Down */
#define CLK_PER_OSCCFG__XGCPD		BIT(4)
/* xGMII Interface Clock Power Down */
#define CLK_PER_OSCCFG__XGIPD		BIT(3)
/* ICB Core Clock Power Down */
#define CLK_PER_OSCCFG__ICBCPD		BIT(2)
/* ICB Interface Clock Power Down */
#define CLK_PER_OSCCFG__ICBIPD		BIT(1)
/* ICB PCDU Clock Power Down */
#define CLK_PER_OSCCFG__ICBPPD		BIT(0)

/* OSCCFG default / reset value = 0x0A050FB8 (Spec 1.3.2) */
#define DSL_DP_CLK_PER_REG_OSCCFG_DEF \
	(  CLK_PER_OSCCFG__HOSTIFPD \
	 | CLK_PER_OSCCFG__TSPD \
	 | CLK_PER_OSCCFG__PDN \
	 | CLK_PER_OSCCFG__APD \
	 | CLK_PER_OSCCFG__IPD \
	 | CLK_PER_OSCCFG__HIPD \
	 | CLK_PER_OSCCFG__PPD \
	 | CLK_PER_OSCCFG__HPPD \
	 | CLK_PER_OSCCFG__SPIM1PD \
	 | CLK_PER_OSCCFG__I2CPD \
	 | CLK_PER_OSCCFG__XGCPD \
	 | CLK_PER_OSCCFG__XGIPD )

/* OSCCFG - power up all clocks */
#define DSL_DP_CLK_PER_REG_OSCCFG_ALL_ON	0x00000000

/* OSCCFG - operation value, required clocks for operation
   Note: '1' = clock disabled */
#define DSL_DP_CLK_PER_REG_OSCCFG_USE \
	(  CLK_PER_OSCCFG__TSPD \
	 | CLK_PER_OSCCFG__PDN \
	 | CLK_PER_OSCCFG__APD \
	 | CLK_PER_OSCCFG__SPIM1PD \
	 | CLK_PER_OSCCFG__I2CPD \
	 | CLK_PER_OSCCFG__XGCPD \
	 | CLK_PER_OSCCFG__XGIPD )


/* VRX618 IPTC - SIFS setup
*/

#define DSL_DP_MMAP_MEM_OFF_IPTC_SIFS	0x00040000

#define DSL_DP_MMAP_IPTC_SIFS_REG(X) \
	(DSL_DP_MMAP_MEM_BASE_IPTC + DSL_DP_MMAP_MEM_OFF_IPTC_SIFS + (X))


/** IPTC - SIFS TX_IN Ring Start Address Register */
#define DSL_DP_IPTC__SIFS_TX_IN_BASE_OFF	0x48
/** VRX618 IPTC - SIFS TX_IN Ring Size Register */
#define DSL_DP_IPTC__SIFS_TX_IN_SIZE_OFF	0x4C

/** IPTC - SIFS TX_OUT Ring Start Address Register */
#define DSL_DP_IPTC__SIFS_TX_OUT_BASE_OFF	0x54
/** IPTC - SIFS TX_OUT Ring Size Register */
#define DSL_DP_IPTC__SIFS_TX_OUT_SIZE_OFF	0x58

/** IPTC - SIFS RX_IN Ring Start Address Register */
#define DSL_DP_IPTC__SIFS_RX_IN_BASE_OFF	0x60
/** IPTC - SIZE SIFS RX_IN Ring Size Register */
#define DSL_DP_IPTC__SIFS_RX_IN_SIZE_OFF	0x64

/** IPTC - SIFS RX_OUT Ring Start Address Register */
#define DSL_DP_IPTC__SIFS_RX_OUT_BASE_OFF	0x6C
/** IPTC - SIFS RX_OUT Ring Size Register */
#define DSL_DP_IPTC__SIFS_RX_OUT_SIZE_OFF	0x70

#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_DSL_VRX618_DP_REG_DEFINES_H */


