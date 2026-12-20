/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Phy Management Interface (PMI) device access via the FTDI Interface.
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

#if (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1)
#	if (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1)
#		if (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BIT_ACC)
#			include "ftdi_vrx618.h"
#		elif (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BYTE_ACC)
#			include "dsl_spi_hyperion_if.h"
#		else
#			error "missing FTDI access mode"
#		endif
#	elif (DSL_PMI_SUPPORT_SPI_ACCESS_DIRECT == 1)
#		include "drv_dsl_pmi_linux_spi.h"
#	else
#		error "missing access type config"
#	endif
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


#define DRV_PMI_USE_SPI_SINGLE_READ	0
#define DRV_PMI_USE_SPI_SINGLE_WRITE	0


#if (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1)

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

#define DSL_PMI_FTDI_MAX_NUM_OF_IF	1

#if (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1)
#	if (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BIT_ACC)
	static struct ftdi_if_s *p_glb_ftdi_if[DSL_PMI_FTDI_MAX_NUM_OF_IF] = {IFX_NULL};
#	elif (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BYTE_ACC)
	struct dsl_spi_access_s *p_glb_spi_access_if[DSL_PMI_FTDI_MAX_NUM_OF_IF] = {IFX_NULL};
#	endif
#endif

inline static IFX_uint32_t pmi_spi_addr_calc(
	union pmi_addr_u vrx_addr,
	IFX_uint32_t dev_addr24)
{
	return vrx_addr.low32 + dev_addr24;
}

#if (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1)
#	if (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BIT_ACC)
#	define DSL_DRV_PMI_IF_DATA_SPI_FTDI_CHECK_EXIT(P_IF_DATA) \
		/*lint -e{717}*/ \
		do{ \
			if ((P_IF_DATA) == IFX_NULL) {return PMI_ERR(RET_PMI_NOINIT);} \
			if ((P_IF_DATA)->spi_if_data.p_ftdi_if == IFX_NULL) {return PMI_ERR(RET_PMI_NODEV);} \
			if ((P_IF_DATA)->spi_if_data.p_ftdi_if->p_handle == IFX_NULL) {return PMI_ERR(RET_PMI_CFG_NOINIT);} \
		}while (0)

#	elif (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BYTE_ACC)
#	define DSL_DRV_PMI_IF_DATA_SPI_FTDI_CHECK_EXIT(P_IF_DATA) \
		/*lint -e{717}*/ \
		do{ \
			if ((P_IF_DATA) == IFX_NULL) {return PMI_ERR(RET_PMI_NOINIT);} \
			if ((P_IF_DATA)->spi_if_data.p_spi_access_if == IFX_NULL) {return PMI_ERR(RET_PMI_NODEV);} \
			/* if ((P_IF_DATA)->spi_if_data.p_spi_access_if->ftdi_if->p_hdl == IFX_NULL) {return PMI_ERR(RET_PMI_CFG_NOINIT);} */ \
		}while (0)

#	endif
#endif

#if (DSL_PMI_SUPPORT_SPI_ACCESS_DIRECT == 1)
#define DSL_DRV_PMI_IF_DATA_SPI_DIRECT_CHECK_EXIT(P_IF_DATA) \
	/*lint -e{717}*/ \
	do{ \
		if ((P_IF_DATA) == IFX_NULL) {return PMI_ERR(RET_PMI_NOINIT);} \
		if ((P_IF_DATA)->spi_if_data.p_pmi_spi_dev == IFX_NULL) {return PMI_ERR(RET_PMI_NODEV);} \
		/* if ((P_IF_DATA)->spi_if_data.p_pmi_spi_dev->p_spi_dev == IFX_NULL) {return PMI_ERR(RET_PMI_CFG_NOINIT);} */ \
	}while (0)
#endif


PMI_STATIC IFX_int_t pmi_spi_single_write32(
	struct dsl_drv_pmi_if_data_s *p_if_data,
	IFX_uint32_t  addr32,
	IFX_uint32_t data32,
	IFX_uint_t *p_status_flag)
{
#if (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1)
	IFX_int_t retval = IFX_SUCCESS;

	DSL_DRV_PMI_IF_DATA_SPI_FTDI_CHECK_EXIT(p_if_data);

#	if (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BIT_ACC)
	if ((retval = ftdi_spi_single_write32(
			p_if_data->spi_if_data.p_ftdi_if->p_handle,
			addr32, data32, (unsigned char *)p_status_flag)) != 1)
#	elif (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BYTE_ACC)
	if ((retval = dsl_spi_single_write32(
			p_if_data->spi_if_data.p_spi_access_if,
			addr32, data32, (unsigned char *)p_status_flag)) != 1)
#	endif
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[xx]: pmi_spi_single_write32[--] - "
			"ftdi_spi_single_write32 failed (addr32= 0x%08X, data32=0x%08X, flags=0x%X)" PMI_CRLF,
			addr32, data32, *p_status_flag));
		return PMI_ERR(RET_PMI_OP_ACC_ERR);
	}

	return IFX_SUCCESS;

#elif (DSL_PMI_SUPPORT_SPI_ACCESS_DIRECT == 1)
	IFX_int_t retval = IFX_SUCCESS;

	DSL_DRV_PMI_IF_DATA_SPI_DIRECT_CHECK_EXIT(p_if_data);
	if ((retval = pmi_drv_spi_write32(
		p_if_data->spi_if_data.p_pmi_spi_dev, addr32, 1, &data32)) != IFX_SUCCESS)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[xx]: pmi_spi_single_write32[--] - "
			"pmi_drv_spi_write32 failed (addr32= 0x%08X, data32=0x%08X, flags=0x--)" PMI_CRLF,
			addr32, data32));
		return PMI_ERR(RET_PMI_OP_ACC_ERR);
	}

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

PMI_STATIC IFX_int_t pmi_spi_single_read32(
	struct dsl_drv_pmi_if_data_s *p_if_data,
	IFX_uint32_t  addr32,
	IFX_uint32_t *p_data32,
	IFX_uint_t *p_status_flag)
{
#if (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1)
	IFX_int_t retval = IFX_SUCCESS;

	DSL_DRV_PMI_IF_DATA_SPI_FTDI_CHECK_EXIT(p_if_data);

#	if (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BIT_ACC)
	if ((retval = ftdi_spi_single_read32(
			p_if_data->spi_if_data.p_ftdi_if->p_handle,
			addr32, p_data32, (unsigned char *)p_status_flag)) != 1)
#	elif (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BYTE_ACC)
	if ((retval = dsl_spi_single_read32(
			p_if_data->spi_if_data.p_spi_access_if,
			addr32, p_data32, (unsigned char *)p_status_flag)) != 1)
#	endif
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[xx]: pmi_spi_single_read32[--] - "
			"ftdi_spi_single_read32 failed (addr32= 0x%08X, flags=0x%X)" PMI_CRLF,
			addr32, *p_status_flag));
		return PMI_ERR(RET_PMI_OP_ACC_ERR);
	}

	return IFX_SUCCESS;

#elif (DSL_PMI_SUPPORT_SPI_ACCESS_DIRECT == 1)
	IFX_int_t retval = IFX_SUCCESS;

	DSL_DRV_PMI_IF_DATA_SPI_DIRECT_CHECK_EXIT(p_if_data);
	if ((retval = pmi_drv_spi_read32(
		p_if_data->spi_if_data.p_pmi_spi_dev, addr32, 1, p_data32)) != IFX_SUCCESS)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[xx]: pmi_spi_single_read32[--] - "
			"pmi_drv_spi_read32 failed (addr32= 0x%08X, flags=0x--)" PMI_CRLF,
			addr32));
		return PMI_ERR(RET_PMI_OP_ACC_ERR);
	}

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}


PMI_STATIC IFX_int_t pmi_spi_blk_write32(
	struct dsl_drv_pmi_if_data_s *p_if_data,
	IFX_uint32_t  addr32_wr,
	IFX_uint32_t *p_data32_wr,
	unsigned int cnt32,
	IFX_uint_t *p_status_flag)
{
#if (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1)
#define PMI_FTDI_SPI_MAX_BLOCK	0x40000

	IFX_int_t retval = IFX_SUCCESS;
	unsigned int remain_cnt32 = cnt32, curr_cnt32 = 0;

	DSL_DRV_PMI_IF_DATA_SPI_FTDI_CHECK_EXIT(p_if_data);

	while(remain_cnt32)
	{
		unsigned int tmp_cnt32 = (remain_cnt32 > PMI_FTDI_SPI_MAX_BLOCK) ?
			PMI_FTDI_SPI_MAX_BLOCK : remain_cnt32;

#		if (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BIT_ACC)
		if ((retval = ftdi_spi_blk_write32_check(
			p_if_data->spi_if_data.p_ftdi_if->p_handle,
			addr32_wr, &p_data32_wr[curr_cnt32],
			tmp_cnt32, (unsigned char *)p_status_flag)) != 0)
#		elif (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BYTE_ACC)
		if ((retval = dsl_spi_blk_write32(
			p_if_data->spi_if_data.p_spi_access_if,
			addr32_wr, tmp_cnt32, &p_data32_wr[curr_cnt32],
			(unsigned char *)p_status_flag)) != tmp_cnt32)
#		endif
		{
			return PMI_ERR(RET_PMI_OP_ACC_ERR);
		}
		/* pmios_sleep_ms(1); */
		remain_cnt32 -= tmp_cnt32;
		curr_cnt32 += tmp_cnt32;
	}

	return IFX_SUCCESS;

#elif (DSL_PMI_SUPPORT_SPI_ACCESS_DIRECT == 1)
	IFX_int_t retval = IFX_SUCCESS;

	DSL_DRV_PMI_IF_DATA_SPI_DIRECT_CHECK_EXIT(p_if_data);

	if ((retval = pmi_drv_spi_write32(
		p_if_data->spi_if_data.p_pmi_spi_dev,
		addr32_wr, cnt32, p_data32_wr)) != IFX_SUCCESS)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[xx]: pmi_spi_blk_write32[--] - "
			"pmi_drv_spi_write32 failed (addr32= 0x%08X, cnt32=0x%X, flags=0x--)" PMI_CRLF,
			addr32_wr, cnt32));
		return PMI_ERR(RET_PMI_OP_ACC_ERR);
	}

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

