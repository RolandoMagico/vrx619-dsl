#ifndef _DRV_DSL_PMI_ERROR_H
#define _DRV_DSL_PMI_ERROR_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   DSL Pyh Management Interface (PMI) - error codes and handling.
*/

#ifdef __cplusplus
   extern "C" {
#endif

#include "ifx_types.h"


/* ==========================================================================
   macros - constant definitions
   ========================================================================== */

/** set the error code */
#define PMI_ERR(PMI_CODE)  (-(PMI_CODE))

#ifdef PMI_RETCODE_3
#	undef PMI_RETCODE_3
#endif

#ifdef SEPARATOR
#	undef SEPARATOR
#endif

#ifdef NO_SEPARATOR
#	undef NO_SEPARATOR
#endif

/*

- Success / ERROR

Common:
- no device
- create device
- mem alloc
- not supported

Config: Drv / device
- init missing
- wrong / invalid
- mismatch IF (user / driver)
- irq start / stop

ioctl command
- unknown / not supported
- cmd invalid
  - size
  - exeeded

Operation:
- open (no device)
- invalid state (drv, dev)
- no HW found
-

Check for usage
- RET_PMI_IOCTL_UNKNOWN


*/
#define PMI_ERR_BASE	1000

#define DSL_PMI_DRV_ERROR_TABLE \
	PMI_RETCODE_3(RET_PMI_SUCCESS, =  IFX_SUCCESS, "SUCCESS - no error", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_ERROR,   =  1, "ERROR - common error", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_COM_FIRST,     = 1000, "COMMON code first", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_NOT_SUPPORTED, = 1001, "ERROR COM - action not supported", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_MEM,           = 1002, "ERROR COM - mem alloc", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_NODEV,         = 1003, "ERROR COM - no such device", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_NOINIT,        = 1004, "ERROR COM - no such device", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CREATE,        = 1005, "ERROR COM - create failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_OS,            = 1006, "ERROR COM - OS call failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_NO_ARGS,       = 1007, "ERROR COM - missing args", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_INVAL_ARGS,    = 1008, "ERROR COM - invalid args", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_BUSY,          = 1009, "ERROR COM - resource busy", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_EXISTS,        = 1010, "ERROR COM - resource already exists", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_INTERNAL,      = 1011, "ERROR COM - Internal error", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_COM_LAST,      = 1012, "COMMON code last", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_IOCTL_FIRST,         = 1020, "IOCTL code first", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_IOCTL_UNKNOWN,       = 1021, "ERROR - IOCTL cmd unknown", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_IOCTL_NOTSUPPORTED,  = 1022, "ERROR - IOCTL cmd not supported", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_IOCTL_INVAL_TYPE,    = 1023, "ERROR - IOCTL invalid type", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_IOCTL_INVAL_SIZE,    = 1024, "ERROR - IOCTL invalid size", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_IOCTL_INVAL_DRV_CMD, = 1025, "ERROR - IOCTL (Driver) command exeeded", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_IOCTL_INVAL_DEV_CMD, = 1026, "ERROR - IOCTL (Device) command exeeded", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_IOCTL_INVAL_OP_CMD,  = 1027, "ERROR - IOCTL (Operation) command exeeded", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_IOCTL_INVAL_DP_CMD,  = 1028, "ERROR - IOCTL (Datapath) command exeeded", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_IOCTL_INVAL_DRR_CMD, = 1029, "ERROR - IOCTL (DRR (Datapath)) command exeeded", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_IOCTL_INVAL_TFW_CMD, = 1030, "ERROR - IOCTL (TFW) command exeeded", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_IOCTL_LAST,          = 1031, "IOCTL code last", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CFG_FIRST,        = 1040, "CONFIG code first", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CFG_NOINIT,       = 1041, "ERROR CFG - missing init", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CFG_INVALID,      = 1042, "ERROR CFG - config invalid", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CFG_STATE,        = 1043, "ERROR CFG - cfg state invalid", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CFG_IF_MISMATCH,  = 1044, "ERROR CFG - driver interface does not match", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CFG_ISR,          = 1045, "ERROR CFG - ISR add", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CFG_ISR_TERM,     = 1046, "ERROR CFG - ISR terminate", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CFG_PERIODIC_THR, = 1047, "ERROR CFG - polling thread", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CFG_PERIODIC_THR_TERM, = 1048, "ERROR CFG - polling thread terminate", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CFG_TIMEOUT,      = 1049, "ERROR CFG - CFG Timeout", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CFG_ICB_DOWN,     = 1050, "ERROR CFG - ICB Link is down", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CFG_SHUTDOWN,     = 1051, "ERROR CFG - shutdown pending", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CFG_LAST,         = 1052, "CONFIG code last", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_OP_FIRST,         = 1060, "OP code first", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_OP_OPEN,          = 1061, "ERROR OP - open device", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_OP_STATE_DRV,     = 1062, "ERROR OP - invalid driver state", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_OP_STATE_DEV,     = 1063, "ERROR OP - invalid device state", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_OP_NO_HW,         = 1064, "ERROR OP - no device HW detected", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_OP_HW_CFG,        = 1065, "ERROR OP - HW config invalid", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_OP_USER_ARGS,     = 1066, "ERROR OP - invalid user args", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_OP_FAILED,        = 1067, "ERROR OP - operation failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_OP_ACC_ERR,       = 1068, "ERROR OP - device access Error", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_OP_DBG_ERR,       = 1069, "ERROR OP - MEI Dbg Error", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_OP_DBG_TIMEOUT,   = 1070, "ERROR OP - MEI Dbg Timeout", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_OP_PCI_MISSING,   = 1071, "ERROR OP - missing PCI init", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_OP_LAST,          = 1072, "OP code last", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DL_FIRST,         = 1080, "Download OP code first", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DL_IMAGE_LOAD,    = 1081, "ERROR DL - image load failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DL_IMAGE_INVALID, = 1082, "ERROR DL - image invalid", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DL_INVALID_RESP,  = 1083, "ERROR DL - invalid response", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DL_UNEXPECT_CS,   = 1084, "ERROR DL - unexpected codeswap from FW", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DL_PR_NOT_SUPPORTED, = 1085, "ERROR DL - Page request not supported (FW)", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DL_PR_PENDING, = 1086, "ERROR DL - Page request pending (FW)", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DL_NO_RESPONSE,   = 1087, "ERROR DL - no response from FW", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DL_LAST,          = 1088, "Download OP code last", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_MSG_FIRST,           = 1090, "Msg Operation code first", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_MSG_USER_HDR_INFO,   = 1091, "ERROR Msg - invalid args, header info", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_MSG_BUSY,            = 1092, "ERROR Msg - device busy, mailbox blocked", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_MSG_NO_RESP,         = 1093, "ERROR Msg - no response, timeout", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_MSG_CORRUPT_RESP,    = 1094, "ERROR Msg - corrupted response, ack inconsistent", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_MSG_MSGID_MISSMATCH, = 1095, "ERROR Msg - invalid response, msgid missmatch", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_MSG_TAN_MISSMATCH,   = 1096, "ERROR Msg - invalid response, tan missmatch", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_MSG_TIMEOUT,         = 1097, "ERROR Msg - timeout, no response from device", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_MSG_SIZE_INVAL,      = 1098, "ERROR Msg - invalid message size", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_MSG_BUFF_SIZE_INVAL, = 1099, "ERROR Msg - invalid message buffer size", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_MSG_LAST,            = 1100, "Msg Operation code last", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_TFW_FIRST,        = 1120, "TFW code first", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_TFW_BUF_OVF,      = 1121, "ERROR TFW - internal buffer overflow", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_TFW_NODE_OVF,     = 1122, "ERROR TFW - buffer node overflow", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_TFW_DATA_NOSYNC,  = 1123, "ERROR TFW - data not in sync", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_TFW_FW_HDR,       = 1124, "ERROR TFW - FW header error", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_TFW_EOC_HDR,      = 1125, "ERROR TFW - EOC header error", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_TFW_DGR_HDR,      = 1126, "ERROR TFW - EOC DGR header error", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_TFW_DGR_LEN,      = 1127, "ERROR TFW - EOC DGR length error", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_TFW_LAST,         = 1128, "TFW code last", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DP_ACC_FIRST,          = 1200, "DP ACC Operation code first", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CB_ACC_NOT_REG,        = 1201, "CB ACC - callbacks not registered", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CB_PMI_OP_UNKNOWN,     = 1202, "CB ACC - PMI Op unknown", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CB_DP_OP_UNKNOWN,      = 1203, "CB ACC - DP Op unknown", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CB_ACC_OP_NOINIT,      = 1204, "CB ACC Op - missing init (CB)", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CB_PMI_ACC_OP_NOINIT,  = 1205, "PMI ACC Op - missing init (CB)", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DP_ACC_OP_NOINIT,      = 1206, "DP ACC Op - missing init (CB)", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CB_ACC_OP_PMI_ERR,     = 1207, "CB ACC - PMI operation error", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CB_ACC_OP_DP_ERR,      = 1208, "CB ACC - DP operation error", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DP_ACC_OP_CFG_GET,     = 1209, "DP ACC Op - config get failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DP_ACC_OP_CFG_SET,     = 1210, "DP ACC Op - config set failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DP_ACC_OP_STIME_GET,   = 1211, "DP ACC Op - showtime config get failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DP_ACC_OP_STIME_SET,   = 1212, "DP ACC Op - showtime config set failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DP_ACC_OP_HD_CNT_GET,  = 1213, "DP ACC Op - Host Descr counter get failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DP_ACC_OP_ACT_CNT_GET, = 1214, "DP ACC Op - Activation counter get failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DP_ACC_OP_TRAFFIC_CTRL,= 1215, "DP ACC Op - Traffic Control (shutdown) failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DP_ACC_OP_RECOVERY_REQ,= 1216, "DP ACC Op - Recovery Request", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DP_ACC_OP_FATAL,       = 1217, "DP ACC Op - Fatal Error", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DP_ACC_LAST,           = 1218, "DP ACC Operation code last", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DRR_ACC_FIRST,          = 1300, "DRR ACC Operation code first", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DRR_ACC_OP_CFG_GET,     = 1301, "DRR ACC Op - Get configuration failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DRR_ACC_OP_CFG_SET,     = 1302, "DRR ACC Op - Configuring failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DRR_ACC_OP_CTRL_GET,    = 1303, "DRR ACC Op - Get control failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DRR_ACC_OP_CTRL_SET,    = 1304, "DRR ACC Op - Set control failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DRR_ACC_OP_QFL_READ,    = 1305, "DRR ACC Op - Read Queue Fill Level failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DRR_ACC_OP_QFL_WRITE,   = 1306, "DRR ACC Op - Write Queue Fill Level failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_CB_DRR_OP_UNKNOWN,      = 1307, "CB ACC - DRR Op unknown", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DRR_ACC_LAST,           = 1308, "DRR ACC Operation code last", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_FW_FL_FIRST,            = 1320, "FW Flash Loader Operation code first", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_FW_FL_IMAGE_LOAD,       = 1321, "ERROR FW FL - image load failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_FW_FL_SECTOR_LOAD,      = 1322, "ERROR FW FL - sector load failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_FW_FL_SECTOR_TIMEOUT,   = 1323, "ERROR FW FL - free sector timeout occurred", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_FW_FL_SECTOR_RANGE,     = 1324, "ERROR FW FL - sectors range exceeded", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_FW_FL_WR_CNT_READ,      = 1325, "ERROR FW FL - write-counter read failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_FW_FL_RD_CNT_READ,      = 1326, "ERROR FW FL - read-counter read failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_FW_FL_WR_CNT_WRITE,     = 1327, "ERROR FW FL - write-counter write failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_FW_FL_RD_CNT_WRITE,     = 1328, "ERROR FW FL - read-counter write failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_FW_FL_DATA_INVALID,     = 1329, "ERROR FW FL - invalid data", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_FW_FL_SECTOR_INVALID,   = 1330, "ERROR FW FL - invalid sector", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_FW_FL_ADDR_INVALID,     = 1331, "ERROR FW FL - invalid addr", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_FW_FL_SECTOR_READ,      = 1332, "ERROR FW FL - sector read failed", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_FW_FL_LAST,             = 1333, "FW Flash Loader Operation code last", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_MISC_FIRST,        = 1994, "Build and misc code first", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DEV_UNKNOWN,       = 1995, "Found device unknown", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_DEV_NOT_SUPPORTED, = 1996, "Found device not supported", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_NOT_BUILT_IN,      = 1997, "Feature not compiled in", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_NOT_IMPLEMENTED,   = 1998, "Still not implemented", SEPARATOR)\
	PMI_RETCODE_3(RET_PMI_LAST,              = 1999, "Last Code - not used", NO_SEPARATOR)


#define PMI_RETCODE_3(ERR_CODE, ERROR_VAL, ERR_DESCR, sep) ERR_CODE ERROR_VAL sep
#define SEPARATOR  ,
#define NO_SEPARATOR

/* Enumeration over all return and error codes. */
enum  dsl_pmi_drv_return_codes_e
{
	DSL_PMI_DRV_ERROR_TABLE
};

#undef PMI_RETCODE_3
#undef SEPARATOR
#undef NO_SEPARATOR

extern IFX_int_t dsl_pmi_drv_errorstr_get(
	const IFX_int_t ret_code,
	const IFX_char_t **pp_long_descr);

#ifdef __cplusplus
}
#endif

#endif      /* #ifndef _DRV_DSL_PMI_ERROR_H */

