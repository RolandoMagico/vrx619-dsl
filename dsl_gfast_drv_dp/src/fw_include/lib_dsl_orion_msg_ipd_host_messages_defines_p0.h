/******************************************************************************

         Copyright (c) 2016 - 2018 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

******************************************************************************/
#ifndef IPD_HOST_MESSAGES_DEFINES_P0_H
#define IPD_HOST_MESSAGES_DEFINES_P0_H

#include "lib_dsl_orion_msg_hmh_host_messages_defines_p0.h"

/*==============================================================================*/
/*===================== Group border =========================================*/
/*==============================================================================*/

/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */


/*==============================================================================*/
/** @addtogroup _T_IPD_SYSIFSEL_DEF_  Selector T_IPD_SysIfSel
 *  @{
 */

/** Selector for System Interfaces.
    List of values starting at @ref IPD_SYS_IF_0 */
typedef T_HMH_ParaSel T_IPD_SysIfSel;

/* Values for T_IPD_SysIfSel */
/** System Interface "0" (Default). */
#define   IPD_SYS_IF_0  0
/** System Interface "1". */
#define   IPD_SYS_IF_1  1
#define   IPD_SYS_IF_SIZE  2

/** @} */  /* _T_IPD_SYSIFSEL_DEF_ */

/*==============================================================================*/
/** @addtogroup _T_IPD_SYSIF_SINGLE_DEF_  Struct T_IPD_SysIfInitSingle
 *  @{
 */

/*===============  System IF Modes RIGEL ============*/
/** "OFF": This system interface is not operational. Related pads are configured 
as input with internal pull resistors.
*/
#define SYSIF_OFF 0
/** PCIe Interface */
#define SYSIF_PCIE 1
/** SGMII Interface  */
#define SYSIF_SGMII 2
/** RGMII Interface  */
#define SYSIF_RGMII 3

/** @} */  /* _T_IPD_SYSIF_SINGLE_DEF_ */


/*==============================================================================*/
/** @addtogroup _CMD_XMII_MODIFY_SINGLE_DEF_  Structs for xMII Modify commands
 *  @{
 */

/** Crc32Append: Appending a CRC-32 in Stream 0
    - @ref VNX_ENABLE : For Ingress (towards line), the Ethernet FCS is appended
    before the frame is forwarded to the TPS-TC.
    - @ref VNX_DISABLE : Entire PDU is treated as payload for TPS-TC and no
    further processing is applied.
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_9100_ADD_CRC32_STR0_MASK 0x0001u
/** Crc32Append: bit offset of HMH_9100_ADD_CRC32_STR0_MASK.  */
#define HMH_9100_ADD_CRC32_STR0_POS 0

/** Crc32Append: Appending a CRC-32 in Stream 1
    - @ref VNX_ENABLE : For Ingress (towards line), the Ethernet FCS is appended
    before the frame is forwarded to the TPS-TC.
    - @ref VNX_DISABLE : Entire PDU is treated as payload for TPS-TC and no
    further processing is applied.
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_9100_ADD_CRC32_STR1_MASK 0x0002u
/** Crc32Append: bit offset of HMH_9100_ADD_CRC32_STR1_MASK.  */
#define HMH_9100_ADD_CRC32_STR1_POS 1

/** Crc32Append: Appending a CRC-32 in Stream 2
    - @ref VNX_ENABLE : For Ingress (towards line), the Ethernet FCS is appended
    before the frame is forwarded to the TPS-TC.
    - @ref VNX_DISABLE : Entire PDU is treated as payload for TPS-TC and no
    further processing is applied.
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_9100_ADD_CRC32_STR2_MASK 0x0004u
/** Crc32Append: bit offset of HMH_9100_ADD_CRC32_STR2_MASK.  */
#define HMH_9100_ADD_CRC32_STR2_POS 2

/** Options: Prevent FCS removal if resulting in slightly short packets.
    FCS removal is suppressed (not done) even when the "FcsRemoval" parameter is
    enabled if the PDU size would otherwise result in short packets of 60-63 bytes.
   (There is no supression of FCS removal for shorter packets of less than 60 bytes.)
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
  */