PMI_STATIC IFX_int_t pmi_spi_blk_read32(
	struct dsl_drv_pmi_if_data_s *p_if_data,
	IFX_uint32_t  addr32,
	IFX_uint32_t *p_data32,
	unsigned int cnt32,
	IFX_uint_t *p_status_flag)
{
#if (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1)
	IFX_int_t retval = IFX_SUCCESS;

	DSL_DRV_PMI_IF_DATA_SPI_FTDI_CHECK_EXIT(p_if_data);

#	if (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BIT_ACC)
	if ((retval = ftdi_spi_blk_read32(
		p_if_data->spi_if_data.p_ftdi_if->p_handle,
		addr32, p_data32, cnt32, (unsigned char *)p_status_flag)) <= 0)
#	elif (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BYTE_ACC)
	if ((retval = dsl_spi_blk_read32(
		p_if_data->spi_if_data.p_spi_access_if,
		addr32, cnt32, p_data32, (unsigned char *)p_status_flag)) <= 0)
#	endif
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[xx]: pmi_spi_blk_read32[--] - "
			"ftdi_spi_blk_read32[%d] failed (addr32= 0x%08X, cnt32=0x%X, flags=0x%X)" PMI_CRLF,
			addr32, cnt32, *p_status_flag));
		return PMI_ERR(RET_PMI_OP_ACC_ERR);
	}

	return IFX_SUCCESS;

#elif (DSL_PMI_SUPPORT_SPI_ACCESS_DIRECT == 1)

	IFX_int_t retval = IFX_SUCCESS;

	DSL_DRV_PMI_IF_DATA_SPI_DIRECT_CHECK_EXIT(p_if_data);

	if ((retval = pmi_drv_spi_read32(
		p_if_data->spi_if_data.p_pmi_spi_dev,
		addr32, cnt32, p_data32)) != IFX_SUCCESS)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[xx]: pmi_spi_blk_read32[--] - "
			"pmi_drv_spi_read32 failed (addr32= 0x%08X, cnt32=0x%X flags=0x--)" PMI_CRLF,
			addr32, cnt32));
		return PMI_ERR(RET_PMI_OP_ACC_ERR);
	}

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

PMI_STATIC IFX_int_t pmi_dev_reg_info_to_addr_spi(
	struct dsl_pmi_dev_context_s *p_device,
	enum dsl_pmi_device_reg_type_e e_reg_type,
	IFX_uint_t reg_idx,
	IFX_uint32_t *p_spi_addr)
{
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);
	struct pmi_dev_reg_info_s *p_reg_info = IFX_NULL;

	if ((e_reg_type < DSL_PMI_IOCTL_DEV_REG_TYPE_FIRST) ||
            (e_reg_type > DSL_PMI_IOCTL_DEV_REG_TYPE_LAST))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dev_reg_info_to_spi_addr[--] - e_reg_type=%d invalid" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), e_reg_type));
		return PMI_ERR(RET_PMI_OP_USER_ARGS);
	}
	p_reg_info = &p_if_data->reg_info[e_reg_type];
	if (reg_idx >= (IFX_uint_t)p_reg_info->reg_idx_last)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dev_reg_info_to_spi_addr[%d](%s) - reg_idx=%d invalid (max=%d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), e_reg_type, p_pmi_regtype_names[e_reg_type],
			reg_idx, p_reg_info->reg_idx_last -1));
		return PMI_ERR(RET_PMI_OP_USER_ARGS);
	}

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dev_reg_info_to_spi_addr[%d](%s) - reg_idx=%d, bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device),
			e_reg_type, p_pmi_regtype_names[e_reg_type], reg_idx));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}

	*p_spi_addr =  pmi_spi_addr_calc(
		DRV_PMI_IF_DATA_VIRT_ADDR_U(p_if_data),
		p_reg_info->reg_base_addr24 + (reg_idx * sizeof(IFX_uint32_t)));

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t pmi_dev_addr24_to_addr_spi(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	IFX_uint32_t *p_spi_addr)
{
	struct dsl_drv_pmi_if_data_s *p_if_data = DSL_PMI_DEV_IF_DATA_GET(p_device);

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dev_addr24_to_addr_spi[0x%08X] - bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), dev_addr24));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}

	*p_spi_addr =  pmi_spi_addr_calc(
		DRV_PMI_IF_DATA_VIRT_ADDR_U(p_if_data), dev_addr24);

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t pmi_dev_spi_read32(
	struct dsl_drv_pmi_if_data_s *p_if_data,
	const IFX_uint32_t spi_addr,
	const IFX_uint_t rd_size_byte,
	IFX_uint8_t *p_data)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t status_flag = 0;
	IFX_uint32_t *p_data32 = (IFX_uint32_t *)p_data;

	if ((spi_addr & 0x3) || (rd_size_byte & 0x3) || (((IFX_uintptr_t)p_data) & 0x3))
	{
		PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_HIGH,
			("PMI[xx]: pmi_dev_spi_read32[--] - spi_addr=0x%08X, rd_size_byte=0x%X, p_data=0x%08lX - unaligend" PMI_CRLF,
				spi_addr, rd_size_byte, (IFX_uintptr_t)p_data));
	}

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[xx]: pmi_dev_spi_read32[--] - spi_addr=0x%08X, rd_size_byte=0x%X" PMI_CRLF,
			spi_addr, rd_size_byte));

#if (DRV_PMI_USE_SPI_SINGLE_READ == 1)
	{
		IFX_uint_t i, cnt32 = rd_size_byte / sizeof(IFX_uint32_t);
		for (i = 0; i < cnt32; i++)
		{
			if ((retval = pmi_spi_single_read32(
					p_if_data, spi_addr + (i * sizeof(IFX_uint32_t)),
					&p_data32[i], &status_flag)) != IFX_SUCCESS)
			{

				PMI_INT_ERR(PMI_PCIE_ACC,
					("PMI[xx]: pmi_dev_spi_read32[--] - "
					"pmi_ftdi_spi_single_read32[%d] failed (retval=%d, flags=0x%X)" PMI_CRLF,
					i, retval, status_flag));
				return retval;
			}
		}
	}
#else
	if ((retval = pmi_spi_blk_read32(
		p_if_data, spi_addr, p_data32,
		(rd_size_byte / sizeof(IFX_uint32_t)), &status_flag)) != IFX_SUCCESS)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[xx]: pmi_dev_spi_read32[--] - spi_mem_read32 failed (retval=%d, flags=0x%X)" PMI_CRLF,
			retval, status_flag));
		return retval;
	}
#endif

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t pmi_dev_spi_write32(
	struct dsl_drv_pmi_if_data_s *p_if_data,
	const IFX_uint32_t spi_addr,
	const IFX_uint_t wr_size_byte,
	IFX_uint8_t *p_data)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t status_flag = 0;
	IFX_uint32_t *p_data32 = (IFX_uint32_t *)p_data;

	if ((spi_addr & 0x3) || (wr_size_byte & 0x3) || (((IFX_uintptr_t)p_data) & 0x3))
	{
		PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_HIGH,
			("PMI[xx]: pmi_dev_spi_write32 - spi_addr=0x%08X, wr_size_byte=0x%X, p_data=0x%08lX - unaligend" PMI_CRLF,
				spi_addr, wr_size_byte, (IFX_uintptr_t)p_data));
	}
	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[xx]: pmi_dev_spi_write32 - spi_addr=0x%08X, wr_size_byte=0x%X" PMI_CRLF,
			spi_addr, wr_size_byte));

#if (DRV_PMI_USE_SPI_SINGLE_WRITE == 1)
	{
		IFX_uint_t i, cnt32 = wr_size_byte / sizeof(IFX_uint32_t);
		for (i = 0; i < cnt32; i++)
		{
			if ((retval = pmi_spi_single_write32(
					p_if_data, spi_addr + (i * sizeof(IFX_uint32_t)),
					p_data32[i], &status_flag)) != IFX_SUCCESS)
			{
				PMI_INT_ERR(PMI_PCIE_ACC,
					("PMI[xx]: pmi_dev_spi_write32[--] - "
					"pmi_ftdi_spi_single_write32[%d] failed (flags=0x%X)" PMI_CRLF,
					i, status_flag));
				return retval;
			}
		}
	}
#else
	if ((retval = pmi_spi_blk_write32(
		p_if_data, spi_addr, p_data32,
		(wr_size_byte / sizeof(IFX_uint32_t)), &status_flag)) != IFX_SUCCESS)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[xx]: pmi_dev_spi_write32[--] - failed (flags=0x%X)" PMI_CRLF,
			status_flag));
		return retval;
	}
