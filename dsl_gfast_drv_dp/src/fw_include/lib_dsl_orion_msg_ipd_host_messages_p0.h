/******************************************************************************

         Copyright (c) 2016 - 2018 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

******************************************************************************/
#ifndef IPD_HOST_MESSAGES_P0_H
#define IPD_HOST_MESSAGES_P0_H

#include "lib_dsl_orion_msg_ipd_host_messages_defines_p0.h"


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/** @addtogroup _MSG_CMD_RTX_FRAME_DATA_TX_GET_ CMD_RTX_Frame_Data_Tx_Get
 *  @{
 */

/** Message ID for CMD_RTX_Frame_Data_Tx_Get. */
#define IPD_CMD_RTX_FRAME_DATA_TX_GET 0x031Eu

/** Message properties for CMD_RTX_Frame_Data_Tx_Get. */
#define IPD_CMD_RTX_FRAME_DATA_TX_GET_EXTEND (IPD_CMD_RTX_FRAME_DATA_TX_GET | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_SHOWTIME | PROP_FAIL)

/** Requests G.INP retransmission specific framing parameters for the transmit
    direction.

    @note
    At CO the message is applicable in VDSL and ADSL.
    At CPE the message is applicable in VDSL only.
*/
typedef struct
{
   /** Number of bytes to be read. */
   T_HMH_ParaU16 NumRead;
} T_IPD_CmdRtxFrameDataTxGet;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/** @addtogroup _MSG_ACK_RTX_FRAME_DATA_TX_GET_ ACK_RTX_Frame_Data_Tx_Get
 *  @{
 */

/** Message ID for ACK_RTX_Frame_Data_Tx_Get. */
#define IPD_ACK_RTX_FRAME_DATA_TX_GET 0x031Eu

/** Delivers retransmission specific framing parameters and other status
    parameters for the transmit direction, as requested by CMD_RTX_Frame_Data_Tx_Get.
    They are always associated with bearer channel 0. In addition, the usual framing
    parameters are to be retrieved with @ref _MSG_CMD_ADSL_FRAME_DATA_TX_GET_ or
    @ref _MSG_CMD_VDSL2_FRAME_DATA_TX_GET_ .
 */
typedef struct
{
    /** Retransmission Used "RTX_USED".
    Information whether G.inp retransmission is used. \n
    (Section 7.5.1.38 of G.997.1 Amd1 (2009))
    - @ref RTX_TRUE
    - @ref RTX_FALSE_FORBIDDEN
    - @ref RTX_FALSE_NO_CO_SUPPORT
    - @ref RTX_FALSE_NO_CPE_SUPPORT
    - @ref RTX_FALSE_NO_CO_CPE_SUPPORT
    */
    T_HMH_ParaU16 RtxUsed;
    /** Framing Type of LP1 RTX Framing.
    Valid values are listed in table 9-3/G.998.4 for RTX. The parameter is valid
    only if RtxUsed=@ref RTX_TRUE.
    */
    T_HMH_ParaU16 FramingType;
    /** Padding Bytes per DTU of LP1 RTX Framing.
    Valid values are listed in table 9-3/G.998.4 for RTX. The parameter is valid
    only if RtxUsed=@ref RTX_TRUE.
    */
    T_HMH_ParaU16 V;
    /** FEC Codewords per DTU of LP1 RTX Framing.
    Valid values are listed in table 9-3/G.998.4 for RTX. The parameter is valid
    only if RtxUsed=@ref RTX_TRUE.
    */
    T_HMH_ParaU16 Q;
    /** RTX Queue Length in DTUs of RTX Function.
    Valid values are listed in table 9-3/G.998.4 for RTX. The parameter is valid
    only if RtxUsed=@ref RTX_TRUE.
    */
    T_HMH_ParaU16 Qtx;
    /** Look-Back Value for RRC Codeword Evaluation of RTX Function.
    Valid values are listed in table 9-3/G.998.4 for RTX. The parameter is valid
    only if RtxUsed=@ref RTX_TRUE.
    */
    T_HMH_ParaU16 Lb;
} T_IPD_AckRtxFrameDataTxGet;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/** @addtogroup _MSG_CMD_RTX_FRAME_DATA_RX_GET_ CMD_RTX_Frame_Data_Rx_Get
 *  @{
 */

/** Message ID for CMD_RTX_Frame_Data_Rx_Get. */
#define IPD_CMD_RTX_FRAME_DATA_RX_GET 0x0327u

/** Message properties for CMD_RTX_Frame_Data_Rx_Get. */
#define IPD_CMD_RTX_FRAME_DATA_RX_GET_EXTEND (IPD_CMD_RTX_FRAME_DATA_RX_GET | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_SHOWTIME | PROP_FAIL)

/** Requests G.INP retransmission specific framing parameters for the upstream
    direction.

    @note
    At CPE the message is applicable in VDSL and ADSL.
    At CO the message is applicable in VDSL only.
*/
typedef struct
{
   /** Number of bytes to be read. */
   T_HMH_ParaU16 NumRead;
} T_IPD_CmdRtxFrameDataRxGet;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/** @addtogroup _MSG_ACK_RTX_FRAME_DATA_RX_GET_ ACK_RTX_Frame_Data_Rx_Get
 *  @{
 */

/** Message ID for ACK_RTX_Frame_Data_Rx_Get. */
#define IPD_ACK_RTX_FRAME_DATA_RX_GET 0x0327u

/** Delivers retransmission specific framing parameters and other status
   parameters for the receive direction, as requested by CMD_RTX_Frame_Data_Rx_Get.
   They are always associated with bearer channel 0. In addition, the usual framing
   parameters are to be retrieved with @ref _MSG_CMD_VDSL2_FRAME_DATA_RX_GET_ .
 */
typedef struct
{
   /** Retransmission Used "RTX_USED".

   Information whether G.inp retransmission is used. \n
   (Section 7.5.1.38 of G.997.1 Amd1 (2009))
   - @ref RTX_TRUE
   - @ref RTX_FALSE_FORBIDDEN
   - @ref RTX_FALSE_NO_CO_SUPPORT
   - @ref RTX_FALSE_NO_CPE_SUPPORT
   - @ref RTX_FALSE_NO_CO_CPE_SUPPORT
   */
   T_HMH_ParaU16 RtxUsed;
   /** Framing Type of LP1 RTX Framing.
   Valid values are listed in table 9-3/G.998.4 for RTX. The parameter is valid
   only if RtxUsed=@ref RTX_TRUE for Rx direction.
   */
   T_HMH_ParaU16 FramingType;
   /** Padding Bytes per DTU of LP1 RTX Framing.
   Valid values are listed in table 9-3/G.998.4 for RTX. The parameter is valid
   only if RtxUsed=@ref RTX_TRUE for Rx direction.
   */
   T_HMH_ParaU16 V;
   /** FEC Codewords per DTU of LP1 RTX Framing.
   Valid values are listed in table 9-3/G.998.4 for RTX. The parameter is valid
   only if RtxUsed=@ref RTX_TRUE for Rx direction.
   */
   T_HMH_ParaU16 Q;
   /** RTX Queue Length in DTUs of RTX Function.
   Valid values are listed in table 9-3/G.998.4 for RTX. The parameter is valid
   only if RtxUsed=@ref RTX_TRUE for Rx direction.
   */
   T_HMH_ParaU16 Qtx;
   /** Look-Back Value for RRC Codeword Evaluation of RTX Function.
   Valid values are listed in table 9-3/G.998.4 for RTX. The parameter is valid
   only if RtxUsed=@ref RTX_TRUE for Rx direction.
   */
   T_HMH_ParaU16 Lb;
   /** RTX Receive Queue Length in DTUs.
   The parameter is valid only if RtxUsed=@ref RTX_TRUE for Rx direction.
   */
   T_HMH_ParaU16 Qrx;
} T_IPD_AckRtxFrameDataRxGet;

