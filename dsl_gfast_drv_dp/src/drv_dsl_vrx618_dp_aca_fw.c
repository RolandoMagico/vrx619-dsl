/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   DSL G.Fast VRX618 Datapath Driver - ACA FW image handling
*/

#include "drv_dsl_vrx618_dp_config.h"
#include "drv_dsl_vrx618_dp_osmap.h"

#include "drv_dsl_vrx618_dp_aca_fw_if.h"
#include "drv_dsl_vrx618_dp_if.h"

#include "drv_dsl_vrx618_dp_reg_defines.h"
#include "drv_dsl_vrx618_dp_aca_fw.h"
#include "drv_dsl_vrx618_dp.h"

#ifdef DSL_DP_STATIC
#	undef DSL_DP_STATIC
#endif

#if defined(DSL_DP_DEBUG) && (DSL_DP_DEBUG == 1)
#	define DSL_DP_STATIC
#else
#	define DSL_DP_STATIC	DSL_DP_STATIC
#endif

#if (DRV_DSL_DP_SUPPORT_ACA_FW_VERS_V1 == 1)
char *p_dsl_dp_aca_fw_img_type_v1_names[ACA_FW_IMG_TYPE_V1_LAST + 1] =
	ACA_FW_IMG_TYPE_V1_NAMES;
char *p_dsl_dp_aca_fw_soc_type_v1_names[ACA_FW_SOC_TYPE_V1_LAST + 1] =
	ACA_FW_SOC_TYPE_V1_TYPE_NAMES;
#endif

#if (DRV_DSL_DP_SUPPORT_ACA_FW_VERS_V2 == 1)
char *p_dsl_dp_aca_fw_img_fw_type_v2_names[ACA_FW_IMG_FW_TYPE_V2_LAST + 1] =
	ACA_FW_IMG_FW_TYPE_V2_NAMES;
char *p_dsl_dp_aca_fw_img_built_type_v2_names[ACA_FW_IMG_BUILT_TYPE_V2_LAST + 1] =
	ACA_FW_IMG_BUILT_TYPE_V2_NAMES;
char *p_dsl_dp_aca_fw_img_chip_type_v2_names[ACA_FW_IMG_CHIP_TYPE_V2_LAST + 1] =
	ACA_FW_IMG_CHIP_TYPE_V2_NAMES;
char *p_dsl_dp_aca_fw_img_soc_type_v2_names[ACA_FW_IMG_SOC_TYPE_V2_LAST + 1] =
	ACA_FW_IMG_SOC_TYPE_V2_NAMES;
#endif

char *p_dsl_dp_aca_fw_id_names[ACA_FW_FW_ID_LAST + 1] =
	ACA_FW_FW_ID_NAMES;


static int fw_parse__sram_desc(
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct aca_fw_section_element_s *p_fw_sec_elem,
	const u8 * p_curr_data)
{
	struct aca_fw_sram_desc_v1_s *p_sram_desc = (struct aca_fw_sram_desc_v1_s *)p_curr_data;
	struct dsl_dp_aca_fw_sram_buf_ring_s *p_sram_buf_ring;

	DSL_DP_FCT_TRACE;

	switch (p_fw_sec_elem->id) {
	case e_aca_fw_sec_id_txin_buf:
		/* SecId 0x4 */
		p_sram_buf_ring = &p_fw_info->mem_layout.fw_sec_txin_buf;
		break;
	case e_aca_fw_sec_id_txin_pd_ring:
		/* SecId 0x5 */
		p_sram_buf_ring = &p_fw_info->mem_layout.fw_sec_txin_pd_ring;
		break;

	case e_aca_fw_sec_id_txout_buf:
		/* SecId 0x6 */
		p_sram_buf_ring = &p_fw_info->mem_layout.fw_sec_txout_buf;
		break;
	case e_aca_fw_sec_id_txout_pd_ring:
		/* SecId 0x7 */
		p_sram_buf_ring = &p_fw_info->mem_layout.fw_sec_txout_pd_ring;
		break;

	case e_aca_fw_sec_id_rxout_buf:
		/* SecId 0x8 */
		p_sram_buf_ring = &p_fw_info->mem_layout.fw_sec_rxout_buf;
		break;
	case e_aca_fw_sec_id_rxout_pd_ring:
		/* SecId 0x9 */
		p_sram_buf_ring = &p_fw_info->mem_layout.fw_sec_rxout_pd_ring;
		break;

	case e_aca_fw_sec_id_rxin_buf:
		/* SecId 0xA */
		p_sram_buf_ring = &p_fw_info->mem_layout.fw_sec_rxin_buf;
		break;
	case e_aca_fw_sec_id_rxin_pd_ring:
		/* SecId 0xB */
		p_sram_buf_ring = &p_fw_info->mem_layout.fw_sec_rxin_pd_ring;
		break;

	default:
		pr_err("DSL_DP(%s) - Unknown Sec id = %d\n",
			__func__, p_fw_sec_elem->id);
		return -1;
	}

	p_sram_buf_ring->buf_ring_addr = dpos_be32_to_cpu(p_sram_desc->dbase);
	p_sram_buf_ring->buf_ring_size = dpos_be32_to_cpu(p_sram_desc->num_of_desc);

	return 0;
}

