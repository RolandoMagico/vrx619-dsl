#ifndef _DRV_DSL_VRX618_DP_ACA_FW_IF_H
#define _DRV_DSL_VRX618_DP_ACA_FW_IF_H
/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   DSL G.Fast VRX618 Datapath Driver - ACA FW image format and defines
*/

#ifdef __cplusplus
extern "C"
{
#endif

/* === ACA FW image format ===================

   +==========================+  Version 1         +==========================+  Version 2
   |  Version                 |  FW Image header   |  Magic                   |  FW Image header
   +--------------------------+  (20 Bytes)        +--------------------------+  (20 Bytes)
   |  Img Types / Soc Types   |                    |  Version Info            |
   +--------------------------+                    +--------------------------+
   |  Img Hdr Size            |                    |  Img Hdr Size            |
   +--------------------------+                    +--------------------------+
   |  FW Code Size            |                    |  FW Code Size            |
   +--------------------------+                    +--------------------------+
   |  Num of Sections         |                    |  Num of Sections         |
   +==========================+                    +==========================+
   |  Img Section ID x        |
   |  Section Data            |
   |  (ID specific)           |
   +--------------------------+
   |  Img Section ID y        |
   |  ...                     |
   |  ...                     |
   +--------------------------+
   |                          |
   ~                          ~
   ~                          ~
   |  ...                     |
   +--------------------------+
   |  ACA FW Code             |
   |  ...                     |
   +--------------------------+
   |  ACA FW Code             |
   |  ...                     |
   +--------------------------+
   |                          |
   ~                          ~
   ~                          ~
   |  ...                     |
   +--------------------------+
*/

/** ACA FW image format version 1 */
#define ACA_FW_FORMAT_VERS_V1	0x1
/** ACA FW image format version 2 */
#define ACA_FW_FORMAT_VERS_V2	0x2


/* Version Header Version 1
*/


/* ACA FW Image Header V1 - Version
    3      2 2        1
    1      4 3        5               0
   +--------|--------|--------|--------+
   |Bui Bra | Major  |     Minor       |
   |ld  nch |        |                 |
   +--------|--------|--------|--------+
*/
#define ACA_FW_IM_HDR_V1__VER_BUILD_GET(P_ACA_FW_IM_HDR_V1) \
	((((P_ACA_FW_IM_HDR_V1)->ver & 0xF0000000) >> 28) & 0x0000000F)
#define ACA_FW_IM_HDR_V1__VER_BRANCH_GET(P_ACA_FW_IM_HDR_V1) \
	((((P_ACA_FW_IM_HDR_V1)->ver & 0x0F000000) >> 24) & 0x0000000F)
#define ACA_FW_IM_HDR_V1__VER_MAJOR_GET(P_ACA_FW_IM_HDR_V1) \
	((((P_ACA_FW_IM_HDR_V1)->ver & 0x00FF0000) >> 16) & 0x000000FF)
#define ACA_FW_IM_HDR_V1__VER_MINOR_GET(P_ACA_FW_IM_HDR_V1) \
	((P_ACA_FW_IM_HDR_V1)->ver & 0x0000FFFF)

/* ACA FW Image Header V1 - Types
   +--------|--------|--------|--------+
   |   Img Type      |   Soc Type      |
   +--------|--------|--------|--------+
*/
#define ACA_FW_IM_HDR_V1__TYPE_IMG_GET(P_ACA_FW_IM_HDR_V1) \
	((((P_ACA_FW_IM_HDR_V1)->type & 0xFFFF0000) >> 16) & 0x0000FFFF)
#define ACA_FW_IM_HDR_V1__TYPE_SOC_GET(P_ACA_FW_IM_HDR_V1) \
	((P_ACA_FW_IM_HDR_V1)->type & 0x0000000F)

/** list of supported FW types (image version V1)
*/
enum aca_fw_img_type_v1_e
{
	e_aca_fw_img_type_v1_vrx518 = 0,
	e_aca_fw_img_type_v1_vrx618 = 1,
	e_aca_fw_img_type_v1_falcon = 2,
	e_aca_fw_img_type_v1_puma = 3
};
#define ACA_FW_IMG_TYPE_V1_FIRST	e_aca_fw_img_type_v1_vrx518
#define ACA_FW_IMG_TYPE_V1_LAST	e_aca_fw_img_type_v1_puma
#define ACA_FW_IMG_TYPE_V1_NAMES \
	{"img_vrx518", "img_vrx618", "img_falcon", "img_puma"}
#define ACA_FW_IMG_TYPE_V1_NAME_GET(IDX) \
	(((unsigned int)(IDX) > ACA_FW_IMG_TYPE_V1_LAST) ? "unknown" : p_dsl_dp_aca_fw_img_type_v1_names[IDX])

/** ACA FW Image Header V1 - SOC types
*/
enum aca_fw_soc_type_v1_e
{
	e_aca_fw_soc_type_v1_none = 0,
	e_aca_fw_soc_type_v1_xrx300 = 1,
	e_aca_fw_soc_type_v1_xrx500 = 2,
	e_aca_fw_soc_type_v1_puma = 4,
	e_aca_fw_soc_type_v1_5 = 5,
	e_aca_fw_soc_type_v1_6 = 6,
	e_aca_fw_soc_type_v1_7 = 7,
	e_aca_fw_soc_type_v1_3rd_party = 8
};
#define ACA_FW_SOC_TYPE_V1_FIRST	e_aca_fw_soc_type_v1_xrx300
#define ACA_FW_SOC_TYPE_V1_LAST	e_aca_fw_soc_type_v1_3rd_party
#define ACA_FW_SOC_TYPE_V1_TYPE_NAMES \
	{"soc_none", "soc_xrx300", "soc_xrx500", "soc_puma", "soc_5", "soc_6", "soc_7", "soc_3rd_party"}
#define ACA_FW_SOC_TYPE_V1_NAME_GET(IDX) \
	(((unsigned int)(IDX) > ACA_FW_SOC_TYPE_V1_LAST) ? "unknown" : p_dsl_dp_aca_fw_soc_type_v1_names[IDX])




/* ACA FW Image Header V2 - Type info
   +--------|--------|--------|--------+--------|--------|--------|--------+
   | FW Typ | Built  | Chip Ty| SOC Typ|             version               |
   +--------|--------|--------|--------+--------|--------|--------|--------+
*/
#define ACA_FW_IM_HDR_V2__FW_TYPE_GET(P_ACA_FW_IM_HDR_V2) \
	((((P_ACA_FW_IM_HDR_V2)->type_info & 0xF0000000) >> 28) & 0x0000000F)
#define ACA_FW_IM_HDR_V2__BUILT_TYPE_GET(P_ACA_FW_IM_HDR_V2) \
	((((P_ACA_FW_IM_HDR_V2)->type_info & 0x0F000000) >> 24) & 0x0000000F)
#define ACA_FW_IM_HDR_V2__CHIP_TYPE_GET(P_ACA_FW_IM_HDR_V2) \
	((((P_ACA_FW_IM_HDR_V2)->type_info & 0x00F00000) >> 20) & 0x0000000F)
#define ACA_FW_IM_HDR_V2__SOC_TYPE_GET(P_ACA_FW_IM_HDR_V2) \
	((((P_ACA_FW_IM_HDR_V2)->type_info & 0x000F0000) >> 16) & 0x0000000F)
#define ACA_FW_IM_HDR_V2__VERSION_GET(P_ACA_FW_IM_HDR_V2) \
	((P_ACA_FW_IM_HDR_V2)->type_info & 0x0000FFFF)


/** list of supported FW types (image version V2)
*/
enum aca_fw_img_fw_type_v2_e
{
	e_aca_fw_img_fw_type_v2_dp = 0,
	e_aca_fw_img_fw_type_v2_i2c = 1
};
#define ACA_FW_IMG_FW_TYPE_V2_FIRST	e_aca_fw_img_fw_type_v2_dp
#define ACA_FW_IMG_FW_TYPE_V2_LAST	e_aca_fw_img_fw_type_v2_i2c
#define ACA_FW_IMG_FW_TYPE_V2_NAMES \
	{"fw_dp", "fw_i2c"}
#define ACA_FW_IMG_FW_TYPE_V2_NAME_GET(IDX) \
	(((unsigned int)(IDX) > ACA_FW_IMG_FW_TYPE_V2_LAST) ? \
		"unknown" : p_dsl_dp_aca_fw_img_fw_type_v2_names[IDX])

/** list of supported built infos (image version V2)
*/
enum aca_fw_img_built_type_v2_e
{
	e_aca_fw_img_built_type_v2_rel = 0,
	e_aca_fw_img_built_type_v2_test = 1
};
#define ACA_FW_IMG_BUILT_TYPE_V2_FIRST	e_aca_fw_img_built_type_v2_rel
#define ACA_FW_IMG_BUILT_TYPE_V2_LAST	e_aca_fw_img_built_type_v2_test
#define ACA_FW_IMG_BUILT_TYPE_V2_NAMES \
	{"built_rel", "built_test"}
#define ACA_FW_IMG_BUILT_TYPE_V2_NAME_GET(IDX) \
	(((unsigned int)(IDX) > ACA_FW_IMG_BUILT_TYPE_V2_LAST) ? \
		"unknown" : p_dsl_dp_aca_fw_img_built_type_v2_names[IDX])

/** list of supported chip types (image version V2)
*/
enum aca_fw_img_chip_type_v2_e
{
	e_aca_fw_img_chip_type_v2_vrx518 = 0,
	e_aca_fw_img_chip_type_v2_vrx618 = 1,
	e_aca_fw_img_chip_type_v2_falcon = 2
};
#define ACA_FW_IMG_CHIP_TYPE_V2_FIRST	e_aca_fw_img_chip_type_v2_vrx518
#define ACA_FW_IMG_CHIP_TYPE_V2_LAST	e_aca_fw_img_chip_type_v2_falcon
#define ACA_FW_IMG_CHIP_TYPE_V2_NAMES \
	{"chip_vrx518", "chip_vrx618", "chip_falcon"}
#define ACA_FW_IMG_CHIP_TYPE_V2_NAME_GET(IDX) \
	(((unsigned int)(IDX) > ACA_FW_IMG_CHIP_TYPE_V2_LAST) ? \
		"unknown" : p_dsl_dp_aca_fw_img_chip_type_v2_names[IDX])

/** list of supported SOC types (image version V2)
*/
enum aca_fw_img_soc_type_v2_e
{
	/** support GRX330 */
	e_aca_fw_img_soc_type_v2_grx330 = 0,
	/** support GRX500/350/550 */
	e_aca_fw_img_soc_type_v2_grx500 = 1,
	/** support GRX750/PUMA */
	e_aca_fw_img_soc_type_v2_grx750 = 2
};
#define ACA_FW_IMG_SOC_TYPE_V2_FIRST	e_aca_fw_img_soc_type_v2_grx330
#define ACA_FW_IMG_SOC_TYPE_V2_LAST	e_aca_fw_img_soc_type_v2_grx750
#define ACA_FW_IMG_SOC_TYPE_V2_NAMES \
	{"soc_grx330", "soc_grx500", "soc_grx750"}
#define ACA_FW_IMG_SOC_TYPE_V2_NAME_GET(IDX) \
	(((unsigned int)(IDX) > ACA_FW_IMG_SOC_TYPE_V2_LAST) ? \
		"unknown" : p_dsl_dp_aca_fw_img_soc_type_v2_names[IDX])

/** list of supported ACA FW section ID's
*/
enum aca_fw_sec_id_e
{
	/** Sec_ID= 01, refer to Host I/F Reg */
	e_aca_fw_sec_id_hif = 0x1,
	/** predefined GenRisc register */
	e_aca_fw_sec_id_gnr = 0x2,
	/** predefined mac_ht_ext register */
	e_aca_fw_sec_id_mac_ht = 0x3,

	/** ACA SRAM buffer layout - refer to ACA_SRAM TxIn Buffer */
	e_aca_fw_sec_id_txin_buf = 0x4,
	/** ACA SRAM buffer layout - refer to ACA_SRAM TxIn PD Ring */
	e_aca_fw_sec_id_txin_pd_ring = 0x5,
	/** ACA SRAM buffer layout - refer to ACA_SRAM TxOut Buffer */
	e_aca_fw_sec_id_txout_buf = 0x6,
	/** ACA SRAM buffer layout - refer to ACA_SRAM TxOut PD Ring */
	e_aca_fw_sec_id_txout_pd_ring = 0x7,
	/** ACA SRAM buffer layout - refer to ACA_SRAM RxOut Buffer */
	e_aca_fw_sec_id_rxout_buf = 0x8,
	/** ACA SRAM buffer layout - refer to ACA_SRAM RxOut PD Ring */
	e_aca_fw_sec_id_rxout_pd_ring = 0x9,
	/** ACA SRAM buffer layout - refer to ACA_SRAM RxIn Buffer */
	e_aca_fw_sec_id_rxin_buf = 0xA,
	/** ACA SRAM buffer layout - refer to ACA_SRAM RxIn PD Ring Buffer */
	e_aca_fw_sec_id_rxin_pd_ring = 0xB,

	/** refer to ACA_DMA Descriptors */
	e_aca_fw_sec_id_dma_descr = 0xC,
	/** refer to ACA_HOST_INIT_STRUCT */
	e_aca_fw_sec_id_host_init = 0xD,

	/** Cumulative source counter */
	e_aca_fw_sec_id_src_cntr_config = 0x33,
	/** VRX618 SIFS register configuration */
	e_aca_fw_sec_id_sifs_config = 0x44,

	/** refer to FW info section, always the last config section */
	e_aca_fw_sec_id_fw = 0x88
};

/** FW ID codes - selects different FW blocks
*/
enum aca_fw_fw_id_e {
	/** no valid entry */
	e_aca_fw_fw_id_none = 0,
	/** TX IN firmware */
	e_aca_fw_fw_id_txin = 1,
	/** TX OUT firmware */
	e_aca_fw_fw_id_txout = 2,
	/** RX IN firmware */
	e_aca_fw_fw_id_rxin = 3,
	/** RX OUT firmware */
	e_aca_fw_fw_id_rxout = 4,
	/** GenRisc firmware */
	e_aca_fw_fw_id_gnrc = 5
};
#define ACA_FW_FW_ID_FIRST	e_aca_fw_fw_id_txin
#define ACA_FW_FW_ID_LAST	e_aca_fw_fw_id_gnrc
#define ACA_FW_FW_ID_NAMES \
	{"none", "txin", "txout", "rxin", "rxout", "gnrc"}
#define ACA_FW_FW_ID_NAME_GET(IDX) \
	(((unsigned int)(IDX) > ACA_FW_FW_ID_LAST) ? "unknown" : p_dsl_dp_aca_fw_id_names[IDX])


#ifndef __PACKED__
#	if defined (__GNUC__) || defined (__GNUG__)
		/* GNU C or C++ compiler */
#		define __PACKED__ __attribute__ ((packed))
#	else
		/* Byte alignment adjustment */
#		pragma pack(1)
#		define __PACKED__      /* nothing */
#	endif
#	define __PACKED_DEFINED__ 1
#endif

/* ACA FW Image header (Version 1, Fixed) */
struct aca_fw_image_hdr_v1_s
{
	u32 ver;
	u32 type;
	u32 hdr_size;
	u32 fw_size;
	u32 num_section;
} __PACKED__;

/* Image header position of the magic number */
#define ACA_FW_IMAGE_HDR_V2__MAGIC_POS	0
/* Image header V2:
   magic number to identify new image format V2 (0x41434132 = "ACA2) */
#define ACA_FW_IMAGE_HDR_V2__MAGIC_VAL	0x41434132
/* Image header magic number to identify new image format V2 */
#define ACA_FW_IMAGE_HDR_V2__MAGIC_VAL_TMP	0x25062016


/* ACA FW Image header (Version 2, Fixed) */
struct aca_fw_image_hdr_v2_s
{
	u32 magic;
	u32 type_info;
	u32 hdr_size;
	u32 fw_size;
	u32 num_section;
} __PACKED__;

/* ACA FW Image header (min raw version) */
struct aca_fw_image_hdr_raw_s
{
	u32 hdr_field[5];
} __PACKED__;

/* Common information element, len has different variants */
struct aca_fw_section_element_s
{
	u32 id;
	u32 len;
} __PACKED__;

/* ACA internal header part */
struct aca_fw_internal_hdr_s
{
	u32 id;
	u32 offset;
	u32 size;
	u32 load_addr;
} __PACKED__;


struct aca_fw_reg_s
{
	u32 offset;
	u32 value;
} __PACKED__;

struct aca_fw_sram_desc_s
{
	u32 dbase;
} __PACKED__;

struct aca_fw_sram_desc_v1_s
{
	u32 num_of_desc;
	u32 dbase;
} __PACKED__;

struct aca_fw_dma_s
{
	u32 cid;
	u32 base;
} __PACKED__;


struct aca_fw_host_init_s
{
	u32 aca_init_struct_size;
	u32 aca_init_start_addr;
} __PACKED__;



/* === ACA FW configuration ============================

   To setup the ACA FW the FW sections have to be loaded to the device and
   the configuration has to be written. The configuration has the form of
   \ref HostGenRiscInterfaceParams_t and is defined by the ACA FW.

   The datapath driver has to parse the image and has to fill these structure.
   The location is also part of the ACA FW image.

   After the download and configuration setup the datapath driver will trigger
   the ACA FW start.
   If the startup of the ACA FW was successful the FW will write a magic number
   back into the configuration block

*/

/** Magic number written back by the ACA FW after successful start */
#define ACA_HIF_INIT_MAGIC	0x25062016

/** ACA four major direction functions for start/stop */
#define ACA_DIR_TXIN_EN		(0x1 << 0)
#define ACA_DIR_TXOUT_EN	(0x1 << 1)
#define ACA_DIR_RXIN_EN		(0x1 << 2)
#define ACA_DIR_RXOUT_EN	(0x1 << 3)
#define ACA_DIR_MASK_ALL_EN \
	(ACA_DIR_TXIN_EN | ACA_DIR_TXOUT_EN | ACA_DIR_RXIN_EN | ACA_DIR_RXOUT_EN)


/* required by the ACA FW define */
typedef unsigned int uint32;

/** ACA FW configuration interface structure (from ACA FW Release)

\remarks
   This structure is only used as a reference. Internally the datapath driver
   will use the definition \ref dsl_dp_aca_hif_ctx_s below.
*/
typedef struct HostGenRiscInterfaceParams
{
	uint32 enabledTasksBitmapDefault;
	uint32 txInRingStartAddress;
	uint32 txInRingSize;
	uint32 txInBufferStartAddress;
	uint32 txInBufNoOfDesriptors;
	uint32 txInPdRingStartAddress;
	uint32 txInPdRingSize;
	uint32 txInPdRingThreshold;    /*not used - filler */
	uint32 txOutRingStartAddress;
	uint32 txOutRingSize;
	uint32 txOutBufferStartAddress;
	uint32 txOutBufNoOfDesriptors;
	uint32 txOutPdRingStartAddress;
	uint32 txOutPdRingSize;
	uint32 txOutPdRingThreshold;
	uint32 rxInRingStartAddress;
	uint32 rxInRingSize;
	uint32 rxInBufferStartAddress;
	uint32 rxInBufNoOfDesriptors;
	uint32 rxInPdRingStartAddress;
	uint32 rxInPdRingSize;
	uint32 rxInPdRingThreshold;   /*not used - filler */
	uint32 rxOutRingStartAddress;
	uint32 rxOutRingSize;
	uint32 rxOutBufferStartAddress;
	uint32 rxOutBufNoOfDesriptors;
	uint32 rxOutPdRingStartAddress;
	uint32 rxOutPdRingSize;
	uint32 rxOutPdRingThreshold;
	uint32 debugStructureBaseAddress;
	uint32 debugStructureSize;
	uint32 chiMagic;
} __PACKED__ HostGenRiscInterfaceParams_t;



/** Host interface parameter for RX/TX IN/OUT setup */
struct dsl_dp_aca_hif_param_s
{
	/** TX/RX IN/OUT - RingStartAddress */
	u32 soc_desc_base;
	/** TX/RX IN/OUT - RingSize */
	u32 soc_desc_num;
	/** TX/RX IN/OUT - BufferStartAddress */
	u32 pp_buf_base;
	/** TX/RX IN/OUT - BufNoOfDesriptors */
	u32 pp_buf_num;
	/** TX/RX IN/OUT - PdRingStartAddress */
	u32 pd_desc_base;
	/** TX/RX IN/OUT - PdRingSize */
	u32 pd_desc_num;
	/** TX/RX OUT - PdRingThreshold, TX/RX IN - not used - filler */
	u32 pd_desc_threshold;
};

/** ACA FW Host interface configuration */
struct dsl_dp_aca_hif_s
{
	/** Selects the RX/TX IN/OUT tasks - enabledTasksBitmapDefault */
	u32 task_mask;
	/** TX IN HIF parameter */
	struct dsl_dp_aca_hif_param_s txin;
	/** TX OUT HIF parameter */
	struct dsl_dp_aca_hif_param_s txout;
	/** RX IN HIF parameter */
	struct dsl_dp_aca_hif_param_s rxin;
	/** RX OUT HIF parameter */
	struct dsl_dp_aca_hif_param_s rxout;
	/** debugStructureBaseAddres */
	u32 dbg_base;
	/** debugStructureSize */
	u32 dbg_size;
	/** chiMagic */
	u32 magic;
};

extern char *p_dsl_dp_aca_fw_img_type_v1_names[ACA_FW_IMG_TYPE_V1_LAST + 1];
extern char *p_dsl_dp_aca_fw_soc_type_v1_names[ACA_FW_SOC_TYPE_V1_LAST + 1];

extern char *p_dsl_dp_aca_fw_img_fw_type_v2_names[ACA_FW_IMG_FW_TYPE_V2_LAST + 1];
extern char *p_dsl_dp_aca_fw_img_built_type_v2_names[ACA_FW_IMG_BUILT_TYPE_V2_LAST + 1];
extern char *p_dsl_dp_aca_fw_img_chip_type_v2_names[ACA_FW_IMG_CHIP_TYPE_V2_LAST + 1];
extern char *p_dsl_dp_aca_fw_img_soc_type_v2_names[ACA_FW_IMG_SOC_TYPE_V2_LAST + 1];

extern char *p_dsl_dp_aca_fw_id_names[ACA_FW_FW_ID_LAST + 1];

#ifdef __PACKED_DEFINED__
#	if !(defined (__GNUC__) || defined (__GNUG__))
#		pragma pack()
#	endif
#	undef __PACKED_DEFINED__
#endif


#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_DSL_VRX618_DP_ACA_FW_IF_H */