/** @} */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_SYSTEM_IF_MODIFY_ CMD_System_IF_Modify
 *  @{
 */

/** Message ID for CMD_System_IF_Modify . */
#define IPD_CMD_SYSTEM_IF_MODIFY 0x9101u

/** Message properties for CMD_System_IF_Modify . */
#define IPD_CMD_SYSTEM_IF_MODIFY_EXTEND (IPD_CMD_SYSTEM_IF_MODIFY | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_HW_CONFIG)


/** SgmiiConfig: SGMII Interface Mode.
    - 0: 1 Gbit/s
    - 1: 2.5 GBit/s
    - Default Value: 1
*/
#define IPD_9101_SGMII_SPEED_MASK 0x0001u
/** Bit offset of IPD_9101_SGMII_SPEED_MASK. */
#define IPD_9101_SGMII_SPEED_POS 0

/** IfOptions: ICB Activation.
    This flag activates the inter chip bonding (ICB) interface at the 1st device
    in a bonding configuration. Note that ICB is the default mode in case pin-
    strapping is selected to BTCFG=BOND (2nd device in bonding system); but ICB
    must be set explicitely for the 1st device.

    - @ref VNX_ENABLE (=ICB active)
    - @ref VNX_DISABLE (=ICB not active)
    - Default Value: @ref VNX_DISABLE
*/
#define IPD_9101_ICB_ENABLE_MASK 0x0001u
/** Bit offset of IPD_9101_ICB_ENABLE_MASK. */
#define IPD_9101_ICB_ENABLE_POS 0


/** RgmiiConfig: Tx Delay.
    Tx Delay in steps of 0.5ns from 0 to 3ns.

    - Resolution: 0.5 ns
    - Range: 0 to 3ns
    - Min. Value: 0D
    - Max. Value: 6D
    - Default Value: 0D
*/
#define IPD_9101_RGMII_DELAY_TX_MASK 0xFF00u
/** Bit offset of IPD_9101_RGMII_DELAY_TX_MASK. */
#define IPD_9101_RGMII_DELAY_TX_POS 8

/** RgmiiConfig: Rx Delay.
    Rx Delay in steps of 0.5ns from 0 to 3ns.

    - Resolution: 0.5 ns
    - Range: 0 to 3ns
    - Min. Value: 0D
    - Max. Value: 6D
    - Default Value: 0D
*/
#define IPD_9101_RGMII_DELAY_RX_MASK 0x00FFu
/** Bit offset of IPD_9101_RGMII_DELAY_RX_MASK. */
#define IPD_9101_RGMII_DELAY_RX_POS 0


/** The command is used to modify default settings of the system interface. */
typedef struct
{
    /** System Interface Mode.
    Overwrites the default (boot mode dependent) selection of system interface type.
    Also used to disable the system interface if required (e.g while changing the
    setting of the SERDES PLL (see @ref _MSG_CMD_HW_CONFIG_SET_, @ref Clkin2).

    - @ref SYSIF_OFF
    - @ref SYSIF_PCIE
    - @ref SYSIF_SGMII
    - @ref SYSIF_RGMII
    - Default Value: @ref SYSIF_PCIE
    */
    T_HMH_ParaU16 SysIfMode;
    /** SGMII Configuration.
    Bitmap, description starting at @ref IPD_9101_SGMII_SPEED_MASK.
    */
    T_HMH_ParaU16 SgmiiConfig;
    /** Interface Options.
    Bitmap, description starting at @ref IPD_9101_ICB_ENABLE_MASK.
    */
    T_HMH_ParaU16 IfOptions;
    /** RMII Configuration.
    Allows to change the default setting of the Programmable Clock Delay Unit (PCDU)
    for the RGMII interface. Used to accomodate PCB signal delays. This Parameter
    must only be changed while the interface is off!
    Bitmap, description starting at @ref IPD_9101_RGMII_DELAY_TX_MASK.
    */
    T_HMH_ParaU16 RgmiiConfig;
} T_IPD_CmdSystemIfModify;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_SYSTEM_IF_MODIFY_ ACK_System_IF_Modify
 *  @{
 */

/** Message ID for ACK_System_IF_Modify . */
#define IPD_ACK_SYSTEM_IF_MODIFY 0x9101u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_XMII_MODIFY_ CMD_XMII_Modify
 *  @{
 */

/** Message ID for CMD_XMII_Modify . */
#define IPD_CMD_XMII_MODIFY 0x9100u

/** Message properties for CMD_XMII_Modify . */
#define IPD_CMD_XMII_MODIFY_EXTEND (IPD_CMD_XMII_MODIFY | PROP_VDSL | PROP_ADSL | PROP_V3_X | PROP_IDLE)

/** The command is used to modify the default settings of the XMII interface.
@note
The xMII interfaces are always operating in full-duplex mode at highest
possible speed (1GBit/s for GMII, SGMII, LGMII, 100 MBit/s for SSSMII); the modem
essentially acts a transparent MAC, it does not perfom MAC address comparison
and it does not discard frames with corrupt FCS. All other MAC tasks are
supported, i.e. Preamble and Start-Of-Frame Delimiter insertion/removal,
FCS check and Clause30 performance monitoring, PAUSE frame generation in
egress direction (towards link-layer device) for MAC-to-MAC backpressure.
*/
typedef struct
{
   /** System Interface Selector. */
    T_IPD_SysIfSel tSysIfSel;
    /** Reserved (padding)*/
    T_HMH_ParaU16 Res;
    /** XMII Setup for the Interface. */
    T_IPD_CmdXmiiModifySingle tXmiiConfig;
} T_IPD_CmdXmiiModify;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_XMII_MODIFY_ ACK_XMII_Modify
 *  @{
 */

/** Message ID for ACK_XMII_Modify . */
#define IPD_ACK_XMII_MODIFY 0x9100u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_ETHERNET_FRAME_CONFIGURE_ CMD_Ethernet_Frame_Configure
 *  @{
 */

/** Message ID for CMD_Ethernet_Frame_Configure. */
#define IPD_CMD_ETHERNET_FRAME_CONFIGURE 0x9103u

/** Message properties for CMD_Ethernet_Frame_Configure. */
#define IPD_CMD_ETHERNET_FRAME_CONFIGURE_EXTEND (IPD_CMD_ETHERNET_FRAME_CONFIGURE | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_IDLE)
   
/** Action: Short Packet Removal.
    Controls how Ethernet packets which are too short (<64 bytes) are treated. 
    - @ref VNX_ENABLE; short packets are discarded
    - @ref VNX_DISABLE; short packets are forwarded
    - Default Value: @ref VNX_ENABLE
*/
#define IPD_9103_SHORT_PACKET_REMOVAL_MASK 0x8000u
/** Action: Bit offset of IPD_9103_SHORT_PACKET_REMOVAL_MASK.  */
#define IPD_9103_SHORT_PACKET_REMOVAL_POS 15
/** Action: FCS Removal of Ethernet FCS in Rx direction.
Values:
- @ref VNX_DISABLE : The Ethernet FCS remains in place when the packet is 
                     forwarded towards the network processor.
- @ref VNX_ENABLE :  The Ethernet FCS is removed before the frame is 
                     forwarded towards the network processor.
- Default Value: @ref VNX_ENABLE

@note
The FCS Check (if enabled by @ref IPD_9103_FCS_CHECK_RX_MASK) including
discard of packets with wrong CRC is always done before the "FCS Removal Rx" action.
*/
#define IPD_9103_FCS_REMOVAL_RX_MASK 0x1000u
/** Action: Bit offset of IPD_9103_FCS_REMOVAL_RX_MASK.  */
#define IPD_9103_FCS_REMOVAL_RX_POS 12
/** Action: FCS Check.
 Selects if the 32-bit Ethernet FCS is evaluated for the last fragment of each
 Ethernet PDU. If enabled, then PDUs with CRC errors will be discarded.
 Values:
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_ENABLE
*/
#define IPD_9103_FCS_CHECK_RX_MASK 0x0200u
/** Action: Bit offset of IPD_9103_FCS_CHECK_RX_MASK.  */
#define IPD_9103_FCS_CHECK_RX_POS 9
/** Action: Crc32Append: Appending a CRC-32.
    - @ref VNX_ENABLE : An Ethernet FCS is appended before the frame is 
                        forwarded to the TPS-TC.
    - @ref VNX_DISABLE : The Entire PDU is treated as payload for TPS-TC 
                         and no further processing is applied.
    - Default Value: @ref VNX_ENABLE
*/
#define IPD_9103_ADD_CRC32_TX_MASK 0x0040u
/** Action: Bit offset of IPD_9103_ADD_CRC32_TX_MASK.  */
#define IPD_9103_ADD_CRC32_TX_POS 6
/** Action: VLAN Tag Removal.
Enables/disables if a VLAN tag for packets received through the system interface
is removed before packets are passed to TPS-TC.
- @ref VNX_ENABLE
- @ref VNX_DISABLE
- Default Value: @ref VNX_DISABLE
*/
#define IPD_9103_VLAN_REMOVAL_TX_MASK 0x0008u
/** Action: Bit offset of IPD_9103_VLAN_REMOVAL_TX_MASK.  */
#define IPD_9103_VLAN_REMOVAL_TX_POS 3
/** Action: FCS Removal Tx.
    FCS Removal of Ethernet FCS in Tx direction (towards line).
    (Effective only if AAL5 is not active, see below! ) \n
    Values:
    - @ref VNX_DISABLE : The Ethernet FCS remains in place and is forwarded 
                         to the TPS-TC.
    - @ref VNX_ENABLE : The Ethernet FCS is removed before the frame is 
                        forwarded to the TPS-TC.
    - Default Value: @ref VNX_DISABLE
*/
#define IPD_9103_FCS_REMOVAL_TX_MASK 0x0001
/** Action: Bit offset of IPD_9103_FCS_REMOVAL_TX_MASK.  */
#define IPD_9103_FCS_REMOVAL_TX_POS 0

/** The message configures Ethernet properties like MAC address of the device,
the allowed ethernet frame sizes for each bearer and the Ethernet FCS handling.
The MAC address is needed in the FW as "MAC source address" for OAM PDUs not
built by the host like PAUSE frames (in contrary to the OAM PDUs inserted by
the host IF which get this address from the host before insertion).
The configurable maximum frame length defines the limit, starting at which
frames are treated as "too long" and are counted accordingly or are
discarded.) \n
Background: VLAN tags. For standard ethernet frames, "without" :1518, tagged (simple):1522, tagged(stacked): >1522 .
*/
typedef struct
{
    /** MAC Address Octets.
    (see description above)
    */
    T_HMH_MacAddr MacAddr;
     /** Max Frame Size of Stream 0.
    Maximum number of octets in an Ethernet frame of non-preemptive stream 0.
    - Min. Value: 64D
    - Max. Value: 1670D
    - Default Value: 1670D
    @note
    The limitation of 1670 Bytes is a system limit of current GRX versions. 
    
    */
    T_HMH_ParaU16 MaxFrameSize0;
    /** Max Frame Size of Stream 1 (VDSL/ADSL only).
    Maximum number of octets in an Ethernet frame of preemptive stream 1.
    - Min. Value: 64D
    - Max. Value: 1670D
    - Default Value: 1670D
    */
    T_HMH_ParaU16 MaxFrameSize1;
    /** Action.
    Defines processing actions for Ethernet packets (e.g. wrt FCS and VLAN tag) 
    for both directions. Bitmap, definition starting at @ref IPD_9103_FCS_REMOVAL_RX_MASK.
    */
    T_HMH_ParaU16 Action;
} T_IPD_CmdEthernetFrameConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_ETHERNET_FRAME_CONFIGURE_ ACK_Ethernet_Frame_Configure
 *  @{
 */

/** Message ID for ACK_Ethernet_Frame_Configure . */
#define IPD_ACK_ETHERNET_FRAME_CONFIGURE 0x9103u

/** @} */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_VLAN_CONFIGURE_ CMD_VLAN_Configure
 *  @{
 */

/** Message ID for CMD_VLAN_Configure . */
#define IPD_CMD_VLAN_CONFIGURE 0x9108u

/** Message properties for CMD_VLAN_Configure . */
#define IPD_CMD_VLAN_CONFIGURE_EXTEND (IPD_CMD_VLAN_CONFIGURE | PROP_VDSL | PROP_ADSL | PROP_V3_X | PROP_IDLE)

/** The command is used to configure VLAN related settings.

@note
The message is not applicable with LGMII IF!
*/
typedef struct
{
    /** Selector.
    Selector for various system interface and stream combinations. If the system
    interface  has not been configured for use with VLAN based classification,
    the message has no effect (with @ref _MSG_CMD_SYSTEM_IF_INIT_ (ClassMode=2)). */
    T_IPD_SysIfStreamSel tSelector;
    /** Reserved (padding)*/
    T_HMH_ParaU16 Res;
    /** VLAN Setup for the Interface. */
    T_IPD_CmdVlanConfigureSingle tVlanConfig;
 } T_IPD_CmdVlanConfigure;

 /** @} */

 /*==============================================================================*/
 /*===================== Command border =========================================*/
 /*==============================================================================*/
 /** @addtogroup _MSG_ACK_VLAN_CONFIGURE_ ACK_VLAN_Configure
 *  @{
 */

/** Message ID for ACK_VLAN_Configure . */
#define IPD_ACK_VLAN_CONFIGURE 0x9108u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_CLAUSE30_STATS_LINE_GET_ CMD_Clause30_Stats_Line_Get
 *  @{
 */

/** Message ID for CMD_Clause30_Stats_Line_Get.  */
#define IPD_CMD_CLAUSE30_STATS_LINE_GET 0x1301u

/** Message properties for CMD_Clause30_Stats_Line_Get.  */
#define IPD_CMD_CLAUSE30_STATS_LINE_GET_EXTEND (IPD_CMD_CLAUSE30_STATS_LINE_GET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_SHOWTIME | PROP_FAIL)

/** Requests performance counter values for the xDSL side as specified in clause
   30 of IEEE 802.3ae */
typedef struct
{
   /** Number of bytes to be read starting from the "Offset" provided in the message header.
       All counters are 4-byte counters.
   - Min. Value: 8D
   - Max. Value: 60D
   */
   T_HMH_ParaU16 NumRead;
   /** Stream Selector. */
   T_HMH_StreamSel tSelector;
} T_IPD_CmdClause30StatsLineGet;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_CLAUSE30_STATS_LINE_GET_ ACK_Clause30_Stats_Line_Get
 *  @{
 */

/** Message ID for ACK_Clause30_Stats_Line_Get.  */
#define IPD_ACK_CLAUSE30_STATS_LINE_GET 0x1301u

/** Delivers the clause 30 counter values. All counters are non-resettable wrap-around
    counters. For a description of the individual counters see IEEE 802.3 clause 30.
 */
typedef struct
{
    /** Stream Selector. */
    T_HMH_StreamSel tSelector;
    /** Reserved (padding) */
    T_HMH_ParaU16 Res;
    /** Reserved (padding) */
    T_HMH_ParaU32 Res2;
    /** Set of Line side EFM counters according to IEEE 802.3 clause 30 */
    T_IPD_Cl30CountSingle tCl30LineStats;
} T_IPD_AckClause30StatsLineGet;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_CLAUSE30_STATS_SYS_GET_ CMD_Clause30_Stats_Sys_Get
 *  @{
 */

/** Message ID for CMD_Clause30_Stats_Sys_Get.  */
#define IPD_CMD_CLAUSE30_STATS_SYS_GET 0x1302u

/** Message properties for CMD_Clause30_Stats_Sys_Get.  */
#define IPD_CMD_CLAUSE30_STATS_SYS_GET_EXTEND (IPD_CMD_CLAUSE30_STATS_SYS_GET | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_SHOWTIME | PROP_FAIL)

/** Requests performance counter values for the system interface side as
   specified in clause 30 of IEEE 802.3ae. */
typedef struct
{
    /** Number of bytes to be read starting from the "Offset" provided in the message header.
        All counters are 4-byte or 8-byte counters.
    - Min. Value: 8D
    - Max. Value: 60D
    */
    T_HMH_ParaU16 NumRead;
    /** Stream Selector. */
    T_HMH_StreamSel tSelector;
} T_IPD_CmdClause30StatsSysGet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_CLAUSE30_STATS_SYS_GET_ ACK_Clause30_Stats_Sys_Get
 *  @{
 */

/** Message ID for ACK_Clause30_Stats_Sys_Get.  */
#define IPD_ACK_CLAUSE30_STATS_SYS_GET 0x1302u

/** Delivers the clause 30 counter values. All counters are non-resettable wrap-around
    counters. For a description of the individual counters see IEEE 802.3 clause 30.
 */
typedef struct
{
    /** Stream Selector. */
    T_HMH_StreamSel tSelector;
    /** Reserved (padding) */
    T_HMH_ParaU16 Res;
    /** Reserved (padding) */
    T_HMH_ParaU32 Res2;
    /** Set of EFM counters for the system interface side according to IEEE 802.3
    clause 30. */
    T_IPD_Cl30CountSingle tCl30SysStats;

} T_IPD_AckClause30StatsSysGet;

/** @} */


/*==============================================================================*/
/*======================Test Loops IPTC ========================================*/
/*==============================================================================*/

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_SYSTEM_IF_INGRESS_LOOP_CONTROL_ CMD_System_IF_Ingress_Loop_Control
 *  @{
 */

/** Message ID for CMD_System_IF_Ingress_Loop_Control . */
#define IPD_CMD_SYSTEM_IF_INGRESS_LOOP_CONTROL 0x9107u

/** Message properties for CMD_System_IF_Ingress_Loop_Control . */
#define IPD_CMD_SYSTEM_IF_INGRESS_LOOP_CONTROL_EXTEND (IPD_CMD_SYSTEM_IF_INGRESS_LOOP_CONTROL | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_SHOWTIME )

/** The message is used to set up a loop within the TPS-TC at the system interface
    (Gamma interface) to loop transmitter data coming from the network processor back.
*/
typedef struct
{
    /** Control .
    This parameter defines if the loop shall be enabled/disabled.
    - @ref VNX_NO_LOOP; Disables the loop
    - @ref VNX_LOOP_NT; Enables the loop from transmitter to receiver in
         non-transparent mode for
         Tx (= no data forwarded to the line) and Rx (=no data from the line are
         forwarded to the system interface). \n

    */
   T_HMH_ParaU16 Control;
} T_IPD_CmdSystemIfIngressLoopControl;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_SYSTEM_IF_INGRESS_LOOP_CONTROL_ ACK_System_IF_Ingress_Loop_Control
 *  @{
 */

/** Message ID for ACK_System_IF_Ingress_Loop_Control . */
#define IPD_ACK_SYSTEM_IF_INGRESS_LOOP_CONTROL 0x9107u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_SYSTEM_IF_EGRESS_LOOP_CONTROL_ CMD_System_IF_Egress_Loop_Control
 *  @{
 */

/** Message ID for CMD_System_IF_Egress_Loop_Control . */
#define IPD_CMD_SYSTEM_IF_EGRESS_LOOP_CONTROL 0x9109u

/** Message properties for CMD_System_IF_Egress_Loop_Control . */
#define IPD_CMD_SYSTEM_IF_EGRESS_LOOP_CONTROL_EXTEND (IPD_CMD_SYSTEM_IF_EGRESS_LOOP_CONTROL | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_SHOWTIME )

/** The message is used to set up a loop within the TPS-TC at the system
    interface (Gamma interface) to loop receiver data coming from the line back. 
    It is effective for all streams/bearers.

    The loop is non-transparent for Rx (= data from the line are not forwarded
    to the system interface) and non-transparent for Tx (= only looped-back data
    are forwarded to the line but no data from the network processor).
*/
typedef struct
{
    /** Control.
    - @ref VNX_NO_LOOP; 
    - @ref VNX_LOOP_NT; 
    */
    T_HMH_ParaU16 Control;
} T_IPD_CmdSystemIfEgressLoopControl;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_SYSTEM_IF_EGRESS_LOOP_CONTROL_ ACK_System_IF_Egress_Loop_Control
 *  @{
 */

/** Message ID for ACK_System_IF_Egress_Loop_Control . */
#define IPD_ACK_SYSTEM_IF_EGRESS_LOOP_CONTROL 0x9109u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */



/*==============================================================================*/
/*=====================  Group border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */









/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/** @addtogroup _MSG_CMD_AAL5_VCC_CONFIGURE_ CMD_AAL5_VCC_Configure
 *  @{
 */

/** Message ID for CMD_AAL5_VCC_Configure. */
#define IPD_CMD_AAL5_VCC_CONFIGURE 0x9117u

/** Message properties for CMD_AAL5_VCC_Configure. */
#define IPD_CMD_AAL5_VCC_CONFIGURE_EXTEND (IPD_CMD_AAL5_VCC_CONFIGURE | PROP_ADSL | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** The command configures the VCCs (VPI/VCI). They are the possible segmentation
   forwarding destinations in transit direction (=US)and reassembly sources for
   receive direction (=DS). Up to @ref SAR_MAX_NUM_VCC entries can be defined.
   The VLAN table must be with @ref _MSG_CMD_AAL5_VLAN_CONFIGURE_
   is connected to a VCC.
*/
typedef struct
{
   /** Number of VCC's.
      - Min. Value: 0D
      - Max. Value: @ref SAR_MAX_NUM_VCC
      - Default Value: 1D
   */
   T_HMH_ParaU16 NumVcc;
   /** Reserved (padding) */
   T_HMH_ParaU16 Res;
   /** VCC Entries.
   The first entry in the table is the default VC.

   */
   T_IPD_VccEntry tVcc[SAR_MAX_NUM_VCC];
} T_IPD_CmdAal5VccConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_AAL5_VCC_CONFIGURE_ ACK_AAL5_VCC_Configure
 *  @{
 */

/** Message ID for ACK_AAL5_VCC_Configure. */
#define IPD_ACK_AAL5_VCC_CONFIGURE 0x9117u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_AAL5_VCC_LIST_ CMD_AAL5_VCC_List
 *  @{
 */

/** Message ID for CMD_AAL5_VCC_List. */
#define IPD_CMD_AAL5_VCC_LIST 0x1117u

/** Message properties for CMD_AAL5_VCC_List. */
#define IPD_CMD_AAL5_VCC_LIST_EXTEND (IPD_CMD_AAL5_VCC_LIST | PROP_ADSL | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** The message reads back the list of configured VCCs. */
typedef struct
{
   /** Number of bytes to be read. */
   T_HMH_ParaU16 NumRead;
} T_IPD_CmdAal5VccList;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_AAL5_VCC_LIST_ ACK_AAL5_VCC_List
 *  @{
 */

/** Message ID for ACK_AAL5_VCC_List. */
#define IPD_ACK_AAL5_VCC_LIST 0x1117u


/** Delivers the list of configured VCCs. */
typedef struct
{
   /** Number of VCC's.
      - Min. Value: 0D
      - Max. Value: @ref SAR_MAX_NUM_VCC
   */
   T_HMH_ParaU16 NumVcc;
   /** Reserved (padding) */
   T_HMH_ParaU16 Res;
   /** VCC Entries */
   T_IPD_VccEntry tVcc[SAR_MAX_NUM_VCC];
} T_IPD_AckAal5VccList;

/** @} */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/** @addtogroup _MSG_CMD_AAL5_VLAN_CONFIGURE_ CMD_AAL5_Vlan_Configure
 *  @{
 */

/** Message ID for CMD_AAL5_Vlan_Configure. */
#define IPD_CMD_AAL5_VLAN_CONFIGURE 0x9118u

/** Message properties for CMD_AAL5_Vlan_Configure. */
#define IPD_CMD_AAL5_VLAN_CONFIGURE_EXTEND (IPD_CMD_AAL5_VLAN_CONFIGURE | PROP_ADSL | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** The command writes the VLAN table. It contains VLAN tags to be inserted 
    in Rx direction for VCs which are configured to insert it (with @ref _MSG_CMD_AAL5_VCC_CONFIGURE_, 
    @ref IPD_AAL5_VCC_VLAN_INSERT_RX_MASK). 
*/
typedef struct
{
   /** Number of VLAN Entries.
      - Min. Value: 0D
      - Max. Value: SAR_MAX_NUM_VCC
      - Default Value: 0D
   */
   T_HMH_ParaU16 NumVlan;
   /** Reserved (padding) */
   T_HMH_ParaU16 Res;
   /** VLAN Tag Entries */
   T_IPD_VlanEntry tVlan[SAR_MAX_NUM_VCC];
} T_IPD_CmdAal5VlanConfigure;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_AAL5_VLAN_CONFIGURE_ ACK_AAL5_Vlan_Configure
 *  @{
 */

/** Message ID for ACK_AAL5_Vlan_Configure . */
#define IPD_ACK_AAL5_VLAN_CONFIGURE 0x9118u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_AAL5_VLAN_LIST_ CMD_AAL5_Vlan_List
 *  @{
 */

/** Message ID for CMD_AAL5_Vlan_List. */
#define IPD_CMD_AAL5_VLAN_LIST 0x1118u

/** Message properties for CMD_AAL5_Vlan_List. */
#define IPD_CMD_AAL5_VLAN_LIST_EXTEND (IPD_CMD_AAL5_VLAN_LIST | PROP_ADSL | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** Requests the list of configured VLAN tags. */
typedef struct
{
   /** Number of bytes to be read. */
   T_HMH_ParaU16 NumRead;
} T_IPD_CmdAal5VlanList;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_AAL5_VLAN_LIST_ ACK_AAL5_Vlan_List
 *  @{
 */

/** Message ID for ACK_AAL5_Vlan_List. */
#define IPD_ACK_AAL5_VLAN_LIST 0x1118u


/** Reports the list of configured VLAN tags. */
typedef struct
{
   /** Number of VLAN Entries.
      - Min. Value: 0D
      - Max. Value: SAR_MAX_NUM_VCC
   */
   T_HMH_ParaU16 NumVlan;
   /** Reserved (padding) */
   T_HMH_ParaU16 Res;
   /** VLAN Entries */
   T_IPD_VlanEntry tVlan[SAR_MAX_NUM_VCC];
} T_IPD_AckAal5VlanList;

/** @} */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/** @addtogroup _MSG_CMD_AAL5_QUEUE_CONFIGURE_ CMD_AAL5_Queue_Configure
 *  @{
 */

/** Message ID for CMD_AAL5_Queue_Configure. */
#define IPD_CMD_AAL5_QUEUE_CONFIGURE 0x9116u

/** Message properties for CMD_AAL5_Queue_Configure. */
#define IPD_CMD_AAL5_QUEUE_CONFIGURE_EXTEND (IPD_CMD_AAL5_QUEUE_CONFIGURE | PROP_ADSL | PROP_XTU_R | PROP_V6_X | PROP_IDLE)

/** The command writes the QoS queue table. It contains the QoS property for each queue. 
*/
typedef struct
{
   /** Number of Queues.
      - Min. Value: 0D
      - Max. Value: SAR_MAX_NUM_QOS_QUEUES
      - Default Value: 0D
   */
   T_HMH_ParaU16 NumQid;
   /** Reserved (padding) */
   T_HMH_ParaU16 Res;
   /** QoS Queue Entries  */
   T_IPD_QidEntry tQid[SAR_MAX_NUM_QOS_QUEUES];
} T_IPD_CmdAal5QueueConfigure;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_AAL5_QUEUE_CONFIGURE_ ACK_AAL5_Queue_Configure
 *  @{
 */

/** Message ID for ACK_AAL5_Queue_Configure . */
#define IPD_ACK_AAL5_QUEUE_CONFIGURE 0x9116u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_AAL5_QUEUE_LIST_ CMD_AAL5_Queue_List
 *  @{
 */

/** Message ID for CMD_AAL5_Queue_List. */
#define IPD_CMD_AAL5_QUEUE_LIST 0x1116u

/** Message properties for CMD_AAL5_Queue_List. */
#define IPD_CMD_AAL5_QUEUE_LIST_EXTEND (IPD_CMD_AAL5_QUEUE_LIST | PROP_ADSL | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** Requests the list of configured QoS queues. */
typedef struct
{
   /** Number of bytes to be read. */
   T_HMH_ParaU16 NumRead;
} T_IPD_CmdAal5QueueList;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_AAL5_QUEUE_LIST_ ACK_AAL5_Queue_List
 *  @{
 */

/** Message ID for ACK_AAL5_Queue_List. */
#define IPD_ACK_AAL5_QUEUE_LIST 0x1116u


/** Reports the list of configured QoS queues. */
typedef struct
{
   /** Number of Qos Queue Entries.
      - Min. Value: 0D
      - Max. Value: @ref SAR_MAX_NUM_QOS_QUEUES
   */
   T_HMH_ParaU16 NumQosQueues;
   /** Reserved (padding). */
   T_HMH_ParaU16 Res;
   /** Qos Queue Entries. */
   T_IPD_QidEntry tQid[SAR_MAX_NUM_QOS_QUEUES];
} T_IPD_AckAal5QueueList;

/** @} */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_AAL5_SEGMENTATION_STATS_GET_ CMD_AAL5_Segmentation_Stats_Get
 *  @{
 */

/** Message ID for CMD_AAL5_Segmentation_Stats_Get.  */
#define IPD_CMD_AAL5_SEGMENTATION_STATS_GET 0x1303u

/** Message properties for CMD_AAL5_Segmentation_Stats_Get. */
#define IPD_CMD_AAL5_SEGMENTATION_STATS_GET_EXTEND (IPD_CMD_AAL5_SEGMENTATION_STATS_GET | PROP_ADSL | PROP_XTU_R | PROP_V6_X | PROP_SHOWTIME)

/** Requests near-end performance counter values for AAL5 segmentation
   statistics. They are collected per line. The counters increment during
   showtime only and are reset at 'power on' only.

   @note
   AAL5 is a bearer channel property; since used in single bearer configurations only,
   the counters are "per line".
 */
typedef struct
{
   /** Number of bytes to be read. */
   T_HMH_ParaU16 NumRead;
} T_IPD_CmdAal5SegmentationStatsGet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_AAL5_SEGMENTATION_STATS_GET_ ACK_AAL5_Segmentation_Stats_Get
 *  @{
 */

/** Message ID for ACK_AAL5_Segmentation_Stats_Get.  */
#define IPD_ACK_AAL5_SEGMENTATION_STATS_GET 0x1303u

/** Provides the requested near-end counter values for AAL5 segmentation statistics. */
typedef struct
{
   /** Counter: ETH Frames Rx for Segmentation in VCCx.
   Number of received Ethernet frames to be segmented for VCCx. Array of counters,
   each value corresponds to one VPI/VC entry "x"  in the segmentation VCC table
   (described in @ref _MSG_CMD_AAL5_VCC_LIST_).

   @note
   The sequence of VCCs is according to @ref _MSG_ACK_AAL5_VCC_LIST_.
   */
   T_HMH_ParaU32 SegMacVcc[SAR_MAX_NUM_VCC];
   /** Counter: ATM Cells in VCCx.
   Number of ATM cells transmitted in VCCx. Array of counters,
   each value corresponds to one VPI/VC entry "x"  in the segmentation VCC table
   (described in @ref _MSG_CMD_AAL5_VCC_LIST_).
   @note
   The sequence of VCCs is according to @ref _MSG_ACK_AAL5_VCC_LIST_.
   */
   T_HMH_ParaU32 SegAtmVcc[SAR_MAX_NUM_VCC];
} T_IPD_AckAal5SegmentationStatsGet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_AAL5_REASSEMBLY_STATS1_GET_ CMD_AAL5_Reassembly_Stats1_Get
 *  @{
 */

/** Message ID for CMD_AAL5_Reassembly_Stats1_Get.  */
#define IPD_CMD_AAL5_REASSEMBLY_STATS1_GET 0x1304u

/** Message properties for CMD_AAL5_Reassembly_Stats1_Get. */
#define IPD_CMD_AAL5_REASSEMBLY_STATS1_GET_EXTEND (IPD_CMD_AAL5_REASSEMBLY_STATS1_GET | PROP_ADSL | PROP_XTU_R | PROP_V6_X | PROP_SHOWTIME)

/** Requests performance counter values for AAL5 reassembly statistics. They
are collected per line. The counters increment during showtime only and are
reset at 'power on' only.

   @note
   AAL5 is a bearer channel property; since used in single bearer configurations only,
   the counters are "per line".
 */
typedef struct
{
   /** Number of bytes to be read. */
   T_HMH_ParaU16 NumRead;
} T_IPD_CmdAal5ReassemblyStats1Get;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_AAL5_REASSEMBLY_STATS1_GET_ ACK_AAL5_Reassembly_Stats1_Get
 *  @{
 */

/** Message ID for ACK_AAL5_Reassembly_Stats1_Get.  */
#define IPD_ACK_AAL5_REASSEMBLY_STATS1_GET 0x1304u

/** Reports performance counter values for AAL5 reassembly statistics. */
typedef struct
{
   /** Counter: PDU drop due to invalid LLC.
   Number of dropped CPCS-PUD's due to invalid or unsupported LLC header.
   */
   T_HMH_ParaU32 ReaPduLlcInvalid;
   /** Counter: CRC Error in VCCx.
   Number of mismatches in calculated and received CRC of VPI/VCI No. "x".
   Array of counters, each value corresponds to one VCC entry.

   @note
   The sequence of counters is according to @ref _MSG_ACK_AAL5_VCC_LIST_.
   */
   T_HMH_ParaU32 ReaCrcVcc[SAR_MAX_NUM_VCC];
   /** Counter: Reassembled ETH Frames Tx in VCCx.
   Number of transmitted reassembled Ethernet frames of VPI/VCI No. "x".
   Array of counters, each value corresponds to one VCC entry.

   @note
   The sequence of counters is according to @ref _MSG_ACK_AAL5_VCC_LIST_.
   */
   T_HMH_ParaU32 ReaMacVcc[SAR_MAX_NUM_VCC];
} T_IPD_AckAal5ReassemblyStats1Get;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* These Avinax counters fit for bridged PDU's only, whereas in RIGEL we do support
   both routed and brigded PDUs. 
   If needed we could define separat counters for invalid length/length mismatch for all 
   different protocol types and also distinguish between IPv4 and IPv6.  
   (EoA, IPv4oA, IPv6oA, IPv4oPPPoA, IPv6oPPPoA),   
*/   
/** @addtogroup _MSG_CMD_AAL5_REASSEMBLY_STATS2_GET_ CMD_AAL5_Reassembly_Stats2_Get
 *  @{
 */

/** Message ID for CMD_AAL5_Reassembly_Stats2_Get.  */
#define IPD_CMD_AAL5_REASSEMBLY_STATS2_GET 0x1305u

/** Message properties for CMD_AAL5_Reassembly_Stats2_Get.
    @since
    For AAL5 Step 2: VINAX-M starting from FS2.2M (FW 13.2.x.y.z.18 with x>=7).
*/
#define IPD_CMD_AAL5_REASSEMBLY_STATS2_GET_EXTEND (IPD_CMD_AAL5_REASSEMBLY_STATS2_GET | PROP_ADSL | PROP_V3_X | PROP_SHOWTIME)

/** Requests performance counter values for AAL5 reassembly statistics. They
are collected per line. The counters increment during showtime only and are
reset at 'power on' only.


   @note
   AAL5 is a bearer channel property; since used in single bearer configurations only,
   the counters are "per line".
 */
typedef struct
{
   /** Number of bytes to be read. */
   T_HMH_ParaU16 NumRead;
} T_IPD_CmdAal5ReassemblyStats2Get;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_AAL5_REASSEMBLY_STATS2_GET_ ACK_AAL5_Reassembly_Stats2_Get
 *  @{
 */

/** Message ID for ACK_AAL5_Reassembly_Stats2_Get.  */
#define IPD_ACK_AAL5_REASSEMBLY_STATS2_GET 0x1305u

/** Acknowledgement to @ref _MSG_CMD_AAL5_REASSEMBLY_STATS2_GET_ . Provides the
   performance counter values for AAL5 reassembly statistics. */
typedef struct
{
   /** Counter: ETH Frame Length Errors for VCCx.
   Number of received frames of invalid length (Frame is either too long or short)
   from VPI/VCI No. "x".
   Array of counters, each value corresponds to one VCC entry.

   @note
   The sequence of counters is according to @ref _MSG_ACK_AAL5_VCC_LIST_.
   */
   T_HMH_ParaU32 ReaInvalidLenVcc[SAR_MAX_NUM_VCC];
   /** Counter: ETH Frame Rx Length Mismatch for VCCx.
   Number of mismatches in received length and length field of VPI/VCI.
   Array of counters, each value corresponds to one VCC entry.

   @note
   The sequence of counters is according to @ref _MSG_ACK_AAL5_VCC_LIST_.
   */
   T_HMH_ParaU32 ReaLenVcc[SAR_MAX_NUM_VCC];
} T_IPD_AckAal5ReassemblyStats2Get;

/** @} */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_PAF_STATS_GET_ CMD_PAF_Stats_Get
 *  @{
 */

/** Message ID for CMD_PAF_Stats_Get.  */
#define IPD_CMD_PAF_STATS_GET 0x133Cu

/** Message properties for CMD_PAF_Stats_Get.  */
#define IPD_CMD_PAF_STATS_GET_EXTEND (IPD_CMD_PAF_STATS_GET | PROP_FAST | PROP_VDSL | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** The message is used at a bonding capable device to request the PAF performance 
    counter values for EFM bonding defined in clause 45 of IEEE 802.3.
    
    The counters are reset on read. In case of overflow the corresponding counter
    is held at its maximum value.
    */
typedef struct
{
  /** Number of bytes to be read starting from the "Offset" provided in the
      message header. */
   T_HMH_ParaU16 NumRead;
} T_IPD_CmdPafStatsGet;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_PAF_STATS_GET_ ACK_PAF_Stats_Get
 *  @{
 */

/** Message ID for ACK_PAF_Stats_Get.  */
#define IPD_ACK_PAF_STATS_GET 0x133Cu

/** Delivers the PAF bonding counter values. The counters are reset on read.
    In the case of overflow the corresponding counter is held at its maximum value.
 */
typedef struct
{
    /** 10P/2B PAF RX Error (VDSL only).
    Value of a 16-bit counter that contains the number of fragments that have
    been received with RxErr asserted.
    See IEEE 802.3 chapter 45.2.3.29 (Register 3.66)
    */
    T_HMH_ParaU32 PafRxErrors;
    /** 10P/2B PAF Small Fragments.
    Value of a 16-bit counter that contains the number of small fragments.
    See IEEE 802.3 chapter 45.2.3.30 (Register 3.67)
    */
    T_HMH_ParaU32 PafSmallFrags;
    /** 10P/2B PAF Large Fragments.
    Value of a 16-bit counter that contains the number of large fragments
    See IEEE 802.3 chapter 45.2.3.31 (Register 3.68)
    */
    T_HMH_ParaU32 PafLargeFrags;
    /** 10P/2B PAF Overflow.
    Value of a 16-bit counter that contains the number of fragments that have
    been received across the gamma interface which would have caused the receive
    buffer to overflow.
    See IEEE 802.3 chapter 45.2.3.32 (Register 3.69)
    */
    T_HMH_ParaU32 PafOverflow;
    /** 10P/2B PAF Bad Fragment.
    Value of a 16-bit counter that contains the number of bad fragments that have
    been received across the gamma interface.
    See IEEE 802.3 chapter 45.2.3.33 (Register 3.70)
    */
    T_HMH_ParaU32 PafBadFrags;
    /** 10P/2B PAF Lost Fragment.
    Value of a 16-bit counter that contains the number of gaps in the sequence of
    fragments that have been received across the gamma interface.
    See IEEE 802.3 chapter 45.2.3.34 (Register 3.71)
    */
    T_HMH_ParaU32 PafLostFrags;
    /** 10P/2B PAF Lost Start of Fragment.
    Value of a 16-bit counter that contains the number of missing start of
    fragment indicators expected by the frame assembly function.
    See IEEE 802.3 chapter 45.2.3.35 (Register 3.72)
    */
    T_HMH_ParaU32 PafLostFragStarts;
    /** 10P/2B PAF Lost End of Fragment.
    Value of a 16-bit counter that contains the number of missing end of fragment
    indicators expected by the frame assembly function.
    See IEEE 802.3 chapter 45.2.3.36 (Register 3.73)
    */
    T_HMH_ParaU32 PafLostFragEnds;
} T_IPD_AckPafStatsGet;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_DBG_PAF_STATS_GET_ CMD_DBG_PAF_Stats_Get
 *  @{
 */

/** Message ID for CMD_DBG_PAF_Stats_Get.  */
#define IPD_CMD_DBG_PAF_STATS_GET 0x3321u

/** Message properties for CMD_DBG_PAF_Stats_Get.  */
#define IPD_CMD_DBG_PAF_STATS_GET_EXTEND (IPD_CMD_DBG_PAF_STATS_GET | PROP_FAST | PROP_VDSL | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** It requests some non-standard EFM bonding counter values from a bonding 
    capable device. 
*/
typedef struct
{
  /** Number of bytes to be read starting from the "Offset" provided in the
      message header. */
   T_HMH_ParaU16 NumRead;
} T_IPD_CmdDbgPafStatsGet;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_DBG_PAF_STATS_GET_ ACK_DBG_PAF_Stats_Get
 *  @{
 */

/** Message ID for ACK_DBG_PAF_Stats_Get.  */
#define IPD_ACK_DBG_PAF_STATS_GET 0x3321u

/** Delivers PAF debug bonding counter values. All counters are non-resettable
    wrap-around counters.
 */
typedef struct
{
   /** PAF Frame.
   32-Bit counter containing the number of reassembled Ethernet frames
   (transmitted towards the system interface).
   */
   T_HMH_ParaU32 PafFrame;
   /** Good Fragments.
   32-Bit counter containing the number of good fragments received in the
   bonding group.
   */
   T_HMH_ParaU32 PafGoodFrags;
   /** Link0 Fragments.
   32-Bit counter containing the number of fragments received on Link0 (Master device).
   */
   T_HMH_ParaU32 Link0Frags;
   /** Link1 Fragments.
   32-Bit counter containing the number of fragments received on Link1 (Slave device).
   */
   T_HMH_ParaU32 Link1Frags;

} T_IPD_AckDbgPafStatsGet;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_PAF_CONFIGURE_ CMD_PAF_Configure
 *  @{
 */

/** Message ID for CMD_PAF_Configure.  */
#define IPD_CMD_PAF_CONFIGURE 0x9162u

/** Message properties for CMD_PAF_Configure.  */
#define IPD_CMD_PAF_CONFIGURE_EXTEND (IPD_CMD_PAF_CONFIGURE | PROP_FAST | PROP_VDSL | PROP_XTU_R | PROP_V6_X | PROP_IDLE )

/** Configures PAF related parameters in a bonding capable modem. */
typedef struct
{
   /** PAF Fragment Size in transmit direction in bytes.

   - Min. Value: 64D
   - Max. Value: 512D
   */
   T_HMH_ParaU16 PafFragSizeTx;
} T_IPD_CmdPafConfigure;

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_PAF_CONFIGURE_ ACK_PAF_Configure
 *  @{
 */

/** Message ID for ACK_PAF_Configure.  */
#define IPD_ACK_PAF_CONFIGURE 0x9162u

/** @} */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_TX_ERROR_CONTROL_ CMD_Tx_Error_Control
 *  @{
 */

/** Message ID for CMD_Tx_Error_Control.  */
#define IPD_CMD_TX_ERROR_CONTROL 0x8913u

/** Message properties for CMD_Tx_Error_Control. */
#define IPD_CMD_TX_ERROR_CONTROL_EXTEND (IPD_CMD_TX_ERROR_CONTROL | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** ErrorSel: RMC TX Error ("RMC", G.FAST only).
    Corrupt Reed-Solomon encoded RMC FEC CWs in transmit direction. A configurable 
    number (ErrorNum) or the continous mode can be selected.

    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
    */
#define IPD_8913_RMC_DTU_ERR_MASK 0x0200u
/** Bit offset of IPD_8913_RMC_DTU_ERR_MASK.  */
#define IPD_8913_RMC_DTU_ERR_POS 9

/** ErrorSel: RTX RX ACK ("RTX_RX_ACK").
    RTX RX is a receive function, here the transmitted response is modified:
    Each received RX DTU in G.INP retransmission mode is indicated towards the
    sender as being correct by sending an "ACK" (even if it s not true). A
    configurable number (ErrorNum) of DTUs or the continous mode can be selected.

    "RTX_RX_ACK" and "RTX_RX_NACK" must not be enabled together but exlusively only!

    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE

    @note
    QtxRounds parameter does not have a meaning for this error type.
    */
#define IPD_8913_RTX_RX_ACK_ERR_MASK 0x0100u
/** Bit offset of IPD_8913_RTX_RX_ACK_ERR_MASK.  */
#define IPD_8913_RTX_RX_ACK_ERR_POS 8
/** ErrorSel: RTX RX NACK ("RTX_RX_NACK").
    RTX RX is a receive function, here the transmitted response is modified:
    Each received RX DTU in G.INP retransmission mode is indicated towards the
    sender as being wrong by sending a "NACK". A configurable number (ErrorNum) of
    DTUs or the continous mode can be selected.

    "RTX_RX_NACK" and "RTX_RX_ACK" must not be enabled together but exlusively only!

    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE

    @note
    QtxRounds parameter does not have a meaning for this error type.
    */
#define IPD_8913_RTX_RX_NACK_ERR_MASK 0x0080u
/** Bit offset of IPD_8913_RTX_RX_NACK_ERR_MASK.  */
#define IPD_8913_RTX_RX_NACK_ERR_POS 7
/** ErrorSel: RTX TX DTU Error ("RTX").
    DTU error in transmit direction in G.INP retransmission mode.

    - VDSL/ADSL (ADSL-CO only):
      A configurable number (ErrorNum) of DTUs in the range from 1 to Qtx <=63 will
      be corrupted, starting from DTU number 0 (related to numbering in Qtx buffer).
      In addition it can be configured (QtxRounds) that also the retransmitted DTUs
      are corrupted in one or several Qtx rounds.
    - G.FAST:
      A configurable number (ErrorNum) of symbols with errored DTU starts in the range
      from 0 to 480 will be corrupted. (see also example at parameter RepTime.)

    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE

    @note
    The actual Qtx value can be read in VDSL/ADSL in Showtime with @ref _MSG_CMD_RTX_FRAME_DATA_TX_GET_.
    (In G.FAST Qtx is no framing parameter and has a different meaning.)
    */
#define IPD_8913_RTX_DTU_ERR_MASK 0x0040u
/** Bit offset of IPD_8913_RTX_DTU_ERR_MASK.  */
#define IPD_8913_RTX_DTU_ERR_POS 6
/** ErrorSel: Idle Cell Payload Error ("BE").For ATM-TC only!
    Bit error in the payload of ATM IDLE cells.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE

    @note
    The BE and the HEC error have to be used exclusively. If set together, only
    HEC is effective. The reason is that a user cell is not forwarded and an
    Idle cell can not be identified if a HEC error is detected.
    */
#define IPD_8913_TXERR_BE_MASK 0x0020u
/** Bit offset of IPD_8913_TXERR_BE_MASK.  */
#define IPD_8913_TXERR_BE_POS 5
/** ErrorSel: HEC Error.For ATM-TC only!
    Bit error in ATM cell header.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE

    @note
    The HEC and the BE error have to be used exclusively. If set together, only
    HEC is effective. The reason is that a user cell is not forwarded and an
    Idle cell can not be identified if a HEC error is detected.
    */
#define IPD_8913_TXERR_HEC_MASK 0x0010u
/** Bit offset of IPD_8913_TXERR_HEC_MASK.  */
#define IPD_8913_TXERR_HEC_POS 4
/** ErrorSel: No TX signal ("SYNC"; VDSL/ADSL only).
    Synchronization symbol suppressed for RDI defect generation.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
    */
#define IPD_8913_TXERR_SYNC_MASK 0x0008u
/** Bit offset of IPD_8913_TXERR_SYNC_MASK.  */
#define IPD_8913_TXERR_SYNC_POS 3

/** ErrorSel: No TX signal ("POW").
    Suppress full power in transmit direction to generate los-fe defect.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
    */
#define IPD_8913_TXERR_POW_MASK 0x0004u
/** Bit offset of IPD_8913_TXERR_POW_MASK.  */
#define IPD_8913_TXERR_POW_POS 2

/** ErrorSel: RS OH.
    Error in Reed-Solomon codeword overhead bytes.
    Corruption refers to the latency path which contains bearer channel BC0.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
    */
#define IPD_8913_TXERR_RSOH_MASK 0x0002u
/** Bit offset of IPD_8913_TXERR_RSOH_MASK.  */
#define IPD_8913_TXERR_RSOH_POS 1

/** ErrorSel: CRC (VDSL/ADSL in IFEC mode only.)
    Framer CRC corrupted.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
    */
#define IPD_8913_TXERR_CRC_MASK 0x0001u
/** Bit offset of IPD_8913_TXERR_CRC_MASK.  */
#define IPD_8913_TXERR_CRC_POS 0

/* Values of (Error Generation) "Mode" parameter  */
/**  STOP "Continuous mode" */
#define IPD_8913_CONT_MODE_STOP 0
/**  START "Continuous mode"  */
#define IPD_8913_CONT_MODE_START 1
/**  START "Number mode" */
#define IPD_8913_NUM_MODE_START 2


/** Generates errors of different kind in downstream direction. There are 2
    modes:
     -# "Number mode" where a configurable number of errors is inserted. This is
         applicable for CRC, HEC, RS, BE, PCRC and RTX errors. When Showtime is left,
         error insertion terminates. (It does not continue after reinitialization
         without again triggering it.)
     -# "Continuous Mode" where errors are inserted until explicitly instructed
        to stop. This remains necessary also after exiting Showtime, otherwise
        failure insertion will continue after re-entering Showtime.
        Applicable for CRC, HEC, BE, PCRC, RS, SYNC, POW, RTX_RX_ACK, RTX_RX_NACK errors.

    @note
    If sent outside Showtime state the message overwrites previous settings for
    the same error type.
    - A "Number" request for an error type is cleared by sending another
      request with Number=zero.
    - A "Continuous mode" START request for an error type is cleared by
      sending a "Continuous mode" STOP request.

    The setting becomes effective immediately with Showtime entry (for TPS-TC
    errors with transmitting data).

    If sent during Showtime the behaviour is as follows.
    -# Triggering a "Number" error request before a previous "number" error request
       for the same error type was finished terminates the old request and starts
       the new one.
    -# Triggering a "Continuous" error request before a previous "number" error
       request for the same error type was finished terminates the old request and
       starts the new one.
    -# A "Number" error request during a "continuous" error mode for
       the same error type will be ignored.
    -# Triggering a new "Continuous" error request for an error type which is
       already in "continuous" mode does not change the situation (ongoing).

*/
typedef struct
{
    /** Error Selection.
    Bitmask, description starting at @ref IPD_8913_TXERR_BE_MASK.
    More than 1 error can be set if the action to be triggered for them is of
    the same kind.

    @note
    For example, error insertion for 3 different error types can be started at
    the same time by one message with Mode= @ref IPD_8913_CONT_MODE_START.
    Later on, they can be stopped either together by one message with
    Mode= @ref IPD_8913_CONT_MODE_STOP or one after the other with separate
    messages.
    */
    T_HMH_ParaU16 ErrorSel;
    /** Error generation mode.
    - @ref IPD_8913_CONT_MODE_STOP
    - @ref IPD_8913_CONT_MODE_START
    - @ref IPD_8913_NUM_MODE_START
    */
    T_HMH_ParaU16 Mode;
    /** Number of Errors.
    Number of errors to be inserted. Only valid for Mode = @ref IPD_8913_NUM_MODE_START !
    - Min. Value: 0D
    - Max. Value: 2exp14 - 1
    - Default Value: 0D
    */
    T_HMH_ParaU16 ErrorNum;
    /** Number of Qtx Rounds. (For test "RTX" Tx only!)
    (CO: RTX in DS; CPE: RTX in US)
    Only valid for Mode = @ref IPD_8913_NUM_MODE_START!

    - VDSL/ADSL:
      Number of Qtx rounds for which also the to be retransmitted DTUs (as configured
      with ErrorNum) will be corrupted.
    - G.FAST:
      Number of times of ErrorNum repetitions (see example at parameter RepTime).

    Range (all modes):
    - Min. Value: 0D
    - Max. Value: 1000D
    - Default Value: 0D

    @note
    Example for VDSL: ErrorNum=3 and QtxRounds=2 results in:
    DTU#0, DTU#1, DTU#2 are corrupt, when being retransmitted these DTUs are
    are also corrupt (DTU#0r1, DTU#1r1, DTU#2r1) and again when being retransmitted
    the 2nd time (DTU#0r2, DTU#1r2, DTU#2r2). At the 3rd time the retransmitted
    DTUs are not corrupted anymore.
    */
    T_HMH_ParaU16 QtxRounds;
    /** Repetition Time (G.FAST only; For test "RTX" Tx only!).
    (CO: RTX in DS; CPE: RTX in US)
    Only valid for Mode = @ref IPD_8913_NUM_MODE_START !

    Number of repetitions for which also the to be retransmitted DTUs in symbols (as configured
    with ErrorNum) will be corrupted.
    - Min. Value: Mf; (23D or 36D)
    - Max. Value: 480D; (10ms IAT REIN if Mf=36, m=10)
    - Default Value: 480D

    @note
    Example: ErrorNum=3, QtxRounds=2, RepTime=36 and LfSymbIndex=0 results in:
    DTU starts of symbols #0, #1, #2 are corrupted every 36th symbol for 3 times (so 9 corrupt symbols overall)
    starting with logical frame symbol index 0.
    */
    T_HMH_ParaU16 RepTime;
    /** Logical Frame Symbol Index (G.FAST only; For test "RTX" Tx only!).
    (CO: RTX in DS; CPE: RTX in US)
    Only valid for Mode = @ref IPD_8913_NUM_MODE_START !

    Logical frame symbol index where the corruption shall start from.
    - Min. Value: 0D
    - Max. Value: (Mtx-1); (Mtx: The number of Tx symbol periods in a TDD frame)
    - Special Value: FFH; Randomly
    - Default Value: FFH
    */
    T_HMH_ParaU16 LfSymbIndex;
} T_IPD_CmdTxErrorControl;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_TX_ERROR_CONTROL_ ACK_Tx_Error_Control
 *  @{
 */

/** Message ID for ACK_Tx_Error_Control.  */
#define IPD_ACK_TX_ERROR_CONTROL 0x8913u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_DBG_FAST_DTU_SYNC_TEST_CONTROL_ CMD_DBG_FAST_Dtu_Sync_Test_Control
 *  @{
 */

/** Message ID for CMD_DBG_FAST_Dtu_Sync_Test_Control.  */
#define IPD_CMD_DBG_FAST_DTU_SYNC_TEST_CONTROL 0xB3EFu

/** Message properties for CMD_DBG_FAST_Dtu_Sync_Test_Control.  */
#define IPD_CMD_DBG_FAST_DTU_SYNC_TEST_CONTROL_EXTEND (IPD_CMD_DBG_FAST_DTU_SYNC_TEST_CONTROL | PROP_FAST | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_SHOWTIME )

/** CorruptType: "Out of range". 
    One DTU sync value (NB) will be overwritten with a value outside the possible range, 
    (which is DTU size dependent). The corrupted NB value must fulfil the condition
    ("DTU size in bytes(=Q*NFEC)" -1) < NB <= 0xFFF.
    */
#define IPD_B3EF_CORRUPT_OUTRANGE 1
/** CorruptType: "In range, by offset". 
    One DTU sync value will be overwritten with a value inside the possible 
    range which is corrupted by a configurable value "CorruptOffset" (see below).
*/
#define IPD_B3EF_CORRUPT_INRANGE 2

/** The message corrupts temporarily one sent DTU sync value "NB" (in RMC message) 
    for the transmit direction. This is used for a DTU sync test of the 
    far-end receiver wrt. recovery of DTU boundaries.
    */
    typedef struct
{
    /** Corruption Type.
    - @ref IPD_B3EF_CORRUPT_OUTRANGE
    - @ref IPD_B3EF_CORRUPT_INRANGE
    - Default value: @ref IPD_B3EF_CORRUPT_INRANGE
    */
    T_HMH_ParaU16 CorruptType;
    /** Corruption Offset.
    The offset by which the actual NB value is to be corrupted if still inside the 
    possible valid range. Otherwise the boundary value of the possible range is used:
    
    NB_corrupted = Min(Max(0,("actual NB" + CorruptOffset)), ("DTU size in bytes(=Q*NFEC)" -1))

    - Min. Value: -4079 
    - Max. Value: +4079
    - 0 is excluded, no valid value.
    - Default value: 20 
    */
    T_HMH_ParaS16 CorruptOffset;
    
} T_IPD_CmdDbgFastDtuSyncTestControl;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_DBG_FAST_DTU_SYNC_TEST_CONTROL_ ACK_DBG_FAST_Dtu_Sync_Test_Control
 *  @{
 */

/** Message ID for ACK_DBG_FAST_Dtu_Sync_Test_Control.  */
#define IPD_ACK_DBG_FAST_DTU_SYNC_TEST_CONTROL 0xB3EFu

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_CMD_TRAFFIC_CONTROL_ CMD_Traffic_Control
 *  @{
 */

/** Message ID for CMD_Traffic_Control.  */
#define IPD_CMD_TRAFFIC_CONTROL 0x8108u

/** Message properties for CMD_Traffic_Control.  */
#define IPD_CMD_TRAFFIC_CONTROL_EXTEND (IPD_CMD_TRAFFIC_CONTROL | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_SHOWTIME)

/** The message starts/stops the datapath traffic during Showtime. 
    "Traffic start" is explicitely required after each Showtime entry.
    Additionally both "traffic stop" and "traffic start" could be applied 
    later on during Showtime for debug/test purposes.

    @note
    -# Supported since FW w.5.x.y.z.a.
    -# The message to explicitely start data traffic was introduced to also 
       support FLM/LGM which are using DCDPv2 vs. GRX with a common DSL FW.
*/
typedef struct
{
    /** Rx Traffic Control.
    Enables/Disables Rx data traffic.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
    */
    T_HMH_ParaU16 RxControl;
    /** Reserved (for future Tx Traffic Control).
    - Default Value: @ref VNX_DISABLE
    */
    T_HMH_ParaU16 Res;
} T_IPD_CmdTrafficControl;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MSG_ACK_TRAFFIC_CONTROL_ ACK_Traffic_Control
 *  @{
 */

/** Message ID for ACK_Traffic_Control.  */
#define IPD_ACK_TRAFFIC_CONTROL 0x8108u

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup MSG_CMD_DATA_PATH_CONFIGURE CMD_Data_Path_Configure
 *  @{
 */

/** Message ID for CMD_Data_Path_Configure. */
#define IPD_CMD_DATA_PATH_CONFIGURE 0x8107u

/** Message properties for CMD_Data_Path_Configure. */
#define IPD_CMD_DATA_PATH_CONFIGURE_EXTEND (IPD_CMD_DATA_PATH_CONFIGURE | PROP_FAST | PROP_VDSL | PROP_ADSL | PROP_XTU_O | PROP_XTU_R | PROP_V6_X | PROP_ALL)

/** The message configures data path related settings. */
typedef struct
{
    /** Sub-Interface ID. Sub-interface (logical interface) ID allocated when the
    VRX TC driver registers a sub-interface with Datapath Manager Library (DPM).
    The value might change with a retrain of the line.
    */
    T_HMH_ParaU16 Subif;

} T_IPD_CmdDataPathConfigure;

/** @} */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/** @addtogroup MSG_ACK_DATA_PATH_CONFIGURE ACK_Data_Path_Configure
 *  @ {
 */

/** Message ID for ACK_Data_Path_Configure. */
#define IPD_ACK_DATA_PATH_CONFIGURE 0x8107u

/** @} */

/* Mark: #ifndef MTK_TARGET_DSL_API */

#endif /* IPD_HOST_MESSAGES_P0_H */

