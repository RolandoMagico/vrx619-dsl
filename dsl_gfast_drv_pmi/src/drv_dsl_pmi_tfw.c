/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/


/** \file
   Phy Management Interface (PMI) Driver - EOC Transparent Forwarding (TFW).
*/

#include "ifx_types.h"

#include "drv_dsl_pmi_config.h"
#include "drv_dsl_pmi_osmap.h"

#include "drv_dsl_pmi_debug.h"
#include "drv_dsl_pmi_error.h"
#include "drv_dsl_pmi_interface.h"

#include "drv_dsl_pmi_api.h"
#include "drv_dsl_pmi_dev_access.h"
#include "drv_dsl_pmi_tfw.h"
#include "drv_dsl_pmi_tfw_api.h"
#include "drv_dsl_pmi_fw_include.h"

#ifdef __GNUC__
#	define DRV_PMI_FCT_IS_NOT_USED __attribute__ ((unused))
#else
#	define DRV_PMI_FCT_IS_NOT_USED
#endif

#ifdef PMI_STATIC
#undef PMI_STATIC
#endif

#ifdef PMI_DEBUG
#define PMI_STATIC
#else
#define PMI_STATIC	static
#endif

#define DRV_PMI_TFW_WAIT_CYCLE_TIME_MS	10
#define DRV_PMI_TFW_TAN_RESET		0xFFFFFFFF
#define DRV_PMI_TFW_WINDOW_SIZE_ADD	2

/* Transfer enable - increase PMI thread performance */
#define DRV_PMI_TFW_POLL_CYCLE_TIME_MS	10
#define DRV_PMI_TFW_SLEEP_CYCLE_TIME_MS	10


/* G.Fast Annex-S: EOC Datagram - operation code (fix 0x0A) */
#define G9701_ANNEX_S_EOC_HDR__OPERATION_CODE	0x0A
/* G.Fast Annex-S: EOC Datagram - request type (fix 0x01) */
#define G9701_ANNEX_S_EOC_HDR__REQUEST_TYPE	0x01
/* G.Fast Annex-S: Datagram - datagram ID (fix 0x01) */
#define G9701_ANNEX_S_DGR_HDR__DATAGRAM_ID	0x01


/* validation check - filter mode */
#define DRV_PMI_TFW_IOCT_FILTER_MODE_ISVALID(FILTER_MODE) \
	((((FILTER_MODE) >= DSL_PMI_TFW_FILTER_MODE_FIRST) && \
		((FILTER_MODE) <= DSL_PMI_TFW_FILTER_MODE_LAST)) ? 1 : 0)

#if (DSL_PMI_SUPPORT_TFW == 1)
#define DRV_PMI_TFW_CTX_P(P_DEVICE) (P_DEVICE)->p_tfw_ctx

#define DRV_PMI_LOCK_TFW_DEVICE_GET(P_DEV)\
		(void)pmios_lockget(&(P_DEV)->tfw_lock)
#define DRV_PMI_LOCK_TFW_DEVICE_RELEASE(P_DEV)\
		(void)pmios_lockrelease(&(P_DEV)->tfw_lock)

#define DRV_PMI_TFW_ISON(P_DEV) \
	((DRV_PMI_TFW_CTX_P(P_DEV) == IFX_NULL) ? 0 : \
		((DRV_PMI_TFW_CTX_P(P_DEV)->e_tfw_payl_filter_mode != e_tfw_payl_filter_mode_none) ? 1 : 0))
#define DRV_PMI_TFW_ISOFF(P_DEV) \
	((DRV_PMI_TFW_CTX_P(P_DEV) == IFX_NULL) ? 0 : \
		((DRV_PMI_TFW_CTX_P(P_DEV)->e_tfw_payl_filter_mode == e_tfw_payl_filter_mode_none) ? 1 : 0))

#define DRV_PMI_TFW_FILTER_IS_FW_EOC(P_TFW_CTX) \
	(((P_TFW_CTX)->e_tfw_payl_filter_mode == e_tfw_payl_filter_mode_fw_eoc_msg) ? 1 : 0)
#define DRV_PMI_TFW_FILTER_IS_EOC(P_TFW_CTX) \
	(((P_TFW_CTX)->e_tfw_payl_filter_mode == e_tfw_payl_filter_mode_eoc_msg) ? 1 : 0)

#if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)
#	define DRV_PMI_TFW_RECV_FLOW_STATUS_GET(P_TFW_BUF) \
		(P_TFW_BUF)->e_flow_status
#	define DRV_PMI_TFW_RECV_FLOW_STATUS_SET(P_TFW_BUF, NEW_VAL) \
		/*lint -e{717} */ \
		do {(P_TFW_BUF)->e_flow_status = (NEW_VAL);} while (0)

#	define DRV_PMI_TFW_RECV_FLOW_IS_SYNC(P_TFW_BUF) \
		(((P_TFW_BUF)->e_flow_status == e_pmi_tfw_recv_flow_in_sync) ? 1 : 0)
#	define DRV_PMI_TFW_RECV_FLOW_IS_NOSYNC(P_TFW_BUF) \
		(((P_TFW_BUF)->e_flow_status == e_pmi_tfw_recv_flow_no_sync) ? 1 : 0)
#endif


/* ToDo - move to API header (see also Debug stream implementation) */
#define DRV_PMI_ALIGNED_SIZE(SIZE_REQ, SIZE_UNIT) \
	((((SIZE_REQ) / (SIZE_UNIT)) + ((((SIZE_REQ) % (SIZE_UNIT)) > 0) ? 1 : 0)) * (SIZE_UNIT))

#define DRV_PMI_ALIGNED_SIZE_U32(SIZE_REQ) \
		DRV_PMI_ALIGNED_SIZE((SIZE_REQ), sizeof(IFX_uint32_t))

/* Annex-S EOC Transfer order is big endian (net order) */
#define PMI_ANNEX_S_EOC_ORDER	PMIOS_BIG_ENDIAN
#if (PMIOS_BYTE_ORDER != PMI_ANNEX_S_EOC_ORDER)
#	define PMI_TFW_N2H_SWAP16(VAL16) \
		(((IFX_uint16_t)(((IFX_uint16_t)(VAL16) & 0xFF00) >> 8)) \
		 | ((((IFX_uint16_t)(VAL16) & 0x00FF) << 8)))
#else
#	define PMI_TFW_N2H_SWAP16(VAL16) (VAL16)
#endif

#define PMI_FW_HDR_ORDER_LITTLE 1
#if (PMI_FW_HDR_ORDER_LITTLE == 1)
	/* First Implementation: the FW Header is in device order (little end)
	   --> has to be change with the next FW version */
#	if(PMIOS_BYTE_ORDER != PMIOS_LITTLE_ENDIAN)
#		define PMI_TFW_FW_HDR_SWAP16(VAL16) \
			(((IFX_uint16_t)(((IFX_uint16_t)(VAL16) & 0xFF00) >> 8)) \
			 | ((((IFX_uint16_t)(VAL16) & 0x00FF) << 8)))
#	else
#		define PMI_TFW_FW_HDR_SWAP16(VAL16) (VAL16)
#	endif
#else
	/* Final Implementation: the FW Header is in net order (big end) */
#	define PMI_TFW_FW_HDR_SWAP16	PMI_TFW_N2H_SWAP16
#endif

#endif /* #if (DSL_PMI_SUPPORT_TFW == 1) */




#if (DSL_PMI_SUPPORT_TFW == 1)
/* Get the size of data that can be read starting from the current pointer
	up to the p_tfw_buf_wr indicator (p_tfw_buf is a ring buffer) */
PMI_STATIC IFX_uint_t tfw_buffer__wr_data_size_get(
	struct pmi_tfw_buffer_s *p_tfw_buf,
	IFX_uint8_t *p_curr_pos)
{
	IFX_uint_t curr_data_size = 0;

	if (p_curr_pos <= p_tfw_buf->p_tfw_buf_wr)
	{
		curr_data_size = (IFX_uint_t)(p_tfw_buf->p_tfw_buf_wr - p_curr_pos);
	}
	else
	{
		curr_data_size = (IFX_uint_t)(
			(p_tfw_buf->p_tfw_buf_end - p_curr_pos) +
			(p_tfw_buf->p_tfw_buf_wr - p_tfw_buf->p_tfw_buf_start));
	}

	return curr_data_size;
}
#define PMI_TFW_DEBUG_BUFFER 0

#if (PMI_TFW_DEBUG_BUFFER == 1)
PMI_STATIC IFX_void_t tfw_buffer__show(
	struct pmi_tfw_buffer_s *p_tfw_buf,
	IFX_uint_t max_show,
	IFX_uint_t start_off)
{
	IFX_uint_t i, show_bytes;
	IFX_uint8_t *p_start;

	if (start_off == 0xFFFFFFFF)
	{
		p_start = p_tfw_buf->p_tfw_buf_rd;
		show_bytes = max_show ?
			max_show : tfw_buffer__wr_data_size_get(p_tfw_buf, p_start);
	}
	else
	{
		p_start = p_tfw_buf->p_tfw_buf_start + start_off;
		show_bytes = max_show ?
			max_show : tfw_buffer__wr_data_size_get(p_tfw_buf, p_start);
	}


	for (i = 0; i < show_bytes; i++)
	{
		if (!(i & 0xF))
		{
			PMIOS_PRINT_INT_DBG(PMI_CRLF);
			PMIOS_PRINT_INT_DBG("  [%4d]", i);
		}
		PMIOS_PRINT_INT_DBG(" %02X", *p_start++);
		if (p_start >= p_tfw_buf->p_tfw_buf_end)
			{p_start = p_tfw_buf->p_tfw_buf_start;}
	}
	PMIOS_PRINT_INT_DBG(PMI_CRLF);

	return;
}
#endif /* #if (PMI_TFW_DEBUG_BUFFER == 1) */

