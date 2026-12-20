/******************************************************************************

         Copyright (c) 2016 - 2018 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

******************************************************************************/
#ifndef HMH_HOST_MESSAGES_DEFINES_H
#define HMH_HOST_MESSAGES_DEFINES_H

/*==============================================================================*/
/*===================== MCAT Creation Options  =================================*/
/*==============================================================================*/
/* Defines used for generation of FW-API documentation. To be commented out for */
/* building FW!                                                                 */
/* To be defined to create any MCAT version:                                    */
/* #define MTK_TARGET_DSL_API 1                                                 */
/* To be defined to create an MCAT customer version. Internal text will then be removed: */
/* #define AVX_MCAT_CUSTOMER_FORMAT                                             */
/* Removes the "POS"-Lines if defined */
/* #define  AVX_MCAT_CUSTOMER_BITMAP_FORMAT  */
/*==============================================================================*/

#include "lib_dsl_orion_msg_hmh_host_messages_defines_p0.h"

/*==============================================================================*/
/*===================== Build options  =========================================*/
/*==============================================================================*/
/* Enable G.Lite mode. */
#define HSM_ENABLE_ADSL1_LITE
/* Disable VDSL1 */
#undef HSM_ENABLE_VDSL1


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
    
/*  Highpass Filter Opcode  */
typedef struct
{
    /** bit 0-15 of a 48-bit value */
    T_HMH_ParaU16   LowWord;
    /** bit 16-31 of a 48-bit value */
    T_HMH_ParaU16   MidWord;
    /** bit 32-47 of a 48-bit value */
    T_HMH_ParaU16   HighWord;
}T_HMH_HpFilterOpcode;

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _CONFIG_PMD_DEF_ Definitions for PMD Layer Messages
 *  @{
 */

/* ----- Message Specific Constants Definition section ----- */
/*  Bandwidth definition for both CMD_TEST_TX_CONTROL_SET and CMD_TEST_RX_CONTROL_SET */
/** Bandwidth like ADSL2 (MAXNUM_TX_TONES = 255; \n Ts: 4kHz  fs = 1.104MHz) */
#define BW_ADSL2    0x1

/** Bandwidth like ADSL2+. 
   (MAXNUM_TX_TONES = 512; Ts: 4 kHz; fs = 2.208 MHz);
*/
#define BW_ADSL2P   0x2

/** Bandwidth like VDSL8. 
   (MAXNUM_TX_TONES = 2048; Ts: 4 kHz; fs = 8.832 MHz);
*/
#define BW_VDSL8    0x10

/** Bandwidth like VDSL17. 
   (MAXNUM_TX_TONES = 4096; Ts: 4 kHz; fs = 17.6 MHz);
*/
#define BW_VDSL17   0x20

/** Bandwidth like VDSL30. 
   (MAXNUM_TX_TONES = 4096; Ts: 8 kHz; fs = 30.0 MHz);
*/
#define BW_VDSL30   0x40

/** Bandwidth like VDSL35B. 
   (MAXNUM_TX_TONES = 8192; Ts: 4 kHz; fs = 35 MHz); 
*/
#define BW_VDSL35B  0x80

/** Bandwidth like GFAST106. 
 (MAXNUM_TX_TONES = 2048; Ts: 51.75 kHz; fs = 106 MHz); \n
  Default for VRX6xx \n
*/
#define BW_GFAST106 0x100

/** Bandwidth like GFAST212. 
 (MAXNUM_TX_TONES = 4096; Ts: 51.75 kHz; fs = 212 MHz); */
#define BW_GFAST212 0x200


/**  Adaptive mode, the firmware selects the filter mode dynamically based on
line conditions.(Default at VTU_O) */
#define ADAPTIVE 4
/**  ADSL code was loaded */
#define ADSL_FW 0x1
/**  ATM-TC */
#define ATM 1
/**  Distributed Power Mode */
#define AVGPOWER 1
/**  Do not use this bearer channel */
#define BC_DISABLED 0xFFFF
/**  Combined FW image (VDSL+ADSL) */
#define COMBINED 0x1

/*=====================   Hybrid  Types    ===================================*/
/** Dual Hybrid. It means two hybrids and two line-drivers are assembled, 
    one of each for G.FAST and one for VDSL/ADSL. */
#define HYB_TYPE_DUAL 0x0
/** Single Hybrid for G.FAST. */
#define HYB_TYPE_SINGLE_FAST 0x1
/** Single Hybrid for G.FAST and VDSL2.  
@note 
ADSL support is tbd (unlikely). 
*/
#define HYB_TYPE_SINGLE_MULTI 0x2

/*=====================   Hybrid Relay Control Mode    ======================*/

/* @todo: RA: 20170221: Until we have board with bi-stable relay available, we set monostable relay mode as default. */
/** HYB_REL_MODE_BI means, GPIO11 and GPIO12 are switched as required for a 
    bi-stable relay (Relay-Mode I) (default) */
#define HYB_REL_MODE_BI     0x0001
/** HYB_REL_MODE_MONO means, GPIO11 and GPIO12 are switched as required for a 
    mono-stable relay (Relay-Mode II) */
#define HYB_REL_MODE_MONO   0x0000

/*=====================   Line Driver  ======================================*/
/** Microsemi LE87281, Single Channel G.FAST Linedriver (+VDSL/ADSL) */
#define LD_FAST_LE87281 0x0
/** Microsemi LE87285, Single Channel G.FAST Linedriver (+VDSL/ADSL) */
#define LD_FAST_LE87285 0x1
/** Lantiq G.HN Linedriver */
#define LD_FAST_HNX106 0x2
/** Microsemi LE87286, Single Channel G.FAST Linedriver (+VDSL/ADSL) */
#define LD_FAST_LE87286 0x3
/** Texas Instruments Linedriver, Single Channel G.FAST Linedriver. */
#define LD_FAST_THS6301 0x4


/** Intel PSB80108, Single Channel VDSL/ADSL (no G.FAST) Linedriver (linear class AB linedriver */
#define LD_DSL_INTEL_PSB80108 0x10


/* =======================  System Error Codes; Start ====================== */
/**  No Error */
#define E_OK 0x0
/**  Configuration Error */
#define E_CONFIG 0x1
/**  Not feasible on line */
#define E_NOTFEASIBLE 0x2
/**  Communication problem (protocol init failure) */
#define E_COMM 0x3
/**  Communication problem (dataInitFailure) */
#define E_COMMCRC 0x4
/**  No peer modem */
#define E_NOPEER 0x5
/**  Chip set failure */
#define E_CHIPSET 0x6
/**  Any other unknown failure */
#define E_UNKNOWN 0x7
/** G.INP Retransmission mode was forced but not selected
    (RtxMode = @ref RTX_FORCED or RtxMode = @ref RTX_TESTMODE) */
#define E_RTX 0x8
/** currently no comment available */
#define E_RESERVED 0x9
/**  Near-end (Showtime) failure causing exit from SHOWTIME */
#define E_SHOWTIME_NE 0x10
/**  Far-end (Showtime) failure causing exit from SHOWTIME */
#define E_SHOWTIME_FE 0x11
/* =======================  System Error Codes; End  ====================== */

/** Maximum allowed number of DS bands. In VDSL2 max. is 5, in FAST max. is 1 */
#define HMH_MAX_NUM_TX_BANDS (HMH_MAX_NUM_RX_BANDS) /* was 4, but made 5 in order to be able to reuse the same struct for CO-US/CPE-DS (which is both Rx) */
/** Maximum allowed number of US bands. In VDSL2 max. is 5, in FAST max. is 1 */
#define HMH_MAX_NUM_RX_BANDS 5
/** Maximum allowed number of RFI bands. In VDSL2 max. is 16, in FAST max. is 32 */
#define HMH_MAX_NUM_RFI_BANDS 32

/* =======================  IFFT HW Modes, Start  ====================== */
/**  8192 IFFT (4096 tones), 128 FFT (64 tones). For debug purposes only. This
configuration is kept throughout the link. */
#define IFFT_ADSL_PP 0x1
/**  Following configuration is set and kept throughout the link.
All Profiles (8,12,17,30):
- DS: 8192 IFFT (4096 tones),
- US: 8192 FFT  (4096 tones).
*/
#define IFFT_VDSL 0x3
/**  Modem starts with IFFT_VDSL mode, and decides during intialization if it is
beneficial to run with a lower IFFT/FFT size. If so, it retrains with an
ADSL++ IFFT size ("IFFT_ADSL_PP"): 8192 IFFT (4096 tones), 128 FFT (64 tones). 
For LR-VDSL. */
#define IFFT_RETRAIN_ADSL_PP 0xE
/**  Modem starts with IFFT_VDSL mode and conditionally either -if false- keeps
it throughout the link or -if true- decides during intialization if it is
beneficial to run with a lower IFFT/FFT size. If so, it retrains with an
ADSL++ IFFT size ("IFFT_ADSL_PP"): 8192 IFFT (4096 tones), 128 FFT (64 tones).
Condition: US0 Type A configured (US0 leftTone<=27; US0 rightTone<=64)
(--> For US0 Types B, M, NUS0 (thus for Profile30 always) double train is disabled.)
For LR-VDSL profiles only. */
#define IFFT_US0A_RETRAIN_ADSL_PP 0x0
/**  (Not supported yet!) Automatic mode selection: Modem starts with IFFT_VDSL
mode and switches to IFFT_ADSL_PP mode dynamically within a single training
if necessary. */
#define IFFT_AUTOSELECT 0xF
/* =======================  IFFT HW Modes, End  ====================== */


/**  Payload length */
#define LENGTH 28
/**  Link Start; Forces state transition from IDLE state to SILENT thus
triggering link initialization */
#define LINKINI 2
/**  Link Reset; Forces state transition to IDLE LINK RESET(=Soft Reset) may be
initiated from any state.The configuration and state variables keep their
values. */
#define LINKRES 0
/**  Low Power Mode */
#define LOWPOWER 0
/**  Maximum PSD only */
#define MAXPSD 0x0
/**  BER of 10-3 */
#define MAX_BER3 0
/**  BER of 10-5 */
#define MAX_BER5 1
/**  BER of 10-7 */
#define MAX_BER7 2
/** Maximize the net data rate and minimize the excess margin with respect to
    the maximum noise margin MAXSNRM through gain scalings. 
    
    (CIPOLICY=0: Sections 7.3.2.10 of G.997.1, 7.10.2 of G.992.3 Amd1-LC, 12.3.7 of G.993.2)
*/
#define MAX_NETRATE 0x0
/**  Maximize INP 
   (CIPOLICY=1: Sections 7.3.2.10 of G.997.1, 7.10.2 of G.992.3 Amd1-LC, 12.3.7 of G.993.2)
*/
#define MAX_INP 0x1
/**  Maximize the net data rate and if equal to the maximum net data rate,
     maximize SNRM for the bearer channel. Minimize the excess margin with respect
     to the maximum noise margin MAXSNRM through gain scalings. 
     
    (CIPOLICY=2: Sections 7.3.2.10 of G.997.1, 7.10.2 of G.992.3 Amd1-LC, 12.3.7 of G.993.2)
*/
#define MAX_NETRATE_THEN_SNRM 0x2
/**  Not in L0 (Showtime) */
#define NOT_L0 5
/**  Rx Reference PSD (in addition to MAXPSD) */
#define PSDREF 0x1
/**  PTM-TC (EFM) */
#define PTM 0
/**  (VDSL only): SELT is in progress after initiating it from IDLE state. */
/** G.INP Retransmission is not permitted */
#define  RTX_FORBIDDEN         0
/** G.INP Retransmission is permitted */
#define  RTX_ALLOWED           1
/** G.INP Retransmission is permitted and preferred */
#define  RTX_PREFERRED         2
/** G.INP Retransmission has to be forced */
#define  RTX_FORCED            3
/** G.INP Retransmission function has to be forced in test mode without execution
of retransmissions */
#define  RTX_TESTMODE          4

/* Auto-Profile Switching mode targeting for the best overall data rate of both
   directions (upstream plus downstream) */
#define  APS_POLICY_DSUS       0
/* Auto-Profile Switching mode targeting for the best downstream data rate */
#define  APS_POLICY_DS         1
/* Auto-Profile Switching mode targeting for the best upstream data rate */
#define  APS_POLICY_US         2
#
/* ==================  Suberrors codes, Start =========================*/
/**  No Error */
#define S_OK 0x0
/**  Code Swap Error */
#define S_CODESWAP 0x1
/**  PSD Configuration Error */
#define S_PSDCONFIG 0x2
/**  Minimum Data Rate upstream not achieved */
#define S_MINRATE_US 0x3
/**  Minimum Data Rate downstream not achieved */
#define S_MINRATE_DS 0x4
/**  Initialization failure */
#define S_INIT 0x5
/**  No common mode */
#define S_MODE 0x6
/**  Timeout */
#define S_TIMEOUT 0x7
/**  UPBO Mask violation */
#define S_UPBO 0x8
/**  Equalized FEXT UPBO method not supported by VTU-R, forced retrain (VDSL-CO only)*/
#define S_UPBO_FEXT 0x9
/**  Retrain required with opposite xDSL flavour (e.g. VDSL in case of ADSL
loaded, and vice versa). If currently in G.FAST mode, then load VDSL). 
Used by CPE APS. */
#define S_XDSL_MODE 0xA
/**  Retrain required with G.FAST mode */
#define S_GFAST_MODE 0xC
/**  Fast Retrain requested by FTU-O during SOC-Phase (O-PRM); G.FAST only */
#define S_FAST_RETRAIN_SOC 0xD
/**  FW forced retrain with the same xDSL flavour. (The Host-SW does not increment 
     its multimode FSM retry counter in this case) */
#define S_FW_RETRY 0xE
/**  Automoding ("APS") requires retrain with different VDSL Profile or ADSL (CO-only) */
#define S_APS_XDSL_MODE 0xF

/**  Loss of Signal */
#define S_LOS 0x10
/**  Loss of Frame */
#define S_LOF 0x11
/**  Loss of Power */
#define S_LPR 0x12
/**  Loss of RMC (G.FAST only) */
#define S_LOR 0x13
/**  Loss of Margin */
#define S_LOM 0x14
/**  Loss of Link (CO only) */
#define S_LOL 0x15
/**  Excessive severe errors */
#define S_ESE 0x16
/**  32 consecutive CRC errors in latency path 0 (LP0); ADSL-CO only. */
#define S_32CRC0 0x17
/**  32 consecutive CRC errors in latency path 1 (LP1); ADSL-CO only. */
#define S_32CRC1 0x18
/**  SESx: x consecutive SES; (x configurable)  */
#define S_SESX 0x19
/**  ESx: x consecutive ES;  (x configurable)*/
#define S_ESX 0x1A
/**  ETR below ETR_min for duration "Low ETR Threshold" (G.FAST only)  */
#define S_ETR_LOW 0x1B
/**  EOC communication in ADSL1 failed. */
#define S_EOC_G992_1 0x1C
/**  OH communication failed ("OHC" in ADSL2/2+, "EOC" in VDSL2 and G.FAST) */
#define S_OH_MSG 0x1D

/**  Out of Synchronization BC0 (PTM) */
#define S_OOS0 0x20
/**  Loss of Cell Delineation BC0 (ATM only) */
#define S_LCD0 0x21
/**  No Cell Delineation BC0 (ATM only) */
#define S_NCD0 0x22
/**  Loss of Packet Delineation BC0 (PTM only, Customer Specific Failure) */
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#define S_LPD0 0x23
/**  No Packet Delineation BC0 (PTM only, Customer Specific Failure) */
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#define S_NPD0 0x24

/**  Interchip communication problem */
#define S_INTERCHIP_COMM 0x32
/**   No SELT measurements done due to CPE being connected (CO-only)*/
#define S_SELT_CPE 0x33
/** AnyVectoring: US Sync symbol of this (legacy) line overlaps with sync symbols
    of vectored lines. */
#define S_SYNCSYM_US_OVL 0x34
/** AnyVectoring: VTU-R requested bitloading on grid tones. */
#define S_BITS_ON_GRID 0x35
/**  Ghost initialization */
#define S_GHOST_INIT 0x36
/**  Overtemperature */
#define S_TEMP 0x37
/**  Failure requiring a FW download */
#define S_FWDOWNLOAD_REQ 0x38
/**  Memory Watchdog Event */
#define S_MEM_WATCHDOG 0x39

/**  Wrong FW for the used hybrid type */
#define S_FW_HYBRID 0x3B
/**  Driver for selected TPS-TC mode not ready for Showtime entry */
#define S_PP_DRIVER 0x3C
/**  Host forced shutdown. */
#define S_INTENDED_LOCAL_SHUTDOWN 0x3D
/**  HW Error */
#define S_HW 0x3E
/**  Wrong FW for the used hybrid type */
#define S_CALIBRATION 0x3F

/* ==========================================================================*/
/* Obsolete Suberrors codes (@Todo: Delete after removal from remaining code)*/
/* ==========================================================================*/
/**  HW mode change requests retrain (VDSL only).(For dynamic HW mode selection
with double training.) */
#define S_HW_MODE 0x7

/**  Out of Synchronization BC1 (PTM) */
#define S_OOS1 0x21
/**  Out of Synchronization BC2 (PTM) */
#define S_OOS2 0x22
/**  Loss of Cell Delineation BC1 (ATM only) */
#define S_LCD1 0x25
/**  Loss of Cell Delineation BC2 (ATM only) */
#define S_LCD2 0x26
/**  No Cell Delineation BC1 (ATM only) */
#define S_NCD1 0x29
/**  No Cell Delineation BC2 (ATM only) */
#define S_NCD2 0x2A

/**  Loss of Packet Delineation BC1 (PTM only, Customer Specific Failure) */
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#define S_LPD1 0x45
/**  Loss of Packet Delineation BC2 (PTM only, Customer Specific Failure) */
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#define S_LPD2 0x46

/**  No Packet Delineation BC1 (PTM only, Customer Specific Failure) */
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#define S_NPD1 0x49
/**  No Packet Delineation BC2 (PTM only, Customer Specific Failure) */
/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */
#define S_NPD2 0x4A
/* ==================  End of "Obsolete Suberrors codes ... =================*/
/* ===========================  Suberrors codes End =========================*/

/*  Specific Error codes reported with EVT_Modem_Ready */

/** Fatal error, caused by a non-locking PLLC in the AFE. This can only be the 
    case during the initial bring-up of a system. */
#define MR_E_CODE_AFE_LOCK_LOST  211


/**  High-pass filter mode */
#define FILTER_TEST 3
/**  No response from the remote side within the timeout period */
#define TIMEOUT 9

/**  Rx gains are configured to the default values(=0 dB for each: AGC, ACE,
PREFI ) */
#define DEFGAIN 0x0
/**  Rx gains are configured to the maximum */
#define MAXGAIN 0x1

/* ----- Message Specific Constants Definition section (End) ----- */
/** @} */ /* _CONFIG_PMD_DEF_ */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _OLR_DEF_ OLR Definitions
 *  @{
 */

/* ----- Message Specific Constants Definition section ----- */
/**  Abort the parameter retrieval process */
#define ABORT 0x0
/**  Wrap-around mode: Upon reaching the end of buffer, reset to start of buffer
and continue logging by overwriting log contents.
*/
#define CYCLIC_ON 1
/**  32-bit floating point format (IEEE-754) */
#define FLOATINGP 1
/**  No transmission(Tx) / No data available (Rx) */
/*#define IDLE 0*/
/**  RA-MODE 1:MANUAL (=Fixed rate) */
#define RA_MANUAL 1
/**  RA-MODE 2:AT_INIT (Min rate < Max rate; no SRA) */
#define RA_AT_INIT 2
/**  RA-MODE 3: DYNAMIC (Min rate < Max rate; SRA, no SOS) */
#define RA_DYNAMIC 3
/**  RA-MODE 4 (VDSL only): DYNAMIC with SOS */
#define RA_SOS 4
/**  The retrieval process is ongoing. */
#define ONGOING 0x1
/**  Reception done. Data is available in RX buffer */
#define RXDONE 2
/**  Reception Error */
#define RXERR 3
/**  Reception in Progress */
#define RXPROG 1
/**  (used in autonomous status messages only) */
#define RESERVED 2
/**  Start the transmission of data which is in the transmit buffer. */
#define START 1
/**  1024 tones */
#define TONE_1024 4
/**  256 tones */
#define TONE_256 2
/**  512 tones */
#define TONE_512 3
/**  All tones (Default) */
#define TONE_ALL 0
/**  Trigger the retrieval process */
#define TRIGGER 0x1
/**  Transmission Completed */
#define TXDONE 2
/**  Transmission Error */
#define TXERR 3
/**  Transmission in Progress */
#define TXPROG 1
/* ----- Message Specific Constants Definition section (End) ----- */
/** @} */  /* _OLR_DEF_ */





/*===================== Command border =========================================*/

/** @addtogroup _CMD_OLR_CONTROL_DEF_  Specific Definitions for CMD_OLR_Control
 *  @{
 */

 /** Selector for command CMD_OLR_Control.
    List of values starting at @ref HMH_CMD_OLR_CONTROL_ADSL
*/
typedef T_HMH_ParaSel T_HMH_CmdOlrControlSel;

/* Values for T_HMH_CmdOlrControlSel */
/** Selection for ADSL2/ADSL2+ */
#define    HMH_CMD_OLR_CONTROL_ADSL 0
/** Selection for VDSL2 */
#define    HMH_CMD_OLR_CONTROL_VDSL2  1
/** Selector Size */
#define    HMH_CMD_OLR_CONTROL_SEL_SIZE  2
 
 /** @} */ /* _CMD_OLR_CONTROL_DEF_ */

 
/** @addtogroup _T_HMH_OLR_EVT_DEF_  OLR Event Vector
 *  @{
 */

/** OLR Event Vector.
    Bitmap, description starting at @ref HMH_OLR_TIGA_OK_MASK
*/
typedef T_HMH_ParaU16 T_HMH_OlrEvtVec;

/* Values for T_HMH_OlrEvtVec */

/** OlrEvent: TIGA Event(G.FAST only). */
#define HMH_OLR_TIGA_OK_MASK 0x0080u
/** OlrEvent: Bit offset of HMH_OLR_TIGA_OK_MASK. */
#define HMH_OLR_TIGA_OK_POS 7
/** OlrEvent: RPA Event(G.FAST only).
    RMC parameter adjustment (RPA) */
#define HMH_OLR_RPA_OK_MASK 0x0040u
/** OlrEvent: Bit offset of HMH_OLR_RPA_OK_MASK. */
#define HMH_OLR_RPA_OK_POS 6
/** OlrEvent: FRA DOI Event(G.FAST only). 
Fast Rate Adaptation (FRA) for Discontinuous Operation Interval (DOI) */
#define HMH_OLR_FRA_DOI_OK_MASK 0x0020u
/** OlrEvent: Bit offset of HMH_OLR_FRA_DOI_OK_MASK. */
#define HMH_OLR_FRA_DOI_OK_POS 5
/** OlrEvent: FRA NOI Event(G.FAST only). 
Fast Rate Adaptation (FRA) for Normal Operation Interval (NOI) */
#define HMH_OLR_FRA_NOI_OK_MASK 0x0010u
/** OlrEvent: Bit offset of HMH_OLR_FRA_NOI_OK_MASK. */
#define HMH_OLR_FRA_NOI_OK_POS 4

/** OlrEvent: SOS Event(VDSL only). 
    For future use. Not supported yet. */
#define HMH_OLR_SOS_OK_MASK 0x0004u
/** OlrEvent: Bit offset of HMH_OLR_SOS_OK_MASK.*/
#define HMH_OLR_SOS_OK_POS 2
/** OlrEvent: SRA Event. */
#define HMH_OLR_SRA_OK_MASK 0x0002u
/** OlrEvent: Bit offset of HMH_OLR_SRA_OK_MASK.*/
#define HMH_OLR_SRA_OK_POS 1
/** OlrEvent: Bitswap (BS) Event. */
#define HMH_OLR_BS_OK_MASK 0x0001u
/** OlrEvent: Bit offset of HMH_OLR_BS_OK_MASK.*/
#define HMH_OLR_BS_OK_POS 0

/** @} */ /* _T_HMH_OLR_EVT_DEF_ */
 

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _MIB_CHECK_DEF_  MIB Check Bitmap Definition
 *  @{Used for MIB-Check Configuration and Status messages.
 */

/** MibCheck: SUPPORTEDCARRIERS Set.
   Supervision that bit loading is not done on tones which are not in the
   SUPPORTEDCARRIERS Set.
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
*/
#define HMH_MIBCHECK_SUPPSET_MASK 0x00008000
/** Bit offset of HMH_MIBCHECK_SUPPSET_MASK.  */
#define HMH_MIBCHECK_SUPPSET_POS 15

/** MibCheck: RAR.
   Supervision of Rate Adaptation Ratio (RAR). Applicable for dual latency only.
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
*/
#define HMH_MIBCHECK_RAR_MASK 0x00004000
/** Bit offset of HMH_MIBCHECK_RAR_MASK.  */
#define HMH_MIBCHECK_RAR_POS 14

/** MibCheck: Minimum Delay.
   Supervision of the Minimum Delay. Applicable for Bonding only.
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
*/
#define HMH_MIBCHECK_MINDELAY_MASK 0x00002000
/** Bit offset of HMH_MIBCHECK_MINDELAY_MASK.  */
#define HMH_MIBCHECK_MINDELAY_POS 13
/** MibCheck: Maximum OH Rate.
   Supervision of the maximum overhead channel rate.
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
*/
#define HMH_MIBCHECK_MAXOHRATE_MASK 0x00001000
/** Bit offset of HMH_MIBCHECK_MAXOHRATE_MASK.  */
#define HMH_MIBCHECK_MAXOHRATE_POS 12

/** MibCheck: Minimum OH Rate.
   Supervision of the minimum overhead channel rate.
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
*/
#define HMH_MIBCHECK_MINOHRATE_MASK 0x00000800
/** Bit offset of HMH_MIBCHECK_MINOHRATE_MASK.  */
#define HMH_MIBCHECK_MINOHRATE_POS 11

/** MibCheck: Maximum PER.
   Supervision of the maximum overhead channel period (MaxPER).
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
*/
#define HMH_MIBCHECK_MAXPER_MASK 0x00000400
/** Bit offset of HMH_MIBCHECK_MAXPER_MASK.  */
#define HMH_MIBCHECK_MAXPER_POS 10

/** MibCheck: Minimum PER.
   Supervision of the minimum overhead channel period (MinPER).
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
*/
#define HMH_MIBCHECK_MINPER_MASK 0x00000200
/** Bit offset of HMH_MIBCHECK_MINPER_MASK.  */
#define HMH_MIBCHECK_MINPER_POS 9

/** MibCheck: MAXNOMATP.
   Supervision of the maximum nominal ATP (MAXNOMATP).
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
*/
#define HMH_MIBCHECK_MAXNOMATP_MASK 0x00000100
/** Bit offset of HMH_MIBCHECK_MAXNOMATP_MASK.  */
#define HMH_MIBCHECK_MAXNOMATP_POS 8

/** MibCheck: MAXNOMPSD (ADSL2/2+ only).
   Supervision of the maximum nominal PSD (MAXNOMPSD).
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE

@note
With respect to interoperability, disabling is recommended since some CPEs use
fine gains greater than +2.5 dB.
*/
#define HMH_MIBCHECK_MAXNOMPSD_MASK 0x00000080
/** Bit offset of HMH_MIBCHECK_MAXNOMPSD_MASK.  */
#define HMH_MIBCHECK_MAXNOMPSD_POS 7

/** MibCheck: Maximum Delay.
   Supervision of the Maximum Delay.
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
*/
#define HMH_MIBCHECK_MAXDELAY_MASK 0x00000040
/** Bit offset of HMH_MIBCHECK_MAXDELAY_MASK.  */
#define HMH_MIBCHECK_MAXDELAY_POS 6

/** MibCheck: Minimum INP.
   Supervision of the Minimum INP.
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
*/
#define HMH_MIBCHECK_MININP_MASK 0x00000020
/** Bit offset of HMH_MIBCHECK_MININP_MASK.  */
#define HMH_MIBCHECK_MININP_POS 5

/** MibCheck: MSGMIN.
   Supervision of the minimum rate of the message based overhead (MSGMIN).
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
*/
#define HMH_MIBCHECK_MSGMIN_MASK 0x00000010
/** Bit offset of HMH_MIBCHECK_MSGMIN_MASK.  */
#define HMH_MIBCHECK_MSGMIN_POS 4

/** MibCheck: MAXRATE.
   Supervision of the maximum net data rate (MAXRATE).
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
*/
#define HMH_MIBCHECK_MAXRATE_MASK 0x00000008
/** Bit offset of HMH_MIBCHECK_MAXRATE_MASK.  */
#define HMH_MIBCHECK_MAXRATE_POS 3

/** MibCheck: MINRATE.
   Supervision of the minimum net data rate (MINRATE).
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
*/
#define HMH_MIBCHECK_MINRATE_MASK 0x00000004
/** Bit offset of HMH_MIBCHECK_MINRATE_MASK.  */
#define HMH_MIBCHECK_MINRATE_POS 2

/** MibCheck: Sp (ADSL2+ only, Training only).
   Supervision of Sp>=1/3 in the mode ADSL2+ without extended framing.
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE

@note
If this check is disabled, Sp >= Mp/4 is supported in this mode for reaching a
high net data rate and therefore it is recommended to disable supervision. Also
with respect to interoperability, disabling is recommended since some CPEs select
downstream framings with Sp < 1/3.
*/
#define HMH_MIBCHECK_SP_IN_ADSL2P_MASK 0x00000002
/** Bit offset of HMH_MIBCHECK_SP_IN_ADSL2P_MASK.  */
#define HMH_MIBCHECK_SP_IN_ADSL2P_POS 1

/** MibCheck: M,R for R=0 (ADSL2/2+ only, Training only).
    Supervision if Mp=Dp=1 for Rp=0.
   - @ref VNX_ENABLE
   - @ref VNX_DISABLE

@note
If this check is disabled, Mp>1 is supported for avoiding interop issues with
some CPEs it is recommended to disable supervision.
*/
#define HMH_MIBCHECK_MP_DP_FOR_RP0_MASK 0x00000001
/** Bit offset of HMH_MIBCHECK_MP_DP_FOR_RP0_MASK. */
#define HMH_MIBCHECK_MP_DP_FOR_RP0_POS 0

/** @} */  /*_MIB_CHECK_DEF_ */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _DEBUG_DEF_ Definitions for Debug Messages
 *  @{
 */
/**  Byte mode */
#define BYTE 0x1
/**  Bytes */
#define IFX_BYTE 0
/**  16-bit words */
#define IFX_WORD16 1
/**  32-bit words */
#define IFX_WORD32 2
/** @} */ /* _DEBUG_DEF_ */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _STRUCT_VNX_BAT_TABLEENTRY_ VNX_BAT_TableEntry
 *  @{
 */

/** BatWord: Bit Allocation per subcarrier.
   Contains the number of bits for the second out of two adjacent tones with
   indices [N, N+1] requested array elements).
   The 8-bit value is an integer in bits/tone in the range:
   - Min. Value: 0D
   - Max. Value: 15D
*/
#define HMH_DATA_01_MASK 0xff00u
/** BatWord: bit offset of HMH_DATA_01_MASK. */
#define HMH_DATA_01_POS 8
/** BatWord: Bit Allocation per subcarrier.
   Contains the number of bits for the first out of two adjacent tones with
   indices [N, N+1] requested array elements).
   The 8-bit value is an integer in bits/tone in the range:
   - Min. Value: 0D
   - Max. Value: 15D
*/
#define HMH_DATA_00_MASK 0x00ffu
/** BatWord: bit offset of HMH_DATA_00_MASK.  */
#define HMH_DATA_00_POS 0

/** currently no comment available */
typedef struct
{
   /** BatWord: Structure see @ref HMH_DATA_00_MASK, @ref HMH_DATA_01_MASK */
   T_HMH_ParaU16 BatWord;
} T_QTD_VnxBatTableEntry;

/** @} */ /* _STRUCT_VNX_BAT_TABLEENTRY_ */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _STRUCT_VNX_TONEINDEX_ VNX_ToneIndex
 *  @{
 */

/** Struct of 2 tone indices (used for band border definition) */
typedef struct
{
   /** First Tone Index.

   - Min. Value: 0D
   - Max. Value: 4095D (G.FAST and VDSL profiles except 35b)
   - Max. Value: 8191D (VDSL Profile 35b)
   */
   T_HMH_ParaU16 First;
   /** Last Tone Index.

   - Min. Value: 0D
   - Max. Value: 4095D (G.FAST and VDSL profiles except 35b)
   - Max. Value: 8191D (VDSL Profile 35b)
   */
   T_HMH_ParaU16 Last;
} T_HMH_VnxToneIndex;

/** @} */ /* _STRUCT_VNX_TONEINDEX_ */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _STRUCT_VNX_PSDBREAK_ VNX_PSDbreak
 *  @{
 */

/** currently no comment available */
typedef struct
{
   /** Tone Index of Breakpoint.

   - Min. Value: 1D
   - Max. Value: 4095D (G.FAST and VDSL profiles except 35b)
   - Max. Value: 8191D (VDSL Profile 35b)
   - Max. Value: 511 (ADSL)
   */
   T_HMH_ParaU16 ToneIndex;
   /** PSD Level of Breakpoint.
   Coding rule and range differs and is specified where used in the message
   definition. For configuring breakpoints down to the device, the range is in
   any case inside the following limits:
   - Min. Value: 0D
   - Max. Value: 280D

   @note
   Range is larger for PSD read-out (0.1 dB steps instead of 0.5 dB).
   */
   T_HMH_ParaS16 Level;
   /* Changed from T_HMH_ParaU16 to T_HMH_ParaS16 because used in functions for additional purposes too */
} T_HMH_VnxPsdBreak;

/** @} */ /* _STRUCT_VNX_PSDBREAK_ */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _STRUCT_VNX_RXREF2PSD_ VNX_RxRef2PSD
 *  @{
 */

/** currently no comment available */
typedef struct
{
   /** UPBO RxRefPSD Parameter "a"

   Upstream power back-off reference PSD parameter "a" for this upstream band
   (see chapter 7.2.1.3.2.2  of G.993.2 and 7.3.1.2.14 of G.997.1)
   - Resolution: 0.01 dBm/Hz
   - Min. Value: 4000D
   - Max. Value: 8095D
   - Default Value: 4000D

   @note
   -  A value of 5000 corresponds to a=50 dBm/Hz.
   */
   T_HMH_ParaS16 a;
   /** UPBO RxRefPSD Parameter "b"

   Upstream power back-off reference PSD parameter "b" for this upstream band
   (see chapter 7.2.1.3.2.2  of G.993.2 and 7.3.1.2.14 of G.997.1)
   - Resolution: 0.01 dBm/Hz
   - Min. Value: 0D
   - Max. Value: 4095D
   - Default Value: 0D

   @note
   -  A value of 1000 corresponds to b=10 dBm/Hz.
   */
   T_HMH_ParaS16 b;
} T_HMH_VnxRxRef2Psd;

/** @} */  /* _STRUCT_VNX_RXREF2PSD_ */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _STRUCT_VNX_TSSIBREAK_ VNX_TSSIbreak
 *  @{
 */

/** Parameter1: Subcarrier in Supported Set.
*/
#define HMH_SUPSET_MASK 0x0800u
/** Parameter1: bit offset of HMH_SUPSET_MASK.  */
#define HMH_SUPSET_POS 11
/** Parameter1: Transmit Spectrum Shaping Value of Breakpoint.

   This is the logarithmic Tssi value which is carried together with ToneIndex
   and supported set ("membership") indication during Handshake in the NPar(3) field.

   level is a 7-Bit unsigned integer, ranging:
   - for configuration: from 0 to 127 with special value 127 indicating that the
     subcarrier is not transmitted. 
     126 is a special value for both indicating that the Tssi value on this subcarrier
     shall be interpolated according to table 8-20/992.3.
   - for status retrieval: from 0 to 126. 126 corresponds to -63 dB.

   @note
   For both configuration and status, 0 corresponds to 0 dB and 125D corresponds to - 62.5 dB.
*/
#define HMH_LOG_TSSI_MASK 0x007fu
/** Parameter1: bit offset of HMH_LOG_TSSI_MASK.  */
#define HMH_LOG_TSSI_POS 0

/** Tssi Breakpoint Structure */
typedef struct
{
   /** Tone Index of Breakpoint.

   - Min. Value: 0D
   - Max. Value: 511D

   @note
   -# For ADSL in US, the maximum value is limited to:
      - 31 in ADSL2/2+ Annex A/L/I
      - 63 in ADSL2/2+ Annex B/J/M.
   -# For ADSL in DS, the maximum value is limited to 511 in ADSL2+ (G.992.5)
      and to 255 in ADSL2 (G.992.3).
   */
   T_HMH_ParaU16 ToneIndex;
   /** Parameter1.  */
   T_HMH_ParaU16 Parameter1;
} T_HMH_VnxTssiBreak;

/** @} */ /* _STRUCT_VNX_TSSIBREAK_ */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _STRUCT_VNX_COMPBREAK_ T_HMH_CompBreak
 *  @{
 */

/** DELT Calibration Breakpoint Structure. */
typedef struct
{
   /** Tone Index of Breakpoint
   - Min. Value: 0D
   - Max. Value: 4095D
   */
   T_HMH_ParaU16 ToneIndex;
   /** Compensation Level of Breakpoint.
   Compensation level means "actual FW reported level" - "nominal level".
    Format:
    - Compensation Level in 0.1 dB steps (no Offset)
 
    @note
    Example: A +3 dB compensation level corresponds to Level=30.
    */
   T_HMH_ParaS16 Level;
} T_HMH_CompBreak;

/** @} */ /* _STRUCT_VNX_COMPBREAK_ */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _STRUCT_VNX_COMPBREAK_TABLE_ T_HMH_CompBreakTable
 *  @{
 */

/** DELT Calibration Breakpoint Table Structure. */
typedef struct
{
    /** Number of Breakpoints.
       Number of breakpoints for compensation envelope
       - Min. Value: 1D
       - Max. Value: 16D
    */
    T_HMH_ParaU16 NumBrkpts;
    /** Breakpoint Descriptor for compensation envelope. */
    T_HMH_CompBreak Breakpoint[16];
} T_HMH_CompBreakTable;

/** @} */ /* _STRUCT_VNX_COMPBREAK_TABLE_ */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _STRUCT_VNX_QLN_NE_ VNX_QLN_NE
 *  @{
 */

/** Parameter0: QLN per Subcarrier Group.
   Contains the near-end QLN for the the larger group number (N+1) of two
   adjacent subcarrier groups [N, N+1].

   Format and special values: see HMH_QLN_00_MASK below.
 */
#define HMH_QLN_01_MASK 0xff00u
/** Parameter0: bit offset of HMH_QLN_01_MASK.  */
#define HMH_QLN_01_POS 8
/** Parameter0: QLN per Subcarrier Group.
   Contains the near-end QLN for the lower group number N of two adjacent
   subcarrier groups [N, N+1].
   - Format (VDSL; ADSL): QLNps[dBm/Hz] = -23 - (value/2)
   - Min. Value: 0D
   - Max. Value: 255D
   
   - 255; a value indicating that no measurement could be done for this
          subcarrier group because it is out of the passband or that the attenuation is
          out of range to be represented.

   @note
   Examples: 
   An 8-bit value of 60 corresponds to QLNps[dBm/Hz]= -23-(60/2)
   [dBm/Hz] = -53 dBm/Hz. 
*/
#define HMH_QLN_00_MASK 0x00ffu
/** Parameter0: bit offset of HMH_QLN_00_MASK.  */
#define HMH_QLN_00_POS 0


 /** QLN pair.
    Description starting at @ref HMH_QLN_01_MASK.
*/
typedef struct
{
   /** Parameter0. 
       Bitmap, description starting at @ref HMH_QLN_01_MASK */
   T_HMH_ParaU16 Parameter0;
} T_TPH_VnxQln;

/** @} */ /* _STRUCT_VNX_QLN_NE_ */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _STRUCT_VNX_ALN_NE_ VNX_ALN_NE
 *  @{
 */

/** Parameter0: ALN per Subcarrier Group.
   Contains the near-end ALN for the the larger group number (N+1) of two
   adjacent subcarrier groups [N, N+1].

   Format and special values: see HMH_ALN_00_MASK below.
   
*/
#define HMH_ALN_01_MASK 0xff00u
/** Parameter0: bit offset of HMH_ALN_01_MASK.  */
#define HMH_ALN_01_POS 8
/** Parameter0: ALN per Subcarrier Group.
   Contains the near-end ALN for the lower group number N of two adjacent
   subcarrier groups [N, N+1].
   - Format: ALNps[dBm/Hz] = -35 - (value/2)
   - Min. Value: 0D
   - Max. Value: 255D

   Special Values: 
   -   0; indicates a value of ALN(f) = -35 dBm/Hz or higher 
   - 251; indicates a value of ALN(f) = -160.5 dBm/Hz or lower
   - 254; indicates that no measurement could be done for this sub-carrier 
          because it is out of the downstream MEDLEY set

    Moreover the DSL-API generates another special values for G.FAST       
   - 255; indicates that the ALN(f) for this sub-carrier is undetermined

   
   @note
   Example: An 8-bit value of 60 corresponds to ALNps[dBm/Hz]= -35-(60/2)
   [dBm/Hz] = -65 dBm/Hz
*/
#define HMH_ALN_00_MASK 0x00ffu
/** Parameter0: bit offset of HMH_ALN_00_MASK.  */
#define HMH_ALN_00_POS 0


 /** ALN pair.
    Description starting at @ref HMH_ALN_01_MASK.
*/
typedef struct
{
   /** Parameter0. 
       Bitmap, description starting at @ref HMH_ALN_01_MASK */
   T_HMH_ParaU16 Parameter0;
} T_TPH_VnxAlnNe;

/** @} */ /* _STRUCT_VNX_ALN_NE_ */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _STRUCT_VNX_TESTPARAM_ VNX_TestParam
 *  @{
 */

/** Parameter1: SNR per Subcarrier Group.
   - Format: SNRps = -32 +(value/2)
   - Min. Value: 0D
   - Max. Value: 255D

   @note
   - 255 is a special value indicating that no measurement could be done for this
   subcarrier group.
*/
#define HMH_SNR_MASK 0xff00u
/** Parameter1: bit offset of HMH_SNR_MASK.  */
#define HMH_SNR_POS 8
/** Parameter1: QLN per Subcarrier Group.
   - Format: QLNps[dBm/Hz] = -23 - (value/2)
   - Min. Value: 0D
   - Max. Value: 255D
   - Special Value: 255D; a value indicating that no measurement could be done for this
     subcarrier group because it is out of the passband or that the attenuation is
     out of range to be represented.
*/
#define HMH_QLN_MASK 0x00ffu
/** Parameter1: bit offset of HMH_QLN_MASK.  */
#define HMH_QLN_POS 0
/** currently no comment available */
typedef struct
{
   /** HLOG per Subcarrier Group
   - Format: HLOGpsds[dB] =+6 - (value/10)
   - Min. Value: 0D
   - Max. Value: 1023D

   @note
   - Special Value: 1023D; a value indicating that no measurement could be done for
   this subcarrier group because it is out of the passband or that the
   attenuation is out of range to be represented.
   */
   T_HMH_ParaU16 Hlog;
   /** Parameter1.  */
   T_HMH_ParaU16 Parameter1;
} T_CEX_VnxTestParam;

/** @} */  /* _STRUCT_VNX_TESTPARAM_ */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _STRUCT_VNX_SNR_ VNX_SNR
 *  @{
 */

/** Parameter0: SNR per Subcarrier Group.

   Contains the SNR for the second out of two adjacent subcarrier groups with
   indices [N, N+1] (from a sequence of 2xLength requested array elements)
   covered with this structure.

   - Format: SNRps = -32 +(value/2)
   - Min. Value: 0D
   - Max. Value: 255D

   @note
   - Special Value: 255D; a value indicating that no measurement could be done for this
   subcarrier group because it is out of the passband or the SNR is out of range
   to be represented.
*/
#define HMH_SNR_01_MASK 0xff00u
/** Parameter0: bit offset of HMH_SNR_01_MASK.  */
#define HMH_SNR_01_POS 8
/** Parameter0: SNR per Subcarrier Group.

   Contains the SNR for the first out of two adjacent subcarrier groups with
   indices [N, N+1] (from a sequence of 2xLength requested array elements)
   covered with this structure.
   - Format: SNRps = -32 +(value/2)
   - Min. Value: 0D
   - Max. Value: 255D

   @note
   - Special Value: 255D ; a value indicating that no measurement could be done for this
   subcarrier group because it is out of the passband or the SNR is out of range
   to be represented.
   - Example: An 8-bit value of 80 corresponds to SNRps[dB]= -32+(80/2) [dB] = +8
   [dB]
*/
#define HMH_SNR_00_MASK 0x00ffu
/** Parameter0: bit offset of HMH_SNR_00_MASK.  */
#define HMH_SNR_00_POS 0
/** currently no comment available */
typedef struct
{
   /** Parameter0.  */
   T_HMH_ParaU16 Parameter0;
} T_HMH_VnxSnr;

/** @} */  /* _STRUCT_VNX_SNR_ */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _STRUCT_VNX_HLIN_ VNX_HLIN
 *  @{
 */

/** HLIN per SG structure */
typedef struct
{
   /** HLIN per Subcarrier Group, Real Part

   - Min. Value: -2exp15+1D
   - Max. Value: 2exp15-1D

   @note
   - Special Value: -32768D ;(=-2exp15) is used as a special value indicating that no measurement
   could be done for this subcarrier group because it is out of the passband or
   that the attenuation is out of range to be represented.
   */
   T_HMH_ParaS16 HlinReal;
   /** HLIN per Subcarrier Group, Imaginary Part

   - Min. Value: -2exp15+1D
   - Max. Value: 2exp15-1D

   @note
   - Special Value: -32768D ;(=-2exp15) is used as a special value indicating that no measurement
   could be done for this subcarrier group because it is out of the passband or
   that the attenuation is out of range to be represented.
   */
   T_HMH_ParaS16 HlinImag;
} T_TPH_VnxHlin;

/** @} */ /* _STRUCT_VNX_SNR_ */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _HMH_PAF_DEF_  PAF Bonding Definitions
 *  @{
 */
/** PAF Bonding: Aggregation Discovery Code (48-bit value) according to IEEE 802.3 chapter 45.2.6.8  */
typedef struct
{
    /** High Word, Bits 32-47, (Register 6.18) */
    T_HMH_ParaU16   HighWord;
    /** Mid Word, Bits 16-31, (Register 6.19) */
    T_HMH_ParaU16   MidWord;
     /** Low Word, Bits 0-15, (Register 6.20) */
    T_HMH_ParaU16   LowWord;
}T_HMH_PafDiscoveryCode;

/** @} */ /* _HMH_PAF_DEF_ */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _STRUCT_VNX_CLEAREOC_ VNX_ClearEOC
 *  @{
 */

/** Parameter0: Length of the Clear EOC Message .
   Length of the Clear EOC message in Bytes including the protocol identifier.
   - Min. Value: 2D
   - Max. Value: 510D
*/
#define HMH_LENGTH_MASK 0x03ffu
/** Parameter0: bit offset of HMH_LENGTH_MASK.  */
#define HMH_LENGTH_POS 0
/** Parameter2: Clear EOC data field.
   This is the Clear EOC data after the Protocol Identifier. Data[0] contained
   in Bits 7:0 of a 16-Bit word is the first byte that is transmitted.
*/
#define HMH_DATA_MASK 0xff00u
/** Parameter2: bit offset of HMH_DATA_MASK.  */
#define HMH_DATA_POS 8
/** currently no comment available */
typedef struct
{
   /** Parameter0.  */
   T_HMH_ParaU16 Parameter0;
   /** Protocol Identifier
   The default protocol ID identifies the SNMP protocol according to G.997.1.
   - Default Value: 814CH
   */
   T_HMH_ParaU16 ProtIdent;
} T_HMH_VnxClearEoc;

/** @} */ /* _STRUCT_VNX_CLEAREOC_ */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _STRUCT_VNX_TIME_ VNX_TIME
 *  @{
 */

/** Parameter0: Hours.  */
#define HMH_HOURS_MASK 0xFF00u
/** Parameter0: bit offset of HMH_HOURS_MASK.  */
#define HMH_HOURS_POS 8
/** Parameter0: Minutes.  */
#define HMH_MINUTES_MASK 0x00FFu
/** Parameter0: bit offset of HMH_MINUTES_MASK.  */
#define HMH_MINUTES_POS 0
/** Parameter1: Seconds.  */
#define HMH_SECONDS_MASK 0xFF00u
/** Parameter1: bit offset of HMH_SECONDS_MASK.  */
#define HMH_SECONDS_POS 8
/** currently no comment available */
typedef struct
{
   /** Parameter0. See definitions starting at @ref HMH_HOURS_MASK */
   T_HMH_ParaU16 Parameter0;
   /** Parameter1.  */
   T_HMH_ParaU16 Parameter1;
} T_HMH_VnxTime;

/** @} */  /* _STRUCT_VNX_TIME_ */


/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/** @addtogroup _APS_DEFS_  APS related Definitions
 *  @{
 */

/*===================== Command border =========================================*/
/* APS modes. Don't change the define values. Those for VDSL are the OpMode Id.  */
/**  ADSL2/2+ Mode */
#define    HMH_APS_ADSL_MODE     0
/**  VDSL2 Profile 8a */
#define    HMH_VDSL_PROFILE_8A   1
/**  VDSL2 Profile 8b */
#define    HMH_VDSL_PROFILE_8B   2
/**  VDSL2 Profile 8c */
#define    HMH_VDSL_PROFILE_8C   3
/**  VDSL2 Profile 8d */
#define    HMH_VDSL_PROFILE_8D   4
/**  VDSL2 Profile 12a */
#define    HMH_VDSL_PROFILE_12A  5
/**  VDSL2 Profile 12b */
#define    HMH_VDSL_PROFILE_12B  6
/**  VDSL2 Profile 17a */
#define    HMH_VDSL_PROFILE_17A  7
/**  VDSL2 Profile 30a */
#define    HMH_VDSL_PROFILE_30A  8

/** @} */ /*  _APS_DEFS_ */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/* invalidated doxygen group to prevent it to appear in MCAT; to be removed after removal from C-Files */
/* @addtogroup _CMD_APS_PRESELECT_DATA_SET_DEF_  Specific Definitions for CMD_APS_Preselect_Data_Set
 *  @{
 */

/** VDSL Profile Selector.
    Values:
   - @ref HMH_VDSL_PROFILE_8A
   - @ref HMH_VDSL_PROFILE_8B
   - @ref HMH_VDSL_PROFILE_8C
   - @ref HMH_VDSL_PROFILE_8D
   - @ref HMH_VDSL_PROFILE_12A
   - @ref HMH_VDSL_PROFILE_12B
   - @ref HMH_VDSL_PROFILE_17A
   - @ref HMH_VDSL_PROFILE_30A
 */
typedef T_HMH_ParaSel T_HMH_VdslProfileSel;
/** Selector Size.
    Includes the unused HMH_APS_ADSL_MODE value */
#define    HMH_VDSL_PROFILE_SEL_SIZE  9


/** Configuration values for command @ref _MSG_CMD_APS_PRESELECT_DATA_SET_. */
typedef struct
{
   /** US0 Usage.
   Configurable for Profile 12b only! Fixed values for all others:
   For 8a/b/c/d, 12a it is always TRUE, for 30a FALSE according to G.993.2.
   Lantiq specific distinction for Profile 17 between 17a: FALSE, 17b: TRUE.
   - @ref VNX_TRUE
   - @ref VNX_FALSE
   - Default Value: VNX_TRUE*/
   T_HMH_ParaU16 US0Usage;
   /** MAXNOMATPds.
   Maximum Nominal Aggregate Transmit Power (MAXNOMATPds)
   (Section 7.3.1.2.3 of G.997.1)
   - Resolution: 0.1 dBm
   - Range: 0 to 17.5 dBm (Profile 8a)
   - Range: 0 to 20.5 dBm (Profile 8b)
   - Range: 0 to 11.5 dBm (Profile 8c)
   - Range: 0 to 14.5 dBm (Profile 8d, 12a, 12b, 17a, 17b, 30a)

  - Default Value: 17.5 dBm (Profile 8a)
  - Default Value: 20.5 dBm (Profile 8b)
  - Default Value: 11.5 dBm (Profile 8c)
  - Default Value: 14.5 dBm (Profile 8d, 12a, 12b, 17a, 17b, 30a)

   @note
   - Example: 175D corresponds to 17.5 dBm
   */
   T_HMH_ParaU16 MaxnomatpTx;
   /** Maximum Usable Tone.
   Specifies the maximum subcarrier usable in both VTU-O and VTU-R in Showtime.
   It allows the user to further restrict the upper edge of the usable
   frequency range.
   The index shall always be calculated assuming 4.3125 kHz tone spacing, independent
   of the one actually used.

   - Min. Value:  256D
   - Max. Value:  6956D
   - Special Value: 0; No constraint
   - Default Value: 0;
    */
   T_HMH_ParaU16 MaxFrequency;
} T_HMH_CmdApsPreselectDataSetSingle;

/* @} */ /* _CMD_APS_PRESELECT_DATA_SET_DEF_ */
/* End of "invalidated doxygen group ... " */




/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/

/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/*===================== Command border =========================================*/

/** @addtogroup _CMD_PSD_TX_SET_DEF_  Specific Definitions for CMD_PSD_Tx_Set
 *  @{
 */

/** Selector for command CMD_PSD_Tx_Set.
    List of values starting at @ref HMH_CMD_PSD_TX_SET_SEL_VDSL2
    At the CPE for DMTscope only the value @ref HMH_CMD_PSD_TX_SET_SEL_ADSL2_ANNEX_AB
    or @ref HMH_CMD_PSD_TX_SET_SEL_ADSL2_PLUS_ANNEX_AB is applicable, depending on 
    the configured DMTscope bandwith (ADSL2 or ADSL2+). 

    */
typedef T_HMH_ParaSel T_HMH_CmdPsdTxSetSel;

/* Values for T_HMH_CmdPsdTxSetSel */
/** Selection for VDSL2. */
#define    HMH_CMD_PSD_TX_SET_SEL_VDSL2  0
/** Selection for ADSL2 Annex A and Annex B. */
#define    HMH_CMD_PSD_TX_SET_SEL_ADSL2_ANNEX_AB  1
/** Selection for ADSL2+ Annex A and Annex B. */
#define    HMH_CMD_PSD_TX_SET_SEL_ADSL2_PLUS_ANNEX_AB  2
/** Selection for ADSL2 Annex M. */
#define    HMH_CMD_PSD_TX_SET_SEL_ADSL2_ANNEX_M  3
/** Selection for ADSL2+ Annex M.*/
#define    HMH_CMD_PSD_TX_SET_SEL_ADSL2_PLUS_ANNEX_M  4
/** Selection for ADSL2 Annex I and Annex J. */
#define    HMH_CMD_PSD_TX_SET_SEL_ADSL2_ANNEX_IJ  5
/** Selection for ADSL2+ Annex I and Annex J. */
#define    HMH_CMD_PSD_TX_SET_SEL_ADSL2_PLUS_ANNEX_IJ  6
/** Selection for ADSL2 Annex L.*/
#define    HMH_CMD_PSD_TX_SET_SEL_ADSL2_ANNEX_L  7
/** Selection for ADSL1 Annex A and Annex B. */
#define    HMH_CMD_PSD_TX_SET_SEL_ADSL1_ANNEX_AB  8
/** Selection for G.Fast */
#define    HMH_CMD_PSD_TX_SET_SEL_FAST   9


/** Selector Size */
#define    HMH_CMD_PSD_TX_SET_SEL_SIZE  10



/** Configuration values for command CMD_PSD_Tx_Set.
All following parameters are usually CO MIB parameters, therefore Tx direction refers to downstream
for the following range and default values. 
At CPE (for US) it is used for DMTscope only or to further limit the upstream values received from CO.
*/
typedef struct
{
   /** MAXNOMATP.
   Maximum Nominal Aggregate Transmit Power (MAXNOMATP/MAXATP)
   (Section 7.3.1.2.3 of G.997.1)
   In case of ADSL1, the parameter is effective only if power ceiling for this
   flavour is enabled by @ref _MSG_CMD_ALGORITHM_CONTROL_SET_ , @ref HMH_8502_Power_PSD1_ENA_MASK .
   - Resolution: 0.1 dBm
   - Range: 0 to 20.5 dBm
   - Min. Value: 0D
   - Max. Value: 205D

   G.FAST-Range (profile dependant acc. to G.9701!):
   -31.0 to +8.0 dBm

   VDSL-Range (profile dependant acc. to G.993.2!):
   0 to 20.5 dBm

   ADSL-Range:
   0 to 20.4 dBm (Anx A/M/I/J/L)
   0 to 19.9 dBm (Anx B)
   - Default Value: 204D (ADSL2/2+ Annex A/M/I/J/L); 20.4 dBm for ADSL2/2+ Annex A/M/I/J/L
   - Default Value: 199D (ADSL Annex B)
     The Default value does not fit for ADSL2/2+ Annex B, here the host always
     has to write the message explicitly setting MAXNOMATP to the desired
     value, suggested: 19.9 dBm (ADSL Annex B)
   - Default Value: 200 (ADSL1);(=20.0 dBm) for ADSL1

   @note
   - Example: 175D corresponds to 17.5 dBm
   - VDSL2: The applied Tx Power is the minimum of the "Maximum aggregate 
   downstream transmit power" for a Profile according to G.993.2 (Table
   6-1/G.993.2.  VDSL2 profiles) and MAXNOMATP configured here. Thus it is
   essential to configure first exactly 1 preferred profile with
   CMD_HS_VDSL2ProfileControl at the xTU-C.
   */
   T_HMH_ParaS16 Maxnomatp;
   /** MAXNOMPSD.
   Maximum Nominal Power Spectral Density (MAXNOMPSD), (Section 7.3.1.2.1 of
   G.997.1) 
   Not applicable in ADSL1!
   - Resolution: 0.1 dBm/Hz
   Coding rule for the value to be inserted here is:  value= -10*MAXNOMPSD
   [dBm/Hz]

   G.FAST:
   - Range:   -100 to -65 dBm/Hz (G.FAST)
   - Default: -65 dBm/Hz (G.FAST) \n
   with the coding rule given corresponds to:
   - Min. Value: 650D (G.FAST)
   - Max. Value: 1000D (G.FAST)

   VDSL:
   - Range: -95 to -30 dBm/Hz (VDSL)
   - Default: -60 dBm/Hz (VDSL) 
   with the coding rule given corresponds to:
   - Default Value: 600D (VDSL)
   - Min. Value: 300D (VDSL)
   - Max. Value: 950D (VDSL)

   ADSLx:
   - Range: -80 to -40 dBm/Hz (ADSL Anx A/B/I/J/M)
   - Range: -80 to -37 dBm/Hz (ADSL Anx L)
   - Default: -40 dBm/Hz 
   with the coding rule given corresponds to:
   - Default Value: 400D (ADSL)
   - Min. Value: 370D (ADSL)
   - Max. Value: 800D (ADSL)

   @note
   - 600 corresponds to -60 dBm/Hz
   */
   T_HMH_ParaU16 Maxnompsd;
   /** NOMPSD (ADSL2/2+ only).
   Nominal Power Spectral Density \n
   Not applicable in ADSL1!
   - Resolution: 0.1 dBm/Hz
   
   Coding rule for the value to be inserted here is: value= -10*NOMPSD
   [dBm/Hz]
   
   - ADSL-Range:
     -80 to -40 dBm/Hz (Anx A/B/I/J/M) \n
     -80 to -37 dBm/Hz (Anx L)         \n
   - Default Value: -40 dBm/Hz (ADSL Annex A, B, M, I, J)
   - Default Value: -37 dBm/Hz (ADSL Annex L)
   
   with the coding rule given corresponds to (for all except Anx L):
   - Min. Value: 400D (ADSL)
   - Max. Value: 800D (ADSL)
   - Default Value: 400D (ADSL)

   @note
   NomPSD is no G.997.1 configuration parameter. It offers the possibility to
   limit the upper bound of EXTGI since EXTGI has to be in the range [0,
   MaxNomPSD - NomPSD]. Therefore the absolute value of NomPSD has to be smaller
   than or equal to the absolute value of MaxNomPSD. The maximum EXTGI value
   depends on the transmitter capabilities. As long as no value for a specific
   FW version has been communicated by the manufacturer, NomPSD has to be set to
   the same value as MaxNomPSD (i.e. EXTGI = 0 dB).
   */
   T_HMH_ParaU16 Nompsd;
   /** MAXNOMATP during Training (ADSL only).
   Not applicable in ADSL1!
   - Resolution: 0.1 dBm
   
   ADSL-Range:
   - 0 to 21.4 dBm (Anx A/M/I/J/L)
   - 0 to 20.9 dBm (Anx B)
   - Default: 21.4 dBm (ADSL Annex A/M/I/J/L)
   - The Default value does not fit for Annex B, here the host always has to
     write the message explicitly setting MaxNomAtpTrain to the desired value,
     suggested: 20.9 dBm (ADSL Annex B).
   - Min. Value: 0D (Anx A/M/I/J/L)
   - Max. Value: 214D (Anx A/M/I/J/L)
   - Default Value: 21.4 (Anx A/M/I/J/L)
   - Min. Value: 0D (ADSL Annex B)
   - Max. Value: 209D (ADSL Annex B)
   */
   T_HMH_ParaU16 MaxNomAtpTrain ;
} T_HMH_PsdTxSetup;

/** @} */ /* _CMD_PSD_TX_SET_DEF_ */


/*===================== Command border =========================================*/

/** @addtogroup _HMH_CMD_PSD_BREAKPOINTS_RX_SET_DEF_  Specific Definitions for CMD_PSD_Breakpoints_Rx_Set
 *  @{
 */

/** Selector for command CMD_PSD_Breakpoints_Rx_Set.
    List of values starting at @ref HMH_CMD_PSD_BREAKPOINTS_RX_SET_SEL_VDSL2 */
typedef T_HMH_ParaSel T_HMH_CmdPsdBreakpointsRxSetSel;

/* Values for T_HMH_CmdPsdBreakpointsRxSetSel */
/** Selection for VDSL2. */
#define    HMH_CMD_PSD_BREAKPOINTS_RX_SET_SEL_VDSL2  0
/** Selection for G.FAST */
#define    HMH_CMD_PSD_BREAKPOINTS_RX_SET_SEL_FAST  1


/** Selector Size */
#define    HMH_CMD_PSD_BREAKPOINTS_RX_SET_SEL_SIZE  2

/**
    Transmit PSD Breakpoint definition for the receive direction.

    @note
    Since configured at the CO side for normal operation, the listed ranges
    of all parameters refer to upstream as receive direction.
*/
typedef struct
{
    /** Number of Breakpoints.
        Number of breakpoints for transmit PSD.
        - Min. Value: 1D
        - Max. Value: 32D
    */
    T_HMH_ParaU16 NumBrkpts;
    /** PSD Breakpoint Descriptor RX.
    Breakpoint descriptor for maximum transmit PSD definition for the receive
    direction consisting of the tone index and PSD level of the tone. Values for
    the PSD level are coded in 0.5 dB steps.  Coding rule for the PSD is:
    PSDus=(MAXNOMPSDus[dBm/Hz] - 0.5*level[dB])  resulting in the following
    range for "level":
    - Min. Value: 0D
    - Max. Value: 164D
    
    @note
    - Example: For MAXNOMPSDus=-38 dBm/Hz, a value of 164D for level corresponds to
    -120 dBm/Hz for RxPSDus.
    */
    T_HMH_VnxPsdBreak Breakpoint[32];
} T_HMH_CmdPsdBreakpointsRxSetSingle;

/** @} */ /* _HMH_CMD_PSD_BREAKPOINTS_RX_SET_DEF_ */

/*===================== Command border =========================================*/

/** @addtogroup _HMH_CMD_PSD_BREAKPOINTS_TX_SET_DEF_  Specific Definitions for CMD_PSD_Breakpoints_Tx_Set
 *  @{
 */

/** Selector for command CMD_PSD_Breakpoints_Tx_Set.
    List of values starting at @ref HMH_CMD_PSD_BREAKPOINTS_TX_SET_SEL_VDSL2 */
typedef T_HMH_ParaSel T_HMH_CmdPsdBreakpointsTxSetSel;

/* Values for T_HMH_CmdPsdBreakpointsTxSetSel */
/** Selection for VDSL2 */
#define    HMH_CMD_PSD_BREAKPOINTS_TX_SET_SEL_VDSL2  0
/** Selection for G.FAST */
#define    HMH_CMD_PSD_BREAKPOINTS_TX_SET_SEL_FAST  1

/** Selector Size */
#define    HMH_CMD_PSD_BREAKPOINTS_TX_SET_SEL_SIZE  2

/**
    Transmit PSD Breakpoint definition for the transmit direction.

    @note
    Since configured at the CO side for normal operation, the listed ranges
    of all parameters refer to downstream as transmit direction.
*/
typedef struct
{
    /** Number of Breakpoints.
        Number of breakpoints for transmit PSD.
       
       G.FAST: 
       - Min. Value: 2D
       - Max. Value: 32D

       VDSL: 
       - Min. Value: 2D
       - Max. Value: 48D
   */
   T_HMH_ParaU16 NumBrkpts;
   /** PSD Breakpoint Descriptor TX.
   Breakpoint descriptor for maximum transmit PSD definition for the transmit
   direction  consisting of the tone index and PSD level of the tone. Values for the
   PSD level are coded in 0.5 dB steps.  Coding rule for the transmit PSD is:
   TxPSDds=(MAXNOMPSDds[dBm/Hz] - 0.5*level[dB])  resulting in the following
   range for "level":
   - Min. Value: 0D
   - Max. Value: 164D

   - Default PSD for G.FAST is the Limit PSD Mask for 106 MHz profiles as defined in 
     chapter 7.2.1 of G.9700.
     
   @note
   - Example: For MAXNOMPSDds=-38 dBm/Hz, a value of 164D for level corresponds to
   -120 dBm/Hz for TxPSDds.
   */
   T_HMH_VnxPsdBreak Breakpoint[48];
} T_HMH_CmdPsdBreakpointsTxSetSingle;

/** @} */ /* _HMH_CMD_PSD_BREAKPOINTS_TX_SET_DEF_ */
/*===================== Command border =========================================*/

/** @addtogroup _CMD_PSD_RX_SET_DEF_  Specific Definitions for CMD_PSD_Rx_Set
 *  @{
 */
/** Selector for command CMD_PSD_Rx_Set.
    List of values starting at @ref HMH_CMD_PSD_RX_SET_SEL_VDSL2
*/
typedef T_HMH_ParaSel T_HMH_CmdPsdRxSetSel;
/* Values for T_HMH_CmdPsdRxSetSel */
/** Selection for VDSL2.*/
#define    HMH_CMD_PSD_RX_SET_SEL_VDSL2  0
/** Selection for ADSL2 Annex A and Annex B */
#define    HMH_CMD_PSD_RX_SET_SEL_ADSL2_ANNEX_AB  1
/** Selection for ADSL2+ Annex A and Annex B */
#define    HMH_CMD_PSD_RX_SET_SEL_ADSL2_PLUS_ANNEX_AB  2
/** Selection for ADSL2 Annex M */
#define    HMH_CMD_PSD_RX_SET_SEL_ADSL2_ANNEX_M  3
/** Selection for ADSL2+ Annex M */
#define    HMH_CMD_PSD_RX_SET_SEL_ADSL2_PLUS_ANNEX_M  4
/** Selection for ADSL2 Annex I and Annex J */
#define    HMH_CMD_PSD_RX_SET_SEL_ADSL2_ANNEX_IJ  5
/** Selection for ADSL2+ Annex I and Annex J */
#define    HMH_CMD_PSD_RX_SET_SEL_ADSL2_PLUS_ANNEX_IJ  6
/** Selection for ADSL2 Annex L upstream mask 1 */
#define    HMH_CMD_PSD_RX_SET_SEL_ADSL2_ANNEX_L_US_MASK_1  7
/** Selection for ADSL2 Annex L upstream mask 2 */
#define    HMH_CMD_PSD_RX_SET_SEL_ADSL2_ANNEX_L_US_MASK_2  8
/** Selection for G.FAST */
#define    HMH_CMD_PSD_RX_SET_SEL_FAST  9

/** Selector Size */
#define    HMH_CMD_PSD_RX_SET_SEL_SIZE  10



/** Configuration values for command CMD_PSD_Rx_Set.
All following parameters are CO MIB parameters, so Rx direction refers to upstream
for the following range and default values.
*/
typedef struct
{
   /** MAXNOMATP.
   Maximum Nominal Aggregate Transmit Power (MAXNOMATPus) \n
   (Section 7.3.1.2.4 of G.997.1)
   - Resolution: 0.1 dBm
   
   G.FAST Range: -31.0 to +8.0 dBm
   - Min. Value: -310D
   - Max. Value: 80D
   - Default: 40D

   VDSL Range: 0 to 14.5 dBm
   - Min. Value: 0D
   - Max. Value: 145D

   ADSL Range (Not applicable in ADSL1!): \n
     0 to 12.5 dBm (ADSL Annex A, L, M) \n
     0 to 13.3 dBm (ADSL Annex B, I)    \n
     0 to 13.4 dBm (ADSL Annex J)
   - Default (ADSL Annex A, L, M): 12.5 dBm
   - Default (ADSL Annex I): 13.3 dBm

   For Annexes B,J the FW default values of Annex A,I are not optimal. Here the host
   always has to write the message explicitly setting MaxnomatpUs to the desired
   value, suggested are:
   - 13.3 dBm (ADSL Annex B) \n
   - 13.4 dBm (ADSL Annex J)
   */
   T_HMH_ParaS16 Maxnomatp;
    /** MAXNOMPSD.
   Maximum Nominal Power Spectral Density (MAXNOMPSDus), (Section 7.3.1.2.2 of
   G.997.1)
   Not applicable in ADSL1!
   - Resolution: 0.1 dBm/Hz
   Coding rule for the value to be inserted here is:  value= -10*MAXNOMPSD
   [dBm/Hz]

   G.FAST Range: -100 to -65 dBm/Hz
   - Default: -65 dBm/Hz (G.FAST)
   with the coding rule given corresponds to:
   - Min. Value: 650D (G.FAST)
   - Max. Value: 1000D (G.FAST)

   - VDSL-Range: -95 to -30 dBm/Hz
   - Default: -60 dBm/Hz
   with the coding rule given corresponds to:
   - Default Value: 600D
   - Min. Value: 300D
   - Max. Value: 950D

   - ADSL-Range: \n
     -80 to -38 dBm/Hz (Anx A/B/I/J/M) 
     -80 to -36.4 dBm/Hz (Anx L Mask 1)
     -80 to -32.9 dBm/Hz (Anx L Mask 2)
   - Default: -38 dBm/Hz \n
   with the coding rule given corresponds to:
   - Default Value: 380D
   - Min. Value: 329D
   - Max. Value: 800D

   @note
   - 600 corresponds to -60 dBm/Hz
   */
   T_HMH_ParaU16 Maxnompsd;
   /** NOMPSD (ADSL2/2+ only).
   Nominal Power Spectral Density in Rx direction.
   Not applicable in ADSL1!
   - Resolution: 0.1 dBm/Hz
   
   Coding rule for the value to be inserted here is: value= -10*NOMPSD
   [dBm/Hz]
   
   -ADSL-Range:
   
     -80 to -38 dBm/Hz (Anx A/B/I/J/M) 

     -80 to -36.4 dBm/Hz (Anx L Mask 1)

     -80 to -32.9 dBm/Hz (Anx L Mask 2)
   - Default: -38 dBm/Hz
   with the coding rule given corresponds to:
   - Default Value: 380D
   - Min. Value: 329D
   - Max. Value: 800D

   @note
   NomPSD is no G.997.1 configuration parameter. It offers the possibility to
   limit the upper bound of EXTGI since EXTGI has to be in the range [0,
   MaxNomPSD - NomPSD]. Therefore the absolute value of NomPSD has to be smaller
   than or equal to the absolute value of MaxNomPSD. The maximum EXTGI value
   depends on the transmitter capabilities. As long as no value for a specific
   FW version has been communicated by the manufacturer, NomPSD has to be set to
   the same value as MaxNomPSD (i.e. EXTGI = 0 dB).
   */
   T_HMH_ParaU16 Nompsd;
   /** MAXRXPWR (ADSL only).
   Maximum Aggregate Receive Power
   (Section 7.3.1.2.5 of G.997.1)
   - Resolution: 0.1 dBm

   Range:
   -  -25.5 to 12.5 dBm (ADSL Annex A, L, M) 
   -  -25.5 to 13.3 dBm (ADSL Annex B, I) 
   -  -25.5 to 13.4 dBm (ADSL Annex J) 

   Special Value: 7FFFH;  = "No limit"
   - Default: 12.5 dBm (ADSL Annex A/M)
   - Default: 13.3 dBm (ADSL Annex I)
   - Default: 12.5 dBm (ADSL Annex L, Mask 1 and 2)
   
   For Annexes B,J the FW default values of Annex A,I are not optimal. Here the host
   always has to write the message explicitly setting MaxrxpwrUs to the desired
   value; suggested:
   - 13.3 dBm (ADSL Annex B)
   - 13.4 dBm (ADSL Annex J)
   */
   T_HMH_ParaS16 Maxrxpwr;
} T_HMH_PsdRxSetup;

/** @} */ /* _CMD_PSD_RX_SET_DEF_ */

/*===================== Command border =========================================*/
/** @addtogroup _CMD_TSSI_TX_ADSL_SET_DEF_  Specific Definitions for CMD_Tssi_Tx_Adsl_Set
 *  @{
 */

/** Selector for command CMD_Tssi_Tx_Adsl_Set.
    List of values starting at @ref HMH_CMD_TSSI_TX_ADSL_SET_SEL_ADSL2_ANNEX_AB
    At the CPE for DMTscope only the value @ref HMH_CMD_TSSI_TX_ADSL_SET_SEL_ADSL2_ANNEX_AB
    or @ref HMH_CMD_TSSI_TX_ADSL_SET_SEL_ADSL2_PLUS_ANNEX_AB is applicable, depending on 
    the configured DMTscope bandwith (ADSL2 or ADSL2+). 
*/
typedef T_HMH_ParaSel T_HMH_CmdTssiTxAdslSetSel;
/* Values for T_HMH_CmdTssiTxAdslSetSel */
/** Selection for ADSL2 Annex A and Annex B */
#define    HMH_CMD_TSSI_TX_ADSL_SET_SEL_ADSL2_ANNEX_AB  0
/** Selection for ADSL2+ Annex A and Annex B */
#define    HMH_CMD_TSSI_TX_ADSL_SET_SEL_ADSL2_PLUS_ANNEX_AB  1
/** Selection for ADSL2 Annex M */
#define    HMH_CMD_TSSI_TX_ADSL_SET_SEL_ADSL2_ANNEX_M  2
/** Selection for ADSL2+ Annex M */
#define    HMH_CMD_TSSI_TX_ADSL_SET_SEL_ADSL2_PLUS_ANNEX_M  3
/** Selection for ADSL2 Annex I and Annex J */
#define    HMH_CMD_TSSI_TX_ADSL_SET_SEL_ADSL2_ANNEX_IJ  4
/** Selection for ADSL2+ Annex I and Annex J */
#define    HMH_CMD_TSSI_TX_ADSL_SET_SEL_ADSL2_PLUS_ANNEX_IJ  5
/** Selection for ADSL2 Annex L */
#define    HMH_CMD_TSSI_TX_ADSL_SET_SEL_ADSL2_ANNEX_L  6
/** Selector Size */
#define    HMH_CMD_TSSI_TX_ADSL_SET_SEL_SIZE  7


#define HMH_NUM_TSSI_TX_ARRAY_SIZE 40

/** Configuration values for command CMD_Tssi_Tx_ADSL_Set */
typedef struct
{
    /** Number of Breakpoints.
       The number of breakpoints.
       - Min. Value: 1D
       - Max. Value: 60D
    */
    T_HMH_ParaU16 NumBrkpts;
   /** TSSI Breakpoints.

   The TSSI breakpoints with tone index, transmit spectrum shaping value (tssi)
   and "supported set" indication. The tssi value is given in -0.5dB steps and
   ranging from 0 to 127 with 126 and 127 being special values.

   127 is indicating that the subcarrier is not transmitted and 126 is
   indicating that the tssi value on this subcarrier shall be interpolated
   according to table 8-20/992.3.

   0 corresponds to 0 dB and 125 corresponds to - 62.5 dB.

    - see @ref HMH_NUM_TSSI_TX_ARRAY_SIZE for array size

   */
   T_HMH_VnxTssiBreak TssiBreakpt[HMH_NUM_TSSI_TX_ARRAY_SIZE];
} T_HMH_CmdTssiTxAdslSetSingle;

/** @} */ /* _CMD_TSSI_TX_ADSL_SET_DEF_ */

/*===================== Command border =========================================*/

/** @addtogroup _CMD_NOISE_MARGIN_SET_DEF_  Specific Definitions for CMD_Noise_Margin_Set
 *  @{
 */

/** Selector for command CMD_Noise_Margin_Set.
    List of values starting at @ref HMH_CMD_NOISE_MARGIN_SET_SEL_XDSL */
typedef T_HMH_ParaSel T_HMH_CmdNoiseMarginSetSel;

/* Values for T_HMH_CmdNoiseMarginSetSel */
/** Selection for VDSL2 */
#define    HMH_CMD_NOISE_MARGIN_SET_SEL_XDSL  0
/** Selection for G.FAST */
#define    HMH_CMD_NOISE_MARGIN_SET_SEL_FAST   1


/** Selector Size */
#define    HMH_CMD_NOISE_MARGIN_SET_SEL_SIZE   2

/** Noise Margin Configuration Parameters  */
typedef struct
{
       /** Noise Margin Configuration Parameter: TARSNRMds.
       Target Noise Margin for downstream direction (TARSNRMds); Section 7.3.1.3.1
       of G.997.1
       - Resolution: 0.1 dB
       - Range: 0 to 31 dB
       - Default Value: 6.0 dB
       The format of the parameter is 10*TARSNRMds[dB], resulting in
       - Min. Value: 0D
       - Max. Value: 310D
       - Default Value: 3CH

       @note
       - 3CH =60D= 6 dB
       */
       T_HMH_ParaU16 TarsnrmDs;
       /** Noise Margin Configuration Parameter: TARSNRMus.
       Target Noise Margin for upstream direction (TARSNRMus); Section 7.3.1.3.2 of
       G.997.1
       - Range: 0 to 31 dB
       - Resolution: 0.1 dB
       - Default Value: 6.0 dB
       The format of the parameter is 10*TARSNRMus[dB], resulting in
       - Min. Value: 0D
       - Max. Value: 310D
       - Default Value: 3CH

       @note
       - 3CH =60D = 6 dB
       */
       T_HMH_ParaU16 TarsnrmUs;
       /** Noise Margin Configuration Parameter: MAXSNRMds.
       Maximum Noise Margin for downstream direction (MAXSNRMds); Section 7.3.1.3.3
       of G.997.1
       - Range: 0 to 31 dB
       - Resolution: 0.1 dB
       - Default: 31.0 dB
       The format of the parameter is 10*MAXSNRMds[dB], resulting in
       - Min. Value: 0D
       - Max. Value: 310D
       - Default Value: 310D
       - Special Value: FFFFH(VDSL); No limit is to be applied

       @note
       - 3CH =60D = 6 dB
       */
       T_HMH_ParaU16 MaxsnrmDs;
       /** Noise Margin Configuration Parameter: MAXSNRMus.
       Maximum Noise Margin for upstream direction (MAXSNRMus); Section 7.3.1.3.4 of
       G.997.1
       Not applicable in VDSL1!
       - Range: 0 to 31 dB
       - Resolution: 0.1 dB
       - Default Value: 31.0 dB
       The format of the parameter is 10*MAXSNRMus[dB], resulting in
       - Min. Value: 0D
       - Max. Value: 310D
       - Default Value: 310D
       - Special Values: FFFFH(VDSL); No limit is to be applied
       */
       T_HMH_ParaU16 MaxsnrmUs;
       /** Noise Margin Configuration Parameter: MINSNRMds.
       Minimum Noise Margin for downstream direction (MINSNRMds); Section 7.3.1.3.5
       of G.997.1
       - Range: 0 to 31 dB
       - Resolution: 0.1 dB
       - Default Value: 0 dB
       The format of the parameter is 10*MINSNRMds[dB], resulting in
       - Default Value: 0D
       - Min. Value: 0D
       - Max. Value: 310D
       - Default Value: 0D
       */
       T_HMH_ParaU16 MinsnrmDs;
       /** Noise Margin Configuration Parameter: MINSNRMus.
       Minimum Noise Margin for upstream direction (MINSNRMus); Section 7.3.1.3.6 of
       G.997.1
       - Default Value: 0 dB
       - Range: 0 to 31 dB
       - Resolution: 0.1 dB
       The format of the parameter is 10*MINSNRMus[dB], resulting in
       - Default Value: 0D
       - Min. Value: 0D
       - Max. Value: 310D
       */
       T_HMH_ParaU16 MinsnrmUs;
} T_HMH_CmdNoiseMarginSetSingle;

/** @} */ /* _CMD_NOISE_MARGIN_SET_DEF_ */

/*===================== Command border =========================================*/
/** @addtogroup _CMD_TSSI_RX_ADSL_SET_DEF_  Specific Definitions for CMD_Tssi_Rx_ADSL_Set
 *  @{
 */

/** Selector for command CMD_Tssi_Rx_ADSL_Set.
    List of values starting at @ref HMH_CMD_TSSI_RX_ADSL_SET_SEL_ADSL2_ANNEX_ALB
*/

typedef T_HMH_ParaSel T_HMH_CmdTssiRxAdslSetSel;
/* Values for T_HMH_CmdTssiRxAdslSetSel */
/** Selection for ADSL2 Annex A, Annex B and Annex L */
#define    HMH_CMD_TSSI_RX_ADSL_SET_SEL_ADSL2_ANNEX_ALB  0
/** Selection for ADSL2+ Annex A and Annex B */
#define    HMH_CMD_TSSI_RX_ADSL_SET_SEL_ADSL2_PLUS_ANNEX_AB  1
/** Selection for ADSL2 Annex M */
#define    HMH_CMD_TSSI_RX_ADSL_SET_SEL_ADSL2_ANNEX_M  2
/** Selection for ADSL2+ Annex M */
#define    HMH_CMD_TSSI_RX_ADSL_SET_SEL_ADSL2_PLUS_ANNEX_M  3
/** Selection for ADSL2 Annex I and Annex J */
#define    HMH_CMD_TSSI_RX_ADSL_SET_SEL_ADSL2_ANNEX_IJ  4
/** Selection for ADSL2+ Annex I and Annex J */
#define    HMH_CMD_TSSI_RX_ADSL_SET_SEL_ADSL2_PLUS_ANNEX_IJ  5
/** Selector Size */
#define    HMH_CMD_TSSI_RX_ADSL_SET_SEL_SIZE  6

/* FW check not to appear in MCAT */
#if ((HMH_CMD_PSD_RX_SET_SEL_ADSL2_ANNEX_AB != 1) || \
     (HMH_CMD_PSD_RX_SET_SEL_ADSL2_ANNEX_L_US_MASK_2 != 8) || \
     (HMH_CMD_PSD_TX_SET_SEL_ADSL2_ANNEX_AB != HMH_CMD_PSD_RX_SET_SEL_ADSL2_ANNEX_AB) || \
     (HMH_CMD_PSD_TX_SET_SEL_ADSL2_ANNEX_L != HMH_CMD_PSD_RX_SET_SEL_ADSL2_ANNEX_L_US_MASK_1) || \
     (HMH_CMD_TSSI_TX_ADSL_SET_SEL_ADSL2_ANNEX_AB != (HMH_CMD_PSD_RX_SET_SEL_ADSL2_ANNEX_AB-1)) || \
     (HMH_CMD_TSSI_TX_ADSL_SET_SEL_ADSL2_ANNEX_L != (HMH_CMD_PSD_RX_SET_SEL_ADSL2_ANNEX_L_US_MASK_1 - 1)) || \
     (HMH_CMD_TSSI_RX_ADSL_SET_SEL_ADSL2_ANNEX_ALB != (HMH_CMD_PSD_RX_SET_SEL_ADSL2_ANNEX_AB-1)) || \
     (HMH_CMD_TSSI_RX_ADSL_SET_SEL_ADSL2_PLUS_ANNEX_IJ != (HMH_CMD_PSD_RX_SET_SEL_ADSL2_PLUS_ANNEX_IJ-1)))
    #error This line will produce an error if the condition is true!!
#endif


#define HMH_NUM_TSSI_RX_ARRAY_SIZE 20

/** Configuration parameters for command CMD_Tssi_Rx_ADSL_Set */
typedef struct
{
    /** Number of Breakpoints.
       The number of breakpoints.
       - Min. Value: 1D
       - Max. Value: 20D
    */
   T_HMH_ParaU16 NumBrkpts;
   /** TSSI Breakpoints.

   The TSSI breakpoints with tone index, transmit spectrum shaping value (tssi)
   and "supported set" indication. The only possible tssi value ("level" in
   VNX_TSSIbreak_t) in Rx are: 0 corresponding to 0 dB

   127 indicating that the subcarrier is not transmitted

   @note
   - There is a correlation between the supported set indicator Si
     and the Rx tssi: 
     
    a) Si=0, tssi=127 
    
    b) Si=1, tssi=0
   */
   T_HMH_VnxTssiBreak TssiBreakpt[HMH_NUM_TSSI_RX_ARRAY_SIZE];
} T_HMH_CmdTssiRxAdslSetSingle;

/** @} */ /* _CMD_TSSI_RX_ADSL_SET_DEF_ */


/*===================== Command border =========================================*/
/** @addtogroup _T_HMH_CMDADSLMASKUSSELECTSEL_DEF_  Selector T_HMH_CmdAdslMaskRxSelectSel
 *  @{
 */

/** Selector for command CMD_ADSL_Mask_Rx_Select.
    List of values starting at @ref HMH_CMD_ADSL_MASK_RX_SELECT_SEL_ADSL2_ANNEX_M
*/
typedef T_HMH_ParaSel T_HMH_CmdAdslMaskRxSelectSel;
/* Values for T_HMH_CmdAdslMaskRxSelectSel */
/** Selection for ADSL2 Annex M.*/
#define    HMH_CMD_ADSL_MASK_RX_SELECT_SEL_ADSL2_ANNEX_M  0
/** Selection for ADSL2 Annex J.*/
#define    HMH_CMD_ADSL_MASK_RX_SELECT_SEL_ADSL2_ANNEX_J  1
/** Selection for ADSL2+ Annex M.*/
#define    HMH_CMD_ADSL_MASK_RX_SELECT_SEL_ADSL2_PLUS_ANNEX_M  2
/** Selection for ADSL2+ Annex J.*/
#define    HMH_CMD_ADSL_MASK_RX_SELECT_SEL_ADSL2_PLUS_ANNEX_J  3
/** Selector Size */
#define    HMH_CMD_ADSL_MASK_RX_SELECT_SEL_SIZE  4

/** @} */ /* _T_HMH_CMDADSLMASKRXSELECTSEL_DEF_ */

/*===================== Command border =========================================*/
/** @addtogroup _CMD_ADSL_PSD_SHAPE_RX_SET_DEF_  Specific Definitions for CMD_ADSL_PSD_Shape_Rx_Set
 *  @{
 */

/** Selector for command CMD_ADSL_PSD_Shape_Rx_Set.
    List of values starting at @ref HMH_CMD_ADSL_PSD_SHAPE_RX_SET_SEL_ADSL_ADSL2_PLUS_ANNEX_MJ
*/
typedef T_HMH_ParaSel T_HMH_CmdAdslPsdShapeRxSetSel;
/* Values for T_HMH_CmdAdslPsdShapeRxSetSel */
/** Selection for ADSL2/ADSL2+ Annex M and Annex J */
#define    HMH_CMD_ADSL_PSD_SHAPE_RX_SET_SEL_ADSL_ADSL2_PLUS_ANNEX_MJ  0
/** Selector Size */
#define    HMH_CMD_ADSL_PSD_SHAPE_RX_SET_SEL_SIZE  1


#define HMH_CMD_ADSL_PSD_SHAPE_RX_SET_ARRAY_SIZE 4

/** Parameter1: Handshake Control.
   Enable/Disable sending of spectrum bounds parameters for the receive direction in Handshake
   (which is upstream at CO).
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8D13_HS_ENABLE_MASK 0x8000u
/** Parameter1: bit offset of HMH_8D13_HS_ENABLE_MASK.  */
#define HMH_8D13_HS_ENABLE_POS 15

/** Configuration parameters for command CMD_ADSL_PSD_Shape_Rx_Set */
typedef struct
{
   /** Parameter1.  */
   T_HMH_ParaU16 Parameter1;
   /** Number of breakpoints.
   Number of breakpoints for transmit PSD mask
   - Min. Value: 1D
   - Max. Value: 4D
   - Default Value: 2D
   */
   T_HMH_ParaU16 NumBreakPts;
   /** Breakpoint Descriptor PSDMASKus.
   Breakpoint Descriptor for upstream transmit PSD mask definition consisting of
   the tone index and PSD level of the tone.
   Breakpoints are in ascending order of tone index (range: 1 to 64). The PSD
   level is coded as the attenuation relative to MAXNOMPSus+3.5dB. The
   attenuation shall be coded in steps of 0.5dB, ranging from 0dB to 24dB. At
   least one breakpoint shall be coded with 0dB.
   PSDMASKus=(MAXNOMPSDus[dBm/Hz] +3.5[dB] - 0.5*level[dB]) with the following
   range for "level":
   - Min. Value: 0D
   - Max. Value: 48D
   - Default values (Annex M):
     1. Tone 6: level=0
     2. Tone 64: level=0
   @note
   - Example: For MAXNOMPSDus=-38 dBm/Hz, a value of 48D for level corresponds to
     -38 +3.5 -0.5*48= -58.5 dBm/Hz for PSDMASKus.
   - see @ref HMH_CMD_ADSL_PSD_SHAPE_RX_SET_ARRAY_SIZE for array size.
   */
   T_HMH_VnxPsdBreak Breakpoint[HMH_CMD_ADSL_PSD_SHAPE_RX_SET_ARRAY_SIZE];
} T_HMH_CmdAdslPsdShapeRxSetSingle;

/** @} */ /* _CMD_ADSL_PSD_SHAPE_RX_SET_DEF_ */

/*===================== Command border =========================================*/
/** @addtogroup _CMD_BEARER_CH_TX_O_SET_DEF_  Specific Definitions for CMD_Bearer_Ch_Tx_O_Set
 *  @{
 */

/** Selector for command CMD_Bearer_Ch_Tx_O_Set.
    List of values starting at @ref HMH_CMD_BEARER_CH_TX_O_SET_BC0_A1_NO_ROC
*/
typedef T_HMH_ParaSel T_HMH_CmdBearerChTxOSetSel;
/* Values for T_HMH_CmdBearerChTxOSetSel */
/** Selection for Bearer Channel 0 (BC0), ADSL1 */
#define    HMH_CMD_BEARER_CH_TX_O_SET_BC0_A1_NO_ROC  0
/** Selection for BC0, ADSL2 */
#define    HMH_CMD_BEARER_CH_TX_O_SET_BC0_A2_NO_ROC  1
/** Selection for BC0, ADSL2+ */
#define    HMH_CMD_BEARER_CH_TX_O_SET_BC0_A2P_NO_ROC  2
/** Selection for BC0, VDSL2 */
#define    HMH_CMD_BEARER_CH_TX_O_SET_BC0_VDSL_NO_ROC  3
/** Selection for No BC, VDSL2, Robust Overhead Channel (ROC) */
#define    HMH_CMD_BEARER_CH_TX_O_SET_NO_BC_VDSL_ROC  4
/** Selector Size */
#define    HMH_CMD_BEARER_CH_TX_O_SET_SEL_SIZE  5


/** Parameter1: TPS-TC Type

    @ref HMH_TPS_TC_TYPE_PTM
    @ref HMH_TPS_TC_TYPE_ATM
    @ref HMH_TPS_TC_TYPE_PTM_ATM
    - Default Value: @ref HMH_TPS_TC_TYPE_PTM (VDSL)
    - Default Value: @ref HMH_TPS_TC_TYPE_ATM (ADSL)

    \internal @note 3rd bit just in case we have to add STM.
*/
#define HMH_8800_TX_TPS_TC_TYPE_MASK 0x0007u
/** Parameter1: bit offset of HMH_8800_TX_TPS_TC_TYPE_MASK.  */
#define HMH_8800_TX_TPS_TC_TYPE_POS 0

/** Parameter6: Maximum BER (ADSL only).
   Maximum allowed BER:

   - @ref MAX_BER3
   - @ref MAX_BER5
   - @ref MAX_BER7

   - Default Value: 2D (ADSL)
   - Default Value: 0 (VDSL) ; "Reserved"
*/
#define HMH_8800_TX_BER_MASK 0x0003u
/** Parameter6: bit offset of HMH_8800_TX_BER_MASK.  */
#define HMH_8800_TX_BER_POS 0
/** Parameter11: Bonding Member Candidate (BMC) for IMA+ (ATM only).

   - @ref VNX_ENABLE, The bearer channel shall be a BMC.
   - @ref VNX_DISABLE, The bearer channel shall not be a BMC.

   - Default Value: @ref VNX_DISABLE

   @note
   Relevant only in case of IMA+; otherwise reserved
*/
#define HMH_8800_TX_BMC_IMA_PLUS_MASK 0x0040u
/** Parameter11: bit offset of HMH_8800_TX_BMC_IMA_PLUS_MASK.  */
#define HMH_8800_TX_BMC_IMA_PLUS_POS 6
/** Parameter11: IMA Operation Mode Enable (ADSL2/2+ with ATM only).
    IMA Operation Mode Enable bit with function according to
    7.3.4.1/G.997.1. If enabled no cell discarding is applied after cell
    delineation (neither IDLE nor HEC errored cells). If disabled, received
    IDLE cells are dropped and all cells with HEC error are discarded.

   - @ref VNX_ENABLE
   - @ref VNX_DISABLE

   - Default Value: @ref VNX_DISABLE

   @note
   This bit is not related to IMA+ functionality! .
*/
#define HMH_8800_TX_IMA_MASK 0x0020u
/** Parameter11: bit offset of HMH_8800_TX_IMA_MASK.  */
#define HMH_8800_TX_IMA_POS 5
/** Parameter11: "PRE-EMPTION" OPTION (PTM only).
   TPS-TC option "pre-emption"

   - NOT_SUPPORTED
*/
#define HMH_8800_TX_PREEMPT_MASK 0x0010u
/** Parameter11: bit offset of HMH_8800_TX_PREEMPT_MASK.  */
#define HMH_8800_TX_PREEMPT_POS 4
/** Parameter11: "SHORT PACKETS" OPTION (PTM only).
   TPS-TC option "short packets"

   - NOT_SUPPORTED
*/
#define HMH_8800_TX_SHORT_PACKET_MASK 0x0008u
/** Parameter11: bit offset of HMH_8800_TX_SHORT_PACKET_MASK.  */
#define HMH_8800_TX_SHORT_PACKET_POS 3

/**
    @note
    VDSL: For short loop lengths less or equal to 90m (300 ft) in conjunction with a symbol rate of 4 kHz, the Maximum Data
    Rate should not be configured greater than 90 MBit/s (DS) and 30 MBit/s (US).
*/

/** Bearer channel configuration parameters for transmit direction.

    @note
    Since configured at the CO side, the listed ranges and default values of all
    parameters refer to downstream as transmit direction.
*/
typedef struct
{
    /** Parameter1.
    Bitmap starting at @ref HMH_8800_TX_TPS_TC_TYPE_MASK
    */
    T_HMH_ParaU16 Parameter1;
    /** Initialization Policy.
    (VDSL, ADSL2/2+)
    Channel initialization policy (CIPOLICY) to be applied: for the tranceiver
    configuration.
    (Sections 7.3.2.10 of G.997.1, 7.10.2 of G.992.3 Amd1-LC, 12.3.7 of G.993.2)
    - @ref MAX_NETRATE (CIPOLICY 0)
    - @ref MAX_INP (CIPOLICY 1)
    - @ref MAX_NETRATE_THEN_SNRM (CIPOLICY 2)
    - Default Value: @ref MAX_NETRATE

    @note
    For G.FAST G.9701 standardized only CIPOLICY=0 so far. 
   */
    T_HMH_ParaU16 Policy;
    /** Minimum Data Rate.
    Minimum net data rate in multiples of 4 kbit/s.
    - Default Value: 8H (ADSL)
    - Default Value: 0H (VDSL)
    
    @note
    - The ADSL default value 8H corresponds to 32 kbit/s.
    */
    T_HMH_ParaU32 MinRate;
    /** Maximum Data Rate.
    Maximum net data rate in multiples of 4 kbit/s.
    - Default Value: 17318H (VDSL) ; corresponds to 380 MBit/s)
    - Default Value: 1FF8H (ADSL2+) ; corresponds to 32.736 MBit/s)
    - Default Value: 0FF8H (ADSL1 ; ADSL2); corresponds to 16.352 MBit/s)
    
    */
    T_HMH_ParaU32 MaxRate;
    /** Minimum Reserved Data Rate.
    Minimum reserved net data rate in multiples of 4kbit/s.
    The allowed range is between min rate and max rate:
    minRate <= minResRate <= maxRate
    
    Not supported yet in VDSL.
    - Default Value: 8H (ADSL)
    - Default Value: 0H (VDSL) ;  "Reserved"
    
    @note
    - The ADSL default value 8H corresponds to 32 kbit/s.
    */
    T_HMH_ParaU32 MinResRate;
    /** Parameter6.
        Bitmap starting at @ref HMH_8800_TX_BER_MASK
    */
    T_HMH_ParaU16 Parameter6;
    /** Maximum Interleaving Delay.
    Maximum allowed interleaving delay in milliseconds.
    - Range: 1 to 16 ms (G.FAST)
    - Range: 1 to 63 ms (VDSL/ADSL)
    - Min. Value: 1
    - Max. Value: 16 (G.FAST)
    - Max. Value: 63 (VDSL/ADSL)
    - Default Value: 16D (G.FAST); 
    - Default Value: 63D (VDSL/ADSL); corresponds to 63 ms
 
   Special Values:
    - 0H: No Delay bound (S0 in G.997.1, chapter 7.3.2.2)
    - 1H: Lowest Delay, i.e. ADSL1/2/2+ delay = 0.25 with S<=1 and D=1 and
          VDSL2 delay = 0 with D=1 (S1 in G.997.1, chapter 7.3.2.2)
          Indicated during line initialization as 1.
    - FFH: Max Delay of 1ms (VDSL2 only; S2 in G.997.1, chapter 7.3.2.2 and
                            G.993.2, chapter 12.3.5.2.1.2)
    
    @note
     - The default value of 14H corresponding to 20 ms.
     
     */
    T_HMH_ParaU16 MaxDelay;
    /** Minimum INP.
    Minimum Impulse Noise Protection (INPMIN).
    - Range : 0 to 16 ; (no retransmission)
    - Range : 0 to 63 ; (retransmission)
    - Default Value: 0D
    - Special Value: 800H (ADSL only); is INPMIN=0.5
    
    @note
    INP value may be constrained by data rate and maximum delay, so that these
    parameters should be taken into account while setting minINP.
    A value of 0 means: No impulse noise protection required.
    */
    T_HMH_ParaU16 MinInp;
    /** Minimum Interleaving Delay.
    Minimum allowed interleaving delay in milliseconds for bonding
    applications. (For bonding only.)
    
    Necessary Condition: Min_Delay <= Max_Delay
    
    - Default Value: 0
    
    @note
    In ADSL1 don't care. In ADSL2/2+ and VDSL2 downstream, the CPE
    responsible for selecting framing parameters and it's only
    standardized to transfer the parameter Maximum Differential
    Delay (=Max_Delay - Min_Delay) during handshake in case of
    ATM bonding.
    If bonding is not applied, a Min_Delay can be
    communicated to ATU-R only in a non-standardized way. This
    is done in the G.HS Non-Standard Information Field and is
    aligned with the FW implementation of the Lantiq CPE device
    AMAZON or DANUBE so that this FW can take Min_Delay into
    account for the ADSL2x rate option generation downstream in
    case of non-bonding applications.
    */
    T_HMH_ParaU16 MinDelay;
    /** Rate Adaptation Ratio.
    Rate Adaptation Ratio in percentage for dual latency represented as a 7-bit
    integer in the 0 to 100 range according to 7.10.2/G.992.3 and 7.3.2.1.4/G.997.1
    - Default Value: 100D (For BC0 selections)
    - Default Value: 0H   (otherwise)
    
    @note
    - Values configured greater than 100 will be limited internally to 100.
    Configured values will be ignored and default values will be used if the RAR
    sum of both bearer channels is not equal 100.
    */
    T_HMH_ParaU16 Rar;
    /** Parameter11.
        Bitmap starting at @ref HMH_8800_TX_BMC_IMA_PLUS_MASK
    */
    T_HMH_ParaU16 Parameter11;
    /** Maximum Delay Variation (VDSL only).
    This parameter specifies the maximum value for the delay variation (DVMAX) allowed
    in an OLR procedure. \n
    (Sections 7.3.2.9 of G.997.1, 12.3.5.2.1.2 of G.993.2)
    - Resolution: 0.1 ms
    - Range: 0.1 to 25.4 ms
    - Min. Value: 0D
    - Max. Value: 255D
    - Special Value: 255D; No Delay bound
    - Default Value: 255D
    */
    T_HMH_ParaU16 DvMax;
    /** Reserved (padding)*/
    T_HMH_ParaU16 Res;
} T_HMH_CmdBearerChTxOSetSingle;

/** @} */ /* _CMD_BEARER_CH_TX_O_SET_DEF_ */


/*===================== Command border =========================================*/
/** @addtogroup _CMD_BEARER_CH_RX_O_SET_DEF_  Specific Definitions for CMD_Bearer_Ch_Rx_O_Set
 *  @{
 */

/** Selector for command CMD_Bearer_Ch_Rx_O_Set.
    List of values starting at @ref HMH_CMD_BEARER_CH_RX_O_SET_BC0_A1_NO_ROC
*/
typedef T_HMH_ParaSel T_HMH_CmdBearerChRxOSetSel;
/* Values for T_HMH_CmdBearerChRxOSetSel */
/** Selection for Bearer Channel 0 (BC0), ADSL1 */
#define    HMH_CMD_BEARER_CH_RX_O_SET_BC0_A1_NO_ROC  0
/** Selection for BC0, ADSL2 */
#define    HMH_CMD_BEARER_CH_RX_O_SET_BC0_A2_NO_ROC  1
/** Selection for BC0, ADSL2+ */
#define    HMH_CMD_BEARER_CH_RX_O_SET_BC0_A2P_NO_ROC  2
/** Selection for BC0, VDSL2 */
#define    HMH_CMD_BEARER_CH_RX_O_SET_BC0_VDSL_NO_ROC  3
/** Selection for No BC, VDSL2, Robust Overhead Channel (ROC) */
#define    HMH_CMD_BEARER_CH_RX_O_SET_NO_BC_VDSL_ROC  4
/** Selector Size */
#define    HMH_CMD_BEARER_CH_RX_O_SET_SEL_SIZE  5


/** Parameter1: TPS-TC Type

    @ref HMH_TPS_TC_TYPE_PTM
    @ref HMH_TPS_TC_TYPE_ATM
    @ref HMH_TPS_TC_TYPE_PTM_ATM
    - Default Value: @ref HMH_TPS_TC_TYPE_PTM (VDSL)
    - Default Value: @ref HMH_TPS_TC_TYPE_ATM (ADSL)

    \internal @note 3rd bit just in case we have to add STM.
*/
#define HMH_8802_RX_TPS_TC_TYPE_MASK 0x0007u
/** Parameter1: bit offset of HMH_8802_RX_TPS_TC_TYPE_MASK.  */
#define HMH_8802_RX_TPS_TC_TYPE_POS 0

/** Parameter6: Maximum BER (ADSL only).
   Maximum allowed BER:

   - @ref MAX_BER3
   - @ref MAX_BER5
   - @ref MAX_BER7

   - Default Value: 2D (ADSL)

   - Default Value: 0D (VDSL) ;"Reserved"
*/
#define HMH_8802_RX_BER_MASK 0x0003u
/** Parameter6: bit offset of HMH_8802_RX_BER_MASK.  */
#define HMH_8802_RX_BER_POS 0
/** Parameter11: ALPHA (ATM only).
   Parameter ALPHA for cell delineation state-machine (see ITU-T I.432.1)
   - Default Value: 7D
*/
#define HMH_8802_RX_ALPHA_MASK 0xF000
/** Parameter11: bit offset of HMH_8802_RX_ALPHA_MASK.  */
#define HMH_8802_RX_ALPHA_POS 12
/** Parameter11: DELTA (ATM only).
   Parameter DELTA for cell delineation state machine (see ITU-T I.432.1).
   - Default Value: 6D
*/
#define HMH_8802_RX_DELTA_MASK 0x0F00
/** Parameter11: bit offset of HMH_8802_RX_DELTA_MASK.  */
#define HMH_8802_RX_DELTA_POS 8

/** Parameter11: Bonding Member Candidate (BMC) for IMA+ (ATM only).

   - @ref VNX_ENABLE, The bearer channel shall be a BMC.
   - @ref VNX_DISABLE, The bearer channel shall not be a BMC.

   - Default Value: @ref VNX_DISABLE

   @note
   Relevant only in case of IMA+; otherwise reserved
*/
#define HMH_8802_RX_BMC_IMA_PLUS_MASK 0x0040u
/** Parameter11: bit offset of HMH_8802_RX_BMC_IMA_PLUS_MASK.  */
#define HMH_8802_RX_BMC_IMA_PLUS_POS 6
/** Parameter11: IMA Operation Mode Enable (ATM only).

    IMA Operation Mode Enable bit with function according to
    7.3.4.1/G.997.1. If enabled no cell discarding is applied after cell
    delineation.

   - @ref VNX_ENABLE
   - @ref VNX_DISABLE

   - Default Value: @ref VNX_DISABLE

   @note
   This bit is not related to IMA+ functionality and effects only the
   treatment of HEC errored cells.

*/
#define HMH_8802_RX_IMA_MASK 0x0020u
/** Parameter11: bit offset of HMH_8802_RX_BMC_IMA_PLUS_MASK.  */
#define HMH_8802_RX_IMA_POS 5
/** Parameter11: "PRE-EMPTION" OPTION (PTM only).
   TPS-TC option "pre-emption"

   - NOT_SUPPORTED
*/
#define HMH_8802_RX_PREEMPT_MASK 0x0010u
/** Parameter11: bit offset of HMH_8802_RX_PREEMPT_MASK.  */
#define HMH_8802_RX_PREEMPT_POS 4
/** Parameter11: "SHORT PACKETS" OPTION (PTM only).
   TPS-TC option "short packets"

   - NOT_SUPPORTED
*/
#define HMH_8802_RX_SHORT_PACKET_MASK 0x0008u
/** Parameter11: bit offset of HMH_8802_RX_SHORT_PACKET_MASK.  */
#define HMH_8802_RX_SHORT_PACKET_POS 3
/** Parameter11: "PSEUDO AAL5" OPTION (ATM in VINAX-V3 only).
   After the ATM cell HEC check, cell header and payload are analyzed and an
   AAL5 length field of less than 17 bytes is corrected to 17 according to the
   following rule: 
   
   If (PTI[2:0]==001b or PTI[2:0]==011b) and AAL5 field LENGTH[15:0]<17 then
       set LENGTH[15:0]=17 and re-calculate AAL5 field CRC[31:0]

   - @ref VNX_ENABLE
   - @ref VNX_DISABLE
   - Default Value: @ref VNX_DISABLE
*/
#define HMH_8802_RX_PSEUDO_AAL5_MASK 0x0001u
/** Parameter11: bit offset of HMH_8802_RX_PSEUDO_AAL5_MASK.  */
#define HMH_8802_RX_PSEUDO_AAL5_POS 0

/** Bearer channel configuration parameters */
typedef struct
{
    /** Parameter1.
    Bitmap starting at @ref HMH_8802_RX_TPS_TC_TYPE_MASK
    */
    T_HMH_ParaU16 Parameter1;
    /** Initialization Policy (VDSL, ADSL2/2+).
    Channel initialization policy (CIPOLICY) to be applied: for the tranceiver
    configuration. \n
    (Sections 7.3.2.10 of G.997.1, 7.10.2 of G.992.3 Amd1-LC, 12.3.7 of G.993.2)
    
    - @ref MAX_NETRATE(CIPOLICY 0)
    - @ref MAX_INP (CIPOLICY 1)
    - @ref MAX_NETRATE_THEN_SNRM (CIPOLICY 2)
    - Default Value: 0B
    */
    T_HMH_ParaU16 Policy;
    /** Minimum Data Rate.
    Minimum net data rate in multiples of 4 kbit/s.
    - Default Value: 8H (ADSL)
    - Default Value: 0H (VDSL)
    
    @note
    - The ADSL default value 8H corresponds to 32 kbit/s.
    */
    T_HMH_ParaU32 MinRate;
    /** Maximum Data Rate.
    Maximum net data rate in multiples of 4 kbit/s.
    - Default Value: 6B6CH (VDSL) ; corresponds to 110 MBit/s)
    - Default Value: 3B0H (ADSL2/2+); corresponds to 3.776 MBit/s
    - Default Value: 180H (ADSL1); corresponds to 1.536 MBit/s
    */
    T_HMH_ParaU32 MaxRate;
    /** Minimum Reserved Data Rate.
    Minimum reserved net data rate in multiples of 4kbit/s.
    The allowed range is between min rate and max rate: minRate <= minResRate <=
    maxRate

    Not supported yet in VDSL.
    
    - Default Value: 8H (ADSL)
    - Default Value: 0H (VDSL) ; "Reserved"
    
    @note
    - The ADSL default value 8H corresponds to 32 kbit/s.
    */
    T_HMH_ParaU32 MinResRate;
    /** Parameter6.
        Bitmap starting at @ref HMH_8802_RX_BER_MASK
    */
    T_HMH_ParaU16 Parameter6;
    /** Maximum Interleaving Delay.
    Maximum allowed interleaving delay in milliseconds.
    - Default Value: 14H
    
    Special Values:
     - 0H: No Delay bound (S0 G.997.1, chapter 7.3.2.2)
     - 1H: Lowest Delay, i.e. ADSL1/2/2+ delay = 0.25 with S<=1 and D=1 und VDSL2 delay = 0 with D=1 (S1 G.997.1, chapter 7.3.2.2) 
     
           Note: Indicated during line initialization as 1.
     - FFH: Max Delay of 1ms (S2 G.997.1, chapter 7.3.2.2)  VDSL2 only
    
     The valid values are 0 <= delay_maxn <= 63, and delay_maxn = 255.
    
    @note
    - The default value of 14H corresponding to 20 ms.
    
    */
    T_HMH_ParaU16 MaxDelay;
    /** Minimum INP.
    Minimum Impulse Noise Protection (INPMIN).
    - Range : 0 to 16 ;(no retransmission)
    - Default Value: 0D
    - Special Value: 800H (ADSL); is INPMIN=0.5
    
    @note
    INP value may be constrained by data rate and maximum delay, so that these
    parameters should be taken into account while setting minINP.
    A value of 0 means: No impulse noise protection required.
    */
    T_HMH_ParaU16 MinInp;
    /** Minimum Interleaving Delay.
    Minimum allowed interleaving delay in milliseconds for bonding applications. 
    (for bonding or retransmission only.)
    
    Necessary Condition: Min_Delay <= Max_Delay
    - Default Value: 0D
    
    @note
     In ADSL1 don't care. In ADSL2x upstream, the rate generation
     takes the parameter Min_Delay into account.
    */
    T_HMH_ParaU16 MinDelay;
    /** Rate Adaptation Ratio.
    Rate Adaptation Ratio in percentage for dual latency represented as a 7-bit
    integer in the 0 to 100 range according to 7.10.2/G.992.3 and 7.3.2.1.4/G.997.1
    - Default Value: 100D (For BC0 selections)
    - Default Value: 0H   (otherwise)
    
    @note
    - Values configured greater than 100 will be limited internally to 100.
    Configured values will be ignored and default values will be used if the RAR
    sum of both bearer channels is not equal 100.
    */
    T_HMH_ParaU16 Rar;
    /** Parameter11.
        Bitmap starting at @ref HMH_8802_RX_ALPHA_MASK
    */
    T_HMH_ParaU16 Parameter11;
       /** Maximum Delay Variation (VDSL only).
     This parameter specifies the maximum value for the delay variation (DVMAX) allowed
     in an OLR procedure.
     (Sections 7.3.2.9 of G.997.1, 12.3.5.2.1.2 of G.993.2)
    - Resolution: 0.1 ms
    - Range: 0.1 to 25.4 ms
    - Min. Value: 0D
    - Max. Value: 255D
    - Special Value: 255D; No Delay bound
    - Default Value: 255D
    */
    T_HMH_ParaU16 DvMax;
    /** Reserved (padding)*/
    T_HMH_ParaU16 Res;
} T_HMH_CmdBearerChRxOSetSingle;

/** @} */ /* _CMD_BEARER_CH_RX_O_SET_DEF_ */


/*===================== Command border =========================================*/
/** @addtogroup _CMD_BEARER_CH_TX_R_SET_DEF_  Specific Definitions for CMD_Bearer_Ch_Tx_R_Set
 *  @{
 */

/** Selector for command CMD_Bearer_Ch_Tx_R_Set.
    List of values starting at @ref HMH_CMD_BEARER_CH_TX_R_SET_ADSL_ATM
*/
typedef T_HMH_ParaSel T_HMH_CmdBearerChTxRSetSel;
/* Values for T_HMH_CmdBearerChTxRSetSel */
/** Selection for ADSL with ATM */
#define    HMH_CMD_BEARER_CH_TX_R_SET_ADSL_ATM  0
/** Selection for ADSL with PTM */
#define    HMH_CMD_BEARER_CH_TX_R_SET_ADSL_PTM  1
/** Selection for VDSL with PTM */
#define    HMH_CMD_BEARER_CH_TX_R_SET_VDSL_PTM  2
/** Selection for VDSL with ATM */
#define    HMH_CMD_BEARER_CH_TX_R_SET_VDSL_ATM  3
/** Selection for BC0, G.FAST */
#define    HMH_CMD_BEARER_CH_TX_R_SET_FAST_PTM 4
/** Selector Size */
#define    HMH_CMD_BEARER_CH_TX_R_SET_SEL_SIZE  5



/** Parameter1: Retransmission Control (VDSL only).
    Enables/Disables if G.INP retransmission (RTX) is permitted.    
    - @ref VNX_DISABLE
    - @ref VNX_ENABLE
    - Default Value: @ref VNX_ENABLE
    
    @note
    - In G.FAST RTX is mandatory and cannot be disabled.
    - In ADSL RTX is defined for DS only, not US. 
    */
#define HMH_8F0B_RTX_CONTROL_MASK 0x0008u
/** Parameter1 : bit offset of HMH_8F0B_RTX_CONTROL_MASK.  */
#define HMH_8F0B_RTX_CONTROL_POS 3
/** Parameter1: "PRE-EMPTION" OPTION (PTM only).
   TPS-TC option "pre-emption"
   - NOT_SUPPORTED
*/
#define HMH_8F0B_TX_PREEMPT_MASK 0x0004u
/** Parameter1 : bit offset of HMH_8F0B_TX_PREEMPT_MASK.  */
#define HMH_8F0B_TX_PREEMPT_POS 2
/** Parameter1: "SHORT PACKETS" OPTION (PTM only).
   TPS-TC option "short packets"
   - NOT_SUPPORTED
*/
#define HMH_8F0B_TX_SHORT_PACKET_MASK 0x0002u
/** Parameter1: bit offset of HMH_8F0B_TX_SHORT_PACKET_MASK.  */
#define HMH_8F0B_TX_SHORT_PACKET_POS 1

/** Parameter1: TPS-TC Type Enabling (VDSL and ADSL only)
    Enables/disables the DSL flavour/ TC combination for the applied Selector value (@ref T_HMH_CmdBearerChTxRSetSel). 
    Not relevant for G.FAST because there is no other choice than PTM-TC.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_ENABLE  (VDSL with PTM)
    - Default Value: @ref VNX_DISABLE (VDSL with ATM)
    - Default Value: @ref VNX_DISABLE (ADSL with PTM)
    - Default Value: @ref VNX_ENABLE  (ADSL with ATM)
*/
#define HMH_8F0B_TPS_TC_ENA_MASK 0x0001u
/** Parameter1: bit offset of HMH_8F0B_TPS_TC_ENA_MASK.  */
#define HMH_8F0B_TPS_TC_ENA_POS 0


/** Bearer channel parameters for transmit direction configured at the CPE 
   (=upstream direction). 
*/
typedef struct
{
    /** Parameter1.
    Bitmap starting at @ref HMH_8F0B_RTX_CONTROL_MASK
    */
    T_HMH_ParaU16 Parameter1;
    /** Initialization Policy (VDSL, ADSL2/2+).
    Channel initialization policy (CIPOLICY) to be applied.

    (Sections 7.3.2.10 of G.997.1, 7.10.2 of G.992.3 Amd1_LC, 12.3.7 of G.993.2)
    - @ref MAX_NETRATE (CIPOLICY 0)
    - @ref MAX_INP (CIPOLICY 1)
    - @ref MAX_NETRATE_THEN_SNRM (CIPOLICY 2)
    - Default Value: @ref MAX_NETRATE
    
    @note
    For G.FAST G.9701 standardized only CIPOLICY=0 so far. 
    */
    T_HMH_ParaU16 Policy;
    /** Minimum Data Rate (VDSL and ADSL).
    Minimum net data rate in multiples of 4 kbit/s.
    - Default Value: 8H (ADSL)
    - Default Value: 0H (VDSL)
    
    @note
    - The ADSL default value 8H corresponds to 32 kbit/s.
    */
    T_HMH_ParaU32 MinRate;
    /** Maximum Data Rate.
    Maximum net data rate in multiples of 4 kbit/s.
    - Default Value: 03B0H (ADSL, ATM) ; corresponds to 3.776 MBit/s)
    - Default Value: 03B0H (ADSL, PTM) ; corresponds to 3.776 MBit/s)
    - Default Value: 17318H (VDSL, PTM) ; corresponds to 380 MBit/s)
    - Default Value: 9C4H (VDSL, ATM) ; corresponds to 10 MBit/s)
    - Default Value: 5B8D8H (G.FAST) ; corresponds to 1.5 GBit/s)

    @note
      The G.FAST standard allows to transmit only multiples of 96 kbit/s during SOC. 
      Fractional parts of it will be truncated. (MaxRate_in_SOC=FLOOR(MaxRate[kbit/s]/96kbit/s))
    */
    T_HMH_ParaU32 MaxRate;
    /** Minimum Reserved Data Rate (VDSL and ADSL).
    Minimum reserved net data rate in multiples of 4kbit/s.
    The allowed range is between min rate and max rate:
    minRate <= minResRate <= maxRate
    
    Not supported yet in VDSL.
    - Default Value: 8H (ADSL)
    - Default Value: 0H (VDSL) ;  "Reserved"
    
    @note
    - The ADSL default value 8H corresponds to 32 kbit/s.
    */
    T_HMH_ParaU32 MinResRate;
  } T_HMH_CmdBearerChTxRSetSingle;

/** @} */ /* _CMD_BEARER_CH_TX_R_SET_DEF_ */


/*===================== Command border =========================================*/
/** @addtogroup _CMD_BEARER_CH_RX_R_SET_DEF_  Specific Definitions for CMD_Bearer_Ch_Rx_R_Set
 *  @{
 */

/** Selector for command CMD_Bearer_Ch_Rx_R_Set.
    List of values starting at @ref HMH_CMD_BEARER_CH_RX_R_SET_ADSL_ATM
*/
typedef T_HMH_ParaSel T_HMH_CmdBearerChRxRSetSel;
/* Values for T_HMH_CmdBearerChRxRSetSel */
/** Selection for ADSL with ATM */
#define    HMH_CMD_BEARER_CH_RX_R_SET_ADSL_ATM  0
/** Selection for ADSL with PTM */
#define    HMH_CMD_BEARER_CH_RX_R_SET_ADSL_PTM  1
/** Selection for VDSL with PTM */
#define    HMH_CMD_BEARER_CH_RX_R_SET_VDSL_PTM  2
/** Selection for VDSL with ATM */
#define    HMH_CMD_BEARER_CH_RX_R_SET_VDSL_ATM  3
/** Selection for BC0, G.FAST */
#define    HMH_CMD_BEARER_CH_RX_R_SET_FAST_PTM 4
/** Selector Size */
#define    HMH_CMD_BEARER_CH_RX_R_SET_SEL_SIZE  5



/** Parameter1: Retransmission Control (VDSL/ADSL only).
    Enables/Disables if G.INP retransmission (RTX) is permitted.    
    - @ref VNX_DISABLE
    - @ref VNX_ENABLE
    - Default Value: @ref VNX_DISABLE (ADSL)
    - Default Value: @ref VNX_ENABLE  (VDSL)
    
    @note
    In G.FAST RTX is mandatory and cannot be disabled.
    */
#define HMH_8F0C_RTX_CONTROL_MASK 0x0008u
/** Parameter1 : bit offset of HMH_8F0C_RTX_CONTROL_MASK.  */
#define HMH_8F0C_RTX_CONTROL_POS 3
/** Parameter1: "PRE-EMPTION" OPTION (PTM only).
   TPS-TC option "pre-emption"
   - NOT_SUPPORTED
*/
#define HMH_8F0C_RX_PREEMPT_MASK 0x0004u
/** Parameter1 : bit offset of HMH_8F0C_RX_PREEMPT_MASK.  */
#define HMH_8F0C_RX_PREEMPT_POS 2
/** Parameter1: "SHORT PACKETS" OPTION (PTM only).
   TPS-TC option "short packets"
   - NOT_SUPPORTED
*/
#define HMH_8F0C_RX_SHORT_PACKET_MASK 0x0002u
/** Parameter1: bit offset of HMH_8F0C_RX_SHORT_PACKET_MASK.  */
#define HMH_8F0C_RX_SHORT_PACKET_POS 1

/** Parameter1: TPS-TC Type Enabling (VDSL and ADSL only). 
    Enables/disables the DSL flavour/ TC combination for the applied Selector value (@ref T_HMH_CmdBearerChRxRSetSel). 
    Not relevant for G.FAST because there is no other choice than PTM-TC.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_ENABLE  (VDSL with PTM)
    - Default Value: @ref VNX_DISABLE (VDSL with ATM)
    - Default Value: @ref VNX_DISABLE (ADSL with PTM)
    - Default Value: @ref VNX_ENABLE  (ADSL with ATM)
*/
#define HMH_8F0C_RX_TPS_TC_ENA_MASK 0x0001u
/** Parameter1: bit offset of HMH_8F0C_RX_TPS_TC_ENA_MASK.  */
#define HMH_8F0C_RX_TPS_TC_ENA_POS 0



/** Bearer channel parameters for receive direction configured at the CPE 
   (=downstream direction). 
*/
typedef struct
{
    /** Parameter1.
    Bitmap starting at @ref HMH_8F0C_RTX_CONTROL_MASK
    */
    T_HMH_ParaU16 Parameter1;
    /** CIPOLICY.
    Channel initialization policy (CIPOLICY) to be applied for the tranceiver
    configuration.

    (Sections 7.3.2.10 of G.997.1, 7.10.2 of G.992.3 Amd1_LC, 12.3.7 of G.993.2)
    - @ref MAX_NETRATE (CIPOLICY 0)
    - @ref MAX_INP (CIPOLICY 1)
    - @ref MAX_NETRATE_THEN_SNRM (CIPOLICY 2)
    - Default Value: @ref MAX_NETRATE
    
    @note
    For G.FAST G.9701 standardized only CIPOLICY=0 so far. 
    */
    T_HMH_ParaU16 Policy;
    /** Minimum Data Rate (VDSL and ADSL). 
    Minimum net data rate in multiples of 4 kbit/s.
    - Default Value: 8H (ADSL)
    - Default Value: 0H (VDSL)
    
    @note
    - The ADSL default value 8H corresponds to 32 kbit/s.
    */
    T_HMH_ParaU32 MinRate;
    /** Maximum Data Rate.
    Maximum net data rate in multiples of 4 kbit/s.
    - Default Value: 2000H (ADSL, ATM);  corresponds to 32.768 MBit/s)
    - Default Value: 2000H (ADSL, PTM);  corresponds to 32.768 MBit/s)
    - Default Value: 17318H (VDSL, PTM); corresponds to 380 MBit/s)
    - Default Value: 2904H (VDSL, ATM); corresponds to 42 MBit/s)
    - Default Value: 5B8D8H (G.FAST) ; corresponds to 1.5 GBit/s)

    @note
      The G.FAST standard allows to transmit only multiples of 96 kbit/s during SOC. 
      Fractional parts of it will be truncated. (MaxRate_in_SOC=FLOOR(MaxRate[kbit/s]/96kbit/s))
    */
    T_HMH_ParaU32 MaxRate;
    /** Minimum Reserved Data Rate (VDSL and ADSL).
    Minimum reserved net data rate in multiples of 4kbit/s.
    The allowed range is between min rate and max rate:
    minRate <= minResRate <= maxRate
    
    Not supported yet in VDSL.
    - Default Value: 8H (ADSL)
    - Default Value: 0H (VDSL) ;  "Reserved"
    
    @note
    - The ADSL default value 8H corresponds to 32 kbit/s.
    */
    T_HMH_ParaU32 MinResRate;
    /** Maximum Interleaving Delay.
    Maximum allowed interleaving delay in milliseconds.
    - Range: 1 to 16 ms (G.FAST)
    - Range: 1 to 63 ms (VDSL/ADSL)
    - Min. Value: 1
    - Max. Value: 16 (G.FAST)
    - Max. Value: 63 (VDSL/ADSL)
    - Default Value: 16D (G.FAST); 
    - Default Value: 63D (VDSL/ADSL); corresponds to 63 ms
    
     Special Values:
    - 0H: No Delay bound (S0 G.997.1, chapter 7.3.2.2)
    - 1H: Lowest Delay, i.e. ADSL1/2/2+ delay = 0.25 with S<=1 and D=1 and
          VDSL2 delay = 0 with D=1 (S1 G.997.1, chapter 7.3.2.2)
          Indicated during line initialization as 1.
    - FFH: Max Delay of 1ms (VDSL2 only; S2 G.997.1, chapter 7.3.2.2 and
                            G.993.2, chapter 12.3.5.2.1.2)
    */
    T_HMH_ParaU16 MaxDelay;
     /** Minimum Interleaving Delay (For Bonding only.)
    Minimum allowed interleaving delay in milliseconds for bonding
    applications. \n
    Necessary Condition: Min_Delay <= Max_Delay
    - Default Value: 0
    
    @note
    In ADSL1 don't care. In ADSL2/2+ and VDSL2 downstream, the CPE responsible 
    for selecting framing parameters and it's only standardized to transfer 
    the parameter Maximum Differential Delay (=Max_Delay - Min_Delay) during 
    handshake in case of ATM bonding.
    If bonding is not applied, a Min_Delay can be communicated to ATU-R only 
    in a non-standardized way. This is done in the G.HS Non-Standard Information 
    Field and is aligned with the FW implementation of the Lantiq CPE device
    AMAZON or DANUBE so that this FW can take Min_Delay into account for the 
    ADSL2x rate option generation downstream in case of non-bonding applications.
    */
    T_HMH_ParaU16 MinDelay;
 }  T_HMH_CmdBearerChRxRSetSingle;

/** @} */ /* _CMD_BEARER_CH_RX_R_SET_DEF_ */




/*===================== Command border =========================================*/
/** @addtogroup _CMD_RTX_BEARER_CH_TX_O_SET_DEF_  Specific Definitions for CMD_RTX_Bearer_Ch_Tx_O_Set
 *  @{
 */

/** Selector for command CMD_RTX_Bearer_Ch_Tx_O_Set.
    List of values starting at @ref HMH_CMD_RTX_BEARER_CH_TX_O_SET_A2_NO_ROC
*/
typedef T_HMH_ParaSel T_HMH_CmdRtxBearerChTxOSetSel;
/* Values for T_HMH_CmdRtxBearerChTxOSetSel */
/** Selection for BC0, ADSL2 */
#define    HMH_CMD_RTX_BEARER_CH_TX_O_SET_A2_NO_ROC  0
/** Selection for BC0, ADSL2+ */
#define    HMH_CMD_RTX_BEARER_CH_TX_O_SET_A2P_NO_ROC  1
/** Selection for BC0, VDSL2 */
#define    HMH_CMD_RTX_BEARER_CH_TX_O_SET_VDSL_NO_ROC  2
/** Selection for G.FAST */
#define    HMH_CMD_RTX_BEARER_CH_TX_O_SET_FAST  3
/** Selection for No BC, VDSL2, Robust Overhead Channel (ROC). (For future use.) */
#define    HMH_CMD_RTX_BEARER_CH_TX_O_SET_NO_BC_V2_ROC  4
/** Selector Size */
#define    HMH_CMD_RTX_BEARER_CH_TX_O_SET_SEL_SIZE  5


/** RtxMode: Retransmission Mode (VDSL/ADSL only).
    Retransmission mode according to 7.3.1.11/G.997.1_Amd1 (also called there
    RTX_ENABLE). 
    - @ref RTX_FORBIDDEN
    - @ref RTX_ALLOWED
    - @ref RTX_PREFERRED
    - @ref RTX_FORCED
    - @ref RTX_TESTMODE
    - Default Value: @ref RTX_FORBIDDEN
    
    @note
    -# Per default (if not explicitly changed by the host) the system will behave 
       in VDSL and ADSL as a system which has no RTX capability.
    -# In G.FAST RTX must always be used (therefore no RTX capability exchange in G.HS), 
       RTX_FORCED and RTX_TESTMODE exist here only, the latter needs activation in Showtime 
       only:
    -# RTX_TESTMODE: In Showtime it must be additionally activated: At CO with 
                     @ref _MSG_CMD_TESTMODE_CONTROL_, XSM_8F1E_RTX_TESTMODE_MASK 
                     and at CPE with a Diagnostic EOC command ("Enter RTX_TESTMODE")
                     triggered by the host.
*/
#define HMH_8850_RTX_MODE_MASK 0x0007u
/** RtxMode: Bit offset of HMH_RTX_MODE_MASK */
#define HMH_8850_RTX_MODE_POS 0
/** ReinShineParams: REIN Inter-Arrival Time (IAT_REIN).
    Communicated in C-MSG1 (ADSL2/2+) or O-TPS (VDSL/G.FAST).
    (Sections 7.3.2.18 of G.997.1, 7.2.2.5 of G997.2 and 11.4.2.7 of G.9701)
    - 0: REIN with 100 Hz expected
    - 1: REIN with 120 Hz expected
    - 2: REIN with 300 Hz expected (G.FAST only)
    - 3: REIN with 360 Hz expected (G.FAST only) 
    - Default Value: 0
    @note
    The IAT_REIN is not direction specific, the same value has to be set for US and DS
    (VDSL and G.FAST).
*/
#define HMH_8850_IAT_REIN_MASK 0x0300u
/** ReinShineParams: Bit offset of HMH_8850_IAT_REIN_MASK */
#define HMH_8850_IAT_REIN_POS 8
/** ReinShineParams: Ratio of Throughput Reduction due to RTX for SHINE .
    SHINE ratio in thousandth; format as the 8-bit parameter to be communicated in
    C-MSG1 (ADSL2/2+) or O-TPS (VDSL).
    - Range: 0 to 0.1
    - Min. Value: 0
    - Max. Value: 100
    - Default Value: 0
*/
#define HMH_8850_SHINE_RATIO_MASK 0x00FFu
/** ReinShineParams: Bit offset of HMH_8850_SHINE_RATIO_MASK */
#define HMH_8850_SHINE_RATIO_POS 0

/** MinMaxDelays: DELAYMAX. 
    Maximum RTX specific Delay. \n
    Communicated to the CPE with C-MSG1 (ADSL) or O-TPS (VDSL, G.FAST).
    (Sections 7.3.2.11 (DELAYMAX_RTX) of G.997.1, 7.2.2.1 (DELAYMAX) of G997.2, 11.4.2.3 of G.9701)
    - Range: 1 to 16 ms (G.FAST)
    - Range: 1 to 63 ms (VDSL/ADSL)
    - Resolution: 0.25 ms
    - Min. Value: 4
    - Max. Value: 64 (G.FAST)
    - Max. Value: 252 (VDSL/ADSL)
    - Default Value: 48D (G.FAST); corresponds to 12 ms
    - Default Value: 252D (VDSL/ADSL); corresponds to 63 ms
    
    @note
    - The Max value in G.FAST was limited from 63 to 16ms with G.9701 Corrigendum 1 
      (G.997.2 will have to be updated accordingly.)
    */
#define HMH_8850_DELAY_MAX_MASK 0xFF00u
/** MinMaxDelays: Bit offset of HMH_8850_DELAY_MAX_MASK */
#define HMH_8850_DELAY_MAX_POS 8
/** MinMaxDelays: Minimum RTX specific Delay. (VDSL and ADSL only)
    Minimum RTX specific Delay. \n
    Communicated to the CPE with C-MSG1 (ADSL) or O-TPS (VDSL, G.FAST).
    (Sections 7.3.2.12 (DELAYMIN_RTX) of G.997.1)
    - Range: 0 to 63 ms (VDSL/ADSL)
    - Resolution: 0.25 ms
    - Min. Value: 0
    - Max. Value: 252 (VDSL/ADSL)
    - Default Value: 0
*/
#define HMH_8850_DELAY_MIN_MASK 0x00FFu
/** MinMaxDelays: Bit offset of HMH_8850_DELAY_MIN_MASK */
#define HMH_8850_DELAY_MIN_POS 0
/** CipLeftrRnratio: Channel Initialization Policy (CIPOLICY).
    Only a single CIPOLICY=0 is defined for retransmission so far.
    - Default Value: 0
*/
#define HMH_8850_CIP_MASK 0x4000u
/** CipLeftrRnratio: Bit offset of HMH_8850_CIP_MASK */
#define HMH_8850_CIP_POS 14
/** CipLeftrRnratio: Minimum RFEC/NFEC Ratio (G.FAST only). 
    The minimum required Reed-Solomon RFEC/NFEC ratio (RNRATIO). 
    (Section 7.2.2.6 of G997.2, Section 11.4.2.8 of G.9701)
    - Range: 0 to 1/4
    - Resolution: 1/32
    - Min. Value: 0
    - Max. Value: 8
    - Default Value: 0
    */
#define HMH_8850_RNRATIO_MASK 0x0F00u
/** CipLeftrRnratio: Bit offset of HMH_8850_RNRATIO_MASK */
#define HMH_8850_RNRATIO_POS 8
/** CipLeftrRnratio: "leftr" Defect Threshold (LEFTR_THRESH, VDSL/ADSL only).
    Threshold for low error-free throughput defect as a fraction of the net data rate. \
    A special value (0) means the ETR shall be used as the default threshold for declaring 
    a "leftr" defect.

    - Range: 0.01 to 0.99
    - Resolution: 0.01
    - Min. Value: 0
    - Max. Value: 99
    - Default Value: 10
    - Special Value: 0
*/
#define HMH_8850_LEFTR_THRESH_MASK 0x007Fu
/** CipLeftrRnratio: Bit offset of HMH_8850_LEFTR_THRESH_MASK */
#define HMH_8850_LEFTR_THRESH_POS 0

/* Start of T_HMH_CmdRtxBearerChTxOSetSingle definition */

/** Bearer channel configuration parameters for G.INP Retransmission DS at XTU-O. */
typedef struct
{
    /** RtxMode.
    Bitmap, description at @ref HMH_8850_RTX_MODE_MASK
    */
    T_HMH_ParaU16 RtxMode;
    /** MinMaxDelays.
        Bitmap starting at @ref HMH_8850_DELAY_MAX_MASK
     */
    T_HMH_ParaU16 MinMaxDelays;
    /** Minimum Expected Throughput.
    - Format: in units of 8 kbit/s
    - Default Value: 0

    @note
      The G.FAST standard allows to transmit only multiples of 96 kbit/s during SOC. 
      Any configured G.FAST value will here be ceiled to the next integer multiple of 96 kbit/s: 
      EtrMin_in_SOC=CEIL(EtrMin[kbit/s]/96kbit/s)
    */
    T_HMH_ParaU32 EtrMin;
    /** Maximum Expected Throughput (VDSL and ADSL).
    - Format: in units of 8 kbit/s
    - Default Value: 0x0708 (ADSL2); corresponds to 14.4 MBit/s)
    - Default Value: 0x0E10 (ADSL2+); corresponds to 28.8 MBit/s)
    - Default Value: 0xB98C (VDSL; corresponds to 380 MBit/s)
    */
    T_HMH_ParaU32 EtrMax;
    /** Maximum Net Data Rate.
    - Format: in units of 8 kbit/s
    - Default Value: 0x0708 (ADSL2); corresponds to 14.4 MBit/s)
    - Default Value: 0x0E10 (ADSL2+); corresponds to 28.8 MBit/s)
    - Default Value: 0xB98C (VDSL); corresponds to 380 MBit/s)
    - Default Value: 0x2DC6C (G.FAST) ; corresponds to 1.5 GBit/s)

    
    @note
      The G.FAST standard allows to transmit only multiples of 96 kbit/s during SOC. 
      Fractional parts of it will be truncated. (NetMax_in_SOC=FLOOR(Netmax[kbit/s]/96kbit/s))
    */
    T_HMH_ParaU32 NetMax;
    /** Minimum Impulse Noise Protection for SHINE.
    INPMIN_SHINE in DMT symbols; communicated with C-MSG1 in ADSL2/2+ or O-TPS in VDSL/G.FAST. 
    (BC configuration in "TPS-TC configuration" field, not in "G.998.4 parameter field"!) \n
    (Sections 7.3.2.13/14 of G.997.1, 7.2.2.2 of G997.2, 11.4.2.4 of G.9701)
    - Min. Value: 0
    - Max. Value: 63;  for tone spacing of 4.3125 kHz (ADSL, all VDSL Profiles except 30a)
    - Max. Value: 127; for tone spacing of 8.625 kHz (VDSL Profile 30a)
    - Max. Value: 520 (G.FAST)
    - Default Value: 0
    
    @note
    The time of a DMT symbol in ms is Tdmt=0.25*68*69. Since impulse
    noise sources are not aligned with DMT symbols the value for INP_min has to
    be at least ceil(INW/Tdmt)+1 with INW as the worst case impulse noise width
    in ms.
    */
    T_HMH_ParaU16 InpMinShine;
    /** Minimum Impulse Noise Protection for REIN.
     INPMIN_REIN in DMT symbols. \n
    (Sections 7.3.2.16/17 of G.997.1, 7.2.2.4 of G997.2, 11.4.2.6 of G.9701)
    - Range: 0 to 7;  for tone spacing of 4.3125 kHz (ADSL, all VDSL Profiles except 30a)
    - Range: 0 to 13; for tone spacing of 8.625 kHz (VDSL Profile 30a)
    - Range: 0 to 63; for G.FAST
    - Default Value: 0
    */
    T_HMH_ParaU16 InpMinRein;
    /** ReinShineParams.
        REIN Inter-Arrival Time and SHINE Ratio. Bitmap starting 
        at @ref HMH_8850_IAT_REIN_MASK.
     */
    T_HMH_ParaU16 ReinShineParams;
    /** CipLeftrRnratio. 
        CIPOLICY, leftr_thresh and RNRATIO; Bitmap starting at @ref HMH_8850_CIP_MASK.
    */
    T_HMH_ParaU16 CipLeftrRnratio;
} T_HMH_CmdRtxBearerChTxOSetSingle;

/** @} */  /* _CMD_RTX_BEARER_CH_TX_O_SET_DEF_ */



/*===================== Command border =========================================*/
/** @addtogroup _CMD_RTX_BEARER_CH_RX_O_SET_DEF_  Specific Definitions for CMD_RTX_Bearer_Ch_Rx_O_Set
 *  @{
 */

/** Selector for command CMD_RTX_Bearer_Ch_Rx_O_Set.
    List of values starting at @ref HMH_CMD_RTX_BEARER_CH_RX_O_SET_VDSL_NO_ROC
*/
typedef T_HMH_ParaSel T_HMH_CmdRtxBearerChRxOSetSel;
/* Values for T_HMH_CmdRtxRxConfigureSel */
/** Selection for BC0, VDSL2 */
#define    HMH_CMD_RTX_BEARER_CH_RX_O_SET_VDSL_NO_ROC  0
/** Selection for G.FAST*/
#define    HMH_CMD_RTX_BEARER_CH_RX_O_SET_FAST  1
/* Selection for No BC, VDSL2, Robust Overhead Channel (ROC). 
   For future use. */
#define    HMH_CMD_RTX_BEARER_CH_RX_O_SET_NO_BC_VDSL_ROC  2 

/** Selector Size */
#define    HMH_CMD_RTX_BEARER_CH_RX_O_SET_SEL_SIZE  3



/** RtxMode: Retransmission Mode (VDSL only).
    Retransmission mode according to 7.3.1.11/G.997.1_Amd1 (also called there
    RTX_ENABLE). 
    - @ref RTX_FORBIDDEN
    - @ref RTX_ALLOWED
    - @ref RTX_PREFERRED
    - @ref RTX_FORCED
    - @ref RTX_TESTMODE
    - Default Value: @ref RTX_FORBIDDEN
    
    @note
    -# Per default (if not explicitly changed by the host) the system will behave 
       in VDSL as a system which has no RTX capability.
    -# In G.FAST RTX must always be used (therefore no RTX capability exchange in G.HS), 
       RTX_FORCED and RTX_TESTMODE exist here only, the latter needs activation in Showtime 
       only:
    -# RTX_TESTMODE: In Showtime it must be additionally activated: At CO with 
                     @ref _MSG_CMD_TESTMODE_CONTROL_, XSM_8F1E_RTX_TESTMODE_MASK 
                     and at CPE with a Diagnostic EOC command ("Enter RTX_TESTMODE")
                     triggered by the host.
*/
#define HMH_8857_RTX_MODE_MASK 0x0007u
/** RtxMode: Bit offset of HMH_RTX_MODE_MASK */
#define HMH_8857_RTX_MODE_POS 0
/** ReinShineParams: REIN Inter-Arrival Time (IAT_REIN).
    Communicated in O-TPS (VDSL/G.FAST).
    (Sections 7.3.2.18 of G.997.1, 7.2.2.5 of G997.2 and 11.4.2.7 of G.9701)
    - 0: REIN with 100 Hz expected
    - 1: REIN with 120 Hz expected
    - 2: REIN with 300 Hz expected (G.FAST only)
    - 3: REIN with 360 Hz expected (G.FAST only) 
    - Default Value: 0
    @note
    The IAT_REIN is not direction specific, the same value has to be set for US 
    and DS(VDSL and G.FAST).
*/
#define HMH_8857_IAT_REIN_MASK 0x0300u
/** ReinShineParams: Bit offset of HMH_8857_IAT_REIN_MASK */
#define HMH_8857_IAT_REIN_POS 8
/** ReinShineParams: Ratio of Throughput Reduction due to RTX for SHINE .
    SHINE ratio in thousandth; format as the 8-bit parameter to be communicated in
    O-TPS (VDSL).
    - Range: 0 to 0.1
    - Min. Value: 0
    - Max. Value: 100
    - Default Value: 0
*/
#define HMH_8857_SHINE_RATIO_MASK 0x00FFu
/** ReinShineParams: Bit offset of HMH_8857_SHINE_RATIO_MASK */
#define HMH_8857_SHINE_RATIO_POS 0

/** MinMaxDelays: DELAYMAX. 
    Maximum RTX specific Delay. 
    
    Communicated to the CPE with O-TPS (VDSL, G.FAST). 
    
    (Sections 7.3.2.11 (DELAYMAX_RTX) of G.997.1, 7.2.2.1 (DELAYMAX) of G997.2, 11.4.2.3 of G.9701)
    - Range: 1 to 16 ms (G.FAST)
    - Range: 1 to 63 ms (VDSL)
    - Resolution: 0.25 ms
    - Min. Value: 4
    - Max. Value: 64 (G.FAST)
    - Max. Value: 252 (VDSL)
    - Default Value: 48D (G.FAST); corresponds to 12 ms
    - Default Value: 252D (VDSL); corresponds to 63 ms
    
    @note
    - The Max value in G.FAST was limited from 63 to 16ms with G.9701 Corrigendum 1 
      (G.997.2 will have to be updated accordingly.)
    */
#define HMH_8857_DELAY_MAX_MASK 0xFF00u
/** MinMaxDelays: Bit offset of HMH_8857_DELAY_MAX_MASK */
#define HMH_8857_DELAY_MAX_POS 8
/** MinMaxDelays: Minimum RTX specific Delay. (VDSL)
    Minimum RTX specific Delay. 
    
    Communicated to the CPE with O-TPS (VDSL, G.FAST).
    (Sections 7.3.2.12 (DELAYMIN_RTX) of G.997.1)
    - Range: 0 to 63 ms (VDSL)
    - Resolution: 0.25 ms
    - Min. Value: 0
    - Max. Value: 252 (VDSL)
    - Default Value: 0
*/
#define HMH_8857_DELAY_MIN_MASK 0x00FFu
/** MinMaxDelays: Bit offset of HMH_8857_DELAY_MIN_MASK */
#define HMH_8857_DELAY_MIN_POS 0
/** CipLeftrRnratio: Channel Initialization Policy (CIPOLICY).
    Only a single CIPOLICY=0 is defined for retransmission so far.
    - Default Value: 0
*/
#define HMH_8857_CIP_MASK 0x4000u
/** CipLeftrRnratio: Bit offset of HMH_8857_CIP_MASK */
#define HMH_8857_CIP_POS 14
/** CipLeftrRnratio: Minimum RFEC/NFEC Ratio (G.FAST only). 
    The minimum required Reed-Solomon RFEC/NFEC ratio (RNRATIO). 
    (Section 7.2.2.6 of G997.2, Section 11.4.2.8 of G.9701)
    - Range: 0 to 1/4
    - Resolution: 1/32
    - Min. Value: 0
    - Max. Value: 8
    - Default Value: 0
    */
#define HMH_8857_RNRATIO_MASK 0x0F00u
/** CipLeftrRnratio: Bit offset of HMH_8857_RNRATIO_MASK */
#define HMH_8857_RNRATIO_POS 8
/** CipLeftrRnratio: "leftr" Defect Threshold (LEFTR_THRESH, VDSL/ADSL only).
    Threshold for low error-free throughput defect as a fraction of the net data rate. \
    A special value (0) means the ETR shall be used as the default threshold for declaring 
    a "leftr" defect.

    - Range: 0.01 to 0.99
    - Resolution: 0.01
    - Min. Value: 0
    - Max. Value: 99
    - Default Value: 10
    - Special Value: 0
*/
#define HMH_8857_LEFTR_THRESH_MASK 0x007Fu
/** CipLeftrRnratio: Bit offset of HMH_8857_LEFTR_THRESH_MASK */
#define HMH_8857_LEFTR_THRESH_POS 0



/* Start of T_HMH_CmdRtxBearerChRxOSetSingle definition */

/** Bearer channel configuration parameters for G.INP Retransmission US at XTU-O. */
typedef struct
{
    /** RtxMode.
    Bitmap, description at @ref HMH_8857_RTX_MODE_MASK
    */
    T_HMH_ParaU16 RtxMode;
    /** MinMaxDelays.
        Bitmap starting at @ref HMH_8857_DELAY_MAX_MASK
     */
    T_HMH_ParaU16 MinMaxDelays;
    /** Minimum Expected Throughput.
    - Format: in units of 8 kbit/s
    - Default Value: 0

    @note
      The G.FAST standard allows to transmit only multiples of 96 kbit/s during SOC. 
      Any configured G.FAST value will here be ceiled to the next integer multiple of 96 kbit/s: 
      EtrMin_in_SOC=CEIL(EtrMin[kbit/s]/96kbit/s)
    */
    T_HMH_ParaU32 EtrMin;
    /** Maximum Expected Throughput (VDSL).
    - Format: in units of 8 kbit/s
    - Default Value: 0x445C (VDSL; corresponds to 140 MBit/s)
    */
    T_HMH_ParaU32 EtrMax;
    /** Maximum Net Data Rate.
    - Format: in units of 8 kbit/s
    - Default Value: 0x445C (VDSL); corresponds to 140 MBit/s)
    - Default Value: 0x2DC6C (G.FAST) ; corresponds to 1.5 GBit/s)

    @note
      The G.FAST standard allows to transmit only multiples of 96 kbit/s during SOC. 
      Fractional parts of it will be truncated. (NetMax_in_SOC=FLOOR(Netmax[kbit/s]/96kbit/s))

    */
    T_HMH_ParaU32 NetMax;
    /** Minimum Impulse Noise Protection for SHINE.
    INPMIN_SHINE in DMT symbols; communicated with O-TPS in VDSL/G.FAST. 
    (BC configuration in "TPS-TC configuration" field, not in "G.998.4 parameter field"!) \n
    (Sections 7.3.2.13/14 of G.997.1, 7.2.2.2 of G997.2, 11.4.2.4 of G.9701)
    - Min. Value: 0
    - Max. Value: 63;  for tone spacing of 4.3125 kHz (all VDSL Profiles except 30a)
    - Max. Value: 127; for tone spacing of 8.625 kHz (VDSL Profile 30a)
    - Max. Value: 520 (G.FAST)
    - Default Value: 0
    
    @note
    The time of a DMT symbol in ms is Tdmt=0.25*68*69. Since impulse
    noise sources are not aligned with DMT symbols the value for INP_min has to
    be at least ceil(INW/Tdmt)+1 with INW as the worst case impulse noise width
    in ms.
    */
    T_HMH_ParaU16 InpMinShine;
    /** Minimum Impulse Noise Protection for REIN.
     INPMIN_REIN in DMT symbols. \n
    (Sections 7.3.2.16/17 of G.997.1, 7.2.2.4 of G997.2, 11.4.2.6 of G.9701)
    - Range: 0 to 7;  for tone spacing of 4.3125 kHz (all VDSL Profiles except 30a)
    - Range: 0 to 13; for tone spacing of 8.625 kHz (VDSL Profile 30a)
    - Range: 0 to 63; for G.FAST
    - Default Value: 0
    */
    T_HMH_ParaU16 InpMinRein;
    /** ReinShineParams.
        REIN Inter-Arrival Time and SHINE Ratio. Bitmap starting 
        at @ref HMH_8857_IAT_REIN_MASK.
     */
    T_HMH_ParaU16 ReinShineParams;
    /** CipLeftrRnratio. 
        CIPOLICY, leftr_thresh and RNRATIO; Bitmap starting at @ref HMH_8857_CIP_MASK.
    */
    T_HMH_ParaU16 CipLeftrRnratio;
} T_HMH_CmdRtxBearerChRxOSetSingle;

/** @} */  /* _CMD_RTX_BEARER_CH_RX_O_SET_DEF_ */




/*===================== Command border =========================================*/
/** @addtogroup _HMH_CMD_RTX_OPTIONS_SET_DEF_  Specific Definitions for CMD_RTX_Options_Set
 *  @{
 */

/** Selector for command CMD_RTX_Options_Set.
    List of values starting at @ref HMH_CMD_RTX_OPTIONS_SET_V2
*/
typedef T_HMH_ParaSel T_HMH_CmdRtxOptionsSetSel;
/* Values for T_HMH_CmdRtxOptionsSetSel */
/** Selection for VDSL2 (all Profiles) */
#define    HMH_CMD_RTX_OPTIONS_SET_V2  0
/** Selection for G.FAST (Reserved for future use) */
/* #define    HMH_CMD_RTX_OPTIONS_SET_FAST  1 */

/** Selector Size */
#define    HMH_CMD_RTX_OPTIONS_SET_SEL_SIZE  1


/** RtxOptions: Intra DTU Interleaving Tx; (VDSL only).
    Enables/Disables support for intra DTU interleaving in transmit direction.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8858_RTX_INTRA_ILV_TX_MASK 0x0008u
/** Parameter2: bit offset of HMH_8858_RTX_INTRA_ILV_TX_MASK.  */
#define HMH_8858_RTX_INTRA_ILV_TX_POS 3
/** RtxOptions: Intra DTU Interleaving Rx; (VDSL only).
    Enables/Disables support for intra DTU interleaving in receive direction.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8858_RTX_INTRA_ILV_RX_MASK 0x0004u
/** Parameter2: bit offset of HMH_8858_RTX_INTRA_ILV_RX_MASK.  */
#define HMH_8858_RTX_INTRA_ILV_RX_POS 2
/** RtxOptions: Extended memory in G.993.2 mode (=Non Vectoring); (VDSL only).
    Operation according to G.998.4 Annex D
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE; old G.993.2 standardized values are used
    - Default Value: @ref VNX_ENABLE

    @note
    The corresponding parameter for vectoring mode is @ref HMH_8858_EXT_MEM_G9935_ENABLE_MASK.
*/
#define HMH_8858_EXT_MEM_G9932_ENABLE_MASK 0x0002u
/** Parameter2: bit offset of HMH_8858_EXT_MEM_G9932_ENABLE_MASK.  */
#define HMH_8858_EXT_MEM_G9932_ENABLE_POS 1
/** RtxOptions: Extended memory in G.993.5 mode (Vectoring); (VDSL only).
    Operation according to G.998.4 Annex D.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE; old G.993.2 standardized values are used
    - Default Value: @ref VNX_ENABLE

    @note
    -# The corresponding parameter for non-vectoring mode is @ref HMH_8858_EXT_MEM_G9932_ENABLE_MASK.
    -# Indication in G.HS and SOC message (the latter at CPE only: R-MSG2: MAXDELAYOCTET_ext_R)
*/
#define HMH_8858_EXT_MEM_G9935_ENABLE_MASK 0x0001u
/** RtxOptions: bit offset of HMH_8858_EXT_MEM_G9935_ENABLE_MASK.  */
#define HMH_8858_EXT_MEM_G9935_ENABLE_POS 0


/** Configuration parameters for command CMD_RTX_Options_Set. */
typedef struct
{
   /** RtxOptions.
       Bitmap starting at @ref HMH_8858_RTX_INTRA_ILV_TX_MASK.
    */
   T_HMH_ParaU16 RtxOptions;
} T_HMH_CmdRtxOptionsSetSingle;

/** @} */ /* _HMH_CMD_RTX_OPTIONS_SET_DEF_ */




/*===================== Command border =========================================*/
/** @addtogroup _CMD_LATENCY_PATH_TX_SET_DEF_  Specific Definitions for CMD_Latency_Path_Tx_Set
 *  @{
 */

/** Selector for command CMD_Latency_Path_Tx_Set.
    List of values starting at @ref HMH_CMD_LATENCY_PATH_TX_SET_SEL_A1
*/
typedef T_HMH_ParaSel T_HMH_CmdLatencyPathTxSetSel;
/* Values for T_HMH_CmdLatencyPathTxSetSel */
/** Selection for ADSL1 */
#define    HMH_CMD_LATENCY_PATH_TX_SET_SEL_A1  0
/** Selection for ADSL2/2+/ VDSL2, No ROC, No Retransmission*/
#define    HMH_CMD_LATENCY_PATH_TX_SET_SEL_NON_ADSL1  1
/** Selection for ADSL2/2+/ VDSL2, No ROC, Retransmission*/
#define    HMH_CMD_LATENCY_PATH_TX_SET_SEL_NON_ADSL1_RETX  2
/** Selection for VDSL2, ROC, No Retransmission */
#define    HMH_CMD_LATENCY_PATH_TX_SET_SEL_VDSL2_ROC  3
/** Selection for G.FAST*/
#define    HMH_CMD_LATENCY_PATH_TX_SET_SEL_FAST 4

/** Selector Size */
#define    HMH_CMD_LATENCY_PATH_TX_SET_SEL_SIZE  5


/** Parameter1: LP0 Enable.

    Enable/Disable the usage of latency path 0 (LP0). Only if enabled, the
    following LP0 related parameters are effective.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE

    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8805_TX_LP0_ENABLE_MASK 0x8000u
/** Parameter1: bit offset of HMH_8805_TX_LP0_ENABLE_MASK.  */
#define HMH_8805_TX_LP0_ENABLE_POS 15
/** Parameter1: ADSL1 LP0 Pseudo Mode. 
    Only effective in ADSL1 and if BC0 is assigned to the interleaved path
    LP0 (LP0_BC0 = @ref VNX_TRUE). If enabled, LP0 is run with a maximum
    value of 1 for S ("pseudo fast ADSL1").

    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8805_TX_LP0_PSEUDO_MODE_MASK 0x0010u
/** Parameter1: bit offset of HMH_8805_TX_LP0_PSEUDO_MODE_MASK.  */
#define HMH_8805_TX_LP0_PSEUDO_MODE_POS 4
/** Parameter1: Reserved for BC1 */ 
#define HMH_8805_TX_LP0_BC1_MASK 0x0002u
/** Parameter1: bit offset of HMH_8805_TX_LP0_BC1_MASK.  */
#define HMH_8805_TX_LP0_BC1_POS 1
/** Parameter1: Bearer Channel 0 (BC0). 

    Assignment of BC0 to LP0.
    - @ref VNX_TRUE
    - @ref VNX_FALSE
    - Default Value: @ref VNX_TRUE
*/
#define HMH_8805_TX_LP0_BC0_MASK 0x0001u
/** Parameter1: bit offset of HMH_8805_TX_LP0_BC0_MASK.  */
#define HMH_8805_TX_LP0_BC0_POS 0

/** Parameter2: LP1 Enable. 
    Enable/Disable the usage of latency path 1 (LP1). Only if enabled, the
    following LP1 related parameters are effective.

    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8805_TX_LP1_ENABLE_MASK 0x8000u
/** Parameter2: bit offset of HMH_8805_TX_LP1_ENABLE_MASK.  */
#define HMH_8805_TX_LP1_ENABLE_POS 15
/** Parameter2: Reserved for BC1 */
#define HMH_8805_TX_LP1_BC1_MASK 0x0002u
/** Parameter2: bit offset of HMH_8805_TX_LP1_BC1_MASK.  */
#define HMH_8805_TX_LP1_BC1_POS 1
/** Parameter2: Bearer Channel 0 (BC0). 

    Assignment of BC0 to LP1.
    - @ref VNX_TRUE
    - @ref VNX_FALSE
    - Default Value: @ref VNX_FALSE
*/
#define HMH_8805_TX_LP1_BC0_MASK 0x0001u
/** Parameter2: bit offset of HMH_8805_TX_LP1_BC0_MASK.  */
#define HMH_8805_TX_LP1_BC0_POS 0

/** Configuration parameters for command CMD_Latency_Path_Tx_Set. */
typedef struct
{
   /** Parameter1.
       Bitmap starting at @ref HMH_8805_TX_LP0_ENABLE_MASK
    */
   T_HMH_ParaU16 Parameter1;
   /** Parameter2.
       Bitmap starting at @ref HMH_8805_TX_LP1_ENABLE_MASK
    */
   T_HMH_ParaU16 Parameter2;
} T_HMH_CmdLatencyPathTxSetSetSingle;

/** @} */ /* _CMD_LATENCY_PATH_TX_SET_DEF_ */

/*===================== Command border =========================================*/
/** @addtogroup _CMD_LATENCY_PATH_RX_SET_DEF_  Specific Definitions for CMD_Latency_Path_Rx_Set
 *  @{
 */

/** Selector for command CMD_Latency_Path_Rx_Set.
    List of values starting at @ref HMH_CMD_LATENCY_PATH_RX_SET_SEL_A1
*/
typedef T_HMH_ParaSel T_HMH_CmdLatencyPathRxSetSel;
/* Values for T_HMH_CmdLatencyPathRxSetSel */
/** Selection for ADSL1 */
#define   HMH_CMD_LATENCY_PATH_RX_SET_SEL_A1  0
/** Selection for ADSL2/2+/ VDSL2, No ROC, No Retransmission*/
#define   HMH_CMD_LATENCY_PATH_RX_SET_SEL_NON_ADSL1  1
/** Selection for ADSL2/2+/ VDSL2, No ROC, Retransmission*/
#define   HMH_CMD_LATENCY_PATH_RX_SET_SEL_NON_ADSL1_RETX  2
/** Selection for VDSL2, ROC, No Retransmission */
#define   HMH_CMD_LATENCY_PATH_RX_SET_SEL_VDSL2_ROC  3
/** Selection for G.FAST */
#define   HMH_CMD_LATENCY_PATH_RX_SET_SEL_FAST  4

/** Selector Size */
#define   HMH_CMD_LATENCY_PATH_RX_SET_SEL_SIZE  5


/** Parameter1: LP0 Enable. 
    Enable/Disable the usage of latency path 0 (LP0). Only if enabled, the
    following LP0 related parameters are effective.

    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_ENABLE
*/
#define HMH_8806_RX_LP0_ENABLE_MASK 0x8000u
/** Parameter1: bit offset of HMH_8806_RX_LP0_ENABLE_MASK.  */
#define HMH_8806_RX_LP0_ENABLE_POS 15
/** Parameter1: ADSL1 LP0 Pseudo Mode. 
    Only effective in ADSL1 and if BC0 is assigned to the interleaved path
    LP0 (LP0_BC0 = @ref VNX_TRUE). If enabled, LP0 is run with a maximum
    value of 1 for S ("pseudo fast ADSL1").

    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8806_RX_LP0_PSEUDO_MODE_MASK 0x0010u
/** Parameter1: bit offset of HMH_8806_RX_LP0_PSEUDO_MODE_MASK.  */
#define HMH_8806_RX_LP0_PSEUDO_MODE_POS 4
/** Parameter1: Reserved for BC1 */
#define HMH_8806_RX_LP0_BC1_MASK 0x0002u
/** Parameter1: bit offset of HMH_8806_RX_LP0_BC1_MASK.  */
#define HMH_8806_RX_LP0_BC1_POS 1
/** Parameter1: Bearer Channel 0 (BC0). 
    Assignment of BC0 to LP0.

    - @ref VNX_TRUE
    - @ref VNX_FALSE
    - Default Value: @ref VNX_TRUE
*/
#define HMH_8806_RX_LP0_BC0_MASK 0x0001u
/** Parameter1: bit offset of HMH_8806_RX_LP0_BC0_MASK.  */
#define HMH_8806_RX_LP0_BC0_POS 0

/** Parameter2: LP1 Enable. 
    Enable/Disable the usage of latency path 1 (LP1). Only if enabled, the
    following LP1 related parameters are effective.

    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_8806_RX_LP1_ENABLE_MASK 0x8000u
/** Parameter2: bit offset of HMH_8806_RX_LP1_ENABLE_MASK.  */
#define HMH_8806_RX_LP1_ENABLE_POS 15
/** Parameter2: Reserved for BC1 */
#define HMH_8806_RX_LP1_BC1_MASK 0x0002u
/** Parameter2: bit offset of HMH_8806_RX_LP1_BC1_MASK.  */
#define HMH_8806_RX_LP1_BC1_POS 1
/** Parameter2: Bearer Channel 0 (BC0). 

    Assignment of BC0 to LP1.
    - @ref VNX_TRUE
    - @ref VNX_FALSE
    - Default Value: @ref VNX_FALSE
*/
#define HMH_8806_RX_LP1_BC0_MASK 0x0001u
/** Parameter2: bit offset of HMH_8806_RX_LP1_BC0_MASK.  */
#define HMH_8806_RX_LP1_BC0_POS 0

/** Configuration parameters for command CMD_Latency_Path_Rx_Set. */
typedef struct
{
   /** Parameter1.
       Bitmap starting at @ref HMH_8806_RX_LP0_ENABLE_MASK
    */
   T_HMH_ParaU16 Parameter1;
   /** Parameter2.
       Bitmap starting at @ref HMH_8806_RX_LP1_ENABLE_MASK
    */
   T_HMH_ParaU16 Parameter2;
} T_HMH_CmdLatencyPathRxSetSetSingle;

/** @} */ /* _CMD_LATENCY_PATH_RX_SET_DEF_ */



/*===================== Command border =========================================*/
/** @addtogroup _CMD_GAIN_CALIBRATION_SET_DEF_  Specific Definitions for CMD_Gain_Calibration_Set
 *  @{
 */

/** Selector for command CMD_Gain_Calibration_Set.
    List of values starting at @ref HMH_CMD_GAIN_CALIBRATION_SET_ADSL
*/
typedef T_HMH_ParaSel T_HMH_CmdGainCalibrationSetSel;
/* Values for T_HMH_CmdGainCalibrationSetSel */
/** Selection for ADSL */
#define    HMH_CMD_GAIN_CALIBRATION_SET_ADSL  0
/** Selection for VDSL */
#define    HMH_CMD_GAIN_CALIBRATION_SET_VDSL  1
/** Selection for G.FAST */
#define    HMH_CMD_GAIN_CALIBRATION_SET_FAST  2

/** Selector Size */
#define    HMH_CMD_GAIN_CALIBRATION_SET_SEL_SIZE  3


/** Sets transmit and receive gain value for the gain calibration. */
typedef struct
{
   /** Transmit Path Gain Calibration.
   Gain calibration value in signed Q8.8 format (dB).
   - Range : -128.0 to +127.996 (dB)
   - Default Value: 0 dB
   - Format : Q8.8 
   
   Hex values for Q8.8:
   - Min. Value: 8000H
   - Max. Value: 7FFFH
   - Default Value: 0H

   @note
   -  7FFFH[Q8.8] = +127.996 dB
   -  0100H[Q8.8] = 1.0 dB
   -  0080H[Q8.8] = 0.5 dB
   -  0000H[Q8.8] = 0.0 dB
   -  FF80H[Q8.8] = -0.5 dB
   -  FF00H[Q8.8] = -1.0 dB
   -  8000H[Q8.8] = -128 dB
   */
   T_HMH_ParaS16 GainTx;
   /** Receive Path Gain Calibration.
   Gain calibration value in signed Q8.8 format (dB).
   - Range: -128.0 to +127.996 (dB)
   - Default Value: 0 dB
   - Format : Q8.8
   
   Hex values for Q8.8:
   - Min. Value: 8000H
   - Max. Value: 7FFFH
   - Default Value: 0H
   */
   T_HMH_ParaS16 GainRx;
} T_HMH_CmdGainCalibrationSetSingle;

/** @} */ /* _CMD_GAIN_CALIBRATION_SET_DEF_ */


/*===================== Command border =========================================*/
/** @addtogroup _CMD_OH_RATE_SET_DEF_ Selector T_HMH_CmdOhRateSetSel
 *  @{
 */

/** Selector for command CMD_OH_Rate_Set.
    List of values starting at @ref HMH_CMD_OH_RATE_SET_ADSL2
*/
typedef T_HMH_ParaSel T_HMH_CmdOhRateSetSel;

/* Values for T_HMH_CmdOhRateSetSel */
/** Selection for ADSL2/ADSL2+ */
#define    HMH_CMD_OH_RATE_SET_ADSL2  0
/** Selection for VDSL2 */
#define    HMH_CMD_OH_RATE_SET_VDSL2  1
/** Selector for G.FAST */
#define    HMH_CMD_OH_RATE_SET_FAST  2

/** Selector Size */
#define    HMH_CMD_OH_RATE_SET_SEL_SIZE  3

 
/** Configures the minimum rate of the message based overhead and assigns the
   latency path for it. (Section 7.3.1.5 of G.997.1)
   In ADSL mode, the message is applicable only for ADSL2/2+.

   @note
   In the case of vectoring mode with EOC back channel usage the minimum OH rate is
   internally raised to a minimum of US 64kbit/s and DS 200kbit/s. Lower configuration
   values are ignored, higher values are still configurable.
*/
typedef struct
{
   /** MSGMINds, Minimum OH Rate DS.
   Minimum overhead rate downstream in kbit/s
   (Section 7.3.1.5.2 of G.997.1)
   VDSL: 16-248 kBit/s
   - Min. Value: 10H
   - Max. Value: F8H
   - Default Value: 10H

   ADSL: 4-64 kBit/s
   - Min. Value: 04H
   - Max. Value: 40H
   - Default Value: 04H
   */
   T_HMH_ParaU16 MinOhRateDs;
   /** MSGMINus, Minimum OH Rate US.
   Minimum overhead rate upstream in kbit/s
   (Section 7.3.1.5.1 of G.997.1)
   VDSL: 16-248 kBit/s
   - Min. Value: 10H
   - Max. Value: F8H
   - Default Value: 10H

   ADSL: 4-64 kBit/s
   - Min. Value: 04H
   - Max. Value: 40H
   - Default Value: 04H
   */
   T_HMH_ParaU16 MinOhRateUs;
   /** US Latency Path Selector.
   For single latency, the overhead channel is per default configured for the
   available latency path. It is not allowed to configure the overhead channel
   for an unavailable latency path.
   For dual latency, the overhead channel has to be assigned to either LP0 or
   LP1.
   - Default Value: @ref VNX_LP0
   */
   T_HMH_ParaU16 LatencyPath;
} T_HMH_CmdOhRateSetSingle;


 /** @} */   /* _CMD_OH_RATE_SET_DEF_ */


/*===================== Command border =========================================*/

/** @addtogroup _CMD_ADSL_L2BC_CONFIGURE_DEF_  Struct T_HMH_CmdAdslL2BcConfigureSingle
 *  @{
 */

/** Bearer channel specific L2 low-power mode configuration parameters. */
typedef struct
{
   /** Maximum Data Rate in L2 Mode.
   This is the maximum downstream rate to be used after a L2 transition for the
   particular bearer channel. The rate is specified in terms of LP
   4000 x LP = Rate in Bit/s) with a range according to table 7-23/G.992.3.
   - Min. Value: 1D
   - Max. Value: 1024D
   - Default Value: 512D
   */
   T_HMH_ParaU16 MaxL2Rate;
   /** Minimum Data Rate in L2 Mode.
   This is the minimum downstream rate to be used after a L2 transition for the
   particular bearer channel. The rate is specified in terms of LP
   (4000 x LP = Rate in Bit/s) with a range according to table 7-23/G.992.3.
   - Min. Value: 1D
   - Max. Value: 1024D
   - Default Value: 32D
   */
   T_HMH_ParaU16 MinL2Rate;
   /** Threshold for the Payload Rate Ratio.
   The payload rate ratio (net data rate utilization) is defined as
   for ATM:
   TX_User_Cells / (TX_User_Cells + TX_Idle_Cells)
   for PTM:
   TX_User_Bytes / (TX_User_Bytes + TX_Idle_Bytes)

   The VINAX observes the payload rate ratio PRR for the particular bearer
   channel and compares it against a threshold PRR_TH. The measured payload rate
   ratio is in case of ATM the number of ATM user cells divided by number of ATM
   cells (user + idle cells) over a time window of 4096 symbols (4096/4000 s)
   for averaging. Measurement and comparison with PRR_TH is done every 4096
   symbols. First measurement after showtime entry can be done after 4096
   symbols in showtime. As soon as there is an under-run of the threshold, a
   timer with L2_GUARD is started. If the payload rate ratio stays below PRR_TH
   while the timer runs, upon expiration of L2_GUARD an L2 entry is initiated.

   This parameter takes effect only, if the feature "Automatic L2 Entry" is
   enabled (bit HMH_8904_E9_MASK in message CMD_Modem_FSM_Options_Set).

   The PRR_TH value is in linear Q1.15 format (e.g. for a threshold related to a
   traffic ratio of 128 kbit/s to 16384 kbit/s which is a ratio of 2exp-7, PRR_TH
   has to be 0100H).

   PRR_TH_Q1.15_hex_value = DEC2HEX(payload_rate_ratio_value * 2exp15)

   - Special Value: FFFFH; If the special value is configured, an AUTO_L2_ENTRY_RATE
   is configured directly instead of the payload rate ratio.
   - Default Value: 0100H

   @note
   Needed for automatic L2 entry; ignored in case of manual L2 handling
   */
   T_HMH_ParaU16 PrrTh;
   /** Guard Time before entering L2 Mode.

   See explanation for PRR_TH.
   The time duration is given in seconds.
   - Min. Value: 1D
   - Max. Value: 1024D
   - Default Value: 300D

   @note
   Needed for automatic L2 entry; ignored in case of manual L2 handling
   */
   T_HMH_ParaU16 L2Guard;
   /** Minimum duration of L2 exit condition A for automatic L2 exit.

   The condition A for automatic exit is Number of user cells > 0 and Number of
   idle cells = 0 for a time of EXIT_PERIODS x 232 microseconds.

   This parameter takes effect only, if the feature "Automatic L2 Exit" is
   enabled (bit E10 in message CMD_ModemFSM_OptionsSet).
   - Min. Value: 1D
   - Max. Value: 32768D
   - Default Value: 16D

   @note
   - Needed for automatic L2 exit; ignored in case of manual L2 handling; values
   smaller than 500 should be used; see guideline.
   Guideline for Values:

   - The time window of EXIT_PERIODS should be at least the transmission time of 2
   ATM cells at L2NDR. L2NDR is the net data rate which is available for ATM
   traffic in L2.==> EXIT_PERIODS >= ceil(2*53*8 / L2NDR / 232microseconds)+2
   - If L2CBR is a constant bit rate of user traffic which shall be possible in L2
   without triggering an L2 exit the time window has to have the size that L2CBR
   leads to at least 1 idle cell insertion at L2NDR.==> EXIT_PERIODS = ceil(53*8
   / (L2NDR - L2CBR) / 232microseconds)+2
   - If there is no special requirement regarding L2CBR the recommended value is
   L2CBR = L2NDR/2.==> EXIT_PERIODS = max{ceil(53*8 / (L2NDR - L2CBR) / 232microseconds)
   +2, ceil(2*53*8 / L2NDR / 232microseconds) +2}
   */
   T_HMH_ParaU16 ExitPeriods;
   /** Minimum duration of L2 exit condition B for automatic L2 exit.

   The condition B for automatic exit is TX ATM cell buffer full for a time of
   EXIT_PERIODS_FULL x 232 microseconds and is OR-connected with condition A if
   EXIT_PERIODS_FULL is not equal 0. If EXIT_PERIODS_FULL is equal 0 then only
   condition A is valid.

   This parameter takes effect only, if the feature "Automatic L2 Exit" is
   enabled (bit E10 in message CMD_ModemFSM_OptionsSet).
   - Min. Value: 0D
   - Max. Value: 32768D
   - Default Value: 0D

   @note
   Optional for automatic L2 exit; ignored in case of manual L2 handling
   */
   T_HMH_ParaU16 ExitPeriodsFull;
   /** Auto-L2 Entry Rate.

   Via this parameter, it is possible to configure directly an auto-L2 entry
   rate instead of calculation and setting of PRR_TH. This parameter will be
   evaluated by FW only if PRR_TH = FFFFH.
   This parameter shall contain the desired L2 entry rate in kbit/s. Permitted
   range is 32 kbit/s to 10000 kbit/s.
   - Min. Value: 32D
   - Max. Value: 10000D
   - Default Value: 128D
   */
   T_HMH_ParaU16 AutoL2EntryRate;
} T_HMH_CmdAdslL2BcConfigureSingle;

/** @} */ /* _CMD_ADSL_L2BC_CONFIGURE_DEF_ */


/*===================== Command border =========================================*/

 /** @addtogroup _SRA_CONFIGURE_DEF_ Specific Definitions for 
                 CMD_SRA_Tx_Configure and CMD_SRA_Rx_Configure
 *  @{               
 */

 /** Selector. 
     List of values starting at @ref HMH_CMD_SRA_CONFIGURE_SEL_XDSL */
 typedef T_HMH_ParaSel T_HMH_CmdSraConfigureSel;

 /* Values for T_HMH_CmdSraConfigureSel */
 /** Selection for VDSL2 */
#define    HMH_CMD_SRA_CONFIGURE_SEL_XDSL   0
 /** Selection for G.FAST */
#define    HMH_CMD_SRA_CONFIGURE_SEL_FAST   1
 /** Selector Size */
#define    HMH_CMD_SRA_CONFIGURE_SEL_SIZE   2

/** SRA Configuration parameters */
typedef struct
{
   /** Downshift Noise Margin. 
   Rate adaptation downshift noise margin ((S)RA-DSNRM) \n
   (Section 7.3.1.4.7/8 of G.997.1 and 7.1.4.5/6 of G.997.2)
   - Range: 0 to 31 dB
   - Resolution: 0.1 dB
   - Default: 1.0 dB (VDSL, ADSL)
   - Default: 5.0 dB (G.FAST)
   Coding rule for the value to be inserted here is:  value= 10*RA_DSNRM [dB]
   - Min. Value: 0D
   - Max. Value: 310D
   - Default Value: 10D (VDSL, ADSL)
   - Default Value: 50D (G.FAST)
   */
   T_HMH_ParaU16 RaDsnrm;
   /** Downshift Time Interval.
   Rate adaptation minimum time interval for downshift rate adaptation ((S)RA-DTIME). \n
   (Section 7.3.1.4.9/10 of G.997.1 and 7.1.4.7/8 of G.997.2). 
   The time interval is given in 1 s steps.
   - Min. Value: 0D
   - Max. Value: 16383D
   - Default Value: 1 (VDSL, ADSL)
   - Default Value: 2 (G.FAST)
   */
   T_HMH_ParaU16 RaDtime;
   /** Upshift Noise Margin.
   Rate adaptation upshift noise margin ((S)RA-USNRM) \n
   (Section 7.3.1.4.3/4 of G.997.1 and 7.1.4.1/2 of G.997.2)
   - Resolution: 0.1 dB
   - Range: 0 to 31 dB
   - Default: 11.0 dB (VDSL, ADSL)
   - Default: 7.0 dB; (G.FAST)
   Coding rule for the value to be inserted here is:  value= 10*RA_USNRM [dB]
   - Min. Value: 0D
   - Max. Value: 310D
   - Default Value: 110D (VDSL, ADSL)
   - Default Value: 70D  (G.FAST)
   */
   T_HMH_ParaU16 RaUsnrm;
   /** Upshift Time Interval.
   Rate adaptation minimum time interval for upshift rate adaptation((S)RA-UTIME).
   
   (Section 7.3.1.4.5/6 of G.997.1 and 7.1.4.3/4 of G.997.2)
   
   The time interval is given in 1 s steps.
   - Min. Value: 0D
   - Max. Value: 16383D
   - Default Value: 1 (VDSL, ADSL)
   - Default Value: 8 (G.FAST)
   */
   T_HMH_ParaU16 RaUtime;
} T_HMH_CmdSraConfigureSingle;

/** @} */ /* _SRA_CONFIGURE_DEF_ */

/*===================== Command border =========================================*/

/** @addtogroup _CMD_FRA_CONFIGURE_DEF_  Struct T_HMH_FraConfig
 *  @{
 */

/** FraOptions: Vendor Specific FRA Trigger Criteria (FRA-VENDISC).  
    Defines whether vendor discretionary FRA triggering criteria may be used.
    - @ref VNX_ENABLE
    - @ref VNX_DISABLE
    - Default Value: @ref VNX_DISABLE
*/
#define HMH_FRA_VENDISC_MASK 0x0001u
/** Bit offset of HMH_FRA_VENDISC_MASK . */
#define HMH_FRA_VENDISC_POS 0
 
 
/** Fast Rate Adaptation (FRA) Configuration Structure. */
typedef struct
{
   /** FRA Time Window (FRA-TIME). 
    Duration of the Fast rate adaptation (FRA) time window used in the standard FRA 
    triggering criteria.
    
    (Section 7.1.5.1 of G.997.2). 
    - Resolution: 1 logical frame length
    - Range: 1 to 24 (if MF=36) and 1 to 36 (if MF=23)
    - Min. Value: 1D
    - Max. Value: 36D
    - Default: 8 (if MF=36) and 12 (if MF=23)
    - Special Value: 0; Used to indicate that both monitoring of the percentage of 
                     degraded subcarriers (see clause 13.3.1.1.1.2) and monitoring 
           of the number of rtx-uc anomalies (see clause 13.3.1.1.1.3) are disabled. 
    */
    T_HMH_ParaU16 FraTime;
    /** FRA Minimum Percentage of Degraded Tones (FRA-NTONES). 
    The minimum percentage of subcarriers with bi>0 that are to be detected as 
    degraded ones over the time window equal to FRA-TIME in order to arm the first 
    FRA triggering criterion. The format is in 1 percent steps.
    
    (Section 7.1.5.2 of G.997.2). 
    - Min. Value: 1D
    - Max. Value: 100D
    - Default Value: 50D
    - Special Value: 0; Indicates that monitoring of the percentage of degraded
                        sub-carriers is disabled. 
    */
    T_HMH_ParaU16 FraNtones;
    /** FRA Number of Uncorrectable DTUs (FRA-RTX-UC). 
    The minimum number of rtx-uc anomalies received throughout a time window 
    equal to FRA-TIME for the direction in order to arm the second FRA 
    triggering criterion.
    
    (Section 7.1.5.3 of G.997.2). 
    - Min. Value: 1D
    - Max. Value: 1023D
    - Default Value: 150D
    - Special Value: 0; Indicates that monitoring of the number of rtx-uc 
                        anomalies is disabled. 
    */
    T_HMH_ParaU16 FraRtxUc;
    /** FraOptions: FRA Options. 
    Bitmap with FRA Options starting at @ref HMH_FRA_VENDISC_MASK */
    T_HMH_ParaU16 FraOptions;
} T_HMH_FraConfig;

/** @} */ /* _CMD_FRA_CONFIGURE_DEF_ */


/*===================== Command border =========================================*/

/** @addtogroup _CMD_HYBRID_LD_SETUP_DEF_  Specific Definitions for CMD_Hybrid_Linedriver_Setup and ACK_Hybrid_Linedriver_Setup_Get
 *  @{
 */

/** HybridSubtype: ISDN Selection. 
    Applicable for all hybrid types. Used to control loop termination impedance 
    in unpowered mode through GPIO.
    - @ref VNX_ENABLE; (ISDN)
    - @ref VNX_DISABLE; (POTS)
    - Default Value: @ref VNX_DISABLE 
*/
#define HMH_8101_HYB_ISDN_MASK 0x0100u
/** Bit offset of HMH_8101_HYB_ISDN_MASK   */
#define HMH_8101_HYB_ISDN_POS 8

/** HybridSubtype: G.Fast Input high-pass filter, RXIN2. 
    4-Bit field to describe the high-pass assembled in front of  
    G.fast differential input RXIN2.
    - 0000B:  2MHz
    - 0001B: 17MHz
    - 0010B: 35MHz
    - Default Value: 0001B */
#define HMH_8101_HYB_RXIN2_MASK 0x00F0u
/** Bit offset of HMH_8101_HYB_RXIN2_MASK   */
#define HMH_8101_HYB_RXIN2_POS 4

/** HybridSubtype: G.fast Input high-pass filter, RXIN1. 
   4-Bit field to describe the high-pass assembled in front of  
   G.fast differential input RXIN1.
   - 0000B:  2MHz
   - 0001B: 17MHz
   - 0010B: 35MHz
   - Default Value: 0000B */
#define HMH_8101_HYB_RXIN1_MASK 0x000Fu
/** Bit offset of HMH_8101_HYB_RXIN1_MASK   */
#define HMH_8101_HYB_RXIN1_POS 0


/** Basic hybrid and line driver setup. */
typedef struct
{
    /** Hybrid Type Selection.
        Selection of the used basic hybrid type.
        - @ref HYB_TYPE_DUAL
        - @ref HYB_TYPE_SINGLE_FAST
        - @ref HYB_TYPE_SINGLE_MULTI
        - Default Value: HYB_TYPE_DUAL
    */
    T_HMH_ParaU16 HybridType;
    /** Hybrid Subtype.
        Bitmap, description starting at @ref HMH_8101_HYB_ISDN_MASK. */
    T_HMH_ParaU16 HybridSubtype;
    
    /** G.Fast capable Line Driver Selection. 
    Types:
    - @ref LD_FAST_LE87281; (Microsemi Single Channel G.FAST Linedriver (+VDSL/ADSL)) 
    - @ref LD_FAST_LE87285; (LE87285 Microsemi Single Channel G.FAST Linedriver (+VDSL/ADSL)) 
    - @ref LD_FAST_LE87286; (LE87286 Microsemi Single Channel G.FAST Linedriver (+VDSL/ADSL)) 
    - @ref LD_FAST_THS6301; (Texas Instruments Linedriver, Single Channel G.FAST Linedriver.)
    - @ref LD_FAST_HNX106;  (Lantiq)
    - Default Value: @ref LD_FAST_LE87285
    */
    T_HMH_ParaU16 LdTypeFast;
    
    /** DSL Line Driver Selection. 
    Effective only for HybridType = HYB_TYPE_DUAL, otherwise ignored.
    Types:
    - @ref LD_DSL_INTEL_PSB80108
    */
    T_HMH_ParaU16 LdTypeDsl;
 
    /** G.FAST Loop Termination. 
  
    - 0x0: Variable; It saves power, if we are allowed to change the termination impedance.
    - 0x1: Constant; The system must terminate the loop in any mode always with the 
                     same impedance (through line driver's active RX mode capability).
    - Default Value: 1
    */
    T_HMH_ParaU16 LoopTerminationFast;

    /** DSL Loop Termination. 
    Effective only for HybridType = HYB_DUAL, otherwise ignored.
    - 0x0: Variable; It saves power, if we are allowed to change the termination impedance.
    - 0x1: Constant; The system must terminate the loop in any mode always with the 
                     same impedance (through line driver's active RX mode capability).
    - Default Value: 0
    */
    T_HMH_ParaU16 LoopTerminationDsl;

    /** G.FAST Linedriver Power Supply. 
       - Resolution: 0.1 V
       - Range: 6 to 14 V
       - Default Value: 12 V
 
    The format of the parameter is 10*SupplyVoltage[V], resulting in
       - Min. Value: 60D
       - Max. Value: 140D
       - Default Value: 120D
    
    @note
    14V is needed for Microsemi Le872xx in order to produce 14.5dBm.
    */
    T_HMH_ParaU16 LdSupplyFast;

    /** DSL Linedriver Power Supply. 
    Effective only for HybridType = HYB_DUAL, otherwise ignored.
       - Resolution: 0.1 V
       - Range: 6 to 14 V
       - Default Value: 12 V
       The format of the parameter is 10*SupplyVoltage[V], resulting in
       - Min. Value: 60D
       - Max. Value: 140D
       - Default Value: 120D
    
    @note
    14V is needed for Microsemi Le872xx in order to produce 14.5 dBm.
    */
    T_HMH_ParaU16 LdSupplyDsl;

    /** Hybrid Relay Control Mode.
        Selection of hybrid relay control mode (Bi/Mono stable relay).
        - @ref HYB_REL_MODE_BI
        - @ref HYB_REL_MODE_MONO
        - Default Value: @ref HYB_REL_MODE_MONO
     */
    T_HMH_ParaU16 HybridRel;

} T_HMH_HybridLdSetup;

/** @} */ /* _CMD_HYBRID_LD_SETUP_DEF_ */

/*===================== Command border =========================================*/
/** @addtogroup _CMD_DELT_CALIBRATION_RX_SET_DEF_  Specific Definitions for CMD_DELT_Calibration_Rx_Set
 *  @{
 */

/** Selector for command CMD_DELT_Calibration_Rx_Set.
    List of values starting at @ref HMH_CMD_DELT_CALIBRATION_RX_SET_SEL_XDSL
*/
typedef T_HMH_ParaSel T_HMH_CmdDeltCalibrationRxSetSel;
/* Values for T_HMH_CmdDeltCalibrationRxSetSel */

/** Selection for VDSL (all profiles) and ADSLx.
    QLN based compensation (QLNps) */
#define    HMH_CMD_DELT_CALIBRATION_RX_SET_SEL_XDSL  0
/** Selection for G.FAST, QLN based compensation (QLNps) */
#define    HMH_CMD_DELT_CALIBRATION_RX_SET_SEL_FAST  1
/** Selection for VDSL and ADSLx. 
    Hlog based compensation (HLOGps, HLINps, LATN, SATN) */
#define    HMH_CMD_DELT_CALIBRATION_HLOG_RX_SET_SEL_XDSL  2
/** Selection for G.FAST, Hlog based compensation (HLOGps, LATN, SATN) */
#define    HMH_CMD_DELT_CALIBRATION_HLOG_RX_SET_SEL_FAST  3

/** Selector Size */
#define    HMH_CMD_DELT_CALIBRATION_RX_SET_SEL_SIZE  4


/** Parameter0: Enable Scaling.
   Enables/disables scaling in Rx-Processing results.
   (If this bit and HMH_8841_COMP_MASK are both disabled, the host can read out
   unprocessed receive data.)
   - Default Value: @ref VNX_ENABLE
*/
#define HMH_8841_SCALE_MASK 0x0004u
/** Bit offset of HMH_8841_SCALE_MASK  */
#define HMH_8841_SCALE_POS 2

/** Parameter0: Enable FW internal RX compensation envelope
   Enables/disables the usage of FW internal default compensation envelope and thus
   ignore the envelope breakpoints from this command.
   - Default Value: @ref VNX_ENABLE
*/
#define HMH_8841_INTERNAL_MASK 0x0002u
/** Bit offset of HMH_8841_COMP_MASK  */
#define HMH_8841_INTERNAL_POS 1

/** Parameter0: Enable RX Compensation
   Enables/disables receive compensation so that the host can read out uncompensated
   Qln values and then calibrate the system by calculating new compensation
   breakpoints.
   - Default Value: @ref VNX_ENABLE
*/
#define HMH_8841_COMP_MASK 0x0001u
/** Bit offset of HMH_8841_COMP_MASK  */
#define HMH_8841_COMP_POS 0

/** Structure containing Rx calibration information for PMD test parameters. */
typedef struct
{
    /** Parameter0 .
    Bitmap, description starting at @ref HMH_8841_COMP_MASK */
    T_HMH_ParaU16 Parameter0;
    /** Breakpoint Descriptor table for compensation envelope. */
    T_HMH_CompBreakTable BreakTable;
} T_HMH_CmdDeltCalibrationRxSetSingle;

/** @} */ /* _CMD_DELT_CALIBRATION_RX_SET_DEF_ */

/*===================== Command border =========================================*/

/** Controls the band usage in transmit direction. */
/** @addtogroup _CMD_BAND_CONTROL_TX_SET_DEF_  Specific Definitions for CMD_Band_Control_Tx_Set
 *  @{
 */

/** Selector for command CMD_Band_Control_Tx_Set.
    List of values starting at @ref CMD_BAND_CONTROL_TX_SET_SEL_VDSL2 */
typedef T_HMH_ParaSel T_HMH_CmdBandControlTxSetSel;

/* Values for T_HMH_CmdBandControlTxSetSel */
/** Selection for VDSL2 */
#define    CMD_BAND_CONTROL_TX_SET_SEL_VDSL2  0
/** Selection for G.FAST */
#define    CMD_BAND_CONTROL_TX_SET_SEL_FAST  1
/** Selector Size */
#define    CMD_BAND_CONTROL_TX_SET_SEL_SIZE  2


/** Struct with Tx bands data.   */
typedef struct
{
    /** Number of Tx Bands.
    VDSL:
    - Default Value: 2D
    - Min. Value: 0D
    - Max. Value: 5D

    G.FAST:
    - Default Value: 1D
    - Min. Value: 0D
    - Max. Value: 1D
    */
    T_HMH_ParaU16 NumTxBands;
    /** TX Band Descriptor.
    Band Descriptor for transmit band definition consisting of the first and the
    last tone index of the band.
    \n Default Values (VDSL):
    - Band[0].First = 33   Band[0].Last = 857
    - Band[1].First = 1218 Band[1].Last = 1959

    \n Default Values (G.FAST):
    - Band[0].First = 43   Band[0].Last = 2047
    */
    T_HMH_VnxToneIndex Band[HMH_MAX_NUM_TX_BANDS];
} T_HMH_CmdBandControlTxSetSingle;

/** @} */ /* _CMD_BAND_CONTROL_TX_SET_DEF_ */


/*===================== Command border =========================================*/
/** @addtogroup _CMD_BAND_CONTROL_RX_SET_DEF_  Specific Definitions for CMD_Band_Control_Rx_Set
 *  @{
 */

/** Selector for command CMD_Band_Control_Rx_Set.
    List of values starting at @ref CMD_BAND_CONTROL_RX_SET_SEL_VDSL2 */
typedef T_HMH_ParaSel T_HMH_CmdBandControlRxSetSel;

/* Values for T_HMH_CmdBandControlRxSetSel */
/** Selection for VDSL2 */
#define    CMD_BAND_CONTROL_RX_SET_SEL_VDSL2  0
/** Selection for G.FAST */
#define    CMD_BAND_CONTROL_RX_SET_SEL_FAST  1
/** Selector Size */
#define    CMD_BAND_CONTROL_RX_SET_SEL_SIZE  2

/** Struct with Rx bands data.   */
typedef struct
{
    /** Number of Rx Bands.
    VDSL:
    - Default Value: 2D
    - Min. Value: 0D
    - Max. Value: 5D

    G.FAST:
    - Default Value: 1D
    - Min. Value: 0D
    - Max. Value: 1D
    */
    T_HMH_ParaU16 NumRxBands;
   /** RX Band Descriptor.
   Band Descriptor for receive band definition consisting of the first and the
   last tone index of the band.
   
   Default Values (VDSL):
   - Band[0].First = 6   Band[0].Last = 31
   - Band[1].First = 882 Band[1].Last = 1193

   Default Values (G.FAST):
   - Band[0].First = 1   Band[0].Last = 2047
  */
   T_HMH_VnxToneIndex Band[HMH_MAX_NUM_RX_BANDS];
} T_HMH_CmdBandControlRxSetSingle;

/* Mark: #ifndef MTK_TARGET_DSL_API */

/** @} */ /* _CMD_BAND_CONTROL_RX_SET_DEF_ */
/*===================== Command border =========================================*/

/** @addtogroup _CMD_RFI_BAND_CONTROL_SET_DEF_  Specific Definitions for CMD_RFI_Band_Control_Set
 *  @{
 */

/** Selector for command CMD_RFI_Band_Control_Set.
List of values starting at @ref CMD_RFI_BAND_CONTROL_SET_SEL_VDSL2 */
typedef T_HMH_ParaSel T_HMH_CmdRfiBandControlSetSel;

/* Values for T_HMH_CmdBandControlRxSetSel */
/** Selection for VDSL2 */
#define    CMD_RFI_BAND_CONTROL_SET_SEL_VDSL2  0
/** Selection for G.FAST */
#define    CMD_RFI_BAND_CONTROL_SET_SEL_FAST  1

/** Selector Size */
#define    CMD_RFI_BAND_CONTROL_SET_SEL_SIZE  2


/** Struct with RFI bands to be notched out in the PSD of both directions. */
typedef struct
{
   /** Number of RFI Bands.
       - Default Value: 0D
       - Min. Value: 0D
       - Max. Value: 16D (VDSL)
       - Max. Value: 32D (G.FAST)
   */
   T_HMH_ParaU16 NumRfiBands;
   /** RFI Band Descriptor.
   Band Descriptor for RFI band definition consisting of the first and the last
   tone index of the band. The RFI bands are to be set in an ordered sequence
   with increasing tone indices.
   */
   T_HMH_VnxToneIndex RfiBand[HMH_MAX_NUM_RFI_BANDS];
} T_HMH_CmdRfiBandControlSetSingle;


/** Sets the RFI bands to be notched out in the PSD.
(Chapter 7.3.1.2.10 of G.997.1).  */
typedef struct
{
   T_HMH_ParaU16 NumRfiBands;
   /** The first band - last band from the descriptor "T_HMH_VnxToneIndex"
       will be splitted into the arrays TxBandLeftChannel and TxBandRightChannel.
   */
   T_HMH_ParaU16 aRfiBandLeftChannel[HMH_MAX_NUM_RFI_BANDS];
   /** Same comment as for left channel */
   T_HMH_ParaU16 aRfiBandRightChannel[HMH_MAX_NUM_RFI_BANDS];
} T_HMH_CmdRfiBandControlSingle;

/** @} */ /* _CMD_RFI_BAND_CONTROL_SET_DEF_ */
/*===================== Command border =========================================*/

/** @addtogroup _CMD_FAST_VECTOR_FEEDBACK_DEF_  Specific Definitions for G.Fast's Vectoring Feedback Report
 *  @{
 */

/** Vectoring band specific feedback report control parameters in G.FAST. */
typedef struct
{
    /** The sub-sampling factor to be applied to the vectored bands. 
    For every vectored band, the VF sample of the subcarrier with the smallest index 
    shall be transmitted first, followed by the VF sample of every Fsub-th subcarrier 
    within the vectored band. 
    - Default Value: 1
    */
    T_HMH_ParaU16 Fsub; 
    /** Maximum number of bits for reporting of a VF sample component (L_w). 
    Configured by the VCE for each vectored band separately. If L_w is set to 
    zero for a particular vectored band, that band shall not be reported. 
    L_w shall be set to a non-zero value for at least one vectored band. 
    - Default Value: 10
    */
    T_HMH_ParaU16 Lw;
    /** Lower bound of the bit index for reporting of a VF sample component.  
    (see G.9701 chapter 10.3.2.3.2). 
    - Default Value: 0
    */
    T_HMH_ParaU16 Bmin; 
    /** Upper bound of the bit index for reporting of a VF sample component.  
    (see G.9701 chapter 10.3.2.1) 
    - Default Value: 15
    */
    T_HMH_ParaU16 Bmax;
} T_HMH_VfControlParamsPvb;

/** @} */ /* _CMD_FAST_VECTOR_FEEDBACK_DEF_ */

/* Mark: #ifndef AVX_MCAT_CUSTOMER_FORMAT */

/*===================== Command border =========================================*/
/* Mark: #ifdef HSM_ENABLE_ADSL1_LITE */
/* Mark: #ifdef HSM_ENABLE_VDSL1 */
/* Mark: #ifndef MTK_TARGET_DSL_API */


#endif /* HMH_HOST_MESSAGES_DEFINES_H */
