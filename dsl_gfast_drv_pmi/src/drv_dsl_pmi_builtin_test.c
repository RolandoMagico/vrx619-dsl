/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/


/** \file
   Phy Management Interface (PMI) Driver - built-in test function.
*/

#include "ifx_types.h"

#include "drv_dsl_pmi_config.h"
#include "drv_dsl_pmi_osmap.h"
#include "drv_dsl_pmi_debug.h"
#include "drv_dsl_pmi_error.h"

#include "drv_dsl_pmi_interface.h"
#include "drv_dsl_pmi_dev_access.h"
#include "drv_dsl_pmi_api.h"
#include "drv_dsl_pmi_builtin_test.h"


#ifdef PMI_STATIC
#undef PMI_STATIC
#endif

#ifdef PMI_DEBUG
#define PMI_STATIC
#else
#define PMI_STATIC	static
#endif


#define PMI_ACC_TYPE_MASK_WR		0x0000000F
#define PMI_ACC_TYPE_MASK_RD		0x000000F0
#define PMI_ACC_TYPE_MASK_CHECK		0x00000F00
#define PMI_ACC_TYPE_MASK_PATTERN	0x000F0000

#define PMI_WRVAL_SET(PATTERN, PATTERN_INVERS, PAT_INC, INC_CNT) \
		((PAT_INC) == DSL_PMI_IOCTL_TCNTRL_PATTERN_INIT) ? \
			(PATTERN) : (((PAT_INC) == DSL_PMI_IOCTL_TCNTRL_PATTERN_INC) ? ((PATTERN) + (INC_CNT)) : (PATTERN_INVERS))

/* Orion PSS Address Range ICCM0
   Range: 0x00300000 - 0x0031FFFF, Size:  0x00020000 (128k) */
#define PMI_MEM_300000_ICCM0	{0x00300000, 0x00020000, (PMI_MEM_ACC_RD | PMI_MEM_ACC_WR), "ICCM0"}

/* Orion PSS Address Range Boot ROM
   Range: 0x00402000 - 0x00401FFF, Size:  0x00002000 (8k) */
#define PMI_MEM_402000_BOOTROM	{0x00400000, 0x00002000, (PMI_MEM_ACC_RD), "BOOTROM"}

/* Orion PSS Address Range OCM
   Range: 0x00410000 - 0x0045BFFF, Size:  0x0004C000 (304k) */
#define PMI_MEM_410000_OCM	{0x00410000, 0x0004C000, (PMI_MEM_ACC_RD | PMI_MEM_ACC_WR), "OCM"}

/* Orion PSS Address Range OCM Page Swap
   Range: 0x00470000 - 0x004BBFFF, Size:  0x0004C000 (304k) */
#define PMI_MEM_470000_OCM_PS	{0x00470000, 0x0004C000, 0x0, "OCM_PS"}

/* Orion PSS Address Range IPTC ReTx buffer
   Range: 0x00600000 - 0x0064FFFF, Size:  0x00050000 */
#define PMI_MEM_600000_IPTC_RETX	{0x00600000, 0x00050000, 0x0, "IPTC ReTx"}

/* Orion PSS Address Range IPTC CMEM
   Range: 0x00660000 - 0x00679FFF, Size:  0x0001A000 */
#define PMI_MEM_660000_IPTC_CMEM	{0x00660000, 0x0001A000, 0x0, "IPTC CMEM"}

/* Orion PSS Address Range IPTC DTB buffer
   Range: 0x00680000 - 0x00687FFF, Size:  0x00008000 */
#define PMI_MEM_680000_IPTC_DTB		{0x00680000, 0x00008000, 0x0, "IPTC DTB"}

/* Orion PSS Address Range IPTC Insert buffer
   Range: 0x00690000 - 0x0069FFFF, Size:  0x00010000 */
#define PMI_MEM_690000_IPTC_INSERT	{0x00690000, 0x00010000, 0x0, "IPTC Insert"}

/* Orion PSS Address Range ICCM1
   Range: 0x00700000 - 0x0071FFFF, Size:  0x00020000 (128k) */
