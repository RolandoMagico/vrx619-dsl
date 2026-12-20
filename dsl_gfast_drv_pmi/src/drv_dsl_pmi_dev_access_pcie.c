/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Phy Management Interface (PMI) device access via the PCIe Interface.
*/

#include "ifx_types.h"
#include "drv_dsl_pmi_config.h"
#include "drv_dsl_pmi_osmap.h"
#include "drv_dsl_pmi_debug.h"


#include "drv_dsl_pmi_interface.h"
#include "drv_dsl_pmi_error.h"
#include "dsl_pmi_msg_defines.h"
#include "drv_dsl_pmi_api.h"

#include "drv_dsl_pmi_reg_defines.h"
#include "drv_dsl_pmi_dev_access.h"
#include "drv_dsl_pmi_fw_defines.h"
#include "drv_dsl_pmi_fw_include.h"

#if (DSL_PMI_HAVE_PCIE_MODE == 1)

#if (DSL_PMI_PLATFORM_DATA_VERSION_USED)
	/* Platform device - include PMI platform data */
#	include "vrx618_dsl_pcie_callback_data.h"
#endif

#if (DSL_PMI_SIMULATION == 1)
#	include "pmi_sim_platform_if.h"
#endif

/* ============================================================================
   Local Macro declaration
   ========================================================================= */

#ifdef PMI_STATIC
#undef PMI_STATIC
#endif

#ifdef PMI_DEBUG
#define PMI_STATIC
#else
#define PMI_STATIC   static
#endif

#define DSL_PMI_SUPPORT_WR_RD_IO	0

/* ToDo: add OS mapping for non-Linux systems */
#define pmios_wr32(VAL_32, ADDR)	writel((VAL_32), (ADDR))
#define pmios_rd32(ADDR)		readl((ADDR))
#define pmios_swab32(VAL32)		swab32((VAL32))

#if 0
/* get the APR lock - expect the access control array index */
#define DRV_PMI_LOCK_PCIE_APR_ACC_GET(P_PCI_IF_DATA, APR_ACC_IDX)\
	/*lint -e{717}*/ \
	do { \
		(void)pmios_lockget(&(P_PCI_IF_DATA)->apr_acc_ctrl[APR_ACC_IDX].apr_lock); \
		DRV_PMI_PCIE_APR_ACC_STATUS_SET(P_PCI_IF_DATA, APR_ACC_IDX, DRV_PMI_PCIE_APR_ACC__LOCKED); \
	} while (0)

#define DRV_PMI_LOCK_PCIE_APR_ACC_RELEASE(P_PCI_IF_DATA, APR_ACC_IDX)\
	/*lint -e{717}*/ \
	do { \
		DRV_PMI_PCIE_APR_ACC_STATUS_CLEAR(P_PCI_IF_DATA, APR_ACC_IDX, DRV_PMI_PCIE_APR_ACC__LOCKED); \
		(void)pmios_lockrelease(&(P_PCI_IF_DATA)->apr_acc_ctrl[APR_ACC_IDX].apr_lock); \
	} while (0)

#define DRV_PMI_PCIE_APR_ACC_STATUS_ISINIT(P_PCI_IF_DATA, APR_ACC_IDX) \
	(((P_PCI_IF_DATA)->apr_acc_ctrl[APR_ACC_IDX].status & DRV_PMI_PCIE_APR_ACC__INIT) ? 1 : 0)
#define DRV_PMI_PCIE_APR_ACC_STATUS_ISLOCKED(P_PCI_IF_DATA, APR_ACC_IDX) \
	(((P_PCI_IF_DATA)->apr_acc_ctrl[APR_ACC_IDX].status & DRV_PMI_PCIE_APR_ACC__LOCKED) ? 1 : 0)
#define DRV_PMI_PCIE_APR_ACC_STATUS_ISVALID(P_PCI_IF_DATA, APR_ACC_IDX) \
	(((P_PCI_IF_DATA)->apr_acc_ctrl[APR_ACC_IDX].status & DRV_PMI_PCIE_APR_ACC__VALID) ? 1 : 0)
#endif

/* get the APR lock - expect the access control array index */
#define DRV_PMI_LOCK_PCIE_APR_ACC_GET(P_IF_DATA, APR_ACC_IDX)\
	/*lint -e{717}*/ \
	do { \
		(void)pmios_lockget(&(P_IF_DATA)->apr_acc_ctrl[APR_ACC_IDX].apr_lock); \
		DRV_PMI_PCIE_APR_ACC_STATUS_SET(P_IF_DATA, APR_ACC_IDX, DRV_PMI_PCIE_APR_ACC__LOCKED); \
	} while (0)

#define DRV_PMI_LOCK_PCIE_APR_ACC_RELEASE(P_IF_DATA, APR_ACC_IDX)\
	/*lint -e{717}*/ \
	do { \
		DRV_PMI_PCIE_APR_ACC_STATUS_CLEAR(P_IF_DATA, APR_ACC_IDX, DRV_PMI_PCIE_APR_ACC__LOCKED); \
		(void)pmios_lockrelease(&(P_IF_DATA)->apr_acc_ctrl[APR_ACC_IDX].apr_lock); \
	} while (0)

#define DRV_PMI_PCIE_APR_ACC_STATUS_ISINIT(P_IF_DATA, APR_ACC_IDX) \
	(((P_IF_DATA)->apr_acc_ctrl[APR_ACC_IDX].status & DRV_PMI_PCIE_APR_ACC__INIT) ? 1 : 0)
#define DRV_PMI_PCIE_APR_ACC_STATUS_ISLOCKED(P_IF_DATA, APR_ACC_IDX) \
	(((P_IF_DATA)->apr_acc_ctrl[APR_ACC_IDX].status & DRV_PMI_PCIE_APR_ACC__LOCKED) ? 1 : 0)
#define DRV_PMI_PCIE_APR_ACC_STATUS_ISVALID(P_IF_DATA, APR_ACC_IDX) \
	(((P_IF_DATA)->apr_acc_ctrl[APR_ACC_IDX].status & DRV_PMI_PCIE_APR_ACC__VALID) ? 1 : 0)


/* Map the HW APR Register index to the access control array index */
#define DRV_PMI_PCIE_APR_IDX_REG2ACC_MAP(ARP_IDX) ((ARP_IDX) - 3)


#if (DSL_PMI_DEBUG_PRINT == 1) || (DSL_PMI_ERROR_PRINT == 1)
static char *p_pmi_regtype_names[DSL_PMI_IOCTL_DEV_REG_TYPE_LAST + 1] =
	DSL_PMI_DEVICE_REG_TYPE_STR;
#endif

#define PMI_DEVICE_ORDER	PMIOS_LITTLE_ENDIAN
union val_u32_to_u16
{
	IFX_uint32_t val32;
	struct
	{
#	if PMIOS_BYTE_ORDER == PMI_DEVICE_ORDER
		IFX_uint16_t low16;
		IFX_uint16_t high16;
#	else
		IFX_uint16_t high16;
		IFX_uint16_t low16;
#	endif
	} val16;
};

PMI_STATIC IFX_int_t pmi_dev_vrx_msg_payl_type_raw(
	IFX_uint16_t msg_id)
{
	switch (msg_id)
	{
#	if (DSL_PMI_SIMULATION == 0)
	case VRX618_EVT_EOC_DATAGRAM_RECEIVE:
		return 1;
		break;
#	endif
	default:
		return 0;
	}
	return 0;
}

#if 0
PMI_STATIC IFX_int_t pmi_dev_vrx_read8(
	IFX_uint8_t *p_vrx_addr,
	const IFX_uint_t rd_size_byte,
	IFX_uint8_t *p_data8 DSL_PMI_DBG_VAR_SEP
	DSL_PMI_DBG_VAR_DECL(IFX_ulong_t, virt_addr))
{
#	if (DSL_PMI_SIMULATION == 0)
	IFX_uint_t i;
	IFX_uint32_t *p_data32 = (IFX_uint32_t *)p_data8;
	IFX_uint32_t *p_vrx_addr32 = (IFX_uint32_t *)p_vrx_addr;
	union pmi_addr_u vrx_addr;

	vrx_addr.p_addr = p_vrx_addr;

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_HIGH,
		("PMI[xx]: pmi_dev_vrx_read8 - base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, rd_size_byte=0x%X" PMI_CRLF,
			virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
			((vrx_addr.l_addr - virt_addr) & 0xFFFFF), rd_size_byte));

	for (i = 0; i < (rd_size_byte / sizeof(IFX_uint_t)); i++)
	{
		*p_data32 = swab32(readl(p_vrx_addr32++));
		p_data32++;
	}

	/* memcpy_fromio(p_data8, p_vrx_addr, rd_size_byte); */

	return IFX_SUCCESS;
#	else
	return PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
#	endif
}
#endif

PMI_STATIC IFX_int_t pmi_dev_vrx_read16(
	IFX_uint32_t *p_vrx_addr,
	const IFX_uint_t rd_size_byte,
	IFX_uint16_t *p_data16 DSL_PMI_DBG_VAR_SEP
	DSL_PMI_DBG_VAR_DECL(IFX_ulong_t, virt_addr))
{
	IFX_uint_t i;
	union val_u32_to_u16 tmp;
	union pmi_addr_u vrx_addr;

	vrx_addr.p_addr = p_vrx_addr;
	if ((vrx_addr.low32 & 0x3) || (((IFX_ulong_t)p_data16) & 0x1))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[xx]: pmi_dev_vrx_read16 - error, unaligned access "
				"(virt_addr=0x%08lX, vrx_addr=0x%01lX|%05lX, p_data=0x%08lX)" PMI_CRLF,
				virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
				((vrx_addr.l_addr - virt_addr) & 0xFFFFF), (IFX_ulong_t)p_data16));
		return PMI_ERR(RET_PMI_OP_ACC_ERR);
	}
	if (rd_size_byte & 0x1)
	{
		PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_NORMAL,
			("PMI[xx]: pmi_dev_vrx_read16 - size 16bit unaligend "
			 "(base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, rd_size_byte=0x%X)" PMI_CRLF,
			 virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
			 ((vrx_addr.l_addr - virt_addr) & 0xFFFFF), rd_size_byte));
	}

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[xx]: pmi_dev_vrx_read16 - base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, rd_size_byte=0x%X" PMI_CRLF,
			virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
			((vrx_addr.l_addr - virt_addr) & 0xFFFFF), rd_size_byte));
	for (i = 0; i < (rd_size_byte / sizeof(IFX_uint32_t)); i++)
	{
#	if (DSL_PMI_SIMULATION == 1)
		(void)pmi_sim_platform_pcie_read32_ptr(
			p_vrx_addr + i, sizeof(IFX_uint32_t), (unsigned char *)&tmp);
#	else
		tmp.val32 = p_vrx_addr[i];
#	endif
		p_data16[i * 2] = tmp.val16.low16;
		p_data16[(i * 2) + 1] = tmp.val16.high16;
		PMI_INT_DBG(PMI_REG, PMI_PRN_LOW, ("   [0x---%05lX] = 0x%04X  0x%04X" PMI_CRLF,
			((vrx_addr.l_addr + (i * sizeof(IFX_uint32_t)) - virt_addr) & 0xFFFFF),
			tmp.val16.low16, tmp.val16.high16));
	}
	if (rd_size_byte % sizeof(IFX_uint32_t))
	{
		const char *p_pad_str = IFX_NULL;
#	if (DSL_PMI_SIMULATION == 1)
		(void)pmi_sim_platform_pcie_read32_ptr(
			p_vrx_addr + i, sizeof(IFX_uint32_t), (unsigned char *)&tmp);
#	else
		tmp.val32 = p_vrx_addr[i];
#	endif
		switch (rd_size_byte % sizeof(IFX_uint32_t))
		{
		case 1:
			p_data16[i * 2] = (p_data16[i * 2] & 0xFF00) | (tmp.val16.low16 & 0x00FF);
			p_pad_str = "0x------11";
			break;
		case 2:
			p_data16[i * 2] = tmp.val16.low16;
			p_pad_str = "0x----2211";
			break;
		case 3:
			p_data16[i * 2] = tmp.val16.low16;
			p_data16[(i * 2) + 1] = (p_data16[(i * 2) + 1] & 0xFF00) | (tmp.val16.high16 & 0x00FF);
			p_pad_str = "0x--332211";
			break;
		default:
			p_pad_str = "0x????????";
			break;
		}
		PMI_INT_DBG(PMI_REG, PMI_PRN_LOW, ("   [0x---%05lX] = 0x%04X  0x%04X (PAD: %s)" PMI_CRLF,
			((vrx_addr.l_addr + (i * sizeof(IFX_uint32_t)) - virt_addr) & 0xFFFFF),
			tmp.val16.low16, tmp.val16.high16, p_pad_str));
	}

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t pmi_dev_vrx_read16__apr_isset(
	struct dsl_pmi_dev_context_s *p_device,
	const IFX_uint_t apr_idx,
	IFX_uint32_t *p_vrx_addr,
	const IFX_uint_t rd_size_byte,
	IFX_uint16_t *p_data16 DSL_PMI_DBG_VAR_SEP
	DSL_PMI_DBG_VAR_DECL(IFX_ulong_t, virt_addr))
{
	if (!PMI_DRV_APR_REG_IDX_VALID(apr_idx))
		{return PMI_ERR(RET_PMI_INTERNAL);}
	if (!DRV_PMI_PCIE_APR_ACC_STATUS_ISVALID(
			DSL_PMI_DEV_IF_DATA_GET(p_device),
			DRV_PMI_PCIE_APR_IDX_REG2ACC_MAP(apr_idx)))
		{return PMI_ERR(RET_PMI_INTERNAL);}

	return pmi_dev_vrx_read16(
		p_vrx_addr, rd_size_byte, p_data16 DSL_PMI_DBG_VAR_SEP
		DSL_PMI_DBG_VAR_USE(virt_addr));
}

PMI_STATIC IFX_int_t pmi_dev_vrx_write16(
	IFX_uint32_t *p_vrx_addr,
	const IFX_uint_t wr_size_byte,
	const IFX_uint16_t *p_data16 DSL_PMI_DBG_VAR_SEP
	DSL_PMI_DBG_VAR_DECL(IFX_ulong_t, virt_addr))
{
	IFX_uint_t i;
	union val_u32_to_u16 tmp;
	union pmi_addr_u vrx_addr;

	vrx_addr.p_addr = p_vrx_addr;
	if ((vrx_addr.low32 & 0x3) || (((IFX_ulong_t)p_data16) & 0x1))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[xx]: pmi_dev_vrx_write16 - error, unaligned access "
				"(virt_addr=0x%08lX, vrx_addr=0x%01lX|%05lX, p_data=0x%08lX)" PMI_CRLF,
				virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
				((vrx_addr.l_addr - virt_addr) & 0xFFFFF), (IFX_ulong_t)p_data16));
		return PMI_ERR(RET_PMI_OP_ACC_ERR);
	}
	if (wr_size_byte & 0x1)
	{
		PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_NORMAL,
			("PMI[xx]: pmi_dev_vrx_write16 - size 16bit unaligend "
			 "(base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, wr_size_byte=0x%X)" PMI_CRLF,
			 virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
			 ((vrx_addr.l_addr - virt_addr) & 0xFFFFF), wr_size_byte));
	}

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[xx]: pmi_dev_vrx_write16 - base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, wr_size_byte=0x%X" PMI_CRLF,
			virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
			((vrx_addr.l_addr - virt_addr) & 0xFFFFF), wr_size_byte));
	for (i = 0; i < (wr_size_byte / sizeof(IFX_uint32_t)); i++)
	{
		tmp.val16.low16 = p_data16[i * 2];
		tmp.val16.high16 = p_data16[(i * 2) + 1];
		PMI_INT_DBG(PMI_REG, PMI_PRN_LOW, ("   [0x---%05lX] = 0x%04X  0x%04X" PMI_CRLF,
			((vrx_addr.l_addr + (i * sizeof(IFX_uint32_t)) - virt_addr) & 0xFFFFF),
			tmp.val16.low16, tmp.val16.high16));
#	if (DSL_PMI_SIMULATION == 1)
		(void)pmi_sim_platform_pcie_write32_ptr(
			p_vrx_addr + i,
			sizeof(IFX_uint32_t), (unsigned char *)&tmp);
#	else
		p_vrx_addr[i] = tmp.val32;
#	endif
	}

	/* read modify write remaining bytes */
	if (wr_size_byte % sizeof(IFX_uint32_t))
	{
		const char *p_pad_str = IFX_NULL;
#	if (DSL_PMI_SIMULATION == 1)
		(void)pmi_sim_platform_pcie_read32_ptr(
			p_vrx_addr + i, sizeof(IFX_uint32_t), (unsigned char *)&tmp);
#	else
		tmp.val32 = p_vrx_addr[i];
#	endif

		switch (wr_size_byte % sizeof(IFX_uint32_t))
		{
		case 1:
			tmp.val16.low16 =  (tmp.val16.low16 & 0xFF00) | (p_data16[i * 2] & 0x00FF);
			p_pad_str = "0x------11";
			break;
		case 2:
			tmp.val16.low16 =  p_data16[i * 2];
			p_pad_str = "0x----2211";
			break;
		case 3:
			tmp.val16.low16 =  p_data16[i * 2];
			tmp.val16.high16 =  (tmp.val16.high16 & 0xFF00) | (p_data16[(i * 2) + 1] & 0x00FF);
			p_pad_str = "0x--332211";
			break;
		default:
			p_pad_str = "0x????????";
			break;
		}
		PMI_INT_DBG(PMI_REG, PMI_PRN_LOW, ("   [0x---%05lX] = 0x%04X  0x%04X (PAD: %s)" PMI_CRLF,
			((vrx_addr.l_addr + (i * sizeof(IFX_uint32_t)) - virt_addr) & 0xFFFFF),
			tmp.val16.low16, tmp.val16.high16, p_pad_str));

#	if (DSL_PMI_SIMULATION == 1)
		(void)pmi_sim_platform_pcie_write32_ptr(
			p_vrx_addr + i, sizeof(IFX_uint32_t), (unsigned char *)&tmp);
#	else
		p_vrx_addr[i] = tmp.val32;
#	endif
	}

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t pmi_dev_vrx_read32(
	IFX_uint32_t *p_vrx_addr,
	const IFX_uint_t rd_size_byte,
	IFX_uint8_t *p_data DSL_PMI_DBG_VAR_SEP
	DSL_PMI_DBG_VAR_DECL(IFX_ulong_t, virt_addr))
{
#if (DSL_PMI_SIMULATION == 1)
	union pmi_addr_u vrx_addr;

	vrx_addr.p_addr = p_vrx_addr;
	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[xx]: pmi_dev_vrx_read32 - base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, rd_size_byte=0x%X" PMI_CRLF,
			virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF) ,
			((vrx_addr.l_addr - virt_addr) & 0xFFFFF), rd_size_byte));
	return pmi_sim_platform_pcie_read32_ptr(
		p_vrx_addr, rd_size_byte, p_data);
