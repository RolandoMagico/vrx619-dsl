#ifndef _DRV_DSL_PMI_EVT_INS_H
#define _DRV_DSL_PMI_EVT_INS_H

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
#include "ifxos_common.h"

#include "drv_dsl_pmi_interface.h"

struct pmi_evt_ins_ctx_s
{
	/** Timestamp setting */
	IFX_uint_t timestamp;
	/** Loopcount setting */
	IFX_uint_t loopcount;
	/** Process setting */
	IFX_uint_t process;

	/** Pause/resume status flag */
	IFX_uint_t f_st_paused;
	/** Started/stopped status flag */
	IFX_uint_t f_st_stopped;

	/** Start/Stop control flag */
	IFX_uint_t f_cntl_stop;
	/** Pause/resume control flag */
	IFX_uint_t f_cntl_pause;

	/** Points to event insert data */
	struct dsl_drv_pmi_evt_ins_hdr_s *p_evt_ins_hdr;

	/** Event Insert thread */
	pmios_thr_ctrl_t thr_cntl;
	pmios_event_t thr_evt;
};

#endif /* #ifndef _DRV_DSL_PMI_EVT_INS_H */