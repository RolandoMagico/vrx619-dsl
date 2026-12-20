/******************************************************************************

         Copyright (c) 2016 - 2018 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

******************************************************************************/
#ifndef IPD_HOST_MESSAGES_DEFINES_H
#define IPD_HOST_MESSAGES_DEFINES_H

#include "lib_dsl_orion_msg_hmh_host_messages_types_px.h"

/*==============================================================================*/
/*===================== Group border =========================================*/
/*==============================================================================*/

/** @addtogroup _STRUCT_FRAMING_ Framing Parameters
 *  @{
 */

/** G.FAST Framing Parameters during Initialization */
typedef struct
{
    /** RS Information Bytes "KFEC".
     The number of FEC information bytes in the data path (G.9701 clause 9.3).
    */
    T_HMH_ParaU16 Kfec;
    /** RS Check Bytes "RFEC".
     The number of FEC redundancy bytes in the data path (G.9701 clause 9.3).
    */
    T_HMH_ParaU16 Rfec;
    /** FEC Codewords per DTU "Q".
     The number of FEC codewords in a single DTU (G.9701 clause 8.1).
    */
    T_HMH_ParaU16 Q;
    /** FEC information bytes in the RMC path (KRMC).
     The number of FEC information bytes in the RMC path (G.9701 clause 9.6.3).

    @note
    Ignored ("Reserved") when used by @ref _MSG_CMD_DBG_FAST_FRAME_RX_CONFIGURE_ at the FTU-R.
     */
    T_HMH_ParaU16 Krmc;
    /** DTU bytes per RMC frame (BDR).
     The number of DTU bytes in an RMC data frame (G.9701 clause 9.5).
    */
    T_HMH_ParaU16 Bdr;
    /** DTU bytes per normal (non-RMC) frame for NOI (BDN).
     The number of DTU bytes in a normal (non-RMC) data frame in the NOI (G.9701 clause 9.5).
    */
    T_HMH_ParaU16 Bdn;
    /** DTU bytes per normal (non-RMC) frame for DOI (BDN).
     The number of DTU bytes in a normal (non-RMC) data frame in the DOI (G.9701 clause 9.5).
    */
    T_HMH_ParaU16 Bdd;
    /** Number of symbol periods for this direction in a TDD frame (M).
    (G.9701 clause 10.5).

    @note
    Ignored ("Reserved") when used by @ref _MSG_CMD_DBG_FAST_FRAME_RX_CONFIGURE_ at the FTU-R.
    */
    T_HMH_ParaU16 M;
    /** Number of symbol periods (all) in a TDD frame (MF).
    (G.9701 clause 10.5).

    @note 
    - Relation with the unidirectional parameter(s) M is: \n
      MF= M_us + M_ds +1.
    - Ignored ("Reserved") when used by @ref _MSG_CMD_DBG_FAST_FRAME_RX_CONFIGURE_ at the FTU-R.

    */
    T_HMH_ParaU16 Mf;
    /** CE Length Multiplier (m).
    CE Length Multiplier selected in G.Handshake (G.9701 clause 12.3.2).
    This parameter is common for both directions (Rx, Tx).

    @note
    Ignored ("Reserved") when used by @ref _MSG_CMD_DBG_FAST_FRAME_RX_CONFIGURE_ at the FTU-R.
    */
    T_HMH_ParaU16 m;
    /** RMC Symbol Offset (DRMC).
    RMC Symbol Offset in symbols (G.9701 clause 10.5.1).
    This parameter is common for both directions (Rx, Tx).

    @note
    Ignored ("Reserved") when used by @ref _MSG_CMD_DBG_FAST_FRAME_RX_CONFIGURE_ at the FTU-R.
    */
    T_HMH_ParaU16 Drmc;
    /** Minimum Number of Data Symbols for NOI (MNDSNOI).
     Minimum number of data symbols per logical frame during NOI (G.9701 table 10-1).
    */
    T_HMH_ParaU16 MndsNoi;
    /** Minimum Number of Data Symbols for NOI (MB).
    Minimal initial value of the logical frame down count (LFDC) supported 
    by the FTU the direction (Only updated for Tx in Showtime). 
    Valid values are zero and one. Values are communicated to 
    far-end during SOC phase with O-MSG1/R-MSG2. 
    (G.9701 clause 10.5.1).    
    */
    T_HMH_ParaU16 Mb;
    /** Number of data bits modulated over an RMC symbol (LDR).
     (G.9701 Table 10-1).
    */
    T_HMH_ParaU16 Ldr;
    /** Number of data bits modulated over a data symbol (LD) for NOI.
     (G.9701 Table 10-1).
    */
    T_HMH_ParaU16 Ldn;
    /** Number of data bits modulated over a data symbol (LD) for DOI.
     (G.9701 Table 10-1).
    */
    T_HMH_ParaU16 Ldd;
    /** Total number of RMC and data bits modulated over an RMC symbol (LR).
     (G.9701 Table 10-1).
    */
    T_HMH_ParaU16 Lr;
    /** Number of RMC bits modulated over an RMC symbol (LRMC).
     (G.9701 Table 10-1).
    */
    T_HMH_ParaU16 Lrmc;
    /** ACK Window Shift (ACK_WINDOW_SHIFT).
     Acknowledgement Window Shift in symbols (G.9701 clause 9.7).
    */
    T_HMH_ParaU16 AckWinShift;
    /** Number of DS initialization data symbols (Sds).
        This parameter is sent during G.HS with the CL message from CO to CPE. 
        (G.9701 clause 12.3.2.1.1; Table 12-10). 
        The parameter exists for downstream direction only, so valid only 
        when used for Tx status retrieval at CO or Rx at CPE! 
    */
    T_HMH_ParaU16 Sdir;
} T_IPD_FastFrameDataInit;
 
 
/** G.FAST Framing Parameters (Showtime)*/
typedef struct
{
    /** Transmission budget (TBUDGET).
    Parameter used to derive the index of the last symbol position that may be 
    used for a data symbol. This index is equal to (TBUDGET-1) if TBUDGET <= TTR, 
    otherwise it is equal to (TBUDGET+TA-1).
    */
    T_HMH_ParaU16 Tbudget;
    /** Number of symbol positions in the NOI (TTR).
    The number of symbol positions in the NOI of the logical frame, including 
    the sync symbol position if it resides within the NOI. 
    */
    T_HMH_ParaU16 Ttr;
    /** Number of quiet symbol positions for DOI (TA).
    The number of quiet symbol positions inserted at the beginning of the DOI, 
    including the sync symbol if it resides within the TA. 
    */
    T_HMH_ParaU16 Ta;
    /** Idle/Quiet selector for the DOI (TIQ).
    Only for downstream direction (Tx at FTU-O, Rx at CPE)! \n
    Indicates whether idle (TIQ=1) or quiet (TIQ=0) symbols shall be used 
    during the positions of the DOI allocated for data symbols if the 
    transceiver does not have enough data to fill these symbol positions.
    
    @note
    TIQ is not defined for the upstream direction since idle and quiet symbols 
    are identical.    
    */
    T_HMH_ParaU16 Tiq;
    /** Symbol Count (CNTSYMB).
    Count of DMT symbols. 
    */
    T_HMH_ParaU32 CntSymb;
    /** Symbol Count (CNTLF).
    Logical frame count. 
    */
    T_HMH_ParaU32 CntLf;
    /** Superframe  Count (CNTSF).   */
    T_HMH_ParaU32 CntSf;
    /**  Idle Data Flag (IDF).
     Indicates that the FTU is allowed to send only data symbols filled with 
     dummy DTUs in the NOI if the FTU does not have data to send over the NOI 
     symbol positions allowed by TBUDGET.
    
     - 0:  FTU-O may transmit idle or data symbols 
     - 1:  FTU-O shall transmit only data symbols 
    */
    T_HMH_ParaU16 Idf;
    /** RS Information Bytes "KFEC".
     The number of FEC information bytes in the data path (G.9701 clause 9.3).
    */
    T_HMH_ParaU16 Kfec;
    /** RS Check Bytes "RFEC".
     The number of FEC redundancy bytes in the data path (G.9701 clause 9.3).
    */
    T_HMH_ParaU16 Rfec;
    /** FEC Codewords per DTU "Q".
     The number of FEC codewords in a single DTU (G.9701 clause 8.1).
    */
    T_HMH_ParaU16 Q;
    /** FEC information bytes in the RMC path (KRMC).
     The number of FEC information bytes in the RMC path (G.9701 clause 9.6.3).
    */
    T_HMH_ParaU16 Krmc;
    /** DTU bytes per RMC frame (BDR).
     The number of DTU bytes in an RMC data frame (G.9701 clause 9.5).
    */
    T_HMH_ParaU16 Bdr;
    /** DTU bytes per normal (non-RMC) frame for NOI (BDN).
     The number of DTU bytes in a normal (non-RMC) data frame in the NOI (G.9701 clause 9.5).
    */
    T_HMH_ParaU16 Bdn;
    /** DTU bytes per normal (non-RMC) frame for DOI (BDN).
     The number of DTU bytes in a normal (non-RMC) data frame in the DOI (G.9701 clause 9.5).
    */
    T_HMH_ParaU16 Bdd;
    /** Expected Transmission Time (ETT).
     Expected transmission time expressed in symbols for the current logical frame, 
     specified as the symbol position index of the last data symbol expected to be 
     transmitted in the logical frame. The actual transmission time shall be equal 
     to or smaller than the value communicated. (Tables 9-5 and 9-8 of G.9701.)
     
     @note
     ETT indicates to the receiver that it needs to be active to decode ETT data 
     symbols and it may turn off or reduce processing to save power during reception 
     of the idle or quiet symbol(s) that follow the ETT data symbol positions.
    */
    T_HMH_ParaU16 Ett;
    /** Number of symbol periods for this direction in a TDD frame (M).
    (G.9701 clause 10.5).
    */
    T_HMH_ParaU16 M;
    /** Number of symbol periods (all) in a TDD frame (MF).
    (G.9701 clause 10.5).

    @note 
    Relation with the unidirectional parameter(s) M is: \n 
    MF= M_us + M_ds +1.
    */
    T_HMH_ParaU16 Mf;
    /** The number of TDD frames in a superframe (MFS).
    (G.9701 clause 10.5).
    This parameter is common for both directions (Rx, Tx).
    */
    T_HMH_ParaU16 Msf;
    /** CE Length Multiplier (m).
    CE Length Multiplier selected in G.Handshake (G.9701 clause 12.3.2).
    This parameter is common for both directions (Rx, Tx).
    */
    T_HMH_ParaU16 m;
    /** RMC Symbol Offset (DRMC).
    RMC Symbol Offset in symbols (G.9701 clause 10.5.1).
    This parameter is common for both directions (Rx, Tx).
    */
    T_HMH_ParaU16 Drmc;

    /** Minimum Number of Data Symbols for NOI (MNDSNOI).
     Minimum number of data symbols per logical frame during NOI (G.9701 table 10-1).
    */
    T_HMH_ParaU16 MndsNoi;
    /** Minimum Number of Data Symbols for NOI (MB).
    Minimal initial value of the logical frame down count (LFDC) supported 
    by the FTU the direction (Only updated for Tx in Showtime). 
    Valid values are zero and one. Values are communicated to 
    far-end during SOC phase with O-MSG1/R-MSG2. 
    (G.9701 clause 10.5.1).    
    */
    T_HMH_ParaU16 Mb;
    /** Number of data bits modulated over an RMC symbol (LDR).
     (G.9701 Table 10-1).
    */
    T_HMH_ParaU16 Ldr;
    /** Number of data bits modulated over a data symbol (LD) for NOI.
     (G.9701 Table 10-1).
    */
    T_HMH_ParaU16 Ldn;
    /** Number of data bits modulated over a data symbol (LD) for DOI.
     (G.9701 Table 10-1).
    */
    T_HMH_ParaU16 Ldd;
    /** Total number of RMC and data bits modulated over an RMC symbol (LR).
     (G.9701 Table 10-1).
    */
    T_HMH_ParaU16 Lr;
    /** Number of RMC bits modulated over an RMC symbol (LRMC).
     (G.9701 Table 10-1).
    */
    T_HMH_ParaU16 Lrmc;
    /** ACK Window Shift (ACK_WINDOW_SHIFT).
     Acknowledgement Window Shift in symbols (G.9701 clause 9.7).
    */
    T_HMH_ParaU16 AckWinShift;
    /** Max. EOC Packet Bits Per Second.
     Maximum number of EOC packet bits per second. It shall be accumulated here the maximum of 1s-windows.
     Within the 1s-window, it shall be measured how many EOC packet bits were inserted (Tx) or extracted (Rx)
     into/from the DTU payload.
 
    @note 
    - Not a G.9701 parameter but a parameter for identifying the actual consumed EOC rate from the DTU payload rate. 
    - Similar to the MINEFTR method (but here maximum is to be used).
    */
    T_HMH_ParaU32 MaxEocPacketBitsPerSec;
} T_IPD_FastFrameData;

 /** VDSL2 Framing Parameters */
