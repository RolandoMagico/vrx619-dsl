/****************************************************************************

         Copyright (c) 2020 - 2022, MaxLinear, Inc.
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
#include "drv_dsl_pmi_fw_defines.h"
#include "drv_dsl_pmi_dev_access.h"
#include "drv_dsl_pmi_api.h"
#include "drv_dsl_pmi_fw_dl.h"

#if (DSL_PMI_SIMULATION == 1)
#	include "pmi_sim_platform_if.h"
#endif

#ifdef PMI_STATIC
#undef PMI_STATIC
#endif

#ifdef PMI_DEBUG
#define PMI_STATIC
#else
#define PMI_STATIC	static
#endif


#define PMI_NUM_OF_FW_FILES  2

#define PMI_IMAGE_ENDIAN_SWAP(VAL32) \
	(((VAL32 & 0xFF000000) >> 24) | \
	 ((VAL32 & 0x00FF0000) >>  8) | \
	 ((VAL32 & 0x0000FF00) <<  8) | \
	 ((VAL32 & 0x000000FF) << 24) )

static volatile IFX_uint32_t tmp_endian = 0xBBCCDDEE;
#define PMI_HOST_IS_VRX_ENDIAN  ((*((IFX_uint8_t *)&tmp_endian) == 0xBB) ? 0 : 1)

struct pmi_file_s
{
	/** FW full name */
	IFX_char_t fw_full_name[DSL_PMI_FW_FILE_NAME_LEN_MAX * 2];

	/* number of user */
	IFX_uint_t use_cnt;
	/* number of default pages */
	IFX_uint_t num_of_def_pages;
	/* number of default pages */
	IFX_uint_t num_of_boot_pages;
	/* detected image version */
	IFX_uint_t img_version;

	/* file is already in driver space */
	IFX_boolean_t in_drv_space;
	/* CRC check valid */
	IFX_boolean_t crc_valid;
	/* image bootup sequence */
	IFX_uint_t bootup_seq;

	/* size of the image [byte] */
	IFX_uint_t size_byte;
	/* points to the image data */
	IFX_uint8_t *p_data;
	/* points to the image header */
	struct vrx618_image_file_hdr_s *p_img_hdr;
	/* points to the image page table (ipt) header */
	struct vrx618_image_ipt_hdr_s *p_ipt_hdr;
	/* points to the first IPT entry */
	struct vrx618_image_ipt_entry_s *p_ipt_entries;
};
static struct pmi_file_s pmi_file[PMI_NUM_OF_FW_FILES];


PMI_STATIC IFX_int_t block_swap32(
	IFX_uint32_t *p_blk,
	IFX_uint_t size32,
	const IFX_char_t *p_desc)
{
	IFX_uint_t i;

	if (p_desc)
	{
		PMI_USR_DBG(PMI, PMI_PRN_LOW, ("PMI[--] block swap32 <%s> (%s)" PMI_CRLF,
			p_desc, PMI_HOST_IS_VRX_ENDIAN ? "skipped" : "swapped"));
	}

	if (!PMI_HOST_IS_VRX_ENDIAN)
	{
		for (i = 0; i < size32; i++)
		{
			p_blk[i] = PMI_IMAGE_ENDIAN_SWAP(p_blk[i]);
		}
	}

	return IFX_SUCCESS;
}

PMI_STATIC IFX_uint32_t pmios_crc32_calc_local(
	IFX_uint_t crc,
	const IFX_char_t* buf,
	const IFX_uint_t len)
{
	IFX_uint32_t crc32 = 0;

#if ( defined(LINUX) && defined(__KERNEL__) )
	/* CRC32 in Linux Kernel expects pre- and post-exclusive-or */
	crc ^= 0xffffffffL;
#endif /* defined(LINUX) && defined(__KERNEL__) */

	crc32 = pmios_crc32_calc(
		crc, buf, len);

#if ( defined(LINUX) && defined(__KERNEL__) )
	/* CRC32 in Linux Kernel expects pre- and post-exclusive-or */
	crc32 ^= 0xffffffffL;
#endif /* defined(LINUX) && defined(__KERNEL__) */

	return crc32;
}

PMI_STATIC IFX_int_t image_bootup_seq_get(
	struct vrx618_image_file_hdr_s *p_file_hdr)
{
	switch (p_file_hdr->product_id)
	{
	case 0:
#	if (DSL_PMI_HAVE_SPI_MODE == 0)
		return PMI_DSL_FW_BOOTUP_SEQ_0;
#	else
		return PMI_DSL_FW_BOOTUP_SEQ_1;
#	endif
	case 1:
		return PMI_DSL_FW_BOOTUP_SEQ_1;
	default:
		return IFX_ERROR;
	}
}

/* check image header
   - image type
   - size */
PMI_STATIC IFX_int_t image_setup_img_hdr_check(
	struct pmi_file_s *p_file,
	IFX_uint_t dl_cntrl,
	IFX_uint_t *p_img_size,
	struct vrx618_image_file_hdr_s *p_img_hdr)
{
	IFX_int_t bootup_seq;

	if (p_file->size_byte < sizeof(struct vrx618_image_file_hdr_s))
	{
		PMI_USR_ERR(PMI, ("DL image setup - invalid image size = %d < %d (img hdr)" PMI_CRLF,
		p_file->size_byte, (IFX_uint_t)sizeof(struct vrx618_image_file_hdr_s)));
		return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
	}
	(void)block_swap32((IFX_uint32_t *)p_img_hdr,
		sizeof(struct vrx618_image_file_hdr_s)/sizeof(IFX_uint32_t), "IMG Header");

	if (p_file->size_byte != p_img_hdr->img_full_size_byte)
	{
		PMI_USR_ERR(PMI, ("DL image setup - invalid image size = %d != %d (img full size)" PMI_CRLF,
		p_file->size_byte, p_img_hdr->img_full_size_byte));
		return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
	}