#else
	IFX_uint_t i;
	IFX_uint32_t *p_data32 = (IFX_uint32_t *)p_data;
	union pmi_addr_u vrx_addr;

	vrx_addr.p_addr = p_vrx_addr;
	if ((vrx_addr.low32 & 0x3) || (rd_size_byte & 0x3) || (((IFX_uintptr_t)p_data) & 0x3))
	{
		PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_HIGH,
			("PMI[xx]: pmi_dev_vrx_read32 - pcie_apr_addr=0x%08lX, rd_size_byte=0x%X, p_data=0x%08lX - unaligend" PMI_CRLF,
				vrx_addr.l_addr, rd_size_byte, (IFX_uintptr_t)p_data));
	}

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[xx]: pmi_dev_vrx_read32 - base_addr=0x%08lX, dev_addr=0x%0lX|%05lX, rd_size_byte=0x%X" PMI_CRLF,
			virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
			((vrx_addr.l_addr - virt_addr) & 0xFFFFF), rd_size_byte));
	for (i = 0; i < (rd_size_byte / sizeof(IFX_uint32_t)); i++)
	{
		p_data32[i] = p_vrx_addr[i];
		PMI_INT_DBG(PMI_REG, PMI_PRN_LOW, ("   [0x---%05lX] = 0x%X" PMI_CRLF,
			((vrx_addr.l_addr + (i * sizeof(IFX_uint32_t)) - virt_addr) & 0xFFFFF), p_data32[i]));
	}

	return IFX_SUCCESS;
#endif
}

/* Read32 raw - no swap
*/
PMI_STATIC IFX_int_t pmi_dev_vrx_read32_raw(
	IFX_uint32_t *p_vrx_addr,
	const IFX_uint_t rd_size_byte,
	IFX_uint8_t *p_data8 DSL_PMI_DBG_VAR_SEP
	DSL_PMI_DBG_VAR_DECL(IFX_ulong_t, virt_addr))
{
#if (DSL_PMI_SIMULATION == 1)
	union pmi_addr_u vrx_addr;

	vrx_addr.p_addr = p_vrx_addr;
	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[xx]: pmi_dev_vrx_read_raw - base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, rd_size_byte=0x%X" PMI_CRLF,
			virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF) ,
			((vrx_addr.l_addr - virt_addr) & 0xFFFFF), rd_size_byte));

	/* Win32 Simulation: assume device order == host order */
	return pmi_sim_platform_pcie_read32_ptr(
		p_vrx_addr, rd_size_byte, p_data8);
#else
	IFX_uint_t i, rd_size_32;
	IFX_uint32_t *p_data32 = (IFX_uint32_t *)p_data8;
	IFX_uint32_t *p_vrx_addr32 = p_vrx_addr;
	union pmi_addr_u vrx_addr;

	rd_size_32 = rd_size_byte / sizeof(IFX_uint32_t);
	vrx_addr.p_addr = p_vrx_addr;
	if ((vrx_addr.low32 & 0x3) || (((IFX_uintptr_t)p_data8) & 0x3))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[xx]: pmi_dev_vrx_read_raw - error, unaligned access "
				"(virt_addr=0x%08lX, vrx_addr=0x%01lX|%05lX, p_data=0x%08lX)" PMI_CRLF,
				virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
				((vrx_addr.l_addr - virt_addr) & 0xFFFFF), (IFX_ulong_t)p_data8));
		return PMI_ERR(RET_PMI_OP_ACC_ERR);
	}
	if (rd_size_byte & 0x3)
	{
		rd_size_32++;

		PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_HIGH,
			("PMI[xx]: pmi_dev_vrx_read_raw - size 32bit unaligend "
			 "(base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, rd_size_byte=0x%X)" PMI_CRLF,
			 virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
			 ((vrx_addr.l_addr - virt_addr) & 0xFFFFF), rd_size_byte));
	}
	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[xx]: pmi_dev_vrx_read_raw - base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, rd_size_byte=0x%X" PMI_CRLF,
			virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
			((vrx_addr.l_addr - virt_addr) & 0xFFFFF), rd_size_byte));

	for (i = 0; i < rd_size_32; i++)
	{
#		if PMIOS_BYTE_ORDER == PMI_DEVICE_ORDER
		*p_data32 = pmios_rd32(p_vrx_addr32++);
		p_data32++;
#		else
		*p_data32 = pmios_swab32(pmios_rd32(p_vrx_addr32++));
		p_data32++;
#		endif
	}

	return IFX_SUCCESS;
#endif
}

PMI_STATIC IFX_int_t pmi_dev_vrx_write32_raw(
	IFX_uint32_t *p_vrx_addr,
	const IFX_uint_t wr_size_byte,
	const IFX_uint8_t *p_data DSL_PMI_DBG_VAR_SEP
	DSL_PMI_DBG_VAR_DECL(IFX_ulong_t, virt_addr))
{
#if (DSL_PMI_SIMULATION == 1)
	union pmi_addr_u vrx_addr;

	vrx_addr.p_addr = p_vrx_addr;
	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[xx]: pmi_dev_vrx_write32_raw - base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, wr_size_byte=0x%X" PMI_CRLF,
			virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
			((vrx_addr.l_addr - virt_addr) & 0xFFFFF), wr_size_byte));
	return pmi_sim_platform_pcie_write32_ptr(
		p_vrx_addr, wr_size_byte, p_data);
#else
	IFX_uint_t i, wr_size_32;
	IFX_uint32_t *p_vrx_addr32 = p_vrx_addr;
	IFX_uint32_t *p_data32 = (IFX_uint32_t *)p_data;
	union pmi_addr_u vrx_addr;

	wr_size_32 = wr_size_byte / sizeof(IFX_uint32_t);
	vrx_addr.p_addr = p_vrx_addr;
	if ((vrx_addr.low32 & 0x3) || (((IFX_uintptr_t)p_data) & 0x3))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[xx]: pmi_dev_vrx_write32_raw - pcie_apr_addr=0x%08lX, wr_size_byte=0x%X, p_data=0x%08lX - unaligend" PMI_CRLF,
				vrx_addr.l_addr, wr_size_byte, (IFX_uintptr_t)p_data));
		return PMI_ERR(RET_PMI_OP_ACC_ERR);
	}
	if (wr_size_byte & 0x3)
	{
		wr_size_32++;

		PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_HIGH,
			("PMI[xx]: pmi_dev_vrx_write32_raw - size 32bit unaligend "
			 "(base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, wr_size_byte=0x%X)" PMI_CRLF,
			 virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
			 ((vrx_addr.l_addr - virt_addr) & 0xFFFFF), wr_size_byte));
	}

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[xx]: pmi_dev_vrx_write32_raw - base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, wr_size_byte=0x%X" PMI_CRLF,
			virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
			((vrx_addr.l_addr - virt_addr) & 0xFFFFF), wr_size_byte));
	for (i = 0; i < wr_size_32; i++)
	{
#		if PMIOS_BYTE_ORDER == PMI_DEVICE_ORDER
		pmios_wr32(*p_data32, p_vrx_addr32++);
		p_data32++;
#		else
		pmios_wr32(pmios_swab32(*p_data32), p_vrx_addr32++);
		p_data32++;
#		endif
	}

	return IFX_SUCCESS;
#endif
}

PMI_STATIC IFX_int_t pmi_dev_vrx_write16__apr_isset(
	struct dsl_pmi_dev_context_s *p_device,
	const IFX_uint_t apr_idx,
	IFX_uint32_t *p_vrx_addr,
	const IFX_uint_t wr_size_byte,
	const IFX_uint16_t *p_data16 DSL_PMI_DBG_VAR_SEP
	DSL_PMI_DBG_VAR_DECL(IFX_ulong_t, virt_addr))
{
	if (!PMI_DRV_APR_REG_IDX_VALID(apr_idx))
		{return PMI_ERR(RET_PMI_INTERNAL);}
	if (!DRV_PMI_PCIE_APR_ACC_STATUS_ISVALID(
			DSL_PMI_DEV_IF_DATA_GET(p_device),
			DRV_PMI_PCIE_APR_IDX_REG2ACC_MAP(apr_idx)))
		{return PMI_ERR(RET_PMI_INTERNAL);}

	return pmi_dev_vrx_write16(
		p_vrx_addr, wr_size_byte, p_data16 DSL_PMI_DBG_VAR_SEP
		DSL_PMI_DBG_VAR_USE(virt_addr));
}

PMI_STATIC IFX_int_t pmi_dev_vrx_write32(
	IFX_uint32_t *p_vrx_addr,
	const IFX_uint_t wr_size_byte,
	const IFX_uint8_t *p_data DSL_PMI_DBG_VAR_SEP
	DSL_PMI_DBG_VAR_DECL(IFX_ulong_t, virt_addr))
{
#if (DSL_PMI_SIMULATION == 1)
	union pmi_addr_u vrx_addr;

	vrx_addr.p_addr = p_vrx_addr;
	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[xx]: pmi_dev_vrx_write32 - base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, wr_size_byte=0x%X" PMI_CRLF,
			virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
			((vrx_addr.l_addr - virt_addr) & 0xFFFFF), wr_size_byte));
	return pmi_sim_platform_pcie_write32_ptr(
		p_vrx_addr, wr_size_byte, p_data);
#else
	IFX_uint_t i;
	IFX_uint32_t *p_data32 = (IFX_uint32_t *)p_data;
	union pmi_addr_u vrx_addr;

	vrx_addr.p_addr = p_vrx_addr;
	if ((vrx_addr.low32 & 0x3) || (wr_size_byte & 0x3) || (((IFX_uintptr_t)p_data) & 0x3))
	{
		PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_HIGH,
			("PMI[xx]: pmi_dev_vrx_write32 - pcie_apr_addr=0x%08lX, wr_size_byte=0x%X, p_data=0x%08lX - unaligend" PMI_CRLF,
				vrx_addr.l_addr, wr_size_byte, (IFX_uintptr_t)p_data));
	}

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[xx]: pmi_dev_vrx_write32 - base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, wr_size_byte=0x%X" PMI_CRLF,
			virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
			((vrx_addr.l_addr - virt_addr) & 0xFFFFF), wr_size_byte));
	for (i = 0; i < (wr_size_byte / sizeof(IFX_uint32_t)); i++)
	{
		PMI_INT_DBG(PMI_REG, PMI_PRN_LOW, ("   [0x---%05lX] = 0x%X" PMI_CRLF,
			((vrx_addr.l_addr + (i * sizeof(IFX_uint32_t) - virt_addr)) & 0xFFFFF), p_data32[i]));
		p_vrx_addr[i] = p_data32[i];

	}

	return IFX_SUCCESS;
#endif
}

#if (DSL_PMI_SUPPORT_WR_RD_IO == 1)

PMI_STATIC IFX_int_t pmi_dev_pcie_read_io32(
	IFX_uint32_t *p_vrx_addr,
	const IFX_uint_t rd_size_byte,
	IFX_uint8_t *p_data DSL_PMI_DBG_VAR_SEP
	DSL_PMI_DBG_VAR_DECL(IFX_ulong_t, virt_addr))
{
#if (DSL_PMI_SIMULATION == 1)
	union pmi_addr_u vrx_addr;

	vrx_addr.p_addr = p_vrx_addr;
	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[xx]: pmi_dev_pcie_read_io32 - base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, rd_size_byte=0x%X" PMI_CRLF,
			virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
			((vrx_addr.l_addr - virt_addr) & 0xFFFFF),
			rd_size_byte));
	return pmi_sim_platform_pcie_read32_ptr(
		p_vrx_addr, rd_size_byte, p_data);
#else
	IFX_int_t i;
	IFX_uint32_t *p_data32 = (IFX_uint32_t *)p_data;
	union pmi_addr_u vrx_addr;

	vrx_addr.p_addr = p_vrx_addr;
	if ((vrx_addr.low32 & 0x3) || (rd_size_byte & 0x3) || (((IFX_uintptr_t)p_data) & 0x3))
	{
		PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_HIGH,
			("PMI[xx]: pmi_dev_pcie_read_io32 - base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, rd_size_byte=0x%X, p_data=0x%08lX - unaligend" PMI_CRLF,
				virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
				((vrx_addr.l_addr - virt_addr) & 0xFFFFF), rd_size_byte, (IFX_uintptr_t)p_data));
	}

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[xx]: pmi_dev_pcie_read_io32 - base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, rd_size_byte=0x%X" PMI_CRLF,
			virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
			((vrx_addr.l_addr - virt_addr) & 0xFFFFF), rd_size_byte));
	for (i = 0; i < (rd_size_byte / sizeof(IFX_uint32_t)); i++)
	{
		p_data32[i] = pmios_rd32(vrx_addr.p_addr);
		PMI_INT_DBG(PMI_REG, PMI_PRN_LOW, ("IO:   [0x---%05lX] = 0x%X" PMI_CRLF,
			(((IFX_uint32_t)vrx_addr.l_addr - virt_addr) & 0xFFFFF), p_data32[i]));
		vrx_addr.l_addr += sizeof(IFX_uint32_t);
	}

	return IFX_SUCCESS;
#endif
}

PMI_STATIC IFX_int_t pmi_dev_pcie_write_io32(
	IFX_uint32_t *p_vrx_addr,
	const IFX_uint_t wr_size_byte,
	const IFX_uint8_t *p_data DSL_PMI_DBG_VAR_SEP
	DSL_PMI_DBG_VAR_DECL(IFX_ulong_t, virt_addr))
{
#if (DSL_PMI_SIMULATION == 1)
	union pmi_addr_u vrx_addr;

	vrx_addr.p_addr = p_vrx_addr;
	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[xx]: pmi_dev_pcie_write_io32 - base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, wr_size_byte=0x%X" PMI_CRLF,
			virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
			((vrx_addr.l_addr - virt_addr) & 0xFFFFF), wr_size_byte));
	return pmi_sim_platform_pcie_write32_ptr(
		p_vrx_addr, wr_size_byte, p_data);
#else
	IFX_int_t i;
	IFX_uint32_t *p_data32 = (IFX_uint32_t *)p_data;
	union pmi_addr_u vrx_addr;

	vrx_addr.p_addr = p_vrx_addr;
	if ((vrx_addr.low32 & 0x3) || (wr_size_byte & 0x3) || (((IFX_uint32_t)p_data) & 0x3))
	{
		PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_HIGH,
			("PMI[xx]: pmi_dev_pcie_write_io32 - base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, wr_size_byte=0x%X, p_data=0x%08lX - unaligend" PMI_CRLF,
				virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
				((vrx_addr.l_addr - virt_addr) & 0xFFFFF), wr_size_byte, (IFX_uintptr_t)p_data));
	}

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[xx]: pmi_dev_pcie_write_io32 - base_addr=0x%08lX, dev_addr=0x%01lX|%05lX, wr_size_byte=0x%X" PMI_CRLF,
			virt_addr, (((vrx_addr.l_addr - virt_addr) >> 20) & 0xF),
			((vrx_addr.l_addr - virt_addr) & 0xFFFFF), wr_size_byte));
	for (i = 0; i < (wr_size_byte / sizeof(IFX_uint32_t)); i++)
	{
		PMI_INT_DBG(PMI_REG, PMI_PRN_LOW, ("IO:   [0x---%05lX] = 0x%X" PMI_CRLF,
			((vrx_addr.l_addr - virt_addr) & 0xFFFFF), p_data32[i]));
		pmios_wr32(p_data32[i], vrx_addr.p_addr);
		vrx_addr.l_addr += sizeof(IFX_uint32_t);
	}

	return IFX_SUCCESS;
#endif
}

#error "pmi_dev_apr_reg_set_io32 - rework concept change"
/* Rework:
   - support ARP lock and release
   - support bonding
*/
PMI_STATIC IFX_int_t pmi_dev_apr_reg_set_io32(
	struct dsl_pmi_dev_interface_s *p_dev_if,
	IFX_uint_t apr_idx,
	IFX_uint32_t apr_val)
{
	IFX_uint32_t pcie_addr, virt_addr;
	struct dsl_drv_pmi_if_data_s *p_if_data = p_dev_if->p_if_data;

	if (apr_idx < PMI_DRV_APR_REG_IDX_FIRST)
	{
		PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
			("PMI[--]: dev_apr_reg_set_io32 - APR[%02d] - skipped" PMI_CRLF,
			apr_idx));
		return IFX_SUCCESS;
	}

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[--]: dev_apr_reg_set_io32 - APR[%02d]=0x%08X" PMI_CRLF,
		apr_idx, apr_val));

	pcie_addr = (IFX_uint32_t)
		p_if_data->reg_info[e_dsl_pmi_reg_type_hostctrl].p_reg_base_apr;
	virt_addr = pcie_addr - VRX618_HOST_REG_DEV_ADDR24;
	pcie_addr += PMI_DRV_APR_REG_ADDR_OFF_GET(apr_idx);

	return pmi_dev_pcie_write_io32(
		pcie_addr, sizeof(IFX_uint32_t), (IFX_uint8_t *)&apr_val
		DSL_PMI_DBG_VAR_SEP DSL_PMI_DBG_VAR_USE(virt_addr));
}
#endif /* #if (DSL_PMI_SUPPORT_WR_RD_IO == 1) */