#endif /* (DRV_PMI_USE_SPI_SINGLE_WRITE == 1) */

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t pmi_dev_spi_read16(
	struct dsl_drv_pmi_if_data_s *p_if_data,
	const IFX_uint32_t spi_addr,
	const IFX_uint_t rd_size_byte,
	IFX_uint16_t *p_data16)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t i, status_flag = 0;
	IFX_uint32_t tmp_addr = spi_addr;
	union val_u32_to_u16 tmp;

	if ((spi_addr & 0x3) || (((IFX_ulong_t)p_data16) & 0x1))
	{
		PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_HIGH,
			("PMI[xx]: dev_spi_read16 - error, unaligned access "
				"(spi_addr=0x%08X, p_data=0x%08lX)" PMI_CRLF,
				spi_addr, (IFX_ulong_t)p_data16));
		return PMI_ERR(RET_PMI_OP_ACC_ERR);
	}
	if (rd_size_byte & 0x1)
	{
		PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_HIGH,
			("PMI[xx]: dev_spi_read16 - size 16bit unaligend "
			 "(spi_addr=0x%08X, rd_size_byte=0x%X)" PMI_CRLF,
			 spi_addr, rd_size_byte));
	}
	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[xx]: dev_spi_read16 - spi_addr=0x%08X, rd_size_byte=0x%X" PMI_CRLF,
			spi_addr, rd_size_byte));

	for (i = 0; i < (rd_size_byte / sizeof(IFX_uint32_t)); i++)
	{
#		if (DRV_PMI_USE_SPI_SINGLE_READ == 1)
		if ((retval = pmi_spi_single_read32(
			p_if_data, tmp_addr, &tmp.val32, &status_flag)) != IFX_SUCCESS)
#		else
		if ((retval = pmi_spi_blk_read32(
			p_if_data, tmp_addr, &tmp.val32, 1, &status_flag)) != IFX_SUCCESS)
#		endif
		{
			PMI_INT_ERR(PMI_PCIE_ACC,
				("PMI[xx]: dev_spi_read16[--] - spi_mem_read32[0x%08X] failed "
				 "(retval=%d, flags=0x%X)" PMI_CRLF,
				 tmp_addr, retval, status_flag));
			return retval;
		}
		p_data16[i * 2] = tmp.val16.low16;
		p_data16[(i * 2) + 1] = tmp.val16.high16;
		PMI_INT_DBG(PMI_REG, PMI_PRN_LOW, ("   [0x%08X] = 0x%04X  0x%04X" PMI_CRLF,
			spi_addr, tmp.val16.low16, tmp.val16.high16));
		tmp_addr += 4;
	}
	if (rd_size_byte % sizeof(IFX_uint32_t))
	{
		const char *p_pad_str = IFX_NULL;
#		if (DRV_PMI_USE_SPI_SINGLE_READ == 1)
		if ((retval = pmi_spi_single_read32(
			p_if_data, tmp_addr, &tmp.val32, &status_flag)) != IFX_SUCCESS)
#		else
		if ((retval = pmi_spi_blk_read32(
			p_if_data, tmp_addr, &tmp.val32, 1, &status_flag)) != IFX_SUCCESS)
#		endif
		{
			PMI_INT_ERR(PMI_PCIE_ACC,
				("PMI[xx]: dev_spi_read16[--] - spi_mem_read32[0x%08X] failed "
				 "(retval=%d, flags=0x%X)" PMI_CRLF,
				 tmp_addr, retval, status_flag));
			return retval;
		}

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
		PMI_INT_DBG(PMI_REG, PMI_PRN_LOW, ("   [0x%08X] = 0x%04X  0x%04X (PAD: %s)" PMI_CRLF,
			tmp_addr, tmp.val16.low16, tmp.val16.high16, p_pad_str));
	}

	return IFX_SUCCESS;
}


/* ToDo - optimize speed
   Use tmp buffer for swap --> use single block write command
*/
PMI_STATIC IFX_int_t pmi_dev_spi_write16(
	struct dsl_drv_pmi_if_data_s *p_if_data,
	const IFX_uint32_t spi_addr,
	const IFX_uint_t wr_size_byte,
	const IFX_uint16_t *p_data16)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t i, status_flag = 0;
	IFX_uint32_t tmp_addr = spi_addr;
	union val_u32_to_u16 tmp;

	if ((spi_addr & 0x3) || (((IFX_ulong_t)p_data16) & 0x1))
	{
		PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_HIGH,
			("PMI[xx]: dev_spi_write16 - error, unaligned access "
				"(spi_addr=0x%08X, p_data=0x%08lX)" PMI_CRLF,
				spi_addr, (IFX_ulong_t)p_data16));
		return PMI_ERR(RET_PMI_OP_ACC_ERR);
	}
	if (wr_size_byte & 0x1)
	{
		PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_HIGH,
			("PMI[xx]: dev_spi_write16 - size 16bit unaligend "
			 "(spi_addr=0x%08X, wr_size_byte=0x%X)" PMI_CRLF,
			 spi_addr, wr_size_byte));
	}

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[xx]: dev_spi_write16 - spi_addr=0x%08X, wr_size_byte=0x%X" PMI_CRLF,
			spi_addr, wr_size_byte));

	for (i = 0; i < (wr_size_byte / sizeof(IFX_uint32_t)); i++)
	{
		tmp.val16.low16 = p_data16[i * 2];
		tmp.val16.high16 = p_data16[(i * 2) + 1];
		PMI_INT_DBG(PMI_REG, PMI_PRN_LOW, ("   [0x%08X] = 0x%04X  0x%04X" PMI_CRLF,
			tmp_addr, tmp.val16.low16, tmp.val16.high16));

#		if (DRV_PMI_USE_SPI_SINGLE_WRITE == 1)
		if ((retval = pmi_spi_single_write32(
			p_if_data, tmp_addr, tmp.val32, &status_flag)) != IFX_SUCCESS)
#		else
		if ((retval = pmi_spi_blk_write32(
			p_if_data, tmp_addr, &tmp.val32, 1, &status_flag)) != IFX_SUCCESS)
#		endif
		{
			PMI_INT_ERR(PMI_PCIE_ACC,
				("PMI[xx]: dev_spi_write16[--] - spi_mem_write32[0x%08X] failed "
				 "(status=0x%X, ret=%d)" PMI_CRLF,
				 tmp_addr, status_flag, retval));
			return retval;
		}
		tmp_addr += 4;
	}

	/* read modify write remaining bytes */
	if (wr_size_byte % sizeof(IFX_uint32_t))
	{
		const char *p_pad_str = IFX_NULL;
#		if (DRV_PMI_USE_SPI_SINGLE_READ == 1)
		if ((retval = pmi_spi_single_read32(
			p_if_data, tmp_addr, &tmp.val32, &status_flag)) != IFX_SUCCESS)
#		else
		if ((retval = pmi_spi_blk_read32(
			p_if_data, tmp_addr, &tmp.val32, 1, &status_flag)) != IFX_SUCCESS)
#		endif
		{
			PMI_INT_ERR(PMI_PCIE_ACC,
				("PMI[xx]: dev_spi_write16[--] - spi_mem_read32[0x%08X] failed "
				 "(retval=%d, flags=0x%X)" PMI_CRLF,
				 tmp_addr, retval, status_flag));
			return retval;
		}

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
		PMI_INT_DBG(PMI_REG, PMI_PRN_LOW, ("   [0x%08X] = 0x%04X  0x%04X (PAD: %s)" PMI_CRLF,
			tmp_addr, tmp.val16.low16, tmp.val16.high16, p_pad_str));
#		if (DRV_PMI_USE_SPI_SINGLE_WRITE == 1)
		if ((retval = pmi_spi_single_write32(
			p_if_data, tmp_addr, tmp.val32, &status_flag)) != IFX_SUCCESS)
#		else
		if ((retval = pmi_spi_blk_write32(
			p_if_data, tmp_addr, &tmp.val32, 1, &status_flag)) != IFX_SUCCESS)
#		endif
		{
			PMI_INT_ERR(PMI_PCIE_ACC,
				("PMI[xx]: dev_spi_write16[--] - spi_mem_write32[0x%08X] failed "
				 "(status=0x%X, ret=%d)" PMI_CRLF,
				 tmp_addr, status_flag, retval));
			return retval;
		}
	}

	return IFX_SUCCESS;
}


/*
   Write to a Device Register.
*/
PMI_STATIC IFX_int_t pmi_dev_spi_reg_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_drv_pmi_if_data_s *p_if_data,
	enum dsl_pmi_device_reg_type_e e_reg_type,
	IFX_uint_t reg_idx,
	IFX_uint32_t regval)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint32_t spi_addr;

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[%02d]: dev_spi_reg_set[%d](%s) - reg_idx[%02d]=0x%08X" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), e_reg_type, p_pmi_regtype_names[e_reg_type],
		reg_idx, regval));

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dev_spi_reg_set[%d](%s) - reg_idx=%d, bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device),
			e_reg_type, p_pmi_regtype_names[e_reg_type], reg_idx));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}

	if ((retval = pmi_dev_reg_info_to_addr_spi(p_device,
			e_reg_type, reg_idx, &spi_addr)) != IFX_SUCCESS)
		{return retval;}

	retval = pmi_dev_spi_write32(p_if_data,
		spi_addr, sizeof(dsl_pmi_reg32_t), (IFX_uint8_t *)&regval);

	return retval;
}