	if (p_img_hdr->hdr_size_byte != sizeof(struct vrx618_image_file_hdr_s))
	{
		PMI_USR_ERR(PMI, ("DL image setup - invalid image hdr size = %d != %d" PMI_CRLF,
		p_img_hdr->hdr_size_byte, (IFX_uint_t)sizeof(struct vrx618_image_file_hdr_s)));
		return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
	}
	switch (p_img_hdr->img_type)
	{
	case PMI_IMAGE_TYPE_VRX618:
		break;
	default:
		PMI_USR_ERR(PMI, ("DL image setup - invalid image type = 0x%X" PMI_CRLF,
		p_img_hdr->img_type));
		return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
	}
	if ((bootup_seq = image_bootup_seq_get(p_img_hdr)) < 0)
	{
		PMI_USR_ERR(PMI, ("DL image setup - invalid image bootup seq (product_id = %d" PMI_CRLF,
			p_img_hdr->product_id));
		return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
	}
	p_file->bootup_seq = (IFX_uint_t)bootup_seq;

	*p_img_size += sizeof(struct vrx618_image_file_hdr_s);

	return IFX_SUCCESS;
}

/* check image paging table (IPT) header
   -  */
PMI_STATIC IFX_int_t image_setup_ipt_hdr_check(
	struct pmi_file_s *p_file,
	IFX_uint_t dl_cntrl,
	IFX_uint_t *p_img_size,
	struct vrx618_image_ipt_hdr_s *p_ipt_hdr)
{
	IFX_uint_t img_size = *p_img_size + sizeof(struct vrx618_image_ipt_hdr_s);

	if (p_file->size_byte < img_size)
	{
		PMI_USR_ERR(PMI, ("DL image setup - invalid image size = %d < %d (img hdr(%d) + ipt hdr(%d))" PMI_CRLF,
		p_file->size_byte, img_size,
		(IFX_uint_t)sizeof(struct vrx618_image_file_hdr_s), (IFX_uint_t)sizeof(struct vrx618_image_ipt_hdr_s)));
		return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
	}
	(void)block_swap32((IFX_uint32_t *)p_ipt_hdr,
		sizeof(struct vrx618_image_ipt_hdr_s)/sizeof(IFX_uint32_t), "IPT Header");

	if (p_ipt_hdr->ipt_hdr_size_byte != sizeof(struct vrx618_image_ipt_hdr_s))
	{
		PMI_USR_ERR(PMI, ("DL image setup - invalid IPT hdr size = %d != %d" PMI_CRLF,
		p_ipt_hdr->ipt_hdr_size_byte, (IFX_uint_t)sizeof(struct vrx618_image_ipt_hdr_s)));
		return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
	}

	if (p_ipt_hdr->ipt_entry_size_byte != sizeof(struct vrx618_image_ipt_entry_s))
	{
		PMI_USR_ERR(PMI, ("DL image setup - invalid IPT entry size = %d != %d" PMI_CRLF,
		p_ipt_hdr->ipt_entry_size_byte, (IFX_uint_t)sizeof(struct vrx618_image_ipt_entry_s)));
		return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
	}
	*p_img_size = img_size;

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t image_setup_ipt_entries_check(
	struct pmi_file_s *p_file,
	IFX_uint_t dl_cntrl,
	IFX_uint_t *p_img_size,
	struct vrx618_image_file_hdr_s *p_file_hdr,
	struct vrx618_image_ipt_hdr_s *p_ipt_hdr,
	struct vrx618_image_ipt_entry_s *p_ipt_entries)
{
	IFX_uint_t i, prev_img_size, img_size = *p_img_size;
	IFX_uint32_t crc32 = 0;
	struct vrx618_image_ipt_entry_s *p_ipt_entry;

	prev_img_size = img_size;
	img_size += (p_ipt_hdr->ipt_entry_size_byte * p_ipt_hdr->ipt_num_of_entries);
	if (img_size < prev_img_size || p_file->size_byte < img_size)
	{
		PMI_USR_ERR(PMI, ("DL image setup - invalid image size = %d < %d (img hdr + ipt hdr + ipt[%d])" PMI_CRLF,
			p_file->size_byte, img_size, p_ipt_hdr->ipt_num_of_entries));
		return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
	}

	if ((p_ipt_hdr->ipt_crc32 != 0) && !(dl_cntrl & DSL_PMI_IOCTL_FW_DL_CRC_SKIP))
	{
		/* do CRC32 check */
		crc32 = pmios_crc32_calc_local(
			0, (IFX_char_t *)p_ipt_entries,
			(p_ipt_hdr->ipt_num_of_entries * sizeof(struct vrx618_image_ipt_entry_s)));
		if (crc32 != p_ipt_hdr->ipt_crc32)
		{
			PMI_USR_ERR(PMI, ("DL image setup - IPT CRC32 invalid (0x%08X != 0x%08X)" PMI_CRLF,
				p_ipt_hdr->ipt_crc32, crc32));
			return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
		}
	}
	else
	{
		PMI_USR_DBG(PMI, PMI_PRN_LOW,
			("DL image setup - IPT CRC32 %s" PMI_CRLF,
			(p_ipt_hdr->ipt_crc32 == 0) ? "not set" : "check skipped"));
	}

	(void)block_swap32(
		(IFX_uint32_t *)p_ipt_entries,
		(p_ipt_hdr->ipt_num_of_entries * sizeof(struct vrx618_image_ipt_entry_s)) / sizeof(IFX_uint32_t),
		"IPT Entries");