PMI_STATIC IFX_int_t pmi_dev_reg_vrx_addr_get(
	struct dsl_pmi_dev_context_s *p_device,
	enum dsl_pmi_device_reg_type_e e_reg_type,
	IFX_uint_t reg_idx,
	IFX_uint_t *p_apr_idx,
	IFX_uint_t *p_apr_val,
	IFX_uint32_t **pp_vrx_addr)
{
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);
	struct pmi_dev_reg_info_s *p_reg_info = IFX_NULL;

	if ((e_reg_type < DSL_PMI_IOCTL_DEV_REG_TYPE_FIRST) ||
            (e_reg_type > DSL_PMI_IOCTL_DEV_REG_TYPE_LAST))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: pmi_dev_reg_vrx_addr_get[--] - e_reg_type=%d invalid" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), e_reg_type));
		return PMI_ERR(RET_PMI_OP_USER_ARGS);
	}
	p_reg_info = &p_if_data->reg_info[e_reg_type];
	if (reg_idx >= (IFX_uint_t)p_reg_info->reg_idx_last)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: pmi_dev_reg_vrx_addr_get[%d](%s) - reg_idx=%d invalid (max=%d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), e_reg_type, p_pmi_regtype_names[e_reg_type],
			reg_idx, p_reg_info->reg_idx_last -1));
		return PMI_ERR(RET_PMI_OP_USER_ARGS);
	}

	if ((p_reg_info->reg_base_addr24 > PMI_DEVICE_ADDR24_ACA_RANGE_END) ||
	    (DRV_PMI_BND_TYPE_ISSLAVE(p_device)))
	{
		/* APR register required */
		if (!PMI_DRV_APR_REG_IDX_VALID(*p_apr_idx))
		{
			PMI_INT_ERR(PMI_PCIE_ACC,
				("PMI[%02d]: pmi_dev_reg_vrx_addr_get[%d](%s)::%d - "
				"APR required (apr_idx=%d)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), e_reg_type,
				p_pmi_regtype_names[e_reg_type], reg_idx, *p_apr_idx));
			return PMI_ERR(RET_PMI_OP_USER_ARGS);
		}
		*pp_vrx_addr = pmi_vrx_apr_addr_calc(
			DRV_PMI_IF_DATA_VIRT_ADDR_U(p_if_data), *p_apr_idx,
			p_reg_info->reg_base_addr24 + (reg_idx * sizeof(IFX_uint32_t)));

		if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
		{
			*p_apr_val = (PMI_DEVICE_ADDR24_APR_GET(p_reg_info->reg_base_addr24) |
				DRV_PMI_APR_ICB_DEST);
		}
		else
		{
			*p_apr_val = PMI_DEVICE_ADDR24_APR_GET(p_reg_info->reg_base_addr24);
		}
	}
	else
	{
		*p_apr_idx = 0;
		*pp_vrx_addr = pmi_vrx_addr_calc(
			DRV_PMI_IF_DATA_VIRT_ADDR_U(p_if_data),
			p_reg_info->reg_base_addr24 + (reg_idx * sizeof(IFX_uint32_t)));

		*p_apr_val = 0;
	}

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t pmi_dev_addr_24_to_vrx(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	IFX_uint_t *p_apr_idx,
	IFX_uint_t *p_apr_val,
	IFX_uint32_t **pp_vrx_addr)
{
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if ((dev_addr24 > PMI_DEVICE_ADDR24_ACA_RANGE_END) ||
	    (DRV_PMI_BND_TYPE_ISSLAVE(p_device)))
	{
		/* APR register required */
		if (!PMI_DRV_APR_REG_IDX_VALID(*p_apr_idx))
		{
			PMI_INT_ERR(PMI_PCIE_ACC,
				("PMI[%02d]: dev_addr_24_to_pcie addr24=0x%08X, slave=%d - "
				"APR required (apr_idx=%d)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), dev_addr24,
				DRV_PMI_BND_TYPE_ISSLAVE(p_device), *p_apr_idx));
			return PMI_ERR(RET_PMI_OP_USER_ARGS);
		}
		*pp_vrx_addr = pmi_vrx_apr_addr_calc(
			DRV_PMI_IF_DATA_VIRT_ADDR_U(p_if_data), *p_apr_idx, dev_addr24);
		if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
		{
			*p_apr_val = (PMI_DEVICE_ADDR24_APR_GET(dev_addr24) |
				DRV_PMI_APR_ICB_DEST);
		}
		else
		{
			*p_apr_val = PMI_DEVICE_ADDR24_APR_GET(dev_addr24);
		}
	}
	else
	{
		*p_apr_idx = 0;
		*pp_vrx_addr = pmi_vrx_addr_calc(
			DRV_PMI_IF_DATA_VIRT_ADDR_U(p_if_data), dev_addr24);
		*p_apr_val = 0;
	}

	return IFX_SUCCESS;
}



PMI_STATIC IFX_int_t pmi_dev_apr_lock_get(
	struct dsl_drv_pmi_if_data_s *p_if_data,
	IFX_uint_t b_acc_lock,
	IFX_uint_t apr_acc_idx)
{
	if (b_acc_lock)
		{DRV_PMI_LOCK_PCIE_APR_ACC_GET(p_if_data, apr_acc_idx);}

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t pmi_dev_apr_lock_release(
	struct dsl_drv_pmi_if_data_s *p_if_data,
	IFX_uint_t b_acc_lock,
	IFX_uint_t apr_acc_idx)
{
	if (b_acc_lock)
	{
		if (DRV_PMI_PCIE_APR_ACC_STATUS_ISLOCKED(p_if_data, apr_acc_idx))
			{DRV_PMI_LOCK_PCIE_APR_ACC_RELEASE(p_if_data, apr_acc_idx);}
	}

	return IFX_SUCCESS;
}


/* APR register access
   - b_lock: lock before access
   - set the given value
*/
PMI_STATIC IFX_int_t pmi_dev_apr_reg_set(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t b_acc_lock,
	IFX_uint_t apr_idx,
	IFX_uint32_t apr_val)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint32_t tmp_val = 0, tmp_idx = 0, apr_acc_idx;
	IFX_uint32_t *p_vrx_addr = IFX_NULL;
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dev_apr_reg_set - bnd slave has no APR" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_INTERNAL);
	}
	if (apr_idx < PMI_DRV_APR_REG_IDX_FIRST)
	{
		PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
			("PMI[--]: dev_apr_reg_set - phy_addr=0x%08lX APR[%02d] - skipped" PMI_CRLF,
			DRV_PMI_DEV_PHY_ADDR_L_GET(p_device), apr_idx));
		return IFX_SUCCESS;
	}
	if (!PMI_DRV_APR_REG_IDX_VALID(apr_idx))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dev_apr_reg_set - apr_idx=%d invalid" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), apr_idx));
		return PMI_ERR(RET_PMI_INTERNAL);
	}

	if ((retval = pmi_dev_reg_vrx_addr_get(p_device,
			e_dsl_pmi_reg_type_hostctrl,
			PMI_DRV_APR_REG_IDX_GET(apr_idx),
			&tmp_idx, &tmp_val, &p_vrx_addr)) != IFX_SUCCESS)
		{return retval;}

	apr_acc_idx = DRV_PMI_PCIE_APR_IDX_REG2ACC_MAP(apr_idx);
	(void)pmi_dev_apr_lock_get(p_if_data, b_acc_lock, apr_acc_idx);

	if ((retval = pmi_dev_vrx_write32(
			p_vrx_addr, sizeof(IFX_uint32_t), (IFX_uint8_t *)&apr_val
			DSL_PMI_DBG_VAR_SEP DSL_PMI_DBG_VAR_USE(
			DRV_PMI_IF_DATA_VIRT_ADDR_L_GET(p_if_data))))
		!= IFX_SUCCESS)
	{
		if (b_acc_lock)
			{DRV_PMI_LOCK_PCIE_APR_ACC_RELEASE(p_if_data, apr_acc_idx);}
		return retval;
	}
	DRV_PMI_PCIE_APR_ACC_STATUS_SET(p_if_data, apr_acc_idx, DRV_PMI_PCIE_APR_ACC__VALID);

	return IFX_SUCCESS;

}

PMI_STATIC IFX_int_t pmi_dev_apr_reg_release(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t b_acc_lock,
	IFX_uint_t apr_idx)
{
	IFX_uint_t apr_acc_idx;
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if (apr_idx < PMI_DRV_APR_REG_IDX_FIRST)
	{
		PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
			("PMI[--]: dev_apr_reg_rel - phy_addr=0x%08lX APR[%02d] - skipped" PMI_CRLF,
			DRV_PMI_DEV_PHY_ADDR_L_GET(p_device), apr_idx));
		return IFX_SUCCESS;
	}
	if (!PMI_DRV_APR_REG_IDX_VALID(apr_idx))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dev_apr_reg_rel - apr_idx=%d invalid" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), apr_idx));
		return PMI_ERR(RET_PMI_INTERNAL);
	}

	apr_acc_idx = DRV_PMI_PCIE_APR_IDX_REG2ACC_MAP(apr_idx);
	DRV_PMI_PCIE_APR_ACC_STATUS_CLEAR(p_if_data,
		apr_acc_idx, DRV_PMI_PCIE_APR_ACC__VALID);
	(void)pmi_dev_apr_lock_release(p_if_data, b_acc_lock, apr_acc_idx);

	return IFX_SUCCESS;
}


/*
   Write to a Device Register.
*/
PMI_STATIC IFX_int_t pmi_dev_reg_set(
	struct dsl_pmi_dev_context_s *p_device,
	enum dsl_pmi_device_reg_type_e e_reg_type,
	IFX_uint_t reg_idx,
	IFX_uint_t apr_idx,
	IFX_uint32_t regval)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t b_acc_lock = 1;
	IFX_uint32_t apr_val;
	IFX_uint32_t *p_vrx_addr = IFX_NULL;
	struct dsl_pmi_dev_context_s *p_apr_dev = IFX_NULL;

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[%02d]: dev_reg_set[%d](%s) - reg_idx[%02d]=0x%08X" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), e_reg_type, p_pmi_regtype_names[e_reg_type],
		reg_idx, regval));

	if ((retval = pmi_dev_reg_vrx_addr_get(p_device,
			e_reg_type, reg_idx, &apr_idx,
			&apr_val, &p_vrx_addr)) != IFX_SUCCESS)
		{return retval;}
	if (apr_idx)
	{
		if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
		{
			if (!(p_apr_dev = DRV_PMI_BND_RDEV_GET(p_device)))
			{
				PMI_INT_ERR(PMI,
					("PMI[%02d]: dev_reg_set - slave, missing master" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device)));
				return PMI_ERR(RET_PMI_INTERNAL);
			}
		}
		else
			{p_apr_dev = p_device;}

		if ((retval = pmi_dev_apr_reg_set(p_apr_dev,
				b_acc_lock, apr_idx, apr_val)) != IFX_SUCCESS)
			{return retval;}
	}

	retval = pmi_dev_vrx_write32(
		p_vrx_addr, sizeof(IFX_uint32_t), (IFX_uint8_t *)&regval
		DSL_PMI_DBG_VAR_SEP DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)));

	if (apr_idx)
		{(void)pmi_dev_apr_reg_release(p_apr_dev, b_acc_lock, apr_idx);}

	return retval;
}

/*
   Read a Device Register
*/
PMI_STATIC IFX_int_t pmi_dev_reg_get(
	struct dsl_pmi_dev_context_s *p_device,
	enum dsl_pmi_device_reg_type_e e_reg_type,
	IFX_uint_t reg_idx,
	IFX_uint_t apr_idx,
	IFX_uint32_t *p_regval)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t b_acc_lock = 1;
	IFX_uint32_t apr_val, regval = 0xDEADBEEF;
	IFX_uint32_t *p_vrx_addr = IFX_NULL;
	struct dsl_pmi_dev_context_s *p_apr_dev = IFX_NULL;

	if ((retval = pmi_dev_reg_vrx_addr_get(p_device,
			e_reg_type, reg_idx, &apr_idx,
			&apr_val, &p_vrx_addr)) != IFX_SUCCESS)
		{return retval;}

	if (apr_idx)
	{
		if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
		{
			p_apr_dev = DRV_PMI_BND_RDEV_GET(p_device);
			if (p_apr_dev == IFX_NULL)
			{
				PMI_INT_ERR(PMI,
					("PMI[%02d]: dev_reg_get - slave, missing master" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device)));
				return PMI_ERR(RET_PMI_INTERNAL);
			}
		}
		else
		{
			p_apr_dev = p_device;
		}

		if ((retval = pmi_dev_apr_reg_set(p_apr_dev,
				b_acc_lock, apr_idx, apr_val)) != IFX_SUCCESS)
			{return retval;}
	}

	retval = pmi_dev_vrx_read32(
		p_vrx_addr, sizeof(IFX_uint32_t), (IFX_uint8_t *)&regval DSL_PMI_DBG_VAR_SEP
		DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)));

	if (apr_idx)
		{(void)pmi_dev_apr_reg_release(p_apr_dev, b_acc_lock, apr_idx);}

	*p_regval = regval;

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[%02d]: dev_reg_get[%d](%s) - reg_idx[%02d]=0x%08X" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), e_reg_type, p_pmi_regtype_names[e_reg_type],
		reg_idx, regval));

	return retval;
}




/* Read and check the mailbox status (interrupt flag, H2D mailbox control)

   !!! APR for memory access must be already set !!!
*/
PMI_STATIC IFX_int_t pmi_h2d_fw_msg_status_get(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t apr_idx,
	IFX_uint32_t *p_vrx_mbox_addr,
	dsl_pmi_reg32_t *p_h2d_int_stat,
	struct pmi_dsl_fw_mbox_msg_ctrl_s *p_h2d_mbx_fw_hdr)
{
	IFX_int_t retval = IFX_SUCCESS;
	dsl_pmi_reg32_t h2d_int_stat = 0;
	IFX_uint16_t tmp[2];

	/*
	   check H2D interrupt status and H2D mailbox status
	*/
	if ((retval = pmi_dev_reg_get(p_device,
			e_dsl_pmi_reg_type_hostctrl, e_host_reg_me_m2d_ints,
			PMI_DRV_APR_IDX_CTRL_USR, &h2d_int_stat)) != IFX_SUCCESS)
		{return retval;}

	if ((retval = pmi_dev_vrx_read16__apr_isset(p_device, apr_idx,
			p_vrx_mbox_addr, 4, (IFX_uint16_t *)&tmp DSL_PMI_DBG_VAR_SEP
			DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
		{return retval;}

	if (p_h2d_int_stat)
		*p_h2d_int_stat = (h2d_int_stat & PMI_HOST_REG_ME_M2D_INT_MSG_MASK);

	if (p_h2d_mbx_fw_hdr)
	{
		p_h2d_mbx_fw_hdr->ctrl = (IFX_uint_t)tmp[0];
		p_h2d_mbx_fw_hdr->pad = (IFX_uint_t)tmp[1];
	}

	return IFX_SUCCESS;
}

/* Trigger Msg available

   !!! APR for memory access must be already set !!!
*/
PMI_STATIC IFX_int_t pmi_h2d_fw_msg_avail_set(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t *p_vrx_mbox_addr)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct pmi_dsl_fw_mbox_msg_ctrl_s h2d_mbx_fw_hdr = {PMI_MBOX_CTRL_H2D_MSG_AVAIL,0};

	/* 1) H2D mailbox control */
	if ((retval = pmi_dev_vrx_write16(
			p_vrx_mbox_addr, sizeof(struct pmi_dsl_fw_mbox_msg_ctrl_s),
			(IFX_uint16_t *)&h2d_mbx_fw_hdr DSL_PMI_DBG_VAR_SEP
			DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
		{return retval;}

	/* 2) interrupt flag - not necessary.
	      The current concept says that the FW will poll the MBox control */

	return retval;
}



/* Clear the D2H Msg available flag

   !!! APR for memory access must be already set !!!
*/
PMI_STATIC IFX_int_t pmi_d2h_fw_msg_status_clear(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t apr_idx,
	IFX_uint32_t *p_vrx_mbox_addr,
	struct pmi_dev_msg_hdr_s *p_msg_hdr)
{
	IFX_int_t retval = IFX_SUCCESS;
	union pmi_addr_u vrx_addr;
	struct pmi_dsl_fw_mbox_msg_ctrl_s h2d_mbx_fw_hdr = {0,0};
	struct pmi_dev_msg_hdr_s msg_hdr;

	/* 1) mark message as read (msg.hdr.cntrl[reserved] = 0xA */
	msg_hdr.msgid = p_msg_hdr->msgid;
	msg_hdr.cntrl = p_msg_hdr->cntrl;
	PMI_MSG_CNTRL_RESERV_SET(msg_hdr.cntrl, 0xA);

	vrx_addr.p_addr = p_vrx_mbox_addr;
	vrx_addr.l_addr += sizeof(struct pmi_dsl_fw_mbox_msg_ctrl_s);
	(void)pmi_dev_vrx_write16__apr_isset(p_device, apr_idx,
		vrx_addr.p_addr, 4, (IFX_uint16_t *)&msg_hdr DSL_PMI_DBG_VAR_SEP
		DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)));

	/* 2) clear D2H mailbox control */
	if ((retval = pmi_dev_vrx_write16__apr_isset(p_device, apr_idx,
			p_vrx_mbox_addr, sizeof(struct pmi_dsl_fw_mbox_msg_ctrl_s),
			(IFX_uint16_t *)&h2d_mbx_fw_hdr DSL_PMI_DBG_VAR_SEP
			DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
		{return retval;}

	return retval;
}


#define PMI_MDI_DBG_WAIT_MS		200
#define PMI_MDI_DBG_POLL_CYCLE_MS	10
#define PMI_MDI_DBG_RESET_DELAY_MS	10
#define PMI_MDI_DBG_ACTIVE_POLL_COUNT	1000

/* Poll for debug done and
   - return the read data (p_data ptr is given)
   - discard/skip the read register

*/
PMI_STATIC IFX_int_t pmi_dev_mdidbg_poll_data(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t *p_vrx_addr,
	IFX_int_t dbg_pss1,
	IFX_uint32_t *p_data)
{
	IFX_uint32_t stat_off, rd_cnt;
	IFX_int_t retval, waitcnt = PMI_MDI_DBG_WAIT_MS / PMI_MDI_DBG_POLL_CYCLE_MS;
	dsl_pmi_reg32_t tmp[2];

	if (dbg_pss1)
	{
		/* data_off = e_mdi_reg_me1_dbr_dat * sizeof(IFX_uint32_t); */
		stat_off = e_mdi_reg_me1_db_status;
	}
	else
	{
		/* data_off = e_mdi_reg_me0_dbr_dat * sizeof(IFX_uint32_t); */
		stat_off = e_mdi_reg_me0_db_status;
	}
	/* read opertion: p_data valid --> read the dbg status and the read data in one step */
	rd_cnt = (p_data == IFX_NULL) ?
		sizeof(dsl_pmi_reg32_t) : (2 * sizeof(dsl_pmi_reg32_t));

	while (waitcnt > 0)
	{
		IFX_int_t pollcnt = PMI_MDI_DBG_ACTIVE_POLL_COUNT;
		while (pollcnt > 0)
		{
			tmp[0] = 0; tmp[1] = 0;
			if ((retval = pmi_dev_vrx_read32(
					p_vrx_addr + stat_off, rd_cnt, (IFX_uint8_t *)tmp DSL_PMI_DBG_VAR_SEP
					DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
				{return PMI_ERR(RET_PMI_OP_ACC_ERR);}
			/* workaround: ignore the reset flag */
			tmp[0] &= ~PMI_MDI_REG_ME_DB_STATUS__RST_APPLY;
			if (tmp[0] & PMI_MDI_REG_ME_DB_STATUS_FAILED)
			{
				waitcnt = 0;
				break;
			}

			if (tmp[0] & PMI_MDI_REG_ME_DB_STATUS__READY)
			{
				waitcnt = 0;
				break;
			}
			pollcnt--;
		}
		if (waitcnt <= 0)
			{break;}
		waitcnt--;
		pmios_sleep_ms(PMI_MDI_DBG_POLL_CYCLE_MS);
	}

	if (tmp[0] & PMI_MDI_REG_ME_DB_STATUS_FAILED)
	{
		PMI_USR_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: mdi dbg - failed (dgb status = 0x%08X)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), tmp[0]));

		return PMI_ERR(RET_PMI_OP_DBG_ERR);
	}

	if (tmp[0] & PMI_MDI_REG_ME_DB_STATUS__READY)
	{
		if (p_data != IFX_NULL)
			{*p_data = tmp[1];}
		return IFX_SUCCESS;
	}

	PMI_USR_ERR(PMI_PCIE_ACC,
		("PMI[%02d]: mdi dbg - failed (timeout)." PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device)));

	return PMI_ERR(RET_PMI_OP_DBG_TIMEOUT);
}

PMI_STATIC IFX_int_t pmi_dev_mdidbg_master_get(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_int_t sel_pss)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR;
	IFX_uint32_t regval = PMI_HOST_REG_DBG_SEL_MEI;

	if ((retval = pmi_dev_reg_set(p_device,
		e_dsl_pmi_reg_type_hostctrl, e_host_reg_me_dbg_sel,
		apr_idx, regval)) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI_PCIE_ACC,
			("mdi dbg rd[%02d] - debug master get - PSS[%02d] failed." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), sel_pss));
	}

	return retval;
}

PMI_STATIC IFX_int_t pmi_dev_mdidbg_master_release(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_int_t sel_pss)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR;
	IFX_uint32_t regval = PMI_HOST_REG_DBG_SEL_JTAG;

	if ((retval = pmi_dev_reg_set(p_device,
		e_dsl_pmi_reg_type_hostctrl, e_host_reg_me_dbg_sel,
		apr_idx, regval)) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI_PCIE_ACC,
			("mdi dbg rd[%02d] - debug master release - PSS[%02d] failed." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), sel_pss));
	}

	return retval;
}