/*
   Read a Device Register
*/
PMI_STATIC IFX_int_t pmi_dev_spi_reg_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_drv_pmi_if_data_s *p_if_data,
	enum dsl_pmi_device_reg_type_e e_reg_type,
	IFX_uint_t reg_idx,
	IFX_uint32_t *p_regval)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint32_t spi_addr, regval = 0xDEADBEEF;

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dev_spi_reg_get[%d](%s) - reg_idx=%d, bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device),
			e_reg_type, p_pmi_regtype_names[e_reg_type], reg_idx));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}

	if ((retval = pmi_dev_reg_info_to_addr_spi(p_device,
			e_reg_type, reg_idx, &spi_addr)) != IFX_SUCCESS)
		{return retval;}

	retval = pmi_dev_spi_read32(p_if_data,
		spi_addr, sizeof(IFX_uint32_t), (IFX_uint8_t *)&regval);

	*p_regval = regval;

	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[%02d]: dev_spi_reg_get[%d](%s) - reg_idx[%02d]=0x%08X" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), e_reg_type, p_pmi_regtype_names[e_reg_type],
		reg_idx, regval));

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
PMI_STATIC IFX_int_t pmi_dev_spi_mdidbg_poll_data(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_drv_pmi_if_data_s *p_if_data,
	IFX_uint32_t spi_addr,
	IFX_int_t dbg_pss1,
	IFX_uint32_t *p_data)
{
	IFX_uint32_t stat_off, rd_cnt;
	IFX_int_t retval, waitcnt = PMI_MDI_DBG_WAIT_MS / PMI_MDI_DBG_POLL_CYCLE_MS;
	dsl_pmi_reg32_t tmp[2];

	if (dbg_pss1)
	{
		/* data_off = e_mdi_reg_me1_dbr_dat * sizeof(IFX_uint32_t); */
		stat_off = e_mdi_reg_me1_db_status * sizeof(IFX_uint32_t);
	}
	else
	{
		/* data_off = e_mdi_reg_me0_dbr_dat * sizeof(IFX_uint32_t); */
		stat_off = e_mdi_reg_me0_db_status * sizeof(IFX_uint32_t);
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
			if ((retval = pmi_dev_spi_read32(p_if_data,
					spi_addr + stat_off, rd_cnt,
					(IFX_uint8_t *)tmp)) != IFX_SUCCESS)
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


PMI_STATIC IFX_int_t pmi_dev_spi_mdidbg_master_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_drv_pmi_if_data_s *p_if_data,
	IFX_int_t sel_pss)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint32_t regval = PMI_HOST_REG_DBG_SEL_MEI;

	if ((retval = pmi_dev_spi_reg_set(p_device, p_if_data,
		e_dsl_pmi_reg_type_hostctrl, e_host_reg_me_dbg_sel,
		regval)) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI_PCIE_ACC,
			("mdi dbg rd[%02d] - debug master get - PSS[%02d] failed." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), sel_pss));
	}

	return retval;
}

PMI_STATIC IFX_int_t pmi_dev_spi_mdidbg_master_release(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_drv_pmi_if_data_s *p_if_data,
	IFX_int_t sel_pss)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint32_t regval = PMI_HOST_REG_DBG_SEL_JTAG;

	if ((retval = pmi_dev_spi_reg_set(p_device, p_if_data,
		e_dsl_pmi_reg_type_hostctrl, e_host_reg_me_dbg_sel, regval)) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI_PCIE_ACC,
			("mdi dbg rd[%02d] - debug master release - PSS[%02d] failed." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), sel_pss));
	}

	return retval;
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
PMI_STATIC IFX_int_t pmi_dev_spi_reset_act_pre(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_drv_pmi_if_data_s *p_if_data)
{
	IFX_int_t retval = IFX_SUCCESS, tmp;
	IFX_uint32_t reg_val;

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: pmi_dev_spi_reset_act_pre - bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}

	retval = dsl_pmi_device_stop(p_device, PMI_HOST_REG_START_STOP_STOP_ALL);

	reg_val = PMI_HOST_RESET_CHIP_RST_CTRL_PSS;
	tmp = pmi_dev_spi_reg_set(p_device, p_if_data,
		e_dsl_pmi_reg_type_reset, e_reset_reg_chip_rst_ctrl, reg_val);
	retval = (retval == IFX_SUCCESS) ? tmp : retval;
	pmios_sleep_ms(10);


	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
		{reg_val = PMI_HOST_RESET_CHIP_RST_CTRL_ABAR_EN;}
	else
		{reg_val = 0;}
	tmp = pmi_dev_spi_reg_set(p_device, p_if_data,
		e_dsl_pmi_reg_type_reset, e_reset_reg_chip_rst_ctrl, reg_val);
	retval = (retval == IFX_SUCCESS) ? tmp : retval;
	pmios_sleep_ms(10);

	return retval;
}


PMI_STATIC IFX_int_t pmi_dev_spi_reset_is_pending(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_drv_pmi_if_data_s *p_if_data)
{
	IFX_uint_t rst_reg[2] = {0xDEADBEAF, 0xDEADBEAF};

	(void)pmi_dev_spi_reg_get(p_device, p_if_data,
		e_dsl_pmi_reg_type_reset, e_reset_reg_chip_rst_ctrl, &rst_reg[0]);
	(void)pmi_dev_spi_reg_get(p_device, p_if_data,
		e_dsl_pmi_reg_type_reset, e_reset_reg_me_rst_ctrl, &rst_reg[1]);

	return (rst_reg[0] || rst_reg[1]) ? 1 : 0;
}

/*
   read the mailbox descriptor
*/
PMI_STATIC IFX_int_t pmi_dev_spi_mbox_descr_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_drv_pmi_if_data_s *p_if_data,
	IFX_uint32_t dev_addr24,
	unsigned short entry_type)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct pmi_dsl_fw_info_descr_s  entry_fw_info_descr;

	p_device->dev_if.fw_info.b_valid = 0;

	if ((retval = pmi_dev_spi_read16(p_if_data,
		dev_addr24, sizeof(struct pmi_dsl_fw_info_descr_s),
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

PMI_STATIC IFX_int_t pmi_dev_spi_osccfg_reg_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_drv_pmi_if_data_s *p_if_data,
	IFX_int_t b_clk_up)
{
	IFX_int_t retval;
	IFX_uint32_t regval = (b_clk_up == 1) ?
		DSL_PMI_G_CFG_OSCCFG : DSL_OMI_OSCCFG_DEF;
	IFX_uint32_t dev_addr24 = VRX618_CLK_REG_DEV_ADDR24 +
		(e_clk_reg_osccfg * sizeof(IFX_uint32_t));

	retval = pmi_dev_spi_write32(p_if_data,
		dev_addr24, sizeof(dsl_pmi_reg32_t), (IFX_uint8_t *)&regval);

	return retval;
}

/* Read and check the mailbox status (interrupt flag, H2D mailbox control)
*/
PMI_STATIC IFX_int_t pmi_dev_spi_h2d_fw_msg_status_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_drv_pmi_if_data_s *p_if_data,
	IFX_uint32_t spi_mbox_addr32,
	dsl_pmi_reg32_t *p_h2d_int_stat,
	struct pmi_dsl_fw_mbox_msg_ctrl_s *p_h2d_mbx_fw_hdr)
{
	IFX_int_t retval = IFX_SUCCESS;
	dsl_pmi_reg32_t h2d_int_stat = 0;
	IFX_uint16_t tmp[2];

	/*
	   check H2D interrupt status and H2D mailbox status
	*/
	if ((retval = pmi_dev_spi_reg_get(p_device, p_if_data,
			e_dsl_pmi_reg_type_hostctrl, e_host_reg_me_m2d_ints, &h2d_int_stat)) != IFX_SUCCESS)
		{return retval;}

	if ((retval = pmi_dev_spi_read16(p_if_data,
			spi_mbox_addr32, 4, (IFX_uint16_t *)&tmp)) != IFX_SUCCESS)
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
*/
PMI_STATIC IFX_int_t pmi_dev_spi_h2d_fw_msg_avail_set(
	struct dsl_drv_pmi_if_data_s *p_if_data,
	IFX_uint32_t spi_mbox_addr32)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct pmi_dsl_fw_mbox_msg_ctrl_s h2d_mbx_fw_hdr = {PMI_MBOX_CTRL_H2D_MSG_AVAIL,0};

	/* 1) H2D mailbox control */
	if ((retval = pmi_dev_spi_write16(p_if_data,
			spi_mbox_addr32, sizeof(struct pmi_dsl_fw_mbox_msg_ctrl_s),
			(IFX_uint16_t *)&h2d_mbx_fw_hdr)) != IFX_SUCCESS)
		{return retval;}

	/* 2) interrupt flag - not necessary.
	      The current concept says that the FW will poll the MBox control */

	return retval;
}

/* Clear the D2H Msg available flag
*/
PMI_STATIC IFX_int_t pmi_dev_spi_d2h_fw_msg_status_clear(
	struct dsl_drv_pmi_if_data_s *p_if_data,
	IFX_uint32_t spi_mbox_addr32,
	struct pmi_dev_msg_hdr_s *p_msg_hdr)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct pmi_dsl_fw_mbox_msg_ctrl_s h2d_mbx_fw_hdr = {0,0};
	struct pmi_dev_msg_hdr_s msg_hdr;

	/* 1) mark message as read (msg.hdr.cntrl[reserved] = 0xA */
	msg_hdr.msgid = p_msg_hdr->msgid;
	msg_hdr.cntrl = p_msg_hdr->cntrl;
	PMI_MSG_CNTRL_RESERV_SET(msg_hdr.cntrl, 0xA);
	(void)pmi_dev_spi_write16(p_if_data,
		spi_mbox_addr32 + sizeof(struct pmi_dsl_fw_mbox_msg_ctrl_s),
		4, (IFX_uint16_t *)&msg_hdr);

	/* 2) clear D2H mailbox control */
	if ((retval = pmi_dev_spi_write16(p_if_data,
			spi_mbox_addr32, sizeof(struct pmi_dsl_fw_mbox_msg_ctrl_s),
			(IFX_uint16_t *)&h2d_mbx_fw_hdr)) != IFX_SUCCESS)
		{return retval;}

	return retval;
}


