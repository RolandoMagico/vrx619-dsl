#ifndef _DRV_DSL_PMI_FW_INCLUDE_H
#define _DRV_DSL_PMI_FW_INCLUDE_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Phy Management Interface (PMI) Driver - include FW messages and defines.
*/

#ifdef __cplusplus
   extern "C" {
#endif

#ifndef DRV_DSL_PMI_HOST_MSG_TYPES_DEFINED
#	define DRV_DSL_PMI_HOST_MSG_TYPES_DEFINED 1
#endif

#if (DRV_DSL_PMI_HOST_MSG_TYPES_DEFINED == 1)
typedef unsigned long uint32;
typedef unsigned short uint16;
typedef unsigned char uint8;

typedef signed long int32;
typedef signed short int16;
typedef signed char int8;
#endif	/* #if (DRV_DSL_PMI_HOST_MSG_TYPES_DEFINED == 1) */


#include "hmh_host_messages_types.h"
#include "pswh_host_messages.h"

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

/* VRX618 Message data - 32 bit parameter */
struct vrx618_msg_param32_s
{
	unsigned short lsw;
	unsigned short msw;
} __PACKED__;

/*
   Local message definitions used by the PMI driver
   Must match with the VRX618 message definitions.
*/

/** Local define - Message ID for EVT_Modem_Ready. */
#define VRX618_EVT_MODEM_READY	0x02FFu

/** Local define - Message ID for EVT_Modem_Ready. */
struct vrx618_evt_modem_ready_s
{
	/** ResultCode: Error Code. */
	uint16 result_code;
} __PACKED__;


/** Local define - Message ID for EVT_BOOT_Init_Ready. */
#define VRX618_EVT_BOOT_INIT_READY	0x02FEu

/** Local define - Message ID for EVT_Modem_Ready. */
struct vrx618_evt_boot_init_ready_s
{
	/** ResultCode: Error Code. */
	uint16 result_code;
} __PACKED__;


/** Local define - Message ID for CMD_BOOT_Fw_Start. */
#define VRX618_CMD_BOOT_FW_START	0x82FDu
/** Local define - Message ID for CMD_BOOT_Fw_Start. */
#define VRX618_ACK_BOOT_FW_START	0x82FDu

/** Codeswap requests are handled by the host */
#define VRX618_CMD_BOOT_FW_START_CS_HOST	0
/** Codeswap requests are handled by the flash */
#define VRX618_CMD_BOOT_FW_START_CS_FLASH	1


/** Local define - Message ID for EVT_Modem_Ready. */
struct vrx618_cmd_boot_fw_start_s
{
	/** Page Swap Type.
	Selects the page swap type.
	- 0: Host based page swap
	- 1: Flash based page swap
	*/
	uint16 page_swap_type;
	uint16 pad;
} __PACKED__;


/* Firmware Download in FLASH boot mode
   ==============
*/

/** Local define - Message ID for CMD_BOOT_Flash_Buffer_Get. */
#define VRX618_CMD_BOOT_FLASH_BUFFER_GET	0x02FCu
/** Local define - Message ID for CMD_BOOT_Flash_Buffer_Get. */
#define VRX618_ACK_BOOT_FLASH_BUFFER_GET	0x02FCu

/** Request handover buffer info */
struct vrx618_cmd_boot_flash_buffer_get_s
{
	/** Number of bytes to be read (=The payload size of the ACK). */
	T_HMH_ParaU16 num_read;
} __PACKED__;

/** Configures the handover buffer on the host controller.

\remarks
   The Host initializes both (write/read) counters.*/
struct vrx618_ack_boot_flash_buffer_get_s
{
	/** Base address of the buffer on the device */
	T_HMH_ParaU32 base_addr;
	/** Size of the sector in bytes */
	T_HMH_ParaU32 sector_size;
	/** Total number of sectors */
	T_HMH_ParaU16 sectors_num;
	/** padding */
	T_HMH_ParaU16 padding;
	/** Write operation counter address on the device */
	T_HMH_ParaU32 wr_cnt_addr;
	/** Read operation counter address on the device */
	T_HMH_ParaU32 rd_cnt_addr;
} __PACKED__;


/** Local define - Message ID for CMD_BOOT_Flash_Control. */
#define VRX618_CMD_BOOT_FLASH_CONTROL		0x82FBu
/** Local define - Message ID for CMD_BOOT_Flash_Control. */
#define VRX618_ACK_BOOT_FLASH_CONTROL		0x82FBu

/** Controls flash loader procedure, e.g.:
    - triggers FW to start reading out handover buffer.

\remarks
   For reading, the host first reads the image header to get the image size,
   then afterwards the whole image.*/
struct vrx618_cmd_boot_flash_control_s
{
	/** Flash loader operation:
	- 0: read
	- 1: write
	*/
	T_HMH_ParaU16 control_type;
	/** Multiple FW images could be used. Currently only one (at index 0) available. */
	T_HMH_ParaU16 image_idx;
	/** Size of the image in bytes */
	T_HMH_ParaU32 image_size_byte;
	/** The start address for read.

	\remarks
	    Set image_idx to special value 0xFFFF to indicate usage of address. */
	T_HMH_ParaU32 address;
} __PACKED__;


/* Firmware Debug Buffer
   ==============
*/

/** Local define - Message ID for CMD_DBG_ExtLog_Base_Configure.
\note
   Must match to HMH_CMD_DBG_EXTLOG_BASE_CONFIGURE */
#define VRX618_CMD_DBG_EXTLOG_BASE_CONFIGURE	0xB3B5u

/** Configures the log buffer on the host controller. */
struct vrx618_extlog_base_configure_s
{
	/** Base address of the buffer on the PCIe bus */
	T_HMH_ParaU32 BaseAddr;
	/** Size of the buffer in bytes, zero means disabled */
	T_HMH_ParaU32 Size;
} __PACKED__;


/* Debug Streams
   =============

   VRX618 - mailbox buffer = 512
   swap ctrl (4) + msg ctrl (4) + VRX618 MsgHdr (8) = 16
   Dbg Stream Data Hdr: stream ID (2) + stream Status (2) + tx sym cnt (4) + crc (2) + pad (2) = 12
   --> max payload: 512 - 16 - 12 = 484
   (4 bytes reserved for further extentions)

*/

/** Local define - Message ID for CMD_DBG_Debug_Stream_Control.
\note
   Must match to HMH_CMD_DBG_DEBUG_STREAM_CONTROL (FW Header) */
#define VRX618_CMD_DBG_DEBUG_STREAM_CONTROL	0xB3BAu


/** Debug stream control */
struct vrx618_dbg_stream_control_s
{
	unsigned short op_param;
} __PACKED__;


/** Local define - Message ID for CMD_DBG_Debug_Stream_Configure.
\note
   Must match to HMH_CMD_DBG_DEBUG_STREAM_CONFIGURE (FW Header) */
#define VRX618_CMD_DBG_DEBUG_STREAM_CONFIGURE	0xB3BBu


/** Debug stream bit mask configuration */
struct vrx618_dbg_stream_configure_s
{
	/** Mask.
	   Defaults:
	   - Mask[0]: 0x00000000
	   - Mask[1]: 0x00000192
	   - Mask[2]: 0x0000007F
	   - Mask[3]: 0x0000007F
	   - Mask[4]: 0x00000000

	   Mask[4] (SOC )Useful in VDSL and G. FAST only, not evaluated in ADSL modes ("Don't care")
	*/
	struct vrx618_msg_param32_s cfg_mask[5];
} __PACKED__;


/** Local define - Message ID for EVT_DBG_Debug_Stream.
\note
   Must match to HMH_EVT_DBG_DEBUG_STREAM (FW Header) */
#define VRX618_EVT_DBG_DEBUG_STREAM		0x33BCu

/** Debug Stream - max data payload */
#define VRX618_DBST_DATA_MAX_PAYLOAD	480
#define VRX618_DBST_DATA_MAX_PAYLOAD_16	(VRX618_DBST_DATA_MAX_PAYLOAD / 2)


/** Dbg Stream Data Hdr: Stream Status
   Bit[07:00]: frame counter
   Bit[13:13]: overflow indication
   Bit[15:14]: Start/End of frame indication
*/
#define VRX618_DBST_DATA_HDR_STATUS_FCNT_POS	0
#define VRX618_DBST_DATA_HDR_STATUS_FCNT_MASK	0xFF
#define VRX618_DBST_DATA_HDR_STATUS_FCNT_POS_MASK \
	(VRX618_DBST_DATA_HDR_STATUS_FCNT_MASK << VRX618_DBST_DATA_HDR_STATUS_FCNT_POS)
#define VRX618_DBST_DATA_HDR_STATUS_FCNT_GET(DATA_HDR_STATUS) \
	(((DATA_HDR_STATUS) & VRX618_DBST_DATA_HDR_STATUS_FCNT_POS_MASK) >> VRX618_DBST_DATA_HDR_STATUS_FCNT_POS)

#define VRX618_DBST_DATA_HDR_STATUS_OVF_POS	13
#define VRX618_DBST_DATA_HDR_STATUS_OVF_MASK	(0x1 << VRX618_DBST_DATA_HDR_STATUS_OVF_POS)
#define VRX618_DBST_DATA_HDR_STATUS_OVF_GET(DATA_HDR_STATUS) \
	(((DATA_HDR_STATUS) & VRX618_DBST_DATA_HDR_STATUS_OVF_MASK) >> VRX618_DBST_DATA_HDR_STATUS_OVF_POS)

#define VRX618_DBST_DATA_HDR_STATUS_SEF_POS	14
#define VRX618_DBST_DATA_HDR_STATUS_SEF_MASK	(0x3 << VRX618_DBST_DATA_HDR_STATUS_SEF_POS)
#define VRX618_DBST_DATA_HDR_STATUS_SEF_GET(DATA_HDR_STATUS) \
	(((DATA_HDR_STATUS) & VRX618_DBST_DATA_HDR_STATUS_SEF_MASK) >> VRX618_DBST_DATA_HDR_STATUS_SEF_POS)

/**  This fragment is from the middle of a debug substream message. OR:
     This fragment is from the middle of an extracted frame. */
#define VRX618_DBST_DATA_HDR_STATUS_FRAG_NEXT	0
/**  This fragment represents the start of a debug substream message. */
#define VRX618_DBST_DATA_HDR_STATUS_FRAG_FIRST	1
/**  This fragment is the last one of the debug substream message. */
#define VRX618_DBST_DATA_HDR_STATUS_FRAG_LAST	2
/**  This fragment is a complete debug substream message. */
#define VRX618_DBST_DATA_HDR_STATUS_FRAG_FULL	3


/** Debug Stream Data - Header
*/
struct vrx618_dbg_stream_data_hdr_s
{
	/** Stream Size.
	   The number of bytes following in this single EVT, excluding this field.
	   It is not the overall stream size in case of fragmented streams which are
	   reported with more than one EVT */
	/* unsigned short dbst_size_byte; */
	/** Stream ID & Protocol Version.
	   Bitmap, description starting at @ref HMH_33BC_STREAM_ID_MASK. */
	unsigned short dbst_id;
	/** Stream Status.
	   Bitmap, description starting at @ref HMH_33BC_SOF_EOF_MASK. */
	unsigned short dbst_status;
	/** Tx Symbol Count Low.
	   Lower 16 bit of the 32 bit transmit symbol counter. */
	unsigned short dbst_tx_sym_cnt_lo;
	/** Tx Symbol Count High.
	   Upper 16 bit of the 32 bit transmit symbol counter. */
	unsigned short dbst_tx_sym_cnt_hi;
	/** Stream CRC.
	    CRC16 over the stream's data. Only available for protocol version
	    (see dbst_id) >=3. */
	unsigned short dbst_crc;
} __PACKED__;


/** Debug Stream Data
*/
struct vrx618_dbg_stream_data_s
{
	/** Debug Stream Header */
	struct vrx618_dbg_stream_data_hdr_s dbst_hdr;
	/** Debug Stream Data.
	   Data array of variable length: (dbst_size_byte - 8) bytes. The output
	   is as bytes in 16-bit words. The sequence of data is as follows: The
	   first byte of the debug data (GHS/SOC message) is the LS Byte of the
	   first 16-bit word.
	   - [7:0] - Octet 1 of debug stream data
	   - [15:8] - Octet 2 of debug stream data */
	unsigned short data[VRX618_DBST_DATA_MAX_PAYLOAD_16];
} __PACKED__;




/* Annex-S EOC datagram transparent forwarding
   ===========================================

  VRX618:
   mb buffer   = 512
   - swap ctrl -   4
   - msg ctrl  -   4
   -----------------
                 504 Bytes for message handling
   - msg hdr   -   8
   -----------------
                 496 Bytes for message payload

   The TFW feature at least allows 488 byte for the payload
*/


/** Local define - Message ID for EVT_EOC_DATAGRAM_RECEIVE.
\note
   Must match to OMH_EVT_EOC_DATAGRAM_RECEIVE (FW Header) */
#define VRX618_EVT_EOC_DATAGRAM_RECEIVE		0x0F24u

/** TFW Evt Datagram - max data payload */
#define VRX618_EVT_EOC_DATAGRAM_MAX_PAYLOAD	488
#define VRX618_EVT_EOC_DATAGRAM_MAX_PAYLOAD_16	(VRX618_EVT_EOC_DATAGRAM_MAX_PAYLOAD / 2)


/** Fix for Annex-S EOC header - operation code */
#define VRX618_G9701_ANNEX_S_EOC_HDR_OP_CODE	0x0A
/** Fix for Annex-S EOC header - request type */
#define VRX618_G9701_ANNEX_S_EOC_HDR_REQ_TYPE	0x01

/** Annex-S EOC header
*/
struct g9701_annex_s_eoc_hdr_s {
	/** Operation Code = 0x0A */
	unsigned char operation_code;
	/** Request type = 0x01 */
	unsigned char request_type;
}__PACKED__;


/** Fix for Annex-S datagram header - datagram ID */
#define VRX618_G9701_ANNEX_S_DGR_HDR_DGR_ID	0x01

/** Annex-S Datagram header
*/
struct g9701_annex_s_dgr_hdr_s {
	/** NT software management = 01 */
	unsigned char datagram_id;
	/** Transaction correlation identifier */
	unsigned short transaction_id;
	/**  Message type (bits 5-1)
		Get software image, MT = 30
		Start software download, MT = 19
		Download section, MT = 20
		End software download, MT = 21
		Activate image, MT = 22
		Commit image, MT = 23
		Acknowledgement (bit 6)
		Acknowledge request (bit 7) */
	unsigned char message_type;
	/** Managed software image instance
		0		instance 0
		1		instance 1
		2..254	vendor-specific use
		255		reserved by ITU-T */
	unsigned char image_instance;
	/** Length of message contents field in bytes */
	unsigned short message_len;
}__PACKED__;

/** Annex-S EOC-Datagram header
*/
struct g9701_annex_s_eoc_dgr_hdr_s
{
	/** TFW FW msg: EOC msg header */
	struct g9701_annex_s_eoc_hdr_s eoc_hdr;
	/** TFW FW msg: Datagram header */
	struct g9701_annex_s_dgr_hdr_s dgr_hdr;
}__PACKED__;

/** VRX618 - FW TFW messsage header
*/
struct vrx618_fw_tfw_msg_hdr_s
{
	/** lenght of the encapsulated EOC datagram */
	unsigned short eoc_dgr_len;
}__PACKED__;

/** VRX618 FW - TFW payload header
*/
struct vrx618_fw_tfw_eoc_hdr_s
{
	/** TFW FW msg: FW header */
	struct vrx618_fw_tfw_msg_hdr_s fw_msg_hdr;
	/** TFW FW msg: EOC msg header */
	struct g9701_annex_s_eoc_hdr_s eoc_hdr;
}__PACKED__;

/** VRX618 FW - TFW payload header
*/
struct vrx618_fw_tfw_eoc_dgr_hdr_s
{
	/** TFW FW msg: FW header */
	struct vrx618_fw_tfw_msg_hdr_s fw_msg_hdr;
	/** TFW FW msg: EOC Datagram header */
	struct g9701_annex_s_eoc_dgr_hdr_s eoc_dgr_hdr;
}__PACKED__;

/** @addtogroup _MSG_CMD_TEMP_READ_ CMD_Temp_Read
 *  @{
 */

/** Message ID for CMD_Temp_Read.  */
#define VRX618_CMD_TEMP_READ 0x0362u

/** Requests the actual temperature; used for overtemperature protection algorithm.

    @note
    The temperature measurement is still working in low power mode, host status
    messages are applicable there.
 */
struct vrx618_cmd_temp_read
{
    /** Number of bytes to be read starting from the "Offset" provided in the
       message header.
     */
    T_HMH_ParaU16 NumRead;
};

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_TEMP_READ_ ACK_Temp_Read
 *  @{
 */

/** Message ID for CMD_Temp_Read.  */
#define VRX618_ACK_TEMP_READ 0x0362u

/** Reports the actual temperature. */
struct vrx618_ack_temp_read
{
    /** Tx Symbol Count.
       Transmit symbol counter at instance of measurement.
     */
    T_HMH_ParaU32 TxSymbolCount;
    /** Temperature from top level sensor.
       Last measured temperature. \n
       Format: in units of 0.5 degree Celsius
     */
    T_HMH_ParaS16 TempTop;
    /** Temperature from Arc0 sensor.
       Last measured temperature. \n
       Format: in units of 0.5 degree Celsius
     */
    T_HMH_ParaS16 TempArc0;
    /** Temperature from Arc1 sensor.
       Last measured temperature. \n
       Format: in units of 0.5 degree Celsius
     */
    T_HMH_ParaS16 TempArc1;
    /** Temperature from PMD sensor.
       Last measured temperature. \n
       Format: in units of 0.5 degree Celsius
     */
    T_HMH_ParaS16 TempPmd;
};

/** @} */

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

#endif      /* #ifndef _DRV_DSL_PMI_FW_INCLUDE_H */