#define PMI_MEM_700000_ICCM1	{0x00700000, 0x00020000, (PMI_MEM_ACC_RD | PMI_MEM_ACC_WR), "ICCM1"}

/* Orion PSS Address Range DCCM1
   Range: 0x00800000 - 0x00813FFF, Size:  0x00014000 (128k) */
#define PMI_MEM_800000_DCCM1	{0x00800000, 0x00014000, (PMI_MEM_ACC_RD | PMI_MEM_ACC_WR), "DCCM1"}

/* Orion PSS Address Range DCCM0
   Range: 0x00900000 - 0x00913FFF, Size:  0x00014000 (128k) */
#define PMI_MEM_900000_DCCM0	{0x00900000, 0x00014000, (PMI_MEM_ACC_RD | PMI_MEM_ACC_WR), "DCCM0"}

/* Orion PSS Address Range CDP (Bank0 - Bank9, 2kb * 64 => 2048b/8* 64 = 16384 Byte (0x4000))
   Range: 0x00A50000 - 0x00A78000, Size:  0x00028000 */
#define PMI_MEM_A50000_CDP	{0x00A50000, 0x00028000, (PMI_MEM_ACC_RD | PMI_MEM_ACC_WR), "CDP B0-B9"}

/* Orion PSS Address Range CDP (Bank10, 1152kb * 64 => 1152b/8 * 64 = 9216 Byte (0x2400))
   Range: 0x00A78000 - 0x00A7A400, Size:  0x00002400 */
#define PMI_MEM_A78000_CDP	{0x00A78000, 0x00002400, (PMI_MEM_ACC_RD | PMI_MEM_ACC_WR), "CDP B10"}

/* Orion PSS Address Range CDP  (Bank11, 1152kb * 64, start at 0x4000 boarder)
   Range: 0x00A7C000 - 0x00A7E400, Size:  0x00002400 */
#define PMI_MEM_A7C000_CDP	{0x00A7C000, 0x00002400, (PMI_MEM_ACC_RD | PMI_MEM_ACC_WR), "CDP B11"}

/* Orion PSS Address Range PMD Memories
   Range: 0x00C00000 - 0x00CDFFFF, Size:  0x000E0000 */
#define PMI_MEM_C00000_PMD_MEM	{0x00C00000, 0x000E0000, 0x0, "PMD Mem"}

/* Orion PSS Address Range FIR Memories
   Range: 0x00CE0000 - 0x00CEFFFF, Size:  0x00010000 */
#define PMI_MEM_CE0000_FIR_MEM	{0x00CE0000, 0x00010000, 0x0, "FIR Mem"}

/* Orion PSS Address Range IIR Memories
   Range: 0x00CF0000 - 0x00CFFFFF, Size:  0x00010000 */
#define PMI_MEM_CF0000_IIR_MEM	{0x00CF0000, 0x00010000, 0x0, "IIR Mem"}

#define PMI_MEM_FFFFFF_LAST	{0xFFFFFFFF, 0x00000000, 0x0, "Last - termination"}

#if (DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS == 1)

int pmi_test_mem_table_cnt = -1;
struct pmi_mem_entry_s pmi_test_mem_table[] =
{
	/*  0 */ PMI_MEM_300000_ICCM0,
	/*  1 */ PMI_MEM_402000_BOOTROM,
	/*  2 */ PMI_MEM_410000_OCM,
	/*  3 */ PMI_MEM_470000_OCM_PS,
	/*  4 */ PMI_MEM_600000_IPTC_RETX,
	/*  5 */ PMI_MEM_660000_IPTC_CMEM,
	/*  6 */ PMI_MEM_680000_IPTC_DTB,
	/*  7 */ PMI_MEM_690000_IPTC_INSERT,
	/*  8 */ PMI_MEM_700000_ICCM1,
	/*  9 */ PMI_MEM_800000_DCCM1,
	/* 10 */ PMI_MEM_900000_DCCM0,
	/* 11 */ PMI_MEM_A50000_CDP,
	/* 12 */ PMI_MEM_A78000_CDP,
	/* 13 */ PMI_MEM_A7C000_CDP,
	/* 14 */ PMI_MEM_C00000_PMD_MEM,
	/* 15 */ PMI_MEM_CE0000_FIR_MEM,
	/* 16 */ PMI_MEM_CF0000_IIR_MEM,
	/* 17 */ PMI_MEM_FFFFFF_LAST
};