#define IPD_9100_SUPPRESS_FCS_REMOVAL_MASK  0x0001u
 /** Options: bit offset of IPD_9100_SUPPRESS_FCS_REMOVAL_MASK.  */
#define IPD_9100_SUPPRESS_FCS_REMOVAL_POS  0

/** Configuration parameters for command CMD_XMII_Modify */
typedef struct
{
    /** US FCS Check Type.
    Selects the upstream CRC type to be evaluated for the last fragment of each
    Ethernet PDU. If not matching the "RX_ER" signal (System-IF) is asserted.
    Types are:
    - 0:  CRC16_TC; 16-Bit 64o/65o-TC layer CRC
    - 1:  CRC32_ETH; 32-bit Ethernet FCS
    - Default Value: 0D

    @note
    -# In any case, the CRC-32 is counted with Clause30 counter "frame_check_sequence_errors".
    PDUs are never discarded.
    -# "RX_ER_SOURCE" is available for SGMII, GMII, SSSMII interfaces
     */
    T_HMH_ParaU16 FcsType;
    /** FCS Removal of Ethernet FCS.
    (Effective only if AAL5 is not active, see below! ) \n
    Values:
    - @ref VNX_DISABLE : For Ingress (towards line), the Ethernet FCS remains in
      place and is forwarded to the TPS-TC.
    - @ref VNX_ENABLE : For Ingress (towards line), the Ethernet FCS is removed
      before the frame is forwarded to the TPS-TC.
    - Default Value: @ref VNX_DISABLE
    \n

    If AAL5 is active, meaning enabled and a flavour where it becomes effective
    is selected (ADSL/ATM only), this parameter has no effect because the feature
    becomes a VC property, configured with @ref _MSG_CMD_AAL5_VCC_CONFIGURE_,
    (Bit @ref IPD_AAL5_VCC_FCS_REMOVAL_TX_MASK).
     */
    T_HMH_ParaU16 FcsRemoval;
    /** Options.
    Bitmap for configuring various operating options. Description starting at
    @ref IPD_9100_SUPPRESS_FCS_REMOVAL_MASK.
    */
    T_HMH_ParaU16 Options;
    /** SSSMII Clock Mode (Only valid for SSSMII).
    Clock mode selection for the SSSMII system interface as either clock master
    or slave. The setting is related to the hardware configuration at board level.
    If configured as clock master, the ref out and sync out clocks are output,
    otherwise the corresponding output pins are disabled.
    - 1: CLK_MASTER, Clock source is on-chip PLL (125MHz).
    - 0: CLK_SLAVE, Clock source is clock pin (TXCLK0, TXSYNC0).
    - Default Value: 0D
    */
    T_HMH_ParaU16 SssmiiClockMode;
     /** SGMII Clock Output Enable (Only valid for SGMII).
     Activates the 625MHz clock output for SGMII TX (signals RXCLKP/RXCLKN);
     for SGMII link partners with built-in clock recovery, an explicit clock
     is not needed.
    - @ref VNX_DISABLE
    - @ref VNX_ENABLE
    - Default Value: @ref VNX_DISABLE
    */
    T_HMH_ParaU16 SgmiiClockOut;
     /** PLLB Clock Input Selection.
     Selection ("BISEL") between 35.328 MHz and 25.0 MHz clock as input for PLLB.
    - 1: CLKIN2, Clock source is CLKIN2 (25.0 MHz).
    - 0: CLKIN3, Clock source is CLKIN3 (35.328 MHz).
    - Default Value: 0D
    */
    T_HMH_ParaU16 PllbClockIn;
    /** TC Mode.
    - 0: MAC Mode; (currently for SGMII only)
    - 1: Virtual Phy Mode
    - Default Value: 1D
    */
    T_HMH_ParaU16 TcMode;
    /** Auto-Negotiation.
    Controls the autonegotiation mode.
    - @ref VNX_DISABLE
    - 1: SGMII Autonegotiation Mode ON
    - 2: 1000X Autonegotiation Mode ON
    - Default Value: @ref VNX_DISABLE
    */
    T_HMH_ParaU16 AutoNeg;
    /** Crc32Append: Appending a CRC-32 to each Ethernet packet.
    (Effective only if AAL5 is not active, see below!) \n
    If enabled, each PDU is postpended towards the line with a
    CRC-32 (Ethernet FCS), calculated over the entire PDU length, before the
    PDU is forwarded to the TPS-TC processing.
    Configurable per stream. Bitmap parameter, description starting at
    @ref HMH_9100_ADD_CRC32_STR0_MASK. \n

    If AAL5 is active, meaning enabled and a flavour where it becomes effective
    is selected (ADSL/ATM only), this parameter has no effect because the feature
    becomes a VC property, configured with @ref _MSG_CMD_AAL5_VCC_CONFIGURE_,
    (Bit @ref IPD_AAL5_VCC_FCS_ADD_TX_MASK).
    */
    T_HMH_ParaU16 Crc32Append;
   /** SGMII Output Amplitude.
    Modifies the SGMII Tx level, which might be required depending on the link-partner.
    - Min. Value: 0H (Low)
    - Max. Value: FH (Maximum amplitude)
    - Default Value: 7H
    */
    T_HMH_ParaU16 SgmiiOutAmplitude;
   /** RX_ER Signal Usage.
    Selects if the RX_ER signal is used (standard) or not to indicate an FCS error
    (Ethernet FCS or 64/65 TC FCS) to the xMII system interface.
    - @ref VNX_DISABLE
    - @ref VNX_ENABLE
    - Default Value: @ref VNX_ENABLE
    */
    T_HMH_ParaU16 RxErrUsage;
 } T_IPD_CmdXmiiModifySingle;

