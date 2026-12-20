/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
Phy Management Interface (PMI) Driver - Event Insert function.
*/

#include "ifx_types.h"

#include "drv_dsl_pmi_config.h"
#include "drv_dsl_pmi_osmap.h"

#include "drv_dsl_pmi_debug.h"
#include "drv_dsl_pmi_error.h"
#include "drv_dsl_pmi_interface.h"
#include "dsl_pmi_msg_defines.h"

#include "drv_dsl_pmi_api.h"
#include "drv_dsl_pmi_evt_ins.h"
#include "drv_dsl_pmi_evt_ins_api.h"

#ifdef PMI_STATIC
#undef PMI_STATIC
#endif

#ifdef PMI_DEBUG
#define PMI_STATIC
#else
#define PMI_STATIC	static
#endif

#define PMI_EVT_INS_THR_CYC_TIME_MS 50

#define PMI_EVT_INS_TIMEOUT_CYC 10

#define PMI_EVT_INS_TS_DEF 0
#define PMI_EVT_INS_TS_FROM_DATA 1

#define PMI_EVT_INS_THR_STATUS_NOT_RUNNING 0
#define PMI_EVT_INS_THR_STATUS_ALREADY 1


PMI_STATIC IFX_int_t evt_ins_create(
	const struct dsl_pmi_ioctl_evt_ins_create_s *p_ioctl_arg,
	struct pmi_evt_ins_ctx_s **pp_evt_ins_ctx)
{
	struct pmi_evt_ins_ctx_s *p_evt_ins_ctx = IFX_NULL;
	struct dsl_drv_pmi_evt_ins_hdr_s *p_evt_ins_hdr = IFX_NULL;
	IFX_char_t *p_temp = IFX_NULL;
	IFX_uint_t total_sz;

	if (p_ioctl_arg->p_evt_ins_hdr == IFX_NULL)
	{
		PMI_USR_ERR(PMI,
			("DRV_PMI_EVT_INS_CREATE: Data buffer is a null pointer" PMI_CRLF));
		return PMI_ERR(RET_PMI_ERROR);
	}

	if (p_ioctl_arg->buf_size == 0)
	{
		PMI_USR_ERR(PMI,
			("DRV_PMI_EVT_INS_CREATE: Invalid buffer size" PMI_CRLF));
		return PMI_ERR(RET_PMI_ERROR);
	}

	/* Allocate memory for evt_ins_ctx and data buffer */
	total_sz = sizeof(struct pmi_evt_ins_ctx_s) + p_ioctl_arg->buf_size;

	p_temp = pmios_memalloc(total_sz);
	if (p_temp == IFX_NULL)
	{
		PMI_USR_ERR(PMI,
			("DRV_PMI_EVT_INS_CREATE: Failed allocating memory!" PMI_CRLF));
		return PMI_ERR(RET_PMI_MEM);
	}

	p_evt_ins_ctx = (struct pmi_evt_ins_ctx_s*) p_temp;
	pmios_memset(p_evt_ins_ctx, 0x0, sizeof(struct pmi_evt_ins_ctx_s));

	p_temp += sizeof(struct pmi_evt_ins_ctx_s);
	if (pmios_cpy_from_user(
		p_temp, p_ioctl_arg->p_evt_ins_hdr, p_ioctl_arg->buf_size) == IFX_NULL)
	{
		PMI_USR_ERR(PMI,
			("DRV_PMI_EVT_INS_CREATE: Failed copying user data to kernel space" PMI_CRLF));
		goto EVT_INS_CREATE_FAIL;
	}

	p_evt_ins_hdr = (struct dsl_drv_pmi_evt_ins_hdr_s*) p_temp;

	if (p_evt_ins_hdr->magic != DSL_PMI_MAGIC_NB_EVT_INS)
	{
		PMI_USR_ERR(PMI,
			("DRV_PMI_EVT_INS_CREATE: invalid magic number:" PMI_CRLF
				"magic = 0x%08X" PMI_CRLF, p_evt_ins_hdr->magic));
		goto EVT_INS_CREATE_FAIL;
	}

