/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/


/** \file
   Phy Management Interface (PMI) Driver - VRX618 FW download function
   for FLASH boot mode.
*/

#include "drv_dsl_pmi_config.h"
#include "drv_dsl_pmi_osmap.h"
#include "drv_dsl_pmi_debug.h"
#include "drv_dsl_pmi_error.h"
#include "drv_dsl_pmi_interface.h"
#include "drv_dsl_pmi_api.h"
#include "drv_dsl_pmi_dev_access.h"	/* dsl_pmi_devmem24_* */

#define PMI_FW_FLASH_WAIT_FOR_BUFFER_MS		50		/* 100ms */
#define PMI_FW_FLASH_MAX_WAIT_ATTEPMTS		10		/* totally wait max 1s for write to buffer */
#define PMI_FW_FLASH_NO_FREE_SECTOR		1
#define PMI_FW_FLASH_NO_NEXT_SECTOR		1
#define PMI_FW_FLASH_ABORT_INDICATION_NUM	0xFFFFDEAD


#if (DSL_PMI_SUPPORT_FLASH_PROGRAMMING == 1)

/**
   Writes a chunk of dedicated FW image file into FW handover buffer

\param
   p_device   Pointer to device context data

\param
   p_fw_flash_buffer_cntrl   Pointer FW handover buffer struct

\param
   sector_idx   Next available sector index in handover buffer

\param
   p_data   Pointer to image file data chunk

\param
   wr_size_byte   Size of flash file chunk in bytes

\return
   1 sector tranfers failed - handover buffer temporary full
   0 success
   < 0 error occured.
*/
static int pmi_fw_flash_sector_transfer(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_fw_flash_buffer_cntrl_s *p_fw_flash_buffer_cntrl,
	unsigned int sector_idx,
	unsigned char *p_data,
	unsigned int wr_size_byte)
{
	int retval = 0;

	unsigned int wr_cnt = 0, rd_cnt = 0;
	unsigned int wr_cnt_addr24 = 0, rd_cnt_addr24 = 0, sector_fw_addr = 0, sector_addr24 = 0;

	PMI_USR_DBG(PMI, PMI_PRN_LOW,
		("pmi_fw_flash_sector_transfer: "
		"sector_idx=%u wr_size_byte=%u" PMI_CRLF,
		sector_idx, wr_size_byte));

	if (sector_idx >= p_fw_flash_buffer_cntrl->sectors_num)
	{
		PMI_USR_ERR(PMI, ("pmi_fw_flash_sector_transfer: "
			"Sector id exceeded the range! "
			"(sector_idx=%u, sectors_num=%u)" PMI_CRLF,
			sector_idx, p_fw_flash_buffer_cntrl->sectors_num));
		return PMI_ERR(RET_PMI_FW_FL_SECTOR_RANGE);
	}

	/* Check if FW buffer has left space */
	wr_cnt_addr24 = drv_pmi_addr_pss_to_dev24(p_fw_flash_buffer_cntrl->wr_cnt_addr);
	rd_cnt_addr24 = drv_pmi_addr_pss_to_dev24(p_fw_flash_buffer_cntrl->rd_cnt_addr);

	if (dsl_pmi_devmem24_read32(
				p_device, wr_cnt_addr24,
				0 /* APR index unused in SPI mode */,
				1, &wr_cnt) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] - read write-counter failed (FW addr=0x%X)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_fw_flash_buffer_cntrl->wr_cnt_addr));
		return PMI_ERR(RET_PMI_FW_FL_WR_CNT_READ);
	}

	if (dsl_pmi_devmem24_read32(
				p_device, rd_cnt_addr24,
				0 /* APR index unused in SPI mode */,
				1, &rd_cnt) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] - read read-counter failed (FW addr=0x%X)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_fw_flash_buffer_cntrl->rd_cnt_addr));
		return PMI_ERR(RET_PMI_FW_FL_RD_CNT_READ);
	}

	PMI_USR_DBG(PMI, PMI_PRN_LOW,
		("pmi_fw_flash_sector_transfer: "
		"wr_cnt=%u, rd_cnt=%u" PMI_CRLF,
		wr_cnt, rd_cnt));

	if ((wr_cnt - rd_cnt) >= p_fw_flash_buffer_cntrl->sectors_num)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH, ("pmi_fw_flash_sector_transfer: "
			"Waiting... No free space in FW handover buffer! "
			"(wr_cnt=%u, rd_cnt=%u, sectors_num=%u)" PMI_CRLF,
			wr_cnt, rd_cnt, p_fw_flash_buffer_cntrl->sectors_num));
		return PMI_FW_FLASH_NO_FREE_SECTOR;
	}

	/*
         * Write data chunk to free sector.
         * Notice that finally it will be written to FLASH memory (block-wise).
         */
	sector_fw_addr = p_fw_flash_buffer_cntrl->base_addr + (sector_idx * p_fw_flash_buffer_cntrl->sector_size);
	sector_addr24 = drv_pmi_addr_pss_to_dev24(sector_fw_addr);

	if (dsl_pmi_devmem24_write32(
				p_device, sector_addr24,
				0 /* APR index unused in SPI mode */,
				wr_size_byte / sizeof(unsigned int),
				(unsigned int *)p_data) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] - load sector failed (FW addr=0x%X)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), sector_fw_addr));
		return PMI_ERR(RET_PMI_FW_FL_SECTOR_LOAD);
	}

	/* Increment write counter */
	++wr_cnt;
	if (dsl_pmi_devmem24_write32(
				p_device, wr_cnt_addr24,
				0 /* APR unused in SPI mode */,
				1, &wr_cnt) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] - increment write-counter failed (FW addr=0x%X)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_fw_flash_buffer_cntrl->wr_cnt_addr));
		return PMI_ERR(RET_PMI_FW_FL_WR_CNT_WRITE);
	}

	return retval;
}