PMI_STATIC IFX_int_t pmi_access_block_autoinc(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t test_addr24,
	IFX_uint32_t test_cnt32,
	IFX_uint32_t pattern,
	IFX_uint_t test_cntrl)
{
	IFX_int_t retval = IFX_SUCCESS, retval_data = IFX_SUCCESS;
	IFX_boolean_t no_break = (test_cntrl & (DSL_PMI_IOCTL_TCNTRL_NO_BREAK << 8)) ? IFX_TRUE : IFX_FALSE;
	IFX_boolean_t no_val_break = (test_cntrl & (DSL_PMI_IOCTL_TCNTRL_NO_BREAK_ON_VALUE_ERR << 8)) ? IFX_TRUE : IFX_FALSE;
	IFX_uint32_t i, pat[2], pat_cntrl = (test_cntrl >> 16) & 0x0000000F;
	IFX_uint32_t regval = 0;

	pat[0] = pattern;
	pat[1] = ~pattern;

	switch (test_cntrl & (PMI_ACC_TYPE_MASK_WR | PMI_ACC_TYPE_MASK_RD))
	{
		/* Write: PCI - Read: NONE (init) */
		case (DSL_PMI_IOCTL_TCNTRL_ACC_PCI):
		{
			IFX_uint32_t val;

			for (i = 0; i < test_cnt32; i++)
			{
				val = PMI_WRVAL_SET(pattern, pat[i & 0x1], pat_cntrl, i);
				if ((retval = dsl_pmi_devmem24_write32(
						p_device, test_addr24 + i * 4,
						PMI_DRV_APR_IDX_CTRL_USR, 1, &val)) != IFX_SUCCESS)
				{
					PMI_USR_ERR(PMI,
						("PMI[%02d]: ERROR WR(PCI) - DestAddr = 0x%08X." PMI_CRLF,
						DRV_PMI_DEVICE_NUM_GET(p_device), test_addr24 + i * 4));

					if (no_break == IFX_FALSE)
						break;
				}
			}
		}
		break;

		/* Write: NONE - Read: PCI */
		case (DSL_PMI_IOCTL_TCNTRL_ACC_PCI << 4):
		{
			IFX_uint32_t val;

			for (i = 0; i < test_cnt32; i++)
			{
				val = PMI_WRVAL_SET(pattern, pat[i & 0x1], pat_cntrl, i);
				if ((retval = dsl_pmi_devmem24_read32(
						p_device, test_addr24 + i * 4,
						PMI_DRV_APR_IDX_CTRL_USR, 1, &regval)) != IFX_SUCCESS)
				{
					PMI_USR_ERR(PMI,
						("PMI[%02d]: ERROR RD(PCI) - DestAddr = 0x%08X." PMI_CRLF,
						DRV_PMI_DEVICE_NUM_GET(p_device), test_addr24 + i * 4));

					if (no_break == IFX_FALSE)
						break;
				}
				else if (regval != val)
				{
					retval_data = PMI_ERR(RET_PMI_OP_FAILED);
					if (no_val_break == IFX_FALSE)
					{
						PMI_USR_ERR(PMI,
							("PMI[%02d]: ERROR DATA(PCI) - DestAddr[0x%08X]=0x%08X != 0x%08X." PMI_CRLF,
							DRV_PMI_DEVICE_NUM_GET(p_device), (test_addr24 + i * 4),
							regval, val));
						break;
					}
					else
					{
						PMI_USR_WRN(PMI,
							("PMI[%02d]: ERROR DATA(PCI) - DestAddr[0x%08X]=0x%08X != 0x%08X." PMI_CRLF,
							DRV_PMI_DEVICE_NUM_GET(p_device), (test_addr24 + i * 4),
							regval, val));
					}
				}
			}
		}
		break;

		/* Write: DBG - Read: NONE (init) */
		case (DSL_PMI_IOCTL_TCNTRL_ACC_DBG):
		{
			IFX_int_t pss_sel = DSL_PMI_G_CFG_TEST_PSS_SEL, tmp_ret;
			IFX_uint32_t val, test_pss_addr32 = drv_pmi_addr_dev24_to_pss(test_addr24);

			for (i = 0; i < test_cnt32; i++, test_pss_addr32 += 4)
			{
				val = PMI_WRVAL_SET(pattern, pat[i & 0x1], pat_cntrl, i);
				if ((tmp_ret = dsl_pmi_dev_mdidbg_wr(
						p_device, test_pss_addr32,
						DSL_PMI_IOCTL_DEBUG_MEM, pss_sel, 1, &val)) != 1 /* count */)
				{
					retval = tmp_ret;
					PMI_USR_ERR(PMI,
						("PMI[%02d]: ERROR WR(dbg) retval=%d - DestAddr = 0x%08X (PSSAddr = 0x%08X)." PMI_CRLF,
						DRV_PMI_DEVICE_NUM_GET(p_device), retval,
						test_addr24 + i * 4, test_pss_addr32));

					if (no_break == IFX_FALSE)
						break;
				}
			}
		}
		break;

		/* Write: NONE - Read: DBG */
		case (DSL_PMI_IOCTL_TCNTRL_ACC_DBG << 4):
		{
			IFX_int_t pss_sel = DSL_PMI_G_CFG_TEST_PSS_SEL, tmp_ret;
			IFX_uint32_t val, test_pss_addr32 = drv_pmi_addr_dev24_to_pss(test_addr24);

			for (i = 0; i < test_cnt32; i++, test_pss_addr32 += 4)
			{
				val = PMI_WRVAL_SET(pattern, pat[i & 0x1], pat_cntrl, i);
				if ((tmp_ret = dsl_pmi_dev_mdidbg_rd(
						p_device, test_pss_addr32,
						DSL_PMI_IOCTL_DEBUG_MEM, pss_sel, 1, &regval)) != 1 /* count */)
				{
					retval = tmp_ret;
					PMI_USR_ERR(PMI,
						("PMI[%02d]: ERROR RD(dbg) retval=%d - DestAddr = 0x%08X (PSSAddr = 0x%08X)." PMI_CRLF,
						DRV_PMI_DEVICE_NUM_GET(p_device), retval,
						test_addr24 + i * 4, test_pss_addr32));

					if (no_break == IFX_FALSE)
						break;
				}
				else if (regval != val)
				{
					retval_data = PMI_ERR(RET_PMI_OP_FAILED);
					if (no_val_break == IFX_FALSE)
					{
						PMI_USR_ERR(PMI,
							("PMI[%02d]: ERROR DATA(DBG) - DestAddr[0x%08X]=0x%08X != 0x%08X." PMI_CRLF,
							DRV_PMI_DEVICE_NUM_GET(p_device), (test_addr24 + i * 4),
							regval, val));
						break;
					}
					else
					{
						PMI_USR_WRN(PMI,
							("PMI[%02d]: ERROR DATA(DBG) - DestAddr[0x%08X]=0x%08X != 0x%08X." PMI_CRLF,
							DRV_PMI_DEVICE_NUM_GET(p_device), (test_addr24 + i * 4),
							regval, val));
					}
				}
			}
		}
		break;

		default:
			return IFX_ERROR;
	}

	retval = (no_break == IFX_TRUE) ? IFX_SUCCESS : retval;
	if (retval == IFX_SUCCESS)
		{retval = (no_val_break == IFX_TRUE) ? IFX_SUCCESS : retval_data;}

	return retval;
}