static int fw_parse__dma(
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct aca_fw_section_element_s *p_fw_sec_elem,
	const u8 * p_curr_data)
{
	u32 i;
	struct aca_fw_dma_s *p_fw_dma, fw_dma;

	DSL_DP_FCT_TRACE;

	p_fw_info->chan_num = p_fw_sec_elem->len;
	for (i = 0; i < p_fw_info->chan_num; i++)
	{
		p_fw_dma = (struct aca_fw_dma_s *)
			(p_curr_data + (sizeof(struct aca_fw_dma_s) * i));
		fw_dma.cid = dpos_be32_to_cpu(p_fw_dma->cid);
		fw_dma.base = dpos_be32_to_cpu(p_fw_dma->base);
		p_fw_info->adma_desc_base[fw_dma.cid] = fw_dma.base;
	}

	return 0;
}

/* aca_dma_parse(priv, data, ie_len); */
static int fw_parse__host_init(
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct aca_fw_section_element_s *p_fw_sec_elem,
	const u8 * p_curr_data)
{
	struct aca_fw_host_init_s *p_fw_host_init = (struct aca_fw_host_init_s *)p_curr_data;

	DSL_DP_FCT_TRACE;

	p_fw_info->host_init.struct_size = dpos_be32_to_cpu(p_fw_host_init->aca_init_struct_size);
	p_fw_info->host_init.aca_init_start_addr = dpos_be32_to_cpu(p_fw_host_init->aca_init_start_addr);

	return 0;
}



/* Parse in register sections

   - e_aca_fw_sec_id_hif:
   - e_aca_fw_sec_id_gnr:
   - e_aca_fw_sec_id_mac_ht:
*/
static int fw_parse__reg_section(
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct aca_fw_section_element_s *p_fw_sec_elem,
	const u8 * p_curr_data)
{
	struct dsl_dp_aca_fw_reg_info_s *p_fw_reg_info;

	DSL_DP_FCT_TRACE;

	switch (p_fw_sec_elem->id)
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
		pr_err("DSL_DP(%s) - unknown register section (Sec_ID=0x%08X, len=%d)\n",
			__func__, p_fw_sec_elem->id, p_fw_sec_elem->len);
		return -EINVAL;
	}

	p_fw_reg_info->fw_sec_id = p_fw_sec_elem->id;
	p_fw_reg_info->sect_size = p_fw_sec_elem->len;
	p_fw_reg_info->p_fw_sec_base = p_curr_data;

	DSL_DP_DBG_PRINT(("DSL_DP(%s) - Sec_ID=0x%08X, len=%d, p_fw_sec_base=0x%08X\n",
		__func__, p_fw_reg_info->fw_sec_id, p_fw_reg_info->sect_size,
		(unsigned int)(p_curr_data - p_fw_info->p_fw_data)));

	return 0;
}

/* aca_fw_parse(priv, data, aca_fw_data, ie_len);

   Section Id: e_aca_fw_sec_id_fw = 0x88
*/
static int fw_parse__fw_section(
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct aca_fw_section_element_s *p_fw_sec_elem,
	const u8 * p_curr_data)
{
	u32 i;
	const u8 * p_fw_bin_data;
	struct aca_fw_internal_hdr_s *p_int_hdr;
	struct dsl_dp_aca_fw_section_info_s *p_fw_sec;

	DSL_DP_FCT_TRACE;

	p_fw_bin_data = p_fw_info->p_fw_data + p_fw_info->img_hdr_u.img_hdr_v1.hdr_size;
	p_fw_info->fw_dl_sections.fw_num = p_fw_sec_elem->len;
	for (i = 0; i < p_fw_info->fw_dl_sections.fw_num; i++)
	{
		p_fw_sec = &p_fw_info->fw_dl_sections.fw_addr[i];
		p_int_hdr = (struct aca_fw_internal_hdr_s *)
			(p_curr_data + (sizeof(struct aca_fw_internal_hdr_s) * i));
		p_fw_sec->fw_id = dpos_be32_to_cpu(p_int_hdr->id);
		p_fw_sec->fw_load_addr = dpos_be32_to_cpu(p_int_hdr->load_addr);
		p_fw_sec->fw_size = dpos_be32_to_cpu(p_int_hdr->size);
		p_fw_sec->fw_base = p_fw_bin_data + dpos_be32_to_cpu(p_int_hdr->offset);
		if (p_fw_sec->fw_size & 0x3)
		{
			pr_err("DSL_DP(%s) - FW Section[%02d] fw_id=%d (%s): "
				"unaligend (fw_size=%d)\n",
				__func__, i,
				p_fw_sec->fw_id, ACA_FW_FW_ID_NAME_GET(p_fw_sec->fw_id),
				p_fw_sec->fw_size);
			return -EINVAL;
		}
		/*
		pr_info("FW Section[%02d]: fw_id=%d (%5s), offset=0x%04X, fw_size=%5d, "
			"fw_load_addr=0x%08X -> fw_base=0x%p\n",
			i, p_fw_sec->fw_id, ACA_FW_FW_ID_NAME_GET(p_fw_sec->fw_id),
			dpos_be32_to_cpu(p_int_hdr->offset), p_fw_sec->fw_size,
			p_fw_sec->fw_load_addr, p_fw_sec->fw_base);
		*/
	}

	return 0;
}