	for (i = 0; i < p_ipt_hdr->ipt_num_of_entries; i++)
	{
		p_ipt_entry = &p_ipt_entries[i];

		if (p_ipt_entry->cntrl_flags & VRX618_IMG_IPT_ENTRY_CNTRL_DEFAULT)
			{p_file->num_of_def_pages++;}
		if (p_ipt_entry->cntrl_flags & VRX618_IMG_IPT_ENTRY_CNTRL_BOOT)
			{p_file->num_of_boot_pages++;}
		if (p_ipt_entry->cntrl_flags & VRX618_IMG_IPT_ENTRY_CNTRL_SET_MASK)
			{continue;}

		img_size += p_ipt_entry->page_size_byte;
		if (p_file->size_byte < img_size)
		{
			PMI_USR_ERR(PMI,
				("DL image setup - invalid image size = %d < %d (img hdr + ipt hdr + ipt[%d] + page[%d])" PMI_CRLF,
				p_file->size_byte, img_size, p_ipt_hdr->ipt_num_of_entries, i));
			return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
		}

		if ((p_ipt_entry->page_crc32 != 0) && !(dl_cntrl & DSL_PMI_IOCTL_FW_DL_CRC_SKIP))
		{
			crc32 = pmios_crc32_calc_local(
				0, (IFX_char_t *)&p_file->p_data[p_ipt_entry->src_off],
				p_ipt_entry->page_size_byte);
			if (crc32 != p_ipt_entry->page_crc32)
			{
				PMI_USR_ERR(PMI, ("DL image setup - Page[%d] CRC32 invalid (0x%08X != 0x%08X)" PMI_CRLF,
					i, p_ipt_entry->page_crc32, crc32));
				return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
			}
		}
		else
		{
			PMI_USR_DBG(PMI, PMI_PRN_LOW,
				("DL image setup - Page[%d] CRC32 %s" PMI_CRLF,
				i, (p_ipt_entry->page_crc32 == 0) ? "not set" : "check skipped"));
		}
		(void)block_swap32(
			(IFX_uint32_t *)&p_file->p_data[p_ipt_entry->src_off],
			p_ipt_entry->page_size_byte / sizeof(IFX_uint32_t), IFX_NULL);
	}

#	if (DSL_PMI_SIMULATION == 1)
	switch (p_file->bootup_seq)
	{
	case PMI_DSL_FW_BOOTUP_SEQ_0:
		if ((p_file->num_of_def_pages == 0) && !(dl_cntrl & DSL_PMI_IOCTL_FW_DL_SIM_START))
		{
			PMI_USR_ERR(PMI,
				("DL image setup - invalid image, bootup=0 no, default page found" PMI_CRLF));
			return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
		}
		break;
	case PMI_DSL_FW_BOOTUP_SEQ_1:
		if ((p_file->num_of_boot_pages == 0) && !(dl_cntrl & DSL_PMI_IOCTL_FW_DL_SIM_START))
		{
			PMI_USR_ERR(PMI,
				("DL image setup - invalid image, bootup=0 no, boot page found" PMI_CRLF));
			return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
		}
		break;
	default:
		return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
	}
#	else
	switch (p_file->bootup_seq)
	{
	case PMI_DSL_FW_BOOTUP_SEQ_0:
		if (p_file->num_of_def_pages == 0)
		{
			PMI_USR_ERR(PMI,
				("DL image setup - invalid image, bootup=0 no, default page found" PMI_CRLF));
			return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
		}
		break;
	case PMI_DSL_FW_BOOTUP_SEQ_1:
		if (p_file->num_of_boot_pages == 0)
		{
			PMI_USR_ERR(PMI,
				("DL image setup - invalid image, bootup=0 no, boot page found" PMI_CRLF));
			return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
		}
		break;
	default:
		return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
	}
#	endif	/* if (DSL_PMI_SIMULATION == 1) */

	*p_img_size = img_size;

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t image_setup(
	IFX_uint_t dl_cntrl,
	struct pmi_file_s *p_file)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t img_size = 0;

	struct vrx618_image_file_hdr_s *p_img_hdr;
	struct vrx618_image_ipt_hdr_s *p_ipt_hdr;
	struct vrx618_image_ipt_entry_s *p_ipt_entries;

	p_img_hdr = (struct vrx618_image_file_hdr_s *)p_file->p_data;
	if ((retval = image_setup_img_hdr_check(
			p_file, dl_cntrl, &img_size, p_img_hdr)) != IFX_SUCCESS)
		{return retval;}

	p_ipt_hdr = (struct vrx618_image_ipt_hdr_s *)&p_img_hdr[1];
	if ((retval = image_setup_ipt_hdr_check(
			p_file, dl_cntrl, &img_size, p_ipt_hdr)) != IFX_SUCCESS)
		{return retval;}

	p_ipt_entries = (struct vrx618_image_ipt_entry_s *)&p_ipt_hdr[1];
	if ((retval = image_setup_ipt_entries_check(
			p_file, dl_cntrl, &img_size, p_img_hdr,
			p_ipt_hdr, p_ipt_entries)) != IFX_SUCCESS)
		{return retval;}