#define DRV_PMI_FTDI_TODO	(-9999)

/*
   Read single 32 bit value from the device.
*/
IFX_int_t xxx_dsl_pmi_dev_raw_read32(
	IFX_uint32_t *p_vrx_addr,
	IFX_uint32_t *p_val32 DSL_PMI_DBG_VAR_SEP
	DSL_PMI_DBG_VAR_DECL(IFX_ulong_t, virt_addr))
{
#ifdef DRV_PMI_FTDI_TODO
	return DRV_PMI_FTDI_TODO;
#else
	return pmi_dev_pcie_read32(pcie_apr_addr, sizeof(IFX_uint32_t), (IFX_uint8_t *)p_val32
		DSL_PMI_DBG_VAR_SEP DSL_PMI_DBG_VAR_USE(virt_addr));
#endif
}

/*
   Write single 32 bit value to the device.
*/
IFX_int_t xxx_dsl_pmi_dev_raw_write32(
	IFX_uint32_t *p_vrx_addr,
	IFX_uint32_t val32 DSL_PMI_DBG_VAR_SEP
	DSL_PMI_DBG_VAR_DECL(IFX_ulong_t, virt_addr))
{
#ifdef DRV_PMI_FTDI_TODO
	return DRV_PMI_FTDI_TODO;
#else
	return pmi_dev_pcie_write32(pcie_apr_addr, sizeof(IFX_uint32_t), (IFX_uint8_t *)&val32
		DSL_PMI_DBG_VAR_SEP DSL_PMI_DBG_VAR_USE(virt_addr));
#endif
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
	return pmi_dev_spi_reg_set(
		p_device, p_device->dev_if.p_if_data, e_reg_type, reg_idx, regval);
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
	return pmi_dev_spi_reg_get(
		p_device, p_device->dev_if.p_if_data, e_reg_type , reg_idx, p_regval);
}

IFX_int_t xxx__dsl_pmi_devmem24_write16(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	IFX_uint_t apr_idx,
	IFX_uint_t count_16,
	IFX_uint16_t *p_data)
{
#ifdef DRV_PMI_FTDI_TODO
	return DRV_PMI_FTDI_TODO;
#else
#	error "dsl_pmi_devmem24_write16 - not used?"
#endif
}

IFX_int_t dsl_pmi_devmem24_read16(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	IFX_uint_t apr_idx,
	IFX_uint_t count_16,
	IFX_uint16_t *p_data)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint32_t spi_addr32 = 0;
	struct dsl_drv_pmi_if_data_s *p_if_data = p_device->dev_if.p_if_data;

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dsl_pmi_devmem24_read16[0x%08X] - bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), dev_addr24));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}
	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[%02d]: dsl_pmi_devmem24_read16 - dev_addr24=0x%08X, count_16=0x%X (APR=%d, not used)" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), dev_addr24, count_16, apr_idx));

	if ((retval = pmi_dev_addr24_to_addr_spi(p_device,
			dev_addr24, &spi_addr32)) != IFX_SUCCESS)
		{return retval;}
	retval = pmi_dev_spi_read16(p_if_data,
		spi_addr32, (count_16 * sizeof(IFX_uint16_t)), p_data);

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
	IFX_uint32_t spi_addr32 = 0;

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dsl_pmi_devmem24_write32[0x%08X] - bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), dev_addr24));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}
	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[%02d]: devmem24_write32 - dev_addr24=0x%08X, count_32=0x%X (APR=%d not used)" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), dev_addr24, count_32, apr_idx));

	if ((retval = pmi_dev_addr24_to_addr_spi(p_device,
			dev_addr24, &spi_addr32)) != IFX_SUCCESS)
		{return retval;}
	retval = pmi_dev_spi_write32(p_device->dev_if.p_if_data,
		spi_addr32, (count_32 * sizeof(IFX_uint32_t)), (IFX_uint8_t *)p_data);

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
	IFX_uint32_t spi_addr32 = 0;

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dsl_pmi_devmem24_read32[0x%08X] - bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), dev_addr24));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}
	PMI_INT_DBG(PMI_PCIE_ACC, PMI_PRN_LOW,
		("PMI[%02d]: devmem24_read32 - dev_addr24=0x%08X, count_32=0x%X (APR=%d SPI, not used)" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), dev_addr24, count_32, apr_idx));

	if ((retval = pmi_dev_addr24_to_addr_spi(p_device,
			dev_addr24, &spi_addr32)) != IFX_SUCCESS)
		{return retval;}
	retval = pmi_dev_spi_read32(p_device->dev_if.p_if_data,
		spi_addr32, (count_32 * sizeof(IFX_uint32_t)), (IFX_uint8_t *)p_data);

	return retval;
}

IFX_int_t dsl_pmi_devmem24_write32_io(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	IFX_uint_t apr_idx,
	IFX_uint_t count_32,
	IFX_uint32_t *p_data)
{
	PMI_INT_ERR(PMI_PCIE_ACC,
		("PMI[%02d]: dsl_pmi_devmem24_write32_io - not supported" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device)));
	return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
}

