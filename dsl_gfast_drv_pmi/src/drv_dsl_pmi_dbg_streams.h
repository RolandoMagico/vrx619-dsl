#ifndef _DRV_DSL_PMI_DBG_STREAMS_H
#define _DRV_DSL_PMI_DBG_STREAMS_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Phy Management Interface (PMI) Driver - FW Debug Stream function.
*/

#ifdef __cplusplus
   extern "C" {
#endif

#include "ifx_types.h"

#include "drv_dsl_pmi_config.h"
#include "drv_dsl_pmi_osmap.h"
#include "drv_dsl_pmi_interface.h"



/** Config Status of the device related data.
*/
enum pmi_dbg_stream_cfg_status_e
{
	/** current stettings still not written */
	e_dbst_cfg_status_not_written = 0,
	/** current stettings written */
	e_dbst_cfg_status_written = 1
};

/** Data overflow Status.
*/
enum pmi_dbg_stream_ovf_state_e
{
   /** no overflow processing necessary */
   e_dbst_ovf_state_clear = 0,
   /** overflow occurred - still not processed */
   e_dbst_ovf_state_pending = 1,
   /** overflow occurred - processed */
   e_dbst_ovf_state_processed = 2
};


/** Debug Stream - max data size
   VRX681 Mailbox Buffer Format:
   - VRX618 mailbox buffer = 512
   - Mailbox Format: swap_ctrl=4, msg_ctrl=4
     ==> max message size: 512 - 4 - 4 = 504

   - VRX618 MsgHdr = 8
     ==> max message payload: 496

   - Dbg Stream Data Hdr: stream_id=2, stream_status=2, tx_sym_cnt=4, crc=2, pad=2
     ==> max debug stream payload: 496 - 12 = 484 - 4 = 480
     (4 bytes reserved for further extentions)
*/

/** VRX618 Debug Stream: max user message payload */
#define DRV_PMI_DBST_MAX_USR_MSG_PAYL_SIZE	DSL_PMI_IOCTL_MAX_DBST_MSG_SIZE
/** VRX618 Debug Stream: max user data payload */
#define DRV_PMI_DBST_MAX_USR_MSG_PAYL_SIZE_16	(DRV_PMI_DBST_MAX_USR_MSG_PAYL_SIZE / 2)

/** VRX618 Debug Stream: user message header */
#define DRV_PMI_DBST_USR_MSG_HDR_SIZE		(sizeof(struct dsl_pmi_dbst_user_msg_hdr_s))

/** VRX618 Debug Stream: max user message */
#define DRV_PMI_DBST_MAX_USR_MSG_SIZE \
	(DRV_PMI_DBST_USR_MSG_HDR_SIZE + DRV_PMI_DBST_MAX_USR_MSG_PAYL_SIZE)


/** Debug Stream User Data - Header */
struct dsl_pmi_dbst_user_msg_hdr_s
{
	/** message ID (correspond with the IFX Message Cat) */
	unsigned short msg_id;
	/** size of the message payload [byte] */
	unsigned short msg_size_byte;
	/** Message Payload - Index Field (correspond with the IFX Message Cat) */
	unsigned short index;
	/** Message Payload - Length Field (correspond with the IFX Message Cat) */
	unsigned short length;
};

/** Debug Stream User Data - user package */
struct dsl_pmi_dbst_user_msg_s
{
	/** Debug Stream User Msg - Header */
	struct dsl_pmi_dbst_user_msg_hdr_s user_msg_hdr;
	/** Debug Stream User Payload Data (max: DRV_PMI_DBST_MAX_USR_MSG_PAYL_SIZE_16) */
	unsigned short user_msg_payl[2];
};

struct pmi_dbg_stream_context_s
{
	/** Operation mode of the debug stream handling */
	enum pmi_dbg_stream_op_mode_e e_dbst_op_mode;

	/** debug stream control */
	IFX_uint_t op_control;
	/** system start time when the init has been done */
	IFX_time_t start_time_ms;
	/** FIFO fill level */
	IFX_uint_t fifo_use_size;

	/** Debug Stream frame count */
	IFX_uint_t dbst_tan;

	/** overflow status */
	enum pmi_dbg_stream_ovf_state_e e_ovf_state;
	/** user read pending */
	IFX_uint_t b_rd_pending;
	/** debug stream FW config (see HMH_CMD_DBG_DEBUG_STREAM_CONFIGURE)*/
	IFX_uint_t fw_cfg[5];

	/** current FIFO buffer size */
	IFX_uint_t fifo_buf_size;
	/** FIFO buffer */
	pmios_vfifo dbst_vfifo;
};

#ifdef __cplusplus
}
#endif

#endif      /* #ifndef _DRV_DSL_PMI_DBG_STREAMS_H */