	p_file->p_img_hdr = p_img_hdr;
	p_file->p_ipt_hdr = p_ipt_hdr;
	p_file->p_ipt_entries = p_ipt_entries;
	p_file->crc_valid = 1;

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t image_show(
	struct pmi_file_s *p_file,
	IFX_int_t img_num)
{
	IFX_uint_t i, img_size = 0;
	struct vrx618_image_file_hdr_s *p_img_hdr;
	struct vrx618_image_ipt_hdr_s *p_ipt_hdr;
	struct vrx618_image_ipt_entry_s *p_ipt_entries;

	PMI_USR_DBG(PMI, PMI_PRN_HIGH,
		("DL image[%02d]: size_byte=%d, in_drv_space=%d, crc_valid=%d" PMI_CRLF
		 "\tuse_cnt=%d, num_of_def_pages=%d, num_of_boot_pages=%d" PMI_CRLF,
		img_num,
		p_file->size_byte, p_file->in_drv_space, p_file->crc_valid,
		p_file->use_cnt, p_file->num_of_def_pages, p_file->num_of_boot_pages));

	if (!p_file->p_data)
	{
		PMI_USR_ERR(PMI,
			("DL image[%02d]: missing data" PMI_CRLF, img_num));
		return IFX_ERROR;
	}

	if (p_file->p_img_hdr)
	{
		p_img_hdr = p_file->p_img_hdr;
	}
	else
	{
		if ((img_size +
				sizeof(struct vrx618_image_file_hdr_s)) < img_size ||
			 p_file->size_byte < (img_size +
				sizeof(struct vrx618_image_file_hdr_s)))
		{
			PMI_USR_ERR(PMI,
				("DL image[%02d]: less data (img file hdr)" PMI_CRLF, img_num));
			return IFX_ERROR;
		}
		p_img_hdr = (struct vrx618_image_file_hdr_s *)p_file->p_data;
	}
	img_size += sizeof(struct vrx618_image_file_hdr_s);
	PMI_USR_DBG(PMI, PMI_PRN_HIGH,
		("=== Image File Header ===" PMI_CRLF
		 "\timg_type=0x%08X, hdr_size_byte=%d, img_full_size_byte=%d" PMI_CRLF
		 "\tfeature_id=0x%08X img_build_info=0x%08X, product_id=0x%08X" PMI_CRLF
		 "\tfw_vers(hi|lo)=0x%08X|0x%08X" PMI_CRLF,
		p_img_hdr->img_type, p_img_hdr->hdr_size_byte, p_img_hdr->img_full_size_byte,
		p_img_hdr->feature_id, p_img_hdr->img_build_info, p_img_hdr->product_id,
		p_img_hdr->fw_vers_hi, p_img_hdr->fw_vers_lo));

	if (p_file->p_ipt_hdr)
	{
		p_ipt_hdr = p_file->p_ipt_hdr;
	}
	else
	{
		if ((img_size + sizeof(struct vrx618_image_ipt_hdr_s)) < img_size ||
			p_file->size_byte < (img_size + sizeof(struct vrx618_image_ipt_hdr_s)))
		{
			PMI_USR_ERR(PMI,
				("DL image[%02d]: less data (ipt hdr)" PMI_CRLF, img_num));
			return IFX_ERROR;
		}
		p_ipt_hdr = (struct vrx618_image_ipt_hdr_s *)&p_file->p_data[img_size];
	}
	img_size += sizeof(struct vrx618_image_ipt_hdr_s);
	PMI_USR_DBG(PMI, PMI_PRN_HIGH,
		("=== Image Page Table (IPT) Header ===" PMI_CRLF
		 "\thdr_size_byte=%d, entry_size_byte=%d, num_of_entries=%d" PMI_CRLF
		 "\tstart_addr=0x%08X, mb_descr_addr=0x%08X" PMI_CRLF
		 "\tarc_p0_main=0x%08X, arc_p1_main=0x%08X, pp32_main=0x%08X" PMI_CRLF
		 "\tcrc32=0x%08X, ipt_max_ipt_buf_size=0x%08X" PMI_CRLF,
		p_ipt_hdr->ipt_hdr_size_byte, p_ipt_hdr->ipt_entry_size_byte,
		p_ipt_hdr->ipt_num_of_entries,
		p_ipt_hdr->ipt_start_addr, p_ipt_hdr->ipt_mb_descr_addr,
		p_ipt_hdr->ipt_arc_p0_main, p_ipt_hdr->ipt_arc_p1_main,
		p_ipt_hdr->ipt_pp32_main, p_ipt_hdr->ipt_crc32, p_ipt_hdr->ipt_max_ipt_buf_size));

	if (p_file->p_ipt_entries)
	{
		p_ipt_entries = p_file->p_ipt_entries;
	}
	else
	{
		if ((img_size +
				(sizeof(struct vrx618_image_ipt_entry_s) * p_ipt_hdr->ipt_num_of_entries)) < img_size ||
			 p_file->size_byte < (img_size +
				(sizeof(struct vrx618_image_ipt_entry_s) * p_ipt_hdr->ipt_num_of_entries)))
		{
			PMI_USR_ERR(PMI,
				("DL image[%02d]: less data (ipt entries)" PMI_CRLF, img_num));
			return IFX_ERROR;
		}
		p_ipt_entries = (struct vrx618_image_ipt_entry_s *)&p_file->p_data[img_size];
	}

	PMI_USR_DBG(PMI, PMI_PRN_HIGH,
		("=== Image Page Table Entries ===" PMI_CRLF));
	for (i = 0; i < p_ipt_hdr->ipt_num_of_entries; i++)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("[%02d]: cntrl_flags=0x%08X, page_crc32=0x%08X" PMI_CRLF
			 "\tsrc_off=0x%08X, dest_addr=0x%08X, page_size_byte=0x%08X (%d)" PMI_CRLF,
			i, p_ipt_entries[i].cntrl_flags, p_ipt_entries[i].page_crc32,
			p_ipt_entries[i].src_off, p_ipt_entries[i].dest_addr,
			p_ipt_entries[i].page_size_byte, p_ipt_entries[i].page_size_byte));

		if ((p_ipt_entries[i].src_off + p_ipt_entries[i].page_size_byte) > p_file->size_byte)
		{
			PMI_USR_ERR(PMI,
				("[%02d]: error - page out of image size" PMI_CRLF, i));
		}
	}

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t dwld_ipt_hdr_table_load_to_dev(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_file_s *p_file,
	struct vrx618_image_ipt_hdr_s *p_ipt_hdr,
	struct vrx618_image_ipt_entry_s *p_ipt_entries)
{
	IFX_int_t retval = 0;
	IFX_uint32_t dev_addr24;

	dev_addr24 = drv_pmi_addr_pss_to_dev24(p_ipt_hdr->ipt_start_addr);