/**
   Read a chunk of dedicated FW image file from FW handover buffer

\param
   p_device   Pointer to device context data

\param
   p_fw_flash_buffer_cntrl   Pointer FW handover buffer struct

\param
   sector_idx   Next available sector index in handover buffer

\param
   p_data   Pointer to image file data driver buffer

\param
   rd_size_byte   Size of flash file chunk in bytes

\return
   1 sector tranfers failed - handover buffer temporary empty
   0 success
   < 0 error occured.
*/
static int pmi_fw_flash_sector_read(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_fw_flash_buffer_cntrl_s *p_fw_flash_buffer_cntrl,
	unsigned int sector_idx,
	unsigned char *p_data,
	unsigned int rd_size_byte)
{
	int retval = 0;

	unsigned int wr_cnt = 0, rd_cnt = 0;
	unsigned int wr_cnt_addr24 = 0, rd_cnt_addr24 = 0, sector_fw_addr = 0, sector_addr24 = 0;

	PMI_USR_DBG(PMI, PMI_PRN_LOW,
		("pmi_fw_flash_sector_read: "
		"sector_idx=%u rd_size_byte=%u" PMI_CRLF,
		sector_idx, rd_size_byte));

	if (sector_idx >= p_fw_flash_buffer_cntrl->sectors_num)
	{
		PMI_USR_ERR(PMI, ("pmi_fw_flash_sector_read: "
			"Sector id exceeded the range! "
			"(sector_idx=%u, sectors_num=%u)" PMI_CRLF,
			sector_idx, p_fw_flash_buffer_cntrl->sectors_num));
		return PMI_ERR(RET_PMI_FW_FL_SECTOR_RANGE);
	}

	/* Check if FW buffer contains data */
	wr_cnt_addr24 = drv_pmi_addr_pss_to_dev24(p_fw_flash_buffer_cntrl->wr_cnt_addr);
	rd_cnt_addr24 = drv_pmi_addr_pss_to_dev24(p_fw_flash_buffer_cntrl->rd_cnt_addr);

	if (dsl_pmi_devmem24_read32(
				p_device, wr_cnt_addr24,
				0 /* APR index unused in SPI mode */,
				1, &wr_cnt) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] - read write-counter failed (FW addr=0x%X)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_fw_flash_buffer_cntrl->wr_cnt_addr));
		return PMI_ERR(RET_PMI_FW_FL_WR_CNT_READ);
	}

	if (dsl_pmi_devmem24_read32(
				p_device, rd_cnt_addr24,
				0 /* APR index unused in SPI mode */,
				1, &rd_cnt) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] - read read-counter failed (FW addr=0x%X)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_fw_flash_buffer_cntrl->rd_cnt_addr));
		return PMI_ERR(RET_PMI_FW_FL_RD_CNT_READ);
	}

	PMI_USR_DBG(PMI, PMI_PRN_LOW,
		("pmi_fw_flash_sector_read: "
		"wr_cnt=%u, rd_cnt=%u" PMI_CRLF,
		wr_cnt, rd_cnt));

	if ((wr_cnt - rd_cnt) == 0)
	{
		PMI_USR_ERR(PMI, ("pmi_fw_flash_sector_read: "
			"Waiting... No data in FW handover buffer! "
			"(wr_cnt=%u, rd_cnt=%u, sectors_num=%u)" PMI_CRLF,
			wr_cnt, rd_cnt, p_fw_flash_buffer_cntrl->sectors_num));
		return PMI_FW_FLASH_NO_NEXT_SECTOR;
	}

	/* Read data chunk from sector */
	sector_fw_addr = p_fw_flash_buffer_cntrl->base_addr + (sector_idx * p_fw_flash_buffer_cntrl->sector_size);
	sector_addr24 = drv_pmi_addr_pss_to_dev24(sector_fw_addr);

	if (dsl_pmi_devmem24_read32(
				p_device, sector_addr24,
				0 /* APR index unused in SPI mode */,
				rd_size_byte / sizeof(unsigned int),
				(unsigned int *)p_data) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] - read sector failed (FW addr=0x%X)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), sector_fw_addr));
		return PMI_ERR(RET_PMI_FW_FL_SECTOR_READ);
	}

	/* Increment read counter */
	++rd_cnt;
	if (dsl_pmi_devmem24_write32(
				p_device, rd_cnt_addr24,
				0 /* APR unused in SPI mode */,
				1, &rd_cnt) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] - increment read-counter failed (FW addr=0x%X)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_fw_flash_buffer_cntrl->rd_cnt_addr));
		return PMI_ERR(RET_PMI_FW_FL_RD_CNT_WRITE);
	}

	return retval;
}