/* Dedicated function for MDI debug reset activation */
PMI_STATIC IFX_int_t pmi_dev_mdidbg_rst_activate(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr32,
	IFX_int_t sel_pss)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t apr_val, apr_idx = PMI_DRV_APR_IDX_CTRL_USR, b_acc_lock = 1;
	IFX_uint32_t reset_data, exec_trigger = 0x1;
	IFX_uint32_t add_off, cmd_off, data_off, exec_off, dbg_dest;
	IFX_uint32_t *p_vrx_addr = IFX_NULL;
	struct dsl_pmi_dev_context_s *p_apr_dev = IFX_NULL;

	reset_data = PMI_HOST_RESET_ME_RST_CTRL_CHIP | PMI_HOST_RESET_ME_RST_CTRL_AHOST_IF;
	dbg_dest = PMI_MDI_REG_ME_DB_CMD__WR_MEM;

	DRV_PMI_DEVICE_STATE_CHECK_EXIT_LE(p_device, e_dsl_pmi_device_cfg_state_dev_up);

	switch (sel_pss)
	{
	case 0:
		add_off = e_mdi_reg_me0_db_add;
		cmd_off = e_mdi_reg_me0_db_cmd;
		exec_off = E_MDI_REG_ME0_DB_EXEC;
		data_off = e_mdi_reg_me0_dbw_dat;
		if ((retval = pmi_dev_reg_vrx_addr_get(p_device,
				e_dsl_pmi_reg_type_mdi0, 0, &apr_idx,
				&apr_val, &p_vrx_addr)) != IFX_SUCCESS)
			{return retval;}
		break;
	case 1:
		add_off = e_mdi_reg_me1_db_add;
		cmd_off = e_mdi_reg_me1_db_cmd;
		exec_off = E_MDI_REG_ME1_DB_EXEC;
		data_off = e_mdi_reg_me1_dbw_dat;
		if ((retval = pmi_dev_reg_vrx_addr_get(p_device,
				e_dsl_pmi_reg_type_mdi1, 0, &apr_idx,
				&apr_val, &p_vrx_addr)) != IFX_SUCCESS)
			{return retval;}
		break;
	default:
		PMI_USR_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: mdidbg_rst_activate - failed, invalid sel_pss=%d." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), sel_pss));
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	if ((retval = pmi_dev_mdidbg_master_get(p_device, sel_pss) != IFX_SUCCESS))
		{return retval;}

	if (apr_idx)
	{
		if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
		{
			if (!(p_apr_dev = DRV_PMI_BND_RDEV_GET(p_device)))
			{
				PMI_USR_ERR(PMI,
					("PMI[%02d]: mdidbg_rst_activate - slave, missing master" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device)));
				return PMI_ERR(RET_PMI_INTERNAL);
			}
		}
		else
			{p_apr_dev = p_device;}

		if ((retval = pmi_dev_apr_reg_set(p_apr_dev,
				b_acc_lock, apr_idx, apr_val)) != IFX_SUCCESS)
		{
			(void)pmi_dev_mdidbg_master_release(p_device, sel_pss);
			return retval;
		}
	}

	/*  Modified single MDI debug access sequence:
	- set data register
	- set address register
	- set command register
	- trigger execution
	- delay between accesses
	- poll for done
	*/
	/* Write data */
	if ((retval = pmi_dev_vrx_write32(
		p_vrx_addr + data_off, sizeof(dsl_pmi_reg32_t),
		(IFX_uint8_t *)&reset_data
		DSL_PMI_DBG_VAR_SEP
		DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
	{
		goto DSL_PMI_DEV_MDIDBG_WR_EXIT;
	}
	/* Set destination address */
	if ((retval = pmi_dev_vrx_write32(
		p_vrx_addr + add_off, sizeof(dsl_pmi_reg32_t),
		(IFX_uint8_t *)&dev_addr32
		DSL_PMI_DBG_VAR_SEP
		DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
	{
		goto DSL_PMI_DEV_MDIDBG_WR_EXIT;
	}
	/* Setup command */
	if ((retval = pmi_dev_vrx_write32(
		p_vrx_addr + cmd_off, sizeof(dsl_pmi_reg32_t),
		(IFX_uint8_t *)&dbg_dest
		DSL_PMI_DBG_VAR_SEP
		DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
	{
		goto DSL_PMI_DEV_MDIDBG_WR_EXIT;
	}
	/* Trigger the command execution */
	if ((retval = pmi_dev_vrx_write32(
		p_vrx_addr + exec_off, sizeof(dsl_pmi_reg32_t),
		(IFX_uint8_t *)&exec_trigger
		DSL_PMI_DBG_VAR_SEP
		DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
	{
		goto DSL_PMI_DEV_MDIDBG_WR_EXIT;
	}
	/* Delay between accesses due to hardware limitations */
	pmios_sleep_ms(PMI_MDI_DBG_RESET_DELAY_MS);
	/* Poll for done */
	if ((retval = pmi_dev_mdidbg_poll_data(
		p_device, p_vrx_addr,
		sel_pss, IFX_NULL)) != IFX_SUCCESS)
	{
		goto DSL_PMI_DEV_MDIDBG_WR_EXIT;
	}

DSL_PMI_DEV_MDIDBG_WR_EXIT:
	if (apr_idx)
	{
		(void)pmi_dev_apr_reg_release(p_apr_dev, b_acc_lock, apr_idx);
	}
	(void)pmi_dev_mdidbg_master_release(p_device, sel_pss);

	return (retval == IFX_SUCCESS) ? 1 : retval;
}

/* Addtional actions for device reset
   1. ACA descriptor release procedure to be carried out first --> callback (before, tbd)
   2. Halt the processors by writing to ME_DSP_START_STOP register
      (I believe this is already being done today). There is a possibility that ARC
      will not halt if the crossbar is stuck)
   3. Assert reset for PSS by setting bit 3 of CHIP_RST_CTRL.
      (clock need not be stopped for PSS reset)
   4. Deassert reset for PSS and initiate self-clearing Orion crossbar reset by
      reseting bit 3 of CHIP_RST_CTRL and setting bit 24 of CHIP_RST_CTRL respectively.
      Steps 3 and 4 are required to bring the processors to known states and clearing
      bus stucks if any
   5. Continue with the procedure already done today i.e. stop the clocks and apply chip reset.
*/
PMI_STATIC IFX_int_t pmi_device_reset_act_pre(
	struct dsl_pmi_dev_context_s *p_device)
{
	IFX_int_t retval = IFX_SUCCESS, tmp;
	IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR;
	IFX_uint32_t reg_val;

	retval = dsl_pmi_device_stop(p_device, PMI_HOST_REG_START_STOP_STOP_ALL);

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		reg_val = PMI_HOST_RESET_CHIP_RST_CTRL_PSS
			| PMI_HOST_RESET_CHIP_RST_CTRL_ABAR_EN;
	}
	else
	{
		reg_val = PMI_HOST_RESET_CHIP_RST_CTRL_PSS;
	}
	tmp = pmi_dev_reg_set(p_device,
		e_dsl_pmi_reg_type_reset, e_reset_reg_chip_rst_ctrl,
		apr_idx, reg_val);
	retval = (retval == IFX_SUCCESS) ? tmp : retval;
	pmios_sleep_ms(10);


	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
		{reg_val = PMI_HOST_RESET_CHIP_RST_CTRL_ABAR_EN;}
	else
		{reg_val = 0;}
	tmp = pmi_dev_reg_set(p_device,
		e_dsl_pmi_reg_type_reset, e_reset_reg_chip_rst_ctrl,
		apr_idx, reg_val);
	retval = (retval == IFX_SUCCESS) ? tmp : retval;
	pmios_sleep_ms(10);

	return retval;
}

PMI_STATIC IFX_int_t pmi_device_reset_is_pending(
	struct dsl_pmi_dev_context_s *p_device)
{
	IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR;
	IFX_uint_t rst_reg[2] = {0xDEADBEAF, 0xDEADBEAF};

	(void)pmi_dev_reg_get(p_device,
		e_dsl_pmi_reg_type_reset, e_reset_reg_chip_rst_ctrl,
		apr_idx, &rst_reg[0]);
	(void)pmi_dev_reg_get(p_device,
		e_dsl_pmi_reg_type_reset, e_reset_reg_me_rst_ctrl,
		apr_idx, &rst_reg[1]);

	return (rst_reg[0] || rst_reg[1]) ? 1 : 0;
}

/*
   read the mailbox descriptor
*/
PMI_STATIC IFX_int_t pmi_device_mbox_descr_get(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	unsigned short entry_type)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR;
	struct pmi_dsl_fw_info_descr_s  entry_fw_info_descr;

	p_device->dev_if.fw_info.b_valid = 0;

	if ((retval = dsl_pmi_devmem24_read16(
		p_device, dev_addr24, apr_idx,
		(sizeof(struct pmi_dsl_fw_info_descr_s) / sizeof(IFX_uint16_t)),
		(IFX_uint16_t *)&entry_fw_info_descr)) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: MBox Descr get - read MBox descr entry failed" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
		return retval;
	}

	/* FW info block: take over the information */
	switch (entry_type)
	{
	case PMI_DSL_FW_INFO_HDR_TYPE__MBOX_V0:
		/* Mailbox / message info */
		p_device->dev_if.fw_info.d2h_mb_addr_pss =
			(((IFX_uint32_t)entry_fw_info_descr.d2h_mb_addr_high << 16)
				| (IFX_uint32_t)entry_fw_info_descr.d2h_mb_addr_low);
		p_device->dev_if.fw_info.d2h_mb_size =
			(((IFX_uint32_t)entry_fw_info_descr.d2h_mb_size_high << 16)
				| (IFX_uint32_t)entry_fw_info_descr.d2h_mb_size_low);
		p_device->dev_if.fw_info.d2h_mb_msg_size =
			p_device->dev_if.fw_info.d2h_mb_size - sizeof(struct pmi_dsl_fw_mbox_msg_ctrl_s);

		p_device->dev_if.fw_info.h2d_mb_addr_pss =
			(((IFX_uint32_t)entry_fw_info_descr.h2d_mb_addr_high << 16)
				| (IFX_uint32_t)entry_fw_info_descr.h2d_mb_addr_low);
		p_device->dev_if.fw_info.h2d_mb_size =
			(((IFX_uint32_t)entry_fw_info_descr.h2d_mb_size_high << 16)
				| (IFX_uint32_t)entry_fw_info_descr.h2d_mb_size_low);
		p_device->dev_if.fw_info.h2d_mb_msg_size =
			p_device->dev_if.fw_info.h2d_mb_size - sizeof(struct pmi_dsl_fw_mbox_msg_ctrl_s);
		break;
	case PMI_DSL_FW_INFO_HDR_TYPE__MBOX_V1:
		/* Page Request (Codeswap) info - keep the start address */
		p_device->dev_if.fw_info.d2h_page_req_cntrl_addr_pss =
			(((IFX_uint32_t)entry_fw_info_descr.d2h_mb_addr_high << 16)
				| (IFX_uint32_t)entry_fw_info_descr.d2h_mb_addr_low);
		/* Mailbox / message info */
		p_device->dev_if.fw_info.d2h_mb_addr_pss =
			(((IFX_uint32_t)entry_fw_info_descr.d2h_mb_addr_high << 16)
				| (IFX_uint32_t)entry_fw_info_descr.d2h_mb_addr_low)
			+ sizeof(struct pmi_dsl_fw_page_req_ctrl_s);
		p_device->dev_if.fw_info.d2h_mb_size =
			(((IFX_uint32_t)entry_fw_info_descr.d2h_mb_size_high << 16)
				| (IFX_uint32_t)entry_fw_info_descr.d2h_mb_size_low)
			- sizeof(struct pmi_dsl_fw_page_req_ctrl_s);
		p_device->dev_if.fw_info.d2h_mb_msg_size =
			p_device->dev_if.fw_info.d2h_mb_size - sizeof(struct pmi_dsl_fw_mbox_msg_ctrl_s);

		/* Page Request (Codeswap) info */
		p_device->dev_if.fw_info.h2d_page_req_cntrl_addr_pss =
			(((IFX_uint32_t)entry_fw_info_descr.h2d_mb_addr_high << 16)
				| (IFX_uint32_t)entry_fw_info_descr.h2d_mb_addr_low);
		/* Mailbox / message info */
		p_device->dev_if.fw_info.h2d_mb_addr_pss =
			(((IFX_uint32_t)entry_fw_info_descr.h2d_mb_addr_high << 16)
				| (IFX_uint32_t)entry_fw_info_descr.h2d_mb_addr_low)
			+ sizeof(struct pmi_dsl_fw_page_req_ctrl_s);
		p_device->dev_if.fw_info.h2d_mb_size =
			(((IFX_uint32_t)entry_fw_info_descr.h2d_mb_size_high << 16)
				| (IFX_uint32_t)entry_fw_info_descr.h2d_mb_size_low)
			- sizeof(struct pmi_dsl_fw_page_req_ctrl_s);
		p_device->dev_if.fw_info.h2d_mb_msg_size =
			p_device->dev_if.fw_info.h2d_mb_size - sizeof(struct pmi_dsl_fw_mbox_msg_ctrl_s);
		break;
	default:
		return PMI_ERR(RET_PMI_INTERNAL);
	}
	p_device->dev_if.fw_info.b_valid = 1;

	return IFX_SUCCESS;
}

#if (DSL_PMI_SUPPORT_DRR_ACCESS == 1)
/*
   read the DRR descriptor
*/
PMI_STATIC IFX_int_t pmi_device_drr_descr_get(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR;
	struct pmi_dsl_fw_info_drr_mb_descr_s  entry_fw_info_drr_mb_descr;

	p_device->dev_if.fw_info.b_drr_valid = 0;

	/* read DRR Mbox descriptor and take over the information */
	if ((retval = dsl_pmi_devmem24_read16(
		p_device, dev_addr24, apr_idx,
		(sizeof(struct pmi_dsl_fw_info_drr_mb_descr_s) / sizeof(IFX_uint16_t)),
		(IFX_uint16_t *)&entry_fw_info_drr_mb_descr)) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: DRR Descr get - read DRR descr entry failed" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
		return retval;
	}

	p_device->dev_if.fw_info.drr_ver_feat =
		(((IFX_uint32_t)entry_fw_info_drr_mb_descr.drr_mb_version << 16)
			| (IFX_uint32_t)entry_fw_info_drr_mb_descr.drr_mb_feature);
	p_device->dev_if.fw_info.drr_addr_pss =
		(((IFX_uint32_t)entry_fw_info_drr_mb_descr.drr_mb_base_high << 16)
			| (IFX_uint32_t)entry_fw_info_drr_mb_descr.drr_mb_base_low);
	p_device->dev_if.fw_info.b_drr_valid = 1;

	return IFX_SUCCESS;
}
#endif /* (DSL_PMI_SUPPORT_DRR_ACCESS == 1) */

/*
   Read single 32 bit value from the device.
*/
IFX_int_t dsl_pmi_dev_raw_read32(
	IFX_uint32_t *p_vrx_addr,
	IFX_uint32_t *p_val32 DSL_PMI_DBG_VAR_SEP
	DSL_PMI_DBG_VAR_DECL(IFX_ulong_t, virt_addr))
{
	return pmi_dev_vrx_read32(p_vrx_addr, sizeof(IFX_uint32_t), (IFX_uint8_t *)p_val32
		DSL_PMI_DBG_VAR_SEP DSL_PMI_DBG_VAR_USE(virt_addr));
}

/*
   Write single 32 bit value to the device.
*/
IFX_int_t dsl_pmi_dev_raw_write32(
	IFX_uint32_t *p_vrx_addr,
	IFX_uint32_t val32 DSL_PMI_DBG_VAR_SEP
	DSL_PMI_DBG_VAR_DECL(IFX_ulong_t, virt_addr))
{
	return pmi_dev_vrx_write32(p_vrx_addr, sizeof(IFX_uint32_t), (IFX_uint8_t *)&val32
		DSL_PMI_DBG_VAR_SEP DSL_PMI_DBG_VAR_USE(virt_addr));
}

/*
   Write to a Device Register.
*/
IFX_int_t dsl_pmi_dev_reg_set(
	struct dsl_pmi_dev_context_s *p_device,
	enum dsl_pmi_device_reg_type_e e_reg_type,
	IFX_uint_t reg_idx,
	IFX_uint_t apr_idx,
	IFX_uint32_t regval)
{
	return pmi_dev_reg_set(p_device,
		e_reg_type, reg_idx, apr_idx, regval);
}

/*
   Read a Device Register
*/
IFX_int_t dsl_pmi_dev_reg_get(
	struct dsl_pmi_dev_context_s *p_device,
	enum dsl_pmi_device_reg_type_e e_reg_type,
	IFX_uint_t reg_idx,
	IFX_uint_t apr_idx,
	IFX_uint32_t *p_regval)
{
	return pmi_dev_reg_get(p_device,
		e_reg_type, reg_idx, apr_idx, p_regval);
}

IFX_int_t dsl_pmi_devmem24_write16(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	IFX_uint_t apr_idx,
	IFX_uint_t count_16,
	IFX_uint16_t *p_data)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t b_acc_lock = 1;
	IFX_uint32_t apr_val;
	IFX_uint32_t *p_vrx_addr = IFX_NULL;
	struct dsl_pmi_dev_context_s *p_apr_dev = IFX_NULL;

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[%02d]: dsl_pmi_devmem24_write16 - dev_addr24=0x%08X, count_16=0x%X (APR=%d)" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), dev_addr24, count_16, apr_idx));

	if ((retval = pmi_dev_addr_24_to_vrx(p_device,
			dev_addr24, &apr_idx, &apr_val, &p_vrx_addr)) != IFX_SUCCESS)
		{return retval;}
	if (apr_idx)
	{
		if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
		{
			if (!(p_apr_dev = DRV_PMI_BND_RDEV_GET(p_device)))
			{
				PMI_INT_ERR(PMI,
					("PMI[%02d]: dsl_pmi_devmem24_write16 - slave, missing master" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device)));
				return PMI_ERR(RET_PMI_INTERNAL);
			}
		}
		else
		{
			p_apr_dev = p_device;
		}

		if ((retval = pmi_dev_apr_reg_set(p_apr_dev,
				b_acc_lock, apr_idx, apr_val)) != IFX_SUCCESS)
			{return retval;}
	}

	retval = pmi_dev_vrx_write16(
		p_vrx_addr, (count_16 * sizeof(IFX_uint16_t)), p_data DSL_PMI_DBG_VAR_SEP
		DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)));

	if (apr_idx)
		{(void)pmi_dev_apr_reg_release(p_apr_dev, b_acc_lock, apr_idx);}

	return retval;
}

IFX_int_t dsl_pmi_devmem24_read16(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	IFX_uint_t apr_idx,
	IFX_uint_t count_16,
	IFX_uint16_t *p_data)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t b_acc_lock = 1;
	IFX_uint32_t apr_val;
	IFX_uint32_t *p_vrx_addr = IFX_NULL;
	struct dsl_pmi_dev_context_s *p_apr_dev = IFX_NULL;

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[%02d]: dsl_pmi_devmem24_read16 - dev_addr24=0x%08X, count_16=0x%X (APR=%d)" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), dev_addr24, count_16, apr_idx));

	if ((retval = pmi_dev_addr_24_to_vrx(p_device,
			dev_addr24, &apr_idx, &apr_val, &p_vrx_addr)) != IFX_SUCCESS)
		{return retval;}
	if (apr_idx)
	{
		if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
		{
			if (!(p_apr_dev = DRV_PMI_BND_RDEV_GET(p_device)))
			{
				PMI_INT_ERR(PMI,
					("PMI[%02d]: dsl_pmi_devmem24_read16 - slave, missing master" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device)));
				return PMI_ERR(RET_PMI_INTERNAL);
			}
		}
		else
		{
			p_apr_dev = p_device;
		}

		if ((retval = pmi_dev_apr_reg_set(p_apr_dev,
				b_acc_lock, apr_idx, apr_val)) != IFX_SUCCESS)
			{return retval;}
	}

	retval = pmi_dev_vrx_read16(
		p_vrx_addr, (count_16 * sizeof(IFX_uint16_t)), p_data DSL_PMI_DBG_VAR_SEP
		DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)));

	if (apr_idx)
		{(void)pmi_dev_apr_reg_release(p_apr_dev, b_acc_lock, apr_idx);}

	return retval;
}

IFX_int_t dsl_pmi_devmem24_write32(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	IFX_uint_t apr_idx,
	IFX_uint_t count_32,
	IFX_uint32_t *p_data)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t b_acc_lock = 1;
	IFX_uint32_t apr_val;
	IFX_uint32_t *p_vrx_addr = IFX_NULL;
	struct dsl_pmi_dev_context_s *p_apr_dev = IFX_NULL;

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[%02d]: devmem24_write32 - dev_addr24=0x%08X, count_32=0x%X (APR=%d)" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), dev_addr24, count_32, apr_idx));

	if ((retval = pmi_dev_addr_24_to_vrx(p_device,
			dev_addr24, &apr_idx, &apr_val, &p_vrx_addr)) != IFX_SUCCESS)
		{return retval;}
	if (apr_idx)
	{
		if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
		{
			if (!(p_apr_dev = DRV_PMI_BND_RDEV_GET(p_device)))
			{
				PMI_INT_ERR(PMI,
					("PMI[%02d]: devmem24_write32 - slave, missing master" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device)));
				return PMI_ERR(RET_PMI_INTERNAL);
			}
		}
		else
		{
			p_apr_dev = p_device;
		}

		if ((retval = pmi_dev_apr_reg_set(p_apr_dev,
				b_acc_lock, apr_idx, apr_val)) != IFX_SUCCESS)
			{return retval;}
	}

	retval = pmi_dev_vrx_write32(
		p_vrx_addr, (count_32 * sizeof(IFX_uint32_t)), (IFX_uint8_t *)p_data
		DSL_PMI_DBG_VAR_SEP DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)));

	if (apr_idx)
		{(void)pmi_dev_apr_reg_release(p_apr_dev, b_acc_lock, apr_idx);}

	return retval;
}