	/* write IPT header to the FW destionation
	   ---> required to get the number of table entries */
	if ((retval = dsl_pmi_devmem24_write32(
		p_device, dev_addr24, PMI_DRV_APR_IDX_CTRL_USR,
		sizeof(struct vrx618_image_ipt_hdr_s) / sizeof(IFX_uint32_t),
		(IFX_uint32_t *)p_ipt_hdr)) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] DL image - IPT hdr load failed" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return retval;
	}

	/* write IPT to the FW destionation */
	dev_addr24 += sizeof(struct vrx618_image_ipt_hdr_s);
	if ((retval = dsl_pmi_devmem24_write32(
		p_device, dev_addr24, PMI_DRV_APR_IDX_CTRL_USR,
		(p_ipt_hdr->ipt_entry_size_byte * p_ipt_hdr->ipt_num_of_entries) / sizeof(IFX_uint32_t),
		(IFX_uint32_t *)p_ipt_entries)) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] DL image - IPT load failed" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return retval;
	}

	return IFX_SUCCESS;
}


PMI_STATIC IFX_int_t dwld_page_load_to_dev(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_file_s *p_file,
	struct vrx618_image_ipt_entry_s *p_ipt_entry)
{
	IFX_int_t retval = 0;
	IFX_uint32_t dev_addr24;
	IFX_uint32_t *p_page;

	if (p_ipt_entry->cntrl_flags & VRX618_IMG_IPT_ENTRY_CNTRL_SET_MASK)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] DL image - load Code page failed (invalid cntrl)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_INTERNAL);
	}

	dev_addr24 = drv_pmi_addr_pss_to_dev24(p_ipt_entry->dest_addr);
	p_page = (IFX_uint32_t *)&p_file->p_data[p_ipt_entry->src_off];

	PMI_USR_DBG(PMI, PMI_PRN_LOW,
		("Dev[%02d] DL page load - destaddr=0x%08X (0x%08X), size=0x%06X (%d)" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), p_ipt_entry->dest_addr, dev_addr24,
		p_ipt_entry->page_size_byte, p_ipt_entry->page_size_byte));

#if 0
	/* Show FW Mailbox descriptor */
	{
		unsigned int i;
		if (dev_addr24 == 0x00410000)
		{
			printf("Dev[%02d] DL image - load Code page - dest = 0x%08X\n",
				DRV_PMI_DEVICE_NUM_GET(p_device), p_ipt_entry->dest_addr);
			for (i = 0; i < 10; i++)
			{
				printf("[%2d] = 0x%08X\n", i, p_page[i]);
			}
		}
	}
#endif

	if ((retval = dsl_pmi_devmem24_write32(
		p_device, dev_addr24, PMI_DRV_APR_IDX_CTRL_USR,
		p_ipt_entry->page_size_byte / sizeof(IFX_uint32_t),
		p_page)) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] DL image - load Code page failed (dest=0x%X)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_ipt_entry->dest_addr));
		return retval;
	}

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t dwld_page_init_on_dev(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_file_s *p_file,
	struct vrx618_image_ipt_entry_s *p_ipt_entry)
{
	IFX_int_t retval = 0;
	IFX_uint_t i;
	IFX_uint32_t dev_addr24, pattern = 0;

	switch (p_ipt_entry->cntrl_flags & VRX618_IMG_IPT_ENTRY_CNTRL_SET_MASK)
	{
	case VRX618_IMG_IPT_ENTRY_CNTRL_INIT:
	{
		dev_addr24 = drv_pmi_addr_pss_to_dev24(p_ipt_entry->dest_addr);
		PMI_USR_DBG(PMI, PMI_PRN_LOW,
			("Dev[%02d] DL page init - destaddr=0x%08X (0x%08X), size=0x%06X (%d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_ipt_entry->dest_addr, dev_addr24,
			p_ipt_entry->page_size_byte, p_ipt_entry->page_size_byte));

		pmios_memset(&pattern, (p_ipt_entry->src_off & 0xFF), sizeof(IFX_uint32_t));
		for (i = 0; i < (p_ipt_entry->page_size_byte / sizeof(IFX_uint32_t)); i++)
		{
			if ((retval = dsl_pmi_devmem24_write32(
					p_device, dev_addr24, PMI_DRV_APR_IDX_CTRL_USR,
					1, &pattern)) != IFX_SUCCESS)
				{break;}
			dev_addr24 += 4;
		}
		break;
	}

	case VRX618_IMG_IPT_ENTRY_CNTRL_INC:
	{
		IFX_uint32_t tmp = p_ipt_entry->src_off & 0xFF;

		dev_addr24 = drv_pmi_addr_pss_to_dev24(p_ipt_entry->dest_addr);
		for (i = 0; i < (p_ipt_entry->page_size_byte / sizeof(IFX_uint32_t)); i++)
		{
			pattern =  ((tmp + 0) & 0xFF) | (((tmp + 1) & 0xFF) << 8)
				| (((tmp + 2) & 0xFF) << 16) | (((tmp + 3) & 0xFF) << 24);
			if ((retval = dsl_pmi_devmem24_write32(
					p_device, dev_addr24, PMI_DRV_APR_IDX_CTRL_USR,
					1, &pattern)) != IFX_SUCCESS)
				{break;}
			dev_addr24 += 4;
			tmp += 4;
		}
		break;
	}

	default:
		PMI_USR_ERR(PMI,
			("Dev[%02d] DL image - init page (dest=0x%X) invalid (cntrl=0x%X)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_ipt_entry->dest_addr,
			p_ipt_entry->cntrl_flags));
		return PMI_ERR(RET_PMI_INTERNAL);
	}

	if (retval != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] DL image - init page (dest=0x%X) failed "
			"(cntrl=0x%X, addr24=0x%08X, pattern=0x%08X)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_ipt_entry->dest_addr,
			p_ipt_entry->cntrl_flags, dev_addr24, pattern));
	}


	return retval;
}