/** @} */  /* _CMD_XMII_MODIFY_SINGLE_DEF_ */




/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _T_IPD_SYSIFSTREAMSEL_DEF_  Selector T_IPD_SysIfStreamSel
 *  @{
 */

/** Selector for command CMD_VLAN_Configure, determining what the following
parameters are valid for.
List of values starting at @ref IPD_SEL_IF0_STR0
*/
typedef T_HMH_ParaSel T_IPD_SysIfStreamSel;
/* Values for T_IPD_SysIfStreamSel */
/** System Interface 0 with Stream 0
    (Non pre-empted stream in bearer channel 0 (BC0)), Default */
#define   IPD_SEL_IF0_STR0  0
/** System Interface 0 with Stream 1
    (Non pre-empted stream in bearer channel 1 (BC1)) */
#define   IPD_SEL_IF0_STR1  1
/** System Interface 0 with Stream 2
    (Pre-empted stream in any bearer channel) */
#define   IPD_SEL_IF0_STR2  2
/** System Interface 1 with Stream 0
    (Non pre-empted stream in bearer channel 0 (BC0)) */
#define   IPD_SEL_IF1_STR0  3
/** System Interface 1 with Stream 1
    (Non pre-empted stream in bearer channel 1 (BC1)) */
#define   IPD_SEL_IF1_STR1  4
/** System Interface 1 with Stream 2
    (Pre-empted stream in any bearer channel) */
#define   IPD_SEL_IF1_STR2  5
#define   IPD_SEL_IFSTR_SIZE  6

/** @} */  /* _T_IPD_SYSIFSTREAMSEL_DEF_ */

/*==============================================================================*/
/** @addtogroup _T_IPD_CMDVLANCONFIGURESINGLE_DEF_  Struct T_IPD_CmdVlanConfigureSingle
 *  @{
 */

/** Configuration parameters for command CMD_VLAN_Configure */
typedef struct
{
    /** Base VLAN ID.
    See description of parameter VlanIdSubfield. This parameter must be
    identical for all ports assigned to one system interface.
    - Default Value: 0D
    */
    T_HMH_ParaU16 BaseVlanId;

    /** VLAN ID Subfield.
    The 12Bit VLAN_ID which is mapped to the DSL port and bearer for which this
    message is sent, is constructed as \n
    VLAN_ID = BaseVlanId + VlanIdSubfield.  \n
    - Min. Value: 0D
    - Max. Value: 151D
    - Default Value: 0D

    @note
    Example: This message is sent to DSL-Port 3 for system interface 0 with
    stream 0; BaseVlanId = 290; VlanIdSubfield = 13. \n
    As a consequence, the non pre-empted TPS-TC-link on 1st latency path of
    DSL-Port 3 is assigned to VLAN-ID 303 (all number decimal in this example).
    */
    T_HMH_ParaU16 VlanIdSubfield;
    /** VLAN ID Offset.
    The parameter defines the position of the first octet of the VLAN-ID after
    start of packet; for a regular Ethernet frame, the outer VLAN tag starts at
    the 12th octet with the tag identifier 0x8100. Thus the Default Value is 12.
    Note that the tag identifer is part of the classification process and checked
    by the modem. Only if a valid tag identifier is found, the subsequent
    12-Bit VLAN ID is analyzed according to the value of the Base VLAN ID.
    If no valid tag identifier is present, the packet is discarded.  This
    setting is global for the entire device and must not be different among system
    interfaces.
    - Min. Value: 0D
    - Max. Value: 255D
    - Default Value: 12D
    */
    T_HMH_ParaU16 VlanIdOffset;
    /** VLAN Tag Removal.
    Enables/disables if the VLAN tag for packets received through the system interface
    is removed before packets are passed to TPS-TC.
    This parameter must be identical for all ports assigned to one system interface.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE

    \n
    If AAL5 is active, meaning enabled and a flavour where it is effective
    is selected (ADSL/ATM only), this parameter has no effect because it becomes
    a VC property, configured with @ref _MSG_CMD_AAL5_VCC_CONFIGURE_,
    (Bit IPD_AAL5_VCC_VLAN_REMOVAL_TX_MASK).
     */
    T_HMH_ParaU16 VlanRemoval;
} T_IPD_CmdVlanConfigureSingle;

/** @} */  /* _T_IPD_CMDVLANCONFIGURESINGLE_DEF_ */


/*==============================================================================*/


/*==============================================================================*/
/** @addtogroup _TC_STATS_DEF_  TC Counter Structure Definitions
 *  @{
 */

/** Set of EFM counters according to IEEE 802.3 clause 30 */
typedef struct
{
   /** aFramesTransmittedOK. */
   T_HMH_ParaU32 aFramesTransmittedOK;
   /** aFramesReceivedOK. */
   T_HMH_ParaU32 aFramesReceivedOK;
   /** aFrameCheckSequenceErrors. */
   T_HMH_ParaU32 aFrameCheckSequenceErrors;
   /** aAlignmentErrors. */
   T_HMH_ParaU32 aAlignmentErrors;
   /** aOctetsTransmittedOK, 64-Bit-Counter. */
   T_HMH_ParaU64 aOctetsTransmittedOK;
    /** aOctetsReceivedOK, 64-Bit-Counter. */
   T_HMH_ParaU64 aOctetsReceivedOK;
   /** aFramesLostDueToIntMACXmitError. */
   T_HMH_ParaU32 aFramesLostDueToIntMACXmitError;
   /** aFramesLostDueToIntMACRcvError. */
   T_HMH_ParaU32 aFramesLostDueToIntMACRcvError;
   /** aPAUSEMACControlFramesTransmitted. */
   T_HMH_ParaU32 aPAUSEMACControlFramesTransmitted;
   /** aPAUSEMACControlFramesReceived.  */
   T_HMH_ParaU32 aPAUSEMACControlFramesReceived;
   /** aFrameTooLongErrors. */
   T_HMH_ParaU32 aFrameTooLongErrors;
   /** aFrameTooShortErrors.
    (Counter from RFC2819) */
   T_HMH_ParaU32 aFrameTooShortErrors;
}  T_IPD_Cl30CountSingle;

/** @} */ /* _TC_STATS_DEF_ */


/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/** @addtogroup _IPD_AAL5_VCC_TAB_DEF_  AAL5 VCC Table Definition
 *  @{
 */

/** Action: FCS Check Rx.
    Selects if an Ethernet FCS - if present - is to be checked or not. 
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
   - Default Value: @ref VNX_ENABLE
 */
#define IPD_AAL5_VCC_FCS_CHECK_RX_MASK 0x0080u
/** Bit offset of IPD_AAL5_VCC_FCS_CHECK_RX_MASK.  */
#define IPD_AAL5_VCC_FCS_CHECK_RX_POS 7

/** Action: FCS Append Rx.
    Selects if an FCS (= "LAN FCS" in RFC 2684) is to be appended to
    the Ethernet PDU after reassembly or not.
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
   - Default Value: @ref VNX_DISABLE

   @note
   See also note at @ref IPD_AAL5_VCC_FCS_REMOVAL_RX_MASK
 */
#define IPD_AAL5_VCC_FCS_ADD_RX_MASK 0x0040u
/** Bit offset of IPD_AAL5_VCC_FCS_ADD_RX_MASK.  */
#define IPD_AAL5_VCC_FCS_ADD_RX_POS 6

/** Action: VLAN Tag Insertion Rx.
    Selects if a VLAN tag is to be inserted into the PDU after reassembly or not.
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
   - Default Value: @ref VNX_DISABLE
 */
#define IPD_AAL5_VCC_VLAN_INSERT_RX_MASK 0x0020u
/** Bit offset of IPD_AAL5_VCC_VLAN_INSERT_RX_MASK.  */
#define IPD_AAL5_VCC_VLAN_INSERT_RX_POS 5

/** Action: FCS Removal Rx.
    Selects if an FCS (Ethernet FCS = "LAN FCS" in RFC 2684) is to be removed from
    a reassembled PDU.
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
   - Default Value: @ref VNX_ENABLE

      @note
   Removal of the incoming FCS is necessary also when an FCS shall be present at
   the system interface side but a VLAN tag needs to be inserted and thus
   re-calculating/appending a new FCS is required. For this use case the bits
   for FCS removal Rx, VLAN insertion and FCS Add Rx are all to be enabled.

 */
#define IPD_AAL5_VCC_FCS_REMOVAL_RX_MASK 0x0010
/** Bit offset of IPD_AAL5_VCC_FCS_REMOVAL_RX_MASK.  */
#define IPD_AAL5_VCC_FCS_REMOVAL_RX_POS 4

/** Action: FCS Append in Tx direction.
    Selects if an FCS (= "LAN FCS" in RFC 2684) is to be appended to
    the Ethernet PDU before segmentation or not.
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
   - Default Value: @ref VNX_DISABLE

   @note
   See also note at @ref IPD_AAL5_VCC_FCS_REMOVAL_TX_MASK.
*/
#define IPD_AAL5_VCC_FCS_ADD_TX_MASK 0x0004u
/** Action: Bit offset of IPD_AAL5_VCC_FCS_ADD_TX_MASK.  */
#define IPD_AAL5_VCC_FCS_ADD_TX_POS 2

/** Action: VLAN Tag Removal Tx.
    Selects if the VLAN tag is to be removed from the PDU before segmentation or not.
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
   - Default Value: @ref VNX_DISABLE
*/
#define IPD_AAL5_VCC_VLAN_REMOVAL_TX_MASK 0x0002u
/** Action: Bit offset of IPD_AAL5_VCC_VLAN_REMOVAL_TX_MASK.  */
#define IPD_AAL5_VCC_VLAN_REMOVAL_TX_POS 1

/** Action: FCS Removal Tx.
    Selects if an Ethernet FCS (= "LAN FCS" in RFC 2684) is to be removed from
    the incoming PDU before segmentation or not.
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
   - Default Value: @ref VNX_DISABLE

   @note
   Removal of the incoming FCS is necessary also when an FCS shall be present at
   the line side but a VLAN tag needs to be removed and thus calculating/appending
   a new FCS is required. For this use case the bits for FCS removal Tx, VLAN removal
   and FCS Add Tx are all to be enabled.
*/
#define IPD_AAL5_VCC_FCS_REMOVAL_TX_MASK 0x0001
/** Action: Bit offset of IPD_AAL5_VCC_FCS_REMOVAL_TX_MASK.  */
#define IPD_AAL5_VCC_FCS_REMOVAL_TX_POS 0


/** VCC Table Entry */
typedef struct
{
    /** Virtual Path Identifier .
    - Min. Value: 0D
    - Max. Value: 4095D
    - Default Value: 0D
    */
    T_HMH_ParaU16 Vpi;
    /** Virtual Channel Identifier .
    - Min. Value: 0D
    - Max. Value: 65535D
    - Default Value: 38D
   */
    T_HMH_ParaU16 Vci;
    /** Multiplexing Method.
    Defines the multiplexing method to be used (See RFC 2684).
    - @ref SAR_VC_MUX (VC-MUX)
    - @ref SAR_LLC_ENCAP (LLC Encapsulation)
    - Default Value: @ref SAR_VC_MUX
    */
    T_HMH_ParaU16 MuxMethod;
     /** MPoA Protocol Type for Rx.
    This field indicates MPoA type of the current VC. It is valid for VC-MUX in receive direction (reassembly).
    (In transmit direction the info is contained in the packet descriptor.)
    - 0D: EoA without FCS
    - 1D: EoA with FCS
    - 2D: PPPoA 
    - 3D: IPoA
    - Default Value: 2D
    */
    T_HMH_ParaU16 MpoaType;
    /** IP Protocol Version.
    This field indicates IP version of the current VC. It is valid for VC-MUX 
    and MPoA type = IPoA in receive direction (reassembly).
    (In transmit direction the info is contained in the packet descriptor.)
    - 0D: IPv4
    - 1D: IPv6
    - Default Value: 0D
    */
    T_HMH_ParaU16 IpVer;
    /** Action.
    Defines the actions to be taken for this VCC
    - for Tx: before segmenting packets.
    - for Rx: after reassembing packets. 
    Bitmap, definition starting at @ref IPD_AAL5_VCC_FCS_ADD_RX_MASK.
    */
    T_HMH_ParaU16 Action;
    /** VLAN Table Index.
    This identifier points to the VLAN tag to be inserted in receive direction for 
    the VCC if @ref IPD_AAL5_VCC_VLAN_INSERT_RX_MASK = @ref VNX_ENABLE (otherwise
    not used). It is the entry number (=row) of the tag in the VLAN table.
    */
    T_HMH_ParaU16 VlanTabIndex;
    /** Reserved (padding) */
    T_HMH_ParaU16 Res;
} T_IPD_VccEntry;

/** @} */ /* End of _IPD_AAL5_VCC_TAB_DEF_ */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/** @addtogroup _IPD_AAL5_VLAN_TAB_DEF_  AAL5 VLAN Table Definitions
 *  @{
 */

/** AAL5 VLAN Table Entry */
typedef struct
{
   /** VLAN ID.   */
   T_HMH_ParaU16 VlanId;
   /** VLAN Priority.

   - Min. Value: 0D
   - Max. Value: 7D
   */
   T_HMH_ParaU16 VlanPrio;
} T_IPD_VlanEntry;


/** @} */ /* End of _IPD_AAL5_VLAN_TAB_DEF_ */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/** @addtogroup _IPD_AAL5_QID_TAB_DEF_  AAL5 QoS Queue Table Definitions
 *  @{
 */

/** AAL5 QoS Queue Table Entry */
typedef struct
{
    /** Queue ID.   
    - Min. Value: 0D
    - Max. Value: 15D
    */
    T_HMH_ParaU16 Qid;
    /** Queue Priority. 
    Strict priority. The lower the value the higher the priority.   
    Each priority can be assigned to one queue only. 
    - Min. Value: 0D
    - Max. Value: 15D
    */
    T_HMH_ParaU16 Priority;
    /** VCC Table Index.
    This identifier points to the VCC to be used in transmit direction for 
    the Qid. It is the entry number (=row) of the VCC in the VCC table.
    */
    T_HMH_ParaU16 VccTabIndex;
    T_HMH_ParaU16 reserved;
} T_IPD_QidEntry;


/** @} */ /* End of _IPD_AAL5_QID_TAB_DEF_ */

/*==================== PAF Definitions End  ==================================*/


#endif /* IPD_HOST_MESSAGES_DEFINES_P0_H */