typedef struct
{
   /** Bytes "Bp0" from BC0 per MDF.
   Number of payload bytes "Bp0" from bearer channel 0 per mux data frame for the
   selected latency path.
   */
   T_HMH_ParaU16 Bp0;
    /** Bytes "Bp1" from BC1 per MDF.
   Number of payload bytes "Bp1" from bearer channel 1 per mux data frame for the
   selected latency path.
   */
   T_HMH_ParaU16 Bp1;
   /** MDFs per OH Subframe "Tp"
   Number of mux data frames per OH sub-frame "Tp" for the selected latency path.
   */
   T_HMH_ParaU16 Tp;
    /** OH Bytes per OH Subframe "Gp".
   Number of overhead bytes in an overhead sub-frame "Gp" for the selected
   latency path.
   */
   T_HMH_ParaU16 Gp;
   /** OH Frames per OH Superframe "Fp".
   Number of overhead frames in an overhead superframe "Fp" for the selected
   latency path.
   */
   T_HMH_ParaU16 Fp;
   /** MDFs per RS-Codeword "Mp".
   Number of mux data frames per RS-codeword "Mp" for the selected
   latency path.*/
   T_HMH_ParaU16 Mp;
   /** Bits per Symbol "Lp".
   Bits per symbol "Lp" for the selected latency path. */
   T_HMH_ParaU32 Lp;  /* changed to 32-bit value due to standard change for 35b */
   /** RS Check Bytes "Rp".
   Number of RS parity check bytes per RS-codeword "Rp" for the selected
   latency path.
   */
   T_HMH_ParaU16 Rp;
   /** Interleaver Block Length "Ip".
   Interleaver block length "Ip" for the selected latency path.
   */
   T_HMH_ParaU16 Ip;
   /** Interleaving Depth "Dp".
   Interleaving depth "Dp" in bytes for the selected
   latency path.
   */
   T_HMH_ParaU16 Dp;
   /** OH Frame Period "PERp".
   Duration "PERp" of an overhead frame for the selected latency path.
   Rate rounded down to a multiple of 1ms.
   */
   T_HMH_ParaU16 PerP;
   /** Total Data Rate DS (TDRp = Lp*fs), LSW.
   Lower 16 bits of total data rate (32-bit value) for the selected latency path.
   Rate rounded down to a multiple of 1kBit/s.
   */
   T_HMH_ParaU16 DrpLsw;
   /** Total Data Rate DS (TDRp = Lp*fs) , MSW.
   Upper 16 bits of total data rate (32-bit value) for the selected latency path.
   Rate rounded down to a multiple of 1kBit/s.
   */
   T_HMH_ParaU16 DrpMsw;
   /** RS Codeword Size "N_fecp".
   RS-codeword size "N_fecp" in bytes for the selected latency path.
   */
   T_HMH_ParaU16 NFecp;
   /** Framing Parameter "q".
   Framing parameter q = N/I for the selected latency path (=length of RS
   codeword divided by the length of an interleaver block).
   */
   T_HMH_ParaU16 Q;
   /** OH Bytes per OH FrameLP0 "SEQp" DS.
   Number of overhead bytes "SEQp" per OH-frame for the selected
   latency path.
   */
   T_HMH_ParaU16 SeqP;
   /** OH sub-frames "Up" per OH frame.
   Number of OH sub-frames "Up" per OH frame for the selected
   latency path.
   */
   T_HMH_ParaU16 Up;
   /** Bytes per OH Frame.
   Number of bytes per OH-frame for the selected latency path.
   */
   T_HMH_ParaU16 Perb;
   /** Bytes in MSG OH "MSGc".
   Number of bytes "MSGc" in message-based portion of OH-structure for the selected
   latency path.
   */
   T_HMH_ParaU16 MsgC;
} T_IPD_Vdsl2FrameData;