IFX_int_t dsl_pmi_devmem24_read32(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	IFX_uint_t apr_idx,
	IFX_uint_t count_32,
	IFX_uint32_t *p_data)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t b_acc_lock = 1;
	IFX_uint32_t apr_val;
	IFX_uint32_t *p_vrx_addr = IFX_NULL;
	struct dsl_pmi_dev_context_s *p_apr_dev = IFX_NULL;

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[%02d]: devmem24_read32 - dev_addr24=0x%08X, count_32=0x%X (APR=%d)" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), dev_addr24, count_32, apr_idx));

	if ((retval = pmi_dev_addr_24_to_vrx(p_device,
			dev_addr24, &apr_idx, &apr_val, &p_vrx_addr)) != IFX_SUCCESS)
		{return retval;}
	if (apr_idx)
	{
		if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
		{
			if (!(p_apr_dev = DRV_PMI_BND_RDEV_GET(p_device)))
			{
				PMI_INT_ERR(PMI,
					("PMI[%02d]: devmem24_read32 - slave, missing master" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device)));
				return PMI_ERR(RET_PMI_INTERNAL);
			}
		}
		else
		{
			p_apr_dev = p_device;
		}

		if ((retval = pmi_dev_apr_reg_set(p_apr_dev,
				b_acc_lock, apr_idx, apr_val)) != IFX_SUCCESS)
			{return retval;}
	}

	retval = pmi_dev_vrx_read32(
		p_vrx_addr, (count_32 * sizeof(IFX_uint32_t)), (IFX_uint8_t *)p_data
		DSL_PMI_DBG_VAR_SEP DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)));

	if (apr_idx)
		{(void)pmi_dev_apr_reg_release(p_apr_dev, b_acc_lock, apr_idx);}

	return retval;
}

IFX_int_t dsl_pmi_devmem24_write32_io(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	IFX_uint_t apr_idx,
	IFX_uint_t count_32,
	IFX_uint32_t *p_data)
{
#if (DSL_PMI_SUPPORT_WR_RD_IO == 1)
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint32_t apr_val;
	IFX_uint32_t *p_vrx_addr = IFX_NULL;

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[%02d]: devmem24_write32_io - dev_addr24=0x%08X, count_32=0x%X (APR=%d)" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), dev_addr24, count_32, apr_idx));

	apr_val = PMI_DEVICE_ADDR24_APR_GET(dev_addr24);
	/* if addresses are < 0x00300000, don't use APR at all */
	if (apr_val < 3)
	{
		apr_idx = 0;
		p_vrx_addr = pmi_vrx_addr_calc(
			DRV_PMI_DEV_VIRT_ADDR_U(p_device), dev_addr24);
	}
	else
	{
		p_vrx_addr = pmi_vrx_apr_addr_calc(
			DRV_PMI_DEV_VIRT_ADDR_U(p_device), apr_idx, dev_addr24);
	}


/* Rework:
   - support APR ´lock / unlock
   - support bonding
*/
#error "ToDo: dsl_pmi_devmem24_write32_io - rework APR setup"

	/* setup APR
	   Clarify: check if protection is required */
	if ((retval = pmi_dev_apr_reg_set_io32(
			&p_device->dev_if, apr_idx, apr_val)) != IFX_SUCCESS)
		{return retval;}

	retval = pmi_dev_pcie_write_io32(
		p_vrx_addr, (count_32 * sizeof(IFX_uint32_t)), (IFX_uint8_t *)p_data
		DSL_PMI_DBG_VAR_SEP DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)));

	/* release APR
	   Clarify: check if protection is required */

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
#endif
}

IFX_int_t dsl_pmi_devmem24_read32_io(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	IFX_uint_t apr_idx,
	IFX_uint_t count_32,
	IFX_uint32_t *p_data)
{
#if (DSL_PMI_SUPPORT_WR_RD_IO == 1)
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint32_t apr_val;
	IFX_uint32_t *p_vrx_addr = IFX_NULL;

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[%02d]: devmem24_read32 - dev_addr24=0x%08X, count_32=0x%X (APR=%d)" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), dev_addr24, count_32, apr_idx));

	apr_val = PMI_DEVICE_ADDR24_APR_GET(dev_addr24);
	/* if addresses are < 0x00300000, don't use APR at all */
	if (apr_val < 3)
	{
		apr_idx = 0;
		p_vrx_addr = pmi_vrx_addr_calc(
			DRV_PMI_DEV_VIRT_ADDR_U(p_device), dev_addr24);
	}
	else
	{
		p_vrx_addr = pmi_vrx_apr_addr_calc(
			DRV_PMI_DEV_VIRT_ADDR_U(p_device), apr_idx, dev_addr24);
	}

/* Rework:
   - support APR ´lock / unlock
   - support bonding
*/
#error "ToDo: dsl_pmi_devmem24_read32_io - rework APR setup"

	/* setup APR
	   Clarify: check if protection is required */
	if ((retval = pmi_dev_apr_reg_set_io32(
			&p_device->dev_if, apr_idx, apr_val)) != IFX_SUCCESS)
		{return retval;}

	retval = pmi_dev_pcie_read_io32(
		p_vrx_addr, (count_32 * sizeof(IFX_uint32_t)), (IFX_uint8_t *)p_data
		DSL_PMI_DBG_VAR_SEP DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)));

	/* release APR
	   Clarify: check if protection is required */

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
#endif
}


IFX_void_t dsl_pmi_dev_d2h_int_get(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t apr_idx,
	IFX_uint32_t *p_d2h_int_status)
{
	dsl_pmi_reg32_t d2h_int_status = 0;

	if (dsl_pmi_dev_reg_get(p_device,
			e_dsl_pmi_reg_type_hostctrl, e_host_reg_msi_int_status,
			apr_idx, &d2h_int_status) != IFX_SUCCESS)
		{return;}

	if (p_d2h_int_status)
		*p_d2h_int_status = (d2h_int_status & PMI_HOST_REG_MSI_INT_STATUS_PMI);

	return;
}

IFX_void_t dsl_pmi_dev_d2h_int_clear(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t apr_idx,
	IFX_uint32_t int_status)
{
	if (pmi_dev_reg_set(p_device,
			e_dsl_pmi_reg_type_hostctrl, e_host_reg_me_intc, apr_idx,
			(int_status & PMI_HOST_REG_MSI_INT_STATUS_PMI)) != IFX_SUCCESS)
		{return;}

	return;
}

/*
   Read the run-state from the ME_DB_STATUS register

   !!! Important !!!
   To access the MEx_DB_STATUS register the Debug Select (JTAG Master) must be set.
*/
IFX_int_t dsl_pmi_device_run_state_get(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t *p_runstate)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t runstate = 0, apr_idx = PMI_DRV_APR_IDX_CTRL_USR;
	IFX_uint32_t regval = 0;

	if ((retval = pmi_dev_mdidbg_master_get(p_device, 0) != IFX_SUCCESS))
		{return retval;}

	if ((retval = pmi_dev_reg_get(p_device,
			e_dsl_pmi_reg_type_mdi0, e_mdi_reg_me0_db_status,
			apr_idx, &regval)) != IFX_SUCCESS)
		{goto PMI_DEVICE_RUN_STATE_GET_EXIT;}
	if (regval & PMI_MDI_REG_ME_DB_STATUS__RUN)
		{runstate |= DSL_PMI_PSS_STATE_PSS0;}	/* PSS0 running */

	if ((retval = pmi_dev_reg_get(p_device,
			e_dsl_pmi_reg_type_mdi1, e_mdi_reg_me1_db_status,
			apr_idx, &regval)) != IFX_SUCCESS)
		{goto PMI_DEVICE_RUN_STATE_GET_EXIT;}
	if (regval & PMI_MDI_REG_ME_DB_STATUS__RUN)
		{runstate |= DSL_PMI_PSS_STATE_PSS1;}	/* PSS1 running */

PMI_DEVICE_RUN_STATE_GET_EXIT:
	(void)pmi_dev_mdidbg_master_release(p_device, 0);
	*p_runstate = (retval == IFX_SUCCESS) ? runstate : 0;

	return retval;
}

IFX_int_t dsl_pmi_device_detect(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_dev_interface_s *p_dev_if)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t wait_cnt = 2, apr_idx = PMI_DRV_APR_IDX_CTRL_USR;
	IFX_uint_t sleep_cycle_time_ms = 10;
	IFX_uint_t regval = 0;

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		struct dsl_pmi_dev_context_s *p_dev_master;

		if ((p_dev_master= DRV_PMI_BND_RDEV_GET(p_device)) == IFX_NULL)
			{return PMI_ERR(RET_PMI_CFG_INVALID);}

		/* check ICB link is up */
		if (drv_pmi_icb_link_status_get(p_dev_master, &regval) != 1)
		{
#		if 1
			PMI_USR_ERR(PMI_PCIE_ACC,
				("pmi_device_detect[%02d] - ICB link down (status=0x%04X)." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), regval));

			return PMI_ERR(RET_PMI_CFG_ICB_DOWN);
#		else
			/* Clarify: ICB link recover ? */

			/* disable bonding and address phase on master */
			if ((retval = drv_pmi_icb_address_cfg(p_dev_master,
					0,
					PMI_HOST_REG_IAC_BAP | PMI_HOST_REG_IAC_BE)) != IFX_SUCCESS)
				{return retval;}
			/* enable link on master */
			if ((retval = drv_pmi_icb_link_control(p_device,
					DRV_PMI_ICB_LINK_ENABLE_CLK_DELAY_SET |
					DRV_PMI_ICB_LINK_ENABLE_CLK_ENABLE)) != IFX_SUCCESS)
				{return retval;}
			/* enable bonding on master */
			if ((retval = drv_pmi_icb_address_cfg(p_dev_master,
					PMI_HOST_REG_IAC_BE, PMI_HOST_REG_IAC_BE)) != IFX_SUCCESS)
				{return retval;}

			if ((retval = drv_pmi_icb_link_status_get(p_device, IFX_NULL)) != 1)
				{return retval ? retval : PMI_ERR(RET_PMI_CFG_ICB_DOWN);}