#define DSL_DP_TODO_ADD_FW_V2	1

/* Cumulative source counter
   Section ID = 0x33 (e_aca_fw_sec_id_src_cntr_config)

   Background:
   Must be clarified how if this counter locations are necessary
   On the GRX750 this locations have been introduced to collect the
   ACA counters (TX IN/OUT, RX IN/OUT) and they have been copied in the
   background to the host (because of missing HW support, required by the DCDP)
*/
static int fw_parse__cum_src_cnt(
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct aca_fw_section_element_s *p_fw_sec_elem,
	const u8 *p_curr_data)
{

#if DSL_DP_TODO_ADD_FW_V2
	DSL_DP_FCT_TRACE;
	return 0;
#else
	struct dsl_dp_aca_fw_cum_src_cnt_info_s *p_curr_cntr = &p_fw_info->cum_src_counter.cum_cnt_txin;
	struct aca_fw_reg_s *p_cntr_data = (struct aca_fw_reg_s *)p_curr_data;
	u32 i;

	DSL_DP_FCT_TRACE;

	for (i = 0; i < p_fw_sec_elem->len; i++)
	{
		p_cntr_data = (struct aca_fw_reg_s *)
			(p_curr_data + (sizeof(struct aca_fw_reg_s) * i));

		p_curr_cntr->cntr_num = dpos_be32_to_cpu(p_cntr_data->offset);
		p_curr_cntr->cntr_addr = dpos_be32_to_cpu(p_cntr_data->value);
		p_curr_cntr++;
	}

	return 0;
#endif
}