static int pmi_fw_flash_set_buffer_counters(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_fw_flash_buffer_cntrl_s *p_fw_flash_buffer_cntrl,
	unsigned int *p_wr_cnt_value,
	unsigned int *p_rd_cnt_value)
{
	int retval = 0;
	unsigned int wr_cnt_addr24 = 0, rd_cnt_addr24 = 0;

	PMI_USR_DBG(PMI, PMI_PRN_HIGH,
		("pmi_fw_flash_set_buffer_counters: "
		 "wr_cnt_value=0x%08X rd_cnt_value=0x%08X" PMI_CRLF,
		*p_wr_cnt_value, *p_rd_cnt_value));

	wr_cnt_addr24 = drv_pmi_addr_pss_to_dev24(p_fw_flash_buffer_cntrl->wr_cnt_addr);
	rd_cnt_addr24 = drv_pmi_addr_pss_to_dev24(p_fw_flash_buffer_cntrl->rd_cnt_addr);
	if (dsl_pmi_devmem24_write32(
				p_device, wr_cnt_addr24,
				0 /* APR index unused in SPI mode */,
				1, p_wr_cnt_value) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] - write write-counter (=0x%08X) failed (FW addr=0x%X)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), *p_wr_cnt_value,
			p_fw_flash_buffer_cntrl->wr_cnt_addr));
		return PMI_ERR(RET_PMI_FW_FL_WR_CNT_WRITE);
	}

	if (dsl_pmi_devmem24_write32(
				p_device, rd_cnt_addr24,
				0 /* APR index unused in SPI mode */,
				1, p_rd_cnt_value) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] - write read-counter (=0x%08X) failed (FW addr=0x%X)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), *p_rd_cnt_value,
			p_fw_flash_buffer_cntrl->rd_cnt_addr));
		return PMI_ERR(RET_PMI_FW_FL_RD_CNT_WRITE);
	}

	return retval;

}

int pmi_fw_flash_file_transfer_prepare(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_fw_flash_buffer_cntrl_s *p_fw_flash_buffer_cntrl)
{
	unsigned int wr_cnt_reset = 0, rd_cnt_reset = 0;

	PMI_USR_DBG(PMI, PMI_PRN_HIGH,
		("pmi_fw_flash_file_transfer_prepare: "
		 "wr_cnt_addr=0x%08X rd_cnt_addr=0x%08X" PMI_CRLF,
		p_fw_flash_buffer_cntrl->wr_cnt_addr,
		p_fw_flash_buffer_cntrl->rd_cnt_addr));

	if (p_fw_flash_buffer_cntrl->wr_cnt_addr == 0 ||
	    p_fw_flash_buffer_cntrl->rd_cnt_addr == 0)
	{
		PMI_USR_ERR(PMI, ("pmi_fw_flash_file_transfer_prepare: "
			"One of FW handover buffer's counter address is incorrect! "
			"(wr_cnt=0x%08X, rd_cnt=0x%08X)" PMI_CRLF,
			p_fw_flash_buffer_cntrl->wr_cnt_addr,
			p_fw_flash_buffer_cntrl->rd_cnt_addr));
		return PMI_ERR(RET_PMI_FW_FL_ADDR_INVALID);
	}

	return pmi_fw_flash_set_buffer_counters(p_device, p_fw_flash_buffer_cntrl, &wr_cnt_reset, &rd_cnt_reset);
}