PMI_STATIC IFX_int_t pmi_test_block_autoinc(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t test_addr,
	IFX_uint32_t test_cnt32,
	IFX_uint32_t pattern,
	IFX_uint_t test_cntrl)
{
	IFX_int_t retval = IFX_SUCCESS;

	switch (test_cntrl & (PMI_ACC_TYPE_MASK_WR | PMI_ACC_TYPE_MASK_RD))
	{
		/* Write: PCIe - Read: PCIe */
		case (DSL_PMI_IOCTL_TCNTRL_ACC_PCI | (DSL_PMI_IOCTL_TCNTRL_ACC_PCI << 4)):
		/* Write: DBG - Read: PCIe */
		case (DSL_PMI_IOCTL_TCNTRL_ACC_DBG | (DSL_PMI_IOCTL_TCNTRL_ACC_PCI << 4)):
		/* Write: PCIe - Read: DBG */
		case (DSL_PMI_IOCTL_TCNTRL_ACC_PCI | (DSL_PMI_IOCTL_TCNTRL_ACC_DBG << 4)):
		/* Write: DBG - Read: DBG */
		case (DSL_PMI_IOCTL_TCNTRL_ACC_DBG | (DSL_PMI_IOCTL_TCNTRL_ACC_DBG << 4)):
			if ((retval = pmi_access_block_autoinc(
				p_device, test_addr, test_cnt32, pattern,
				test_cntrl & ~PMI_ACC_TYPE_MASK_RD)) == IFX_SUCCESS)
			{
				retval = pmi_access_block_autoinc(
					p_device, test_addr, test_cnt32, pattern,
					test_cntrl & ~PMI_ACC_TYPE_MASK_WR);
			}
			break;

		default:
			return IFX_ERROR;
	}
	return retval;
}