/* VRX618 IPTC SIFS register configuration
   Section ID = 0x44 (e_aca_fw_sec_id_sifs_config)
*/
static int fw_parse__sifs(
	struct dsl_dp_aca_fw_info_s *p_fw_info,
	struct aca_fw_section_element_s *p_fw_sec_elem,
	const u8 *p_curr_data)
{
	u32 i, valid_tags = 0;
	struct dsl_dp_aca_fw_sifs_s *p_iptc_sifs = &p_fw_info->iptc_sifs;
	struct aca_fw_reg_s fw_tag, *p_fw_tag = (struct aca_fw_reg_s *)p_curr_data;

	DSL_DP_FCT_TRACE;

	for (i = 0; i < p_fw_sec_elem->len; i++)
	{
		p_fw_tag = (struct aca_fw_reg_s *)
			(p_curr_data + (sizeof(struct aca_fw_reg_s) * i));

		fw_tag.offset = dpos_be32_to_cpu(p_fw_tag->offset);
		fw_tag.value = dpos_be32_to_cpu(p_fw_tag->value);
		switch (fw_tag.offset)
		{
		case DSL_DP_IPTC__SIFS_TX_IN_BASE_OFF:
			p_iptc_sifs->fw_sifs_txin.ring_start_reg_off = fw_tag.offset;
			p_iptc_sifs->fw_sifs_txin.ring_start_addr = fw_tag.value;
			valid_tags++;
			break;
		case DSL_DP_IPTC__SIFS_TX_IN_SIZE_OFF:
			p_iptc_sifs->fw_sifs_txin.ring_size_reg_off = fw_tag.offset;
			p_iptc_sifs->fw_sifs_txin.ring_size = fw_tag.value;
			valid_tags++;
			break;
		case DSL_DP_IPTC__SIFS_TX_OUT_BASE_OFF:
			p_iptc_sifs->fw_sifs_txout.ring_start_reg_off = fw_tag.offset;
			p_iptc_sifs->fw_sifs_txout.ring_start_addr = fw_tag.value;
			valid_tags++;
			break;
		case DSL_DP_IPTC__SIFS_TX_OUT_SIZE_OFF:
			p_iptc_sifs->fw_sifs_txout.ring_size_reg_off = fw_tag.offset;
			p_iptc_sifs->fw_sifs_txout.ring_size = fw_tag.value;
			valid_tags++;
			break;
		case DSL_DP_IPTC__SIFS_RX_IN_BASE_OFF:
			p_iptc_sifs->fw_sifs_rxin.ring_start_reg_off = fw_tag.offset;
			p_iptc_sifs->fw_sifs_rxin.ring_start_addr = fw_tag.value;
			valid_tags++;
			break;
		case DSL_DP_IPTC__SIFS_RX_IN_SIZE_OFF:
			p_iptc_sifs->fw_sifs_rxin.ring_size_reg_off = fw_tag.offset;
			p_iptc_sifs->fw_sifs_rxin.ring_size = fw_tag.value;
			valid_tags++;
			break;
		case DSL_DP_IPTC__SIFS_RX_OUT_BASE_OFF:
			p_iptc_sifs->fw_sifs_rxout.ring_start_reg_off = fw_tag.offset;
			p_iptc_sifs->fw_sifs_rxout.ring_start_addr = fw_tag.value;
			valid_tags++;
			break;
		case DSL_DP_IPTC__SIFS_RX_OUT_SIZE_OFF:
			p_iptc_sifs->fw_sifs_rxout.ring_size_reg_off = fw_tag.offset;
			p_iptc_sifs->fw_sifs_rxout.ring_size = fw_tag.value;
			valid_tags++;
			break;
		default:
			DSL_DP_TRACE_MISC(("DSL_DP(%s) - unknown tag=0x%X value=0x%X\n",
				__func__, fw_tag.offset, fw_tag.value));
		}
	}

	if (valid_tags != DSL_DP_NUM_OF_SIFS_TAGS)
	{
		p_iptc_sifs->num_of_tags = 0;
		return 0;
	}
	/* set num of tags to trigger the write action */
	p_iptc_sifs->num_of_tags = 0 /* valid_tags */ ;

	return 0;
}

static int aca_fw_init__fw_parse(
	struct dsl_dp_aca_fw_info_s *p_fw_info)
{
	int retval = 0;
	unsigned int var_len_byte;
	const u8 *p_data = p_fw_info->p_fw_data;
	struct aca_fw_section_element_s *p_img_sec_elem, fw_sec_elem;

	DSL_DP_FCT_TRACE;