#if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)

/* Check
   - max size of EOC Datagram
   - EOC Header - fixed values */
inline static IFX_int_t tfw_buffer__fw_eoc_hdr_check(
	struct vrx618_fw_tfw_eoc_hdr_s *p_fw_eoc_hdr)
{
	if (PMI_TFW_FW_HDR_SWAP16(p_fw_eoc_hdr->fw_msg_hdr.eoc_dgr_len) >
			DSL_PMI_TFW_MAX_ANNEX_S_DGR_SIZE)
		{return PMI_ERR(RET_PMI_TFW_FW_HDR);}
	if (  (p_fw_eoc_hdr->eoc_hdr.operation_code != G9701_ANNEX_S_EOC_HDR__OPERATION_CODE)
	   || (p_fw_eoc_hdr->eoc_hdr.request_type != G9701_ANNEX_S_EOC_HDR__REQUEST_TYPE))
		{return PMI_ERR(RET_PMI_TFW_EOC_HDR);}

	return IFX_SUCCESS;
}

/* Check
   - size of EOC Datagram against FW value
   - Dgr Header - fixed values
   - Protocol: tbd
     - Section id,
     - transition Id ? */
inline static IFX_int_t tfw_buffer__dgr_hdr_check(
	struct g9701_annex_s_dgr_hdr_s *p_dgr_hdr,
	IFX_uint_t eoc_dgr_len)
{
	if (p_dgr_hdr->datagram_id != G9701_ANNEX_S_DGR_HDR__DATAGRAM_ID)
		{return PMI_ERR(RET_PMI_TFW_DGR_HDR);}

	if (eoc_dgr_len != ((IFX_uint_t)PMI_TFW_N2H_SWAP16(p_dgr_hdr->message_len)
			+ (IFX_uint_t)sizeof(struct g9701_annex_s_eoc_dgr_hdr_s)))
		{return PMI_ERR(RET_PMI_TFW_DGR_LEN);}

	return IFX_SUCCESS;
}
#endif /* #if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1) */


PMI_STATIC IFX_int_t tfw_dev_release(
	struct dsl_pmi_dev_context_s *p_device)
{
	struct pmi_tfw_context_s *p_tfw_ctx = IFX_NULL;

	if ((p_tfw_ctx = DRV_PMI_TFW_CTX_P(p_device)) == IFX_NULL)
		{return IFX_SUCCESS;}
	DRV_PMI_TFW_CTX_P(p_device) = IFX_NULL;

	(void)pmios_evt_delete(&p_tfw_ctx->tfw_evt);
	pmios_memfree(p_tfw_ctx);

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t tfw_dev_create(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_tfw_dev_config_s *p_tfw_dev_config,
	struct pmi_tfw_context_s **pp_tfw_ctx)
{
	IFX_uint_t tfw_sec_buf_size = 0, mem_size = 0, cfg_window_size = 0;
	IFX_uint8_t *p_mem = IFX_NULL, *p_win_buf = IFX_NULL;
	struct pmi_tfw_context_s *p_tfw_ctx = IFX_NULL;
#	if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)
	IFX_uint_t dgr_node_dir_size = 0;
	struct pmi_tfw_buffer_dgr_node_s *p_node_root = IFX_NULL;
#	endif