	if (p_ioctl_arg->buf_size != p_evt_ins_hdr->buffer_size)
	{
		PMI_USR_ERR(PMI,
			("DRV_PMI_EVT_INS_CREATE: Buffer sizes doesn't match!" PMI_CRLF
			"Expected: %d, Actual: %d" PMI_CRLF,
			p_ioctl_arg->buf_size, p_evt_ins_hdr->buffer_size));
		goto EVT_INS_CREATE_FAIL;
	}

	p_evt_ins_ctx->p_evt_ins_hdr = p_evt_ins_hdr;
	*pp_evt_ins_ctx = p_evt_ins_ctx;

	return IFX_SUCCESS;

EVT_INS_CREATE_FAIL:
	pmios_memfree(p_temp);
	return PMI_ERR(RET_PMI_ERROR);
}

PMI_STATIC IFX_int_t evt_ins_check_data(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_drv_pmi_evt_ins_hdr_s *p_evt_ins_hdr)
{
	struct dsl_drv_pmi_evt_ins_table_hdr_s *p_table_hdr = IFX_NULL;
	struct pmi_dev_msg_hdr_s *p_curr_msg = IFX_NULL;
	IFX_uint16_t *p_offset_zero = IFX_NULL;
	IFX_char_t *p_buf_end = IFX_NULL;
	IFX_uint_t check_buff_sz, i;
	IFX_int_t retval = IFX_SUCCESS;

	/* Check structure validity */

	if (!p_evt_ins_hdr) {
		PMI_USR_ERR(PMI,
			("[%02d] DRV_PMI_EVT_INS_CREATE: Null pointer: p_evt_ins_hdr" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_ERROR);
	}

	if (p_evt_ins_hdr->n_msgs < 1)
	{
		PMI_USR_ERR(PMI,
			("[%02d] DRV_PMI_EVT_INS_CREATE: invalid number of msgs:" PMI_CRLF
			"   n_msgs = %d" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), p_evt_ins_hdr->n_msgs));
		return PMI_ERR(RET_PMI_ERROR);
	}

	check_buff_sz =
		sizeof(struct dsl_drv_pmi_evt_ins_hdr_s) +
		p_evt_ins_hdr->n_msgs * sizeof(struct dsl_drv_pmi_evt_ins_table_hdr_s) +
		p_evt_ins_hdr->n_msgs * sizeof(struct pmi_dev_msg_hdr_s);

	p_table_hdr = (struct dsl_drv_pmi_evt_ins_table_hdr_s*) (p_evt_ins_hdr + 1);

	p_offset_zero = (IFX_uint16_t*) (p_table_hdr + p_evt_ins_hdr->n_msgs);

	p_buf_end = (IFX_char_t*) p_evt_ins_hdr;
	p_buf_end += p_evt_ins_hdr->buffer_size;

	for (i = 0; (i < p_evt_ins_hdr->n_msgs) && (retval == IFX_SUCCESS); i++)
	{
		p_curr_msg = (struct pmi_dev_msg_hdr_s*)
			&(p_offset_zero[p_table_hdr->offset]);

		if ((IFX_char_t*)p_curr_msg < p_buf_end)
		{
			check_buff_sz +=
				((p_curr_msg->length & 0x3FFF) +
				(p_curr_msg->length % 2)); /* consider pads */
		}
		else
			{retval = PMI_ERR(RET_PMI_ERROR);}
		p_table_hdr++;
	}
	if (check_buff_sz != p_evt_ins_hdr->buffer_size || retval != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI,
			("[%02d]DRV_PMI_EVT_INS_CREATE: Invalid buffer size or data struct!" PMI_CRLF
				"buffer size - expected: %d , actual %d" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device),
				check_buff_sz, p_evt_ins_hdr->buffer_size));
		return PMI_ERR(RET_PMI_ERROR);
	}
	return retval;
}