int pmi_fw_flash_file_transfer(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_fw_flash_buffer_cntrl_s *p_fw_flash_buffer_cntrl,
	unsigned char *p_data,
	unsigned int size_byte)
{
	int retval = 0, sector_result = 0;
	unsigned int wr_size_byte = 0, sector_failures_cnt = 0;
	unsigned int sector_idx = 0;
	unsigned char *p_sector_buffer = NULL;
	unsigned int wr_cnt_abort = PMI_FW_FLASH_ABORT_INDICATION_NUM, rd_cnt_abort = PMI_FW_FLASH_ABORT_INDICATION_NUM;

	PMI_USR_DBG(PMI, PMI_PRN_HIGH,
		("pmi_fw_flash_file_transfer: "
		 "base_addr=0x%08X wr_cnt_addr=0x%08X rd_cnt_addr=0x%08X" PMI_CRLF
		"sector_size=%u sectors_num=%u" PMI_CRLF
		  "p_data=0x%08lX size_byte=%u" PMI_CRLF,\
		p_fw_flash_buffer_cntrl->base_addr,
		p_fw_flash_buffer_cntrl->wr_cnt_addr,
		p_fw_flash_buffer_cntrl->rd_cnt_addr,
		p_fw_flash_buffer_cntrl->sector_size,
		p_fw_flash_buffer_cntrl->sectors_num,
		(IFX_uintptr_t)p_data, size_byte));

	if (p_fw_flash_buffer_cntrl->base_addr == 0 ||
	    p_fw_flash_buffer_cntrl->wr_cnt_addr == 0 ||
	    p_fw_flash_buffer_cntrl->rd_cnt_addr == 0)
	{
		PMI_USR_ERR(PMI, ("pmi_fw_flash_file_transfer: "
			"One of FW handover buffer's address is incorrect! "
			"(base=0x%08X, wr_cnt=0x%08X, rd_cnt=0x%08X)" PMI_CRLF,
			p_fw_flash_buffer_cntrl->base_addr,
			p_fw_flash_buffer_cntrl->wr_cnt_addr,
			p_fw_flash_buffer_cntrl->rd_cnt_addr));
		return PMI_ERR(RET_PMI_FW_FL_ADDR_INVALID);
	}

	if (p_fw_flash_buffer_cntrl->sector_size == 0 ||
	    p_fw_flash_buffer_cntrl->sectors_num == 0)
	{
		PMI_USR_ERR(PMI, ("pmi_fw_flash_file_transfer: "
			"FW handover buffer's description is incorrect! "
			"(sector_size=%u, sectors_num=%u)" PMI_CRLF,
			p_fw_flash_buffer_cntrl->sector_size,
			p_fw_flash_buffer_cntrl->sectors_num));
		return PMI_ERR(RET_PMI_FW_FL_SECTOR_INVALID);
	}

	if (p_data == NULL)
	{
		PMI_USR_ERR(PMI, ("pmi_fw_flash_file_transfer: "
			"No image data for transfer! "
			"(address=0x%08lX, size_byte=%u)" PMI_CRLF,
			(IFX_uintptr_t)p_data, size_byte));
		return PMI_ERR(RET_PMI_FW_FL_DATA_INVALID);
	}

	while(size_byte)
	{
		PMI_USR_DBG(PMI, PMI_PRN_LOW,
			("pmi_fw_flash_file_transfer: "
			"Transfering... "
			"size_byte=%u wr_size_byte=%u, "
			"sector_result=%u sector_failures_cnt=%u" PMI_CRLF,
			size_byte, wr_size_byte,
			sector_result, sector_failures_cnt));

		if (sector_result < 0)
		{
			PMI_USR_ERR(PMI, ("pmi_fw_flash_file_transfer: "
				"File transfer failed!" PMI_CRLF));
			retval = sector_result;
			break;
		}
		else if (sector_failures_cnt >= PMI_FW_FLASH_MAX_WAIT_ATTEPMTS)
		{
			PMI_USR_ERR(PMI, ("pmi_fw_flash_file_transfer: "
				"File transfer time-outed!" PMI_CRLF));
			retval = PMI_ERR(RET_PMI_FW_FL_SECTOR_TIMEOUT);
			break;
		}
		else if (sector_result == PMI_FW_FLASH_NO_FREE_SECTOR)
		{
			++sector_failures_cnt;
			sector_result = 0;

			PMI_USR_DBG(PMI, PMI_PRN_HIGH, ("pmi_fw_flash_file_transfer: "
				"Buffer temporary full! "
				"(sleeping %ums, attempt %u/%u)" PMI_CRLF,
				PMI_FW_FLASH_WAIT_FOR_BUFFER_MS,
				sector_failures_cnt, PMI_FW_FLASH_MAX_WAIT_ATTEPMTS));

			pmios_sleep_ms(PMI_FW_FLASH_WAIT_FOR_BUFFER_MS);
		}
		else
		{
			/* take care of last file chunk
			 * which is not aligned to buffer sector size */
			if (size_byte < p_fw_flash_buffer_cntrl->sector_size)
			{
				wr_size_byte = size_byte;
				p_sector_buffer = (unsigned char *)pmios_memalloc(p_fw_flash_buffer_cntrl->sector_size);
				pmios_memset(p_sector_buffer, 0x0, p_fw_flash_buffer_cntrl->sector_size);
				pmios_memcpy(p_sector_buffer, p_data, size_byte);
			}
			else
			{
				wr_size_byte = p_fw_flash_buffer_cntrl->sector_size;
				p_sector_buffer = p_data;
			}

			sector_result = pmi_fw_flash_sector_transfer(
						p_device,
						p_fw_flash_buffer_cntrl,
						sector_idx,
						p_sector_buffer,
						p_fw_flash_buffer_cntrl->sector_size);

			/* Iterate forward over image data */
			if (sector_result == 0)
			{
				size_byte -= wr_size_byte;
				p_data += wr_size_byte;

				++sector_idx;
				sector_idx %= p_fw_flash_buffer_cntrl->sectors_num;

				sector_failures_cnt = 0;
			}
		}
	}

	if (p_sector_buffer != NULL)
	{
		pmios_memfree(p_sector_buffer);
		p_sector_buffer = NULL;
	}

	/* indicate FW that Flash Load operation was aborted */
	if (retval != 0)
	{
		(void)pmi_fw_flash_set_buffer_counters(
						p_device,
						p_fw_flash_buffer_cntrl,
						&wr_cnt_abort,
						&rd_cnt_abort);
	}

	return retval;
}