#		endif
		}
	}

	regval = 0;
	while (wait_cnt > 0)
	{
		if ((retval = pmi_dev_reg_get(p_device,
				e_dsl_pmi_reg_type_padctrl, e_padctrl_reg_chipcfg,
				apr_idx, &regval)) != IFX_SUCCESS)
			{return retval;}

		if (PMI_CHIPCFG_EFD_ISCOMP(regval))
			{break;}
		wait_cnt--;
		pmios_sleep_ms(sleep_cycle_time_ms);
	}
	if (!PMI_CHIPCFG_EFD_ISCOMP(regval))
	{
		if (pmi_device_reset_is_pending(p_device) == 0)
		{
			PMI_USR_ERR(PMI_PCIE_ACC,
				("pmi_device_detect[%02d] - device not ready (missing E-Fuse DL, chipcfg=0x%08X)." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), regval));
		}
		else
		{
			PMI_USR_DBG(PMI_PCIE_ACC, PMI_PRN_NORMAL,
				("pmi_device_detect[%02d] - device reset pending." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
		}
		return PMI_ERR(RET_PMI_NODEV);
	}

	if ((retval = pmi_dev_reg_get(p_device,
			e_dsl_pmi_reg_type_efuse, e_efuse_reg_chipid,
			apr_idx, &regval)) != IFX_SUCCESS)
		{return retval;}

	switch (PMI_EFUSE_CHIPID_PNUM_GET(regval))
	{
	case PMI_EFUSE_REG_CHIPID__PNUM_VRX618:
	case PMI_EFUSE_REG_CHIPID__PNUM_VRX619:
		break;
	case PMI_EFUSE_REG_CHIPID__PNUM_VNX101:
		PMI_USR_ERR(PMI_PCIE_ACC,
			("pmi_device_detect[%02d] - VNX101 device (0x%X) not supported (reg_chipid=0x%08X)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), PMI_EFUSE_CHIPID_PNUM_GET(regval), regval));
		retval = PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
		break;
	default:
		PMI_USR_ERR(PMI_PCIE_ACC,
			("pmi_device_detect[%02d] - device type (0x%X) invalid (reg_chipid=0x%08X)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), PMI_EFUSE_CHIPID_PNUM_GET(regval), regval));
		retval = PMI_ERR(RET_PMI_DEV_UNKNOWN);
		break;
	}

	if (retval != IFX_SUCCESS)
	{
		if (DSL_PMI_G_CFG_FORCED_DEV_TYPE != 0)
		{
			PMI_USR_ERR(PMI_PCIE_ACC,
				("pmi_device_detect[%02d] - overwrite reg_chipid=0x%08X --> 0x%08X." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), regval, DSL_PMI_G_CFG_FORCED_DEV_TYPE));
			regval = DSL_PMI_G_CFG_FORCED_DEV_TYPE;
		}
		else
		{
			regval = 0xFFFFFFFF;
		}
		switch (PMI_EFUSE_CHIPID_PNUM_GET(regval))
		{
		case PMI_EFUSE_REG_CHIPID__PNUM_VRX618:
		case PMI_EFUSE_REG_CHIPID__PNUM_VRX619:
			break;
		case PMI_EFUSE_REG_CHIPID__PNUM_VNX101:
		default:
			return retval;
		}
	}

	p_dev_if->chip_id_reg = regval;
	p_dev_if->chip_type = PMI_EFUSE_CHIPID_PNUM_GET(regval);
	p_dev_if->chip_version = PMI_EFUSE_CHIPID_VERSION_GET(regval);

	DRV_PMI_DEV_IF_STATE_SET(&p_device->dev_if, e_dsl_pmi_if_up);

	return IFX_SUCCESS;
}

static IFX_int_t pmi_dev_osccfg_reg_set(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t apr_idx,
	IFX_int_t b_clk_up)
{
	IFX_int_t retval;
	IFX_uint32_t regval = (b_clk_up == 1) ?
		DSL_PMI_G_CFG_OSCCFG : DSL_OMI_OSCCFG_DEF;
	IFX_uint32_t dev_addr24 = VRX618_CLK_REG_DEV_ADDR24 +
		(e_clk_reg_osccfg * sizeof(IFX_uint32_t));

	retval = dsl_pmi_devmem24_write32(p_device,
		dev_addr24, apr_idx, 1, &regval);

	return retval;
}

/*
   - disable / power down clocks
   - set reset pin
*/
IFX_int_t dsl_pmi_device_clock_cfg_set(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t apr_idx,
	IFX_int_t b_clk_up)
{
#if 1
	/* Workaround - clean-up callback functions */
	return pmi_dev_osccfg_reg_set(p_device, apr_idx, b_clk_up);
#else
	struct dsl_drv_pmi_pcie_if_data_s *p_pci_if_data = IFX_NULL;
	struct dsl_drv_pmi_if_data_s *p_if_data = IFX_NULL;

	if (DRV_PMI_DEVIF_NUM_GET(p_device) < DSL_PMI_MAX_SUPPORTED_PCI_IF)
	{
		p_pci_if_data = xxx__DSL_PMI_PCIE_GLB_IF_DATA_GET(DRV_PMI_DEVIF_NUM_GET(p_device));
	}

	if (p_pci_if_data)
	{
#		if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)
		if (p_pci_if_data->pcie_cb_fct_v1.f_cb_pcie_pmi_operation)
		{
#			if defined(DSL_GFAST_PMI_OP_OSCCFG_RD_MOD_WR)
			IFX_int_t dp_ret = 0;
			struct dsl_gfast_pmi_op_dev_reg_s dev_reg;

			pmios_memset(&dev_reg, 0x0, sizeof(struct dsl_gfast_pmi_op_dev_reg_s));
			dev_reg.op_id = DSL_GFAST_PMI_OP_ID_CALC(
				DSL_GFAST_PMI_OP_OSCCFG_RD_MOD_WR,
				sizeof(struct dsl_gfast_pmi_op_dev_reg_s));
			dev_reg.apr_idx = apr_idx;
			dev_reg.regval = (b_clk_up == 1) ? DSL_PMI_G_CFG_OSCCFG : DSL_OMI_OSCCFG_DEF;
			dev_reg.wr_mask = 0xFFFFFFFF;
			dp_ret = p_pci_if_data->pcie_cb_fct_v1.f_cb_pcie_pmi_operation(
				DRV_PMI_DEVIF_NUM_GET(p_device), 0 /* todo - fix for bonding */,
				PCIE_EP_CB_LOCK_CNTRL_SINGLE, &dev_reg);
			return drv_pmi_cb_acc_ret_code_map(dp_ret, PMI_ERR(RET_PMI_CB_ACC_OP_PMI_ERR));
#			else
			return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#			endif
		}
#		else
		return PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
#		endif
	}

	return IFX_SUCCESS;
#endif	/* #if 1 */
}

/*
   read the FW info block(s)
*/
IFX_int_t dsl_pmi_device_fw_info_read(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_int32_t pss_addr_fw_info_block)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR, bytes_shift, bytes_read;
	IFX_uint32_t dev_addr24 = drv_pmi_addr_pss_to_dev24(pss_addr_fw_info_block);
	struct pmi_dsl_fw_info_hdr_s entry_hdr;

	bytes_shift = 0;
	bytes_read = 0;

	/* parse all FW info headers until End entry or max len reached */
	do
	{
		dev_addr24 += bytes_shift;
		if ((retval = dsl_pmi_devmem24_read16(
			p_device, dev_addr24, apr_idx,
			(sizeof(struct pmi_dsl_fw_info_hdr_s) / sizeof(IFX_uint16_t)),
			(IFX_uint16_t *)&entry_hdr)) != IFX_SUCCESS)
		{
			PMI_USR_ERR(PMI_PCIE_ACC,
				("PMI[%02d]: FW Info read - read entry hdr failed" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device)));
			return retval;
		}

		switch (entry_hdr.entry_type)
		{
		case PMI_DSL_FW_INFO_HDR_TYPE__MBOX_V0:
		case PMI_DSL_FW_INFO_HDR_TYPE__MBOX_V1:
		{
			if ((retval = pmi_device_mbox_descr_get(p_device,
					dev_addr24 + sizeof(struct pmi_dsl_fw_info_hdr_s),
					entry_hdr.entry_type)) != IFX_SUCCESS)
				{return retval;}
			break;
		}
		case PMI_DSL_FW_INFO_HDR_TYPE__DRR_MBOX:
#		if (DSL_PMI_SUPPORT_DRR_ACCESS == 1)
		{
			if ((retval = pmi_device_drr_descr_get(p_device,
					dev_addr24 + sizeof(struct pmi_dsl_fw_info_hdr_s))) != IFX_SUCCESS)
				{return retval;}
			break;
		}
#		endif
		case PMI_DSL_FW_INFO_HDR_TYPE__END:
		default:
			break;
		}

		bytes_shift = sizeof(struct pmi_dsl_fw_info_hdr_s) + entry_hdr.entry_len;
		bytes_read += bytes_shift;

	} while (entry_hdr.entry_type != PMI_DSL_FW_INFO_HDR_TYPE__END &&
		bytes_read < PMI_DSL_FW_INFO_HDR__MAX_LEN_BYTE);

	return IFX_SUCCESS;
}

/*
   set mailbox descriptor address
*/
IFX_int_t dsl_pmi_device_mbox_addr_set(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t apr_idx)
{
	IFX_int_t retval;
	IFX_uint_t b_acc_lock = 1;
	IFX_uint32_t dev_addr24, start_addr_pss, apr_val;
	union pmi_addr_u vrx_addr;
	IFX_uint_t *p_vrx_addr = IFX_NULL;
	struct dsl_pmi_dev_context_s *p_apr_dev = IFX_NULL;
	struct pmi_dsl_fw_info_s *p_fw_info = &p_device->dev_if.fw_info;
	struct pmi_dev_if_pcie_s *p_dev_if_pcie = &p_device->dev_if.dev_if_pcie;

	if (!p_fw_info->b_valid)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: mbox_addr_set - FW info invalid" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_INTERNAL);
	}

	if (!PMI_DRV_APR_REG_IDX_VALID(apr_idx))
	{
		/* the mailbox location is always >= 0x00300000 --> requires APR */
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: mbox_addr_set - apr_idx=%d invalid" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), apr_idx));
		return PMI_ERR(RET_PMI_INTERNAL);
	}

	if (DRV_PMI_PCIE_APR_ACC_STATUS_ISVALID(
			p_device->dev_if.p_if_data,
			DRV_PMI_PCIE_APR_IDX_REG2ACC_MAP(apr_idx)))
	{
		return IFX_SUCCESS;
	}

	if (p_fw_info->h2d_page_req_cntrl_addr_pss)
	{
		start_addr_pss =
			(p_fw_info->h2d_page_req_cntrl_addr_pss < p_fw_info->d2h_page_req_cntrl_addr_pss) ?
				p_fw_info->h2d_page_req_cntrl_addr_pss : p_fw_info->d2h_page_req_cntrl_addr_pss;
	}
	else
	{
		start_addr_pss =
			(p_fw_info->h2d_mb_addr_pss < p_fw_info->d2h_mb_addr_pss) ?
				p_fw_info->h2d_mb_addr_pss : p_fw_info->d2h_mb_addr_pss;
	}

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		if (!(p_apr_dev = DRV_PMI_BND_RDEV_GET(p_device)))
		{
			PMI_USR_ERR(PMI,
				("PMI[%02d]: mbox_addr_set - slave, missing master" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
			return PMI_ERR(RET_PMI_INTERNAL);
		}
	}
	else
	{
		p_apr_dev = p_device;
	}

	/* Use the first mailbox address to setup the give APR register and keep it.
	   It will be used for:
	   - message handling
	   - external access for data exchange (example: DRR feature)
	*/
	dev_addr24 = drv_pmi_addr_pss_to_dev24(start_addr_pss);
	if ((retval = pmi_dev_addr_24_to_vrx(p_device,
			dev_addr24, &apr_idx, &apr_val, &p_vrx_addr)) != IFX_SUCCESS)
		{return retval;}
	if ((retval = pmi_dev_apr_reg_set(p_apr_dev,
			b_acc_lock, apr_idx, apr_val)) != IFX_SUCCESS)
		{return retval;}

	vrx_addr.p_addr = p_vrx_addr;
	vrx_addr.l_addr -= DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device);
	p_dev_if_pcie->mbox_apr_idx = apr_idx;
	p_dev_if_pcie->mbox_apr_val = apr_val;
	p_dev_if_pcie->fw_mbox__dev_apr_addr24 = vrx_addr.low32;

	/* H2D MB addr */
	dev_addr24 = drv_pmi_addr_pss_to_dev24(p_fw_info->h2d_mb_addr_pss);
	(void)pmi_dev_addr_24_to_vrx(p_device,
			dev_addr24, &apr_idx, &apr_val, &p_vrx_addr);
	vrx_addr.p_addr = p_vrx_addr;
	vrx_addr.l_addr -= DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device);
	p_dev_if_pcie->fw_mbox_h2d__dev_apr_addr24 = vrx_addr.low32;

	/* D2H MB addr */
	dev_addr24 = drv_pmi_addr_pss_to_dev24(p_fw_info->d2h_mb_addr_pss);
	(void)pmi_dev_addr_24_to_vrx(p_device,
			dev_addr24, &apr_idx, &apr_val, &p_vrx_addr);
	vrx_addr.p_addr = p_vrx_addr;
	vrx_addr.l_addr -= DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device);
	p_dev_if_pcie->fw_mbox_d2h__dev_apr_addr24 = vrx_addr.low32;

	if (p_fw_info->h2d_page_req_cntrl_addr_pss)
	{
		dev_addr24 = drv_pmi_addr_pss_to_dev24(p_fw_info->h2d_page_req_cntrl_addr_pss);
		(void)pmi_dev_addr_24_to_vrx(p_device,
				dev_addr24, &apr_idx, &apr_val, &p_vrx_addr);
		vrx_addr.p_addr = p_vrx_addr;
		vrx_addr.l_addr -= DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device);
		p_dev_if_pcie->fw_page_req_cntrl_h2d__dev_apr_addr24 = vrx_addr.low32;
	}
	else
	{
		p_dev_if_pcie->fw_page_req_cntrl_h2d__dev_apr_addr24 = 0;
	}

	return IFX_SUCCESS;
}

/*
   release mailbox descriptor address
*/
IFX_int_t dsl_pmi_device_mbox_addr_release(
	struct dsl_pmi_dev_context_s *p_device)
{
	IFX_uint_t apr_idx;
	IFX_uint_t b_acc_lock = 1;
	struct dsl_pmi_dev_context_s *p_apr_dev = IFX_NULL;
	struct pmi_dsl_fw_info_s *p_fw_info = &p_device->dev_if.fw_info;
	struct pmi_dev_if_pcie_s *p_dev_if_pcie = &p_device->dev_if.dev_if_pcie;

	apr_idx = p_dev_if_pcie->mbox_apr_idx;

	p_fw_info->b_valid = 0;
	p_dev_if_pcie->mbox_apr_idx = 0;
	p_dev_if_pcie->mbox_apr_val = 0;

	if (apr_idx)
	{
		if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
		{
			if (!(p_apr_dev = DRV_PMI_BND_RDEV_GET(p_device)))
			{
				PMI_USR_ERR(PMI,
					("PMI[%02d]: mbox_addr_release - slave, missing master" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device)));
				return PMI_ERR(RET_PMI_INTERNAL);
			}
		}
		else
		{
			p_apr_dev = p_device;
		}

		(void)pmi_dev_apr_reg_release(p_apr_dev, b_acc_lock, apr_idx);
	}

	p_dev_if_pcie->fw_mbox__dev_apr_addr24 = 0;
	p_dev_if_pcie->fw_page_req_cntrl_h2d__dev_apr_addr24 = 0;
	p_dev_if_pcie->fw_mbox_h2d__dev_apr_addr24 = 0;
	p_dev_if_pcie->fw_mbox_d2h__dev_apr_addr24 = 0;


	return IFX_SUCCESS;
}

/*
   Get the pcie address of DRR
*/
/* #error "todo_64 dsl_pmi_device_drr_addr_get - check uint32 return argument --> ptr" */
IFX_int_t dsl_pmi_device_drr_addr_get(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t *fw_drr_dev_apr_addr24)
{
#if (DSL_PMI_SUPPORT_DRR_ACCESS == 1)
	IFX_int_t retval;
	IFX_uint32_t dev_addr24, apr_val;
	union pmi_addr_u vrx_addr;
	IFX_uint32_t *p_vrx_addr;
	struct pmi_dsl_fw_info_s *p_fw_info = &p_device->dev_if.fw_info;
	struct pmi_dev_if_pcie_s *p_dev_if_pcie = &p_device->dev_if.dev_if_pcie;

	IFX_int_t apr_idx = DRV_PMI_BND_TYPE_ISSLAVE(p_device) ?
		PMI_DRV_APR_IDX_MBOX_SLAVE : PMI_DRV_APR_IDX_MBOX_MASTER;

	if (!p_fw_info->b_drr_valid)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: drr_addr_get - FW info invalid" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_INTERNAL);
	}

	/* the DRR location is specified to be next to the mailbox location -->
		using the same APR (set during fw download) */
	if (DRV_PMI_PCIE_APR_ACC_STATUS_ISVALID(
		p_device->dev_if.p_pcie_if_data,
		DRV_PMI_PCIE_APR_IDX_REG2ACC_MAP(apr_idx)))
	{
		dev_addr24 = drv_pmi_addr_pss_to_dev24(p_fw_info->drr_addr_pss);
		if ((retval = pmi_dev_addr_24_to_vrx(p_device,
			dev_addr24, &apr_idx, &apr_val, &p_vrx_addr)) != IFX_SUCCESS)
		{
			return retval;
		}
		vrx_addr.p_addr = p_vrx_addr;
		/* check if DRR address is in the mailbox address area as specified
			to make sure that the same APR idx can be used */
		if (apr_val != p_dev_if_pcie->mbox_apr_val)
		{
			PMI_INT_ERR(PMI_PCIE_ACC,
				("PMI[%02d]: drr_addr_get - apr_val=%d invalid" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device), apr_val));
			return PMI_ERR(RET_PMI_INTERNAL);
		}

		*fw_drr_dev_apr_addr24 = vrx_addr.low32;
	}

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif /* (DSL_PMI_SUPPORT_DRR_ACCESS == 1) */
}

/*
   - disable / power down clocks
   - set reset pin
*/
IFX_int_t dsl_pmi_device_reset(
	struct dsl_pmi_dev_context_s *p_device,
	enum dsl_pmi_ioctl_reset_mode_e e_rst_cmd)
{
	IFX_int_t retval = IFX_SUCCESS, tmp_ret;
#if (PMI_RESET_FORCE_VRX618 == 0)
	IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR;
#endif
	IFX_uint32_t pss_addr = 0xFFFFFFFF, reg_val;

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		if (DRV_PMI_BND_RDEV_GET(p_device) == IFX_NULL)
			{return PMI_ERR(RET_PMI_CFG_INVALID);}
	}

	if ( (DRV_PMI_DEVICE_STATE_GET(p_device) < e_dsl_pmi_device_cfg_state_dev_up) &&
	     (DRV_PMI_DEVICE_STATE_GET(p_device) >= e_dsl_pmi_device_cfg_state_dev_init) )
	{
		if (dsl_pmi_device_detect(p_device, &p_device->dev_if) == IFX_SUCCESS)
		{
			DRV_PMI_DEVICE_STATE_SET(p_device, e_dsl_pmi_device_cfg_state_dev_up);
		}
	}

#if (PMI_RESET_FORCE_VRX618 == 1)
	PMI_USR_ERR(PMI_PCIE_ACC,
		("PMI[%02d]: device reset force VRX618 sequence !!!" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device)));
#endif

#if (PMI_RESET_FORCE_VRX618 == 0)
	if (p_device->dev_if.chip_type == PMI_EFUSE_REG_CHIPID__PNUM_VRX618)