PMI_STATIC IFX_int_t drv_pmi_evt_ins_thr(
	pmios_thr_params_t *p_thr_param)
{
	struct dsl_pmi_dev_context_s *p_device =
		(struct dsl_pmi_dev_context_s*) p_thr_param->nArg1;

	struct pmi_evt_ins_ctx_s *p_evt_ins_ctx =
		(struct pmi_evt_ins_ctx_s*) p_device->p_evt_ins_ctx;
	struct dsl_drv_pmi_evt_ins_hdr_s *p_evt_ins_hdr =
		p_evt_ins_ctx->p_evt_ins_hdr;
	struct dsl_drv_pmi_evt_ins_table_hdr_s *p_evt_ins_tbl_hdr =
		(struct dsl_drv_pmi_evt_ins_table_hdr_s*)(p_evt_ins_hdr + 1);
	IFX_uint16_t *p_zero_offset =
		(IFX_uint16_t*)(p_evt_ins_tbl_hdr + p_evt_ins_hdr->n_msgs);
	struct pmi_dev_msg_s *p_curr_msg =
		(struct pmi_dev_msg_s*) p_zero_offset;

	IFX_uint_t time_cnt, loop, cur_msg_idx, tstamp, tstamp_ref;

	time_cnt = loop = cur_msg_idx = tstamp = tstamp_ref = 0;

	if (p_evt_ins_ctx->timestamp == PMI_EVT_INS_TS_FROM_DATA)
		{ tstamp = tstamp_ref = p_evt_ins_tbl_hdr->timestamp;}

	if (pmios_evt_init(&p_evt_ins_ctx->thr_evt) != IFX_SUCCESS)
		{return IFX_ERROR;}

	while (!p_thr_param->bShutDown)
	{
		if (p_evt_ins_ctx->f_cntl_stop)
		{
			loop = time_cnt = cur_msg_idx = 0;
			tstamp = tstamp_ref;
			p_evt_ins_ctx->f_st_stopped = IFX_TRUE;
		}
		else
			{p_evt_ins_ctx->f_st_stopped = IFX_FALSE;}

		if (p_evt_ins_ctx->f_cntl_pause)
			{p_evt_ins_ctx->f_st_paused = IFX_TRUE;}
		else
			{p_evt_ins_ctx->f_st_paused = IFX_FALSE;}

		while ( !(p_thr_param->bShutDown) &&
			!(p_evt_ins_ctx->f_cntl_stop) &&
			!(p_evt_ins_ctx->f_st_stopped) &&
			(loop < p_evt_ins_ctx->loopcount) &&
			(time_cnt > (tstamp - tstamp_ref)) )
		{
			p_curr_msg = (struct pmi_dev_msg_s*)
				&p_zero_offset[p_evt_ins_tbl_hdr[cur_msg_idx].offset];

			drv_pmi_dbg_evt_ins_insert(
				p_device, p_curr_msg, p_device->p_evt_ins_ctx->process);

			if (++cur_msg_idx >= p_evt_ins_hdr->n_msgs)
			{
				time_cnt = cur_msg_idx = 0;
				tstamp = tstamp_ref;
				if (++loop >= p_evt_ins_ctx->loopcount)
					{break;}
			}

			if ( (p_evt_ins_ctx->timestamp == PMI_EVT_INS_TS_FROM_DATA) &&
			     (p_evt_ins_tbl_hdr[cur_msg_idx].timestamp >= tstamp) )
				{tstamp = p_evt_ins_tbl_hdr[cur_msg_idx].timestamp;}
			else if (p_evt_ins_ctx->timestamp != PMI_EVT_INS_TS_DEF)
				{tstamp += p_evt_ins_ctx->timestamp;}
			else
				{tstamp += PMI_EVT_INS_THR_CYC_TIME_MS;}
		}
		pmios_evt_wait_timeout(
			&p_evt_ins_ctx->thr_evt,
			PMI_EVT_INS_THR_CYC_TIME_MS,
			(IFX_int32_t *)IFX_NULL);

		if (!p_evt_ins_ctx->f_st_paused && !p_evt_ins_ctx->f_st_stopped)
			{time_cnt += PMI_EVT_INS_THR_CYC_TIME_MS;}
	}
	pmios_evt_delete(&p_evt_ins_ctx->thr_evt);

	PMI_USR_DBG(PMI, PMI_PRN_HIGH,
		("[%02d] DRV_PMI_EVT_INS_THR: thread stopped!" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device)));

	return IFX_SUCCESS;
}

