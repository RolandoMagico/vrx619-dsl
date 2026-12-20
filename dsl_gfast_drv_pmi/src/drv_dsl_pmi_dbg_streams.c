/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/


/** \file
   Phy Management Interface (PMI) Driver - FW Debug Stream function.
*/

#include "ifx_types.h"

#include "drv_dsl_pmi_config.h"
#include "drv_dsl_pmi_osmap.h"

#include "drv_dsl_pmi_debug.h"
#include "drv_dsl_pmi_error.h"
#include "drv_dsl_pmi_interface.h"

#include "drv_dsl_pmi_api.h"
#include "drv_dsl_pmi_dev_access.h"
#include "drv_dsl_pmi_dbg_streams.h"
#include "drv_dsl_pmi_dbg_streams_api.h"
#include "drv_dsl_pmi_fw_include.h"

#ifdef __GNUC__
#	define DSL_PMI_FCT_IS_NOT_USED __attribute__ ((unused))
#else
#	define DSL_PMI_FCT_IS_NOT_USED
#endif

#ifdef PMI_STATIC
#undef PMI_STATIC
#endif

#ifdef PMI_DEBUG
#define PMI_STATIC
#else
#define PMI_STATIC	static
#endif

/* PMI Debug Streams - max buffer size */
#define DRV_PMI_DBST_MAX_BUFFER_SIZE	0x80000

/* PMI Debug Streams - frame counter reset value */
#define DRV_PMI_DBST_TAN_RESET		0xFFFFFFFF


/** enable the debug streams after create */
#define DRV_PMI_DBST_CONTROL_ENABLE_ON_CREATE		0x2

#define DRV_PMI_DBST_OP_CONTROL_ON	0x1
#define DRV_PMI_DBST_IS_ON(P_DBST_CTX) \
	(((P_DBST_CTX)->op_control & DRV_PMI_DBST_OP_CONTROL_ON) ? IFX_TRUE : IFX_FALSE)

#define DRV_PMI_DBST_ENABLE(P_DBST_CTX) \
	((P_DBST_CTX)->op_control |= DRV_PMI_DBST_OP_CONTROL_ON)
#define DRV_PMI_DBST_DISABLE(P_DBST_CTX) \
	((P_DBST_CTX)->op_control &= ~DRV_PMI_DBST_OP_CONTROL_ON)


#define DRV_PMI_ALIGNED_SIZE(SIZE_REQ, SIZE_UNIT) \
	((((SIZE_REQ) / (SIZE_UNIT)) + ((((SIZE_REQ) % (SIZE_UNIT)) > 0) ? 1 : 0)) * (SIZE_UNIT))

#define DRV_PMI_ALIGNED_SIZE_UL(SIZE_REQ) \
		DRV_PMI_ALIGNED_SIZE((SIZE_REQ), sizeof(IFX_ulong_t))


#define DRV_PMI_DBST_CTX_P(P_DEVICE) (P_DEVICE)->p_dbst_ctx

#define DRV_PMI_LOCK_GLB_DBST_CFG_GET \
		(void)pmios_lockget(&g_pmi_dbst_control_lock)
#define DRV_PMI_LOCK_GLB_DBST_CFG_RELEASE \
		(void)pmios_lockrelease(&g_pmi_dbst_control_lock)



/* collect global config data */
struct drv_pmi_dbst_global_cfg_s
{
	/* Linux: try to alloc memory as a continous buffer */
	IFX_uint_t b_block_alloc;
	/* max buffer size */
	IFX_uint_t max_buf_size;
};
#define PMI_DBST_GLB_B_BLOCK_ALLOC	g_dbst_config.b_block_alloc
#define PMI_DBST_GLB_MAX_BUF_SIZE	g_dbst_config.max_buf_size


#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
/* global access lock for configuration changes (add/remove) */
static pmios_lock_t g_pmi_dbst_control_lock;

/* keeps the global enable/disable status */
static IFX_uint8_t g_dbst_on[DSL_PMI_MAX_SUPPORTED_DEVICES];

/* keep debug streams global config */
struct drv_pmi_dbst_global_cfg_s g_dbst_config =
{
	0,	/* block alloc */
	DRV_PMI_DBST_MAX_BUFFER_SIZE
};

#endif	/* #if (DSL_PMI_SUPPORT_DBG_STREAMS == 1) */

/* ====================================
*/

#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)