	var_len_byte = p_fw_info->hdr_size - p_fw_info->hdr_struct_size;
	p_data += p_fw_info->hdr_struct_size;
	while(var_len_byte > sizeof(struct aca_fw_section_element_s))
	{
		p_img_sec_elem = (struct aca_fw_section_element_s *)p_data;
		fw_sec_elem.id = dpos_be32_to_cpu(p_img_sec_elem->id);
		fw_sec_elem.len = dpos_be32_to_cpu(p_img_sec_elem->len);

		p_data += sizeof(struct aca_fw_section_element_s);
		var_len_byte -= sizeof(struct aca_fw_section_element_s);

		/* pr_info("DSL_DP(%s) - Sec_ID=0x%08X, len=%d\n",
			__func__, fw_sec_elem.id, fw_sec_elem.len); */
		switch (fw_sec_elem.id)
		{
		case e_aca_fw_sec_id_hif:
		case e_aca_fw_sec_id_gnr:
		case e_aca_fw_sec_id_mac_ht:
			if (var_len_byte < (fw_sec_elem.len * sizeof(struct aca_fw_reg_s)))
			{
				return -1;
			}
			(void)fw_parse__reg_section(p_fw_info, &fw_sec_elem, p_data);
			p_data += (fw_sec_elem.len * sizeof(struct aca_fw_reg_s));
			var_len_byte -= (fw_sec_elem.len * sizeof(struct aca_fw_reg_s));
			break;

		case e_aca_fw_sec_id_txin_buf:
		case e_aca_fw_sec_id_txin_pd_ring:
		case e_aca_fw_sec_id_txout_buf:
		case e_aca_fw_sec_id_txout_pd_ring:
		case e_aca_fw_sec_id_rxout_buf:
		case e_aca_fw_sec_id_rxout_pd_ring:
		case e_aca_fw_sec_id_rxin_buf:
		case e_aca_fw_sec_id_rxin_pd_ring:
			if (var_len_byte < (fw_sec_elem.len * sizeof(struct aca_fw_sram_desc_v1_s)))
			{
				return -1;
			}
			if ((retval = fw_parse__sram_desc(p_fw_info, &fw_sec_elem, p_data)) != 0)
				{return retval;}
			p_data += (fw_sec_elem.len * sizeof(struct aca_fw_sram_desc_v1_s));
			var_len_byte -= (fw_sec_elem.len * sizeof(struct aca_fw_sram_desc_v1_s));
			break;

		case e_aca_fw_sec_id_dma_descr:
			if ((var_len_byte < (fw_sec_elem.len * sizeof(struct aca_fw_dma_s))) ||
			   (fw_sec_elem.len > DSL_DP_ACA_DMA_CHAN_MAX))
			{
				return -1;
			}
			if ((retval = fw_parse__dma(p_fw_info, &fw_sec_elem, p_data)) != 0)
				{return retval;}
			p_data += (fw_sec_elem.len * sizeof(struct aca_fw_dma_s));
			var_len_byte -= (fw_sec_elem.len * sizeof(struct aca_fw_dma_s));
			break;

		case e_aca_fw_sec_id_host_init:
			if (var_len_byte < (fw_sec_elem.len * sizeof(struct aca_fw_host_init_s)))
			{
				return -1;
			}
			if ((retval = fw_parse__host_init(p_fw_info, &fw_sec_elem, p_data)) != 0)
				{return retval;}
			p_data += (fw_sec_elem.len * sizeof(struct aca_fw_host_init_s));
			var_len_byte -= (fw_sec_elem.len * sizeof(struct aca_fw_host_init_s));
			break;

		case e_aca_fw_sec_id_src_cntr_config:
			if (var_len_byte < (fw_sec_elem.len * sizeof(struct aca_fw_reg_s)))
			{
				return -1;
			}
			if ((retval = fw_parse__cum_src_cnt(p_fw_info, &fw_sec_elem, p_data)) != 0)
				{return retval;}
			p_data += (fw_sec_elem.len * sizeof(struct aca_fw_reg_s));
			var_len_byte -= (fw_sec_elem.len * sizeof(struct aca_fw_reg_s));
			break;

		case e_aca_fw_sec_id_sifs_config:
			if (var_len_byte < (fw_sec_elem.len * sizeof(struct aca_fw_reg_s)))
			{
				return -1;
			}
			if ((retval = fw_parse__sifs(p_fw_info, &fw_sec_elem, p_data)) != 0)
				{return retval;}
			p_data += (fw_sec_elem.len * sizeof(struct aca_fw_reg_s));
			var_len_byte -= (fw_sec_elem.len * sizeof(struct aca_fw_reg_s));
			break;

		case e_aca_fw_sec_id_fw:
			if ((var_len_byte < (fw_sec_elem.len * sizeof(struct aca_fw_internal_hdr_s))) ||
			   (fw_sec_elem.len > ACA_FW_FW_ID_LAST))
			{
				return -1;
			}
			if ((retval = fw_parse__fw_section(p_fw_info, &fw_sec_elem, p_data)) != 0)
				{return retval;}
			p_data += (fw_sec_elem.len * sizeof(struct aca_fw_internal_hdr_s));
			var_len_byte -= (fw_sec_elem.len * sizeof(struct aca_fw_internal_hdr_s));
			break;

		default:
			pr_err("DSL_DP(%s) - Unknown Sec id = %d\n",
				__func__, fw_sec_elem.id);
			break;
		}	/* switch (fw_sec_elem.id) */
	}	/* while(var_len_byte > sizeof(struct aca_fw_section_element_s)) */

	return retval;
}

#if (DRV_DSL_DP_SUPPORT_ACA_FW_VERS_V1 == 1)
static int aca_fw_init__img_hdr_v1_get(
	const char *p_fw_data,
	const u32 fw_len_byte,
	struct dsl_dp_aca_fw_info_s *p_fw_info)
{
	int i;
	const u32 *p_src = (u32 *)p_fw_data;
	struct aca_fw_image_hdr_v1_s *p_img_hdr_v1 = &p_fw_info->img_hdr_u.img_hdr_v1;
	u32 *p_dest = (u32 *)p_img_hdr_v1;

	DSL_DP_FCT_TRACE;

	p_fw_info->hdr_size = 0;
	p_fw_info->hdr_struct_size = 0;
	if (fw_len_byte < sizeof(struct aca_fw_image_hdr_v1_s))
	{
		pr_err("DSL_DP(%s) - invalid image size = %d (struct hdr size = %d)\n",
			__func__, fw_len_byte, sizeof(struct aca_fw_image_hdr_v1_s));
		return -EINVAL;
	}

	for (i = 0; i < (sizeof(struct aca_fw_image_hdr_v1_s) / sizeof(u32)); i++)
		{p_dest[i] = dpos_be32_to_cpu(p_src[i]);}