PMI_STATIC IFX_int_t pmi_test_block_autoinc_toggle(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t test_addr,
	IFX_uint32_t test_cnt32,
	IFX_uint32_t pattern,
	IFX_uint_t test_cntrl)
{
	return PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
}

PMI_STATIC IFX_int_t pmi_test_block_single(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t test_addr,
	IFX_uint32_t test_cnt32,
	IFX_uint32_t pattern,
	IFX_uint_t test_cntrl)
{
	return PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
}

PMI_STATIC IFX_int_t pmi_test_range(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t test_addr,
	IFX_uint32_t test_size,
	IFX_uint32_t pattern,
	IFX_uint_t acc_mode,
	IFX_uint_t test_cntrl)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint32_t test_cnt32 = test_size/sizeof(IFX_uint32_t), pat_cntrl = (test_cntrl >> 16) & 0x0000000F;

	if ((pat_cntrl != DSL_PMI_IOCTL_TCNTRL_PATTERN_INIT) &&
	    (pat_cntrl != DSL_PMI_IOCTL_TCNTRL_PATTERN_INC))
	{
		if (pattern == 0)
			{pattern = DSL_PMI_IOCTL_TCNTRL_PATTERN_DEF;}
	}

	switch (acc_mode)
	{
	case DSL_PMI_IOCTL_TMODE_RANGE_WR_RD:
		retval = pmi_test_block_autoinc(
			p_device, test_addr, test_cnt32, pattern, test_cntrl);
		break;
	case DSL_PMI_IOCTL_TMODE_RANGE_WR_RD_TOGGLE:
		retval = pmi_test_block_autoinc_toggle(
			p_device, test_addr, test_cnt32, pattern, test_cntrl);
		break;
	case DSL_PMI_IOCTL_TMODE_RANGE_SINGLE:
		retval = pmi_test_block_single(
			p_device, test_addr, test_cnt32, pattern, test_cntrl);
		break;
	default:
		return IFX_ERROR;
	}

	return retval;
}


static IFX_int_t pmi_test_builtin_mem_show(
	struct dsl_pmi_dev_context_s *p_device)
{
	IFX_int_t cnt = 0, mem_mask = 0;
	struct pmi_mem_entry_s *p_entry;

