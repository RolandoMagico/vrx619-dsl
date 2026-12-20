/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/


/** \file
   DSL G.Fast VRX618 Datapath Driver - ACA handling
*/


#include "vrx618_aca_dc_platform_data.h"
#include "drv_dsl_vrx618_dp_config.h"
#include "drv_dsl_vrx618_dp_osmap.h"

#include "drv_dsl_vrx618_dp_if.h"

#include "drv_dsl_vrx618_dp_reg_defines.h"
#include "drv_dsl_vrx618_dp.h"
#include "drv_dsl_vrx618_dp_aca_defines.h"
#include "drv_dsl_vrx618_dp_aca_fw_if.h"
#include "drv_dsl_vrx618_dp_aca.h"

#define TODO_VALUE_0	0


#ifdef DSL_DP_STATIC
#	undef DSL_DP_STATIC
#endif

#if defined(DSL_DP_DEBUG) && (DSL_DP_DEBUG == 1)
#	define DSL_DP_STATIC
#else
#	define DSL_DP_STATIC	DSL_DP_STATIC
#endif


#define dpos_memcpy_toio(DEST, SRC, SIZE) \
	/*lint -e{717}*/ \
	do { \
		DSL_DP_TRACE_MISC(("DSL_DP(%s): memcpy_toio(0x%08X, 0x%08X, 0x%X)\n", \
			__func__, (unsigned int)(DEST), (unsigned int)(SRC), (unsigned int)(SIZE))); \
		memcpy_toio((DEST), (SRC), (SIZE));\
	} while(0)

/* =========================================
   IPTC Access - Memory and register mapping
*/

/* ==================================================
   IPTC - TX System Interface Configuration Registers
*/
#define MMAP_IPTC_TX_SYSIF_BASE		0x00040000
#define MMAP_IPTC_TX_SYSIF_REG(X)	(MMAP_IPTC_TX_SYSIF_BASE + (X))

/* IPTC - SIFS TX Descriptor Classification Register */
#define IPTC_TX_SYSIF_SIFS_DESC_CLASS	MMAP_IPTC_TX_SYSIF_REG(0x44)

/* IPTC - SIFS_DESC_CLASS::DISC_DISCARD
   0: DISABLE All Descriptors added to Descriptor queues
   1: ENABLE All Descriptors released to SoC (added to release ring)
      without reading data */
#define IPTC_TX_SIFS_DESC_CLASS_DISC_DISCARD
#define IPTC_TX_SIFS_DESC_CLASS_DISC_DISCARD_POS	16
#define IPTC_TX_SIFS_DESC_CLASS_DISC_DISCARD_MASK	(0x1u << IPTC_TX_SIFS_DESC_CLASS_DISC_DISCARD_POS)


/* ================================================
   IPTC - RX System Interface Port Registers Domain
*/

#define MMAP_IPTC_RX_SYSIF_PORT_BASE	0x0002C000
#define MMAP_IPTC_RX_SYSIF_PORT_REG(X)	(MMAP_IPTC_RX_SYSIF_PORT_BASE + (X))

/* IPTC - DMA1 RX system Interface Logic Control 1 */
#define IPTC_RX_SYSIF_PORT_DMA1SL_P0_CTRL1	MMAP_IPTC_RX_SYSIF_PORT_REG(0x08)


/* IPTC - DMA1SL_P0_CTRL1::RST - Bearer Reset Bit
   Triggers a reset procedure in DMA1 RX system interface logic. Causes
   the system interface logic to mask both word level and chunk level
   availability from system interface and execute all commands in the
   command FIFO. When the command FIFO is empty, this bit is reset to 0,
   indicating that the reset procedure is over. FW is expected to set this bit
   only after the egress window close command. */
#define IPTC_RX_SYSIF_PORT_DMA1SL_P0_CTRL1_RST
#define IPTC_RX_SYSIF_PORT_DMA1SL_P0_CTRL1_RST_POS	0
#define IPTC_RX_SYSIF_PORT_DMA1SL_P0_CTRL1_RST_MASK	(0x1 << IPTC_RX_SYSIF_PORT_DMA1SL_P0_CTRL1_RST_POS)


#define ACA_LOOP_CNT	5000 /* 1000 */
static int aca_start__magic_check(
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	u32 addr;
	int timeout_cnt = ACA_LOOP_CNT;
	u32 offset = offsetof(struct dsl_dp_aca_hif_s, magic);

	DSL_DP_FCT_TRACE;

	if ((p_fw_info->host_init.aca_init_start_addr == 0) &&
	    (DSL_DP_GLOBAL_CFG_ACA_FW_IF_LOC == 0))
	{
		pr_err("DSL_DP(%s): missing init start address\n", __func__);
		return -1;
	}
	addr = (DSL_DP_GLOBAL_CFG_ACA_FW_IF_LOC) ?
		DSL_DP_GLOBAL_CFG_ACA_FW_IF_LOC : p_fw_info->host_init.aca_init_start_addr;

	while (timeout_cnt-- &&
			(DSL_DP_RD32_NLOG(addr + offset,
			 DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data)) != ACA_HIF_INIT_MAGIC))
		{udelay(500);}

	if ((timeout_cnt < 0) &&
	    !(DSL_DP_SETUP_CNTRL_SIMULATON_ISSET))
	{
		pr_err("%s - init failed, no magic (0x%08X)\n",
			__func__,
			DSL_DP_RD32(addr + offset, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data)));
		return 0;
	}

	return 1;
}