	/* pr_info("ACA FW Version Info: build=%d, branch=%d, major=%d, minor=%d\n",
		ACA_FW_IM_HDR_V1__VER_BUILD_GET(p_img_hdr_v1),
		ACA_FW_IM_HDR_V1__VER_BRANCH_GET(p_img_hdr_v1),
		ACA_FW_IM_HDR_V1__VER_MAJOR_GET(p_img_hdr_v1),
		ACA_FW_IM_HDR_V1__VER_MINOR_GET(p_img_hdr_v1)); */

	if ((ACA_FW_IM_HDR_V1__TYPE_IMG_GET(p_img_hdr_v1) > ACA_FW_IMG_TYPE_V1_LAST) ||
	    (ACA_FW_IM_HDR_V1__TYPE_SOC_GET(p_img_hdr_v1) == e_aca_fw_soc_type_v1_none))
	{
		pr_err("DSL_DP(%s) - invalid image type (img=%d, soc=%d)\n",
			__func__,
			ACA_FW_IM_HDR_V1__TYPE_IMG_GET(p_img_hdr_v1),
			ACA_FW_IM_HDR_V1__TYPE_SOC_GET(p_img_hdr_v1));
		return -EINVAL;
	}

	if (fw_len_byte < p_img_hdr_v1->hdr_size)
	{
		pr_err("DSL_DP(%s) - invalid image size = %d (image hdr size = %d)\n",
			__func__, fw_len_byte, p_img_hdr_v1->hdr_size);
		return -EINVAL;
	}

	/*
	pr_info("ACA FW Type Info: image=%d (%s), SOC=%d (%s)\n",
		ACA_FW_IM_HDR_V1__TYPE_IMG_GET(p_img_hdr_v1),
		ACA_FW_IMG_TYPE_V1_NAME_GET(ACA_FW_IM_HDR_V1__TYPE_IMG_GET(p_img_hdr_v1)),
		ACA_FW_IM_HDR_V1__TYPE_SOC_GET(p_img_hdr_v1),
		ACA_FW_SOC_TYPE_V1_NAME_GET(ACA_FW_IM_HDR_V1__TYPE_SOC_GET(p_img_hdr_v1)));
	pr_info("ACA FW Hdr Info: hdr_size=%d, fw_size=%d, num_section=%d\n",
		p_img_hdr_v1->hdr_size, p_img_hdr_v1->fw_size, p_img_hdr_v1->num_section);
	*/

	p_fw_info->hdr_size = p_img_hdr_v1->hdr_size;
	p_fw_info->hdr_struct_size = sizeof(struct aca_fw_image_hdr_v1_s);

	return 0;
}
#endif	/* #if (DRV_DSL_DP_SUPPORT_ACA_FW_VERS_V1 == 1) */

#if (DRV_DSL_DP_SUPPORT_ACA_FW_VERS_V2 == 1)
static int aca_fw_init__img_hdr_v2_get(
	const char *p_fw_data,
	const u32 fw_len_byte,
	struct dsl_dp_aca_fw_info_s *p_fw_info)
{
	int i;
	const u32 *p_src = (u32 *)p_fw_data;
	struct aca_fw_image_hdr_v2_s *p_img_hdr_v2 = &p_fw_info->img_hdr_u.img_hdr_v2;
	u32 *p_dest = (u32 *)p_img_hdr_v2;

	DSL_DP_FCT_TRACE;

	p_fw_info->hdr_size = 0;
	p_fw_info->hdr_struct_size = 0;
	if (fw_len_byte < sizeof(struct aca_fw_image_hdr_v2_s))
	{
		pr_err("DSL_DP(%s) - invalid image size = %d (struct hdr size = %d)\n",
			__func__, fw_len_byte, sizeof(struct aca_fw_image_hdr_v2_s));
		return -EINVAL;
	}

	for (i = 0; i < (sizeof(struct aca_fw_image_hdr_v2_s) / sizeof(u32)); i++)
		{p_dest[i] = dpos_be32_to_cpu(p_src[i]);}