IFX_int_t dsl_pmi_devmem24_read32_io(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t dev_addr24,
	IFX_uint_t apr_idx,
	IFX_uint_t count_32,
	IFX_uint32_t *p_data)
{
	PMI_INT_ERR(PMI_PCIE_ACC,
		("PMI[%02d]: dsl_pmi_devmem24_read32_io - not supported" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device)));
	return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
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
	if (dsl_pmi_dev_reg_set(p_device,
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
	IFX_uint_t runstate = 0;
	IFX_uint32_t regval = 0;
	struct dsl_drv_pmi_if_data_s *p_if_data = p_device->dev_if.p_if_data;

	if ((retval = pmi_dev_spi_mdidbg_master_get(p_device, p_if_data, 0) != IFX_SUCCESS))
		{return retval;}

	if ((retval = pmi_dev_spi_reg_get(p_device, p_if_data,
			e_dsl_pmi_reg_type_mdi0, e_mdi_reg_me0_db_status,
			&regval)) != IFX_SUCCESS)
		{goto PMI_DEVICE_RUN_STATE_GET_EXIT;}
	if (regval & PMI_MDI_REG_ME_DB_STATUS__RUN)
		{runstate |= DSL_PMI_PSS_STATE_PSS0;}	/* PSS0 running */

	if ((retval = pmi_dev_spi_reg_get(p_device, p_if_data,
			e_dsl_pmi_reg_type_mdi1, e_mdi_reg_me1_db_status,
			&regval)) != IFX_SUCCESS)
		{goto PMI_DEVICE_RUN_STATE_GET_EXIT;}
	if (regval & PMI_MDI_REG_ME_DB_STATUS__RUN)
		{runstate |= DSL_PMI_PSS_STATE_PSS1;}	/* PSS1 running */

PMI_DEVICE_RUN_STATE_GET_EXIT:
	(void)pmi_dev_spi_mdidbg_master_release(p_device, p_if_data, 0);
	*p_runstate = (retval == IFX_SUCCESS) ? runstate : 0;

	return retval;
}

IFX_int_t dsl_pmi_device_detect(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_dev_interface_s *p_dev_if)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t wait_cnt = 2;
	IFX_uint_t sleep_cycle_time_ms = 10;
	IFX_uint_t regval = 0;
	struct dsl_drv_pmi_if_data_s *p_if_data = p_device->dev_if.p_if_data;

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dsl_pmi_device_detect - bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}

	regval = 0;
	while (wait_cnt > 0)
	{
		if ((retval = pmi_dev_spi_reg_get(p_device, p_if_data,
				e_dsl_pmi_reg_type_padctrl, e_padctrl_reg_chipcfg,
				&regval)) != IFX_SUCCESS)
			{return retval;}

		if (PMI_CHIPCFG_EFD_ISCOMP(regval))
			{break;}
		wait_cnt--;
		pmios_sleep_ms(sleep_cycle_time_ms);
	}
	if (!PMI_CHIPCFG_EFD_ISCOMP(regval))
	{
		if (pmi_dev_spi_reset_is_pending(p_device, p_if_data) == 0)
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

	if ((retval = pmi_dev_spi_reg_get(p_device, p_if_data,
			e_dsl_pmi_reg_type_efuse, e_efuse_reg_chipid,
			&regval)) != IFX_SUCCESS)
		{return retval;}

	switch (PMI_EFUSE_CHIPID_PNUM_GET(regval))
	{
	case PMI_EFUSE_REG_CHIPID__PNUM_VRX618:
	case PMI_EFUSE_REG_CHIPID__PNUM_VRX619:
		PMI_USR_ERR(PMI_PCIE_ACC,
			("pmi_device_detect[%02d] - VRX618 device (0x%X) not supported (reg_chipid=0x%08X)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), PMI_EFUSE_CHIPID_PNUM_GET(regval), regval));
		/* retval = PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED); for testing */
		break;
	case PMI_EFUSE_REG_CHIPID__PNUM_VNX201:
	case PMI_EFUSE_REG_CHIPID__PNUM_VNX101:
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
		case PMI_EFUSE_REG_CHIPID__PNUM_VNX201:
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

/*
   - disable / power down clocks
   - set reset pin
*/
IFX_int_t dsl_pmi_device_clock_cfg_set(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t apr_idx,
	IFX_int_t b_clk_up)
{
	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dsl_pmi_device_clock_cfg_set - bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}

	/* Workaround - clean-up callback functions */
	return pmi_dev_spi_osccfg_reg_set(p_device, p_device->dev_if.p_if_data, b_clk_up);
}

/*
   read the FW info block(s)
*/
IFX_int_t dsl_pmi_device_fw_info_read(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_int32_t pss_addr_fw_info_block)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t bytes_shift, bytes_read;
	IFX_uint32_t dev_addr24 = drv_pmi_addr_pss_to_dev24(pss_addr_fw_info_block);
	struct pmi_dsl_fw_info_hdr_s entry_hdr;
	struct dsl_drv_pmi_if_data_s *p_if_data = p_device->dev_if.p_if_data;

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dsl_pmi_device_fw_info_read - bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}

	bytes_shift = 0;
	bytes_read = 0;

	/* parse all FW info headers until End entry or max len reached */
	do
	{
		dev_addr24 += bytes_shift;
		if ((retval = pmi_dev_spi_read16(p_if_data,
			dev_addr24, sizeof(struct pmi_dsl_fw_info_hdr_s),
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
			if ((retval = pmi_dev_spi_mbox_descr_get(p_device, p_if_data,
					dev_addr24 + sizeof(struct pmi_dsl_fw_info_hdr_s),
					entry_hdr.entry_type)) != IFX_SUCCESS)
				{return retval;}
			break;
		}
		case PMI_DSL_FW_INFO_HDR_TYPE__DRR_MBOX:
#		if (DSL_PMI_SUPPORT_DRR_ACCESS == 1)
#			error "DRR feature not supported for FTDI|SPI|FLASH mode"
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
	IFX_uint32_t start_addr_pss;
	struct pmi_dsl_fw_info_s *p_fw_info = &p_device->dev_if.fw_info;
	struct pmi_dev_if_spi_s *p_dev_if_spi = &p_device->dev_if.dev_if_spi;

	if (!p_fw_info->b_valid)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: mbox_addr_set - FW info invalid" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_INTERNAL);
	}

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dsl_pmi_device_mbox_addr_set - bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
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

	p_dev_if_spi->fw_mbox__dev_addr24 =
		drv_pmi_addr_pss_to_dev24(start_addr_pss);
	p_dev_if_spi->fw_mbox_h2d__dev_addr24 =
		drv_pmi_addr_pss_to_dev24(p_fw_info->h2d_mb_addr_pss);
	p_dev_if_spi->fw_mbox_d2h__dev_addr24 =
		drv_pmi_addr_pss_to_dev24(p_fw_info->d2h_mb_addr_pss);
	if (p_fw_info->h2d_page_req_cntrl_addr_pss)
	{
		p_dev_if_spi->fw_page_req_cntrl_h2d__dev_addr24 =
			drv_pmi_addr_pss_to_dev24(p_fw_info->h2d_page_req_cntrl_addr_pss);
	}
	else
	{
		p_dev_if_spi->fw_page_req_cntrl_h2d__dev_addr24 = 0;
	}

	return IFX_SUCCESS;
}

/*
   release mailbox descriptor address
*/
IFX_int_t dsl_pmi_device_mbox_addr_release(
	struct dsl_pmi_dev_context_s *p_device)
{
	struct pmi_dsl_fw_info_s *p_fw_info = &p_device->dev_if.fw_info;
	struct pmi_dev_if_spi_s *p_dev_if_spi = &p_device->dev_if.dev_if_spi;

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dsl_pmi_device_mbox_addr_release - bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}

	p_fw_info->b_valid = 0;

	p_dev_if_spi->fw_mbox__dev_addr24 = 0;
	p_dev_if_spi->fw_page_req_cntrl_h2d__dev_addr24 = 0;
	p_dev_if_spi->fw_mbox_h2d__dev_addr24 = 0;
	p_dev_if_spi->fw_mbox_d2h__dev_addr24 = 0;

	return IFX_SUCCESS;
}

/*
   Get the pcie address of DRR
*/
IFX_int_t dsl_pmi_device_drr_addr_get(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint32_t *fw_drr_dev_apr_addr24)
{
#if (DSL_PMI_SUPPORT_DRR_ACCESS == 1)

#ifdef DRV_PMI_FTDI_TODO
	return DRV_PMI_FTDI_TODO;
#else
#	error "dsl_pmi_device_drr_addr_get - not supported"
	return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
#endif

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
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint32_t reg_val;
	struct dsl_drv_pmi_if_data_s *p_if_data = p_device->dev_if.p_if_data;

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dsl_pmi_device_reset - bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}

	if ( (DRV_PMI_DEVICE_STATE_GET(p_device) < e_dsl_pmi_device_cfg_state_dev_up) &&
	     (DRV_PMI_DEVICE_STATE_GET(p_device) >= e_dsl_pmi_device_cfg_state_dev_init) )
	{
		if (dsl_pmi_device_detect(p_device, &p_device->dev_if) == IFX_SUCCESS)
		{
			DRV_PMI_DEVICE_STATE_SET(p_device, e_dsl_pmi_device_cfg_state_dev_up);
		}
	}

	switch (e_rst_cmd)
	{
	case e_dsl_pmi_reset_activate:
		/*
		   - Pre-Action: stop DSP, reset ORION xBar
		   - power down clocks (callback)
		   - set chip soft-reset
		   - wait */
		(void)pmi_dev_spi_reset_act_pre(p_device, p_if_data);
		(void)dsl_pmi_device_clock_cfg_set(p_device, PMI_DRV_APR_IDX_CTRL_USR, 0);

		switch(p_device->dev_if.chip_type)
		{
		case PMI_EFUSE_REG_CHIPID__PNUM_VRX619:
		case PMI_EFUSE_REG_CHIPID__PNUM_VNX201:

			switch (p_device->dev_if.boot_mode)
			{
			case PMI_PADCTRL_REG_CHIPCFG__BTCFG_FLASH:
			case PMI_PADCTRL_REG_CHIPCFG__BTCFG_SPI:
				reg_val = PMI_HOST_RESET_CHIP_RST_CTRL_ALL_SPI;
				break;
			case PMI_PADCTRL_REG_CHIPCFG__BTCFG_PCIE:
			default:
				reg_val = PMI_HOST_RESET_CHIP_RST_CTRL_ALL;
				break;
			}

			if ((retval = pmi_dev_spi_reg_set(p_device, p_if_data,
				e_dsl_pmi_reg_type_reset, e_reset_reg_chip_rst_ctrl,
				reg_val)) == IFX_SUCCESS)
			{
				/* add wait time - from HW experts */
				pmios_sleep_ms(10);
				reg_val = PMI_HOST_RESET_ME_RST_CTRL_AHOST_IF;
				retval = pmi_dev_spi_reg_set(p_device, p_if_data,
					e_dsl_pmi_reg_type_reset, e_reset_reg_me_rst_ctrl,
					reg_val);
			}
			break;
		case PMI_EFUSE_REG_CHIPID__PNUM_VRX618:
		default:
			PMI_USR_ERR(PMI_PCIE_ACC,
				("PMI[%02d]: device reset activate - invalid device = 0x%08X." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), p_device->dev_if.chip_id_reg));
			return PMI_ERR(RET_PMI_INTERNAL);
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
		case PMI_EFUSE_REG_CHIPID__PNUM_VNX201:
			reg_val = 0;
			if ((retval = pmi_dev_spi_reg_set(p_device, p_if_data,
				e_dsl_pmi_reg_type_reset, e_reset_reg_chip_rst_ctrl,
				reg_val)) == IFX_SUCCESS)
			{
				reg_val = 0;
				retval = pmi_dev_spi_reg_set(p_device, p_if_data,
					e_dsl_pmi_reg_type_reset, e_reset_reg_me_rst_ctrl,
					reg_val);
			}
			break;

		case PMI_EFUSE_REG_CHIPID__PNUM_VRX618:
		default:
			PMI_USR_ERR(PMI_PCIE_ACC,
				("PMI[%02d]: device reset deactivate - invalid device = 0x%08X." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), p_device->dev_if.chip_id_reg));
			return PMI_ERR(RET_PMI_INTERNAL);
		}
		pmios_sleep_ms(DSL_PMI_G_CFG_RESET_WAIT_MS);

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

	if ((retval = pmi_dev_spi_reg_set(p_device, p_device->dev_if.p_if_data,
		e_dsl_pmi_reg_type_hostctrl, e_host_reg_me_dsp_start_stop,
		(proc_sel & PMI_HOST_REG_START_STOP_START_ALL))) != IFX_SUCCESS)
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

	if ((retval = pmi_dev_spi_reg_set(p_device, p_device->dev_if.p_if_data,
		e_dsl_pmi_reg_type_hostctrl, e_host_reg_me_dsp_start_stop,
		(proc_sel & PMI_HOST_REG_START_STOP_STOP_ALL))) != IFX_SUCCESS)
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
	IFX_uint_t i;
	IFX_uint32_t spi_addr, dbg_dest = (dev_dest & PMI_MDI_REG_ME_DB_CMD__MASK), exec_trigger = 0x1;
	IFX_uint32_t add_off, cmd_off, exec_off;
	struct dsl_drv_pmi_if_data_s *p_if_data = p_device->dev_if.p_if_data;

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dsl_pmi_dev_mdidbg_rd - bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}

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
		add_off = e_mdi_reg_me0_db_add * sizeof(dsl_pmi_reg32_t);
		cmd_off = e_mdi_reg_me0_db_cmd * sizeof(dsl_pmi_reg32_t);
		exec_off = E_MDI_REG_ME0_DB_EXEC * sizeof(dsl_pmi_reg32_t);
		if ((retval = pmi_dev_reg_info_to_addr_spi(p_device,
				e_dsl_pmi_reg_type_mdi0, 0, &spi_addr)) != IFX_SUCCESS)
			{return retval;}
		break;
	case 1:
		add_off = e_mdi_reg_me1_db_add * sizeof(dsl_pmi_reg32_t);
		cmd_off = e_mdi_reg_me1_db_cmd * sizeof(dsl_pmi_reg32_t);
		exec_off = E_MDI_REG_ME1_DB_EXEC * sizeof(dsl_pmi_reg32_t);
		if ((retval = pmi_dev_reg_info_to_addr_spi(p_device,
				e_dsl_pmi_reg_type_mdi1, 0, &spi_addr)) != IFX_SUCCESS)
			{return retval;}
		break;
	default:
		PMI_USR_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dev_mdidbg_rd - failed, invalid PSS sel_pss=%d." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), sel_pss));
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	if ((retval = pmi_dev_spi_mdidbg_master_get(p_device, p_if_data, sel_pss) != IFX_SUCCESS))
		{return retval;}

	/* set destination address */
	if ((retval = pmi_dev_spi_write32(p_if_data,
			spi_addr + add_off, sizeof(dsl_pmi_reg32_t),
			(IFX_uint8_t *)&dev_addr32)) != IFX_SUCCESS)
		{goto DSL_PMI_DEV_MDIDBG_RD_EXIT;}

	/* setup the read command */
	if ((retval = pmi_dev_spi_write32(p_if_data,
			spi_addr + cmd_off, sizeof(dsl_pmi_reg32_t),
			(IFX_uint8_t *)&dbg_dest)) != IFX_SUCCESS)
		{goto DSL_PMI_DEV_MDIDBG_RD_EXIT;}

	/* read data */
	for (i = 0; i < count_32; i++)
	{
		/* trigger the command execution */
		if ((retval = pmi_dev_spi_write32(p_if_data,
				spi_addr + exec_off, sizeof(dsl_pmi_reg32_t),
				(IFX_uint8_t *)&exec_trigger)) != IFX_SUCCESS)
			{break;}

		/* poll for done */
		if ((retval = pmi_dev_spi_mdidbg_poll_data(
				p_device, p_if_data, spi_addr,
				sel_pss, &p_data[i])) != IFX_SUCCESS)
			{break;}
	}