/*
   Release the selected image from driver space.
*/
IFX_int_t pmi_dwld_image_release(
	const IFX_uint8_t dev_num,
	IFX_uint8_t img_num)
{
	struct pmi_file_s *p_file;

	if (img_num >= PMI_NUM_OF_FW_FILES)
	{
		return PMI_ERR(RET_PMI_INTERNAL);
	}
	p_file = &pmi_file[img_num];

	if (p_file->p_data && p_file->in_drv_space)
	{
		dsl_pmi_fw_img_buffer_free(dev_num, &p_file->p_data, p_file->size_byte);
	}
	pmios_memset(p_file, 0x00, sizeof(struct pmi_file_s));

	return IFX_SUCCESS;
}

/*
   Check and set the given image.
*/
PMI_STATIC __maybe_unused IFX_int_t pmi_dwld_image_show(
	IFX_uint8_t img_num)
{
	struct pmi_file_s *p_file;

	if (img_num >= PMI_NUM_OF_FW_FILES)
	{
		PMI_USR_ERR(PMI, ("DL image show - invalid image num %d" PMI_CRLF, img_num));
		return PMI_ERR(RET_PMI_INTERNAL);
	}
	p_file = &pmi_file[img_num];

	return image_show(p_file, img_num);
}

/*
   Check and set the given image.
*/
IFX_int_t pmi_dwld_image_setup(
	IFX_uint8_t img_num,
	IFX_uint_t dl_cntrl,
	IFX_uint8_t *p_data,
	IFX_uint_t size_byte,
	IFX_char_t *p_fw_file_name,
	IFX_boolean_t b_tranfere)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t mem_size_byte = 0;
	IFX_uint8_t *p = IFX_NULL;
	struct pmi_file_s *p_file;
	IFX_boolean_t b_in_drv_space = IFX_FALSE;

	if (img_num >= PMI_NUM_OF_FW_FILES)
	{
		PMI_USR_ERR(PMI, ("DL image set - invalid image num %d" PMI_CRLF, img_num));
		return PMI_ERR(RET_PMI_INTERNAL);
	}

	/* do not reopen the current FW file if already loaded (continue only if
	   the image is provided explicitly via a buffer (in p_data) or the REFRESH
	   flag is set */
	if (p_data == IFX_NULL && (dl_cntrl & DSL_PMI_IOCTL_FW_DL_IMG_REFRESH) == 0 &&
		pmi_file[img_num].p_data != IFX_NULL)
	{
		/* requested image already loaded, unprotect for typical (re)load
			modifications */
		PMI_USR_DBG(PMI, PMI_PRN_LOW,
			("DL image set - image num %d already loaded" PMI_CRLF, img_num));
		return IFX_SUCCESS;
	}

	/* if the passed image is NULL load FW via the Kernel API */
	if (!p_data || !size_byte || (size_byte & 0x3))
	{
		if (p_fw_file_name == IFX_NULL || *p_fw_file_name == '\0')
		{
			p_fw_file_name = (IFX_char_t *)&DSL_PMI_G_CFG_FW_FILE_NAME;
		}

		/* here we need a dev_num only temporary (request_firmware requires
			it but after getting the image we copy it and release the Linux
			resources) so we can use dev0 because it will be always created
			(it is the entry point for further configurations) */
		if ((retval = dsl_pmi_fw_file_load(
				/*dev_num*/0, (const IFX_char_t *)DSL_PMI_G_CFG_FW_DIR_NAME,
				(const IFX_char_t *)p_fw_file_name,
				sizeof(pmi_file[img_num].fw_full_name),
				pmi_file[img_num].fw_full_name,
				&size_byte, &p_data)) != IFX_SUCCESS ||
			(!p_data || !size_byte || (size_byte & 0x3)))
		{
			PMI_USR_ERR(PMI, ("DL image set - invalid image stats" PMI_CRLF));
			PMI_STAT_FL_ERR_INC(p_dsl_pmi_drv_dev_context[0]);
			return PMI_ERR(RET_PMI_INVAL_ARGS);
		}
		PMI_STAT_FL_INC(p_dsl_pmi_drv_dev_context[0]);

		/* image already in the kernel space, no need to copy */
		b_in_drv_space = IFX_TRUE;
	}

	p_file = &pmi_file[img_num];
	(void)pmi_dwld_image_release(/*dev_num*/0, img_num);
	if (b_in_drv_space)
	{
		p_file->p_data = p_data;
		p_file->size_byte = size_byte;
		p_file->in_drv_space = IFX_TRUE;
	}
	else
	{
		if (b_tranfere)
		{
			mem_size_byte = (size_byte & 0x3) ? size_byte + 2 : size_byte;
			if (dsl_pmi_fw_img_buffer_alloc(
					/*dev_num*/0, mem_size_byte, &p)!= IFX_SUCCESS || !p)
			{
				PMI_USR_ERR(PMI, ("DL image set - can't mem alloc" PMI_CRLF));
				return PMI_ERR(RET_PMI_MEM);
			}
			p[(mem_size_byte / sizeof(IFX_uint32_t)) - 1] = 0; /* in case of 16bit aligned images, clear last word */
			(void)pmios_cpy_from_user(p, p_data, size_byte);
			p_file->p_data = (IFX_uint8_t *)p;
			p_file->size_byte = mem_size_byte;
			p_file->in_drv_space = IFX_TRUE;
		}
		else
		{
			p_file->p_data = p_data;
			p_file->size_byte = size_byte;
			p_file->in_drv_space = IFX_FALSE;

			PMI_USR_ERR(PMI, (
				"DL image set - keep image in user space not supported" PMI_CRLF));
			return PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
		}
	}

	/* image setup, check hdr, - check CRC */
	retval = image_setup(dl_cntrl, p_file);