	/*
	   validate FW header information
	*/
	if (fw_len_byte < p_img_hdr_v2->hdr_size)
	{
		pr_err("DSL_DP(%s) - invalid image size = %d (image hdr size = %d)\n",
			__func__, fw_len_byte, p_img_hdr_v2->hdr_size);
		return -EINVAL;
	}
	if (   (ACA_FW_IM_HDR_V2__SOC_TYPE_GET(p_img_hdr_v2) > ACA_FW_IMG_SOC_TYPE_V2_LAST)
	    || (ACA_FW_IM_HDR_V2__CHIP_TYPE_GET(p_img_hdr_v2) > ACA_FW_IMG_CHIP_TYPE_V2_LAST)
	    || (ACA_FW_IM_HDR_V2__BUILT_TYPE_GET(p_img_hdr_v2) > ACA_FW_IMG_BUILT_TYPE_V2_LAST)
	    || (ACA_FW_IM_HDR_V2__FW_TYPE_GET(p_img_hdr_v2) > ACA_FW_IMG_FW_TYPE_V2_LAST))
	{
		pr_err("DSL_DP(%s) - invalid image (SOC=0x%X, Chip=0x%X, Built=0x%X, FW=0x%X)\n",
			__func__,
			ACA_FW_IM_HDR_V2__SOC_TYPE_GET(p_img_hdr_v2),
			ACA_FW_IM_HDR_V2__CHIP_TYPE_GET(p_img_hdr_v2),
			ACA_FW_IM_HDR_V2__BUILT_TYPE_GET(p_img_hdr_v2),
			ACA_FW_IM_HDR_V2__FW_TYPE_GET(p_img_hdr_v2));
		return -EINVAL;
	}

	/*
	   check type info - must match
	*/
	if (   (ACA_FW_IM_HDR_V2__SOC_TYPE_GET(p_img_hdr_v2) != e_aca_fw_img_soc_type_v2_grx500)
	    && (ACA_FW_IM_HDR_V2__SOC_TYPE_GET(p_img_hdr_v2) != e_aca_fw_img_soc_type_v2_grx750))
	{
		pr_err("DSL_DP(%s) - invalid image, SOC=0x%X not supported\n",
			__func__, ACA_FW_IM_HDR_V2__SOC_TYPE_GET(p_img_hdr_v2));
		return -EINVAL;
	}
	if (ACA_FW_IM_HDR_V2__CHIP_TYPE_GET(p_img_hdr_v2) != e_aca_fw_img_chip_type_v2_vrx618)
	{
		pr_err("DSL_DP(%s) - invalid image, CHIP=0x%X not supported\n",
			__func__, ACA_FW_IM_HDR_V2__CHIP_TYPE_GET(p_img_hdr_v2));
		return -EINVAL;
	}
	if (ACA_FW_IM_HDR_V2__FW_TYPE_GET(p_img_hdr_v2) != e_aca_fw_img_fw_type_v2_dp)
	{
		pr_err("DSL_DP(%s) - invalid image, FW=0x%X not supported\n",
			__func__, ACA_FW_IM_HDR_V2__FW_TYPE_GET(p_img_hdr_v2));
		return -EINVAL;
	}

	DSL_DP_TRACE_MISC(("ACA FW Hdr V2: version=0x%04X, SOC=0x%X (%s), Chip=0x%X (%s), Built=0x%X (%s), FW=0x%X (%s)\n",
		ACA_FW_IM_HDR_V2__VERSION_GET(p_img_hdr_v2),
		ACA_FW_IM_HDR_V2__SOC_TYPE_GET(p_img_hdr_v2),
		ACA_FW_IMG_SOC_TYPE_V2_NAME_GET(ACA_FW_IM_HDR_V2__SOC_TYPE_GET(p_img_hdr_v2)),
		ACA_FW_IM_HDR_V2__CHIP_TYPE_GET(p_img_hdr_v2),
		ACA_FW_IMG_CHIP_TYPE_V2_NAME_GET(ACA_FW_IM_HDR_V2__CHIP_TYPE_GET(p_img_hdr_v2)),
		ACA_FW_IM_HDR_V2__BUILT_TYPE_GET(p_img_hdr_v2),
		ACA_FW_IMG_BUILT_TYPE_V2_NAME_GET(ACA_FW_IM_HDR_V2__BUILT_TYPE_GET(p_img_hdr_v2)),
		ACA_FW_IM_HDR_V2__FW_TYPE_GET(p_img_hdr_v2),
		ACA_FW_IMG_FW_TYPE_V2_NAME_GET(ACA_FW_IM_HDR_V2__FW_TYPE_GET(p_img_hdr_v2))));
	DSL_DP_TRACE_MISC(("ACA FW Hdr V2: hdr_size=%d, fw_size=%d, num_section=%d\n",
		p_img_hdr_v2->hdr_size, p_img_hdr_v2->fw_size, p_img_hdr_v2->num_section));

/*
	pr_info("####: 0x%08X, 0x%08X, 0x%08X, 0x%08X, 0x%08X\n",
		p_fw_info->img_hdr_u.img_hdr_raw.hdr_field[0],
		p_fw_info->img_hdr_u.img_hdr_raw.hdr_field[1],
		p_fw_info->img_hdr_u.img_hdr_raw.hdr_field[2],
		p_fw_info->img_hdr_u.img_hdr_raw.hdr_field[3],
		p_fw_info->img_hdr_u.img_hdr_raw.hdr_field[4]);
*/
	p_fw_info->hdr_size = p_img_hdr_v2->hdr_size;
	p_fw_info->hdr_struct_size = sizeof(struct aca_fw_image_hdr_v2_s);