DSL_PMI_DEV_MDIDBG_RD_EXIT:
	(void)pmi_dev_spi_mdidbg_master_release(p_device, p_if_data, sel_pss);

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
	IFX_uint_t i;
	IFX_uint32_t spi_addr, dbg_dest = (dev_dest & PMI_MDI_REG_ME_DB_CMD__MASK), exec_trigger = 0x1;
	IFX_uint32_t add_off, cmd_off, data_off, exec_off;
	struct dsl_drv_pmi_if_data_s *p_if_data = p_device->dev_if.p_if_data;

	DRV_PMI_DEVICE_STATE_CHECK_EXIT_LE(p_device, e_dsl_pmi_device_cfg_state_dev_up);

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dsl_pmi_dev_mdidbg_wr - bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}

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
		add_off = e_mdi_reg_me0_db_add * sizeof(IFX_uint32_t);
		cmd_off = e_mdi_reg_me0_db_cmd * sizeof(IFX_uint32_t);
		exec_off = E_MDI_REG_ME0_DB_EXEC * sizeof(dsl_pmi_reg32_t);
		data_off = e_mdi_reg_me0_dbw_dat * sizeof(IFX_uint32_t);
		if ((retval = pmi_dev_reg_info_to_addr_spi(p_device,
				e_dsl_pmi_reg_type_mdi0, 0, &spi_addr)) != IFX_SUCCESS)
			{return retval;}
		break;
	case 1:
		add_off = e_mdi_reg_me1_db_add * sizeof(IFX_uint32_t);
		cmd_off = e_mdi_reg_me1_db_cmd * sizeof(IFX_uint32_t);
		exec_off = E_MDI_REG_ME1_DB_EXEC * sizeof(dsl_pmi_reg32_t);
		data_off = e_mdi_reg_me1_dbw_dat * sizeof(IFX_uint32_t);
		if ((retval = pmi_dev_reg_info_to_addr_spi(p_device,
				e_dsl_pmi_reg_type_mdi1, 0, &spi_addr)) != IFX_SUCCESS)
			{return retval;}
		break;
	default:
		PMI_USR_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dev_mdidbg_wr - failed, invalid sel_pss=%d." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), sel_pss));
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	if ((retval = pmi_dev_spi_mdidbg_master_get(p_device, p_if_data, sel_pss) != IFX_SUCCESS))
		{return retval;}

	/* the first write cycle must have the following sequence:
	   - set data register
	   - set address register
	   - poll for done

	   The next cycle can use the auto-inc, no address must be set.
	*/

	/* First write - Write data */
	if ((retval = pmi_dev_spi_write32(p_if_data,
			spi_addr + data_off, sizeof(dsl_pmi_reg32_t),
			(IFX_uint8_t *)&p_data[0])) != IFX_SUCCESS)
		{goto DSL_PMI_DEV_MDIDBG_WR_EXIT;}
	/* First write - set destination address */
	if ((retval = pmi_dev_spi_write32(p_if_data,
			spi_addr + add_off, sizeof(dsl_pmi_reg32_t),
			(IFX_uint8_t *)&dev_addr32)) != IFX_SUCCESS)
		{goto DSL_PMI_DEV_MDIDBG_WR_EXIT;}
	/* First write - setup command */
	if ((retval = pmi_dev_spi_write32(p_if_data,
			spi_addr + cmd_off, sizeof(dsl_pmi_reg32_t),
			(IFX_uint8_t *)&dbg_dest)) != IFX_SUCCESS)
		{goto DSL_PMI_DEV_MDIDBG_WR_EXIT;}

	/* First write - trigger the command execution */
	if ((retval = pmi_dev_spi_write32(p_if_data,
			spi_addr + exec_off, sizeof(dsl_pmi_reg32_t),
			(IFX_uint8_t *)&exec_trigger)) != IFX_SUCCESS)
		{goto DSL_PMI_DEV_MDIDBG_WR_EXIT;}

	/* First write - poll for done */
	if ((retval = pmi_dev_spi_mdidbg_poll_data(
			p_device, p_if_data, spi_addr,
			sel_pss, IFX_NULL)) != IFX_SUCCESS)
		{goto DSL_PMI_DEV_MDIDBG_WR_EXIT;}

	for (i = 1; i < count_32; i++)
	{
		/* Write data */
		if ((retval = pmi_dev_spi_write32(p_if_data,
				spi_addr + data_off, sizeof(dsl_pmi_reg32_t),
				(IFX_uint8_t *)&p_data[i])) != IFX_SUCCESS)
			{break;}
		/* trigger the command execution */
		if ((retval = pmi_dev_spi_write32(p_if_data,
				spi_addr + exec_off, sizeof(dsl_pmi_reg32_t),
				(IFX_uint8_t *)&exec_trigger)) != IFX_SUCCESS)
			{break;}
		/* poll for done */
		if ((retval = pmi_dev_spi_mdidbg_poll_data(
				p_device, p_if_data, spi_addr,
				sel_pss, IFX_NULL)) != IFX_SUCCESS)
			{break;}
	}

DSL_PMI_DEV_MDIDBG_WR_EXIT:
	(void)pmi_dev_spi_mdidbg_master_release(p_device, p_if_data, sel_pss);

	return (retval == IFX_SUCCESS) ? (IFX_int_t)count_32 : retval;
}

IFX_int_t dsl_pmi_dev_msg_write(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_cmd)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t wr32_bytes;
	IFX_uint32_t spi_mbox_addr32 = 0;
	dsl_pmi_reg32_t h2d_int_stat = 0;
	struct pmi_dsl_fw_mbox_msg_ctrl_s h2d_mbx_fw_hdr = {0,0};
	struct dsl_drv_pmi_if_data_s *p_if_data = p_device->dev_if.p_if_data;

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dsl_pmi_dev_msg_write - bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}

	/* only 32bit access is used: check check if we write to out of the mailbox borders */
	wr32_bytes = (PMI_PMSG_LENGTH_GET(p_cmd) & 0x3) ?
		((PMI_PMSG_LENGTH_GET(p_cmd) & ~0x3) + sizeof(IFX_uint32_t)) : PMI_PMSG_LENGTH_GET(p_cmd);
	if ((wr32_bytes > PMI_MAX_DEV_MSG_PAYLOAD_SIZE) ||
	    (wr32_bytes > (p_device->dev_if.fw_info.h2d_mb_msg_size - sizeof(struct pmi_dev_msg_hdr_s))))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: msg write - msg invalid, length=%d (aligned=%d, max=%d, mb_msg_size=%d)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), PMI_PMSG_LENGTH_GET(p_cmd),
			wr32_bytes, PMI_MAX_DEV_MSG_PAYLOAD_SIZE, p_device->dev_if.fw_info.h2d_mb_msg_size));
		return PMI_ERR(RET_PMI_MSG_SIZE_INVAL);
	}
	if (DRV_PMI_DEVICE_STATE_CHECK_LE(p_device, e_dsl_pmi_device_cfg_state_dev_run))
	{
		/* p_cmd->hdr.ret_code = PMI_MSG_ERR_DRIVER(PMI_MSG_ERR_CODE_DRV_IF_STATE); */
		return PMI_ERR(RET_PMI_OP_STATE_DEV);
	}

	(void)pmi_dev_addr24_to_addr_spi(p_device,
			p_device->dev_if.dev_if_spi.fw_mbox_h2d__dev_addr24, &spi_mbox_addr32);
	if ((retval = pmi_dev_spi_h2d_fw_msg_status_get(p_device, p_if_data,
			spi_mbox_addr32, &h2d_int_stat, &h2d_mbx_fw_hdr)) != IFX_SUCCESS)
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
	if ((retval = pmi_dev_spi_write16(p_if_data,
		spi_mbox_addr32 + sizeof(struct pmi_dsl_fw_mbox_msg_ctrl_s),
		PMI_PMSG_LENGTH_GET(p_cmd) + sizeof(struct pmi_dev_msg_hdr_s),
		(IFX_uint16_t *)p_cmd)) == IFX_SUCCESS)
	{
		/* 2) trigger message available */
		retval = pmi_dev_spi_h2d_fw_msg_avail_set(
			p_if_data, spi_mbox_addr32);
	}