	if ((p_tfw_ctx = DRV_PMI_TFW_CTX_P(p_device)) != IFX_NULL)
	{
		PMI_USR_ERR(PMI,
			("PMI[%02d]: tfw_dev_create - device already exists" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_EXISTS);
	}

#	if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 0)
	if (p_tfw_dev_config->e_tfw_payl_filter_mode == e_tfw_payl_filter_mode_eoc_msg)
	{
		PMI_USR_ERR(PMI,
			("PMI[%02d]: tfw_dev_create - filter mode = eoc_msg not built-in" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));

		return PMI_ERR(RET_PMI_NOT_BUILT_IN);
	}
#	endif

	if (p_tfw_dev_config->window_size > DSL_PMI_TFW_MAX_WINDOW_SIZE)
	{
		PMI_USR_ERR(PMI,
			("PMI[%02d]: tfw_dev_create - invalid window_size=%d (max=%d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_tfw_dev_config->window_size,
			DSL_PMI_TFW_MAX_WINDOW_SIZE));
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}
	cfg_window_size = p_tfw_dev_config->window_size + DRV_PMI_TFW_WINDOW_SIZE_ADD;
	if (cfg_window_size > DSL_PMI_TFW_MAX_WINDOW_SIZE)
		{cfg_window_size = DSL_PMI_TFW_MAX_WINDOW_SIZE;}

	/* Calculate the required buffer size for all section (window_size) + context
	   Section size:
	     max section size (1020 bytes)
	   + 1 length field (2 bytes) per section
	   + 1 pad field per section --> 32bit aligned
	*/
	tfw_sec_buf_size = DRV_PMI_ALIGNED_SIZE_U32(
		(DSL_PMI_TFW_MAX_ANNEX_S_DGR_SIZE + sizeof(IFX_uint16_t)));
	mem_size = DRV_PMI_ALIGNED_SIZE_U32(sizeof(struct pmi_tfw_context_s)) +
		(tfw_sec_buf_size * cfg_window_size);
#	if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)
	if (p_tfw_dev_config->e_tfw_payl_filter_mode == e_tfw_payl_filter_mode_eoc_msg)
	{
		dgr_node_dir_size = DRV_PMI_ALIGNED_SIZE_U32(
			sizeof(struct pmi_tfw_buffer_dgr_node_s)
			* (cfg_window_size * PMI_TFW_DGR_NODE_DIR_SIZE));
		mem_size += dgr_node_dir_size;
	}
#	endif
	if ((p_mem = pmios_memalloc(mem_size)) == IFX_NULL)
	{
		PMI_USR_ERR(PMI,
			("PMI[%02d]: tfw_dev_create - mem alloc failed "
			 "(used_window_size=%d * tfw_sec_buf_size=%d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device),
			cfg_window_size, tfw_sec_buf_size));
		return PMI_ERR(RET_PMI_MEM);
	}
	pmios_memset(p_mem, 0x0, mem_size);
	p_tfw_ctx = (struct pmi_tfw_context_s *)p_mem;
#	if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)
	if (p_tfw_dev_config->e_tfw_payl_filter_mode == e_tfw_payl_filter_mode_eoc_msg)
	{
		p_node_root = (struct pmi_tfw_buffer_dgr_node_s *)
			(p_mem + DRV_PMI_ALIGNED_SIZE_U32(sizeof(struct pmi_tfw_context_s)));
		p_win_buf = p_mem
			+ DRV_PMI_ALIGNED_SIZE_U32(sizeof(struct pmi_tfw_context_s))
			+ dgr_node_dir_size;
	}
	else
	{
		p_win_buf = p_mem + DRV_PMI_ALIGNED_SIZE_U32(sizeof(struct pmi_tfw_context_s));
	}
#	else
	p_win_buf = p_mem + DRV_PMI_ALIGNED_SIZE_U32(sizeof(struct pmi_tfw_context_s));
#	endif

	if (pmios_evt_init(&p_tfw_ctx->tfw_evt) != IFX_SUCCESS)
	{
		pmios_memfree(p_mem);
		PMI_USR_ERR(PMI,
			("PMI[%02d]: tfw_dev_create - OS event setup failed" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_OS);
	}
	p_tfw_ctx->b_tfw_evt_need_wakeup = IFX_FALSE;

	p_tfw_ctx->tfw_buf.tfw_sec_buf_size = tfw_sec_buf_size;
	p_tfw_ctx->tfw_buf.tfw_buffer_size = tfw_sec_buf_size * cfg_window_size;
	p_tfw_ctx->tfw_buf.p_tfw_buf_start = p_win_buf;
	p_tfw_ctx->tfw_buf.p_tfw_buf_end = p_win_buf + p_tfw_ctx->tfw_buf.tfw_buffer_size;
	p_tfw_ctx->tfw_buf.p_tfw_buf_rd = p_tfw_ctx->tfw_buf.p_tfw_buf_start;
	p_tfw_ctx->tfw_buf.p_tfw_buf_wr = p_tfw_ctx->tfw_buf.p_tfw_buf_start;
	p_tfw_ctx->tfw_buf.tfw_flush_data_size = 0;
	p_tfw_ctx->tfw_buf.tfw_wr_data_size = 0;
	p_tfw_ctx->tfw_buf.tfw_total_data_size = 0;

#	if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)
	if (p_tfw_dev_config->e_tfw_payl_filter_mode == e_tfw_payl_filter_mode_eoc_msg)
	{
		DRV_PMI_TFW_RECV_FLOW_STATUS_SET(&p_tfw_ctx->tfw_buf,
			e_pmi_tfw_recv_flow_in_sync);
		p_tfw_ctx->tfw_buf.n_nodes = cfg_window_size * PMI_TFW_DGR_NODE_DIR_SIZE;
		p_tfw_ctx->tfw_buf.p_node_root = p_node_root;
		p_tfw_ctx->tfw_buf.n_used_nodes = 0;
		p_tfw_ctx->tfw_buf.curr_node_wr = 0;
		p_tfw_ctx->tfw_buf.curr_node_rd = 0;
	}
#	endif

	p_tfw_ctx->tfw_evt_msg_tan = DRV_PMI_TFW_TAN_RESET;
	p_tfw_ctx->user_window_size = p_tfw_dev_config->window_size;
	p_tfw_ctx->cfg_window_size = cfg_window_size;
	p_tfw_ctx->e_tfw_payl_filter_mode = p_tfw_dev_config->e_tfw_payl_filter_mode;

	*pp_tfw_ctx = p_tfw_ctx;

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t tfw_dev_statistic_reset(
	struct dsl_pmi_dev_context_s *p_device)
{
#if (DSL_PMI_SUPPORT_STATISTICS == 1)
	pmios_memset(&p_device->tfw_statistic, 0x0,
		sizeof(struct dsl_pmi_tfw_statistic_s));

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

PMI_STATIC IFX_int_t tfw_dev_buffer_reset(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_tfw_context_s *p_tfw_ctx)
{
	p_tfw_ctx->tfw_buf.tfw_flush_data_size = 0;
	p_tfw_ctx->tfw_buf.tfw_wr_data_size = 0;
	p_tfw_ctx->tfw_buf.tfw_total_data_size = 0;
	if (p_tfw_ctx->tfw_buf.p_tfw_buf_start)
		{pmios_memset(p_tfw_ctx->tfw_buf.p_tfw_buf_start, 0x0,
			p_tfw_ctx->tfw_buf.tfw_buffer_size);}
	p_tfw_ctx->tfw_buf.p_tfw_buf_rd = p_tfw_ctx->tfw_buf.p_tfw_buf_start;
	p_tfw_ctx->tfw_buf.p_tfw_buf_wr = p_tfw_ctx->tfw_buf.p_tfw_buf_start;

	p_tfw_ctx->tfw_evt_msg_tan = DRV_PMI_TFW_TAN_RESET;
	/* wakeup waiting user */
	if (p_tfw_ctx->b_tfw_evt_need_wakeup)
		{pmios_evt_wakeup(&p_tfw_ctx->tfw_evt);}

	return IFX_SUCCESS;
}

#if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)
PMI_STATIC IFX_int_t tfw_dev_node_dir_reset(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_tfw_context_s *p_tfw_ctx,
	enum pmi_tfw_recv_flow_status_e e_recv_flow_status)
{
	if (!p_tfw_ctx->tfw_buf.p_node_root)
		{return IFX_SUCCESS;}

	pmios_memset(p_tfw_ctx->tfw_buf.p_node_root, 0x0,
		p_tfw_ctx->tfw_buf.n_nodes * sizeof(struct pmi_tfw_buffer_dgr_node_s));

	DRV_PMI_TFW_RECV_FLOW_STATUS_SET(&p_tfw_ctx->tfw_buf, e_recv_flow_status);
	p_tfw_ctx->tfw_buf.n_used_nodes = 0;
	p_tfw_ctx->tfw_buf.curr_node_wr = 0;
	p_tfw_ctx->tfw_buf.curr_node_rd = 0;

	return IFX_SUCCESS;
}
#endif

PMI_STATIC IFX_int_t tfw_reset(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_tfw_context_s *p_tfw_ctx,
	IFX_uint_t rst_cntrl)
{
	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
	if (rst_cntrl & DSL_PMI_IOCTL_TFW_RESET_STAT)
		{(void)tfw_dev_statistic_reset(p_device);}
	if (rst_cntrl & DSL_PMI_IOCTL_TFW_RESET_WIN_BUF)
	{
		(void)tfw_dev_buffer_reset(p_device, p_tfw_ctx);
#		if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)
		(void)tfw_dev_node_dir_reset(p_device,
			p_tfw_ctx, e_pmi_tfw_recv_flow_in_sync);
#		endif
	}
	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t tfw_drv_data_trans_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_tfw_context_s *p_tfw_ctx,
	enum dsl_pmi_tfw_drv_data_trans_e e_drv_data_trans)
{
	/*
	   Start:
	   - save current polling thread timings
	     (global location: if we have 2 lines --> save it only once)
	   - update new TFW polling timing parameters
	   - set TFW activ
	   Stop:
	   - tbd: wakeup TFW data get user ?
	   - set TFW inactiv
	   - restore polling thread timings
	*/
	switch (e_drv_data_trans)
	{
	case e_tfw_drv_data_trans_disable:
		if ((p_tfw_ctx->curr_thr_cfg.e_drv_data_trans == e_tfw_drv_data_trans_enable) &&
		    (p_tfw_ctx->curr_thr_cfg.thr_num == p_device->thr_num))
		{
			DSL_PMI_G_CFG_POLL_CYCLE_TIME_MS = p_tfw_ctx->curr_thr_cfg.thr_cycle_time;
			DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS= p_tfw_ctx->curr_thr_cfg.thr_sleep_time;
			p_tfw_ctx->curr_thr_cfg.e_drv_data_trans = e_tfw_drv_data_trans_disable;
		}
		break;
	case e_tfw_drv_data_trans_enable:
		if (p_tfw_ctx->curr_thr_cfg.e_drv_data_trans == e_tfw_drv_data_trans_disable)
		{
			p_tfw_ctx->curr_thr_cfg.thr_cycle_time = DSL_PMI_G_CFG_POLL_CYCLE_TIME_MS;
			p_tfw_ctx->curr_thr_cfg.thr_sleep_time = DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS;
			DSL_PMI_G_CFG_POLL_CYCLE_TIME_MS = DRV_PMI_TFW_POLL_CYCLE_TIME_MS;
			DSL_PMI_G_CFG_SLEEP_CYCLE_TIME_MS = DRV_PMI_TFW_SLEEP_CYCLE_TIME_MS;
			p_tfw_ctx->curr_thr_cfg.e_drv_data_trans = e_tfw_drv_data_trans_enable;
			p_tfw_ctx->curr_thr_cfg.thr_num = p_device->thr_num;
		}
		break;
	default:
		return PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	}

	return IFX_SUCCESS;
}

#if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)

PMI_STATIC IFX_int_t tfw_node__reset(
	struct pmi_tfw_buffer_dgr_node_s *p_dgr_node)
{
	pmios_memset(p_dgr_node, 0x0, sizeof(struct pmi_tfw_buffer_dgr_node_s));

	return IFX_SUCCESS;
}

PMI_STATIC struct pmi_tfw_buffer_dgr_node_s *tfw_node__wr_peek(
	struct pmi_tfw_buffer_s *p_tfw_buf)
{
	struct pmi_tfw_buffer_dgr_node_s *p_curr_node = IFX_NULL;

	p_curr_node = &p_tfw_buf->p_node_root[p_tfw_buf->curr_node_wr];

	if ((p_curr_node->p_fw_eoc_msg_start != IFX_NULL) &&
		(p_curr_node->waiting_data == 0)) /* node ready for read */
		{return IFX_NULL;}

	return p_curr_node; /* peek new node for write */
}


/* write done - step to the next
*/
PMI_STATIC IFX_int_t tfw_node__wr_next(
	struct pmi_tfw_buffer_s *p_tfw_buf,
	struct pmi_tfw_buffer_dgr_node_s **pp_curr_node)
{
	struct pmi_tfw_buffer_dgr_node_s *p_wr_node =
		&p_tfw_buf->p_node_root[p_tfw_buf->curr_node_wr];

	if (*pp_curr_node != p_wr_node)
		{return IFX_ERROR;}

	if ((!p_wr_node->p_eoc_dgr_start) || /* empty */
	    ((p_wr_node->p_eoc_dgr_start) && (p_wr_node->waiting_data))) /* incomplete */
		{return IFX_ERROR;}

	*pp_curr_node = IFX_NULL;
	if (p_tfw_buf->curr_node_wr < (p_tfw_buf->n_nodes - 1))
		{p_tfw_buf->curr_node_wr++;}
	else
		{p_tfw_buf->curr_node_wr = 0;}

	if (p_tfw_buf->n_used_nodes < p_tfw_buf->n_nodes)
		{p_tfw_buf->n_used_nodes++;}

	return IFX_SUCCESS;
}


/* peek new node for read
*/
PMI_STATIC struct pmi_tfw_buffer_dgr_node_s *tfw_node__rd_peek(
	struct pmi_tfw_buffer_s *p_tfw_buf)
{
	struct pmi_tfw_buffer_dgr_node_s *p_curr_node = IFX_NULL;

	if (p_tfw_buf->n_used_nodes == 0)
		{return IFX_NULL;}

	p_curr_node = &p_tfw_buf->p_node_root[p_tfw_buf->curr_node_rd];
	if ((!p_curr_node->p_eoc_dgr_start) || /* empty */
	    ((p_curr_node->p_eoc_dgr_start) && (p_curr_node->waiting_data))) /* incomplete */
		{return IFX_NULL;}

	return p_curr_node;
}


/* read done - release and step to the next
*/
PMI_STATIC IFX_int_t tfw_node__rd_next(
	struct pmi_tfw_buffer_s *p_tfw_buf,
	struct pmi_tfw_buffer_dgr_node_s **pp_curr_node)
{
	struct pmi_tfw_buffer_dgr_node_s *p_rd_node = &p_tfw_buf->p_node_root[p_tfw_buf->curr_node_rd];

	if (*pp_curr_node != p_rd_node)
		{return IFX_ERROR;}

	if ((!p_rd_node->p_eoc_dgr_start) || /* empty */
	    ((p_rd_node->p_eoc_dgr_start) && (p_rd_node->waiting_data))) /* incomplete */
		{return IFX_ERROR;}

	*pp_curr_node = IFX_NULL;
	(void)tfw_node__reset(p_rd_node);

	if (p_tfw_buf->curr_node_rd < (p_tfw_buf->n_nodes - 1))
		{p_tfw_buf->curr_node_rd++;}
	else
		{p_tfw_buf->curr_node_rd = 0;}

	if (p_tfw_buf->n_used_nodes)
		{p_tfw_buf->n_used_nodes--;}

	return IFX_SUCCESS;
}


PMI_STATIC IFX_int_t tfw_node__start_check(
	struct pmi_tfw_buffer_s *p_tfw_buf,
	struct pmi_tfw_buffer_dgr_node_s *p_curr_node,
	IFX_uint_t dgr_data_size)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t msg_total_size;
	struct vrx618_fw_tfw_eoc_dgr_hdr_s fw_eoc_dgr_hdr;
	struct vrx618_fw_tfw_eoc_dgr_hdr_s *p_fw_eoc_dgr_hdr =
		(struct vrx618_fw_tfw_eoc_dgr_hdr_s *)p_curr_node->p_fw_eoc_msg_start;

	/* datagram still not verified - get the current size from the FW EOC dgr start */
	if (dgr_data_size < sizeof(struct vrx618_fw_tfw_eoc_dgr_hdr_s))
		{return IFX_SUCCESS;} /* header still not complete --> wait for next */

	if (sizeof(struct vrx618_fw_tfw_eoc_dgr_hdr_s) >=
		(p_tfw_buf->p_tfw_buf_end - p_curr_node->p_fw_eoc_msg_start))
	{
		/* Wrap around - copy FW EOC DGR header */
		IFX_uint_t tmp_size = (IFX_uint_t)
			(p_tfw_buf->p_tfw_buf_end - p_curr_node->p_fw_eoc_msg_start);
		IFX_uint8_t *p_dest = (IFX_uint8_t *)&fw_eoc_dgr_hdr;

		pmios_memcpy(p_dest, p_curr_node->p_fw_eoc_msg_start, tmp_size);
		p_dest += tmp_size;
		tmp_size = sizeof(struct vrx618_fw_tfw_eoc_dgr_hdr_s) - tmp_size;
		if (tmp_size)
			{pmios_memcpy(p_dest, p_tfw_buf->p_tfw_buf_start, tmp_size);}

		p_fw_eoc_dgr_hdr = &fw_eoc_dgr_hdr;
	}
	else
	{
		p_fw_eoc_dgr_hdr = (struct vrx618_fw_tfw_eoc_dgr_hdr_s *)
			p_curr_node->p_fw_eoc_msg_start;
	}

	if ((retval = tfw_buffer__dgr_hdr_check(&p_fw_eoc_dgr_hdr->eoc_dgr_hdr.dgr_hdr,
			PMI_TFW_FW_HDR_SWAP16(p_fw_eoc_dgr_hdr->fw_msg_hdr.eoc_dgr_len))) != IFX_SUCCESS)
		{return retval;} /* ToDo Cleanup ? */

	/* calculate expected total size FW hdr + EOC Dgr Msg + pad */
	msg_total_size = PMI_TFW_FW_HDR_SWAP16(p_fw_eoc_dgr_hdr->fw_msg_hdr.eoc_dgr_len)
		+ sizeof(struct vrx618_fw_tfw_msg_hdr_s);
	if (msg_total_size & 0x3)
		{msg_total_size = (msg_total_size & ~0x3) + 4;}

	PMI_INT_DBG(PMI, PMI_PRN_LOW,
		("PMI[--]: tfw_node__start_check - curr_node_wr=%d, fw_eoc_msg_total_len=%d" PMI_CRLF
		   "MT=0x%02X, eoc_dgr_len=%d" PMI_CRLF,
		p_tfw_buf->curr_node_wr, p_curr_node->fw_eoc_msg_total_len,
		p_fw_eoc_dgr_hdr->eoc_dgr_hdr.dgr_hdr.message_type,
		PMI_TFW_FW_HDR_SWAP16(p_fw_eoc_dgr_hdr->fw_msg_hdr.eoc_dgr_len)));

	p_curr_node->p_eoc_dgr_start =
		p_curr_node->p_fw_eoc_msg_start + sizeof(struct vrx618_fw_tfw_msg_hdr_s);
	p_curr_node->fw_eoc_msg_total_len = msg_total_size;
	p_curr_node->waiting_data = msg_total_size;

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t tfw_node__complete(
	struct pmi_tfw_context_s *p_tfw_ctx,
	struct pmi_tfw_buffer_s *p_tfw_buf,
	struct pmi_tfw_buffer_dgr_node_s *p_curr_node,
	IFX_uint8_t **pp_curr_data)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t upd_size, curr_data_size;
	IFX_uint8_t *p_curr_data = *pp_curr_data;

	/* available data */
	curr_data_size = tfw_buffer__wr_data_size_get(p_tfw_buf, p_curr_node->p_fw_eoc_msg_start);
	if (curr_data_size < sizeof(struct vrx618_fw_tfw_eoc_dgr_hdr_s))
	{
		*pp_curr_data = IFX_NULL;
		return IFX_SUCCESS;
	}

	if (!p_curr_node->fw_eoc_msg_total_len)
	{
		if ((retval = tfw_node__start_check(
				p_tfw_buf, p_curr_node, curr_data_size)) != IFX_SUCCESS)
		{
				/* ToDo Cleanup ? */
				*pp_curr_data = IFX_NULL;
				return retval;
		}
	}

	if (curr_data_size >= p_curr_node->fw_eoc_msg_total_len)
	{
		upd_size = p_curr_node->fw_eoc_msg_total_len;
		p_curr_node->waiting_data = 0;

		/* EOC datagram complete - release wr node - step to the next */
		PMI_INT_DBG(PMI, PMI_PRN_LOW,
			("PMI[--]: tfw_node__complete - curr_node_wr[%02d] fw_eoc_msg_total_len=%d" PMI_CRLF,
			p_tfw_buf->curr_node_wr, p_curr_node->fw_eoc_msg_total_len));
		(void)tfw_node__wr_next(p_tfw_buf, &p_curr_node);
		/* check for a waiting user */
		if ((p_tfw_buf->tfw_flush_data_size) && (p_tfw_ctx->b_tfw_evt_need_wakeup))
			{pmios_evt_wakeup(&p_tfw_ctx->tfw_evt);}
	}
	else
	{
		upd_size = curr_data_size;
	}

	/* Check: all available data processed */
	if (curr_data_size - upd_size)
	{
		if (upd_size < (IFX_uint_t)(p_tfw_buf->p_tfw_buf_end - p_curr_data))
			{p_curr_data += upd_size;}
		else
			{p_curr_data = p_tfw_buf->p_tfw_buf_start +
				(upd_size - (IFX_uint_t)(p_tfw_buf->p_tfw_buf_end - p_curr_data));}
	}
	else
	{
		p_curr_data = IFX_NULL;
	}

	*pp_curr_data = p_curr_data;
	return IFX_SUCCESS;
}



/* Cleanup
   - remove current data from buffer
     --> dec total, write
     --> dec wr ptr
   - set status nosync
*/
PMI_STATIC IFX_int_t tfw_node__cleanup(
	struct pmi_tfw_buffer_dgr_node_s *p_node,
	struct pmi_tfw_buffer_s *p_tfw_buf,
	IFX_uint8_t *p_curr_wr)
{
	IFX_uint_t curr_data_size = tfw_buffer__wr_data_size_get(p_tfw_buf, p_curr_wr);

	if (p_tfw_buf->tfw_wr_data_size >= curr_data_size)
	{
		p_tfw_buf->tfw_wr_data_size -= curr_data_size;
	}
	else
	{
		curr_data_size = p_tfw_buf->tfw_wr_data_size;
		p_tfw_buf->tfw_wr_data_size = 0;
	}

	if (p_tfw_buf->tfw_total_data_size >= curr_data_size)
		{p_tfw_buf->tfw_total_data_size -= curr_data_size;}
	else
		{p_tfw_buf->tfw_total_data_size = 0;}

	if (p_tfw_buf->p_tfw_buf_start <= (p_tfw_buf->p_tfw_buf_wr - curr_data_size))
	{
		p_tfw_buf->p_tfw_buf_wr -= curr_data_size;
	}
	else
	{
		IFX_uint_t tmp_size = (IFX_uint_t)
			(p_tfw_buf->p_tfw_buf_wr - p_tfw_buf->p_tfw_buf_start);
		p_tfw_buf->p_tfw_buf_wr = p_tfw_buf->p_tfw_buf_end - (curr_data_size - tmp_size);
	}

	(void)tfw_node__reset(p_node);

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t tfw_node__update(
	struct pmi_tfw_context_s *p_tfw_ctx,
	struct pmi_tfw_buffer_s *p_tfw_buf,
	IFX_uint8_t *p_wr_data)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint8_t *p_curr_data = p_wr_data;
	struct pmi_tfw_buffer_dgr_node_s *p_curr_node;

	if (!(p_curr_node = tfw_node__wr_peek(p_tfw_buf)))
		{return PMI_ERR(RET_PMI_TFW_NODE_OVF);}

	if (p_curr_node->p_fw_eoc_msg_start == IFX_NULL)
	{
		/* new node - expect a new datagram
		   # the eoc datagrams are 32 bit aligned
		     --> at least one 32 value will be in the buffer
		     --> no wrap around!
		     --> fw eoc dtg header + eoc msg header = 4 bytes */
		if ((retval = tfw_buffer__fw_eoc_hdr_check(
			(struct vrx618_fw_tfw_eoc_hdr_s *)p_curr_data)) != IFX_SUCCESS)
		{
#			if (PMI_TFW_DEBUG_BUFFER == 1)
			tfw_buffer__show(p_tfw_buf, 0, 0);
#			endif
			/* invalid start point: FW or EOC Header - Cleanup */
			(void)tfw_node__cleanup(p_curr_node, p_tfw_buf, p_curr_data);
			DRV_PMI_TFW_RECV_FLOW_STATUS_SET(p_tfw_buf, e_pmi_tfw_recv_flow_no_sync);
			return retval;
		}
		p_curr_node->p_fw_eoc_msg_start = p_curr_data;
	}
	p_curr_data = p_curr_node->p_fw_eoc_msg_start;

	if ((retval = tfw_node__complete(p_tfw_ctx, p_tfw_buf, p_curr_node, &p_curr_data)) != IFX_SUCCESS)
	{
		/* invalid start point: EOC DGR Header - Cleanup */
		(void)tfw_node__cleanup(p_curr_node, p_tfw_buf, p_curr_node->p_fw_eoc_msg_start);
		DRV_PMI_TFW_RECV_FLOW_STATUS_SET(p_tfw_buf, e_pmi_tfw_recv_flow_no_sync);
		return retval;
	}

	if (p_curr_data != IFX_NULL)
		{retval = tfw_node__update(p_tfw_ctx, p_tfw_buf, p_curr_data);}

	return retval;
}

PMI_STATIC IFX_int_t tfw_user_data_get__node2user(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_tfw_buffer_s *p_tfw_buf,
	struct pmi_tfw_buffer_dgr_node_s *p_rd_node,
	IFX_uint8_t *p_user_buf,
	IFX_uint_t *p_user_buf_size)
{
	IFX_uint_t cpy_size = 0;
	IFX_uint8_t *p_buf_eoc_dgr;
	struct vrx618_fw_tfw_eoc_dgr_hdr_s *p_fw_eoc_dgr_hdr =
		(struct vrx618_fw_tfw_eoc_dgr_hdr_s *)p_rd_node->p_fw_eoc_msg_start;

	cpy_size = PMI_TFW_FW_HDR_SWAP16(p_fw_eoc_dgr_hdr->fw_msg_hdr.eoc_dgr_len);
	if (cpy_size > *p_user_buf_size)
		{return PMI_ERR(RET_PMI_INTERNAL);}

	p_buf_eoc_dgr = (IFX_uint8_t *)&p_fw_eoc_dgr_hdr->eoc_dgr_hdr;

	if (cpy_size < (IFX_uint_t)(p_tfw_buf->p_tfw_buf_end - p_buf_eoc_dgr))
	{
		pmios_cpy_to_user(p_user_buf, p_buf_eoc_dgr, cpy_size);
	}
	else
	{
		IFX_uint_t tmp_size = (IFX_uint_t)(p_tfw_buf->p_tfw_buf_end - p_buf_eoc_dgr);

		pmios_cpy_to_user(p_user_buf, p_buf_eoc_dgr, tmp_size);
		p_buf_eoc_dgr = p_tfw_buf->p_tfw_buf_start;
		p_user_buf += tmp_size;
		tmp_size = cpy_size - tmp_size;
		pmios_cpy_to_user(p_user_buf, p_buf_eoc_dgr, tmp_size);
	}

	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
	p_tfw_buf->tfw_flush_data_size -= p_rd_node->fw_eoc_msg_total_len;
	p_tfw_buf->tfw_total_data_size -= p_rd_node->fw_eoc_msg_total_len;

	if (p_rd_node->fw_eoc_msg_total_len <
		(IFX_uint_t)(p_tfw_buf->p_tfw_buf_end - p_buf_eoc_dgr))
	{
		p_tfw_buf->p_tfw_buf_rd += p_rd_node->fw_eoc_msg_total_len;
	}
	else
	{
		IFX_uint_t tmp_size = p_rd_node->fw_eoc_msg_total_len -
			(IFX_uint_t)(p_tfw_buf->p_tfw_buf_end - p_rd_node->p_fw_eoc_msg_start);
		p_tfw_buf->p_tfw_buf_rd = p_tfw_buf->p_tfw_buf_start + tmp_size;
	}
	/* release node */
	(void)tfw_node__rd_next(p_tfw_buf, &p_rd_node);
	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);

	*p_user_buf_size = cpy_size;

	return IFX_SUCCESS;
}
#endif /* #if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1) */

PMI_STATIC IFX_int_t tfw_user_data_get__buf2user(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_tfw_context_s *p_tfw_ctx,
	IFX_uint_t cpy_size,
	IFX_uint8_t *p_tfw_buf_rd,
	IFX_uint8_t *p_user_buf)
{
	struct pmi_tfw_buffer_s *p_tfw_buf = &p_tfw_ctx->tfw_buf;

	if (cpy_size < (IFX_uint_t)(p_tfw_buf->p_tfw_buf_end - p_tfw_buf_rd))
	{
		pmios_cpy_to_user(p_user_buf, p_tfw_buf_rd, cpy_size);

		DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
		p_tfw_buf->tfw_flush_data_size -= cpy_size;
		p_tfw_buf->tfw_total_data_size -= cpy_size;
		p_tfw_buf->p_tfw_buf_rd += cpy_size;
		DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);
	}
	else
	{
		IFX_uint_t tmp_size = (IFX_uint_t)(p_tfw_buf->p_tfw_buf_end - p_tfw_buf_rd);

		pmios_cpy_to_user(p_user_buf, p_tfw_buf_rd, tmp_size);
		p_tfw_buf_rd = p_tfw_buf->p_tfw_buf_start;
		p_user_buf += tmp_size;
		tmp_size = cpy_size - tmp_size;
		pmios_cpy_to_user(p_user_buf, p_tfw_buf_rd, tmp_size);

		DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
		p_tfw_buf->tfw_flush_data_size -= cpy_size;
		p_tfw_buf->tfw_total_data_size -= cpy_size;
		p_tfw_buf->p_tfw_buf_rd = p_tfw_buf->p_tfw_buf_start + tmp_size;
		DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);
	}

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t tfw_buf_flush_size(
	struct pmi_tfw_buffer_s *p_tfw_buf,
	IFX_uint_t flush_size)
{
	/* data already flushed */
	if (p_tfw_buf->tfw_flush_data_size >= flush_size)
		{return IFX_SUCCESS;}

	/* current written data --> flush to user */
	if (flush_size > p_tfw_buf->tfw_wr_data_size)
		{return IFX_ERROR;}
	p_tfw_buf->tfw_wr_data_size -= flush_size;
	p_tfw_buf->tfw_flush_data_size += flush_size;

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t tfw_buf_flush_status(
	struct pmi_tfw_buffer_s *p_tfw_buf,
	IFX_uint16_t flush_cntrl)
{
	if (PMI_MSG_TFW_IS_FLUSH(flush_cntrl))
	{
		/* current written data --> flush to user */
		p_tfw_buf->tfw_flush_data_size += p_tfw_buf->tfw_wr_data_size;
		p_tfw_buf->tfw_wr_data_size = 0;
	}

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t tfw_buf_flush_user(
	struct pmi_tfw_context_s *p_tfw_ctx,
	struct pmi_dev_msg_s *p_msg)
{
#	if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)
	/* check flow status
	   - no sync: re-sync with the flush indication */
	if (DRV_PMI_TFW_FILTER_IS_EOC(p_tfw_ctx) &&
	    DRV_PMI_TFW_RECV_FLOW_IS_NOSYNC(&p_tfw_ctx->tfw_buf))
	{
		if (PMI_MSG_TFW_IS_FLUSH(p_msg->hdr.offset))
		{
			DRV_PMI_TFW_RECV_FLOW_STATUS_SET(&p_tfw_ctx->tfw_buf,
				e_pmi_tfw_recv_flow_in_sync);
		}
		else
		{
			/* skip flush - no sync */
			return IFX_SUCCESS;
		}
	}
#	endif

	(void)tfw_buf_flush_status(&p_tfw_ctx->tfw_buf, p_msg->hdr.offset);

	/* check for a waiting user */
	if ((p_tfw_ctx->tfw_buf.tfw_flush_data_size) &&
	    (p_tfw_ctx->b_tfw_evt_need_wakeup))
		{pmios_evt_wakeup(&p_tfw_ctx->tfw_evt);}

	return IFX_SUCCESS;
}

/*
   - take a status snapshot
   - copy the data
   - update the status
*/
PMI_STATIC IFX_int_t tfw_user_data_get__flush_data(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_tfw_context_s *p_tfw_ctx,
	IFX_uint_t get_cntrl,
	IFX_uint_t user_buf_size,
	IFX_uint8_t *p_user_data_buf,
	IFX_uint_t *p_cpy_size)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t flush_size = 0, cpy_size = 0;
	IFX_uint8_t *p_tfw_buf_rd = IFX_NULL, *p_user_buf = p_user_data_buf;

	/* take a read status snapshot */
	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
	if (get_cntrl & DSL_PMI_IOCTL_TFW_DATA_IN_AVAIL)
	{
		/* read of all available data -> flush all to the read status */
		(void)tfw_buf_flush_status(&p_tfw_ctx->tfw_buf, PMI_OFFSET_TFW_CNTRL_MASK);
	}
	flush_size = p_tfw_ctx->tfw_buf.tfw_flush_data_size;
	p_tfw_buf_rd = p_tfw_ctx->tfw_buf.p_tfw_buf_rd;
	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);

	if (flush_size)
	{
		cpy_size = (flush_size < user_buf_size) ? flush_size : user_buf_size;
		retval = tfw_user_data_get__buf2user(p_device, p_tfw_ctx,
				cpy_size, p_tfw_buf_rd, p_user_buf);
	}
	if (retval == IFX_SUCCESS)
		{*p_cpy_size = cpy_size;}

	return retval;
}

PMI_STATIC IFX_int_t tfw_user_data_get__fw_eoc(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_tfw_context_s *p_tfw_ctx,
	struct dsl_pmi_ioctl_tfw_user_data_get_s *p_tfw_user_data_get)
{
	IFX_int_t retval = IFX_SUCCESS, wait_cnt, b_done = 0;
	IFX_uint_t cpy_size = 0, remain_size, get_size = 0;
	IFX_uint8_t *p_user_data_buf = IFX_NULL;