IFX_int_t drv_pmi_evt_ins_create(
	struct dsl_pmi_dev_context_s *p_device,
	const struct dsl_pmi_ioctl_evt_ins_create_s *p_ioctl_arg)
{
#if (DSL_PMI_SUPPORT_EVT_INSERT == 1)

	IFX_int_t retval = IFX_SUCCESS;
	struct pmi_evt_ins_ctx_s *p_evt_ins_ctx = IFX_NULL;

	if (p_ioctl_arg == IFX_NULL)
	{
		PMI_USR_ERR(PMI,
			("[%02d] DRV_PMI_EVT_INS_CREATE: ioctl_arg is null pointer" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
		return PMI_ERR(RET_PMI_ERROR);
	}

	DRV_PMI_LOCK_DEVICE_GET(p_device);
	if (p_device->p_evt_ins_ctx != IFX_NULL)
	{
		PMI_USR_ERR(PMI,
			("[%02d] DRV_PMI_EVT_INS_CREATE: Context already exists, release it first!" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
		retval = PMI_ERR(RET_PMI_EXISTS);
		goto DRV_PMI_EVT_INS_CREATE_EXIT;
	}
	if ((retval = evt_ins_create(p_ioctl_arg, &p_evt_ins_ctx)) != IFX_SUCCESS)
		{goto DRV_PMI_EVT_INS_CREATE_EXIT;}

	if ((retval = evt_ins_check_data(p_device, p_evt_ins_ctx->p_evt_ins_hdr)) != IFX_SUCCESS)
	{
		pmios_memfree(p_evt_ins_ctx);
		goto DRV_PMI_EVT_INS_CREATE_EXIT;
	}

	/* with buffer data checked, fill evt_ins context */
	p_evt_ins_ctx->timestamp = p_ioctl_arg->timestamp;
	p_evt_ins_ctx->loopcount = p_ioctl_arg->loopcnt;
	p_evt_ins_ctx->process = p_ioctl_arg->process;
	/* begin resumed and stopped */
	p_evt_ins_ctx->f_st_paused = IFX_FALSE;
	p_evt_ins_ctx->f_st_stopped = IFX_TRUE;
	/* reset controls */
	p_evt_ins_ctx->f_cntl_stop = IFX_FALSE;

	p_device->p_evt_ins_ctx = p_evt_ins_ctx;

DRV_PMI_EVT_INS_CREATE_EXIT:
	DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
	return retval;

#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_EVT_INSERT == 1) */
}


IFX_int_t drv_pmi_evt_ins_pause(
	struct dsl_pmi_dev_context_s *p_device)
{
#if (DSL_PMI_SUPPORT_EVT_INSERT == 1)

	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t time_elapsed = 0;

	DRV_PMI_LOCK_DEVICE_GET(p_device);

	if (p_device->p_evt_ins_ctx == IFX_NULL)
	{
		PMI_USR_ERR(PMI,
			("DRV_PMI_EVT_INS_PAUSE: No context initialized" PMI_CRLF));
		DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
		return PMI_ERR(RET_PMI_ERROR);
	}

	if (p_device->p_evt_ins_ctx->thr_cntl.bValid)
	{
		if (!p_device->p_evt_ins_ctx->f_st_paused)
		{
			p_device->p_evt_ins_ctx->f_cntl_pause = IFX_TRUE;
			while ( (retval != IFX_ERROR) &&
				(!p_device->p_evt_ins_ctx->f_st_paused))
			{
				pmios_sleep_ms(PMI_EVT_INS_THR_CYC_TIME_MS);
				if (++time_elapsed > PMI_EVT_INS_TIMEOUT_CYC)
					{retval = IFX_ERROR;}
			}
		}
	}
	else
	{retval = IFX_ERROR;}

	DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
	return retval;

#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_EVT_INSERT == 1) */
}


IFX_int_t drv_pmi_evt_ins_resume(
	struct dsl_pmi_dev_context_s *p_device)
{
#if (DSL_PMI_SUPPORT_EVT_INSERT == 1)

	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t time_elapsed = 0;

	DRV_PMI_LOCK_DEVICE_GET(p_device);

	if (p_device->p_evt_ins_ctx == IFX_NULL)
	{
		PMI_USR_ERR(PMI,
			("DRV_PMI_EVT_INS_RESUME: No context initialized" PMI_CRLF));
		DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
		return PMI_ERR(RET_PMI_ERROR);
	}

	if (p_device->p_evt_ins_ctx->thr_cntl.bValid)
	{
		if (p_device->p_evt_ins_ctx->f_st_paused)
		{
			p_device->p_evt_ins_ctx->f_cntl_pause = IFX_FALSE;
			while ( (retval != IFX_ERROR) &&
				(p_device->p_evt_ins_ctx->f_st_paused))
			{
				pmios_sleep_ms(PMI_EVT_INS_THR_CYC_TIME_MS);
				if (++time_elapsed > PMI_EVT_INS_TIMEOUT_CYC)
					{retval = IFX_ERROR;}
			}
		}
	}
	else
		{retval = IFX_ERROR;}

	DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
	return retval;

#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_EVT_INSERT == 1) */
}


IFX_int_t drv_pmi_evt_ins_start(
	struct dsl_pmi_dev_context_s *p_device)
{
 #if (DSL_PMI_SUPPORT_EVT_INSERT == 1)

	IFX_int_t retval = IFX_SUCCESS;
	IFX_int_t time_elapsed = 0;

	DRV_PMI_LOCK_DEVICE_GET(p_device);

	if (p_device->p_evt_ins_ctx == IFX_NULL)
	{
		PMI_USR_ERR(PMI,
			("DRV_PMI_EVT_INS_START: No context initialized, use -W 0 first" PMI_CRLF));
		DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
		return PMI_ERR(RET_PMI_ERROR);
	}

	/** Check if thread has been initialized already */
	if (p_device->p_evt_ins_ctx->thr_cntl.bValid)
	{
		/* if stopped, start running */
		if (p_device->p_evt_ins_ctx->f_st_stopped)
		{
			p_device->p_evt_ins_ctx->f_cntl_pause = IFX_FALSE;
			p_device->p_evt_ins_ctx->f_cntl_stop = IFX_FALSE;
			while ( (retval != IFX_ERROR) &&
				(p_device->p_evt_ins_ctx->f_st_stopped) &&
				(p_device->p_evt_ins_ctx->f_st_paused))
			{
				pmios_sleep_ms(PMI_EVT_INS_THR_CYC_TIME_MS);
				if (++time_elapsed > PMI_EVT_INS_TIMEOUT_CYC)
					{retval = IFX_ERROR;}
			}
		}
		else
		{
			PMI_USR_ERR(PMI,
				("[%02d] DRV_PMI_EVT_INS_START: Already running!" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device)));
			retval = PMI_ERR(RET_PMI_ERROR);
		}
	}
	else
	{
		retval = pmios_thr_init(
			&p_device->p_evt_ins_ctx->thr_cntl, "pmi_evt_insert",
			drv_pmi_evt_ins_thr,
			PMIOS_DEFAULT_STACK_SIZE,
			PMIOS_DEFAULT_PRIO,
			(IFX_ulong_t)p_device, (IFX_ulong_t) IFX_NULL);

		while ( (retval != IFX_ERROR) &&
			(!p_device->p_evt_ins_ctx->thr_cntl.thrParams.bRunning))
		{
			pmios_sleep_ms(PMI_EVT_INS_THR_CYC_TIME_MS);
			if (++time_elapsed > PMI_EVT_INS_TIMEOUT_CYC)
				{retval = IFX_ERROR;}
		}

		if (retval != IFX_SUCCESS)
		{
			PMI_USR_ERR(PMI,
				("[%02d] DRV_PMI_EVT_INS_START: Failed starting thread!" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device)));
			retval = PMI_ERR(RET_PMI_ERROR);
		}
	}

	DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
	return retval;

#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_EVT_INSERT == 1) */
}


IFX_int_t drv_pmi_evt_ins_stop(
	struct dsl_pmi_dev_context_s *p_device)
{
#if (DSL_PMI_SUPPORT_EVT_INSERT == 1)

	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t time_elapsed = 0;

	DRV_PMI_LOCK_DEVICE_GET(p_device);

	if (p_device->p_evt_ins_ctx == IFX_NULL)
	{
		PMI_USR_ERR(PMI,
			("[%02d] DRV_PMI_EVT_INS_STOP: No initialized context!" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
		DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
		return PMI_ERR(RET_PMI_ERROR);
	}

	if (p_device->p_evt_ins_ctx->thr_cntl.bValid)
	{
		if (!p_device->p_evt_ins_ctx->f_st_stopped)
		{
			p_device->p_evt_ins_ctx->f_cntl_stop = IFX_TRUE;
			while ( (retval != IFX_ERROR) &&
				(!p_device->p_evt_ins_ctx->f_st_stopped))
			{
				pmios_sleep_ms(PMI_EVT_INS_THR_CYC_TIME_MS);
				if (++time_elapsed > PMI_EVT_INS_TIMEOUT_CYC)
					{retval = IFX_ERROR;}
			}
		}
		else
		{
			PMI_USR_ERR(PMI,
				("[%02d] DRV_PMI_EVT_INS_STOP: Thread was already stopped!" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device)));
			retval = PMI_ERR(RET_PMI_ERROR);
		}
	}
	else
	{
		PMI_USR_ERR(PMI,
			("[%02d] DRV_PMI_EVT_INS_STOP: No thread running, start it first!" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
		retval = PMI_ERR(RET_PMI_ERROR);
	}

	DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
	return retval;

#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_EVT_INSERT == 1) */
}


IFX_int_t drv_pmi_evt_ins_release(
	struct dsl_pmi_dev_context_s *p_device)
{
#if (DSL_PMI_SUPPORT_EVT_INSERT == 1)

	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t cyc_cnt;

	DRV_PMI_LOCK_DEVICE_GET(p_device);

	if (p_device->p_evt_ins_ctx == IFX_NULL)
	{
		PMI_USR_ERR(PMI,
			("[%02d] DRV_PMI_EVT_INS_RELEASE: No initialized context to be released!" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
		DRV_PMI_LOCK_DEVICE_RELEASE(p_device);
		return PMI_ERR(RET_PMI_ERROR);
	}

	if (p_device->p_evt_ins_ctx->thr_cntl.bValid)
	{
		p_device->p_evt_ins_ctx->thr_cntl.thrParams.bShutDown = IFX_TRUE;

		cyc_cnt = 0;
		while ( (retval != IFX_ERROR) &&
			(p_device->p_evt_ins_ctx->thr_cntl.thrParams.bRunning))
		{
			pmios_sleep_ms(PMI_EVT_INS_THR_CYC_TIME_MS);
			if (++cyc_cnt >= PMI_EVT_INS_TIMEOUT_CYC)
				{retval = IFX_ERROR;}
		}
	}

	if (retval != IFX_SUCCESS)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("[%02d] DRV_PMI_EVT_INS_RELEASE: failed to release!" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device)));
	}

	pmios_memfree(p_device->p_evt_ins_ctx);
	p_device->p_evt_ins_ctx = IFX_NULL;

	DRV_PMI_LOCK_DEVICE_RELEASE(p_device);

	return retval;

#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif	/* #if (DSL_PMI_SUPPORT_EVT_INSERT == 1) */
}