#if (DSL_PMI_SUPPORT_MSG_TIME == 1)
	p_device->msg_tstat.wr_time = pmios_elapsedtimeget_ms(0);
#endif

	return (retval == IFX_SUCCESS) ?
		(sizeof(struct pmi_dev_msg_hdr_s) + PMI_PMSG_LENGTH_GET(p_cmd)) : retval;
}

IFX_int_t dsl_pmi_dev_msg_read(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s **pp_msg)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t rd32_bytes;
	IFX_uint32_t spi_mbox_addr32;
	struct pmi_dsl_fw_mb_ctrl_msg_hdr_s mbox_d2h;
	struct pmi_dev_msg_s *p_msg = IFX_NULL;
	struct dsl_drv_pmi_if_data_s *p_if_data = p_device->dev_if.p_if_data;

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dsl_pmi_dev_msg_read - bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}

	if (!DRV_PMI_DEVICE_STATE_CHECK_EQ(p_device, e_dsl_pmi_device_cfg_state_dev_run) &&
	    !DRV_PMI_DEVICE_STATE_CHECK_EQ(p_device, e_dsl_pmi_device_cfg_state_dev_op))
	{
		/* p_cmd->hdr.ret_code = PMI_MSG_ERR_DRIVER(PMI_MSG_ERR_CODE_DRV_IF_STATE); */
		return PMI_ERR(RET_PMI_OP_STATE_DEV);
	}

	(void)pmi_dev_addr24_to_addr_spi(p_device,
			p_device->dev_if.dev_if_spi.fw_mbox_d2h__dev_addr24, &spi_mbox_addr32);

	/* read mailbox header (mailbox control + msg hdr)
	   - first read with APR check */
	if ((retval = pmi_dev_spi_read16(p_if_data,
		spi_mbox_addr32, sizeof(struct pmi_dsl_fw_mb_ctrl_msg_hdr_s),
		(IFX_uint16_t *)&mbox_d2h)) != IFX_SUCCESS)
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
	    (PMI_PMSG_HDR_TAN_GET(&mbox_d2h.msg_hdr) == (DRV_PMI_MB_CMD_TAN_GET(p_device) & 0xFF)))
	{
		/* matching ack - use open instance buffer */
		p_msg = p_device->p_ackmsg_buffer;
	}
	if (p_msg == IFX_NULL)
	{
		/* no waiting ack, evt - use device buffer */
		p_msg = &p_device->msg_buffer;
	}

	/* read payload */
	if ((retval = pmi_dev_spi_read16(p_if_data,
			(spi_mbox_addr32 + sizeof(struct pmi_dsl_fw_mb_ctrl_msg_hdr_s)),
			PMI_MSG_HDR_LENGTH_GET(mbox_d2h.msg_hdr), &p_msg->payload[0])) != IFX_SUCCESS)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: PMI msg read - read error (msg payload)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_OP_ACC_ERR);
	}

	if ((retval = pmi_dev_spi_d2h_fw_msg_status_clear(p_if_data,
			spi_mbox_addr32, &mbox_d2h.msg_hdr)) != IFX_SUCCESS)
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
	IFX_uint32_t spi_addr32;
	IFX_uint16_t tmp[2];
	struct pmi_dev_if_spi_s *p_dev_if_spi = &p_device->dev_if.dev_if_spi;

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dsl_pmi_page_req_status_get - bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}

	if (p_dev_if_spi->fw_page_req_cntrl_h2d__dev_addr24 == 0)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: page request status get - not supported (FW version)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DL_PR_NOT_SUPPORTED);
	}

	(void)pmi_dev_addr24_to_addr_spi(p_device,
			p_dev_if_spi->fw_page_req_cntrl_h2d__dev_addr24, &spi_addr32);

	if ((retval = pmi_dev_spi_read16(p_device->dev_if.p_if_data,
		spi_addr32, 4, (IFX_uint16_t *)&tmp)) != IFX_SUCCESS)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: PMI msg read - read error (mbox hdr)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_OP_ACC_ERR);
	}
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
	IFX_uint32_t spi_addr32;
	struct pmi_dsl_fw_page_req_ctrl_s tmp;
	struct pmi_dev_if_spi_s *p_dev_if_spi = &p_device->dev_if.dev_if_spi;

	if (DRV_PMI_BND_TYPE_ISSLAVE(p_device))
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: dsl_pmi_page_req_status_set - bonding not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DEV_NOT_SUPPORTED);
	}

	if (p_dev_if_spi->fw_page_req_cntrl_h2d__dev_addr24 == 0)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[%02d]: page request status set - not supported (FW version)." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DL_PR_NOT_SUPPORTED);
	}

	(void)pmi_dev_addr24_to_addr_spi(p_device,
			p_dev_if_spi->fw_page_req_cntrl_h2d__dev_addr24, &spi_addr32);

	tmp.ctrl = (unsigned short)(page_req_ctrl & 0xFFFF);
	tmp.pad = 0;
	retval = pmi_dev_spi_write16(p_device->dev_if.p_if_data,
		spi_addr32, sizeof(struct pmi_dsl_fw_page_req_ctrl_s),
		(IFX_uint16_t *)&tmp);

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

IFX_int_t dsl_pmi_ftdi_if_set(
	IFX_int_t ftdi_if_num, IFX_void_t *p_ftdi_if)
{
#if (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1)
#	if (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BIT_ACC)
	struct ftdi_if_s *p_tmp = (struct ftdi_if_s *)p_ftdi_if;

	if (ftdi_if_num >= DSL_PMI_FTDI_MAX_NUM_OF_IF)
		{return PMI_ERR(RET_PMI_INVAL_ARGS);}

	if (p_tmp)
	{
		if (!p_tmp->p_handle)
		{
			PMI_INT_ERR(PMI_PCIE_ACC,
				("PMI[--]: dsl_pmi_ftdi_if_set - missing handle." PMI_CRLF));
			return PMI_ERR(RET_PMI_INVAL_ARGS);
		}
	}

	p_glb_ftdi_if[ftdi_if_num] = p_ftdi_if;

	return IFX_SUCCESS;
#	elif (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BYTE_ACC)
	struct dsl_spi_access_s *p_tmp = (struct dsl_spi_access_s *)p_ftdi_if;

	if (ftdi_if_num >= DSL_PMI_FTDI_MAX_NUM_OF_IF)
		{return PMI_ERR(RET_PMI_INVAL_ARGS);}

	if (!p_tmp)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[--]: dsl_pmi_ftdi_if_set - missing handle." PMI_CRLF));
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	p_glb_spi_access_if[ftdi_if_num] = p_ftdi_if;

	return IFX_SUCCESS;

#	else
	return PMI_ERR(RET_PMI_NOT_BUILTIN);
#	endif
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}


#if (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1)

#if (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BIT_ACC)
IFX_int_t dsl_pmi_ftdi_if_ctx_get(
	IFX_int_t ftdi_if_num,
	struct ftdi_if_s **pp_ftdi_if)
{
	struct ftdi_if_s *p_ftdi_if = IFX_NULL;

	if (ftdi_if_num >= DSL_PMI_FTDI_MAX_NUM_OF_IF)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[--]: dsl_pmi_ftdi_if_ctx_get - invalid if num." PMI_CRLF));
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	p_ftdi_if = p_glb_ftdi_if[ftdi_if_num];
	if (!p_ftdi_if)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[--]: dsl_pmi_ftdi_if_ctx_get - if still not set." PMI_CRLF));
		return PMI_ERR(RET_PMI_NODEV);
	}

	if (!p_ftdi_if->p_handle)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[--]: dsl_pmi_ftdi_if_set - missing handle." PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}
	*pp_ftdi_if = p_ftdi_if;

	return IFX_SUCCESS;
}
#endif	/* #if (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BIT_ACC) */

#if (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BYTE_ACC)
IFX_int_t dsl_pmi_ftdi_spi_if_ctx_get(
	IFX_int_t ftdi_if_num,
	struct dsl_spi_access_s **pp_spi_access_if)
{
	struct dsl_spi_access_s *p_spi_access_if = IFX_NULL;

	if (ftdi_if_num >= DSL_PMI_FTDI_MAX_NUM_OF_IF)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[--]: dsl_pmi_ftdi_spi_if_ctx_get - invalid if num." PMI_CRLF));
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	p_spi_access_if = p_glb_spi_access_if[ftdi_if_num];
	if (!p_spi_access_if)
	{
		PMI_INT_ERR(PMI_PCIE_ACC,
			("PMI[--]: dsl_pmi_ftdi_spi_if_ctx_get - if still not set." PMI_CRLF));
		return PMI_ERR(RET_PMI_NODEV);
	}

	*pp_spi_access_if = p_spi_access_if;

	return IFX_SUCCESS;
}

#endif	/* #if (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BYTE_ACC) */

#endif	/* #if (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1) */

#endif /* #if (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1) */