int pmi_fw_flash_mem_read(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_fw_flash_buffer_cntrl_s *p_fw_flash_buffer_cntrl,
	unsigned int size_byte,
	unsigned char *p_data)
{
	int retval = 0, sector_result = 0;
	unsigned int rd_size_byte = 0, sector_failures_cnt = 0;
	unsigned int sector_idx = 0;
	unsigned char *p_sector_buffer = NULL;
	unsigned int wr_cnt_abort = PMI_FW_FLASH_ABORT_INDICATION_NUM, rd_cnt_abort = PMI_FW_FLASH_ABORT_INDICATION_NUM;

	PMI_USR_DBG(PMI, PMI_PRN_HIGH,
		("pmi_fw_flash_mem_read: "
		 "base_addr=0x%08X wr_cnt_addr=0x%08X rd_cnt_addr=0x%08X" PMI_CRLF
		"sector_size=%u sectors_num=%u" PMI_CRLF
		  "p_data=0x%08lX size_byte=%u" PMI_CRLF,\
		p_fw_flash_buffer_cntrl->base_addr,
		p_fw_flash_buffer_cntrl->wr_cnt_addr,
		p_fw_flash_buffer_cntrl->rd_cnt_addr,
		p_fw_flash_buffer_cntrl->sector_size,
		p_fw_flash_buffer_cntrl->sectors_num,
		(IFX_uintptr_t)p_data, size_byte));

	if (p_fw_flash_buffer_cntrl->base_addr == 0 ||
	    p_fw_flash_buffer_cntrl->wr_cnt_addr == 0 ||
	    p_fw_flash_buffer_cntrl->rd_cnt_addr == 0)
	{
		PMI_USR_ERR(PMI, ("pmi_fw_flash_mem_read: "
			"One of FW handover buffer's address is incorrect! "
			"(base=0x%08X, wr_cnt=0x%08X, rd_cnt=0x%08X)" PMI_CRLF,
			p_fw_flash_buffer_cntrl->base_addr,
			p_fw_flash_buffer_cntrl->wr_cnt_addr,
			p_fw_flash_buffer_cntrl->rd_cnt_addr));
		return PMI_ERR(RET_PMI_FW_FL_ADDR_INVALID);
	}

	if (p_fw_flash_buffer_cntrl->sector_size == 0 ||
	    p_fw_flash_buffer_cntrl->sectors_num == 0)
	{
		PMI_USR_ERR(PMI, ("pmi_fw_flash_mem_read: "
			"FW handover buffer's description is incorrect! "
			"(sector_size=%u, sectors_num=%u)" PMI_CRLF,
			p_fw_flash_buffer_cntrl->sector_size,
			p_fw_flash_buffer_cntrl->sectors_num));
		return PMI_ERR(RET_PMI_FW_FL_SECTOR_INVALID);
	}

	if (p_data == NULL)
	{
		PMI_USR_ERR(PMI, ("pmi_fw_flash_mem_read: "
			"No memory for reading! "
			"(address=0x%08lX, size_byte=%u)" PMI_CRLF,
			(IFX_uintptr_t)p_data, size_byte));
		return PMI_ERR(RET_PMI_FW_FL_DATA_INVALID);
	}

	while(size_byte)
	{
		PMI_USR_DBG(PMI, PMI_PRN_LOW,
			("pmi_fw_flash_mem_read: "
			"Reading flash memory... "
			"size_byte=%u rd_size_byte=%u, "
			"sector_result=%u sector_failures_cnt=%u" PMI_CRLF,
			size_byte, rd_size_byte,
			sector_result, sector_failures_cnt));

		if (sector_result < 0)
		{
			PMI_USR_ERR(PMI, ("pmi_fw_flash_mem_read: "
				"Flash memory read failed!" PMI_CRLF));
			retval = sector_result;
			break;
		}
		else if (sector_failures_cnt >= PMI_FW_FLASH_MAX_WAIT_ATTEPMTS)
		{
			PMI_USR_ERR(PMI, ("pmi_fw_flash_mem_read: "
				"Flash memory read time-outed!" PMI_CRLF));
			retval = PMI_ERR(RET_PMI_FW_FL_SECTOR_TIMEOUT);
			break;
		}
		else if (sector_result == PMI_FW_FLASH_NO_FREE_SECTOR)
		{
			++sector_failures_cnt;
			sector_result = 0;

			PMI_USR_ERR(PMI, ("pmi_fw_flash_mem_read: "
				"Buffer temporary empty! "
				"(sleeping %ums, attempt %u/%u)" PMI_CRLF,
				PMI_FW_FLASH_WAIT_FOR_BUFFER_MS,
				sector_failures_cnt, PMI_FW_FLASH_MAX_WAIT_ATTEPMTS));

			pmios_sleep_ms(PMI_FW_FLASH_WAIT_FOR_BUFFER_MS);
		}
		else
		{
			/* take care of last file chunk
			 * which is not aligned to buffer sector size */
			rd_size_byte =
				size_byte < p_fw_flash_buffer_cntrl->sector_size ?
				size_byte : p_fw_flash_buffer_cntrl->sector_size;

			sector_result = pmi_fw_flash_sector_read(
						p_device,
						p_fw_flash_buffer_cntrl,
						sector_idx,
						p_data,
						rd_size_byte);

			/* Iterate forward over FW handover buffer */
			if (sector_result == 0)
			{
				size_byte -= rd_size_byte;
				p_data += rd_size_byte;

				++sector_idx;
				sector_idx %= p_fw_flash_buffer_cntrl->sectors_num;

				sector_failures_cnt = 0;
			}
		}
	}

	/* indicate FW that Flash Load operation was aborted */
	if (retval != 0)
	{
		(void)pmi_fw_flash_set_buffer_counters(
						p_device,
						p_fw_flash_buffer_cntrl,
						&wr_cnt_abort,
						&rd_cnt_abort);
	}

	return retval;
}

#endif /* #if (DSL_PMI_SUPPORT_FLASH_PROGRAMMING == 1) */