/* Setup:
   - keep max DMA channels --> (p_aca_dma->adma_chans)

[  190.970000] xxx_aca_dma_init__cntl - enter
[  190.980000]  RD32[0xF4000000 + 0x060010] = 0x8004E302
[  190.980000]  RD32[0xF4000000 + 0x060010] = 0x00044202
[  190.980000]  WR32[0xF4000000 + 0x060010] = 0x00044203
[  190.990000]  RD32[0xF4000000 + 0x060008] = 0x00C24C0A
[  191.000000]  RD32[0xF4000000 + 0x060010] = 0x00044202
[  191.000000]  WR32[0xF4000000 + 0x060010] = 0x8004E302
[  191.000000]  WR32[0xF4000000 + 0x060014] = 0x80000080
*/
static int aca_dma_init__cntl(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_aca_dma_s *p_aca_dma,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	int timeout_cnt = 5000;
	u32 regval = 0;

	DSL_DP_FCT_TRACE;

	/* Global software reset CDMA */
	DSL_DP_RD_MOD_WR(ACA_ADMA_CTRL, ACA_ADMA_CTRL_RST,
		ACA_ADMA_CTRL_RST, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	while ( timeout_cnt-- &&
	        (DSL_DP_RD32_NLOG(ACA_ADMA_CTRL,
			DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data)) & ACA_ADMA_CTRL_RST) )
	{
		udelay(500);
	}
	if ((timeout_cnt < 0) &&
	    !(DSL_DP_SETUP_CNTRL_SIMULATON_ISSET))
	{
		DSL_DP_RD32(ACA_ADMA_CTRL, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
		pr_err("DSL_DP(%s): - Reset ADMA_CTRL failed\n", __func__);
		return -1;
	}

	/* keep max dma channels for later usage */
	regval = DSL_DP_RD32(ACA_ADMA_ID, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	p_aca_dma->adma_chans = REG_MASKED_FLAGS_GET(regval, ACA_ADMA_ID_CHNR);

	/*
	 * Enable Packet Arbitration
	 * Enable Meta data copy
	 * Enable Dedicated Descriptor port
	 */
	regval = DSL_DP_RD32(ACA_ADMA_CTRL, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	regval |= ACA_ADMA_CTRL_PKTARB | ACA_ADMA_CTRL_MDC | ACA_ADMA_CTRL_DSRAM;
	regval |= ACA_ADMA_CTRL_ENBE;	/* Enable byte enable */
	regval |= ACA_ADMA_CTRL_DCNF;	/* 2DW descriptor format */
	regval |= ACA_ADMA_CTRL_DDBR;	/* Descriptor read back */
	regval |= ACA_ADMA_CTRL_DRB;	/* Dynamic burst read */
	DSL_DP_WR32(ACA_ADMA_CTRL, regval, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	/* Polling cnt cfg */
	DSL_DP_WR32(ACA_ADMA_CPOLL,
		(ACA_ADMA_CPOLL_EN | NAMED_MASKED_FLAGS_DEF(ACA_ADMA_CPOLL_CNT)),
		DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	return 0;
}

static int aca_dma_init__port(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	u32 regval = 0;

	DSL_DP_FCT_TRACE;

	DSL_DP_WR32(ACA_ADMA_PS, 0, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	regval = DSL_DP_RD32(ACA_ADMA_PCTRL, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	regval |= ACA_ADMA_PCTRL_RXBL16;
	regval |= ACA_ADMA_PCTRL_TXBL16;
	REG_MASKED_FLAGS_SET(regval, 0, ACA_ADMA_PCTRL_RXBL);
	REG_MASKED_FLAGS_SET(regval, 0, ACA_ADMA_PCTRL_TXBL);
	REG_MASKED_FLAGS_SET(regval, 0, ACA_ADMA_PCTRL_TXENDI);
	REG_MASKED_FLAGS_SET(regval, 0, ACA_ADMA_PCTRL_RXENDI);
	DSL_DP_WR32(ACA_ADMA_PCTRL, regval, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	return 0;
}

/* Clear descriptor list memory */
static int aca_dma_init__desc_list_clear(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	u32 ch_id, dbase;

	DSL_DP_FCT_TRACE;

	DSL_DP_DBG_PRINT(("DSL_DP(%s): p_fw_info->chan_num=%d)\n",
		__func__, p_fw_info->chan_num));
	for (ch_id = 0; ch_id < p_fw_info->chan_num; ch_id++)
	{
		dbase = p_fw_info->adma_desc_base[ch_id];
		DSL_DP_DBG_PRINT(("\tch_id=0x%X, dbase=0x%08lX + 0x%08X, dlen=%d\n",
			ch_id, DSL_DP_PCIE_PHY_ADDR_L_GET(p_if_data), dbase, 8));
		/* ToDo - clarify length, currently fixed to 8 */
		memset_io((u8 *)(DSL_DP_PCIE_VIRT_ADDR_L_GET(p_if_data) + dbase), 0, 8);
	}
	mb();

	return 0;
}

static int aca_dma_init__channel(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	int timeout_cnt;
	u32 ch_id, dbase, dlen = DSL_DP_ACA_DESC_NUM_PER_CH;

	DSL_DP_FCT_TRACE;

	DSL_DP_DBG_PRINT(("DSL_DP(%s): p_fw_info->chan_num=%d)\n",
		__func__, p_fw_info->chan_num));
	for (ch_id = 0; ch_id < p_fw_info->chan_num; ch_id++)
	{
		dbase = p_fw_info->adma_desc_base[ch_id];
		DSL_DP_DBG_PRINT(("\tch_id=0x%X, dbase=0x%08lX + 0x%08X, dlen=%d\n",
			ch_id, DSL_DP_PCIE_PHY_ADDR_L_GET(p_if_data), dbase, dlen));
		/* Select channel */
		DSL_DP_WR32(ACA_ADMA_CS, ch_id, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
		/* Reset Channel */
		DSL_DP_RD_MOD_WR(ACA_ADMA_CCTRL, ACA_ADMA_CCTRL_RST,
			ACA_ADMA_CCTRL_RST, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

		timeout_cnt = 5000;
		while ( timeout_cnt-- &&
			(DSL_DP_RD32_NLOG(ACA_ADMA_CCTRL, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data)) &
				ACA_ADMA_CCTRL_RST))
		{
			udelay(500);
		}
		if ((timeout_cnt < 0) &&
		    !(DSL_DP_SETUP_CNTRL_SIMULATON_ISSET))
		{
			DSL_DP_RD32(ACA_ADMA_CCTRL, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
			pr_err("DSL_DP(%s): Reset ADMA_CCTRL failed\n", __func__);
			return -1;
		}

		/* Set descriptor list base and length */
		DSL_DP_WR32(ACA_ADMA_CDBA, DSL_DP_PCIE_PHY_ADDR_LOW_GET(p_if_data) + dbase,
				DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
		DSL_DP_WR32(ACA_ADMA_CDLEN, dlen, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

		/*Clear Intr */
		DSL_DP_WR32(ACA_ADMA_CIS, ACA_ADMA_CI_ALL, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
		/* Enable Intr */
		DSL_DP_WR32(ACA_ADMA_CIE, ACA_ADMA_CI_ALL, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
		/* Enable Channel */
		DSL_DP_RD_MOD_WR(ACA_ADMA_CCTRL, ACA_ADMA_CCTRL_ONOFF,
			ACA_ADMA_CCTRL_ONOFF, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

		mb();
	}

	return 0;
}


static int aca_dma_stop__choff(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data,
	struct dsl_dp_aca_dma_s *p_aca_dma)
{
	int timeout_cnt;
	u32 ch_id, ch_mask = 0;

	DSL_DP_FCT_TRACE;

	/* Shared between OS and ACA FW. Stop ACA first */
	for (ch_id = 0; ch_id < p_aca_dma->adma_chans; ch_id++)
	{
		/* Select channel */
		DSL_DP_WR32(ACA_ADMA_CS, ch_id, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
		/* Switch off Channel */
		DSL_DP_RD_MOD_WR(ACA_ADMA_CCTRL, 0,
			ACA_ADMA_CCTRL_ONOFF, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

		timeout_cnt = 5000;
		while ( timeout_cnt-- &&
			(DSL_DP_RD32_NLOG(ACA_ADMA_CCTRL, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data)) &
				ACA_ADMA_CCTRL_ONOFF))
		{
			udelay(500);
		}
		if ((timeout_cnt < 0) &&
		    !(DSL_DP_SETUP_CNTRL_SIMULATON_ISSET))
		{
			pr_err("DSL_DP(%s): DMA Channel[%d] switch off failed (ADMA_CCTRL = 0x%08X)\n",
				__func__, ch_id,
				DSL_DP_RD32(ACA_ADMA_CCTRL, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data)));
			ch_mask |= (0x1 << ch_id);
		}
	}

	if (ch_mask)
	{
		pr_err("DSL_DP(%s): DMA Channel switch off with error (mask = 0x%08X)\n",
			__func__, ch_mask);

		return -1;
	}

	return 0;
}

/* SONIC xBar: Host IF SubMod - Initiator Agent (IA) clear reject flag
   IA04: ACA Access - OCP Master
   IA06: ACA Access - APB Master
*/
static int aca_hw_write_xbar_ia__reject_clr(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data,
	enum dsl_dp_aca_xbar_ia_e e_ia_id)
{
	u32 regval;

	DSL_DP_FCT_TRACE;

	/* Check reject bit */
	regval = DSL_DP_RD32(ACA_SSX0_AGENT_CTRL(e_ia_id), DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	if ((regval & ACA_SSX0_AGENT_CTRL_REJECT) == 0)
		{return 0;}

	/* Clear reject bit */
	regval &= ~ACA_SSX0_AGENT_CTRL_REJECT;
	DSL_DP_WR32(ACA_SSX0_AGENT_CTRL(e_ia_id), regval, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	regval = DSL_DP_RD32(ACA_SSX0_AGENT_CTRL(e_ia_id), DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	return 0;
}

/* SONIC xBar: Initiator Agent (IA) set reject flag
   IA04: ACA Access - OCP Master (Host IF SubMod)
   IA06: ACA Master - APB Master (Host IF SubMod)
*/
static int aca_hw_write_xbar_ia__reject_set(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data,
	enum dsl_dp_aca_xbar_ia_e e_ia_id)
{
	int timeout_us = 1000;

	DSL_DP_FCT_TRACE;

	/* Set reject bit */
	DSL_DP_RD_MOD_WR(ACA_SSX0_AGENT_CTRL(e_ia_id), ACA_SSX0_AGENT_CTRL_REJECT,
		ACA_SSX0_AGENT_CTRL_REJECT, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	/* check the status (must be 0 after dedicated time) */
	while (--timeout_us &&
		(DSL_DP_RD32_NLOG(ACA_SSX0_AGENT_STATUS(e_ia_id),
			DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data)) & ACA_SSX0_AGENT_STATUS_REJECT_ALL))
		{udelay(1);}
	if (timeout_us <= 0)
	{
		DSL_DP_DBG_PRINT(("DSL_DP(%s): ACA XBAR IA[%d] - reject pending (status=0x%x)\n",
			__func__, e_ia_id,
			DSL_DP_RD32(ACA_SSX0_AGENT_STATUS(e_ia_id),
				DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data))));
		return -1;
	}

	return 0;
}


/* SONIC xBar: Initiator Agent (IA) core reset
   IA04: ACA Access - OCP Master (Host IF SubMod)
   IA06: ACA Master - APB Master (Host IF SubMod)
*/
static int aca_hw_write_xbar_ia__reset(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data,
	enum dsl_dp_aca_xbar_ia_e e_ia_id)
{
	int timeout_us = 100000;

	DSL_DP_FCT_TRACE;

	/* request core reset --> check the status - must be 0 after dedicated time */
	DSL_DP_WR32(ACA_SSX0_AGENT_CTRL(e_ia_id), ACA_SSX0_AGENT_CTRL_CORE_RST,
		DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	while (--timeout_us &&
		(DSL_DP_RD32_NLOG(ACA_SSX0_AGENT_STATUS(e_ia_id),
			DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data)) & ACA_SSX0_AGENT_STATUS_CORE_RST))
		{udelay(1);}
	if (timeout_us <= 0)
	{
		pr_err("DSL_DP(%s): ACA XBAR IA[%d] - reset activation failed (status=0x%x)\n",
			__func__, e_ia_id,
			DSL_DP_RD32(ACA_SSX0_AGENT_STATUS(e_ia_id),
				DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data)));
		return -1;
	}

	/* release core reset --> check the status - must be 1 after dedicated time */
	DSL_DP_WR32(ACA_SSX0_AGENT_CTRL(e_ia_id), 0, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	while (--timeout_us &&
		!(DSL_DP_RD32_NLOG(ACA_SSX0_AGENT_STATUS(e_ia_id),
			DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data)) & ACA_SSX0_AGENT_STATUS_CORE_RST))
		{udelay(1);}
	if (timeout_us <= 0)
	{
		pr_err("DSL_DP(%s): ACA XBAR IA[%d] - reset deactivation failed (status=0x%x)\n",
			__func__, e_ia_id,
			DSL_DP_RD32(ACA_SSX0_AGENT_STATUS(e_ia_id),
				DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data)));
		return -1;
	}

	DSL_DP_DBG_PRINT(("DSL_DP(%s): ACA XBAR IA[%d] - reset done\n",
		__func__, e_ia_id));

	return 0;
}

static int aca_device_stop__sw_reset(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	DSL_DP_FCT_TRACE;

	DSL_DP_WR32(ACA_HT_SW_RST_ASSERT, ACA_HT_SW_RST_ALL, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	udelay(1);
	DSL_DP_WR32(ACA_HT_SW_RST_RELEASE, ACA_HT_SW_RST_ALL, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	wmb();

	return 0;
}

#if 0
static int aca_hw_write__basic_init_xxx(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	u32 addr, mask;

	DSL_DP_FCT_TRACE;

	/* Low 32 is RX, High 32 is TX */
	DSL_DP_WR32(ACA_HIF_UMT_ORDER_CFG, 0x1, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	/* TXIN/TXOUT/RXIN/RXOUT All Controlled by Genrisc */
	DSL_DP_WR32(ACA_HIF_HOST_TYPE, 0xF, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	/* Enable Host Gate CLK */
	DSL_DP_WR32(ACA_HT_GCLK_ENABLE, 0x4000, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	/* Host Page/MASK */
	mask = ~p_if_data->phy_mem_size__byte + 1;
	addr = mask | ((p_if_data->phy_addr & mask) >> 16);
	DSL_DP_WR32(ACA_HT_AHB_ARB_HP_REG, addr, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	DSL_DP_WR32(ACA_HT_OCP_ARB_ACC_PAGE_REG, addr, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	/* Stop all functions first */
	DSL_DP_WR32(ACA_GNRC_EN_TASK_BITMAP, 0, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	/* Enable XBAR */
	aca_hw_write_xbar_ia__reject_clr(p_plat_ctx, p_if_data, e_aca_acc_ia04);
	aca_hw_write_xbar_ia__reject_clr(p_plat_ctx, p_if_data, e_aca_m_ia06);

	return 0;
}
#endif

static int aca_hw_write__hif(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	const int b_verify,
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	u32 addr;

	DSL_DP_FCT_TRACE;

	/* ToDo - move to FW file load/parse */
	if (sizeof(HostGenRiscInterfaceParams_t) != sizeof(struct dsl_dp_aca_hif_s))
	{
		pr_err("DSL_DP(%s): size mismatch interface parameter (FW=%d != driver=%d)\n",
			__func__, sizeof(HostGenRiscInterfaceParams_t),
			sizeof(struct dsl_dp_aca_hif_s));
		return -1;
	}
	if ((p_fw_info->host_init.aca_init_start_addr == 0) &&
	    (DSL_DP_GLOBAL_CFG_ACA_FW_IF_LOC == 0))
	{
		pr_err("DSL_DP(%s): missing init start address\n", __func__);
		return -1;
	}
	/* ToDo - move to FW file load/parse */
	if ((p_fw_info->host_init.struct_size == 0) ||
	    ((p_fw_info->host_init.struct_size * sizeof(u32)) != sizeof(struct dsl_dp_aca_hif_s)))
	{
		pr_err("DSL_DP(%s): struct size mismatch driver=%d != image=%d\n", __func__,
			sizeof(struct dsl_dp_aca_hif_s), p_fw_info->host_init.struct_size);
		return -1;
	}

	addr = (DSL_DP_GLOBAL_CFG_ACA_FW_IF_LOC) ?
		DSL_DP_GLOBAL_CFG_ACA_FW_IF_LOC : p_fw_info->host_init.aca_init_start_addr;
	dpos_memcpy_toio(
		(void *)(DSL_DP_PCIE_VIRT_ADDR_L_GET(p_if_data) + addr),
		&p_plat_ctx->aca_hif, sizeof(struct dsl_dp_aca_hif_s));

	/* ToDo - readback, verify */

	return 0;
}


static int aca_hw_write__sifs_info(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data,
	struct dsl_dp_aca_fw_sifs_info_s *p_sifs_info)
{
	int ret1 = 0, ret2 = 0;
	struct dsl_gfast_pmi_op_dev_reg_s dev_reg;

	dpos_memset(&dev_reg, 0x0, sizeof(struct dsl_gfast_pmi_op_dev_reg_s));
	dev_reg.apr_idx = 0;
	dev_reg.wr_mask = 0xFFFFFFFF;
	dev_reg.op_id = DSL_GFAST_PMI_OP_ID_CALC(
		DSL_GFAST_PMI_OP_DEV_REG_WR, sizeof(struct dsl_gfast_pmi_op_dev_reg_s));

	/* write SIFS Ring base */
	dev_reg.dev_addr24 =
		DSL_DP_MMAP_IPTC_SIFS_REG(p_sifs_info->ring_start_reg_off);
	dev_reg.regval = p_sifs_info->ring_start_addr;
	ret1 = p_if_data->pcie_cb_fct_v1.f_cb_pcie_pmi_operation(
		DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx), 0,
		(DSL_GFAST_PCIE_CB_LOCK_CNTRL_GET | DSL_GFAST_PCIE_CB_LOCK_CNTRL_RELEASE),
		&dev_reg);

	/* write SIFS Ring size */
	dev_reg.dev_addr24 =
		DSL_DP_MMAP_IPTC_SIFS_REG(p_sifs_info->ring_size_reg_off);
	dev_reg.regval = p_sifs_info->ring_size;
	ret2 = p_if_data->pcie_cb_fct_v1.f_cb_pcie_pmi_operation(
		DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx), 0,
		(DSL_GFAST_PCIE_CB_LOCK_CNTRL_GET | DSL_GFAST_PCIE_CB_LOCK_CNTRL_RELEASE),
		&dev_reg);

	if (ret1 || ret2)
	{
		pr_err("DSL_DP(%s) - SIFS with error (SIFS Reg=0x%X, ret1=%d, ret2=%d)\n",
			__func__, p_sifs_info->ring_start_reg_off, ret1, ret2);
	}

	return (ret1) ? ret1 : ret2;
}

static int aca_hw_write__sifs(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	struct dsl_dp_aca_fw_sifs_s *p_iptc_sifs = &p_fw_info->iptc_sifs;

	DSL_DP_FCT_TRACE;

	if (p_iptc_sifs->num_of_tags != DSL_DP_NUM_OF_SIFS_TAGS)
	{
		DSL_DP_TRACE_MISC(("DSL_DP(%s) - skipped (no valid num of tags %d)\n",
			__func__, p_iptc_sifs->num_of_tags));
		return 0;
	}
	if (!p_if_data->pcie_cb_fct_v1.f_cb_pcie_pmi_operation)
	{
		DSL_DP_TRACE_MISC(("DSL_DP(%s) - skipped (missing PMI access)\n", __func__));
		return 0;
	}

	(void)aca_hw_write__sifs_info(
		p_plat_ctx, p_if_data, &p_iptc_sifs->fw_sifs_txin);
	(void)aca_hw_write__sifs_info(
		p_plat_ctx, p_if_data, &p_iptc_sifs->fw_sifs_txout);
	(void)aca_hw_write__sifs_info(
		p_plat_ctx, p_if_data, &p_iptc_sifs->fw_sifs_rxin);
	(void)aca_hw_write__sifs_info(
		p_plat_ctx, p_if_data, &p_iptc_sifs->fw_sifs_rxout);

	return 0;
}


static int aca_hw_write__hif_rx_buf_list(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct dsl_dp_rx_buf_list_s *p_rx_buf_list,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	u32 addr;

	DSL_DP_FCT_TRACE;

	/* initialize the RxIn PD Ring section with allocated pointers */
	addr = p_fw_info->mem_layout.fw_sec_rxin_pd_ring.buf_ring_addr;
	dpos_memcpy_toio(
		(void *)(DSL_DP_PCIE_VIRT_ADDR_L_GET(p_if_data) + addr),
		p_rx_buf_list->p_buffer_list,
		p_rx_buf_list->buf_num* sizeof(unsigned int));

	DSL_DP_DBG_PRINT(("DSL_DP(%s): Data - (0x%08X 0x%08X 0x%08X ...)\n",
		__func__, p_rx_buf_list->p_buffer_list[0], p_rx_buf_list->p_buffer_list[1],
		p_rx_buf_list->p_buffer_list[2]));


	/* ToDo - readback, verify */

	return 0;

}


#define ACA_HW_WRITE__FW_REGS_HIF	(0x1u << e_aca_fw_sec_id_hif)
#define ACA_HW_WRITE__FW_REGS_GNR	(0x1u << e_aca_fw_sec_id_gnr)
#define ACA_HW_WRITE__FW_REGS_MAC_HT	(0x1u << e_aca_fw_sec_id_mac_ht)

/* currently skip GenRisc and MAC HT */
#define ACA_HW_WRITE__FW_REGS_ALL \
	(  ACA_HW_WRITE__FW_REGS_HIF \
	 | ACA_HW_WRITE__FW_REGS_GNR \
	 | ACA_HW_WRITE__FW_REGS_MAC_HT)

#define ACA_HW_WRITE__FW_REGS_SKIP \
	(  ACA_HW_WRITE__FW_REGS_GNR \
	 | ACA_HW_WRITE__FW_REGS_MAC_HT)

static unsigned int aca_fw_write_reg_section_skip = 0 /* ACA_HW_WRITE__FW_REGS_SKIP */;

static int aca_hw_write__fw_regs_hif(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_hif_soc_cfg_s *p_soc_cfg,
	struct dsl_dp_aca_fw_reg_info_s *p_fw_reg_info,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	int b_skip = (aca_fw_write_reg_section_skip & (0x1 << p_fw_reg_info->fw_sec_id)) ? 1 : 0;
	size_t i;
	struct aca_fw_reg_s aca_fw_reg;
	struct aca_fw_reg_s *p_aca_fw_reg = (struct aca_fw_reg_s *)p_fw_reg_info->p_fw_sec_base;

	DSL_DP_FCT_TRACE;

	for (i = 0; i < p_fw_reg_info->sect_size; i++)
	{
		aca_fw_reg.offset = dpos_be32_to_cpu(p_aca_fw_reg[i].offset);
		aca_fw_reg.value  = dpos_be32_to_cpu(p_aca_fw_reg[i].value);
		DSL_DP_DBG_PRINT(("DSL_DP(%s) - Sec_%d[0x%08X]::Reg[%2d]: "
			"offset=0x%08X, value=0x%08X (skip=%d)\n",
			__func__, p_fw_reg_info->fw_sec_id, ACA_HIF_ADDR(0), i,
			aca_fw_reg.offset, aca_fw_reg.value, b_skip));

		if (b_skip)
			{continue;}

		switch (ACA_HIF_ADDR(aca_fw_reg.offset))
		{
		case ACA_HIF_TXIN_CONV_CFG:
		case ACA_HIF_TXOUT_CONV_CFG:
		case ACA_HIF_RXIN_CONV_CFG:
		case ACA_HIF_RXOUT_CONV_CFG:
			/* overwrite SOC setting */
			break;
		default:
			break;
		}

		DSL_DP_WR32(ACA_HIF_ADDR(aca_fw_reg.offset),
			aca_fw_reg.value, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	}

	return 0;
}

static int aca_hw_write__fw_regs_section(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_aca_fw_reg_info_s *p_fw_reg_info,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	int b_skip = (aca_fw_write_reg_section_skip & (0x1 << p_fw_reg_info->fw_sec_id)) ? 1 : 0;
	u32 base_addr;
	size_t i;
	struct aca_fw_reg_s aca_fw_reg;
	struct aca_fw_reg_s *p_aca_fw_reg = (struct aca_fw_reg_s *)p_fw_reg_info->p_fw_sec_base;

	DSL_DP_FCT_TRACE;

	switch (p_fw_reg_info->fw_sec_id)
	{
	case e_aca_fw_sec_id_gnr:
		base_addr = ACA_GNRC_ADDR(0);
		break;
	case e_aca_fw_sec_id_mac_ht:
		base_addr = ACA_HT_ADDR(0);
		break;
	case e_aca_fw_sec_id_hif:
	default:
		return -1;
	}

	for (i = 0; i < p_fw_reg_info->sect_size; i++)
	{
		aca_fw_reg.offset = dpos_be32_to_cpu(p_aca_fw_reg[i].offset);
		aca_fw_reg.value  = dpos_be32_to_cpu(p_aca_fw_reg[i].value);
		DSL_DP_DBG_PRINT(("DSL_DP(%s) - Sec_%d[0x%08X]::Reg[%2d]: "
			"offset=0x%08X, value=0x%08X (skip=%d)\n",
			__func__, p_fw_reg_info->fw_sec_id, base_addr, i,
			aca_fw_reg.offset, aca_fw_reg.value, b_skip));

		if (b_skip)
			{continue;}

		DSL_DP_WR32((base_addr + aca_fw_reg.offset),
			aca_fw_reg.value, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	}

	return 0;
}

/* setup Host IF register section
*/
static int aca_hw_write__fw_regs(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	enum aca_fw_sec_id_e e_fw_sec_id,
	struct dsl_dp_hif_soc_cfg_s *p_soc_cfg,
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	struct dsl_dp_aca_fw_reg_info_s *p_fw_reg_info;

	DSL_DP_FCT_TRACE;

	if (!DSL_DP_ACA_FW_IMAGE_HDR_ISVERS2(p_fw_info))
		{return 0;}	/* skip old image */

	switch (e_fw_sec_id)
	{
	case e_aca_fw_sec_id_hif:
		p_fw_reg_info = &p_fw_info->fw_reg_info_hif;
		break;
	case e_aca_fw_sec_id_gnr:
		p_fw_reg_info = &p_fw_info->fw_reg_info_genrisc;
		break;
	case e_aca_fw_sec_id_mac_ht:
		p_fw_reg_info = &p_fw_info->fw_reg_info_mac_ht;
		break;
	default:
		pr_err("DSL_DP(%s) - unknown register section=0x%08X\n",
			__func__, e_fw_sec_id);
		return -EINVAL;
	}
	DSL_DP_DBG_PRINT(("DSL_DP(%s) - reg_info(%d): "
		"fw_sec_id=%2d, sect_size=%d, p_fw_sec_base=0x%08X\n",
		__func__, e_fw_sec_id,
		p_fw_reg_info->fw_sec_id, p_fw_reg_info->sect_size,
		(unsigned int)p_fw_reg_info->p_fw_sec_base));

	if (p_fw_reg_info->p_fw_sec_base == NULL)
		{return 0;}	/* no section found */

	/*
	   - check range
	   - do SOC cfg update (HIF only ?)
	   - etc
	*/
	switch (e_fw_sec_id)
	{
	case e_aca_fw_sec_id_hif:
		aca_hw_write__fw_regs_hif(p_plat_ctx, p_soc_cfg, p_fw_reg_info, p_if_data);
		break;
	case e_aca_fw_sec_id_gnr:
	case e_aca_fw_sec_id_mac_ht:
		aca_hw_write__fw_regs_section(p_plat_ctx, p_fw_reg_info, p_if_data);
		break;
	default:
		break;
	}

	return 0;
}

/* write HW settings based on the HIF SOC setup

   - byteswap (SOC config, const value)
   - HD and PD size
*/
static int aca_hw_write__setup_hif_soc(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_hif_soc_cfg_s *p_soc_cfg,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	u32 regval = 0;
	struct dsl_dp_aca_hif_s *p_aca_hif = &p_plat_ctx->aca_hif;

	DSL_DP_FCT_TRACE;

	/* TXIN related HW settings
	*/
	regval = 0;
	if (p_soc_cfg->txin.setup_const.byte_swap)
		{regval |= CONV_CFG_BYTE_SWAP_EN;}
	REG_MASKED_FLAGS_SET(regval,
		(p_soc_cfg->txin.setup_dyn.hd_size_in_dw - 1), CONV_CFG_HD_DESC_IN_DW);
	REG_MASKED_FLAGS_SET(regval,
		(p_soc_cfg->txin.setup_const.pd_size_in_dw - 1), CONV_CFG_PD_DESC_IN_DW);
	DSL_DP_WR32(ACA_HIF_TXIN_CONV_CFG,
		regval, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	/* TXOUT related HW settings
	*/
	regval = 0;
	if (p_soc_cfg->txout.setup_const.byte_swap)
		{regval |= CONV_CFG_BYTE_SWAP_EN;}
	REG_MASKED_FLAGS_SET(regval,
		(p_soc_cfg->txout.setup_dyn.hd_size_in_dw - 1), CONV_CFG_HD_DESC_IN_DW);
	REG_MASKED_FLAGS_SET(regval,
		(p_soc_cfg->txout.setup_const.pd_size_in_dw - 1), CONV_CFG_PD_DESC_IN_DW);
	DSL_DP_WR32(ACA_HIF_TXOUT_CONV_CFG,
		regval, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	/* write the ring size */
	DSL_DP_RD_MOD_WR(ACA_HIF_TX_RING_CFG,
		NAMED_MASKED_FLAGS(p_aca_hif->txout.soc_desc_num, RING_CFG_OUT_RING_SIZE),
		RING_CFG_OUT_RING_SIZE_MASK,
		DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	/* set the threshold register */
	DSL_DP_WR32(ACA_HIF_TX_OUT_MAX_HD,
		p_aca_hif->txout.pd_desc_threshold,
		DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	/* Timer to trigger the return release, endless */
	DSL_DP_WR32(ACA_HIF_TX_OUT_COUNTERS_UPDATE,
		NAMED_MASKED_FLAGS(0xFFFF, COUNTERS_TIMER),
		DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	/* RXIN related HW settings - currently nothing to do
	   - don't use the RxIn conversion in GRX mode
	*/

	/* RXOUT related HW settings
	*/
	regval = 0;
	if (p_soc_cfg->rxout.setup_const.byte_swap)
		{regval |= CONV_CFG_BYTE_SWAP_EN;}
	REG_MASKED_FLAGS_SET(regval,
		(p_soc_cfg->rxout.setup_dyn.hd_size_in_dw - 1), CONV_CFG_HD_DESC_IN_DW);
	REG_MASKED_FLAGS_SET(regval,
		(p_soc_cfg->rxout.setup_const.pd_size_in_dw - 1), CONV_CFG_PD_DESC_IN_DW);
	DSL_DP_WR32(ACA_HIF_RXOUT_CONV_CFG,
		regval, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	/* write the ring size */
	DSL_DP_RD_MOD_WR(ACA_HIF_RX_RING_CFG,
		NAMED_MASKED_FLAGS(p_aca_hif->rxout.soc_desc_num, RING_CFG_OUT_RING_SIZE),
		RING_CFG_OUT_RING_SIZE_MASK,
		DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	/* set the threshold register */
	DSL_DP_WR32(ACA_HIF_RX_OUT_MAX_HD,
		p_aca_hif->rxout.pd_desc_threshold,
		DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	/* Timer to trigger the return release, endless */
	DSL_DP_WR32(ACA_HIF_RX_OUT_COUNTERS_UPDATE,
		NAMED_MASKED_FLAGS(0xFFFF, COUNTERS_TIMER),
		DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	return 0;
}

/* setup Host IF register section
*/
static int aca_hw_write__setup_hif(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_hif_soc_cfg_s *p_soc_cfg,
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	/* struct dsl_dp_aca_hif_s *p_aca_hif = &p_plat_ctx->aca_hif; */

	DSL_DP_FCT_TRACE;

	/* Low 32 is RX, High 32 is TX */
	DSL_DP_WR32(ACA_HIF_UMT_ORDER_CFG, 0x1, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	/* TXIN/TXOUT/RXIN/RXOUT All Controlled by Genrisc */
	DSL_DP_WR32(ACA_HIF_HOST_TYPE, 0xF, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	/* setup SOC specific settings */
	(void)aca_hw_write__setup_hif_soc(p_plat_ctx, p_soc_cfg, p_if_data);

	/* ACA FW Hdr V2: check for section HIF --> overwrite */
	aca_hw_write__fw_regs(
		p_plat_ctx, e_aca_fw_sec_id_hif, p_soc_cfg, p_fw_info, p_if_data);

	return 0;
}

/* setup GenRisc register section
*/
static int aca_hw_write__setup_genrisc(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_hif_soc_cfg_s *p_soc_cfg,
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	DSL_DP_FCT_TRACE;

	/* Stop all functions first */
	DSL_DP_WR32(ACA_GNRC_EN_TASK_BITMAP, 0, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	/* write further data here */

	/* ACA FW Hdr V2: check for section GenRisc --> overwrite */
	aca_hw_write__fw_regs(
		p_plat_ctx, e_aca_fw_sec_id_gnr, p_soc_cfg, p_fw_info, p_if_data);

	return 0;
}

/* setup MAC HT register section
*/
static int aca_hw_write__setup_mac_ht(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_hif_soc_cfg_s *p_soc_cfg,
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	u32 addr, mask;

	DSL_DP_FCT_TRACE;

	/* Enable Host Gate CLK */
	DSL_DP_WR32(ACA_HT_GCLK_ENABLE, 0x4000, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	/* Host Page/MASK */
	mask = ~p_if_data->phy_mem_size__byte + 1;
	addr = mask | ((DSL_DP_PCIE_PHY_ADDR_LOW_GET(p_if_data) & mask) >> 16);
	DSL_DP_WR32(ACA_HT_AHB_ARB_HP_REG, addr, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	DSL_DP_WR32(ACA_HT_OCP_ARB_ACC_PAGE_REG, addr, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	/* write further data here */

	/* ACA FW Hdr V2: check for section MAC_HT --> overwrite */
	aca_hw_write__fw_regs(
		p_plat_ctx, e_aca_fw_sec_id_mac_ht, p_soc_cfg, p_fw_info, p_if_data);

	return 0;
}

/* ToDo - verify, add to global config */
static int aca_hw_write__fw_section(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
	u32 i, j;
	u32 *p_img_src;
	struct dsl_dp_aca_fw_section_info_s *p_fw_sec;

	DSL_DP_FCT_TRACE;

	for (i = 0; i < p_fw_info->fw_dl_sections.fw_num; i++)
	{
		p_fw_sec = &p_fw_info->fw_dl_sections.fw_addr[i];
		p_img_src = (u32 *)p_fw_sec->fw_base;

		for (j = 0; j < p_fw_sec->fw_size; j += 4, p_img_src++)
		{
			DSL_DP_WR32(p_fw_sec->fw_load_addr + j,
				cpu_to_be32(*p_img_src),
				DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
		}
		/* read destination --> flush data */
		(void)DSL_DP_RD32(p_fw_sec->fw_load_addr,
			DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

#		if (DSL_DP_SUPPORT_FW_DL_VERIFY == 1)
		if (!(DSL_DP_SETUP_CNTRL_SIMULATON_ISSET))
		{
			u32 val;
			p_img_src = (u32 *)p_fw_sec->fw_base;
			for (j = 0; j < p_fw_sec->fw_size; j += 4, p_img_src++)
			{
				val = DSL_DP_RD32_NLOG(
					p_fw_sec->fw_load_addr + j,
					DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

				if (be32_to_cpu(val) != *p_img_src)
				{
					pr_err("%s - FW Section[%02d] fw_id=%d (%s): "
						"write missmatch [0x%08X]:img=0x%08X != dest=0x%08X\n",
						__func__, i,
						p_fw_sec->fw_id, ACA_FW_FW_ID_NAME_GET(p_fw_sec->fw_id),
						(p_fw_sec->fw_load_addr + j), *p_img_src, be32_to_cpu(val));
					return -EIO;
				}
			}
		}
#		endif
	}

	return 0;
}

static int aca_hw_write__fw_mem_clear(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{

	DSL_DP_FCT_TRACE;

	memset_io((u8 *)(DSL_DP_PCIE_VIRT_ADDR_L_GET(p_if_data) +
			 p_fw_info->fw_dl_sections.fw_addr[0].fw_load_addr),
		0, DSL_DP_ACA_ACC_FW_SIZE);

	return 0;
}

static int aca_hw_write__sram_clear(
	struct dsl_dp_plat_ctx_s *p_plat_ctx,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{

	DSL_DP_FCT_TRACE;

	/* ToDo - add SRAM address info to the global config */
	memset_io((u8 *)(DSL_DP_PCIE_VIRT_ADDR_L_GET(p_if_data) +
			 DSL_DP_ACA_SRAM_BASE),
		0, DSL_DP_ACA_SRAM_SIZE);

	return 0;
}

/*
   - check init:
     + driver cfg state
     + const values
     + soc config
     + fw setup
     + rx buffer
   - clear HIF block
   - take over data
*/
int dsl_dp_aca_hif_setup(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int ep_id,
	const unsigned int pcie_if_num)
{
	struct dsl_dp_hif_soc_cfg_s *p_soc_cfg = &p_plat_ctx->hif_soc_cfg[ep_id];
	struct dsl_dp_aca_fw_info_s *p_fw_info = &p_plat_ctx->aca_fw_info[ep_id];
	struct dsl_dp_aca_fw_sram_layout_s *p_mem_layout = &p_fw_info->mem_layout;
	struct dsl_dp_aca_hif_s *p_aca_hif = &p_plat_ctx->aca_hif;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}

	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
		{return -1;}

	/* ToDo
	   - check init:
	     - driver cfg state
	     - const values
	     - soc config
	     - fw setup
	     - rx buffer
	*/


	/* ToDo - move to FW file load/parse */
	if (sizeof(HostGenRiscInterfaceParams_t) != sizeof(struct dsl_dp_aca_hif_s))
	{
		pr_err("DSL_DP(%s): size mismatch interface parameter (FW=%d != driver=%d)\n",
			__func__, sizeof(HostGenRiscInterfaceParams_t),
			sizeof(struct dsl_dp_aca_hif_s));
		return -1;
	}

	if ((p_fw_info->host_init.aca_init_start_addr == 0) &&
	    (DSL_DP_GLOBAL_CFG_ACA_FW_IF_LOC == 0))
	{
		pr_err("DSL_DP(%s): missing init start address\n", __func__);
		return -1;
	}

	/* ToDo - move to FW file load/parse */
	if ((p_fw_info->host_init.struct_size == 0) ||
	    ((p_fw_info->host_init.struct_size * sizeof(u32)) != sizeof(struct dsl_dp_aca_hif_s)))
	{
		pr_err("DSL_DP(%s): struct size mismatch driver=%d != image=%d\n", __func__,
			sizeof(struct dsl_dp_aca_hif_s), p_fw_info->host_init.struct_size);
		return -1;
	}

	dpos_memset(p_aca_hif, 0x0, sizeof(struct dsl_dp_aca_hif_s));
	p_aca_hif->task_mask = 0xF;

	/* TXIN - SOC dynamic cfg */
	p_aca_hif->txin.soc_desc_base = p_soc_cfg->txin.setup_dyn.desc_base;
	p_aca_hif->txin.soc_desc_num  = p_soc_cfg->txin.setup_dyn.desc_num;
	/* TXIN - FW Info Ping/pong buffer */
	p_aca_hif->txin.pp_buf_base = DSL_DP_PCIE_PHY_ADDR_LOW_GET(p_if_data)
		+ p_mem_layout->fw_sec_txin_buf.buf_ring_addr;
	p_aca_hif->txin.pp_buf_num = p_mem_layout->fw_sec_txin_buf.buf_ring_size;
	/* TXIN - FW Info PD ring */
	p_aca_hif->txin.pd_desc_base = DSL_DP_PCIE_PHY_ADDR_LOW_GET(p_if_data)
		+ p_mem_layout->fw_sec_txin_pd_ring.buf_ring_addr;
	p_aca_hif->txin.pd_desc_num = p_mem_layout->fw_sec_txin_pd_ring.buf_ring_size;
	p_aca_hif->txin.pd_desc_threshold = TODO_VALUE_0;

	/* TXOUT - SOC dynamic cfg */
	p_aca_hif->txout.soc_desc_base = p_soc_cfg->txout.setup_dyn.desc_base;
	p_aca_hif->txout.soc_desc_num = p_soc_cfg->txout.setup_dyn.desc_num;
	/* TXOUT - FW Info Ping/pong buffer */
	p_aca_hif->txout.pp_buf_base = DSL_DP_PCIE_PHY_ADDR_LOW_GET(p_if_data)
		+ p_mem_layout->fw_sec_txout_buf.buf_ring_addr;
	p_aca_hif->txout.pp_buf_num = p_mem_layout->fw_sec_txout_buf.buf_ring_size;
	/* TXOUT - FW Info PD ring */
	p_aca_hif->txout.pd_desc_base = DSL_DP_PCIE_PHY_ADDR_LOW_GET(p_if_data)
		+ p_mem_layout->fw_sec_txout_pd_ring.buf_ring_addr;
	p_aca_hif->txout.pd_desc_num = p_mem_layout->fw_sec_txout_pd_ring.buf_ring_size;
	p_aca_hif->txout.pd_desc_threshold = p_aca_hif->txout.pp_buf_num;

	/* RXIN - SOC dynamic cfg */
	p_aca_hif->rxin.soc_desc_base = p_soc_cfg->rxin.setup_dyn.desc_base;
	p_aca_hif->rxin.soc_desc_num  = p_soc_cfg->rxin.setup_dyn.desc_num;
	/* RXIN - FW Info Ping/pong buffer */
	p_aca_hif->rxin.pp_buf_base = DSL_DP_PCIE_PHY_ADDR_LOW_GET(p_if_data)
		+ p_mem_layout->fw_sec_rxin_buf.buf_ring_addr;
	p_aca_hif->rxin.pp_buf_num = p_mem_layout->fw_sec_rxin_buf.buf_ring_size;
	/* RXIN - FW Info PD ring */
	p_aca_hif->rxin.pd_desc_base = DSL_DP_PCIE_PHY_ADDR_LOW_GET(p_if_data)
		+ p_mem_layout->fw_sec_rxin_pd_ring.buf_ring_addr;
	p_aca_hif->rxin.pd_desc_num = p_mem_layout->fw_sec_rxin_pd_ring.buf_ring_size;
	p_aca_hif->rxin.pd_desc_threshold = TODO_VALUE_0;

	/* RXOUT - SOC dynamic cfg */
	p_aca_hif->rxout.soc_desc_base = p_soc_cfg->rxout.setup_dyn.desc_base;
	p_aca_hif->rxout.soc_desc_num = p_soc_cfg->rxout.setup_dyn.desc_num;
	/* RXOUT - FW Info Ping/pong buffer */
	p_aca_hif->rxout.pp_buf_base = DSL_DP_PCIE_PHY_ADDR_LOW_GET(p_if_data)
		+ p_mem_layout->fw_sec_rxout_buf.buf_ring_addr;
	p_aca_hif->rxout.pp_buf_num = p_mem_layout->fw_sec_rxout_buf.buf_ring_size;
	/* RXOUT - FW Info PD ring */
	p_aca_hif->rxout.pd_desc_base = DSL_DP_PCIE_PHY_ADDR_LOW_GET(p_if_data)
		+ p_mem_layout->fw_sec_rxout_pd_ring.buf_ring_addr;
	p_aca_hif->rxout.pd_desc_num = p_mem_layout->fw_sec_rxout_pd_ring.buf_ring_size;
	p_aca_hif->rxout.pd_desc_threshold = p_aca_hif->rxout.pp_buf_num;

	return 0;
}

int dsl_dp_aca_hif_reset(
	dsl_dp_plat_ctx_t *p_plat_ctx)
{
	dpos_memset(&p_plat_ctx->aca_hif, 0x0, sizeof(struct dsl_dp_aca_hif_s));

	return 0;
}

/* Prepare the ACA FW download
   - reset ACA related memory
*/
int dsl_dp_aca_hw_write_aca_fw_prepare(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int ep_id,
	const unsigned int pcie_if_num)
{
	int retval = 0;
	struct dsl_dp_aca_fw_info_s *p_fw_info = &p_plat_ctx->aca_fw_info[ep_id];
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
		{return -1;}

	if ((retval = aca_hw_write__fw_mem_clear(p_plat_ctx, p_fw_info, p_if_data)) != 0)
		{return retval;}
	if ((retval = aca_hw_write__sram_clear(p_plat_ctx, p_if_data)) != 0)
		{return retval;}

/* --> done in a seperate step after DMA init
	if ((retval = aca_hw_write__basic_init_xxx(p_plat_ctx, p_if_data)) != 0)
		{return retval;}
	if ((retval = aca_hw_write__fw_section(p_plat_ctx, p_fw_info, p_if_data)) != 0)
		{return retval;}
*/

	return retval;
}

int dsl_dp_aca_hw_write_dma_init(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int ep_id,
	const unsigned int pcie_if_num)
{
	int retval = 0;
	struct dsl_dp_aca_dma_s *p_aca_dma = &p_plat_ctx->aca_dma;
	struct dsl_dp_aca_fw_info_s *p_fw_info = &p_plat_ctx->aca_fw_info[ep_id];
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
		{return -1;}

	if ((retval = aca_dma_init__cntl(p_plat_ctx, p_aca_dma, p_if_data)) != 0)
		{return retval;}
	if ((retval = aca_dma_init__port(p_plat_ctx, p_if_data)) != 0)
		{return retval;}
	if ((retval = aca_dma_init__desc_list_clear(
			p_plat_ctx, p_fw_info, p_if_data)) != 0)
		{return retval;}
	if ((retval = aca_dma_init__channel(
			p_plat_ctx, p_fw_info, p_if_data)) != 0)
		{return retval;}

	return retval;
}

/* write ACA FW to the device
   - setup HIF-, MAC_HT-, GENRISC- interface registers
     --> Keep: the correct sequence !!!
     --> FW Hdr V2: overwrite with image section
   - switch off xBars
   - write FW sections
   - write FW HIF structure
*/
int dsl_dp_aca_hw_write_aca_fw(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int ep_id,
	const unsigned int pcie_if_num)
{
	int retval = 0, b_verify = 1;
	struct dsl_dp_aca_fw_info_s *p_fw_info = &p_plat_ctx->aca_fw_info[ep_id];
	struct dsl_dp_hif_soc_cfg_s *p_soc_cfg = &p_plat_ctx->hif_soc_cfg[ep_id];
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
		{return -1;}

	/* init HW blocks: split the previous fct aca_hw_write__basic_init()
	   - Host IF: use local values + image info
	     Section_ID: e_aca_fw_sec_id_hif
	   - MAC_HT extention: use local values + image info
	     Section_ID: e_aca_fw_sec_id_mac_ht
	   - GenRisc: use local values + image info
	     Section_ID: e_aca_fw_sec_id_gnr
	   Note:
	     Requires the sequence HIF - MAC_HT - GENRISC
	*/
	if ((retval = aca_hw_write__setup_hif(p_plat_ctx, p_soc_cfg, p_fw_info, p_if_data)) != 0)
		{return retval;}
	if ((retval = aca_hw_write__setup_mac_ht(p_plat_ctx, p_soc_cfg, p_fw_info, p_if_data)) != 0)
		{return retval;}
	if ((retval = aca_hw_write__setup_genrisc(p_plat_ctx, p_soc_cfg, p_fw_info, p_if_data)) != 0)
		{return retval;}
	/* Enable XBAR */
	aca_hw_write_xbar_ia__reject_clr(p_plat_ctx, p_if_data, e_aca_acc_ia04);
	aca_hw_write_xbar_ia__reject_clr(p_plat_ctx, p_if_data, e_aca_m_ia06);

	if ((retval = aca_hw_write__fw_section(p_plat_ctx, p_fw_info, p_if_data)) != 0)
		{return retval;}

	if ((retval = aca_hw_write__hif(p_plat_ctx, b_verify, p_fw_info, p_if_data)) != 0)
		{return retval;}

	if ((retval = aca_hw_write__sifs(p_plat_ctx, p_fw_info, p_if_data)) != 0)
		{return retval;}

	return retval;
}

int dsl_dp_aca_hw_write_hif_rx_buf(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int ep_id,
	const unsigned int pcie_if_num)
{
	int retval = 0;
	struct dsl_dp_aca_fw_info_s *p_fw_info = &p_plat_ctx->aca_fw_info[ep_id];
	struct dsl_dp_rx_buf_list_s *p_rx_buf_list = &p_plat_ctx->rx_buf_list[ep_id];
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
		{return -1;}

/*
	if ((retval = aca_hw_write__hif(p_plat_ctx, b_verify, p_fw_info, p_if_data)) != 0)
		{return retval;}
	if ((retval = aca_hw_write__setup_hif_soc(p_plat_ctx, p_soc_cfg, p_if_data)) != 0)
		{return retval;}
*/

	if ((retval = aca_hw_write__hif_rx_buf_list(p_plat_ctx,
			p_fw_info, p_rx_buf_list, p_if_data)) != 0)
		{return retval;}

	return retval;
}

int dsl_dp_aca_device_start(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int ep_id,
	const unsigned int pcie_if_num,
	const int b_start,
	const unsigned int target_mask)
{
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
		{return -1;}

	if (target_mask == 0)
	{
		DSL_DP_TRACE_MISC(("DSL_DP(%s) - target_mask=0 --> skip start\n", __func__));
		return 0;
	}

	DSL_DP_CLR_MASK_WR(ACA_GNRC_EN_TASK_BITMAP, target_mask, 0,
		DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	if (b_start)
	{
		DSL_DP_WR32(ACA_GNRC_REG_START_OP, 0x1,
			DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data)); /* Any write will trigger */
		(void)DSL_DP_RD32(ACA_GNRC_REG_START_OP,
			DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
		if (!aca_start__magic_check(
			&p_plat_ctx->aca_fw_info[ep_id], p_if_data))
			{return -EIO;}
	}

	return 0;
}

int dsl_dp_aca_device_stop(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int pcie_if_num,
	const int b_rst,
	unsigned int *p_target_mask)
{
	unsigned int busy_mask = 0, rst_mask = *p_target_mask, target_mask = *p_target_mask;
	struct dsl_dp_aca_dma_s *p_aca_dma = &p_plat_ctx->aca_dma;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

#if (DSL_DP_SUPPORT_FCT_TRACE == 1)
	pr_info("==> DSL_DP: %s() - b_rst=%d, target_mask=0x%X\n",
		__func__, b_rst, target_mask);
#endif

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
		{return -1;}

	if (b_rst)
	{
		unsigned int regval = 0;

		if (rst_mask & ACA_DIR_TXIN_EN)
		{
			regval = DSL_DP_RD32(ACA_HIF_TXIN_COUNTERS,
				DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
			if (REG_MASKED_FLAGS_GET(regval, ACA_HIF_COUNTERS_PENDING_JOB) ||
			    (REG_MASKED_FLAGS_GET(regval, ACA_HIF_COUNTERS_AVAIL_BUF)
			    != ACA_HIF_COUNTERS_PP_BUFS))
				{busy_mask |= ACA_DIR_TXIN_EN;}
		}
		if (rst_mask & ACA_DIR_TXOUT_EN)
		{
			regval = DSL_DP_RD32(ACA_HIF_TXOUT_COUNTERS,
				DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
			if (REG_MASKED_FLAGS_GET(regval, ACA_HIF_COUNTERS_PENDING_JOB) ||
			    (REG_MASKED_FLAGS_GET(regval, ACA_HIF_COUNTERS_AVAIL_BUF)
			    != ACA_HIF_COUNTERS_PP_BUFS))
				{busy_mask |= ACA_DIR_TXOUT_EN;}
		}
		if (rst_mask & ACA_DIR_RXIN_EN)
		{
			regval = DSL_DP_RD32(ACA_HIF_RXIN_COUNTERS,
				DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
			if (REG_MASKED_FLAGS_GET(regval, ACA_HIF_COUNTERS_PENDING_JOB) ||
			    (REG_MASKED_FLAGS_GET(regval, ACA_HIF_COUNTERS_AVAIL_BUF)
			    != ACA_HIF_COUNTERS_PP_BUFS))
				{busy_mask |= ACA_DIR_RXIN_EN;}
		}
		if (rst_mask & ACA_DIR_RXOUT_EN)
		{
			regval = DSL_DP_RD32(ACA_HIF_RXOUT_COUNTERS,
				DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
			if (REG_MASKED_FLAGS_GET(regval, ACA_HIF_COUNTERS_PENDING_JOB) ||
			    (REG_MASKED_FLAGS_GET(regval, ACA_HIF_COUNTERS_AVAIL_BUF)
			    != ACA_HIF_COUNTERS_PP_BUFS))
				{busy_mask |= ACA_DIR_RXOUT_EN;}
		}
		if (busy_mask)
		{
			pr_err("DSL_DP(%s): Warning TX/RX IN/OUT still busy (mask=0x%08X)\n",
			__func__, busy_mask);
		}
	}

	DSL_DP_CLR_MASK_WR(ACA_GNRC_EN_TASK_BITMAP, 0, target_mask,
		DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	if (b_rst)
	{
		/*
		aca_dma_ch_off(priv);
		aca_xbar_ia_reject_set(priv, ACA_ACC_IA04);
		aca_xbar_ia_reject_set(priv, ACA_M_IA06);
		aca_sw_reset(priv);
		*/
		(void)aca_dma_stop__choff(p_plat_ctx, p_if_data, p_aca_dma);
		(void)aca_hw_write_xbar_ia__reject_set(p_plat_ctx, p_if_data, e_aca_acc_ia04);
		(void)aca_hw_write_xbar_ia__reject_set(p_plat_ctx, p_if_data, e_aca_m_ia06);
		(void)aca_device_stop__sw_reset(p_plat_ctx, p_if_data);
	}

	*p_target_mask = rst_mask;
	return 0;
}

int dsl_dp_aca_device_xbar_shutdown(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int pcie_if_num)
{
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
		{return -1;}

	(void)aca_hw_write_xbar_ia__reset(p_plat_ctx, p_if_data, e_aca_acc_ia04);
	(void)aca_hw_write_xbar_ia__reset(p_plat_ctx, p_if_data, e_aca_m_ia06);

	return 0;
}

int dsl_dp_aca_device_start_stop_stat_get(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int pcie_if_num,
	unsigned int *p_target_mask)
{
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
		{return -1;}
	if (!p_target_mask)
		{return -1;}

	*p_target_mask = DSL_DP_RD32(ACA_GNRC_EN_TASK_BITMAP,
		DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	return 0;
}

/* read the FW magic to indicate run state
   (expect: ACA_HIF_INIT_MAGIC)
*/
int dsl_dp_aca_device_magic_get(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int ep_id,
	const unsigned int pcie_if_num,
	unsigned int *p_magic)
{
	u32 addr;
	u32 offset = offsetof(struct dsl_dp_aca_hif_s, magic);
	struct dsl_dp_aca_fw_info_s *p_fw_info = &p_plat_ctx->aca_fw_info[ep_id];
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
		{return -1;}

	if ((p_fw_info->host_init.aca_init_start_addr == 0) &&
	    (DSL_DP_GLOBAL_CFG_ACA_FW_IF_LOC == 0))
	{
		pr_err("DSL_DP(%s): missing init start address\n", __func__);
		return -1;
	}
	addr = (DSL_DP_GLOBAL_CFG_ACA_FW_IF_LOC) ?
		DSL_DP_GLOBAL_CFG_ACA_FW_IF_LOC : p_fw_info->host_init.aca_init_start_addr;

	*p_magic = (unsigned int)DSL_DP_RD32_NLOG(
			addr + offset, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	return 0;
}

/* host descriptor counter for TX/RX IN/OUT
*/
int dsl_dp_aca_device_hd_cnt_get(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int pcie_if_num,
	const unsigned int n_cnt,
	unsigned int *p_cnt)
{
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (n_cnt < DSL_DP_ACA_NUM_HD_CNT)
		{return -1;}
	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
		{return -1;}

	p_cnt[DSL_DP_ACA_HD_TXIN_CNT_IDX] =
		DSL_DP_RD32(ACA_GNRC_HD_TXIN_CNT, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	p_cnt[DSL_DP_ACA_HD_TXOUT_CNT_IDX] =
		DSL_DP_RD32(ACA_GNRC_HD_TXOUT_CNT, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	p_cnt[DSL_DP_ACA_HD_RXIN_CNT_IDX] =
		DSL_DP_RD32(ACA_GNRC_HD_RXIN_CNT, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	p_cnt[DSL_DP_ACA_HD_RXOUT_CNT_IDX] =
		DSL_DP_RD32(ACA_GNRC_HD_RXOUT_CNT, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	return 0;
}

/* activation counter
*/
int dsl_dp_aca_device_act_cnt_get(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int pcie_if_num,
	const unsigned int n_cnt,
	unsigned int *p_cnt)
{
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (n_cnt < DSL_DP_ACA_NUM_ACT_CNT)
		{return -1;}
	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
		{return -1;}

	p_cnt[DSL_DP_ACA_ACT_TOTAL_CNT_IDX] =
		DSL_DP_RD32(ACA_GNRC_ACT_TOTAL_CNT, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	p_cnt[DSL_DP_ACA_ACT_TXIN_CNT_IDX] =
		DSL_DP_RD32(ACA_GNRC_ACT_TXIN_CNT, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	p_cnt[DSL_DP_ACA_ACT_TXOUT_CNT_IDX] =
		DSL_DP_RD32(ACA_GNRC_ACT_TXOUT_CNT, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	p_cnt[DSL_DP_ACA_ACT_RXIN_CNT_IDX] =
		DSL_DP_RD32(ACA_GNRC_ACT_RXIN_CNT, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	p_cnt[DSL_DP_ACA_ACT_RXOUT_CNT_IDX] =
		DSL_DP_RD32(ACA_GNRC_ACT_RXOUT_CNT, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	return 0;
}

/* Stop HW US - Sleep cycle time while wait for descriptors */
#define DSL_DP_ACA_HALT_SLEEP_CYCLE	10

/* control operation - stop HW upstream

  stop ACA HW in upstream:
   - TxIn.Halt = 1
   -> ACA stops putting descriptor to PD list
   -> upstream traffic is stopped UMT messages will continue to get generated
      from the host. The HD accumulator will increment, but HD->PD conversion
      will stop . This means that Tx traffic does no more flow.
   Note:
   UMT message will queue up in GRX and hence this queue might overflow and
   packets are discarded, However, but this should not be an issue.

   - sets SIFS_DESC_CLASS.DISC_DISCARD bit to enable release of TX descriptors
     without reading payload from Host memory  The above two steps will return
     all fetched descriptors to the host.
   Note:
   TxOut need not be halted. ACA counters can be checked to ensure all the
   fetched descriptors are returned to GRX: TxIn - TxOut == 0

*/
int dsl_dp_aca_op_cntrl_stop_hw_us(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int pcie_if_num,
	const unsigned int tout_ms,
	unsigned int *p_lost_cnt)
{
	unsigned int wait_cnt, cnt_in, cnt_out;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
		{return -1;}

	/* write halt - TxIn.Halt = 1 --> stop TXIN FW Task */
	DSL_DP_RD_MOD_WR(ACA_GNRC_EN_TASK_BITMAP,
		ACA_DIR_TXIN_EN, ACA_DIR_TXIN_EN,
		DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	/* write halt - SIFS_DESC_CLASS.DISC_DISCARD = 1 */
	DSL_DP_RD_MOD_WR(IPTC_TX_SYSIF_SIFS_DESC_CLASS,
		NAMED_MASKED_FLAGS(0x1u, IPTC_TX_SIFS_DESC_CLASS_DISC_DISCARD),
		IPTC_TX_SIFS_DESC_CLASS_DISC_DISCARD_MASK,
		DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	wait_cnt = tout_ms / DSL_DP_ACA_HALT_SLEEP_CYCLE;
	wait_cnt = wait_cnt ? wait_cnt : 1;
	while(wait_cnt--)
	{
		cnt_in  = DSL_DP_RD32(ACA_GNRC_HD_TXIN_CNT, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
		cnt_out = DSL_DP_RD32(ACA_GNRC_HD_TXOUT_CNT, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
		if (cnt_in == cnt_out)
			{break;}
		dpos_msleep(DSL_DP_ACA_HALT_SLEEP_CYCLE);
	}
	cnt_in  = DSL_DP_RD32(ACA_GNRC_HD_TXIN_CNT, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	cnt_out = DSL_DP_RD32(ACA_GNRC_HD_TXOUT_CNT, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	if (cnt_in != cnt_out)
	{
		pr_err("DSL_DP(%s): buffer pending (HD_TXIN=%d != HD_TXOUT=%d)\n",
			__func__, cnt_in, cnt_out);
	}

	*p_lost_cnt = cnt_in - cnt_out;

	return 0;
}

/* control operation - stop HW downstream

   PMI driver stops IPTC System-IF HW in downstream:
   - Set Abort bit in system-IF: DMA1SL_P0_CTRL1.RST = 1
   - Wait until all descriptors are returned to VRX618 from the host.
     ACA counters can be checked to ensure if all packets are written to host
     memory and descriptors returned back to VRX618: RxIn - RxOut == 0
   - No need to Halt RXOut and RxIn


*/
int dsl_dp_aca_op_cntrl_stop_hw_ds(
	dsl_dp_plat_ctx_t *p_plat_ctx,
	const unsigned int pcie_if_num,
	const unsigned int tout_ms,
	unsigned int *p_lost_cnt)
{
	unsigned int regval, wait_cnt, cnt_in, cnt_out;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data;

	DSL_DP_FCT_TRACE;

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num)))
		{return -1;}
	if (!(DSL_DP_PCIE_EP_IF_DATA_ISVALID(p_if_data)))
		{return -1;}

	/* Stop IPTC SysIF downstream - DMA1SL_P0_CTRL1.RST = 1 */
	DSL_DP_WR32(IPTC_RX_SYSIF_PORT_DMA1SL_P0_CTRL1,
		0x1, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	wait_cnt = tout_ms / DSL_DP_ACA_HALT_SLEEP_CYCLE;
	wait_cnt = wait_cnt ? wait_cnt : 1;
	while(wait_cnt--)
	{
		cnt_in  = DSL_DP_RD32(ACA_GNRC_HD_RXIN_CNT, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
		cnt_out = DSL_DP_RD32(ACA_GNRC_HD_RXOUT_CNT, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
		if (cnt_in == cnt_out)
			{break;}
		dpos_msleep(DSL_DP_ACA_HALT_SLEEP_CYCLE);
	}
	cnt_in  = DSL_DP_RD32(ACA_GNRC_HD_RXIN_CNT, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	cnt_out = DSL_DP_RD32(ACA_GNRC_HD_RXOUT_CNT, DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));
	regval = DSL_DP_RD32(IPTC_RX_SYSIF_PORT_DMA1SL_P0_CTRL1,
		DSL_DP_PCIE_VIRT_ADDR_P_GET(p_if_data));

	if (regval)
	{
		/* reset sequence pending - HW not stop */
		pr_err("DSL_DP(%s): reset sequence pending (DMA1SL_P0_CTRL1=0x%08X)\n",
			__func__, regval);
	}
	if (cnt_in != cnt_out)
	{
		pr_err("DSL_DP(%s): buffer pending (HD_RXIN=%d != HD_RXOUT=%d)\n",
			__func__, cnt_in, cnt_out);
	}

	*p_lost_cnt = cnt_in - cnt_out;

	return 0;
}


/* Returns the ACA UMT msg address (Local function)
   Clarify: Provide such function via the platform device
*/
unsigned int dsl_dp_aca_umt_msg_addr(void)
{
	return ACA_HIF_RXIN_HD_ACCUM_ADD;
}


