#ifndef _DRV_DSL_PMI_FW_DEFINES_H
#define _DRV_DSL_PMI_FW_DEFINES_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Phy Management Interface (PMI) Driver - common FW related defines.
*/

#ifdef __cplusplus
   extern "C" {
#endif

#include "dsl_pmi_msg_defines.h"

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

/* ====================================================
   VRX618 FW Info Header Descriptors

   All FW relevant information are collected in the so called FW info block, which
   is located within the device memory. The location of these block is set within
   the FW image header and will be read by the driver after the FW download.
   Each entry of the FW info block starts with a header structure (type and length).
   The termination is identified by a header entry wit type = 0 and length = 0.
*/

/** FW Info Block: Mailbox Descriptor entry - type */
#define PMI_DSL_FW_INFO_HDR_TYPE__MBOX_V0	0x0001
/** FW Info Block: Mailbox Descriptor entry - type */
#define PMI_DSL_FW_INFO_HDR_TYPE__MBOX_V1	0x0004
/** FW Info Block: Mailbox Descriptor entry - length */
#define PMI_DSL_FW_INFO_HDR_TYPE__MBOX_LEN	(sizeof(struct pmi_dsl_fw_info_descr_s))
/** FW Info Block: Version Number entry - type */
#define PMI_DSL_FW_INFO_HDR_TYPE__VERS_NR	0X0002
/** FW Info Block: Version Number entry - length */
#define PMI_DSL_FW_INFO_HDR_TYPE__VERS_NR_LEN	0x000C
/** FW Info Block: Version String entry - type */
#define PMI_DSL_FW_INFO_HDR_TYPE__VERS_STR	0X0003
/** FW Info Block: Version String entry - length */
#define PMI_DSL_FW_INFO_HDR_TYPE__VERS_STR_LEN	0x0050
/** FW Info Block: Dsh Dbg entry - type */
#define PMI_DSL_FW_INFO_HDR_TYPE__DSH_DBG	0x0006
/** FW Info Block: Dsh Dbg entry - length */
#define PMI_DSL_FW_INFO_HDR_TYPE__DSH_DBG_LEN	0x0008
/** FW Info Block: Breakpoints entry - type */
#define PMI_DSL_FW_INFO_HDR_TYPE__BRK_PTS	0x0008
/** FW Info Block: Breakpoints entry - length */
#define PMI_DSL_FW_INFO_HDR_TYPE__BRK_PTS_LEN	0x0014
/** FW Info Block: DRR Mbox entry - type */
#define PMI_DSL_FW_INFO_HDR_TYPE__DRR_MBOX	0x0009
/** FW Info Block: DRR Mbox entry - length */
#define PMI_DSL_FW_INFO_HDR_TYPE__DRR_MBOX_LEN	(sizeof(struct pmi_dsl_fw_info_drr_mb_descr_s))
/** FW Info Block: End entry - type */
#define PMI_DSL_FW_INFO_HDR_TYPE__END		0x0000
/** FW Info Block: End entry - length */
#define PMI_DSL_FW_INFO_HDR_TYPE__END_LEN	0x0000
/** FW Info Block: Max length (1K) */
#define PMI_DSL_FW_INFO_HDR__MAX_LEN_BYTE	0x0400

/** DSL FW Info Block - descriptor header */
struct pmi_dsl_fw_info_hdr_s
{
	/** DSL FW Info Block Header - type */
	unsigned short entry_type;
	/** DSL FW Info Block Header - length (byte) */
	unsigned short entry_len;
} __PACKED__;

/** DSL FW Info Block - mailbox descriptor */
struct pmi_dsl_fw_info_descr_s
{
	/** Host to Device mailbox addr (low word) */
	unsigned short h2d_mb_addr_low;
	/** Host to Device mailbox addr (high word) */
	unsigned short h2d_mb_addr_high;
	/** Host to Device mailbox size (low word) */
	unsigned short h2d_mb_size_low;
	/** Host to Device mailbox size (high word) */
	unsigned short h2d_mb_size_high;
	/** Device to Host mailbox addr (low word) */
	unsigned short d2h_mb_addr_low;
	/** Device to Host mailbox addr (high word) */
	unsigned short d2h_mb_addr_high;
	/** Device to Host mailbox size (low word) */
	unsigned short d2h_mb_size_low;
	/** Device to Host mailbox size (high word) */
	unsigned short d2h_mb_size_high;
} __PACKED__;

/** DSL FW Info Block - DRR mailbox descriptor */
struct pmi_dsl_fw_info_drr_mb_descr_s
{
	/** DRR version */
	unsigned short drr_mb_version;
	/** DRR Feature */
	unsigned short drr_mb_feature;
	/** DRR Base (low word) */
	unsigned short drr_mb_base_low;
	/** DRR Base (high word) */
	unsigned short drr_mb_base_high;
} __PACKED__;


/* ====================================================
   VRX618 FW file format

   +--------------------------------+
   | Image Header                   |
   | (ID, FW Version, ...)          |
   +--------------------------------+
   | Image Page Table Header        |
   |                                |
   +--------------------------------+
   | Image Page Table Entry 0       |
   | (offset, dest addr, size,      |
   |  cntrl flags, CRC)             |
   +--------------------------------+
   | Image Page Table Entry 1       |
   |                                |
   +--------------------------------+
   | ...                            |
   |                                |
   +--------------------------------+
   | Image Page Table Entry n       |
   |                                |
   +--------------------------------+
   | FW Code Page 0                 |
   +--------------------------------+
   | FW Code Page 0                 |
   +--------------------------------+
   |                                |
   +--------------------------------+
   | FW Code Page n                 |
   +--------------------------------+

*/

#define PMI_IMAGE_TYPE_VRX618	0x676D4940

/** Image File Header structure */
struct vrx618_image_file_hdr_s
{
	/** Unique number to identify the Image Format */
	unsigned int img_type;
	/** Header Size in Bytes */
	unsigned int hdr_size_byte;
	/** Total number of bytes including this header */
	unsigned int img_full_size_byte;
	/** Bit field with FW features */
	unsigned int feature_id;
	/** Build timestamp, inserted by the script */
	unsigned int img_build_info;
	/** Unique number to identify Device type */
	unsigned int product_id;
	/** Lower 32bit of the version number */
	unsigned int fw_vers_lo;
	/** Upper 32bit of the version number */
	unsigned int fw_vers_hi;
}  __PACKED__;

/** Image Paging Table (IPT) Header structure (obsulate) */
struct vrx618_image_ipt_hdr_v0_s
{
	/** IPT header size in byte */
	unsigned int ipt_hdr_size_byte;
	/** Size of each IPT entry in byte */
	unsigned int ipt_entry_size_byte;
	/** Total number of IPT entries in this image */
	unsigned int ipt_num_of_entries;
	/** Address on Device where IPT to be copied */
	unsigned int ipt_start_addr;
	/** Mailbox descriptor location on device */
	unsigned int ipt_mb_descr_addr;
	/** P0 FW Main entry function address */
	unsigned int ipt_arc_p0_main;
	/** P1 FW Main entry function address */
	unsigned int ipt_arc_p1_main;
	/** P32 FW Main entry function address */
	unsigned int ipt_pp32_main;
	/** Checksum over all IPT entries */
	unsigned int ipt_crc32;
}  __PACKED__;

/** Image Paging Table (IPT) Header structure */
struct vrx618_image_ipt_hdr_s
{
	/** IPT header size in byte */
	unsigned int ipt_hdr_size_byte;
	/** Size of each IPT entry in byte */
	unsigned int ipt_entry_size_byte;
	/** Total number of IPT entries in this image */
	unsigned int ipt_num_of_entries;
	/** Address on Device where IPT to be copied */
	unsigned int ipt_start_addr;
	/** Mailbox descriptor location on device */
	unsigned int ipt_mb_descr_addr;
	/** P0 FW Main entry function address */
	unsigned int ipt_arc_p0_main;
	/** P1 FW Main entry function address */
	unsigned int ipt_arc_p1_main;
	/** P32 FW Main entry function address */
	unsigned int ipt_pp32_main;
	/** Checksum over all IPT entries */
	unsigned int ipt_crc32;
	/** maximum ipt entries buffer size (used by the FW build process) */
	unsigned int ipt_max_ipt_buf_size;
}  __PACKED__;


/** Control Flag: marks a default page (required for startup) */
#define VRX618_IMG_IPT_ENTRY_CNTRL_DEFAULT	0x1
/** Control Flag: marks a init page:
    - initialize page before startup
    - destination: dest_addr
    - size:        page_size_byte
    - pattern:     src_off[7:0] */
#define VRX618_IMG_IPT_ENTRY_CNTRL_INIT		0x2
/** Control Flag: marks init incremental page
    - initialize page before startup with incremented values
    - destination: dest_addr
    - size:        page_size_byte
    - pattern:     src_off[7:0] */
#define VRX618_IMG_IPT_ENTRY_CNTRL_INC		0x4

/** Control Flag: marks a boot page (required for startup, new DL concept Flash/SPI) */
#define VRX618_IMG_IPT_ENTRY_CNTRL_BOOT		0x8


#define VRX618_IMG_IPT_ENTRY_CNTRL_SET_MASK \
	(VRX618_IMG_IPT_ENTRY_CNTRL_INIT | VRX618_IMG_IPT_ENTRY_CNTRL_INC)

/** Image Paging Table (IPT) Entry structure */
struct vrx618_image_ipt_entry_s
{
	/** Control flag, bit[0]=1, default page */
	unsigned int cntrl_flags;
	/** Byte offset from start of the Image File */
	unsigned int src_off;
	/** Absolute address on device memory */
	unsigned int dest_addr;
	/** Size of the page in Bytes */
	unsigned int page_size_byte;
	/** Checksum of the entire page */
	unsigned int page_crc32;
}  __PACKED__;


#ifdef __PACKED_DEFINED__
#	if !(defined (__GNUC__) || defined (__GNUG__))
#		pragma pack(pop)
#	endif
#	undef __PACKED__
#	undef __PACKED_DEFINED__
#endif


#ifdef __cplusplus
}
#endif

#endif      /* #ifndef _DRV_DSL_PMI_FW_DEFINES_H */