#if (DSL_PMI_SUPPORT_MEMORY_PROTECTION == 1)
	/* set protection */
	(void)dsl_pmi_fw_img_buffer_protect(
		/*dev_num*/0, &p_file->p_data, DSL_PMI_ROUNDUP4K(p_file->size_byte));
#endif

	if (dl_cntrl & DSL_PMI_IOCTL_FW_DL_IMG_SHOW)
		{(void)image_show(p_file, img_num);}

	return retval;
}

/*
   Uploads the default and image pages of a previous set image to the device.
*/
IFX_int_t pmi_dwld_image_load(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint8_t img_num)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t i, apr_idx = PMI_DRV_APR_IDX_CTRL_USR;
	unsigned int ipt_entry_cntrl = VRX618_IMG_IPT_ENTRY_CNTRL_DEFAULT;
	struct pmi_file_s *p_file;
	struct vrx618_image_ipt_hdr_s *p_ipt_hdr;
	struct vrx618_image_ipt_entry_s *p_ipt_entries;

	if (img_num >= PMI_NUM_OF_FW_FILES)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] DL image load - invalid image num = %d" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), img_num));
		return PMI_ERR(RET_PMI_INTERNAL);
	}
	p_file = &pmi_file[img_num];

	if (!p_file->in_drv_space)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] DL image load - keep image in user space not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	}

	if (!p_file->crc_valid)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] DL image load - image check failed" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
	}

	p_ipt_hdr = p_file->p_ipt_hdr;
	p_ipt_entries = p_file->p_ipt_entries;

	switch (p_file->bootup_seq)
	{
	case PMI_DSL_FW_BOOTUP_SEQ_0:
		ipt_entry_cntrl = VRX618_IMG_IPT_ENTRY_CNTRL_DEFAULT;
		break;
	case PMI_DSL_FW_BOOTUP_SEQ_1:
	default:
		ipt_entry_cntrl = VRX618_IMG_IPT_ENTRY_CNTRL_BOOT;
	}

	/* Load the default code pages
	   - load default pages to the device
	   - setup default init pages (init/inc) */
	for (i = 0; i < p_ipt_hdr->ipt_num_of_entries; i++)
	{
		if (!(p_ipt_entries[i].cntrl_flags & ipt_entry_cntrl))
			{continue;}
		switch (p_ipt_entries[i].cntrl_flags & VRX618_IMG_IPT_ENTRY_CNTRL_SET_MASK)
		{
		case 0:
			retval = dwld_page_load_to_dev(
				p_device, p_file, &p_ipt_entries[i]);
			break;
		case VRX618_IMG_IPT_ENTRY_CNTRL_INIT:
		case VRX618_IMG_IPT_ENTRY_CNTRL_INC:
			retval = dwld_page_init_on_dev(
				p_device, p_file, &p_ipt_entries[i]);
			break;
		default:
			PMI_USR_ERR(PMI,
				("Dev[%02d] DL image load - page[%d] invalid" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), i));
			return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
		}

		if (retval != IFX_SUCCESS)
		{
			PMI_USR_ERR(PMI,
				("Dev[%02d] DL image load - page[%d] load failed (cntrl=0x%X)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), i,
				p_ipt_entries[i].cntrl_flags));
			break;
		}
	}

	/* load Image Paging table to the device */
	if ((retval = dwld_ipt_hdr_table_load_to_dev(
			p_device, p_file,
			p_ipt_hdr, p_ipt_entries)) != IFX_SUCCESS)
		{return retval;}

	/* Init the PSS0 Ctrl register with the start address of the FW (!=0) */
	if ((retval = dsl_pmi_dev_reg_set(p_device,
		e_dsl_pmi_reg_type_pss_gpr, e_pss_gpr_reg_gpr1_arc0_fw_start,
		apr_idx, p_ipt_hdr->ipt_arc_p0_main)) != IFX_SUCCESS)
	{
			PMI_USR_ERR(PMI,
				("Dev[%02d] DL image load - set P0 FW Start failed" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
		return retval;
	}

	/* ToDo: write start address of P1 to GPR2 register */

	/* ToDo: clarify - set BAR Shadow register */

#if (DSL_PMI_SIMULATION == 1)
	/* Simulation - set some FW internal defines from the FW image */
	(void)pmi_sim_platform_fw_boot_cfg_set(
		DRV_PMI_DEV_VIRT_ADDR_LOW_GET(p_device),
		DRV_PMI_DEVICE_NUM_GET(p_device),
		2 /* n_page_req - for testing Codeswap */,
		p_ipt_hdr->ipt_start_addr);
#endif	/* #if (DSL_PMI_SIMULATION == 1) */

	return retval;
}

/*
   Upload a give code page to the device

note:
   Called on interrupt level !!!
*/
IFX_int_t pmi_dwld_page_req_process(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_msg_code_page_req_s *p_page_req)
{
	IFX_int_t retval = 0;
	IFX_uint_t img_num = p_device->fw_cntrl.img_num, apr_idx;
	IFX_uint32_t dev_addr24;
	struct pmi_file_s *p_file = IFX_NULL;
	IFX_uint32_t *p_page = IFX_NULL;

	if (img_num >= PMI_NUM_OF_FW_FILES)
	{
		PMI_INT_ERR(PMI, ("Dev[%02d] DL page req - invalid image num = %d" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), img_num));
		return PMI_ERR(RET_PMI_INTERNAL);
	}
	p_file = &pmi_file[img_num];

	if ((p_page_req->src_off + p_page_req->page_size_byte) > p_file->size_byte)
	{
		PMI_INT_ERR(PMI, ("Dev[%02d] DL page req - invalid page req (off=0x%0X, pg_size=0x%X, img_size=0x%X" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device),
			p_page_req->src_off, p_page_req->page_size_byte,
			p_file->size_byte));
		return PMI_ERR(RET_PMI_INTERNAL);
	}
	dev_addr24 = drv_pmi_addr_pss_to_dev24(p_page_req->dest_addr);
	p_page = (IFX_uint32_t *)&p_file->p_data[p_page_req->src_off];

	PMI_INT_DBG(PMI, PMI_PRN_LOW,
		("Dev[%02d] DL page req - destaddr=0x%08X (0x%08X), size=0x%06X (%d)" PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), p_page_req->dest_addr, dev_addr24,
		p_page_req->page_size_byte, p_page_req->page_size_byte));

	/* ToDo: Interrupt mode - APR protection required
	apr_idx = (DRV_PMI_BND_TYPE_ISMASTER(p_device) ?
		PMI_DRV_APR_IDX_CTRL_USR : PMI_DRV_APR_IDX_CTRL_INT;
	*/
	apr_idx = PMI_DRV_APR_IDX_CTRL_INT;
	if ((retval = dsl_pmi_devmem24_write32(
		p_device, dev_addr24, apr_idx,
		p_page_req->page_size_byte / sizeof(IFX_uint32_t), p_page)) != IFX_SUCCESS)
	{
		PMI_INT_ERR(PMI, ("Dev[%02d] DL page req - load Code page failed (dest=0x%X)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_page_req->dest_addr));
		return retval;
	}

	return IFX_SUCCESS;
}

/*
   Start the given device

   Trigger ARC Start:
   - set BAR Shadow register
   - trigger ARC0 start
*/
IFX_int_t pmi_dwld_device_start(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint8_t img_num)
{
	IFX_int_t retval;
	struct pmi_file_s *p_file;

	if (img_num >= PMI_NUM_OF_FW_FILES)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] DL device start - invalid image num = %d" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), img_num));
		return PMI_ERR(RET_PMI_INTERNAL);
	}
	p_file = &pmi_file[img_num];

	if (p_file->p_ipt_hdr == IFX_NULL)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] DL device start - missing image setup (img num = %d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), img_num));
		return PMI_ERR(RET_PMI_INTERNAL);
	}

	DRV_PMI_FW_CNTRL_STATE_SET(p_device, e_pmi_dwld_state_init_fw_detect);
	if ((retval = dsl_pmi_device_start(
			p_device, PMI_HOST_REG_START_STOP_START0)) != IFX_SUCCESS)
		{return retval;}

	DRV_PMI_FW_CNTRL_STATE_SET(p_device, e_pmi_dwld_state_start_done);

	/* wait for start indication */
	if (p_file->bootup_seq == PMI_DSL_FW_BOOTUP_SEQ_1)
	{
		IFX_uint_t wait_cnt = 3, apr_idx = PMI_DRV_APR_IDX_CTRL_USR;
		IFX_uint32_t reg_gpr0 = 0;

		while (wait_cnt > 0)
		{
			reg_gpr0 = 0;
			if ((retval = dsl_pmi_dev_reg_get(p_device,
				e_dsl_pmi_reg_type_pss_gpr, e_pss_gpr_reg_gpr0,
				apr_idx, &reg_gpr0)) != IFX_SUCCESS)
			{
				PMI_USR_ERR(PMI, ("Dev[%02d] DL device start - get P0 start indication failed (ret=%d)" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device), retval));
				return retval;
			}
			if ((reg_gpr0 & PMI_PSS_REG_GPR0_P0_RDY))
				{break;}

			pmios_sleep_ms(10);
			wait_cnt--;
		}
		if (!(reg_gpr0 & PMI_PSS_REG_GPR0_P0_RDY))
		{
			PMI_USR_ERR(PMI, ("Dev[%02d] DL device start - missing P0 start indication" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
			return PMI_ERR(RET_PMI_DL_NO_RESPONSE);
		}
		DRV_PMI_FW_CNTRL_STATE_SET(p_device, e_pmi_dwld_state_p0_run);
	}

	if ((retval = dsl_pmi_device_fw_info_read(
			p_device, p_file->p_ipt_hdr->ipt_mb_descr_addr)) != IFX_SUCCESS)
		{return retval;}

	return retval;
}