/* Values for RTX_USED */
/**  RTX in use */
#define RTX_TRUE 1
/**  RTX not in use since forbidden */
#define RTX_FALSE_FORBIDDEN 2
/**  RTX not in use, due to not supported by the XTU-C */
#define RTX_FALSE_NO_CO_SUPPORT 3
/**  RTX not in use, due to not supported by the XTU-R */
#define RTX_FALSE_NO_CPE_SUPPORT 4
/**  RTX not in use, due to not supported by the XTU-C and XTU-R */
#define RTX_FALSE_NO_CO_CPE_SUPPORT 5

/** ADSL Framing Parameters */
typedef struct
{
   /** RS Check Bytes "Rp".
   Number of RS parity check bytes per RS-codeword "Rp"
   for the selected latency path.
   */
   T_HMH_ParaU16 Rp;
   /** Symbols per RS-Codeword "Sp".
   Number of DMT symbols per RS-codeword "Sp" for
   the selected latency path.
   G.992.1 only (ADSL2/2+ don't care).

   - Special Value: 8000H; means S=1/2
   */
   T_HMH_ParaU16 Sp;
   /** Interleaving Depth "Dp".
   Interleaving depth "Dp" in bytes for the selected
   latency path.
   */
   T_HMH_ParaU16 Dp;
   /** Bytes per MDF "Kp".
   Number of bytes "Kp" per mux data frame for
   the selected latency path.
   */
   T_HMH_ParaU16 Kp;
   /** MDFs per RS-Codeword "Mp".
   Number of mux data frames per RS-codeword "Mp" for
   the selected latency path. ADSL2/2+ only
   */
   T_HMH_ParaU16 Mp;
   /** Bits per Symbol "Lp".
   Bits per symbol "Lp" for the selected latency path.
   */
   T_HMH_ParaU16 Lp;
   /** TCM Bits.
   Number of TCM bits for the selected latency path.
   @note
   Not supported yet!
   */
   T_HMH_ParaU16 Tcm;
   /** Framing Mode.
   ADSL Framing mode (0-3) for the selected latency path.
   G.992.1 only (ADSL2/2+ don't care)
   */
   T_HMH_ParaU16 FraMode;
   /** "Tp".
   Ratio "Tp" of the number of Mux Data Frames to the number of sync octets
   for the selected latency path.
   - Range: 1 to 2 (ADSL1; 2 in case of S=0.5)
   - Range: 1 to 64 (ADSL2/2+ ) ; 1 <= Tp <= 64
   */
   T_HMH_ParaU16 Tp;
   /** "SEQp".
   Length of the sync octet sequence for the selected latency path.
   - Range: 68 (ADSL1)
   - Range: 8 to 160 (ADSL2/2+ ); (8 <= SEQp <= 160 at showtime entry)
   */
   T_HMH_ParaU16 SeqP;
   /** Bytes in MSG-OH "MSGc".
   Number of octets "MSGc" in the message based portion of the overhead
   structure.
   ADSL2/2+ only (G.992.1 don't care).
   */
   T_HMH_ParaU16 MsgC;
} T_IPD_AdslFrameData;





#endif /* IPD_HOST_MESSAGES_DEFINES_H */