PMI_STATIC IFX_int_t dbst_dev_add(
	IFX_uint8_t dev_num)
{
	g_dbst_on[dev_num] = 1;

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t dbst_dev_remove(
	IFX_uint8_t dev_num)
{
	g_dbst_on[dev_num] = 0;

	return IFX_SUCCESS;
}


PMI_STATIC IFX_int_t dbst_dev_isset(
	IFX_uint8_t dev_num) DSL_PMI_FCT_IS_NOT_USED;

PMI_STATIC IFX_int_t dbst_dev_isset(
	IFX_uint8_t dev_num)
{
	return (g_dbst_on[dev_num] == 0) ? 0 : 1;
}

PMI_STATIC IFX_int_t dbst_dev_stat_reset(
	struct dsl_pmi_dev_context_s *p_device)
{
	pmios_memset(&p_device->dbst_dev_statistic, 0x0, sizeof(struct dsl_pmi_dbst_dev_statistic_s));

	return IFX_SUCCESS;
}

/*
   - check if already exists
   - calc and check memory size
   - alloc memory and setup structs
   - init ctx: setup FIFO, setup config
   - add device
*/
PMI_STATIC IFX_int_t dbst_dev_create(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t buf_size,
	struct pmi_dbg_stream_context_s **pp_dbst_ctx)
{
	IFX_uint_t mem_size = 0;
	IFX_uint8_t *p_mem = IFX_NULL, *p_fifo_buf = IFX_NULL;
	struct pmi_dbg_stream_context_s *p_dbst_ctx = IFX_NULL;

	if (DRV_PMI_DBST_CTX_P(p_device) != IFX_NULL)
	{
		PMI_USR_ERR(PMI,
			("PMI[%02d]: dbst_dev_create - device already exists" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_EXISTS);
	}

	if (DRV_PMI_ALIGNED_SIZE_UL(buf_size) > PMI_DBST_GLB_MAX_BUF_SIZE)
	{
		PMI_USR_ERR(PMI,
			("PMI[%02d]: dbst_dev_create - invalid buf_size=%d (max=%d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), buf_size, PMI_DBST_GLB_MAX_BUF_SIZE));
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	mem_size = DRV_PMI_ALIGNED_SIZE_UL(buf_size) +
		DRV_PMI_ALIGNED_SIZE_UL(sizeof(struct pmi_dbg_stream_context_s));
	if ((p_mem = pmios_memalloc(mem_size)) == IFX_NULL)
	{
		PMI_USR_ERR(PMI,
			("PMI[%02d]: dbst_dev_create - mem alloc failed (buf_size=%d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), buf_size));
		return PMI_ERR(RET_PMI_MEM);
	}
	pmios_memset(p_mem, 0x0, mem_size);
	p_dbst_ctx = (struct pmi_dbg_stream_context_s *)p_mem;
	p_fifo_buf = p_mem + DRV_PMI_ALIGNED_SIZE_UL(sizeof(struct pmi_dbg_stream_context_s));

	if (pmios_vfifo_init(
		&p_dbst_ctx->dbst_vfifo,
		(IFX_ulong_t *)p_fifo_buf, /* start */
		(IFX_ulong_t *)(p_fifo_buf + DRV_PMI_ALIGNED_SIZE_UL(buf_size)), /* end */
		DRV_PMI_DBST_MAX_USR_MSG_SIZE) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI,
			("PMI[%02d]: dbst_dev_create - vfifo_init failed (buf_size=%d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), buf_size));
		pmios_memfree(p_mem);
		return PMI_ERR(RET_PMI_OS);
	}
	p_dbst_ctx->fifo_use_size = 0;
	p_dbst_ctx->fifo_buf_size = DRV_PMI_ALIGNED_SIZE_UL(buf_size);
	p_dbst_ctx->dbst_tan = DRV_PMI_DBST_TAN_RESET;
	*pp_dbst_ctx = p_dbst_ctx;

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t dbst_dev_release(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t rel_cntrl)
{
	struct pmi_dbg_stream_context_s *p_dbst_ctx = IFX_NULL;

	p_dbst_ctx = DRV_PMI_DBST_CTX_P(p_device);
	/*
	   ToDo - interrupt protection.
	*/
	DRV_PMI_DBST_CTX_P(p_device) = IFX_NULL;
	if (p_dbst_ctx == IFX_NULL)
		{return IFX_SUCCESS;}

	pmios_vfifo_clear(&p_dbst_ctx->dbst_vfifo);
	pmios_memfree(p_dbst_ctx);
	if ((rel_cntrl & DSL_PMI_DBST_RELEASE_CTRL_KEEP_STAT) == 0)
		{(void)dbst_dev_stat_reset(p_device);}

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t dbst_dev_reset(
	struct dsl_pmi_dev_context_s *p_device,
	IFX_uint_t rst_ctrl)
{
	struct pmi_dbg_stream_context_s *p_dbst_ctx = IFX_NULL;

	p_dbst_ctx = DRV_PMI_DBST_CTX_P(p_device);
	if (p_dbst_ctx == IFX_NULL)
		{return PMI_ERR(RET_PMI_INTERNAL);}

	/*
	   ToDo - interrupt protection.
	*/
	p_dbst_ctx->fifo_use_size = 0;
	pmios_vfifo_clear(&p_dbst_ctx->dbst_vfifo);
	if ((rst_ctrl & DSL_PMI_DBST_RESET_CTRL_KEEP_STAT) == 0)
		{(void)dbst_dev_stat_reset(p_device);}

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t dbst_dev_fw_cfg_write(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dbg_stream_context_s *p_dbst_ctx,
	IFX_uint_t b_start,
	IFX_uint_t wr_ctrl)
{
	IFX_int_t retval = IFX_SUCCESS, i;
	struct dsl_pmi_ioctl_dev_message_s wrmsg;
	struct dsl_pmi_ioctl_dev_message_s ackmsg;

	if (wr_ctrl & DSL_PMI_DBST_START_STOP_CTRL_EN_DIS_FW)
	{
		struct vrx618_dbg_stream_control_s cmd_control;
		unsigned short ack_tmp[2] = {0, 0};

		pmios_memset(&wrmsg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_message_s));
		pmios_memset(&ackmsg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_message_s));

		cmd_control.op_param = (b_start) ? 1 : 0;

		wrmsg.msgid = VRX618_CMD_DBG_DEBUG_STREAM_CONTROL;
		wrmsg.control = 0x00D0;
		wrmsg.offset = 0;
		wrmsg.paylsize_byte = sizeof(struct vrx618_dbg_stream_control_s);
		wrmsg.ppayload = (unsigned short *)&cmd_control;
		ackmsg.paylsize_byte = sizeof(ack_tmp);
		ackmsg.ppayload = ack_tmp;
		if ((retval = drv_pmi_usr_msg_send(
			p_instance, &wrmsg, &ackmsg, IFX_TRUE)) != IFX_SUCCESS)
		{
			PMI_USR_ERR(PMI,
				("PMI[%02d]: dbst_dev_fw_cfg_write - send fw control (ret=%d)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), retval));
			return retval;
		}
	}

	if (wr_ctrl & DSL_PMI_DBST_START_STOP_CTRL_UPD_FW_CFG)
	{
		struct vrx618_dbg_stream_configure_s cmd_configure;
		unsigned short ack_tmp[2] = {0, 0};

		pmios_memset(&wrmsg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_message_s));
		pmios_memset(&ackmsg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_message_s));
		pmios_memset(&cmd_configure, 0x0, sizeof(struct vrx618_dbg_stream_configure_s));
		for (i = 0; i < 5; i++)
		{
			cmd_configure.cfg_mask[i].lsw = (unsigned short)
				(p_dbst_ctx->fw_cfg[i] & 0x0000FFFF);
			cmd_configure.cfg_mask[i].msw = (unsigned short)
				((p_dbst_ctx->fw_cfg[i] >> 16) & 0x0000FFFF);
		}

		wrmsg.msgid = VRX618_CMD_DBG_DEBUG_STREAM_CONFIGURE;
		wrmsg.control = 0x00D0;
		wrmsg.offset = 0;
		wrmsg.paylsize_byte = sizeof(struct vrx618_dbg_stream_configure_s);
		wrmsg.ppayload = (unsigned short *)&cmd_configure;
		ackmsg.paylsize_byte = sizeof(ack_tmp);
		ackmsg.ppayload = ack_tmp;
		if ((retval = drv_pmi_usr_msg_send(
			p_instance, &wrmsg, &ackmsg, IFX_TRUE)) != IFX_SUCCESS)
		{
			PMI_USR_ERR(PMI,
				("PMI[%02d]: dbst_dev_fw_cfg_write - send fw config (ret=%d)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), retval));
			return retval;
		}
	}

	return retval;
}

static IFX_int_t dbst_dev_ovf_ind_send(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dbg_stream_context_s *p_dbst_ctx)
{
	IFX_int_t retval = IFX_ERROR;
	struct dsl_pmi_dbst_user_msg_hdr_s *p_user_msg_hdr;

	p_user_msg_hdr = (struct dsl_pmi_dbst_user_msg_hdr_s *)
		pmios_vfifo_write_element(
			&p_dbst_ctx->dbst_vfifo,
			sizeof(struct dsl_pmi_dbst_user_msg_hdr_s));

	if (p_user_msg_hdr != IFX_NULL)
	{
		p_user_msg_hdr->msg_id = VRX618_CMD_DBG_DEBUG_STREAM_OVL_ERR;
		p_user_msg_hdr->msg_size_byte = 2 * sizeof(unsigned short); /* index + length field */
		p_user_msg_hdr->index = 0;	/* Clarify - set ovl time */
		p_user_msg_hdr->length = 0;

		p_dbst_ctx->fifo_use_size += sizeof(struct dsl_pmi_dbst_user_msg_hdr_s);
		p_dbst_ctx->e_ovf_state = e_dbst_ovf_state_processed;
		PMI_STAT_DBST_FIFO_BUF_OVFL_SEND_INC(p_device);

		retval = IFX_SUCCESS;
	}

	return retval;
}

#endif	/* #if (DSL_PMI_SUPPORT_DBG_STREAMS == 1) */

/* ====================================
*/

/* Debug streams - basic data setup
   - init global lock
   - reset global status flags
*/
IFX_int_t drv_pmi_dbst_basic_init(void)
{
#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	pmios_memset(g_dbst_on, 0x00, sizeof(g_dbst_on));
	pmios_memset(&g_pmi_dbst_control_lock, 0x00, sizeof(pmios_lock_t));
	if (pmios_lockinit(&g_pmi_dbst_control_lock, "PMI_DBST", -1) != IFX_SUCCESS)
		{return PMI_ERR(RET_PMI_OS);}

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_DBG_STREAMS == 1) */
}

/* Debug streams - basic data release
   - release global lock
*/
IFX_int_t drv_pmi_dbst_basic_release(void)
{
#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	pmios_lockdelete(&g_pmi_dbst_control_lock);

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_DBG_STREAMS == 1) */
}


/* Debug streams - device create
   - setup and create the dbg stream struct
   - add the device
*/
IFX_int_t drv_pmi_dbst_dev_create(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_dev_config_s *p_ioctl_arg)
{
#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	IFX_int_t retval = IFX_SUCCESS;
	struct pmi_dbg_stream_context_s *p_dbst_ctx = IFX_NULL;

	DRV_PMI_LOCK_DBST_DEVICE_GET(p_device);
	if ((retval = dbst_dev_create(
			p_device, p_ioctl_arg->fifo_buf_size,
			&p_dbst_ctx)) != IFX_SUCCESS)
	{
		DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);
		return retval;
	}
	p_dbst_ctx->e_dbst_op_mode = p_ioctl_arg->e_dbst_op_mode;
	p_device->p_dbst_ctx = p_dbst_ctx;

	DRV_PMI_LOCK_GLB_DBST_CFG_GET;
	dbst_dev_add(DRV_PMI_DEVICE_NUM_GET(p_device));
	DRV_PMI_LOCK_GLB_DBST_CFG_RELEASE;

	/* enable driver debug streams */
	if (p_ioctl_arg->set_ctrl & DSL_PMI_DBST_START_STOP_CTRL_EN_DIS_DRV)
		{DRV_PMI_DBST_ENABLE(p_dbst_ctx);}

	DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_DBG_STREAMS == 1) */
}

/* Debug streams - device release
*/
IFX_int_t drv_pmi_dbst_dev_release(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_cfg_release_s *p_ioctl_arg)
{
#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	/* ToDo - clarify to block interrupts */
	DRV_PMI_LOCK_DBST_DEVICE_GET(p_device);

	DRV_PMI_LOCK_GLB_DBST_CFG_GET;
	dbst_dev_remove(DRV_PMI_DEVICE_NUM_GET(p_device));
	DRV_PMI_LOCK_GLB_DBST_CFG_RELEASE;

	(void)dbst_dev_release(p_device, p_ioctl_arg->rel_ctrl);

	DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_DBG_STREAMS == 1) */
}

/* Debug streams - device reset
   - reset (clear) FIFO
*/
IFX_int_t drv_pmi_dbst_dev_reset(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_dev_reset_s *p_ioctl_arg)
{
#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	IFX_int_t retval = IFX_SUCCESS;

	/* ToDo - clarify to block interrupts */
	DRV_PMI_LOCK_DBST_DEVICE_GET(p_device);
	retval = dbst_dev_reset(p_device, p_ioctl_arg->rst_ctrl);
	DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_DBG_STREAMS == 1) */
}

/* Debug streams - device start
*/
IFX_int_t drv_pmi_dbst_dev_start(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_start_stop_s *p_ioctl_arg)
{
#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	IFX_int_t retval = IFX_SUCCESS;
	struct pmi_dbg_stream_context_s *p_dbst_ctx = IFX_NULL;

	/* ToDo - clarify to block interrupts */
	DRV_PMI_LOCK_DBST_DEVICE_GET(p_device);

	p_dbst_ctx = DRV_PMI_DBST_CTX_P(p_device);
	if (p_dbst_ctx == IFX_NULL)
	{
		DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);
		return PMI_ERR(RET_PMI_INTERNAL);
	}

	/* enable driver debug streams */
	if (p_ioctl_arg->start_stop_ctrl & DSL_PMI_DBST_START_STOP_CTRL_EN_DIS_DRV)
		{DRV_PMI_DBST_ENABLE(p_dbst_ctx);}

	retval = dbst_dev_fw_cfg_write(
		p_instance, p_device, p_dbst_ctx, 1, p_ioctl_arg->start_stop_ctrl);

	DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_DBG_STREAMS == 1) */
}

/* Debug streams - device stop
*/
IFX_int_t drv_pmi_dbst_dev_stop(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_start_stop_s *p_ioctl_arg)
{
#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	IFX_int_t retval = IFX_SUCCESS;
	struct pmi_dbg_stream_context_s *p_dbst_ctx = IFX_NULL;

	/* ToDo - clarify to block interrupts */
	DRV_PMI_LOCK_DBST_DEVICE_GET(p_device);

	p_dbst_ctx = DRV_PMI_DBST_CTX_P(p_device);
	if (p_dbst_ctx == IFX_NULL)
	{
		DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);
		return PMI_ERR(RET_PMI_INTERNAL);
	}

	/* enable driver debug streams */
	if (p_ioctl_arg->start_stop_ctrl & DSL_PMI_DBST_START_STOP_CTRL_EN_DIS_DRV)
		{DRV_PMI_DBST_DISABLE(p_dbst_ctx);}

	retval = dbst_dev_fw_cfg_write(
		p_instance, p_device, p_dbst_ctx, 0, p_ioctl_arg->start_stop_ctrl);

	DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_DBG_STREAMS == 1) */
}

/* Debug streams - device config set
   - remove from processing
   - disable
   - reconfig FIFO
*/
IFX_int_t drv_pmi_dbst_dev_cfg_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_dev_config_s *p_ioctl_arg)
{
#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	IFX_int_t retval = IFX_SUCCESS;
	struct pmi_dbg_stream_context_s *p_dbst_ctx = IFX_NULL;

	/* ToDo - clarify to block interrupts */
	DRV_PMI_LOCK_DBST_DEVICE_GET(p_device);

	p_dbst_ctx = DRV_PMI_DBST_CTX_P(p_device);
	if (p_dbst_ctx != IFX_NULL)
	{
		if ((p_ioctl_arg->fifo_buf_size == 0) ||
		    (p_dbst_ctx->fifo_buf_size == DRV_PMI_ALIGNED_SIZE_UL(p_ioctl_arg->fifo_buf_size)))
		{
			/* keep current FIFO - change operation mode only */
			p_dbst_ctx->e_dbst_op_mode = p_ioctl_arg->e_dbst_op_mode;
			DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);

			return IFX_SUCCESS;
		}

		if (DRV_PMI_ALIGNED_SIZE_UL(p_ioctl_arg->fifo_buf_size) > PMI_DBST_GLB_MAX_BUF_SIZE)
		{
			PMI_USR_ERR(PMI,
				("PMI[%02d]: dbst_dev_cfg_set - invalid buf_size=%d (max=%d)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), p_ioctl_arg->fifo_buf_size,
				PMI_DBST_GLB_MAX_BUF_SIZE));

			DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);
			return PMI_ERR(RET_PMI_INVAL_ARGS);
		}

		/* stop and remove the debug stream device */
		p_dbst_ctx = IFX_NULL;
		DRV_PMI_LOCK_GLB_DBST_CFG_GET;
		dbst_dev_remove(DRV_PMI_DEVICE_NUM_GET(p_device));
		DRV_PMI_LOCK_GLB_DBST_CFG_RELEASE;

		(void)dbst_dev_release(p_device, DSL_PMI_DBST_RELEASE_CTRL_KEEP_STAT);
	}

	/* setup new config */
	if ((retval = dbst_dev_create(
			p_device, p_ioctl_arg->fifo_buf_size,
			&p_dbst_ctx)) != IFX_SUCCESS)
	{
		DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);
		return retval;
	}
	p_dbst_ctx->e_dbst_op_mode = p_ioctl_arg->e_dbst_op_mode;
	p_device->p_dbst_ctx = p_dbst_ctx;

	DRV_PMI_LOCK_GLB_DBST_CFG_GET;
	dbst_dev_add(DRV_PMI_DEVICE_NUM_GET(p_device));
	DRV_PMI_LOCK_GLB_DBST_CFG_RELEASE;

	/* enable driver debug streams */
	if (p_ioctl_arg->set_ctrl & DSL_PMI_DBST_START_STOP_CTRL_EN_DIS_DRV)
		{DRV_PMI_DBST_ENABLE(p_dbst_ctx);}

	DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);

	return retval;