#endif
	{
		if ((pss_addr = drv_pmi_addr_reg_to_pss(
				p_device, e_dsl_pmi_reg_type_reset,
				e_reset_reg_me_rst_ctrl)) == PMI_PSS_ADDR_INVALID)
			{return PMI_ERR(RET_PMI_INTERNAL);}
	}

	switch (e_rst_cmd)
	{
	case e_dsl_pmi_reset_activate:
		/*
		   - Pre-Action: stop DSP, reset ORION xBar
		   - power down clocks (callback)
		   - set chip soft-reset
		   - wait */
		(void)pmi_device_reset_act_pre(p_device);
		(void)dsl_pmi_device_clock_cfg_set(p_device, PMI_DRV_APR_IDX_CTRL_USR, 0);

		switch(p_device->dev_if.chip_type)
		{
		case PMI_EFUSE_REG_CHIPID__PNUM_VRX619:
#		if (PMI_RESET_FORCE_VRX618 == 0)

			if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
			{
				reg_val = PMI_HOST_RESET_CHIP_RST_CTRL_ALL_BND_SLAVE;
			}
			else
			{
				reg_val = (drv_pmi_icb_link_status_get(p_device, IFX_NULL) == 1) ?
					PMI_HOST_RESET_CHIP_RST_CTRL_ALL_BND_MASTER :
						PMI_HOST_RESET_CHIP_RST_CTRL_ALL;
			}

			if ((retval = pmi_dev_reg_set(p_device,
				e_dsl_pmi_reg_type_reset, e_reset_reg_chip_rst_ctrl,
				apr_idx, reg_val)) == IFX_SUCCESS)
			{
				/* add wait time - from HW experts */
				pmios_sleep_ms(10);
				reg_val = PMI_HOST_RESET_ME_RST_CTRL_AHOST_IF;
				retval = pmi_dev_reg_set(p_device,
					e_dsl_pmi_reg_type_reset, e_reset_reg_me_rst_ctrl,
					apr_idx, reg_val);
			}
			break;
#		endif
		case PMI_EFUSE_REG_CHIPID__PNUM_VRX618:
			/* HW Limitation: use the MEI Dbg access to write the reset register */
			reg_val = PMI_HOST_RESET_ME_RST_CTRL_CHIP | PMI_HOST_RESET_ME_RST_CTRL_AHOST_IF;
			if ((tmp_ret = pmi_dev_mdidbg_rst_activate(
					p_device, pss_addr, 1)) != 1)
				{retval = (retval == IFX_SUCCESS) ? tmp_ret : retval;}

			break;
		default:
			PMI_USR_ERR(PMI_PCIE_ACC,
				("PMI[%02d]: device reset activate - invalid device = 0x%08X." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), p_device->dev_if.chip_id_reg));
			return PMI_ERR(RET_PMI_INTERNAL);
		}

		if (DRV_PMI_BND_TYPE_GET(p_device) == e_bnd_dev_type_slave)
		{
			/* disable address phase on master */
			/* retval = drv_pmi_icb_address_cfg(p_device, 0, PMI_HOST_REG_IAC_BAP); */
		}
		DRV_PMI_DEV_IF_STATE_SET(&p_device->dev_if, e_dsl_pmi_if_down);
		DRV_PMI_DEVICE_STATE_SET(p_device, e_dsl_pmi_device_cfg_state_dev_init);
		pmios_sleep_ms(DSL_PMI_G_CFG_RESET_WAIT_MS);
		break;
	case e_dsl_pmi_reset_deactivate:
		/*
		   - release chip soft-reset
		   - wait
		   - power up clocks (restore, callback) */
		switch(p_device->dev_if.chip_type)
		{
		case PMI_EFUSE_REG_CHIPID__PNUM_VRX619:
#		if (PMI_RESET_FORCE_VRX618 == 0)

			reg_val = DRV_PMI_BND_TYPE_ISSLAVE(p_device) ?
				PMI_HOST_RESET_CHIP_RST_CTRL_ABAR_EN : 0;
			if ((retval = pmi_dev_reg_set(p_device,
				e_dsl_pmi_reg_type_reset, e_reset_reg_chip_rst_ctrl,
				apr_idx, reg_val)) == IFX_SUCCESS)
			{
				reg_val = 0;
				retval = pmi_dev_reg_set(p_device,
					e_dsl_pmi_reg_type_reset, e_reset_reg_me_rst_ctrl,
					apr_idx, reg_val);
			}
			break;
#		endif
		case PMI_EFUSE_REG_CHIPID__PNUM_VRX618:
			/* HW Limitation: use the MEI Dbg access to write the reset register */
			reg_val = 0;
			if ((tmp_ret = dsl_pmi_dev_mdidbg_wr(
					p_device, pss_addr, PMI_MDI_REG_ME_DB_CMD__MEM, 1,
					1, (IFX_uint32_t *)&reg_val)) != 1)
				{retval = (retval == IFX_SUCCESS) ? tmp_ret : retval;}
			break;
		default:
			PMI_USR_ERR(PMI_PCIE_ACC,
				("PMI[%02d]: device reset deactivate - invalid device = 0x%08X." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), p_device->dev_if.chip_id_reg));
			return PMI_ERR(RET_PMI_INTERNAL);
		}
		pmios_sleep_ms(DSL_PMI_G_CFG_RESET_WAIT_MS);

		if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
		{
			/* enable address phase on slave */
			if ((retval = drv_pmi_bnd_slave_icb_addr_setup(
					p_device)) != IFX_SUCCESS)
				{return retval;}
			if ((retval = drv_pmi_icb_address_cfg(p_device,
					PMI_HOST_REG_IAC_BAP, PMI_HOST_REG_IAC_BAP)) != IFX_SUCCESS)
				{return retval;}
		}

		if (dsl_pmi_device_detect(p_device, &p_device->dev_if) == IFX_SUCCESS)
		{
			DRV_PMI_DEVICE_STATE_SET(p_device, e_dsl_pmi_device_cfg_state_dev_up);
			(void)dsl_pmi_device_clock_cfg_set(p_device, PMI_DRV_APR_IDX_CTRL_USR, 1);
		}
		break;
	case e_dsl_pmi_reset:
	default:
		PMI_USR_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: device reset - failed (internal)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_INTERNAL);
	}

	return retval;
}

#define PMI_FW_AUX_REG_INT_VECTOR_BASE	0x25
IFX_int_t dsl_pmi_device_start(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t proc_sel)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR;
	IFX_uint32_t reg_val = DSL_PMI_G_CFG_P0_START_ADDR;

	/* must be a 32 bit address, none 32 bit addresses are ignored */
	if (!(reg_val & 0x3))
	{
		if ((retval = dsl_pmi_dev_mdidbg_wr(
				p_device, PMI_FW_AUX_REG_INT_VECTOR_BASE,
				PMI_MDI_REG_ME_DB_CMD__AUX, 0, 1, (IFX_uint32_t *)&reg_val)) < 0)
		{
			PMI_USR_ERR(PMI_PCIE_ACC,
				("PMI[%02d]: device_start - update P0 start addr failed." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
			return retval;
		}
		PMI_USR_DBG(PMI_PCIE_ACC, PMI_PRN_HIGH,
			("PMI[%02d]: device_start - update P0 start addr = 0x%08X." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), reg_val));
	}

	if ((retval = pmi_dev_reg_set(p_device,
		e_dsl_pmi_reg_type_hostctrl, e_host_reg_me_dsp_start_stop,
		apr_idx, (proc_sel & PMI_HOST_REG_START_STOP_START_ALL))) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: device_start - proc_sel=0x%X, failed (retval=%d)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), proc_sel, retval));
	}
	pmios_sleep_ms(DSL_PMI_G_CFG_RESET_WAIT_MS);

	return retval;
}

IFX_int_t dsl_pmi_device_stop(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t proc_sel)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t apr_idx = PMI_DRV_APR_IDX_CTRL_USR;

	if ((retval = pmi_dev_reg_set(p_device,
		e_dsl_pmi_reg_type_hostctrl, e_host_reg_me_dsp_start_stop,
		apr_idx, (proc_sel & PMI_HOST_REG_START_STOP_STOP_ALL))) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: device_stop - proc_sel=0x%X, failed (retval=%d)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), proc_sel, retval));
	}
	pmios_sleep_ms(DSL_PMI_G_CFG_RESET_WAIT_MS);

	return retval;
}