	PMI_USR_DBG(PMI, PMI_PRN_HIGH,
		("PMI[%02d]: PMI built-in test - memory blocks." PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device)));
	PMI_USR_DBG(PMI, PMI_PRN_HIGH,
		("\t        address    size            w/r." PMI_CRLF));
	p_entry = &pmi_test_mem_table[0];
	while (p_entry->mem_addr != 0xFFFFFFFF)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("\t[%02d]: 0x%08X 0x%06X (%6d) %c/%c  %s" PMI_CRLF,
			cnt, p_entry->mem_addr, p_entry->mem_size, p_entry->mem_size,
			(p_entry->mem_ctrl & PMI_MEM_ACC_WR) ? 'w' : '-',
			(p_entry->mem_ctrl & PMI_MEM_ACC_RD) ? 'r' : '-',
			p_entry->p_descr));

		mem_mask |= (0x1 << cnt);
		cnt++;
		p_entry++;
	}
	pmi_test_mem_table_cnt = cnt;

	PMI_USR_DBG(PMI, PMI_PRN_HIGH,
		("\t==> n_blocks=%d, sel_mask=0x%08X" PMI_CRLF, cnt, mem_mask));

	return IFX_SUCCESS;
}

static IFX_int_t pmi_test_control__range(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_test_control_s *p_test_control,
	const IFX_uint_t loop)
{
	IFX_int_t retval = IFX_SUCCESS, tcontrol = p_test_control->tcontrol;

	if (p_test_control->tmode & DSL_PMI_IOCTL_TMODE_RANGE_WR_RD)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("Loop[%3d] PMI[%02d]: MEM - StartAddr = 0x%08X, size = 0x%08X - WR(%s)/RD(%s) (Range, AutoInc)." PMI_CRLF,
			loop, DRV_PMI_DEVICE_NUM_GET(p_device),
			p_test_control->taddr, p_test_control->tsize_byte,
			((tcontrol & PMI_ACC_TYPE_MASK_WR) == DSL_PMI_IOCTL_TCNTRL_ACC_PCI) ? "PCI" :
				 (((tcontrol & PMI_ACC_TYPE_MASK_WR) == DSL_PMI_IOCTL_TCNTRL_ACC_DBG) ? "dbg" : "non"),
			((tcontrol & PMI_ACC_TYPE_MASK_RD) == (DSL_PMI_IOCTL_TCNTRL_ACC_PCI << 4)) ? "PCI" :
				 (((tcontrol & PMI_ACC_TYPE_MASK_RD) == (DSL_PMI_IOCTL_TCNTRL_ACC_DBG << 4)) ? "dbg" : "non")));
		if ((retval = pmi_test_range(
				p_device, p_test_control->taddr, p_test_control->tsize_byte,
				p_test_control->tpattern, DSL_PMI_IOCTL_TMODE_RANGE_WR_RD,
				tcontrol)) != IFX_SUCCESS)
			{return retval;}
	}
	if (p_test_control->tmode & DSL_PMI_IOCTL_TMODE_RANGE_WR_RD_TOGGLE)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("Loop[%3d] PMI[%02d]: MEM - StartAddr = 0x%08X, size = 0x%08X - %s (Range, Toggle)." PMI_CRLF,
			loop, DRV_PMI_DEVICE_NUM_GET(p_device),
			p_test_control->taddr, p_test_control->tsize_byte,
			(((tcontrol & PMI_ACC_TYPE_MASK_WR) == DSL_PMI_IOCTL_TCNTRL_ACC_PCI) ? "WR(PCI)/RD(dbg)" : "WR(dbg)/RD(PCI)")));
		if ((retval = pmi_test_range(
				p_device, p_test_control->taddr, p_test_control->tsize_byte,
				p_test_control->tpattern, DSL_PMI_IOCTL_TMODE_RANGE_WR_RD_TOGGLE,
				tcontrol)) != IFX_SUCCESS)
			{return retval;}
	}
	if (p_test_control->tmode & DSL_PMI_IOCTL_TMODE_RANGE_SINGLE)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("Loop[%3d] PMI[%02d]: MEM - StartAddr = 0x%08X, size = 0x%08X - WR(%s)/RD(%s) (Range, Single)." PMI_CRLF,
			loop, DRV_PMI_DEVICE_NUM_GET(p_device),
			p_test_control->taddr, p_test_control->tsize_byte,
			((tcontrol & PMI_ACC_TYPE_MASK_WR) == DSL_PMI_IOCTL_TCNTRL_ACC_PCI) ? "PCI" :
				 (((tcontrol & PMI_ACC_TYPE_MASK_WR) == DSL_PMI_IOCTL_TCNTRL_ACC_DBG) ? "DBG" : "NON"),
			((tcontrol & PMI_ACC_TYPE_MASK_RD) == (DSL_PMI_IOCTL_TCNTRL_ACC_PCI << 4)) ? "PCI" :
				 (((tcontrol & PMI_ACC_TYPE_MASK_RD) == (DSL_PMI_IOCTL_TCNTRL_ACC_DBG << 4)) ? "DBG" : "NON")));
		if ((retval = pmi_test_range(
				p_device, p_test_control->taddr, p_test_control->tsize_byte,
				p_test_control->tpattern, DSL_PMI_IOCTL_TMODE_RANGE_SINGLE,
				tcontrol)) != IFX_SUCCESS)
			{return retval;}
	}

	return retval;
}

