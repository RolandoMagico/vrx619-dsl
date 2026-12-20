#ifndef _DRV_DSL_PMI_TFW_H
#define _DRV_DSL_PMI_TFW_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Phy Management Interface (PMI) Driver - EOC Transparent Forwarding (TFW).
*/

#ifdef __cplusplus
   extern "C" {
#endif

#include "ifx_types.h"

#include "drv_dsl_pmi_config.h"
#include "drv_dsl_pmi_osmap.h"
#include "drv_dsl_pmi_interface.h"

/** support EOC Datagam directory struct */
#define PMI_TFW_EOC_DGR_NODE_SUPPORT	1

/** VRX618 EOC TFW - max size of a Annex-S EOC Datagram packet */
#define DSL_PMI_TFW_MAX_ANNEX_S_DGR_SIZE	1020
/** VRX618 EOC TFW: max size of a window (number of sections) */
#define DSL_PMI_TFW_MAX_WINDOW_SIZE	256

/** VRX618 EOC TFW: support directory structure with a size of
    x * configured window size */
#define PMI_TFW_DGR_NODE_DIR_SIZE	4


/** VRX618 EOC TFW - TWF data header
\Todo: must be checked
   to segment the payload an user payload header might be necessary */
#define PMI_TFW_MSG_HDR_ENTRIES		2
#define PMI_TFW_MSG_HDR_SIZE		(PMI_TFW_MSG_HDR_ENTRIES * sizeof(IFX_uint16_t))

/** VRX618 EOC TFW - TWF max payload
\Todo: must be checked */
#define PMI_TFW_MSG_PAYL_ENTRIES	244
#define PMI_TFW_MSG_PAYL_SIZE		(PMI_TFW_MSG_PAYL_ENTRIES * sizeof(IFX_uint16_t))

/** VRX618 EOC TFW - TWF msg size */
#define PMI_TFW_MSG_SIZE \
	(PMI_TFW_MSG_HDR_SIZE + PMI_TFW_MSG_PAYL_SIZE)


/** TFW User Data - TFW Msg Header */
struct dsl_pmi_tfw_msg_hdr_s
{
	/** TFW Msg Header (to be checked) */
	unsigned short payl_hdr[PMI_TFW_MSG_HDR_ENTRIES];
};

/** TFW User Data - TFW Msg Payload */
struct dsl_pmi_tfw_msg_payl_s
{
	/** TFW Msg Payload Data */
	unsigned short user_msg_payl[PMI_TFW_MSG_PAYL_ENTRIES];
};

/** TFW User Data - TFW Msg Payload */
struct dsl_pmi_tfw_msg_s
{
	/** TFW Msg Header */
	struct dsl_pmi_tfw_msg_hdr_s tfw_msg_hdr;
	/** TFW Msg Payload Data */
	struct dsl_pmi_tfw_msg_payl_s tfw_msg_payl;
};

/** Current thread timing/polling information */
struct pmi_tfw_ctx_thr_cfg_s
{
	IFX_uint_t thr_num;
	enum dsl_pmi_tfw_drv_data_trans_e e_drv_data_trans;
	IFX_uint_t thr_cycle_time;
	IFX_uint_t thr_sleep_time;
};

/** TFW EOC data flow status */
enum pmi_tfw_recv_flow_status_e
{
	/** incoming data in sync */
	e_pmi_tfw_recv_flow_in_sync,
	/** incoming data not in sync
	   - start of eoc msg lost
	   - wait for flush bit from FW for re-sync */
	e_pmi_tfw_recv_flow_no_sync
};

/** EOC Transparent Forwarding - EOC datagram node
   keeps the information of a EOC datagram within the buffer
*/
struct pmi_tfw_buffer_dgr_node_s
{
	/** points to the start of the FW EOC datagram message */
	IFX_uint8_t *p_fw_eoc_msg_start;
	/** points to the start of the EOC datagram message */
	IFX_uint8_t *p_eoc_dgr_start;

	/** FW EOC message length
	   - FW header (length field)
	   - EOC Datagram
	   - pad field */
	IFX_uint_t fw_eoc_msg_total_len;
	/** waiting for outstanding eoc msg data */
	IFX_uint_t waiting_data;
};

/** EOC Transparent Forwarding - window/section buffer handling
   The window size is given from outside and defines the max number of sections
   until an acknowledge must be send back.
   Additionaly protocol messages can arrive (also as datagram) and they also have
   to be stored.
*/
struct pmi_tfw_buffer_s
{
	/** the number of sections (datagram) which can be stored within the buffer */
	IFX_uint_t n_sections;
	/** size of one section (max datagram size + admin overhead) */
	IFX_uint_t tfw_sec_buf_size;
	/** allocated user buffer size (max window size + overhead) */
	IFX_uint_t tfw_buffer_size;

	/** points the the start buffer location */
	IFX_uint8_t *p_tfw_buf_start;
	/** points the the end buffer location (buffer + 1)*/
	IFX_uint8_t *p_tfw_buf_end;

	/** points the the current buffer read location (user) */
	IFX_uint8_t *p_tfw_buf_rd;
	/** points the the current buffer write location (driver) */
	IFX_uint8_t *p_tfw_buf_wr;

	/** write data size - written data without ready to flush indication */
	IFX_uint_t tfw_wr_data_size;
	/** flush data size - written data and ready to flush */
	IFX_uint_t tfw_flush_data_size;
	/** total data size - all written data (write + flush) */
	IFX_uint_t tfw_total_data_size;

#	if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)
	/* EOC Datagram Directory
	   If enabled, setup and support a directory struct which allows to read
	   out the data per EOC datagram */

	/** current data flow status */
	enum pmi_tfw_recv_flow_status_e e_flow_status;

	/** total number of nodes */
	IFX_uint_t n_nodes;
	/** used number of nodes */
	IFX_uint_t n_used_nodes;
	/** current wr node entry */
	IFX_uint_t curr_node_wr;
	/** current rd node entry */
	IFX_uint_t curr_node_rd;
	/** EOC datagram node root */
	struct pmi_tfw_buffer_dgr_node_s *p_node_root;
#	endif

};

/** EOC Transparent Forwarding - datagram collection
*/
struct pmi_tfw_context_s
{
	/** Annex-S: given user window size (window size = number of sections) */
	IFX_uint_t user_window_size;
	/** configured window size (window size + additional sections for admin) */
	IFX_uint_t cfg_window_size;
	/** Filter mode of the TFW handling */
	enum dsl_pmi_tfw_payl_filter_mode_e e_tfw_payl_filter_mode;
	/** current driver data transfere state */
	enum dsl_pmi_tfw_drv_data_trans_e e_drv_data_trans;
	/** keep current thread config */
	struct pmi_tfw_ctx_thr_cfg_s curr_thr_cfg;

	/** system start time when the init has been done */
	IFX_time_t start_time_ms;

	/** used for tfw data wakeup */
	IFX_boolean_t b_tfw_evt_need_wakeup;
	/** used for tfw data wakeup */
	pmios_event_t tfw_evt;

	/** TFW buffer handling */
	struct pmi_tfw_buffer_s tfw_buf;

	/** TFW event msg TAN, set with the first TFW msg */
	IFX_uint_t tfw_evt_msg_tan;
	/** current buffer fill level */
	IFX_uint_t curr_fill_level;
	/** number of current TFW event messages */
	IFX_uint_t n_curr_tfw_evts;
	/** number of current TFW sections */
	IFX_uint_t n_curr_tfw_sections;
};



#ifdef __cplusplus
}
#endif

#endif      /* #ifndef _DRV_DSL_PMI_TFW_H */



