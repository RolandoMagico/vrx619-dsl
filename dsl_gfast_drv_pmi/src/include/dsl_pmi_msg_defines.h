#ifndef _DSL_PMI_MSG_DEFINES_H
#define _DSL_PMI_MSG_DEFINES_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Basic definitions for the message interface of the Phy Management Interface (PMI).
*/

#ifdef __cplusplus
	extern "C" {
#endif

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

/* =================================
   VRX618 Device Message Format

   The max message size depends on the available mailbox size.
   MBox buffer size: 512
   MBox control/hdr:   8
   ---------------------
   ==> available message space: 512 - 8 = 504 byte
   +--------+------------...-----+
   |msg hdr | payload            |
   |(8 byte)| (496 byte)         |
   +--------+------------...-----+

*/

/** VRX618 Device Message header (8 byte) */
#define PMI_DEV_MSG_HEADER_SIZE		(sizeof(struct pmi_dev_msg_hdr_s))
/** VRX618 Device Message header (16 bit units) */
#define PMI_DEV_MSG_HEADER_SIZE_16	(PMI_DEV_MSG_HEADER_SIZE / 2)

/** Maximum VRX618 Device Message payload size: 496 */
#define PMI_MAX_DEV_MSG_PAYLOAD_SIZE	496
/** Device Message payload (16 bit units) */
#define PMI_MAX_DEV_MSG_PAYLOAD_SIZE_16	(PMI_MAX_DEV_MSG_PAYLOAD_SIZE / 2)

/** Max size for an VRX618 Device Message: Msg Hdr + payload = 8 + 496 = 504 */
#define PMI_MAX_MSG_SIZE	((PMI_DEV_MSG_HEADER_SIZE) + (PMI_MAX_DEV_MSG_PAYLOAD_SIZE))

/**
   VRX618 Device Message header
*/
struct pmi_dev_msg_hdr_s
{
	/** Message ID */
	unsigned short msgid;
	/** Control */
	unsigned short cntrl;
	/** Offset */
	unsigned short offset;
	/** length */
	unsigned short length;
} __PACKED__;

/**
   VRX618 Device Message
*/
struct pmi_dev_msg_s
{
	/** Message header */
	struct pmi_dev_msg_hdr_s hdr;
	/** Payload */
	unsigned short payload[PMI_MAX_DEV_MSG_PAYLOAD_SIZE_16];
} __PACKED__;


/**
   Message ID:
     Bit[15]    : Read Indication, set for read requests and autonomous Msg (Check M.A.).

    15 14                 8  7                    0
   +--+--------+-----------+-----------+-----------+
   |Wr|                Message ID                  |
   +--+--------+-----------+-----------+-----------+
*/
/** Message ID - Message ID Mask */
#define PMI_MSGID_MESSAGE_ID_MASK	0x7FFF
/** Message ID - Write Msg Indication */
#define PMI_MSGID_WR_INDICATION	0x8000

#define PMI_MSG_ID_IS_WR_CMD(MSG_ID) \
	(((MSG_ID) & PMI_MSGID_WR_INDICATION) ? 1 : 0)

#define PMI_MSG_IS_WR_CMD(P_MSG) \
	(((P_MSG)->hdr.msgid & PMI_MSGID_WR_INDICATION) ? 1 : 0)


/**
   Control:
     Bit[ 3.. 0]: Reserved
     Bit[ 4.. 7]: Source Id
     Bit[ 8..15]: Trans-action number.

    15                    8  7                    0
   +-----------+-----------+-----------+-----------+
   |          TAN          |  Src ID   |  Reserved |
   +-----------+-----------+-----------+-----------+
*/

/** Control - Channel Mask */
#define PMI_CNTRL_RESERV_MASK	0x000Fu
/** Control - Source ID */
#define PMI_CNTRL_SRC_ID_MASK	0x00F0u
/** Control - TAN Mask */
#define PMI_CNTRL_TAN_MASK	0xFF00u
/** Control - Source ID Event Indication */
#define PMI_CNTRL_SRC_ID_EVENT_IND	0x000Fu

/** Control - Source ID */
#define PMI_MSG_CNTRL_SRC_ID_GET(CONTROL) \
	(((CONTROL) & PMI_CNTRL_SRC_ID_MASK) >> 4)
/** Control - Trans-action number get */
#define PMI_MSG_CNTRL_TAN_GET(CONTROL) \
	(((CONTROL) & PMI_CNTRL_TAN_MASK) >> 8)
/** Control - Trans-action number set */
#define PMI_MSG_CNTRL_TAN_SET(CONTROL, TAN) \
	/*lint -e{717} */ \
	do{\
		(CONTROL) = (((CONTROL) & PMI_CNTRL_TAN_MASK) | (((TAN) << 8) & PMI_CNTRL_TAN_MASK));\
	} while (0)

/** Control - Reserved field set (for debugging) */
#define PMI_MSG_CNTRL_RESERV_SET(CONTROL, RESERV) \
	/*lint -e{717} */ \
	do{\
		(CONTROL) = (((CONTROL) & ~PMI_CNTRL_RESERV_MASK) | ((RESERV) & PMI_CNTRL_RESERV_MASK));\
	} while (0)

/** Msg is a event */
#define PMI_PMSG_CNTRL_IS_EVT(P_MSG) \
	((PMI_MSG_CNTRL_SRC_ID_GET((P_MSG)->hdr.cntrl) == PMI_CNTRL_SRC_ID_EVENT_IND) ? 1 : 0)

#define PMI_PMSG_HDR_IS_EVT(P_MSGHDR) \
	((PMI_MSG_CNTRL_SRC_ID_GET((P_MSGHDR)->cntrl) == PMI_CNTRL_SRC_ID_EVENT_IND) ? 1 : 0)


/** Msg Hdr::Control - Trans-action number get */
#define PMI_PMSG_HDR_TAN_GET(P_MSGHDR) \
	PMI_MSG_CNTRL_TAN_GET((P_MSGHDR)->cntrl)
/** Msg Hdr::Control - Trans-action number set */
#define PMI_PMSG_HDR_TAN_SET(P_MSGHDR, TAN) \
	PMI_MSG_CNTRL_TAN_SET((P_MSGHDR)->cntrl, TAN)


/** TAN Increment */
#define PMI_MSG_DEV_TAN_INC(TAN) \
	/*lint -e{717} */ \
	do{(TAN) = ((TAN) >= 0xFE) ? 0 : ((TAN) + 1);} while (0)


/**
   Offset:
     Bit[10.. 0]: Offset
     Bit[11]    : TFW - datagram stop indication
     Bit[12]    : TFW - datagram start indication
     Bit[13]    : TFW - flush indication
     Bit[14]    : Reserved
     Bit[15]    : Error Indication.

    15 14 13 12 11        8  7                    0
   +--+--+--+--+--+--------+-----------+-----------+
   |Er|OF|FL|St|Sp|    Offset [byte]               |
   +--+--+--+--+--+--------+-----------+-----------+
*/

/** Offset - Offset [byte] */
#define PMI_OFFSET_OFF_MASK		0x07FFu
/** Offset - TFW Stop indication */
#define PMI_OFFSET_TFW_STOP_MASK	0x0800u
/** Offset - TFW Start indication */
#define PMI_OFFSET_TFW_START_MASK	0x1000u
/** Offset - TFW Flush indication */
#define PMI_OFFSET_TFW_FLUSH_MASK	0x2000u
/** Offset - OverFlow / Reserved */
#define PMI_OFFSET_OVFL_MASK		0x4000u
/** Offset - Error Indication */
#define PMI_OFFSET_ERR_MASK		0x8000u

/** Offset - collects the TFW control flags*/
#define PMI_OFFSET_TFW_CNTRL_MASK \
	(PMI_OFFSET_TFW_FLUSH_MASK | PMI_OFFSET_TFW_START_MASK | PMI_OFFSET_TFW_STOP_MASK)

/** Offset - Offset [byte] */
#define PMI_MSG_OFFSET_OFF_GET(OFFSET) \
	((OFFSET) & PMI_OFFSET_OFF_MASK)

/** Offset - TFW stop datagram indication */
#define PMI_MSG_TFW_IS_STOP(OFFSET) \
	((((OFFSET) & PMI_OFFSET_TFW_STOP_MASK) >> 11) ? 1 : 0)
/** Offset - TFW start datagram indication */
#define PMI_MSG_TFW_IS_START(OFFSET) \
	((((OFFSET) & PMI_OFFSET_TFW_START_MASK) >> 12) ? 1 : 0)
/** Offset - TFW flush buffer indication */
#define PMI_MSG_TFW_IS_FLUSH(OFFSET) \
	((((OFFSET) & PMI_OFFSET_TFW_FLUSH_MASK) >> 13) ? 1 : 0)

/** Offset - Overflow indication check */
#define PMI_MSG_IS_OVFL(OFFSET) \
	((((OFFSET) & PMI_OFFSET_OVFL_MASK) >> 14) ? 1 : 0)
/** Offset - Error indication check */
#define PMI_MSG_IS_ERR(OFFSET) \
	((((OFFSET) & PMI_OFFSET_ERR_MASK) >> 15) ? 1 : 0)


/** Offset TX Direction - Offset [byte] */
#define PMI_OFFSET_TX_OFF_MASK		0x3FFFu

/** Offset TX Direction - payload default */
#define PMI_OFFSET_TX_PAYL_DEF		0x0000u
/** Offset TX Direction - payload is a byte stream */
#define PMI_OFFSET_TX_PAYL_U8		0x4000u
#define PMI_OFFSET_TX_PAYL_U16		0x8000u
#define PMI_OFFSET_TX_PAYL_U32		0xC000u

/** Offset TX Direction - payload is a byte stream */
#define PMI_MSG_TX_PAYL_IS_U8(OFFSET) \
	((((OFFSET) & ~PMI_OFFSET_TX_OFF_MASK) == PMI_OFFSET_TX_PAYL_U8) ? 1 : 0)



/**
   Length:
     Bit[13.. 0]: Length [byte]

    15                    8  7                    0
   +-----+-----+-----------+-----------+-----------+
   | Resv|           Length [byte]                 |
   +-----+-----+-----------+-----------+-----------+
*/

/** Length - Length Mask */
#define PMI_LENGTH_LEN_MASK	0x3FFFu
/** Length - Reserved ID */
#define PMI_LENGTH_RES_MASK	0xC000u

/** Length - Length Mask */
#define PMI_MSG_LENGTH_LEN_GET(LENGTH) \
	((LENGTH) & PMI_LENGTH_LEN_MASK)

/** return the length from the message */
#define PMI_PMSG_LENGTH_GET(P_MSG) \
	PMI_MSG_LENGTH_LEN_GET((P_MSG)->hdr.length)
/** return the length from the message hdr */
#define PMI_MSG_LENGTH_GET(MSG) \
	PMI_MSG_LENGTH_LEN_GET((MSG).hdr.length)

/** return the length from the message hdr */
#define PMI_MSG_HDR_LENGTH_GET(MSG_HDR) \
	PMI_MSG_LENGTH_LEN_GET((MSG_HDR).length)

/** return the error return code of a message (0 or ret_code) */
#define PMI_PMSG_RET_CODE_GET(P_MSG) \
		(PMI_MSG_IS_ERR((P_MSG)->hdr.offset) ? (P_MSG)->payload[0] : 0)


/** Message Error Category - Driver Operation */
#define PMI_MSG_ERR_CAT_DRIVER		0x00FF


/** Message Error Code - Driver Operation, Interface State */
#define PMI_MSG_ERR_CODE_DRV_IF_STATE	0xFF00
/** Message Error Code - Driver Operation, Mailbox State (busy) */
#define PMI_MSG_ERR_CODE_DRV_MB_STATE	0xFF00
/** Message Error Code - Driver Operation, Msg Setup */
#define PMI_MSG_ERR_CODE_DRV_MSG_PARAM	0xFF00
/** Message Error Code - Driver Operation, Timeout */
#define PMI_MSG_ERR_CODE_DRV_TIMEOUT	0xFF00
/** Message Error Code - Driver Operation, Internal */
#define PMI_MSG_ERR_CODE_DRV_INTERNAL	0xFF00

#define PMI_MSG_ERR_DRIVER(DRV_ERR_CODE) \
	((DRV_ERR_CODE) | PMI_MSG_ERR_CAT_DRIVER)



/* ====================================================
   VRX618 Mailbox Communication

   The communication is done via a so called mailbox which is a defined location
   within the FW address space. The mailbox consists of an IN (host to device) and
   a OUT (device to host) area.
   The location of the mailbox is defined within the FW info block (type = 0x0001).
   The driver reads out and interpretes this mailbox descriptor while startup.

   Format V1: Page Request (Codeswap)
   The Page Swap Control field is used to signal a page swap done. The FW sends a
   Page Swap Request event message and the driver has to process the request. To
   signal the "done" the driver has to write a "done" indication (2) into the Page
   Swap control field. The FW will finalize the request ("Swap ongoing" = 1) and
   after the swap is complete the FW finalize the sequence ("Idle" = 0).

   VRX618 Mailbox format
   ---------------------
   - FW memory size = 512 Byte
     Mailbox format (V1)
     +-----------------+
     | Page Swap Ctrl  | [  4 byte]
     | Msg Ctrl        | [  4 byte]
     +-----------------+
     | VRX818 Msg Hdr  | [  8 byte]
     |                 |
     |                 |
     |                 |
     +-----------------+
     | VRX618          |
     | Msg Paylaod     | [496 byte]
     |                 |
     |                 |

     |                 |
     +-----------------+
*/

/** Available control and mailbox buffer size */
#define PMI_DSL_FW_MBOX_BUFFER_SIZE	512

/** FW Control: page request control size [byte] */
#define PMI_DSL_FW_PAGE_REQ_CTRL_SIZE		(sizeof(struct pmi_dsl_fw_page_req_ctrl_s))
/** FW Control: page request control size [16 bit] */
#define PMI_DSL_FW_PAGE_REQ_CTRL_SIZE_16	(PMI_DSL_FW_PAGE_REQ_CTRL_SIZE / 2)

/** Mailbox V0: header size [byte] */
#define PMI_DSL_FW_MBOX_HDR_SIZE	(sizeof(struct pmi_dsl_fw_mbox_msg_ctrl_s))
/** Mailbox V0: header size [16 bit] */
#define PMI_DSL_FW_MBOX_HDR_SIZE_16	(PMI_DSL_FW_MBOX_HDR_SIZE / 2)

/** Mailbox V1: VRX message size */
#define PMI_DSL_FW_MBOX_MSG_SIZE \
		(PMI_DSL_FW_MBOX_BUFFER_SIZE - \
		 (PMI_DSL_FW_PAGE_REQ_CTRL_SIZE + PMI_DSL_FW_MBOX_HDR_SIZE))
/** Mailbox V1: VRX message size [16 bit] */
#define PMI_DSL_FW_MBOX_MSG_SIZE_16  (PMI_DSL_FW_MBOX_MSG_SIZE / 2)

/** FW mailbox - page request control (code-swap) */
struct pmi_dsl_fw_page_req_ctrl_s
{
	/** control register to handle page reqests (code-swap) */
	unsigned short ctrl;
	/** padding - 32bit allignement */
	unsigned short pad;
} __PACKED__;


/** FW mailbox control - Host2Device (H2D) message available */
#define PMI_MBOX_CTRL_H2D_MSG_AVAIL	0x0001
/** FW mailbox control - Device2Host (D2H) message available */
#define PMI_MBOX_CTRL_D2H_MSG_AVAIL	0x0001

/** FW mailbox header - mailbox message control  */
struct pmi_dsl_fw_mbox_msg_ctrl_s
{
	/** control register to signal a message available */
	unsigned short ctrl;
	/** padding - 32bit allignement */
	unsigned short pad;
} __PACKED__;


/** FW mailbox structure (V1) */
struct pmi_dsl_fw_mailbox_s
{
	/** FW mailbox header */
	struct pmi_dsl_fw_mbox_msg_ctrl_s mb_msg_ctrl;
	/** device message buffer */
	unsigned short mbox_msg[PMI_DSL_FW_MBOX_MSG_SIZE_16];
} __PACKED__;

/** FW mailbox header + msg header structure */
struct pmi_dsl_fw_mb_ctrl_msg_hdr_s
{
	/** FW mailbox header */
	struct pmi_dsl_fw_mbox_msg_ctrl_s mb_msg_ctrl;
	/** device message header */
	struct pmi_dev_msg_hdr_s msg_hdr;
} __PACKED__;



/* ====================================================
   VRX618 Virtualizer - socket interface (IP/UDP based)

   Virtualizer Protocol:
   +----+--------+-------- ~~~ --+
   |MAG | VRX    |               |
   |IC  | Msg    | Msg Payload   |
   |    | Hdr    |               |
   |4   | 8      |     256       |
   +----+--------+-------- ~~~ --+

   Note:
   The virtualizer expects the message in device endianess (LE) 16 bit stream:

   Transfere Sequence: ----------->
   +--- ~~~ --+----+----+----+----+
   | Payload  |Len |Cntr|Off |Msg |
   |          |    |    |    |ID  |
   +--- ~~~ --+----+----+----+----+

   Note:
   The IVE SGMII Message Interface expects a message in net order (BE) as 32 bit stream!

*/

/** VRX618 SGMII Protocol: Magic 0x41564E58 ==> "AVNX" */
#define PMI_IP_UDP_PROT_MAGIC	((unsigned int)(('A' << 24) | ('V' << 16) | ('N' << 8) | ('X')))

/**
   VRX618 ETH/IP Protocol Message Header (Virtualizer).
*/
struct pmi_ip_udp_msg_hdr_s
{
	/** padding for 32 bit alignment */
	/* unsigned short pad0; not used for the virtualizer */
	/** magic number - high word */
	unsigned short magic_hi;
	/** magic number - low word */
	unsigned short magic_lo;
} __PACKED__;

/**
   VRX618 Protocol Message (IP/UDP).
*/
struct pmi_ip_udp_msg_s
{
	/** protocol header  */
	struct pmi_ip_udp_msg_hdr_s prot_hdr;
	/** VRX618 device message data */
	unsigned short data[sizeof(struct pmi_dev_msg_s) / sizeof(unsigned short)];
} __PACKED__;

/**
   VRX618 Device Message Header - message field index's for direct access.
*/
enum pmi_dev_msg_hdr_idx_e
{
	/** dev msg - msgid field index */
	e_pmi_dev_msg_hdr_msgid = 0,
	/** dev msg - cntrl field index */
	e_pmi_dev_msg_hdr_cntrl = 1,
	/** dev msg - cntrl field index */
	e_pmi_dev_msg_hdr_offset = 2,
	/** dev msg - length field index */
	e_pmi_dev_msg_hdr_length = 3,
	/** dev msg - first payload field index */
	e_pmi_dev_msg_hdr_payload_0 = 4
};

/* ===========================================
   Collect all message types
   - Avinax Virtualizer
   - VRX618
*/

/**
   Combined definition for IVE and AVNX messages
*/
union pmi_dev_msg_u
{
	/* struct pmi_dev_msg__ive_s dev_msg_ive; */
	/* struct pmi_dev_msg__avnx_s dev_msg_avnx; */
	struct pmi_dev_msg_s dev_msg_vrx;
};


/**
   Combined definition for IVE and AVNX IP/UDP messages
*/
union pmi_ip_udp_msg_u
{
	/* struct pmi_ip_udp_msg__ive_s iu_msg_ive; */
	/* struct pmi_ip_udp_msg__avnx_s iu_msg_avnx; */
	struct pmi_ip_udp_msg_s  iu_msg_vrx;
};


#ifdef __PACKED_DEFINED__
#	if !(defined (__GNUC__) || defined (__GNUG__))
#		 pragma pack(pop)
#	endif
#	undef __PACKED__
#	undef __PACKED_DEFINED__
#endif


#ifdef __cplusplus
}
#endif

#endif   /* _DSL_PMI_MSG_DEFINES_H */