	return 0;
}
#endif	/* #if (DRV_DSL_DP_SUPPORT_ACA_FW_VERS_V2 == 1) */

static int aca_fw_init__img_hdr_get(
	const char *p_fw_data,
	const u32 fw_len_byte,
	struct dsl_dp_aca_fw_info_s *p_fw_info)
{
	int retval;
	const u32 *p_src = (u32 *)p_fw_data;
	u32 img_magic;

	DSL_DP_FCT_TRACE;

	if (fw_len_byte < sizeof(struct aca_fw_image_hdr_raw_s))
	{
		pr_err("DSL_DP(%s) - invalid image size = %d (raw hdr size = %d)\n",
			__func__, fw_len_byte, sizeof(struct aca_fw_image_hdr_raw_s));
		return -EINVAL;
	}

	/* get image format: check for magic number */
	img_magic = dpos_be32_to_cpu(p_src[ACA_FW_IMAGE_HDR_V2__MAGIC_POS]);

	switch (img_magic)
	{
	case ACA_FW_IMAGE_HDR_V2__MAGIC_VAL:
	case ACA_FW_IMAGE_HDR_V2__MAGIC_VAL_TMP:
#		if (DRV_DSL_DP_SUPPORT_ACA_FW_VERS_V2 == 1)
		retval = aca_fw_init__img_hdr_v2_get(
			p_fw_info->p_fw_data, fw_len_byte, p_fw_info);
#		else
		pr_err("DSL_DP(%s) - FW image format V2 not built-in\n", __func__);
		retval = -EINVAL;
#		endif
		break;
	default:
#		if (DRV_DSL_DP_SUPPORT_ACA_FW_VERS_V1 == 1)
		retval = aca_fw_init__img_hdr_v1_get(
			p_fw_info->p_fw_data, fw_len_byte, p_fw_info);
#		else
		pr_err("DSL_DP(%s) - FW image format V1 not built-in\n", __func__);
		retval = -EINVAL;
#		endif
		break;
	}

	return retval;
}



/*
   - load FW binary
   - check image
   - parse FW
   --> keep the basic header info
*/
int drv_dsl_dp_aca_fw_setup(
	const unsigned int dev_num,
	const char *p_dir_name,
	const char *p_file_name,
	struct dsl_dp_aca_fw_info_s *p_fw_info)
{
	int retval = 0;

	DSL_DP_FCT_TRACE;

	if (p_fw_info == NULL)
	{
		pr_err("DSL_DP(%s) - missing init\n", __func__);
		return -1;
	}
	if (p_file_name == NULL)
	{
		pr_err("DSL_DP(%s) - missing name\n", __func__);
		return -1;
	}

	if (dsl_dp_fw_file_load(
			dev_num, p_dir_name, p_file_name,
			sizeof(p_fw_info->fw_full_name), p_fw_info->fw_full_name,
			&p_fw_info->fw_len_byte, &p_fw_info->p_fw_data) != 0)
	{
		pr_err("DSL_DP(%s) - cannot load FW <%s/%s>\n",
			__func__,
			p_dir_name ? p_dir_name : "dir_missing",
			p_file_name ? p_file_name : "file_missing");
		p_fw_info->fw_full_name[0] = '\0';
		return -1;
	}

	if ((retval = aca_fw_init__img_hdr_get(
			p_fw_info->p_fw_data, p_fw_info->fw_len_byte,
			p_fw_info)) != 0)
		{goto DSL_DP_ACA_FW_INIT_ERR;}

	if ((retval = aca_fw_init__fw_parse(p_fw_info)) != 0)
	{
		pr_err("DSL_DP(%s) - fw_parse failed\n", __func__);
		goto DSL_DP_ACA_FW_INIT_ERR;
	}

	return retval;

DSL_DP_ACA_FW_INIT_ERR:
	(void)dsl_dp_fw_file_release(p_fw_info->fw_full_name,
		&p_fw_info->fw_len_byte, &p_fw_info->p_fw_data);

	return retval;
}

int drv_dsl_dp_aca_fw_release(
	struct dsl_dp_aca_fw_info_s *p_fw_info)
{
	DSL_DP_FCT_TRACE;

	if (p_fw_info == NULL)
		{return 0;}

	(void)dsl_dp_fw_file_release(p_fw_info->fw_full_name,
		(unsigned int *)&p_fw_info->fw_len_byte, &p_fw_info->p_fw_data);

	dpos_memset(p_fw_info, 0x0, sizeof(struct dsl_dp_aca_fw_info_s));

	return 0;
}