#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_DBG_STREAMS == 1) */
}

/* Debug streams - device config get
*/
IFX_int_t drv_pmi_dbst_dev_cfg_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_dev_config_s *p_ioctl_arg)
{
#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	struct pmi_dbg_stream_context_s *p_dbst_ctx = IFX_NULL;

	/* ToDo - clarify to block interrupts */
	DRV_PMI_LOCK_DBST_DEVICE_GET(p_device);

	p_dbst_ctx = DRV_PMI_DBST_CTX_P(p_device);
	if (p_dbst_ctx == IFX_NULL)
	{
		DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}
	p_ioctl_arg->e_dbst_op_mode = p_dbst_ctx->e_dbst_op_mode;
	p_ioctl_arg->fifo_buf_size = p_dbst_ctx->fifo_buf_size;
	p_ioctl_arg->fifo_use_size = p_dbst_ctx->fifo_use_size;
	p_ioctl_arg->set_ctrl = (DRV_PMI_DBST_IS_ON(p_dbst_ctx)) ? 1 : 0;

	DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_DBG_STREAMS == 1) */
}

/* Debug streams - FW config get
*/
IFX_int_t drv_pmi_dbst_fw_cfg_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_fw_config_s *p_ioctl_arg)
{
#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	IFX_int_t i;
	struct pmi_dbg_stream_context_s *p_dbst_ctx = IFX_NULL;

	/* ToDo - clarify to block interrupts */
	DRV_PMI_LOCK_DBST_DEVICE_GET(p_device);

	p_dbst_ctx = DRV_PMI_DBST_CTX_P(p_device);
	if (p_dbst_ctx == IFX_NULL)
	{
		DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}
	for (i = 0; i < 5; i++)
		{p_ioctl_arg->dbg_stream_cfg[i] = p_dbst_ctx->fw_cfg[i];}

	DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_DBG_STREAMS == 1) */
}

