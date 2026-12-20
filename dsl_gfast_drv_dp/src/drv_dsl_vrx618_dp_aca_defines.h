#ifndef _DRV_DSL_VRX618_DP_ACA_DEFINES_H
#define _DRV_DSL_VRX618_DP_ACA_DEFINES_H
/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/



/** \file
   DSL G.Fast VRX618 Datapath Driver - ACA HW and register defines
*/

#ifdef __cplusplus
extern "C"
{
#endif


/** ACA SRAM Location */
#define DSL_DP_ACA_SRAM_BASE		0x100000
/** ACA SRAM size (project specific) */
#define DSL_DP_ACA_SRAM_SIZE		0x2000
/** ACA FW access size */
#define DSL_DP_ACA_ACC_FW_SIZE		0x400


#define ___ACA_MEM_MAP
/* ======================================
   ACA Memory map
   ====================================== */

#define MMAP_HOST_IF_BASE	0x00050000
#define MMAP_GENRISC_SPRAM_BASE	0x0005C000
#define MMAP_GENRISC_BASE	0x0005D000
#define MMAP_MAC_HT_EXT_BASE	0x0005D400
#define MMAP_ACA_DMA_BASE	0x00060000
#define MMAP_ACA_SSX0_BASE	0x00180000


#define ___ACA_MEM_MAP_HOST_IF
/* ======================================
   Host Interface Register
*/
#define MMAP_HOST_IF_REG(X)	(MMAP_HOST_IF_BASE + (X))

#define ACA_HIF_TXIN_CONV_CFG		MMAP_HOST_IF_REG(0x14)
#define ACA_HIF_TXOUT_CONV_CFG		MMAP_HOST_IF_REG(0x18)
#define ACA_HIF_RXIN_CONV_CFG		MMAP_HOST_IF_REG(0x1C)
#define ACA_HIF_RXOUT_CONV_CFG		MMAP_HOST_IF_REG(0x20)

#define ACA_HIF_TXIN_COUNTERS		MMAP_HOST_IF_REG(0x44)
#define ACA_HIF_TXOUT_COUNTERS		MMAP_HOST_IF_REG(0x48)
#define ACA_HIF_RXIN_COUNTERS		MMAP_HOST_IF_REG(0x4c)
#define ACA_HIF_RXOUT_COUNTERS		MMAP_HOST_IF_REG(0x50)

#define ACA_HIF_TX_RING_CFG		MMAP_HOST_IF_REG(0x98)
#define ACA_HIF_RX_RING_CFG		MMAP_HOST_IF_REG(0x9C)

#define ACA_HIF_HOST_TYPE		MMAP_HOST_IF_REG(0xA0)
#define ACA_HIF_TX_IN_COUNTERS_UPDATE	MMAP_HOST_IF_REG(0xA8)
#define ACA_HIF_TX_OUT_COUNTERS_UPDATE	MMAP_HOST_IF_REG(0xAC)
#define ACA_HIF_RX_IN_COUNTERS_UPDATE	MMAP_HOST_IF_REG(0xB0)
#define ACA_HIF_RX_OUT_COUNTERS_UPDATE	MMAP_HOST_IF_REG(0xB4)

 /* UMT Message trigger */
#define ACA_HIF_RXIN_HD_ACCUM_ADD	MMAP_HOST_IF_REG(0xC8)

#define ACA_HIF_UMT_ORDER_CFG		MMAP_HOST_IF_REG(0x234)
/* TXOUT Maximum Host Descriptor Configuration Register */
#define ACA_HIF_TX_OUT_MAX_HD		MMAP_HOST_IF_REG(0x240)
/* RXOUT Maximum Host Descriptor Configuration Register */
#define ACA_HIF_RX_OUT_MAX_HD		MMAP_HOST_IF_REG(0x244)

#define ACA_HIF_ADDR(HIF_OFF)		MMAP_HOST_IF_REG(HIF_OFF)

/* ======================================
   Host Interface Register Definitions
*/

/* ACA TX/RX IN/OUT CONV_CFG register format
*/
#define CONV_CFG_HD_DESC_IN_DW
#define CONV_CFG_HD_DESC_IN_DW_POS	0
#define CONV_CFG_HD_DESC_IN_DW_MASK	(0x7u << CONV_CFG_HD_DESC_IN_DW_POS)
#define CONV_CFG_PD_DESC_IN_DW
#define CONV_CFG_PD_DESC_IN_DW_POS	4
#define CONV_CFG_PD_DESC_IN_DW_MASK	(0x7u << CONV_CFG_PD_DESC_IN_DW_POS)
#define CONV_CFG_BYTE_SWAP_EN		BIT(28)


/* ACA TX/RX IN/OUT COUNTERS register format
*/
#define ACA_HIF_COUNTERS_PP_BUFS		2
#define ACA_HIF_COUNTERS_PENDING_JOB
#define ACA_HIF_COUNTERS_PENDING_JOB_POS	8
#define ACA_HIF_COUNTERS_PENDING_JOB_MASK	(0x3u << ACA_HIF_COUNTERS_PENDING_JOB_POS)
#define ACA_HIF_COUNTERS_AVAIL_BUF
#define ACA_HIF_COUNTERS_AVAIL_BUF_POS		16
#define ACA_HIF_COUNTERS_AVAIL_BUF_MASK		(0x3u << ACA_HIF_COUNTERS_AVAIL_BUF_POS)

#define ACA_PENDING_JOB		0x00000300
#define ACA_PENDING_JOB_S	8
#define ACA_AVAIL_BUF		0x00030000
#define ACA_AVAIL_BUF_S		16
#define ACA_PP_BUFS		2

/* ACA ACA_TX_RING_CFG register format
*/
#define RING_CFG_OUT_RING_SIZE
#define RING_CFG_OUT_RING_SIZE_POS 0
#define RING_CFG_OUT_RING_SIZE_MASK (0xFFFFu << RING_CFG_OUT_RING_SIZE_POS)

/* ACA TX/RX IN/OUT COUNTERS_UPDATE register format
*/
#define COUNTERS_TIMER
#define COUNTERS_TIMER_POS 16
#define COUNTERS_TIMER_MASK (0xFFFFu << COUNTERS_TIMER_POS)


#define ___ACA_MEM_MAP_MAC_HT_EXT
/* ======================================
   MAC_HT_EXTENSION
*/
#define MMAP_MAC_HT_EXT_REG(X)	(MMAP_MAC_HT_EXT_BASE + (X))

#define ACA_HT_GCLK_ENABLE		MMAP_MAC_HT_EXT_REG(0)
#define ACA_HT_SW_RST_RELEASE		MMAP_MAC_HT_EXT_REG(0x4)
#define ACA_HT_SW_RST_ASSERT		MMAP_MAC_HT_EXT_REG(0x1C)
#define ACA_HT_OCP_ARB_ACC_PAGE_REG	MMAP_MAC_HT_EXT_REG(0x1C4)
#define ACA_HT_AHB_ARB_HP_REG		MMAP_MAC_HT_EXT_REG(0x1C8)

#define ACA_HT_ADDR(HT_OFF)		MMAP_MAC_HT_EXT_REG(HT_OFF)

/* ACA_HT_SW_RST_ASSRT register
*/
#define ACA_HT_SW_RST_GENRISC		BIT(14)
#define ACA_HT_SW_RST_RXOUT		BIT(26)
#define ACA_HT_SW_RST_RXIN		BIT(27)
#define ACA_HT_SW_RST_TXOUT		BIT(28)
#define ACA_HT_SW_RST_TXIN		BIT(29)
#define ACA_HT_SW_RST_HOSTIF_REG	BIT(30)

#define ACA_HT_SW_RST_ALL \
	(  ACA_HT_SW_RST_GENRISC \
	 | ACA_HT_SW_RST_HOSTIF_REG \
	 | ACA_HT_SW_RST_RXOUT \
	 | ACA_HT_SW_RST_RXIN \
	 | ACA_HT_SW_RST_TXOUT \
	 | ACA_HT_SW_RST_TXIN)


#define ___ACA_MEM_MAP_GNRC_SPRAM
/* ======================================
   Genrisc FW Configuration
*/
#define MMAP_GNRC_SPRAM_REG(X)	(MMAP_GENRISC_SPRAM_BASE + (X))

#define ACA_GNRC_EN_TASK_BITMAP		MMAP_GNRC_SPRAM_REG(0x34)

/* -X 0x5C0D4 -c 5 */
/* Activation Counter */
#define ACA_GNRC_ACT_TOTAL_CNT		MMAP_GNRC_SPRAM_REG(0xD4)
#define ACA_GNRC_ACT_TXIN_CNT		MMAP_GNRC_SPRAM_REG(0xD8)
#define ACA_GNRC_ACT_TXOUT_CNT		MMAP_GNRC_SPRAM_REG(0xDC)
#define ACA_GNRC_ACT_RXIN_CNT		MMAP_GNRC_SPRAM_REG(0xE0)
#define ACA_GNRC_ACT_RXOUT_CNT		MMAP_GNRC_SPRAM_REG(0xE4)


/* -X 0x5C0E8 -c 4 */
/* Host Descriptor counter (TX/RX IN/OUT) */
#define ACA_GNRC_HD_TXIN_CNT		MMAP_GNRC_SPRAM_REG(0xE8)
#define ACA_GNRC_HD_TXOUT_CNT		MMAP_GNRC_SPRAM_REG(0xEC)
#define ACA_GNRC_HD_RXIN_CNT		MMAP_GNRC_SPRAM_REG(0xF0)
#define ACA_GNRC_HD_RXOUT_CNT		MMAP_GNRC_SPRAM_REG(0xF4)

#define ACA_GNRC_ADDR(GNRC_OFF)		MMAP_GNRC_SPRAM_REG(GNRC_OFF)


#define ___ACA_MEM_MAP_GNRC
/* ======================================
   Genrisc
*/
#define MMAP_GNRC_REG(X)		(MMAP_GENRISC_BASE + (X))
#define ACA_GNRC_REG_STOP_OP		MMAP_GNRC_REG(0x60)
#define ACA_GNRC_REG_CONTINUE_OP	MMAP_GNRC_REG(0x64)
#define ACA_GNRC_REG_START_OP		MMAP_GNRC_REG(0x90)


#define ___ACA_MEM_MAP_ACA_DMA
/* ======================================
   ACA DMA Register
*/
#define MMAP_ACA_DMA_REG(X)		(MMAP_ACA_DMA_BASE + (X))

#define ACA_ADMA_ID		MMAP_ACA_DMA_REG(0x8)
#define ACA_ADMA_CTRL		MMAP_ACA_DMA_REG(0x10)
#define ACA_ADMA_CPOLL		MMAP_ACA_DMA_REG(0x14)
#define ACA_ADMA_CS		MMAP_ACA_DMA_REG(0x18)
#define ACA_ADMA_CCTRL		MMAP_ACA_DMA_REG(0x1C)
#define ACA_ADMA_CDBA		MMAP_ACA_DMA_REG(0x20)
#define ACA_ADMA_CDLEN		MMAP_ACA_DMA_REG(0x24)
#define ACA_ADMA_CIS		MMAP_ACA_DMA_REG(0x28)
#define ACA_ADMA_CIE		MMAP_ACA_DMA_REG(0x2C)

#define ACA_ADMA_PS		MMAP_ACA_DMA_REG(0x40)
#define ACA_ADMA_PCTRL		MMAP_ACA_DMA_REG(0x44)

/* ======================================
   ACA DMA Register Definitions
*/

/* ACA_ADMA_ID register format
*/
#define ACA_ADMA_ID_REV
#define ACA_ADMA_ID_REV_POS	0
#define ACA_ADMA_ID_REV_MASK	(0x1Fu << ACA_ADMA_ID_REV_POS)
#define ACA_ADMA_ID_ID
#define ACA_ADMA_ID_ID_POS	8
#define ACA_ADMA_ID_ID_MASK	(0xFFu << ACA_ADMA_ID_ID_POS)
#define ACA_ADMA_ID_PRTNR
#define ACA_ADMA_ID_PRTNR_POS	16
#define ACA_ADMA_ID_PRTNR_MASK	(0xFu << ACA_ADMA_ID_PRTNR_POS)
#define ACA_ADMA_ID_CHNR
#define ACA_ADMA_ID_CHNR_POS	20
#define ACA_ADMA_ID_CHNR_MASK	(0x7Fu << ACA_ADMA_ID_CHNR_POS)

/* ACA_ADMA_CTRL register format
*/
#define ACA_ADMA_CTRL_PKTARB	BIT(31)	/* Packet Arbitration */
#define ACA_ADMA_CTRL_MDC	BIT(15)	/* Meta data copy */
#define ACA_ADMA_CTRL_DDBR	BIT(14)	/* Dynamic Burst */
#define ACA_ADMA_CTRL_DCNF	BIT(13)	/* Descriptor Length CFG*/
#define ACA_ADMA_CTRL_ENBE	BIT(9)	/* Byte Enable */
#define ACA_ADMA_CTRL_DRB	BIT(8)	/* Descriptor read back */
#define ACA_ADMA_CTRL_DSRAM	BIT(1)	/* Dedicated Descriptor Access port Enable */
#define ACA_ADMA_CTRL_RST	BIT(0)	/* Global Reset */

/* ADMA_CPOLL - register format
*/
#define ACA_ADMA_CPOLL_EN	BIT(31)
#define ACA_ADMA_CPOLL_CNT
#define ACA_ADMA_CPOLL_CNT_POS	4
#define ACA_ADMA_CPOLL_CNT_MASK	(0xFFFu >> ACA_ADMA_CPOLL_CNT_POS)
#define ACA_ADMA_CPOLL_CNT_DEF	24

/* ADMA_CCTRL - register format
*/
#define ACA_ADMA_CCTRL_RST	BIT(1)	/* Channel Reset */
#define ACA_ADMA_CCTRL_ONOFF	BIT(0)	/* Channel On/Off */

/* ADMA_CI - register format
*/
#define ACA_ADMA_CI_EOP		BIT(1)
#define ACA_ADMA_CI_DUR		BIT(2)
#define ACA_ADMA_CI_DESCPT	BIT(3)
#define ACA_ADMA_CI_CHOFF	BIT(4)
#define ACA_ADMA_CI_RDERR	BIT(5)
#define ACA_ADMA_CI_ALL \
	(  ACA_ADMA_CI_EOP \
	 | ACA_ADMA_CI_DUR \
	 | ACA_ADMA_CI_DESCPT \
	 | ACA_ADMA_CI_CHOFF \
	 | ACA_ADMA_CI_RDERR)

/* ADMA_PCTRL - DMA PORT BIT register format
*/
#define ACA_ADMA_PCTRL_FLUSH	16
#define ACA_ADMA_PCTRL_TXENDI		/* TX DIR Endianess */
#define ACA_ADMA_PCTRL_TXENDI_POS	10
#define ACA_ADMA_PCTRL_TXENDI_MASK	(0x3u << ACA_ADMA_PCTRL_TXENDI_POS)
#define ACA_ADMA_PCTRL_RXENDI		/* RX DIR Endianess */
#define ACA_ADMA_PCTRL_RXENDI_POS	8
#define ACA_ADMA_PCTRL_RXENDI_MASK	(0x3u << ACA_ADMA_PCTRL_RXENDI_POS)
#define ACA_ADMA_PCTRL_TXBL		/* TX burst 2/4/8 */
#define ACA_ADMA_PCTRL_TXBL_POS		4
#define ACA_ADMA_PCTRL_TXBL_MASK	(0x3u << ACA_ADMA_PCTRL_TXBL_POS)
#define ACA_ADMA_PCTRL_RXBL		/* RX burst 2/4/8 */
#define ACA_ADMA_PCTRL_RXBL_POS		2
#define ACA_ADMA_PCTRL_RXBL_MASK	(0x3u << ACA_ADMA_PCTRL_RXBL_POS)
#define ACA_ADMA_PCTRL_RXBL16		BIT(0) /* RX burst of 16 */
#define ACA_ADMA_PCTRL_TXBL16		BIT(1) /* TX burst of 16 */


/* ======================================
   XBAR SSX0
*/
#define ACA_SSX0_IA_BASE(id)		(MMAP_ACA_SSX0_BASE + (((id) - 1) << 10))
#define ACA_SSX0_AGENT_CTRL(id)		(ACA_SSX0_IA_BASE(id) + 0x20)
#define ACA_SSX0_AGENT_STATUS(id)	(ACA_SSX0_IA_BASE(id) + 0x28)

/* ACA_SSX0_AGENT_CTRL Register */
#define ACA_SSX0_AGENT_CTRL_CORE_RST		BIT(0)
#define ACA_SSX0_AGENT_CTRL_REJECT		BIT(4)

/* ACA_SSX0_AGENT_STATUS Register */
#define ACA_SSX0_AGENT_STATUS_CORE_RST		BIT(0)
#define ACA_SSX0_AGENT_STATUS_ACTIVE		BIT(4)
#define ACA_SSX0_AGENT_STATUS_RESP_WAITING	BIT(5)
#define ACA_SSX0_AGENT_STATUS_BURST		BIT(6)
#define ACA_SSX0_AGENT_STATUS_READEX		BIT(7)
#define ACA_SSX0_AGENT_STATUS_REJECT_ALL \
	(  ACA_SSX0_AGENT_STATUS_ACTIVE \
	 | ACA_SSX0_AGENT_STATUS_RESP_WAITING \
	 | ACA_SSX0_AGENT_STATUS_BURST \
	 | ACA_SSX0_AGENT_STATUS_READEX)



/* SONIC xBar: Initiator Agent (IA)
*/
enum dsl_dp_aca_xbar_ia_e
{
	/* IA04: ACA Access - OCP Master (Host IF SubMod) */
	e_aca_acc_ia04 = 4,
	/* IA06: ACA Master - APB Master (Host IF SubMod) */
	e_aca_m_ia06 = 6
};

#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_DSL_VRX618_DP_ACA_DEFINES_H */