static IFX_int_t pmi_test_control__builtin(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_test_control_s *p_test_control,
	const IFX_uint_t loop)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t i, mem_mask = 0;
	struct dsl_pmi_ioctl_dev_test_control_s t_tmp;
	struct pmi_mem_entry_s *p_entry;

	pmios_memcpy(&t_tmp, p_test_control, sizeof(struct dsl_pmi_ioctl_dev_test_control_s));
	/* t_tmp.tmode = DSL_PMI_IOCTL_TMODE_RANGE_WR_RD; */
	mem_mask = p_test_control->tselmask;
	for (i = 0; i < 32; i++)
	{
		if (mem_mask == 0)
			{continue;}
		if (!(mem_mask & (0x1 << i)))
			{continue;}
		if (i >= (sizeof(pmi_test_mem_table) / sizeof(struct pmi_mem_entry_s)))
			{break;}

		mem_mask &= ~(0x1 << i);
		p_entry = &pmi_test_mem_table[i];
		if (p_entry->mem_addr == 0xFFFFFFFF)
			{break;}
		if ((p_entry->mem_ctrl & PMI_MEM_ACC) != PMI_MEM_ACC)
			{continue;}	/* wr/rd access neccessary */

		t_tmp.taddr = p_entry->mem_addr;
		t_tmp.tsize_byte = p_entry->mem_size;
		if ((retval = pmi_test_control__range(
				p_device, &t_tmp, loop)) != IFX_SUCCESS)
			{return retval;}
	}

	return retval;
}
#endif	/* #if (DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS == 1) */

IFX_int_t drv_pmi_test_control(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_test_control_s *p_test_control)
{
#if (DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS == 1)
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t loop;

	if (p_test_control->tloops == 0)
		{p_test_control->tloops = 1;}

	if ((p_test_control->tmode & DSL_PMI_IOCTL_TMODE_RANGE) &&
	    (p_test_control->tsize_byte != 0))
	{
		for (loop = 0; loop < p_test_control->tloops; loop++)
		{
			if ((retval = pmi_test_control__range(
					p_device, p_test_control, loop)) != IFX_SUCCESS)
				{return retval;}
		}
	}

	if (p_test_control->tmode & DSL_PMI_IOCTL_TMODE_BUILTIN)
	{
		if (p_test_control->tselmask != 0)
		{
			if ((p_test_control->tmode & DSL_PMI_IOCTL_TMODE_RANGE) == 0)
			{
				/* no test mode set, use default one */
				p_test_control->tmode |= DSL_PMI_IOCTL_TMODE_RANGE_WR_RD;
			}
			for (loop = 0; loop < p_test_control->tloops; loop++)
			{
				if ((retval = pmi_test_control__builtin(
						p_device, p_test_control, loop)) != IFX_SUCCESS)
					{return retval;}
			}
		}
		else
		{
			(void)pmi_test_builtin_mem_show(p_device);
		}
	}

	return retval;

#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}