/* Debug streams - FW config set
*/
IFX_int_t drv_pmi_dbst_fw_cfg_set(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_fw_config_s *p_ioctl_arg)
{
#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	IFX_int_t i;
	struct pmi_dbg_stream_context_s *p_dbst_ctx = IFX_NULL;

	/* ToDo - clarify to block interrupts */
	DRV_PMI_LOCK_DBST_DEVICE_GET(p_device);

	p_dbst_ctx = DRV_PMI_DBST_CTX_P(p_device);
	if (p_dbst_ctx == IFX_NULL)
	{
		DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}
	for (i = 0; i < 5; i++)
		{p_dbst_ctx->fw_cfg[i] = p_ioctl_arg->dbg_stream_cfg[i];}

	DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_DBG_STREAMS == 1) */
}

/* Debug streams - device statistics get
*/
IFX_int_t drv_pmi_dbst_dev_statistic_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_dev_statistic_s *p_ioctl_arg)
{
#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1) && (DSL_PMI_SUPPORT_STATISTICS == 1)
	/* ToDo - clarify to block interrupts */
	DRV_PMI_LOCK_DBST_DEVICE_GET(p_device);

	if (DRV_PMI_DBST_CTX_P(p_device) == IFX_NULL)
	{
		DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);
		pmios_memset(&p_ioctl_arg->dbst_stat, 0x0, sizeof(struct dsl_pmi_dbst_dev_statistic_s));
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}
	p_ioctl_arg->dev_num = (unsigned int)DRV_PMI_DEVICE_NUM_GET(p_device);
	pmios_memcpy(&p_ioctl_arg->dbst_stat, &p_device->dbst_dev_statistic,
	      sizeof(struct dsl_pmi_dbst_dev_statistic_s));

	DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_DBG_STREAMS == 1) && (DSL_PMI_SUPPORT_STATISTICS == 1) */
}