IFX_int_t pmi_dwld_image_bootup_seq_get(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint8_t img_num)
{
	struct pmi_file_s *p_file;

	if (img_num >= PMI_NUM_OF_FW_FILES)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] DL image bootup seqence get - invalid image num = %d" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), img_num));
		return PMI_ERR(RET_PMI_INTERNAL);
	}

	p_file = &pmi_file[img_num];
	if (p_file->p_ipt_hdr == IFX_NULL)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] DL image bootup seqence get - missing image setup (img num = %d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), img_num));
		return PMI_ERR(RET_PMI_INTERNAL);
	}
	return (IFX_int_t)p_file->bootup_seq;
}

#if (DSL_PMI_SUPPORT_FLASH_PROGRAMMING == 1)
IFX_int_t pmi_dwld_fw_fl_transfer(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint8_t img_num)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct pmi_file_s *p_file;

	if (img_num >= PMI_NUM_OF_FW_FILES)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] DL image load - invalid image num = %d" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), img_num));
		return PMI_ERR(RET_PMI_INTERNAL);
	}
	p_file = &pmi_file[img_num];

	if (!p_file->in_drv_space)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] DL image load - keep image in user space not supported" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	}

	if (!p_file->crc_valid)
	{
		PMI_USR_ERR(PMI, ("Dev[%02d] DL image load - image check failed" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_DL_IMAGE_INVALID);
	}

	retval = pmi_fw_flash_file_transfer(
				p_device,
				&(p_device->fw_fl_cntrl.buffer_cntrl),
				p_file->p_data,
				p_file->size_byte);

	return retval;
}
#endif /* #if (DSL_PMI_SUPPORT_FLASH_PROGRAMMING == 1) */


