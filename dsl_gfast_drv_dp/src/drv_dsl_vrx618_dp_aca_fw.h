#ifndef _DRV_DSL_VRX618_DP_ACA_FW_H
#define _DRV_DSL_VRX618_DP_ACA_FW_H
/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   DSL G.Fast VRX618 Datapath Driver - ACA FW image handling
*/

#ifdef __cplusplus
extern "C"
{
#endif

#include "drv_dsl_vrx618_dp_config.h"
#include "drv_dsl_vrx618_dp_aca_fw_if.h"



/* FW file name - max length */
#define ACA_FW_FILE_NAME_LEN	64
/* FW file name - default */
#define ACA_FW_DEF_FILE_NAME	"aca_fw.bin"
/* FW file name - default */
#define ACA_FW_DEF_DIR_NAME	"09AA"

#define DSL_DP_ACA_DMA_CHAN_MAX	8

/* Should be passed from ACA FW header */
#define DSL_DP_ACA_DESC_NUM_PER_CH	1

/* Image header format is version V2
   Check magic: 0x41434132 ("ACA2") || 0x25062016 */
#define DSL_DP_ACA_FW_IMAGE_HDR_ISVERS2(P_FW_INFO)\
	((((P_FW_INFO)->img_hdr_u.img_hdr_raw.hdr_field[ACA_FW_IMAGE_HDR_V2__MAGIC_POS] == \
		ACA_FW_IMAGE_HDR_V2__MAGIC_VAL) || \
	  ((P_FW_INFO)->img_hdr_u.img_hdr_raw.hdr_field[ACA_FW_IMAGE_HDR_V2__MAGIC_POS] == \
		ACA_FW_IMAGE_HDR_V2__MAGIC_VAL_TMP)) ? 1 : 0)

/** ACA FW buffer or ring section
    The ACA FW image section 0x4 - 0xB are using this structure.
    (see \ref aca_fw_sec_id_e and \ref dsl_dp_aca_fw_sram_layout_s)
*/
struct dsl_dp_aca_fw_sram_buf_ring_s
{
	/** buffer or ring size */
	u32 buf_ring_size;
	/** refers to the buffer or ring */
	u32 buf_ring_addr;
};

struct dsl_dp_aca_fw_sram_layout_s
{
	/** ACA SRAM buffer layout - Sec_ID= 0x4, refer to ACA_SRAM TxIn Buffer */
	struct dsl_dp_aca_fw_sram_buf_ring_s fw_sec_txin_buf;
	/** ACA SRAM buffer layout - Sec_ID= 0x5, refer to ACA_SRAM TxIn PD Ring */
	struct dsl_dp_aca_fw_sram_buf_ring_s fw_sec_txin_pd_ring;
	/** ACA SRAM buffer layout - Sec_ID= 0x6, refer to ACA_SRAM TxOut Buffer */
	struct dsl_dp_aca_fw_sram_buf_ring_s fw_sec_txout_buf;
	/** ACA SRAM buffer layout - Sec_ID= 0x7, refer to ACA_SRAM TxOut PD Ring */
	struct dsl_dp_aca_fw_sram_buf_ring_s fw_sec_txout_pd_ring;
	/** ACA SRAM buffer layout - Sec_ID= 0x8, refer to ACA_SRAM RxOut Buffer */
	struct dsl_dp_aca_fw_sram_buf_ring_s fw_sec_rxout_buf;
	/** ACA SRAM buffer layout - Sec_ID= 0x9, refer to ACA_SRAM RxOut PD Ring */
	struct dsl_dp_aca_fw_sram_buf_ring_s fw_sec_rxout_pd_ring;
	/** ACA SRAM buffer layout - Sec_ID= 0xA, refer to ACA_SRAM RxIn Buffer */
	struct dsl_dp_aca_fw_sram_buf_ring_s fw_sec_rxin_buf;
	/** ACA SRAM buffer layout - Sec_ID= 0xB, refer to ACA_SRAM RxIn PD Ring Buffer */
	struct dsl_dp_aca_fw_sram_buf_ring_s fw_sec_rxin_pd_ring;
};


/** download information for a FW register section */
struct dsl_dp_aca_fw_reg_info_s
{
	/** fw section id */
	u32 fw_sec_id;
	/** section size */
	size_t sect_size;
	/** offset within the image */
	const char *p_fw_sec_base;
};

/** ACA FW host interface location */
struct dsl_dp_aca_fw_host_init_s
{
	/** size of the interface struct */
	u32 struct_size;
	/** location / start address */
	u32 aca_init_start_addr;
};

/** VRX618 IPTC SIFS register setup

   For the communication between IPTC and ACA FW (device internal) the so called
   IPTC SIFS registers must be set for the TX IN/OUT and RX IN/OUT rings.
   The ring base addresses and sizes must match for the used ACA FW!
   For the GRX550 3 ring ACA FW and VRX618 combination the values are set by
   the IPTC FW in a hard coded way, but out from this they will only match for
   this ACA / IPTC FW combination.
   With the 4 ring ACA FW the internal memory layout has been changed and so the
   hard coded setup does not match anymore. To avoid an adaptation in the IPTC FW
   the update of the SIFS register should be done by the datapath driver.

   With the new ACA V2 image the SIFS configuration has been added to the FW image
   and the Datapath Driver would be able to configure the SIFS while startup.

   Limitations/hints:
   - The SIFS configuration can be only done before traffic is enabled.
   - The tags from the ACA FW image must match with the corresponding IPTC register.

*/

/** For the SIFS setup 8 entries in the FW are expected to setup the
   TX IN/OUT TX IN/OUT config (value + size) */
#define DSL_DP_NUM_OF_SIFS_TAGS	8

/** VRX618 SIFS information per ring and direction
   (TX IN/OUT, RX IN/OUT)
*/
struct dsl_dp_aca_fw_sifs_info_s
{
	/** offset of the corresponding SIFS base register */
	u32 ring_start_reg_off;
	/** address to be configured in register */
	u32 ring_start_addr;
	/** offset of the corresponding SIFS size register */
	u32 ring_size_reg_off;
	/** size to be configured in register */
	u32 ring_size;
};


/** VRX618 SIFS register layout (IPTC related buffer addresses)
*/
struct dsl_dp_aca_fw_sifs_s
{
	/** number of entries found in the FW File (8 entries are expected)
	   Write State: if set, write the settings to the device. */
	u32 num_of_tags;
	/** SIFS TX_IN Ring: Start Address and Size information
	    (SIFS_TX_IN_BASE, SIFS_TX_IN_SIZE register )*/
	struct dsl_dp_aca_fw_sifs_info_s fw_sifs_txin;
	/** SIFS TX_OUT Ring: Start Address and Size information
	    (SIFS_TX_OUT_BASE, SIFS_TX_OUT_SIZE register )*/
	struct dsl_dp_aca_fw_sifs_info_s fw_sifs_txout;
	/** SIFS RX_IN Ring: Start Address and Size information
	    (SIFS_RX_IN_BASE, SIFS_RX_IN_SIZE register )*/
	struct dsl_dp_aca_fw_sifs_info_s fw_sifs_rxin;
	/** SIFS RX_OUT Ring: Start Address and Size information
	    (SIFS_RX_OUT_BASE, SIFS_RX_OUT_SIZE register )*/
	struct dsl_dp_aca_fw_sifs_info_s fw_sifs_rxout;
};


/** Cumulative source counter info
*/
struct dsl_dp_aca_fw_cum_src_cnt_info_s
{
	/** source counter number */
	u32 cnt_num;
	/** source counter address */
	u32 cnt_addr;
};

/** Cumulative source counter
*/
struct dsl_dp_aca_fw_cum_src_counter_s
{
	/** TXIN source counter */
	struct dsl_dp_aca_fw_cum_src_cnt_info_s cum_cnt_txin;
	/** TXOUT source counter */
	struct dsl_dp_aca_fw_cum_src_cnt_info_s cum_cnt_txout;
	/** RXIN source counter */
	struct dsl_dp_aca_fw_cum_src_cnt_info_s cum_cnt_rxin;
	/** RXOUT source counter */
	struct dsl_dp_aca_fw_cum_src_cnt_info_s cum_cnt_rxout;
};

/** download information for a FW section */
struct dsl_dp_aca_fw_section_info_s
{
	/** fw section id */
	u32 fw_id;
	/** destination address */
	u32 fw_load_addr;
	/** section size */
	size_t fw_size;
	/** offset within the image */
	const char *fw_base;
};

/** collects the FW download information of the FW section */
struct dsl_dp_aca_fw_dl_sections_s
{
	/** number of sections */
	u32 fw_num;
	/** list of all available download sections */
	struct dsl_dp_aca_fw_section_info_s fw_addr[ACA_FW_FW_ID_LAST];
};

/** collect the ACA FW image header (versions) */
union aca_fw_image_hdr_u
{
	struct aca_fw_image_hdr_raw_s img_hdr_raw;
#	if (DRV_DSL_DP_SUPPORT_ACA_FW_VERS_V1 == 1)
	struct aca_fw_image_hdr_v1_s img_hdr_v1;
#	endif
#	if (DRV_DSL_DP_SUPPORT_ACA_FW_VERS_V2 == 1)
	struct aca_fw_image_hdr_v2_s img_hdr_v2;
#	endif
};


/**
   Contains the information of the loaded FW image
*/
struct dsl_dp_aca_fw_info_s
{
	/** ACA FW full name */
	char fw_full_name[ACA_FW_FILE_NAME_LEN * 2];

	/** points to the loaded fw image */
	unsigned char *p_fw_data;
	/** size of the fw image */
	unsigned int fw_len_byte;

	/** keep the image header */
	union aca_fw_image_hdr_u img_hdr_u;
	/** image hdr size (set while header get) */
	unsigned int hdr_size;
	/** image hdr struct size (set while header get) */
	unsigned int hdr_struct_size;

	/** SRAM memory layout (parsed in from the ACA FW) */
	struct dsl_dp_aca_fw_sram_layout_s mem_layout;

	/** Location of the ACA init block (parsed in from the ACA FW) */
	struct dsl_dp_aca_fw_host_init_s host_init;

	/** FW register section - ACA Host IF register setup */
	struct dsl_dp_aca_fw_reg_info_s fw_reg_info_hif;
	/** FW register section - ACA GenRisc register setup */
	struct dsl_dp_aca_fw_reg_info_s fw_reg_info_genrisc;
	/** FW register section - ACA MAC HT register setup */
	struct dsl_dp_aca_fw_reg_info_s fw_reg_info_mac_ht;
	/** FW register section - VRX618 SIFS register layout
	   (IPTC related buffer addresses) */
	struct dsl_dp_aca_fw_sifs_s iptc_sifs;
	/** FW register section - Source counters config layout */
	struct dsl_dp_aca_fw_cum_src_counter_s cum_src_counter;

	/** collects the FW section (parsed in from the ACA FW) */
	struct dsl_dp_aca_fw_dl_sections_s fw_dl_sections;
	u32 chan_num;
	u32 adma_desc_base[DSL_DP_ACA_DMA_CHAN_MAX];
};

/** Load and setup the given ACA FW image.
*/
extern int drv_dsl_dp_aca_fw_setup(
	const unsigned int dev_num,
	const char *p_dir_name,
	const char *p_file_name,
	struct dsl_dp_aca_fw_info_s *p_fw_info);

/** Release a previous loaded FW image
*/
extern int drv_dsl_dp_aca_fw_release(
	struct dsl_dp_aca_fw_info_s *p_fw_info);

#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_DSL_VRX618_DP_ACA_FW_H */