/* Debug streams - device event processing
   Called from the message read function by the
   - polling thread (--> protect context outside?) or
   - ISR
*/
IFX_int_t drv_pmi_dbst_dev_evt_process(
	struct dsl_pmi_dev_context_s *p_device,
	struct pmi_dev_msg_s *p_msg)
{
#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t usr_msg_size = 0;
	struct pmi_dbg_stream_context_s *p_dbst_ctx = IFX_NULL;
	struct dsl_pmi_dbst_user_msg_s *p_dbst_user_msg = IFX_NULL;
	struct vrx618_dbg_stream_data_hdr_s *p_dbst_hdr = IFX_NULL;

	PMI_STAT_DBST_D2H_MSG_TOTAL_INC(p_device);
	PMI_STAT_DBST_D2H_MSG_TOTAL_SIZE_INC(p_device, p_msg->hdr.length);

	p_dbst_ctx = DRV_PMI_DBST_CTX_P(p_device);
	if (p_dbst_ctx == IFX_NULL)
	{
		PMI_STAT_DBST_D2H_MSG_DISC_NOINIT_INC(p_device);
		PMI_STAT_DBST_D2H_MSG_DISC_NOINIT_SIZE_INC(p_device, p_msg->hdr.length);
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}

	p_dbst_hdr = (struct vrx618_dbg_stream_data_hdr_s *)p_msg->payload;
	if (p_dbst_ctx->dbst_tan != DRV_PMI_DBST_TAN_RESET)
	{
		if ((unsigned short)p_dbst_ctx->dbst_tan !=
		    VRX618_DBST_DATA_HDR_STATUS_FCNT_GET(p_dbst_hdr->dbst_status))
		{
			PMI_STAT_DBST_TAN_LOST_INC(p_device);
			PMI_INT_DBG(PMI, PMI_PRN_NORMAL,
				("PMI[%02d]: dbst_dev_evt_process - TAN expected=%d != received=%d (status=0x%04X, stat=%d)" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device),
				p_dbst_ctx->dbst_tan,
				VRX618_DBST_DATA_HDR_STATUS_FCNT_GET(p_dbst_hdr->dbst_status),
				p_dbst_hdr->dbst_status, PMI_STAT_DBST_DEV_OVERFLOW_GET(p_device)));
		}
	}

	if (VRX618_DBST_DATA_HDR_STATUS_SEF_GET(p_dbst_hdr->dbst_status) &
	    VRX618_DBST_DATA_HDR_STATUS_FRAG_LAST)
	{
		p_dbst_ctx->dbst_tan =
			(VRX618_DBST_DATA_HDR_STATUS_FCNT_GET(p_dbst_hdr->dbst_status) + 1) &
			VRX618_DBST_DATA_HDR_STATUS_FCNT_MASK;
	}

	if (VRX618_DBST_DATA_HDR_STATUS_OVF_GET(p_dbst_hdr->dbst_status))
	{
		PMI_STAT_DBST_DEV_OVERFLOW_INC(p_device);
		PMI_INT_DBG(PMI, PMI_PRN_NORMAL,
			("PMI[%02d]: dbst_dev_evt_process - FW overflow detected (status=0x%04X, stat=%d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_dbst_hdr->dbst_status, PMI_STAT_DBST_TAN_LOST_GET(p_device)));
	}

	if (!DRV_PMI_DBST_IS_ON(p_dbst_ctx))
	{
		PMI_STAT_DBST_D2H_MSG_DISC_DISABLE_INC(p_device);
		PMI_STAT_DBST_D2H_MSG_DISC_DISABLE_SIZE_INC(p_device, p_msg->hdr.length);
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	/* Operation mode FIFO: - clarify if this is only in FIFO mode ?
	   - check if there is a overflow pending and send an error indication
	*/
	if ((p_dbst_ctx->e_dbst_op_mode == e_dbst_op_mode_fifo) &&
	    (p_dbst_ctx->e_ovf_state == e_dbst_ovf_state_pending))
	{
		if ((retval = dbst_dev_ovf_ind_send(p_device, p_dbst_ctx)) != IFX_SUCCESS)
		{
			PMI_STAT_DBST_D2H_MSG_DISC_FIFO_FULL_INC(p_device);
			PMI_STAT_DBST_D2H_MSG_DISC_FIFO_FULL_SIZE_INC(p_device, p_msg->hdr.length);
			return retval;
		}
		PMI_STAT_DBST_FIFO_BUF_OVFL_SEND_INC(p_device);
	}

	/*
	   - get FIFO buffer
	     --> check, if FIFO is full and we are ring-mode --> release memory
	     Note: if there is already a pending user read operation, we have a conflict
	     --> we must discard the message
	*/
	usr_msg_size = sizeof(struct dsl_pmi_dbst_user_msg_hdr_s) + p_msg->hdr.length;
	p_dbst_user_msg = (struct dsl_pmi_dbst_user_msg_s *)
		pmios_vfifo_write_element(&p_dbst_ctx->dbst_vfifo, usr_msg_size);
	if (p_dbst_user_msg == IFX_NULL)
	{
		/* no space, FIFO full - check mode and release memory */
		if ((p_dbst_ctx->e_dbst_op_mode == e_dbst_op_mode_ring) &&
		    (p_dbst_ctx->b_rd_pending == 0))
		{
			IFX_uint_t  curr_rd = 0, rd_all = 0;
			struct dsl_pmi_dbst_user_msg_s *p_curr_msg = IFX_NULL;

			while (rd_all < usr_msg_size)
			{
				p_curr_msg = (struct dsl_pmi_dbst_user_msg_s *)
					pmios_vfifo_read_element(
						&p_dbst_ctx->dbst_vfifo, &curr_rd);
				if ((p_curr_msg == IFX_NULL) || (curr_rd == 0))
				{
					PMI_INT_ERR(PMI,
						("PMI[%02d]: dbst_dev_evt_process - FIFO full, rd free (internal)" PMI_CRLF,
						DRV_PMI_DEVICE_NUM_GET(p_device)));
					break;
				}
				p_dbst_ctx->fifo_use_size -= curr_rd;
				PMI_STAT_DBST_H2B_MSG_RING_OVER_WR_INC(p_device);
				PMI_STAT_DBST_H2B_MSG_RING_OVER_WR_SIZE_INC(p_device, curr_rd);
				rd_all += curr_rd;
			}

			if (rd_all >= usr_msg_size)
			{
				p_dbst_user_msg = (struct dsl_pmi_dbst_user_msg_s *)
					pmios_vfifo_write_element(&p_dbst_ctx->dbst_vfifo, usr_msg_size);
			}
			else
			{
				PMI_STAT_DBST_D2H_MSG_DISC_RD_ERR_INC(p_device);
				PMI_STAT_DBST_D2H_MSG_DISC_RD_ERR_SIZE_INC(p_device, p_msg->hdr.length);
				PMI_INT_ERR(PMI,
					("PMI[%02d]: dbst_dev_evt_process - FIFO full, rd free failed (mode=%d)" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device),
					p_dbst_ctx->e_dbst_op_mode));
				return PMI_ERR(RET_PMI_OP_FAILED);
			}
		}
		else
		{

			if ((p_dbst_ctx->e_dbst_op_mode == e_dbst_op_mode_ring) &&
			    (p_dbst_ctx->b_rd_pending == 1))
			{
				PMI_INT_ERR(PMI,
					("PMI[%02d]: dbst_dev_evt_process - FIFO full, rd pending (mode=%d)" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device),
					p_dbst_ctx->e_dbst_op_mode));
			}
		}
	}	/* if (p_dbst_user_msg == IFX_NULL) */

	if (p_dbst_user_msg != IFX_NULL)
	{
		/* DBG Stream FW Msg + User Msg Hdr index + length field */
		p_dbst_user_msg->user_msg_hdr.msg_size_byte = p_msg->hdr.length + (2 * sizeof(unsigned short));
		p_dbst_user_msg->user_msg_hdr.msg_id = p_msg->hdr.msgid;
		p_dbst_user_msg->user_msg_hdr.index = p_msg->hdr.offset;
		p_dbst_user_msg->user_msg_hdr.length = p_msg->hdr.length;
		pmios_memcpy(&p_dbst_user_msg->user_msg_payl, p_msg->payload, p_msg->hdr.length);

		p_dbst_ctx->fifo_use_size += usr_msg_size;
		p_dbst_ctx->e_ovf_state = e_dbst_ovf_state_clear;
		PMI_STAT_DBST_D2H_MSG_PROC_INC(p_device);
		PMI_STAT_DBST_D2H_MSG_PROC_SIZE_INC(p_device, usr_msg_size);
		PMI_STAT_DBST_H2B_MSG_INC(p_device);
		PMI_STAT_DBST_H2B_MSG_SIZE_INC(p_device, usr_msg_size);

		return IFX_SUCCESS;
	}
	else
	{
		/* No space */
		PMI_INT_ERR(PMI,
			("PMI[%02d]: dbst_dev_evt_process - FIFO ovf, disc=%d (mode=%d)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_msg->hdr.length,
			p_dbst_ctx->e_dbst_op_mode));

		if ((p_dbst_ctx->e_dbst_op_mode == e_dbst_op_mode_fifo) &&
		    (p_dbst_ctx->e_ovf_state == e_dbst_ovf_state_clear))
		{
			/* ToDo - trace time */
			p_dbst_ctx->e_ovf_state = e_dbst_ovf_state_pending;
			PMI_STAT_DBST_FIFO_BUF_OVFL_INC(p_device);
		}

		PMI_STAT_DBST_D2H_MSG_DISC_FIFO_FULL_INC(p_device);
		PMI_STAT_DBST_D2H_MSG_DISC_FIFO_FULL_SIZE_INC(p_device, p_msg->hdr.length);
	}

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_DBG_STREAMS == 1) */
}

