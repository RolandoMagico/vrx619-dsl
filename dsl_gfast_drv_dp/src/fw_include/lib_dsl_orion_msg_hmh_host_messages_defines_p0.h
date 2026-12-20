/******************************************************************************

         Copyright (c) 2016 - 2018 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

******************************************************************************/
#ifndef HMH_HOST_MESSAGES_DEFINES_P0_H
#define HMH_HOST_MESSAGES_DEFINES_P0_H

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

#include "lib_dsl_orion_msg_hmh_host_messages_types_px.h"
#include "lib_dsl_orion_msg_mtk_host_messages_defines_px.h"

/*==============================================================================*/
/*===================== Build options  =========================================*/
/*==============================================================================*/






/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _CHAP_COMMON_CONST_ 
 *  @{
 */

/* ----- Common Constants Definition section ----- */
/** Disable a functionality or state */
#define VNX_DISABLE 0
/** Enable a functionality or state */
#define VNX_ENABLE 1
/** Disable a functionality or state */
#define VNX_DISABLE_N 1
/** Enable a functionality or state */
#define VNX_ENABLE_N 0
/** Logical value TRUE */
#define VNX_TRUE 1
/** Logical value FALSE */
#define VNX_FALSE 0
/** Functionality is supported */
#define SUPPORTED 1
/** Functionality is not supported */
#define NOT_SUPPORTED 0
/** Counter value is below threshold */
#define CNTR_OK 0
/** Counter threshold met or exceeded */
#define CNTR_THRESH_HIT 1
/** Link 0 is selected */
#define LINK0 0x0
/** Link 1 is selected */
#define LINK1 0x1
/** No Failure */
#define VNX_OK 0x0
/** Failure */
#define VNX_FAIL 0x1
/** EOC Failure */
#define VNX_EOCFAIL 0x2
/**  In progress */
#define VNX_IN_PROGRESS 1
/** Error */
#define VNX_ERROR 0x2
/** Request was rejected */
#define VNX_REJECTED 0x1
/** Latency Path 0, LP0 (ADSL2/2+, VDSL2)Interleaved Path (ADSL1) */
#define VNX_LP0 0x0
/** Latency Path 1, LP1 (ADSL2/2+, VDSL2)FastPath (ADSL1) */
#define VNX_LP1 0x1
/** Latency Path 2, LP2 (not for ADSL1) */
#define VNX_LP2 0x2
/** "Pseudo Fast Mode" (ADSL only):ADSL1: Interleaved-path with a maximum value of 1 for S (pseudo fast ADSL1) */
#define VNX_LP0_PSEUDO 0x3
/** Mailbox size in Bytes for message payload (= total mailbox size minus message header*/
#define MBX_SIZE 256

/** TPS-TC Type PTM */
#define HMH_TPS_TC_TYPE_PTM  0
/** TPS-TC Type ATM (ADSL only) */
#define HMH_TPS_TC_TYPE_ATM  1
/** Supported TPS-TC Types are both PTM and ATM. (ADSL only) */
#define HMH_TPS_TC_TYPE_PTM_ATM  2

/**  System side */
#define VNX_SYSTEM_SIDE 0x0
/**  Line side.   */
#define VNX_LINE_SIDE   0x1

/**  Disables the loop (back)*/
#define VNX_NO_LOOP 0x0
/**  Enables the loop */
#define VNX_LOOP 0x1
/**  Enables the loop in a non-transparent mode (both directions) */
#define VNX_LOOP_NT 0x1


/* ------------------------- Applicability Tags: Start ----------*/
/* Applicability Tags indicate the modem state in which the message can
   be applied. The upper 16 bits can be used for it, in the lower 16 bits the message ID
   will be mapped */

/**  Message Applicability Tag. Message is applicable in modem state: HW_CONFIG */
#define PROP_HW_CONFIG                                      0x0000000100000000LL
  
/**  Message Applicability Tag. Message is applicable in modem state: IDLE */
#define PROP_IDLE                                           0x0000000200000000LL

/**  Message Applicability Tag. Message is applicable in modem state: SILENT */
#define PROP_SILENT                PROP_ACTIVATION    /* 0x0000000400000000LL reserved for it if not bound to PROP_ACIVATION */

/**  Message Applicability Tag. Message is applicable in modem state: FAIL  */
#define PROP_FAIL                                           0x0000000800000000LL
/**  Message Applicability Tag. Message is applicable in modem state: INIT_HS */
#define PROP_INIT_HS                                        0x0000001000000000LL
/**  Message Applicability Tag. Message is applicable in modem state: GHS_BONDING_CLR  (CPE only) */
#define PROP_GHS_BONDING_CLR                                0x0000002000000000LL
/**  Message Applicability Tag. Message is applicable in modem state: GHS_BONDING_COMPLETE (CO only) */
#define PROP_GHS_BONDING_COMPLETE                           0x0000004000000000LL
/**  Message is applicable in modem state: INIT_TRAIN
     (Corresponds to FULL_INIT in VRX3xx, VRX518)
*/
#define PROP_INIT_TRAIN                                     0x0000008000000000LL
/**  Message Applicability Tag. Message is applicable in modem state: SHOWTIME */
#define PROP_SHOWTIME                                       0x0000010000000000LL
/*  Message Applicability Tag. Message is applicable in modem state: DELT */
/* #define PROP_DELT                   PROP_ACTIVATION */   /* ACT */
/**  Message is applicable in modem state: DELT_COMPLETE */
#define PROP_DELT_COMPLETE                                  0x0000020000000000LL
/*  Message Applicability Tag. Message is applicable in modem state: SELT */
/* #define PROP_SELT                    PROP_ACTIVATION */  /* ACT */
/**  Message is applicable in modem state: SELT_COMPLETE */
#define PROP_SELT_COMPLETE                                  0x0000040000000000LL
/**  Message Applicability Tag. Message is applicable in modem state: TEST (= DMTscope) */
#define PROP_TEST                                           0x0000080000000000LL
/** Message Applicability Tag. Message is applicable in any activation state except Showtime */
#define PROP_ACTIVATION                                     0x0000100000000000LL
/** Message Applicability Tag. Message is applicable in all modem states except TEST, SELT, SELT_COMPLETE */
#define PROP_ALL_EXCEPT_TEST_SELT                           0x0000400000000000LL
/** Message Applicability Tag. Message is applicable in all modem states */
#define PROP_ALL                                            0x0001000000000000LL
/* -------------------------  Applicability Tags: End ------------*/

/** This define indicates the applicability of a certain message in G.FAST. */
#define PROP_FAST             0x80000000
/** This define indicates the applicability of a certain message in VDSL. */
#define PROP_VDSL             0x40000000

/** This define indicates the applicability of certain message in ADSL annex B firmware. */
#define PROP_ADSL_B           0x20000000
/** This define indicates the applicability of certain message in ADSL annex A firmware. */
#define PROP_ADSL_A           0x10000000
/** This define indicates the applicability of certain message in ADSL firmware. */
#define PROP_ADSL             (PROP_ADSL_A | PROP_ADSL_B)

/** Bitmask of all bits indicating applicability of messages to
    FW variants for DSL modes.
*/
#define PROP_DSL_MASK          (PROP_ADSL | PROP_VDSL | PROP_FAST)

/** This define indicates the applicability of certain message in CO firmware. */
#define PROP_XTU_O            0x02000000

/** This define indicates the applicability of certain message in CPE firmware. */
#define PROP_XTU_R            0x01000000

#define PROP_V3_X             0x00010000  /* temporary, remove after msg transition completion */
/* VRX600 Family device*/
#define PROP_V6_X             0x00010000

#define PROP_XTU_MASK         (PROP_XTU_O | PROP_XTU_R)

/** Bitmask of all bits indicating DSL flavour and site applicability of messages. */
#define DSL_VRX_PROPERTY_MASK (PROP_XTU_MASK | PROP_DSL_MASK)


/**  This fragment represents the start fragment of a fragmented message stream. 
    (like e.g. of a debug substream message or of an extracted frame etc. */
#define FIRST_FRAGMENT 1
/**  This fragment is from the middle of a fragmented message stream */
#define NEXT_FRAGMENT 0
/**  This fragment is the last one of a fragmented message stream. */
#define LAST_FRAGMENT 2
/**  This fragment is a complete message stream (e.g. debug substream message) */
#define FULL_STREAM 3


/* ----- Common Constants Definition section (End) ----- */
/** @} */ /* _CHAP_COMMON_CONST_ */


/* ----- Common Definition section (Start) ----- */
/** @addtogroup _CHAP_COMMON_DEFS_  Common Definitions
 *  @{
 */

/** Selector Type */
typedef T_HMH_ParaU16 T_HMH_ParaSel;


/** MAC Address */
typedef struct{
    /** MAC address, Bytes 0 and 1.
    - [15:8] Octet 0 (=Bits [7:0]of 48-bit MAC address)
    - [7:0]  Octet 1 of MAC address */
    T_HMH_ParaU16  MacAddr0_1;
   /** MAC address, Bytes 2 and 3.
    - [15:8] Octet 2 of MAC address
    - [7:0]  Octet 3 of MAC address */
    T_HMH_ParaU16  MacAddr2_3;
   /** MAC address, Bytes 4 and 5.
    - [15:8] Octet 4 of MAC address
    - [7:0]  Octet 5 of MAC address */
    T_HMH_ParaU16  MacAddr4_5;
}T_HMH_MacAddr;

/* ----- Common Definition section (End) ----- */
/** @} */ /* _CHAP_COMMON_DEFS_ */


/** @addtogroup _T_HMH_LPSEL_DEF_  Selector T_HMH_LpSel
 *  @{
 */

/** Latency Path Selector.
    List of values starting at @ref HMH_LP0
*/
typedef T_HMH_ParaSel T_HMH_LpSel;

/* Values for T_HMH_LpSel */
/** Selection for latency path 0. 
    (In G.FAST, this is the only choice.) */
#define    HMH_LP0 0
/** Selection for latency path 1 (not for G.FAST) */
#define    HMH_LP1 1
/** Disables the usage of a (previously used) latency path */
#define    HMH_LP_DISABLED 0x0F
/** Selector Size .
    See @ref MTK_NUM_LP
 */
#define    HMH_LP_SIZE  MTK_NUM_LP
/** @} */ /* _T_HMH_LPSEL_DEF_ */


/*===================== Command border =========================================*/

/** @addtogroup _T_HMH_BCSEL_DEF_  Selector T_HMH_BcSel
 *  @{
 */
/** Bearer Channel Selector.
    List of values starting at @ref HMH_BC0
*/
typedef T_HMH_ParaSel T_HMH_BcSel;
/* Values for T_HMH_BcSel */
/** Selection for Bearer Channel 0 */
#define    HMH_BC0  0
/** Selection for Bearer Channel 1 */
#define    HMH_BC1  1
/* #define    HMH_BC2  2    */
/* #define    HMH_BC3  3    */
/** Disables the usage of a (previously used) bearer channel */
#define    HMH_BC_DISABLED  0x0F
/** Selector Size.
    See @ref MTK_NUM_BC */
 #define    HMH_BC_SIZE MTK_NUM_BC
/** @} */ /* _T_HMH_BCSEL_DEF_ */


/*===================== Command border =========================================*/
/** Maximum number of available TPS-TC streams.
-ATM: MAX_STREAM=MTK_NUM_BC
-PTM, No Preemption: MAX_STREAM=MTK_NUM_BC
-PTM, Preemption: MAX_STREAM=MTK_NUM_BC+1 */
#define MAX_STREAM      3


/** @addtogroup _T_HMH_STREAMSEL_DEF_  Selector T_HMH_STREAMSEL
 *  @{
 */
/** Stream Selector.
    List of values starting at @ref VNX_STREAM0
*/
typedef T_HMH_ParaSel T_HMH_StreamSel;
/* Values for T_HMH_StreamSel */
/** Selection for TPS-TC Stream 0: BC0 non-preempted. 
    For G.FAST this is the only possible value. 
*/
#define    VNX_STREAM0 0
/** Selection for TPS-TC Stream 1: BC1 non-preempted */
#define   VNX_STREAM1  1
/** Selection for TPS-TC Stream 2: pre-empted (either BC0 or BC1) */
#define   VNX_STREAM2  2
/** Selector Size */
#define   VNX_STREAM_SEL_SIZE  3
/** @} */ /* _T_HMH_STREAMSEL_DEF_ */

/*===================== Command border =========================================*/

/** @addtogroup _RE_INIT_THRESH_SET_DEF_ Specific Definitions for 
               CMD_Re_Init_Thresh_Rx_Set and CMD_Re_Init_Thresh_Tx_Set
 *  @{
 */

/** Selector for command CMD_Re_Init_Thresh_Tx_Set.
    List of values starting at @ref HMH_CMD_RE_INIT_THRESH_SET_SEL_XDSL */
typedef T_HMH_ParaSel T_HMH_CmdReInitThreshSetSel;

/* Values for T_HMH_CmdReInitThreshSetSel */
/** Selection for VDSL2 */
#define    HMH_CMD_RE_INIT_THRESH_SET_SEL_XDSL   0
/** Selection for G.FAST */
#define    HMH_CMD_RE_INIT_THRESH_SET_SEL_FAST   1
/** Selector Size */
#define    HMH_CMD_RE_INIT_THRESH_SET_SEL_SIZE   2
 
 
 
/** Time thresholds for reinitialization triggers in showtime. */
typedef struct
{
    /** SESx and EOC Reinit Time Threshold (REINIT_TIME_THRESHOLD). 
    (Section 7.1.8.7/8 of G.997.2 and Section 7.3.1.1.13.1/2 of G.997.1)
    Number of consecutive seconds with SES or EOC timeout condition which lead to 
    showtime exit.
    - Min. Value: 5D
    - Max. Value: 31D
    - Default Value: 10D    
    
    @note
    -# At the CO side effective in G.Fast (always) and in VDSL (if RIPOLICY=1 
       which is not supported yet.)
       No effect (=not needed) otherwise (VDSL with RIPOLICY=0, ADSL).
    -# At the CPE side effective in ADSL (always) and in VDSL (then only when 
       RIPOLICY=0 is actually used, otherwise(RIPOLICY=1 and in G.FAST 
       generally) the value received from CO has to be applied).
    */
    T_HMH_ParaU16 ReinitTimeThresh;
    /** LOM Persistency. 
    Defines the lom defect (not failure!) persistency (LOM_PERSISTENCY) for 
    triggering a re-initialization (Section 7.1.8.3/4 of G.997.2). 
    - Resolution: 1 second  

    G.FAST (Rx and Tx direction):
    - Range: 2 to 20 seconds
    - Min. Value: 2D
    - Max. Value: 20D
    - Default Value: 2D

    VDLS+ADSL (Rx direction only, no effect for Tx):
    - Range: 20 to 255 seconds
    - Min. Value: 20D
    - Max. Value: 255D
    - Default Value: 60D    

    @note
    -# Configurable in G.Fast (always) and in VDSL (for Rx direction and only 
       with RIPOLICY=1, which is not supported yet.)
    -# In G.FAST LOM failure reporting and Showtime exit happen simultaneously. 
       (when a lom defect persisted for the LOM_PERSISTENCY time.) 
    -# In ADSL and VDSL both actions are in general split time-wise. A LOM failure 
       is generated after 20s of lom defect whereas the reinit happens when the 
       configured persistency time expires. The default default value of 60s 
       corresponds to the value required for RIPOLICY 1.
    */
    T_HMH_ParaU16 LomPersistency;
    /** LOS Persistency (G.FAST CO only). 
    Defines the los defect persistency (LOS_PERSISTENCY) for triggering a 
    re-initialization (Section 7.1.8.1/2 of G.997.2). 
   - Range: 0.1 to 2 seconds
   - Resolution: 0.1 second
   - Min. Value: 1D
   - Max. Value: 20D
   - Default Value: 2D
    */
    T_HMH_ParaU16 LosPersistency;
    /** LOR Persistency (G.FAST CO only). 
    Defines the lor defect persistency (LOR_PERSISTENCY) for triggering a 
    re-initialization (Section 7.1.8.5/6 of G.997.2). 
   - Range: 0.1 to 2 seconds
   - Resolution: 0.1 second
   - Min. Value: 1D
   - Max. Value: 20D
   - Default Value: 2D
    */
    T_HMH_ParaU16 LorPersistency;
    /** Low ETR Threshold (G.FAST CO only). 
    Threshold for the low ETR condition (LOW_ETR_THRESHOLD) for declaring a High_BER 
    event(Section 7.1.8.7/8 of G.997.2). 
   - Range: 0 to 30 seconds
   - Resolution: 1 second
   - Min. Value: 1D
   - Max. Value: 20D
   - Default Value: 20D
   - Special Value: 0; No High_BER event declared for ETR being below ETR_min. 
    */
    T_HMH_ParaU16 LowEtrThresh;
   /** ESx Reinit Period (CPE only, near-end trigger).
    Number of consecutive near-end errored seconds (ES) which lead to Showtime Exit.
    - Min. Value: 5D
    - Max. Value: 255D
    - Default Value: 90D
    */
    T_HMH_ParaU16 EsxTimeThresh;
  } T_HMH_ReInitThreshConfigSingle;

/** @} */ /* _RE_INIT_THRESH_SET_DEF_ */



/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _STRUCT_VNX_ATMCELL_ VNX_ATMcell
 *  @{
 */

/** Parameter0: ATM cell (53 bytes).  */
#define HMH_ATM_CELL_MASK 0xFF00u
/** Parameter0: bit offset of HMH_ATM_CELL_MASK.  */
#define HMH_ATM_CELL_POS 8
/** currently no comment available */
typedef struct
{
   /** Parameter0.  */
   T_HMH_ParaU16 Parameter0;
} T_HMH_VnxAtmCell;

/** @} */ /* _STRUCT_VNX_ATMCELL_ */

/*==============================================================================*/
/*===================== Command border =========================================*/
/*==============================================================================*/
/** @addtogroup _TC_MSG_DEF_ Definitions for TC Messages
 *  @{
 */

/* ----- Common Constants Definition section ----- */
/** AAL5: LLC Encapsultion Method */
#define SAR_LLC_ENCAP 2
/** AAL5: VC Multiplexing Method */
#define SAR_VC_MUX 1
/** AAL5: Forward to default path: Default VPI/VCI (segmentation) or default VC (reassembly)
   (Default are the first entries in the VCC segmentation table and reassembly filter table.)
*/
#define SAR_USE_DEFAULT 1
/** AAL5: Maximum number of VCC's for segmentation and reassembly (=VPI/VCI entries the VCC table) */
#define SAR_MAX_NUM_VCC 16
/** AAL5: Maximum number of QoS queues (=maximum possible entries in the QoS queue table) */
#define SAR_MAX_NUM_QOS_QUEUES 16
/* ----- Common Constants Definition section (End) ----- */


/* ----- Message Specific Constants Definition section ----- */
/**  This station operates in active mode. */
#define ACTIVE 0x1
/**  Selects data bus width 16 bit (default) */
#define BITS_16 0x1
/**  Selects data bus width 8 bit */
#define BITS_8 0x0
/**  Aggregation (='Bonding')*/
#define VNX_BOND 0x1
/**  No aggregation */
#define VNX_NOBOND 0x0
/**  Filter is active and packets are discarded */
#define DISCARD 0x1
/**  This fragment represents the end of a frame. */
#define END_OF_FRAME 2
/**  Packets are extracted */
#define EXTRACT 0x3
/**  Operation unsuccessful */
#define FAIL 0x0
/**  Frame matches Filter1 condition */
#define FILTER1 0
/**  Frame matches Filter2 condition */
#define FILTER2 1
/**  Filter on MAC destination address */
#define FILTER_MAC_DST_ADDR 0x1
/**  Filter on MAC source address */
#define FILTER_MAC_SRC_ADDR 0x2
/**  Filter on VLAN ID */
#define FILTER_VLAN_ID 0x3
/**  Filter on VLAN Priority */
#define FILTER_VLAN_PRIO 0x4
/**  This fragment represents a full ethernet frame. */
#define FULL_FRAME 3
/**  Disable packet error marking (default) */
#define IFX_DISABLE 0x0
/**  Enable packet error marking */
#define IFX_ENABLE 0x1
/**  Insertion Completed */
#define INSERT_DONE 2
/**  Insert Error */
#define INSERT_ERR 3
/**  Insertion in Progress */
#define INSERT_PROG 1
/**  Filter unit is off */
#define NO_FILTER 0x0
/**  Frame is an OAMPDU */
#define OAM_FILTER 2
/**  Odd parity  */
#define PARITY_ODD 0x0
/**  Even parity */
#define PARITY_EVEN 0x1
/**  This station operates in passive mode. */
#define PASSIVE 0x0
/**  "Ready" command */
#define READY 0x1
/**  This fragment represents the start of a frame. */
#define START_OF_FRAME 1
/**  Packets arriving at system or line side are extracted */
#define SYSTEM_LINE_SIDE 0x2
/**  100 Mbit/s */
#define SPEED_100MBIT 0x1
/**  10 Mbit/s */
#define SPEED_10MBIT 0x0
/* ----- Message Specific Constants Definition section (End) ----- */
/** @} */ /*  _TC_MSG_DEF_ */


#endif /* HMH_HOST_MESSAGES_DEFINES_P0_H */