IFX_int_t dsl_pmi_dev_mdidbg_rd(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr32,
	IFX_uint32_t dev_dest,
	IFX_int_t sel_pss,
	IFX_uint_t count_32,
	IFX_uint32_t *p_data)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t i, apr_val, apr_idx = PMI_DRV_APR_IDX_CTRL_USR, b_acc_lock = 1;
	IFX_uint32_t dbg_dest = (dev_dest & PMI_MDI_REG_ME_DB_CMD__MASK), exec_trigger = 0x1;
	IFX_uint32_t add_off, cmd_off, exec_off;
	IFX_uint32_t *p_vrx_addr = IFX_NULL;
	struct dsl_pmi_dev_context_s *p_apr_dev = IFX_NULL;

	DRV_PMI_DEVICE_STATE_CHECK_EXIT_LE(p_device, e_dsl_pmi_device_cfg_state_dev_up);

	switch (dbg_dest)
	{
	case PMI_MDI_REG_ME_DB_CMD__MEM:
		dev_addr32 &= 0xFFFFFFFC;
		break;
	case PMI_MDI_REG_ME_DB_CMD__CORE:
	case PMI_MDI_REG_ME_DB_CMD__AUX:
		break;
	default:
		PMI_USR_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dev_mdidbg_rd - failed, invalid dbg_dest=%d." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), dbg_dest));
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}
	dbg_dest |= PMI_MDI_REG_ME_DB_CMD__RD;

	switch (sel_pss)
	{
	case 0:
		add_off = e_mdi_reg_me0_db_add;
		cmd_off = e_mdi_reg_me0_db_cmd;
		exec_off = E_MDI_REG_ME0_DB_EXEC;
		if ((retval = pmi_dev_reg_vrx_addr_get(p_device,
				e_dsl_pmi_reg_type_mdi0, 0, &apr_idx,
				&apr_val, &p_vrx_addr)) != IFX_SUCCESS)
			{return retval;}
		break;
	case 1:
		add_off = e_mdi_reg_me1_db_add;
		cmd_off = e_mdi_reg_me1_db_cmd;
		exec_off = E_MDI_REG_ME1_DB_EXEC;
		if ((retval = pmi_dev_reg_vrx_addr_get(p_device,
				e_dsl_pmi_reg_type_mdi1, 0, &apr_idx,
				&apr_val, &p_vrx_addr)) != IFX_SUCCESS)
			{return retval;}
		break;
	default:
		PMI_USR_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dev_mdidbg_rd - failed, invalid PSS sel_pss=%d." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), sel_pss));
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	if ((retval = pmi_dev_mdidbg_master_get(p_device, sel_pss) != IFX_SUCCESS))
		{return retval;}

	if (apr_idx)
	{
		if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
		{
			if (!(p_apr_dev = DRV_PMI_BND_RDEV_GET(p_device)))
			{
				PMI_USR_ERR(PMI,
					("PMI[%02d]: dev_mdidbg_rd - slave, missing master" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device)));
				return PMI_ERR(RET_PMI_INTERNAL);
			}
		}
		else
		{
			p_apr_dev = p_device;
		}

		if ((retval = pmi_dev_apr_reg_set(p_apr_dev,
				b_acc_lock, apr_idx, apr_val)) != IFX_SUCCESS)
		{
			(void)pmi_dev_mdidbg_master_release(p_device, sel_pss);
			return retval;
		}
	}

	/* set destination address */
	if ((retval = pmi_dev_vrx_write32(
			p_vrx_addr + add_off, sizeof(dsl_pmi_reg32_t),
			(IFX_uint8_t *)&dev_addr32 DSL_PMI_DBG_VAR_SEP
			DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
		{goto DSL_PMI_DEV_MDIDBG_RD_EXIT;}

	/* setup the read command */
	if ((retval = pmi_dev_vrx_write32(
			p_vrx_addr + cmd_off, sizeof(dsl_pmi_reg32_t),
			(IFX_uint8_t *)&dbg_dest DSL_PMI_DBG_VAR_SEP
			DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
		{goto DSL_PMI_DEV_MDIDBG_RD_EXIT;}

	/* read data */
	for (i = 0; i < count_32; i++)
	{
		/* trigger the command execution */
		if ((retval = pmi_dev_vrx_write32(
				p_vrx_addr + exec_off, sizeof(dsl_pmi_reg32_t),
				(IFX_uint8_t *)&exec_trigger DSL_PMI_DBG_VAR_SEP
				DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
			{break;}

		/* poll for done */
		if ((retval = pmi_dev_mdidbg_poll_data(
				p_device, p_vrx_addr,
				sel_pss, &p_data[i])) != IFX_SUCCESS)
			{break;}
	}

DSL_PMI_DEV_MDIDBG_RD_EXIT:
	if (apr_idx)
		{(void)pmi_dev_apr_reg_release(p_apr_dev, b_acc_lock, apr_idx);}
	(void)pmi_dev_mdidbg_master_release(p_device, sel_pss);

	return (retval == IFX_SUCCESS) ? (IFX_int_t)count_32 : retval;
}

/* returns error or number of written 32 bit elements ! */
IFX_int_t dsl_pmi_dev_mdidbg_wr(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr32,
	IFX_uint32_t dev_dest,
	IFX_int_t sel_pss,
	IFX_uint_t count_32,
	IFX_uint32_t *p_data)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t i, apr_val, apr_idx = PMI_DRV_APR_IDX_CTRL_USR, b_acc_lock = 1;
	IFX_uint32_t dbg_dest = (dev_dest & PMI_MDI_REG_ME_DB_CMD__MASK), exec_trigger = 0x1;
	IFX_uint32_t add_off, cmd_off, data_off, exec_off;
	IFX_uint32_t *p_vrx_addr = IFX_NULL;
	struct dsl_pmi_dev_context_s *p_apr_dev = IFX_NULL;

	DRV_PMI_DEVICE_STATE_CHECK_EXIT_LE(p_device, e_dsl_pmi_device_cfg_state_dev_up);

	switch (dbg_dest)
	{
	case PMI_MDI_REG_ME_DB_CMD__MEM:
		dev_addr32 &= 0xFFFFFFFC;
		break;
	case PMI_MDI_REG_ME_DB_CMD__CORE:
	case PMI_MDI_REG_ME_DB_CMD__AUX:
		break;
	default:
		PMI_USR_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dev_mdidbg_wr - failed, invalid dbg_dest=%d." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), dbg_dest));
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	switch (sel_pss)
	{
	case 0:
		add_off = e_mdi_reg_me0_db_add;
		cmd_off = e_mdi_reg_me0_db_cmd;
		exec_off = E_MDI_REG_ME0_DB_EXEC;
		data_off = e_mdi_reg_me0_dbw_dat;
		if ((retval = pmi_dev_reg_vrx_addr_get(p_device,
				e_dsl_pmi_reg_type_mdi0, 0, &apr_idx,
				&apr_val, &p_vrx_addr)) != IFX_SUCCESS)
			{return retval;}
		break;
	case 1:
		add_off = e_mdi_reg_me1_db_add;
		cmd_off = e_mdi_reg_me1_db_cmd;
		exec_off = E_MDI_REG_ME1_DB_EXEC;
		data_off = e_mdi_reg_me1_dbw_dat;
		if ((retval = pmi_dev_reg_vrx_addr_get(p_device,
				e_dsl_pmi_reg_type_mdi1, 0, &apr_idx,
				&apr_val, &p_vrx_addr)) != IFX_SUCCESS)
			{return retval;}
		break;
	default:
		PMI_USR_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dev_mdidbg_wr - failed, invalid sel_pss=%d." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), sel_pss));
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	if ((retval = pmi_dev_mdidbg_master_get(p_device, sel_pss) != IFX_SUCCESS))
		{return retval;}

	if (apr_idx)
	{
		if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
		{
			if (!(p_apr_dev = DRV_PMI_BND_RDEV_GET(p_device)))
			{
				PMI_USR_ERR(PMI,
					("PMI[%02d]: dev_mdidbg_wr - slave, missing master" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device)));
				return PMI_ERR(RET_PMI_INTERNAL);
			}
		}
		else
		{
			p_apr_dev = p_device;
		}

		if ((retval = pmi_dev_apr_reg_set(p_apr_dev,
				b_acc_lock, apr_idx, apr_val)) != IFX_SUCCESS)
		{
			(void)pmi_dev_mdidbg_master_release(p_device, sel_pss);
			return retval;
		}
	}

	/* the first write cycle must have the following sequence:
	   - set data register
	   - set address register
	   - poll for done

	   The next cycle can use the auto-inc, no address must be set.
	*/

	/* First write - Write data */
	if ((retval = pmi_dev_vrx_write32(
			p_vrx_addr + data_off, sizeof(dsl_pmi_reg32_t),
			(IFX_uint8_t *)&p_data[0] DSL_PMI_DBG_VAR_SEP
			DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
		{goto DSL_PMI_DEV_MDIDBG_WR_EXIT;}
	/* First write - set destination address */
	if ((retval = pmi_dev_vrx_write32(
			p_vrx_addr + add_off, sizeof(dsl_pmi_reg32_t),
			(IFX_uint8_t *)&dev_addr32 DSL_PMI_DBG_VAR_SEP
			DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
		{goto DSL_PMI_DEV_MDIDBG_WR_EXIT;}
	/* First write - setup command */
	if ((retval = pmi_dev_vrx_write32(
			p_vrx_addr + cmd_off, sizeof(dsl_pmi_reg32_t),
			(IFX_uint8_t *)&dbg_dest DSL_PMI_DBG_VAR_SEP
			DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
		{goto DSL_PMI_DEV_MDIDBG_WR_EXIT;}

	/* First write - trigger the command execution */
	if ((retval = pmi_dev_vrx_write32(
			p_vrx_addr + exec_off, sizeof(dsl_pmi_reg32_t),
			(IFX_uint8_t *)&exec_trigger DSL_PMI_DBG_VAR_SEP
			DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
		{goto DSL_PMI_DEV_MDIDBG_WR_EXIT;}

	/* First write - poll for done */
	if ((retval = pmi_dev_mdidbg_poll_data(
			p_device, p_vrx_addr,
			sel_pss, IFX_NULL)) != IFX_SUCCESS)
		{goto DSL_PMI_DEV_MDIDBG_WR_EXIT;}

	for (i = 1; i < count_32; i++)
	{
		/* Write data */
		if ((retval = pmi_dev_vrx_write32(
				p_vrx_addr + data_off, sizeof(dsl_pmi_reg32_t),
				(IFX_uint8_t *)&p_data[i] DSL_PMI_DBG_VAR_SEP
				DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
			{break;}
		/* trigger the command execution */
		if ((retval = pmi_dev_vrx_write32(
				p_vrx_addr + exec_off, sizeof(dsl_pmi_reg32_t),
				(IFX_uint8_t *)&exec_trigger DSL_PMI_DBG_VAR_SEP
				DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
			{break;}
		/* poll for done */
		if ((retval = pmi_dev_mdidbg_poll_data(
				p_device, p_vrx_addr,
				sel_pss, IFX_NULL)) != IFX_SUCCESS)
			{break;}
	}

DSL_PMI_DEV_MDIDBG_WR_EXIT:
	if (apr_idx)
		{(void)pmi_dev_apr_reg_release(p_apr_dev, b_acc_lock, apr_idx);}
	(void)pmi_dev_mdidbg_master_release(p_device, sel_pss);

	return (retval == IFX_SUCCESS) ? (IFX_int_t)count_32 : retval;
}

IFX_int_t dsl_pmi_dev_msg_write(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_cmd)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t wr32_bytes;
	IFX_uint_t apr_idx = DRV_PMI_BND_TYPE_ISSLAVE(p_device) ?
				PMI_DRV_APR_IDX_MBOX_SLAVE : PMI_DRV_APR_IDX_MBOX_MASTER;
	dsl_pmi_reg32_t h2d_int_stat = 0;
	union pmi_addr_u vrx_mbox_addr, vrx_mbox_msg_addr;
	struct pmi_dsl_fw_mbox_msg_ctrl_s h2d_mbx_fw_hdr = {0,0};
	struct pmi_dev_if_pcie_s *p_dev_if_pcie = &p_device->dev_if.dev_if_pcie;

	/* only 32bit access is used: check check if we write to out of the mailbox borders */
	wr32_bytes = (PMI_PMSG_LENGTH_GET(p_cmd) & 0x3) ?
		((PMI_PMSG_LENGTH_GET(p_cmd) & ~0x3) + sizeof(IFX_uint32_t)) : PMI_PMSG_LENGTH_GET(p_cmd);
	if ((wr32_bytes > PMI_MAX_DEV_MSG_PAYLOAD_SIZE) ||
	    (wr32_bytes > (p_device->dev_if.fw_info.h2d_mb_msg_size - sizeof(struct pmi_dev_msg_hdr_s))))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: PMI msg write - msg invalid, length=%d (aligned=%d, max=%d, mb_msg_size=%d)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), PMI_PMSG_LENGTH_GET(p_cmd),
			wr32_bytes, PMI_MAX_DEV_MSG_PAYLOAD_SIZE, p_device->dev_if.fw_info.h2d_mb_msg_size));
		return PMI_ERR(RET_PMI_MSG_SIZE_INVAL);
	}
	if (DRV_PMI_DEVICE_STATE_CHECK_LE(p_device, e_dsl_pmi_device_cfg_state_dev_run))
	{
		/* p_cmd->hdr.ret_code = PMI_MSG_ERR_DRIVER(PMI_MSG_ERR_CODE_DRV_IF_STATE); */
		return PMI_ERR(RET_PMI_OP_STATE_DEV);
	}

	vrx_mbox_addr.p_addr = DRV_PMI_DEV_VIRT_ADDR_P_GET(p_device);
	vrx_mbox_addr.low32 += p_dev_if_pcie->fw_mbox_h2d__dev_apr_addr24;
	if ((retval = pmi_h2d_fw_msg_status_get(p_device, apr_idx,
			vrx_mbox_addr.p_addr, &h2d_int_stat, &h2d_mbx_fw_hdr)) != IFX_SUCCESS)
		{return retval;}
	if ((h2d_mbx_fw_hdr.ctrl & PMI_MBOX_CTRL_H2D_MSG_AVAIL) ||
	    (h2d_int_stat & PMI_HOST_REG_ME_M2D_INT_MSG_MASK) )
	{
		PMI_USR_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: msg write - mailbox busy, int pending "
			 "(h2d_int = 0x%08X, h2d_mbx = 0x%08X)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), h2d_int_stat, h2d_mbx_fw_hdr.ctrl));
		/* p_cmd->hdr.ret_code = PMI_MSG_ERR_DRIVER(PMI_MSG_ERR_CODE_DRV_MB_STATE); */
		return PMI_ERR(RET_PMI_MSG_BUSY);
	}

	/* 1) write msg */
	vrx_mbox_msg_addr.l_addr = vrx_mbox_addr.l_addr + sizeof(struct pmi_dsl_fw_mbox_msg_ctrl_s);
	if (PMI_MSG_TX_PAYL_IS_U8(p_cmd->hdr.offset))
	{
		/* clear raw indication and write msg header */
		p_cmd->hdr.offset &= ~PMI_OFFSET_TX_PAYL_U8;
		if ((retval = pmi_dev_vrx_write16__apr_isset(p_device, apr_idx,
			vrx_mbox_msg_addr.p_addr, sizeof(struct pmi_dev_msg_hdr_s),
			(IFX_uint16_t *)p_cmd DSL_PMI_DBG_VAR_SEP
			DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) == IFX_SUCCESS)
		{
			/* write payload as raw byte stream */
			vrx_mbox_msg_addr.l_addr += sizeof(struct pmi_dev_msg_hdr_s);
			retval = pmi_dev_vrx_write32_raw(
				vrx_mbox_msg_addr.p_addr, PMI_PMSG_LENGTH_GET(p_cmd),
				(IFX_uint8_t *)p_cmd->payload DSL_PMI_DBG_VAR_SEP
				DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)));
		}
		p_cmd->hdr.offset |= PMI_OFFSET_TX_PAYL_U8; /* add indication (for debugging) */
	}
	else
	{
		retval = pmi_dev_vrx_write16__apr_isset(p_device, apr_idx,
			vrx_mbox_msg_addr.p_addr, PMI_PMSG_LENGTH_GET(p_cmd) + sizeof(struct pmi_dev_msg_hdr_s),
			(IFX_uint16_t *)p_cmd DSL_PMI_DBG_VAR_SEP
			DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)));
	}
	if (retval == IFX_SUCCESS)
	{
		/* 2) trigger message available */
		retval = pmi_h2d_fw_msg_avail_set(p_device, vrx_mbox_addr.p_addr);
	}

	/* release APR
	   Clarify: check if protection is required */

#if (DSL_PMI_SUPPORT_MSG_TIME == 1)
	p_device->msg_tstat.wr_time = pmios_elapsedtimeget_ms(0);
#endif

	return (retval == IFX_SUCCESS) ?
		(sizeof(struct pmi_dev_msg_hdr_s) + PMI_PMSG_LENGTH_GET(p_cmd)) : retval;
}


IFX_int_t dsl_pmi_dev_mb_header_read(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dsl_fw_mb_ctrl_msg_hdr_s *p_mbox_h2d,
	struct pmi_dsl_fw_mb_ctrl_msg_hdr_s *p_mbox_d2h)
{
#if (DSL_PMI_SUPPORT_MSG_PROT_TRACE == 1)
	IFX_int_t retval = IFX_SUCCESS, tmpret;
	IFX_uint_t apr_idx = DRV_PMI_BND_TYPE_ISSLAVE(p_device) ?
				PMI_DRV_APR_IDX_MBOX_SLAVE : PMI_DRV_APR_IDX_MBOX_MASTER;
	union pmi_addr_u vrx_mbox_addr;
	struct pmi_dev_if_pcie_s *p_dev_if_pcie = &p_device->dev_if.dev_if_pcie;

	if (!DRV_PMI_DEVICE_STATE_CHECK_EQ(p_device, e_dsl_pmi_device_cfg_state_dev_run) &&
	    !DRV_PMI_DEVICE_STATE_CHECK_EQ(p_device, e_dsl_pmi_device_cfg_state_dev_op))
	{
		/* p_cmd->hdr.ret_code = PMI_MSG_ERR_DRIVER(PMI_MSG_ERR_CODE_DRV_IF_STATE); */
		return PMI_ERR(RET_PMI_OP_STATE_DEV);
	}

	if (p_mbox_h2d)
	{
		vrx_mbox_addr.p_addr = DRV_PMI_DEV_VIRT_ADDR_P_GET(p_device);
		vrx_mbox_addr.low32 += p_dev_if_pcie->fw_mbox_h2d__dev_apr_addr24;
		if ((tmpret = pmi_dev_vrx_read16__apr_isset(p_device, apr_idx,
			vrx_mbox_addr.p_addr, sizeof(struct pmi_dsl_fw_mb_ctrl_msg_hdr_s),
			(IFX_uint16_t *)p_mbox_h2d DSL_PMI_DBG_VAR_SEP
			DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
		{
			PMI_INT_ERR(PMI_PCIE_ACC,
				("PMI[%02d]: PMI mb_hdr read (h2d) - read error (ret=%d)." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), tmpret));
			retval = PMI_ERR(RET_PMI_OP_ACC_ERR);
		}
	}

	if (p_mbox_d2h)
	{
		vrx_mbox_addr.p_addr = DRV_PMI_DEV_VIRT_ADDR_P_GET(p_device);
		vrx_mbox_addr.low32 += p_dev_if_pcie->fw_mbox_d2h__dev_apr_addr24;
		if ((tmpret = pmi_dev_vrx_read16__apr_isset(p_device, apr_idx,
			vrx_mbox_addr.p_addr, sizeof(struct pmi_dsl_fw_mb_ctrl_msg_hdr_s),
			(IFX_uint16_t *)p_mbox_d2h DSL_PMI_DBG_VAR_SEP
			DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
		{
			PMI_INT_ERR(PMI_PCIE_ACC,
				("PMI[%02d]: PMI mb_hdr read (d2h) - read error." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
			retval = PMI_ERR(RET_PMI_OP_ACC_ERR);
		}
	}

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

IFX_int_t dsl_pmi_dev_msg_read(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s **pp_msg)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t rd32_bytes;
	IFX_uint_t apr_idx = DRV_PMI_BND_TYPE_ISSLAVE(p_device) ?
				PMI_DRV_APR_IDX_MBOX_SLAVE : PMI_DRV_APR_IDX_MBOX_MASTER;
	union pmi_addr_u vrx_mbox_addr, vrx_mbox_payl_addr;
	struct pmi_dsl_fw_mb_ctrl_msg_hdr_s mbox_d2h;
	struct pmi_dev_if_pcie_s *p_dev_if_pcie = &p_device->dev_if.dev_if_pcie;
	struct pmi_dev_msg_s *p_msg = IFX_NULL;

	if (!DRV_PMI_DEVICE_STATE_CHECK_EQ(p_device, e_dsl_pmi_device_cfg_state_dev_run) &&
	    !DRV_PMI_DEVICE_STATE_CHECK_EQ(p_device, e_dsl_pmi_device_cfg_state_dev_op))
	{
		/* p_cmd->hdr.ret_code = PMI_MSG_ERR_DRIVER(PMI_MSG_ERR_CODE_DRV_IF_STATE); */
		return PMI_ERR(RET_PMI_OP_STATE_DEV);
	}
	vrx_mbox_addr.p_addr = DRV_PMI_DEV_VIRT_ADDR_P_GET(p_device);
	vrx_mbox_addr.low32 += p_dev_if_pcie->fw_mbox_d2h__dev_apr_addr24;

	/* read mailbox header (mailbox control + msg hdr)
	   - first read with APR check */
	if ((retval = pmi_dev_vrx_read16__apr_isset(p_device, apr_idx,
		vrx_mbox_addr.p_addr, sizeof(struct pmi_dsl_fw_mb_ctrl_msg_hdr_s),
		(IFX_uint16_t *)&mbox_d2h DSL_PMI_DBG_VAR_SEP
		DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: PMI msg read - read error (mbox hdr)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_OP_ACC_ERR);
	}

	if (!(mbox_d2h.mb_msg_ctrl.ctrl & PMI_MBOX_CTRL_D2H_MSG_AVAIL))
	{
		/* no message in the mailbox */
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: PMI msg read - no message found." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return 0;
	}

	/* only 32bit access is used: check check if we read from out of the mailbox borders */
	rd32_bytes = (PMI_MSG_HDR_LENGTH_GET(mbox_d2h.msg_hdr) & 0x3) ?
		((PMI_MSG_HDR_LENGTH_GET(mbox_d2h.msg_hdr) & ~0x0003) + sizeof(IFX_uint32_t)) :
			PMI_MSG_HDR_LENGTH_GET(mbox_d2h.msg_hdr);
	if ((rd32_bytes > PMI_MAX_DEV_MSG_PAYLOAD_SIZE) ||
	    (rd32_bytes > (p_device->dev_if.fw_info.d2h_mb_msg_size - sizeof(struct pmi_dev_msg_hdr_s))))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: PMI msg read - msg invalid, length=%d (aligned=%d, max=%d, mb_msg_size=%d)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), PMI_MSG_HDR_LENGTH_GET(mbox_d2h.msg_hdr),
			rd32_bytes, PMI_MAX_DEV_MSG_PAYLOAD_SIZE, p_device->dev_if.fw_info.d2h_mb_msg_size));
		return PMI_ERR(RET_PMI_MSG_SIZE_INVAL);
	}


	if ((mbox_d2h.msg_hdr.msgid == DRV_PMI_MB_CMD_MSGID_GET(p_device)) &&
	    (PMI_PMSG_HDR_TAN_GET(&mbox_d2h.msg_hdr) == (DRV_PMI_MB_CMD_TAN_GET(p_device) & 0x00FFu)) &&
	    !PMI_PMSG_HDR_IS_EVT(&mbox_d2h.msg_hdr))
	{
		 /* select receive buffer:
		   - matching ack
		   - no event (cmd and evt msgId could be the same)
		   --> use open instance ack buffer (if available) */
		p_msg = p_device->p_ackmsg_buffer;
		if (p_msg == IFX_NULL)
		{
			PMI_INT_WRN(PMI_PCIE_ACC,
				("PMI[%02d]: PMI msg read - missing inst ACK buffer (msgid=0x%04X, ctrl=0x%04X)." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device),
				mbox_d2h.msg_hdr.msgid, PMI_PMSG_HDR_TAN_GET(&mbox_d2h.msg_hdr)));
		}
	}
	if (p_msg == IFX_NULL)
	{
		/* no waiting ack, evt - use device buffer */
		p_msg = &p_device->msg_buffer;
	}

	vrx_mbox_payl_addr.p_addr = vrx_mbox_addr.p_addr;
	vrx_mbox_payl_addr.l_addr += sizeof(struct pmi_dsl_fw_mb_ctrl_msg_hdr_s);
	if (pmi_dev_vrx_msg_payl_type_raw(mbox_d2h.msg_hdr.msgid))
		{retval = pmi_dev_vrx_read32_raw(vrx_mbox_payl_addr.p_addr,
			PMI_MSG_HDR_LENGTH_GET(mbox_d2h.msg_hdr),
			(IFX_uint8_t *)&p_msg->payload[0] DSL_PMI_DBG_VAR_SEP
			DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)));}
	else
		{retval = pmi_dev_vrx_read16(vrx_mbox_payl_addr.p_addr,
			PMI_MSG_HDR_LENGTH_GET(mbox_d2h.msg_hdr),
			&p_msg->payload[0] DSL_PMI_DBG_VAR_SEP
			DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)));}
	if (retval != IFX_SUCCESS)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: PMI msg read - read error (msg payload)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_OP_ACC_ERR);
	}

	if ((retval = pmi_d2h_fw_msg_status_clear(p_device, apr_idx,
			vrx_mbox_addr.p_addr, &mbox_d2h.msg_hdr)) != IFX_SUCCESS)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: PMI msg read - write error (clear mbox status)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_OP_ACC_ERR);
	}

#if (DSL_PMI_SUPPORT_MSG_TIME == 1)
	p_device->msg_tstat.rd_time = pmios_elapsedtimeget_ms(0);
#endif

	pmios_memcpy(&p_msg->hdr, &mbox_d2h.msg_hdr, sizeof(struct pmi_dev_msg_hdr_s));
	*pp_msg = p_msg;

	return (IFX_int_t)(sizeof(struct pmi_dev_msg_hdr_s) + PMI_PMSG_LENGTH_GET(p_msg));
}

IFX_int_t dsl_pmi_dev_msg_send(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_cmd,
	struct pmi_dev_msg_s *p_ack)
{
	return PMI_ERR(RET_PMI_NOT_IMPLEMENTED); /* dsl_pmi_dev_msg_send() */
}

/* Return the current page request status

*/
IFX_int_t dsl_pmi_page_req_status_get(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t *p_page_req_ctrl)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t apr_idx = DRV_PMI_BND_TYPE_ISSLAVE(p_device) ?
				PMI_DRV_APR_IDX_MBOX_SLAVE : PMI_DRV_APR_IDX_MBOX_MASTER;
	IFX_uint16_t tmp[2];
	union pmi_addr_u vrx_addr;
	struct pmi_dev_if_pcie_s *p_dev_if_pcie = &p_device->dev_if.dev_if_pcie;

	if (p_dev_if_pcie->fw_page_req_cntrl_h2d__dev_apr_addr24 == 0)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: page request status get - not supported (FW version)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DL_PR_NOT_SUPPORTED);
	}

	vrx_addr.p_addr = DRV_PMI_DEV_VIRT_ADDR_P_GET(p_device);
	vrx_addr.low32 += p_dev_if_pcie->fw_page_req_cntrl_h2d__dev_apr_addr24;
	if ((retval = pmi_dev_vrx_read16__apr_isset(p_device, apr_idx,
			vrx_addr.p_addr, 4, (IFX_uint16_t *)&tmp DSL_PMI_DBG_VAR_SEP
			DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
		{return retval;}

	*p_page_req_ctrl = (IFX_uint_t)tmp[0];

	return retval;
}

/* Set a given page request status

*/
IFX_int_t dsl_pmi_page_req_status_set(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t page_req_ctrl)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t apr_idx = DRV_PMI_BND_TYPE_ISSLAVE(p_device) ?
				PMI_DRV_APR_IDX_MBOX_SLAVE : PMI_DRV_APR_IDX_MBOX_MASTER;
	union pmi_addr_u vrx_addr;
	struct pmi_dsl_fw_page_req_ctrl_s tmp;
	struct pmi_dev_if_pcie_s *p_dev_if_pcie = &p_device->dev_if.dev_if_pcie;

	if (p_dev_if_pcie->fw_page_req_cntrl_h2d__dev_apr_addr24 == 0)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: page request status set - not supported (FW version)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DL_PR_NOT_SUPPORTED);
	}

	vrx_addr.p_addr = DRV_PMI_DEV_VIRT_ADDR_P_GET(p_device);
	vrx_addr.low32 += p_dev_if_pcie->fw_page_req_cntrl_h2d__dev_apr_addr24;
	tmp.ctrl = (unsigned short)(page_req_ctrl & 0xFFFF);
	tmp.pad = 0;
	if ((retval = pmi_dev_vrx_write16__apr_isset(p_device, apr_idx,
			vrx_addr.p_addr, sizeof(struct pmi_dsl_fw_page_req_ctrl_s),
			(IFX_uint16_t *)&tmp DSL_PMI_DBG_VAR_SEP
			DSL_PMI_DBG_VAR_USE(DRV_PMI_DEV_VIRT_ADDR_L_GET(p_device)))) != IFX_SUCCESS)
		{return retval;}

	return retval;
}


IFX_void_t pmios_device_irq_disable(
	struct dsl_pmi_dev_context_s *p_device)
{
	return /* PMI_ERR(RET_PMI_NOT_IMPLEMENTED) */; /* pmios_device_irq_disable() */
}

IFX_void_t pmios_device_irq_enable(
	struct dsl_pmi_dev_context_s *p_device)
{
	return /* PMI_ERR(RET_PMI_NOT_IMPLEMENTED) */; /* pmios_device_irq_enable() */
}

#endif /* #if (DSL_PMI_HAVE_PCIE_MODE == 1) */