	/* check against max datagram size + admin overhead */
	if ((p_tfw_user_data_get->buf_size < p_tfw_ctx->tfw_buf.tfw_sec_buf_size) ||
	    (p_tfw_user_data_get->p_data_buf == IFX_NULL))
	{
		p_tfw_user_data_get->buf_size = 0;
		PMI_USR_ERR(PMI,
			("PMI[%02d]: tfw_user_data_get__fw_eoc - invalid args (buf_size=%d, p_data_buf=%s)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_tfw_user_data_get->buf_size,
			(p_tfw_user_data_get->p_data_buf == IFX_NULL) ? "NULL" : "SET"));
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}
	if (DRV_PMI_TFW_FILTER_IS_EOC(p_tfw_ctx) &&
	    (p_tfw_user_data_get->get_cntrl & DSL_PMI_IOCTL_TFW_DATA_IN_AVAIL))
	{
		p_tfw_user_data_get->buf_size = 0;
		PMI_USR_ERR(PMI,
			("PMI[%02d]: tfw_user_data_get__fw_eoc - "
			 "filter=<eoc_msg> && get_cntrl=<avail> not allowed)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	p_user_data_buf = p_tfw_user_data_get->p_data_buf;
	remain_size = p_tfw_user_data_get->buf_size;
	wait_cnt = (IFX_int_t)(p_tfw_user_data_get->timeout_ms / DRV_PMI_TFW_WAIT_CYCLE_TIME_MS);
	if ((wait_cnt == 0) && (p_tfw_user_data_get->timeout_ms != 0))
		{wait_cnt = 1;}


	/* TFW exists - return data
	   - check if data are available
	   - wait for new data (wake-up ?)
	   - transfere data --> lock/disable msg interrupt */
	while (b_done != 1)
	{
		if ((retval = tfw_user_data_get__flush_data(p_device, p_tfw_ctx,
				p_tfw_user_data_get->get_cntrl, remain_size,
				p_user_data_buf, &cpy_size)) != IFX_SUCCESS)
		{
			break;
		}
		get_size += cpy_size;
		remain_size -= cpy_size;
		p_user_data_buf += cpy_size;

		if (remain_size < p_tfw_ctx->tfw_buf.tfw_sec_buf_size)
		{
			b_done = 1;
			break;
		}

		if (wait_cnt)
		{
			wait_cnt--;
			p_tfw_ctx->b_tfw_evt_need_wakeup = IFX_TRUE;
			(void)pmios_evt_wait_timeout(
				&p_tfw_ctx->tfw_evt, DRV_PMI_TFW_WAIT_CYCLE_TIME_MS /* ms */,
				(IFX_int32_t *)IFX_NULL);
			p_tfw_ctx->b_tfw_evt_need_wakeup = IFX_FALSE;
		}
		else
		{
			/* timeout reached --> exit */
			b_done = 1;
			break;
		}
	}

#	if (DSL_PMI_SUPPORT_STATISTICS == 1)
	if (get_size)
	{
		PMI_STAT_TFW_EVT_B2U_INC(p_device);
		PMI_STAT_TFW_EVT_B2U_SIZE_INC(p_device, get_size);
	}
#	endif

	p_tfw_user_data_get->buf_size = get_size;

	return retval;
}

#if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)
PMI_STATIC IFX_int_t tfw_user_data_get__eoc_single(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_tfw_context_s *p_tfw_ctx,
	struct dsl_pmi_ioctl_tfw_user_data_get_s *p_tfw_user_data_get)
{
	IFX_int_t retval = IFX_SUCCESS, wait_cnt, b_done = 0;
	IFX_uint_t user_buf_size = 0;
	IFX_uint8_t *p_user_data_buf = IFX_NULL;
	struct pmi_tfw_buffer_s *p_tfw_buf = &p_tfw_ctx->tfw_buf;
	struct pmi_tfw_buffer_dgr_node_s *p_rd_node = IFX_NULL;

	/* check against max datagram size + admin overhead */
	if (p_tfw_user_data_get->buf_size < DSL_PMI_TFW_MAX_ANNEX_S_DGR_SIZE)
	{
		p_tfw_user_data_get->buf_size = 0;
		PMI_USR_ERR(PMI,
			("PMI[%02d]: tfw_user_data_get__eoc_single - invalid args, buf_size=%d (< %d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_tfw_user_data_get->buf_size,
			DSL_PMI_TFW_MAX_ANNEX_S_DGR_SIZE));
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	p_user_data_buf = p_tfw_user_data_get->p_data_buf;
	wait_cnt = p_tfw_user_data_get->timeout_ms / DRV_PMI_TFW_WAIT_CYCLE_TIME_MS;
	if ((wait_cnt == 0) && (p_tfw_user_data_get->timeout_ms != 0))
		{wait_cnt = 1;}

	/*
	   - get current read node
	     --> check for data
	     --> wait for new data (wake-up ?)
	   - copy data, update counter
	   - release read node
	*/
	while (b_done != 1)
	{
		DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
		if ((p_rd_node = tfw_node__rd_peek(p_tfw_buf)) != IFX_NULL)
		{
			retval = tfw_buf_flush_size(
				p_tfw_buf, p_rd_node->fw_eoc_msg_total_len);
		}
		DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);

		if ((p_rd_node != IFX_NULL) && (retval == IFX_SUCCESS))
		{
			user_buf_size = p_tfw_user_data_get->buf_size;
			retval = tfw_user_data_get__node2user(
				p_device, p_tfw_buf, p_rd_node,
				p_user_data_buf, &user_buf_size);
#if 0
			b_done = 1;
#endif
			break;
		}
		if (wait_cnt)
		{
			wait_cnt--;
			p_tfw_ctx->b_tfw_evt_need_wakeup = IFX_TRUE;
			(void)pmios_evt_wait_timeout(
				&p_tfw_ctx->tfw_evt, DRV_PMI_TFW_WAIT_CYCLE_TIME_MS /* ms */,
				(IFX_int32_t *)IFX_NULL);
			p_tfw_ctx->b_tfw_evt_need_wakeup = IFX_FALSE;
		}
		else
		{
			/* timeout reached --> exit */
			b_done = 1;
			break;
		}
	}	/* while (b_done != 1) */

#	if (DSL_PMI_SUPPORT_STATISTICS == 1)
	if (user_buf_size)
	{
		PMI_STAT_TFW_EVT_B2U_INC(p_device);
		PMI_STAT_TFW_EVT_B2U_SIZE_INC(p_device, user_buf_size);
	}
#	endif
	p_tfw_user_data_get->buf_size = user_buf_size;

	return retval;
}
#endif /* #if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1) */


PMI_STATIC IFX_int_t tfw_evt_process__data2buf(
	struct pmi_tfw_context_s *p_tfw_ctx,
	IFX_uint8_t *p_src,
	IFX_uint_t cpy_size)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct pmi_tfw_buffer_s *p_tfw_buf = &p_tfw_ctx->tfw_buf;
#	if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)
	IFX_uint8_t *p_curr_wr = IFX_NULL;
#	endif

	if (cpy_size > (p_tfw_buf->tfw_buffer_size - p_tfw_buf->tfw_total_data_size))
		{return PMI_ERR(RET_PMI_TFW_BUF_OVF);}

#	if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)
	if (DRV_PMI_TFW_FILTER_IS_EOC(p_tfw_ctx))
	{
		/* flow status: no sync - error occured, wait for flush indication */
		if (DRV_PMI_TFW_RECV_FLOW_IS_NOSYNC(p_tfw_buf))
			{return PMI_ERR(RET_PMI_TFW_DATA_NOSYNC);}

		/* flow status: in sync - keep current write pointer (dgr start) */
		p_curr_wr = p_tfw_buf->p_tfw_buf_wr;
	}
#	endif

	if (cpy_size < (IFX_uint_t)(p_tfw_buf->p_tfw_buf_end - p_tfw_buf->p_tfw_buf_wr))
	{
		pmios_memcpy(p_tfw_buf->p_tfw_buf_wr, p_src, cpy_size);
		p_tfw_buf->p_tfw_buf_wr += cpy_size;
	}
	else
	{
		IFX_uint_t tmp_size = (IFX_uint_t)
			(p_tfw_buf->p_tfw_buf_end - p_tfw_buf->p_tfw_buf_wr);
		pmios_memcpy(p_tfw_buf->p_tfw_buf_wr, p_src, tmp_size);
		p_src += tmp_size;
		p_tfw_buf->p_tfw_buf_wr = p_tfw_buf->p_tfw_buf_start;

		tmp_size = cpy_size - tmp_size;
		if (tmp_size) /* wrap around only - no further data */
		{
			pmios_memcpy(p_tfw_buf->p_tfw_buf_wr, p_src, tmp_size);
			p_tfw_buf->p_tfw_buf_wr += tmp_size;
		}
	}
	p_tfw_buf->tfw_total_data_size += cpy_size;
	p_tfw_buf->tfw_wr_data_size += cpy_size;

#	if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)
	if (DRV_PMI_TFW_FILTER_IS_EOC(p_tfw_ctx))
	{
		/* update datagram nodes */
		retval = tfw_node__update(
			p_tfw_ctx, p_tfw_buf, p_curr_wr);
	}
#	endif

	return retval;
}

#endif /* #if (DSL_PMI_SUPPORT_TFW == 1) */


/* TFW: release the TFW configuration
*/
IFX_int_t drv_pmi_tfw_dev_config_release(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_tfw_dev_cfg_release_s *p_dev_cfg_release)
{
#if (DSL_PMI_SUPPORT_TFW == 1)
	if (p_device == IFX_NULL || p_dev_cfg_release == IFX_NULL)
	{
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	DRV_PMI_LOCK_TFW_DEVICE_GET(p_device);
	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
	(void)tfw_dev_statistic_reset(p_device);
	(void)tfw_dev_release(p_device);
	DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);
	DRV_PMI_LOCK_TFW_DEVICE_RELEASE(p_device);

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif /* #if (DSL_PMI_SUPPORT_TFW == 1) */
}


/* TFW: set the given TFW configuration
*/
IFX_int_t drv_pmi_tfw_dev_config_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_tfw_dev_config_s *p_tfw_dev_config)
{
#if (DSL_PMI_SUPPORT_TFW == 1)
	IFX_int_t retval = IFX_SUCCESS;
	struct pmi_tfw_context_s *p_tfw_ctx = IFX_NULL;

	if (p_device == IFX_NULL || p_tfw_dev_config == IFX_NULL)
	{
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	if (!DRV_PMI_TFW_IOCT_FILTER_MODE_ISVALID(p_tfw_dev_config->e_tfw_payl_filter_mode))
		{return PMI_ERR(RET_PMI_INVAL_ARGS);}

	DRV_PMI_LOCK_TFW_DEVICE_GET(p_device);
	if ((retval = tfw_dev_create(
		p_device, p_tfw_dev_config, &p_tfw_ctx)) != IFX_SUCCESS)
	{
		DRV_PMI_LOCK_TFW_DEVICE_RELEASE(p_device);
		return retval;
	}
	if (p_tfw_dev_config->e_drv_data_trans == e_tfw_drv_data_trans_enable)
	{
		if ((retval = tfw_drv_data_trans_set(p_device,
			p_tfw_ctx, p_tfw_dev_config->e_drv_data_trans)) != IFX_SUCCESS)
		{
			DRV_PMI_LOCK_TFW_DEVICE_RELEASE(p_device);
			return retval;
		}
	}
	p_tfw_ctx->e_drv_data_trans = p_tfw_dev_config->e_drv_data_trans;
	p_device->p_tfw_ctx = p_tfw_ctx;

	/* return params */
	p_tfw_dev_config->tfw_sec_buf_size = p_tfw_ctx->tfw_buf.tfw_sec_buf_size;
	p_tfw_dev_config->tfw_buffer_size = p_tfw_ctx->tfw_buf.tfw_buffer_size;
	DRV_PMI_LOCK_TFW_DEVICE_RELEASE(p_device);

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif /* #if (DSL_PMI_SUPPORT_TFW == 1) */
}


/* TFW: return the current TFW configuration
*/
IFX_int_t drv_pmi_tfw_dev_config_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_tfw_dev_config_s *p_tfw_dev_config)
{
#if (DSL_PMI_SUPPORT_TFW == 1)
	struct pmi_tfw_context_s *p_tfw_ctx = IFX_NULL;

	if (p_device == IFX_NULL || p_tfw_dev_config == IFX_NULL)
	{
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	DRV_PMI_LOCK_TFW_DEVICE_GET(p_device);
	p_tfw_ctx = DRV_PMI_TFW_CTX_P(p_device);
	if (p_tfw_ctx == IFX_NULL)
	{
		DRV_PMI_LOCK_TFW_DEVICE_RELEASE(p_device);
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}
	p_tfw_dev_config->e_tfw_payl_filter_mode = p_tfw_ctx->e_tfw_payl_filter_mode;
	p_tfw_dev_config->e_drv_data_trans = p_tfw_ctx->e_drv_data_trans;
	p_tfw_dev_config->window_size = p_tfw_ctx->user_window_size;
	p_tfw_dev_config->tfw_sec_buf_size = p_tfw_ctx->tfw_buf.tfw_sec_buf_size;
	p_tfw_dev_config->tfw_buffer_size = p_tfw_ctx->tfw_buf.tfw_buffer_size;
	DRV_PMI_LOCK_TFW_DEVICE_RELEASE(p_device);

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif /* #if (DSL_PMI_SUPPORT_TFW == 1) */
}

/* TFW: return the current TFW Status
*/
IFX_int_t drv_pmi_tfw_status_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_tfw_status_s *p_tfw_status)

{
#if (DSL_PMI_SUPPORT_TFW == 1)
	struct pmi_tfw_context_s *p_tfw_ctx = IFX_NULL;

	if (p_device == IFX_NULL || p_tfw_status == IFX_NULL)
	{
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	DRV_PMI_LOCK_TFW_DEVICE_GET(p_device);
	p_tfw_ctx = DRV_PMI_TFW_CTX_P(p_device);
	if (p_tfw_ctx == IFX_NULL)
	{
		DRV_PMI_LOCK_TFW_DEVICE_RELEASE(p_device);
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}
	p_tfw_status->e_drv_data_trans = p_tfw_ctx->e_drv_data_trans;
	p_tfw_status->window_size = p_tfw_ctx->user_window_size;
	p_tfw_status->tfw_sec_buf_size = p_tfw_ctx->tfw_buf.tfw_sec_buf_size;
	p_tfw_status->tfw_buffer_size = p_tfw_ctx->tfw_buf.tfw_buffer_size;
	/* ToDo - runtime data, check protection agains msg processing */
	p_tfw_status->tfw_wr_data_size = p_tfw_ctx->tfw_buf.tfw_wr_data_size;
	p_tfw_status->tfw_flush_data_size = p_tfw_ctx->tfw_buf.tfw_flush_data_size;
	p_tfw_status->tfw_total_data_size = p_tfw_ctx->tfw_buf.tfw_total_data_size;
	DRV_PMI_LOCK_TFW_DEVICE_RELEASE(p_device);

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif /* #if (DSL_PMI_SUPPORT_TFW == 1) */
}

/* TFW: reset the current TFW configuration
*/
IFX_int_t drv_pmi_tfw_reset(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_tfw_reset_s *p_tfw_reset)
{
#if (DSL_PMI_SUPPORT_TFW == 1)
	IFX_int_t retval = IFX_SUCCESS;
	struct pmi_tfw_context_s *p_tfw_ctx = IFX_NULL;

	if (p_device == IFX_NULL || p_tfw_reset == IFX_NULL)
	{
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	DRV_PMI_LOCK_TFW_DEVICE_GET(p_device);
	p_tfw_ctx = DRV_PMI_TFW_CTX_P(p_device);
	if (p_tfw_ctx == IFX_NULL)
	{
		DRV_PMI_LOCK_TFW_DEVICE_RELEASE(p_device);
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}
	retval = tfw_reset(p_device, p_tfw_ctx, p_tfw_reset->rst_ctrl);
	DRV_PMI_LOCK_TFW_DEVICE_RELEASE(p_device);

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif /* #if (DSL_PMI_SUPPORT_TFW == 1) */
}

/* TFW: activate/deactive drv config for the TFW data transfer
*/
IFX_int_t drv_pmi_tfw_drv_data_trans_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_tfw_drv_data_trans_s *p_tfw_drv_data_trans)
{
#if (DSL_PMI_SUPPORT_TFW == 1)
	IFX_int_t retval = IFX_SUCCESS;
	struct pmi_tfw_context_s *p_tfw_ctx = IFX_NULL;

	if (p_device == IFX_NULL || p_tfw_drv_data_trans == IFX_NULL)
	{
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	DRV_PMI_LOCK_TFW_DEVICE_GET(p_device);
	p_tfw_ctx = DRV_PMI_TFW_CTX_P(p_device);
	if (p_tfw_ctx == IFX_NULL)
	{
		DRV_PMI_LOCK_TFW_DEVICE_RELEASE(p_device);
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}
	retval = tfw_drv_data_trans_set(p_device, p_tfw_ctx, p_tfw_drv_data_trans->e_drv_data_trans);
	DRV_PMI_LOCK_TFW_DEVICE_RELEASE(p_device);

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif /* #if (DSL_PMI_SUPPORT_TFW == 1) */
}

/* TFW: return the current TFW statistics
*/
IFX_int_t drv_pmi_tfw_statistic_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_tfw_statistic_s *p_tfw_statistic)
{
#if (DSL_PMI_SUPPORT_TFW == 1) && (DSL_PMI_SUPPORT_STATISTICS == 1)
	struct pmi_tfw_context_s *p_tfw_ctx = IFX_NULL;

	if (p_device == IFX_NULL || p_tfw_statistic == IFX_NULL)
	{
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	DRV_PMI_LOCK_TFW_DEVICE_GET(p_device);
	p_tfw_ctx = DRV_PMI_TFW_CTX_P(p_device);
	if (p_tfw_ctx == IFX_NULL)
	{
		DRV_PMI_LOCK_TFW_DEVICE_RELEASE(p_device);
		pmios_memset(&p_tfw_statistic->tfw_stat, 0x0, sizeof(struct dsl_pmi_tfw_statistic_s));
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}
	p_tfw_statistic->dev_num = (unsigned int)DRV_PMI_DEVICE_NUM_GET(p_device);
	pmios_memcpy(&p_tfw_statistic->tfw_stat, &p_device->tfw_statistic,
	      sizeof(struct dsl_pmi_tfw_statistic_s));
	DRV_PMI_LOCK_TFW_DEVICE_RELEASE(p_device);

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif /* #if (DSL_PMI_SUPPORT_TFW == 1) */
}

/* TFW: return the available TFW data
*/
IFX_int_t drv_pmi_tfw_user_data_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_tfw_user_data_get_s *p_tfw_user_data_get)
{
#if (DSL_PMI_SUPPORT_TFW == 1)
	IFX_int_t retval = IFX_SUCCESS;
	struct pmi_tfw_context_s *p_tfw_ctx = IFX_NULL;

	if (p_device == IFX_NULL || p_tfw_user_data_get == IFX_NULL)
	{
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	if ((p_tfw_user_data_get->p_data_buf == IFX_NULL) ||
	    (p_tfw_user_data_get->buf_size == 0))
		{return PMI_ERR(RET_PMI_INVAL_ARGS);}

	DRV_PMI_LOCK_TFW_DEVICE_GET(p_device);
	p_tfw_ctx = DRV_PMI_TFW_CTX_P(p_device);
	if (p_tfw_ctx == IFX_NULL)
	{
		DRV_PMI_LOCK_TFW_DEVICE_RELEASE(p_device);
		p_tfw_user_data_get->buf_size = 0;
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}

	switch (p_tfw_user_data_get->get_cntrl & DSL_PMI_IOCTL_TFW_DATA_IN_MASK)
	{
	case DSL_PMI_IOCTL_TFW_DATA_IN_DATAGRAM:
	case DSL_PMI_IOCTL_TFW_DATA_IN_AVAIL:
		retval = tfw_user_data_get__fw_eoc(
			p_device, p_tfw_ctx, p_tfw_user_data_get);
		break;
	case DSL_PMI_IOCTL_TFW_DATA_IN_DATAGRAM_SINGLE:
#		if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)
		retval = tfw_user_data_get__eoc_single(
			p_device, p_tfw_ctx, p_tfw_user_data_get);
#		else
		retval = PMI_ERR(RET_PMI_NOT_BUILT_IN);
#		endif
		break;
	default:
		DRV_PMI_LOCK_TFW_DEVICE_RELEASE(p_device);
		p_tfw_user_data_get->buf_size = 0;
		return PMI_ERR(RET_PMI_INVAL_ARGS);;
	}
	DRV_PMI_LOCK_TFW_DEVICE_RELEASE(p_device);

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif /* #if (DSL_PMI_SUPPORT_TFW == 1) */
}

/* TFW - device event processing
   Called from the message read function by the
   - polling thread (--> protect context outside?) or
   - ISR
*/
IFX_int_t drv_pmi_tfw_evt_process(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_msg)
{
#if (DSL_PMI_SUPPORT_TFW == 1)
	/*
	   - check TFW active
	   - check status flag (msg header)
	     - start bit --> reset win buffer ?
	     - flush bit --> wakeup waiting TFW data get user after transfere
	   - copy payload to buffer
	     - tbd: linear or ring buffer ?
	*/

	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t cpy_size = 0;
	IFX_uint8_t *p_src = IFX_NULL;
	struct pmi_tfw_context_s *p_tfw_ctx = DRV_PMI_TFW_CTX_P(p_device);
	struct pmi_tfw_buffer_s *p_tfw_buf;

	if (p_device == IFX_NULL || p_msg == IFX_NULL)
	{
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	PMI_STAT_TFW_D2H_MSG_TOTAL_INC(p_device);
	PMI_STAT_TFW_D2H_MSG_TOTAL_SIZE_INC(p_device, p_msg->hdr.length);
	if (p_tfw_ctx == IFX_NULL)
		{return PMI_ERR(RET_PMI_CFG_NOINIT);}

	switch (p_tfw_ctx->e_tfw_payl_filter_mode)
	{
	case e_tfw_payl_filter_mode_fw_eoc_msg:
	case e_tfw_payl_filter_mode_eoc_msg:
		cpy_size = p_msg->hdr.length;
		p_src = (IFX_uint8_t *)p_msg->payload;
		break;
	case e_tfw_payl_filter_mode_fw_msg:
		/* for debugging only */
		cpy_size = (IFX_uint_t)(p_msg->hdr.length + sizeof(struct pmi_dev_msg_hdr_s));
		p_src = (IFX_uint8_t *)p_msg;
		break;
	case e_tfw_payl_filter_mode_none:
		PMI_STAT_TFW_D2H_MSG_TOTAL_DISC_INC(p_device);
		PMI_STAT_TFW_D2H_MSG_TOTAL_DISC_SIZE_INC(p_device, p_msg->hdr.length);
		retval = PMI_ERR(RET_PMI_CFG_STATE);
		break;
	default:
		PMI_STAT_TFW_D2H_MSG_TOTAL_DISC_INC(p_device);
		PMI_STAT_TFW_D2H_MSG_TOTAL_DISC_SIZE_INC(p_device, p_msg->hdr.length);
		retval = PMI_ERR(RET_PMI_CFG_INVALID);
		break;
	}
	if (retval != IFX_SUCCESS)
		{return retval;}

	p_tfw_buf = &p_tfw_ctx->tfw_buf;
	if (cpy_size)
	{
		if ((retval = tfw_evt_process__data2buf(
				p_tfw_ctx, p_src, cpy_size)) != IFX_SUCCESS)
		{
			PMI_STAT_TFW_EVT_PROC_DISC_INC(p_device);
			PMI_STAT_TFW_EVT_PROC_DISC_SIZE_INC(p_device, cpy_size);
			PMI_INT_ERR(PMI,
				("PMI[%02d]: tfw_evt_process - data2buf failed (ret=%d)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), retval));
		}
		else
		{
			PMI_STAT_TFW_EVT_PROC_INC(p_device);
			PMI_STAT_TFW_EVT_PROC_SIZE_INC(p_device, cpy_size);
		}
	}

#	if (DSL_PMI_SUPPORT_STATISTICS == 1)
	if (PMI_MSG_TFW_IS_FLUSH(p_msg->hdr.offset))
		{PMI_STAT_TFW_EVT_PROC_FLUSH_INC(p_device);}
	if (PMI_MSG_TFW_IS_STOP(p_msg->hdr.offset))
		{PMI_STAT_TFW_EVT_PROC_STOP_INC(p_device);}
	if (PMI_MSG_TFW_IS_START(p_msg->hdr.offset))
		{PMI_STAT_TFW_EVT_PROC_START_INC(p_device);}
#	endif

	(void)tfw_buf_flush_user(p_tfw_ctx, p_msg);

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif /* #if (DSL_PMI_SUPPORT_TFW == 1) */
}