#define DRV_PMI_DBST_WAIT_CYCLE_TIME_MS		10

/* Debug streams - device data get
*/
IFX_int_t drv_pmi_dbst_dev_data_get(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dbst_user_data_get_s *p_ioctl_arg)
{
#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
	IFX_uint_t wait_cnt, remain_size, curr_rd, b_done = 0, b_fifo_emty = 0;
	IFX_uint_t read_msg = 0, read_size = 0;
	IFX_uint8_t *p_user_dest;
	struct pmi_dbg_stream_context_s *p_dbst_ctx = IFX_NULL;
	struct dsl_pmi_dbst_user_msg_s *p_curr_msg = IFX_NULL;

	if ((p_ioctl_arg->buf_size < sizeof(struct dsl_pmi_dbst_user_msg_s)) ||
	    (p_ioctl_arg->p_data_buf == IFX_NULL))
	{
		PMI_USR_ERR(PMI,
			("PMI[%02d]: dbst_dev_data_get - invalid args (buf_size=%d, p_data_buf=%s)" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_ioctl_arg->buf_size,
			(p_ioctl_arg->p_data_buf == IFX_NULL) ? "NULL" : "SET"));
		return PMI_ERR(RET_PMI_INVAL_ARGS);
	}

	/* ToDo - clarify to block interrupts */
	DRV_PMI_LOCK_DBST_DEVICE_GET(p_device);

	p_dbst_ctx = DRV_PMI_DBST_CTX_P(p_device);
	if (p_dbst_ctx == IFX_NULL)
	{
		DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);
		p_ioctl_arg->max_msg_read = 0;
		p_ioctl_arg->buf_size = 0;
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}

	if (!DRV_PMI_DBST_IS_ON(p_dbst_ctx))
	{
		DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);
		p_ioctl_arg->max_msg_read = 0;
		p_ioctl_arg->buf_size = 0;
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	/* ToDo - Ring clear protection:
	   If the buffer is full and the mode is "RING" then the receive function will
	   clear the buffer by pmios_vfifo_read_element.
	   This can happen on interrupt level and would lead to a raise condition (FIFO corruption).
	   --> set read pending flag to protect against buffer clear by the receive function
	*/

	remain_size = p_ioctl_arg->buf_size;
	p_user_dest = p_ioctl_arg->p_data_buf;
	wait_cnt = p_ioctl_arg->timeout_ms / DRV_PMI_DBST_WAIT_CYCLE_TIME_MS;
	if ((wait_cnt == 0) && (p_ioctl_arg->timeout_ms != 0))
		{wait_cnt = 1;}

	b_fifo_emty = 0;
	while (b_done != 1)
	{
		DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_GET(p_device);
		p_curr_msg = (struct dsl_pmi_dbst_user_msg_s *)
			pmios_vfifo_peek_element(&p_dbst_ctx->dbst_vfifo, &curr_rd);
		if ((p_curr_msg != IFX_NULL) && (curr_rd > remain_size))
		{
			/* user buffer full --> exit */
			DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);
			b_done = 1;
			break;
		}
		if (p_curr_msg != IFX_NULL)
		{
			pmios_cpy_to_user(p_user_dest, p_curr_msg, curr_rd);
			p_user_dest += curr_rd;
			PMI_STAT_DBST_B2U_MSG_INC(p_device);
			PMI_STAT_DBST_B2U_MSG_SIZE_INC(p_device, curr_rd);
			(void)pmios_vfifo_read_element(&p_dbst_ctx->dbst_vfifo, &curr_rd);
			p_dbst_ctx->fifo_use_size -= curr_rd;
			remain_size -= curr_rd;
			read_msg++;
			read_size += curr_rd;
			b_fifo_emty = 0;
		}
		else
		{
			b_fifo_emty = 1;
		}
		DRV_PMI_UNIQUE_DEVICE_IF_ACCESS_RELEASE(p_device);

		if ((p_ioctl_arg->max_msg_read) && (read_msg >= p_ioctl_arg->max_msg_read))
		{
			/* max read reached --> exit */
			b_done = 1;
			break;
		}
		if (b_fifo_emty == 0)
			{continue;}
		if (wait_cnt)
		{
			wait_cnt--;
			pmios_sleep_ms(DRV_PMI_DBST_WAIT_CYCLE_TIME_MS);
		}
		else
		{
			/* timeout reached --> exit */
			b_done = 1;
			break;
		}
	}	/* while (b_done != 1) */
	DRV_PMI_LOCK_DBST_DEVICE_RELEASE(p_device);

	p_ioctl_arg->max_msg_read = read_msg;
	p_ioctl_arg->buf_size = read_size;

	return IFX_SUCCESS;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_DBG_STREAMS == 1) */
}



