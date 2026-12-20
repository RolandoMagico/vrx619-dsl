#ifndef _DRV_DSL_PMI_CONFIG_H
#define _DRV_DSL_PMI_CONFIG_H
/****************************************************************************

         Copyright (c) 2020 - 2021, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation
         Copyright (c) 2011 - 2016 Lantiq Beteiligungs-GmbH & Co. KG

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/


/** \file
   DSL Phy Management Interface (PMI) - driver configuration.
*/


#ifdef __cplusplus
	extern "C" {
#endif

/* get user configuration file */
#if defined(DRV_DSL_PMI_HAVE_USER_CONFIG) && (DRV_DSL_PMI_HAVE_USER_CONFIG == 1)
#  include "drv_dsl_pmi_user_config.h"
#endif

/* ==========================================================================
   Driver Version and Basics
   ========================================================================== */
#ifndef _MKSTR_1
#	define _MKSTR_1(x)  #x
#	define _MKSTR(x)  _MKSTR_1(x)
#endif

/** driver version, revision number */
#define DSL_PMI_DRV_VER_REVISION	1
/** driver version, feature step */
#define DSL_PMI_DRV_VER_FEATURE		4
/** driver version, minor steps (internal, fixes) */
#define DSL_PMI_DRV_VER_MINOR		5
/** driver version, build steps (internal, debug steps) */
#define DSL_PMI_DRV_VER_BUILD_STEP	0

/** DSL PMI Driver Version */
#define DSL_PMI_DRV_VERSION \
		(  (DSL_PMI_DRV_VER_REVISION << 24) \
		 | (DSL_PMI_DRV_VER_FEATURE  << 16) \
		 | (DSL_PMI_DRV_VER_MINOR  << 8) \
		 | (DSL_PMI_DRV_VER_BUILD_STEP) )

/** driver version as string */
#if (DSL_PMI_DRV_VER_BUILD_STEP == 0)
#define DSL_PMI_DRV_VER_STR \
	_MKSTR(DSL_PMI_DRV_VER_REVISION) "." \
	_MKSTR(DSL_PMI_DRV_VER_FEATURE) "." \
	_MKSTR(DSL_PMI_DRV_VER_MINOR) "\0"
#else
#define DSL_PMI_DRV_VER_STR \
	_MKSTR(DSL_PMI_DRV_VER_REVISION) "." \
	_MKSTR(DSL_PMI_DRV_VER_FEATURE) "." \
	_MKSTR(DSL_PMI_DRV_VER_MINOR) "." \
	_MKSTR(DSL_PMI_DRV_VER_BUILD_STEP) ".\0"
#endif

/** driver version, base name */
#define DSL_PMI_DRV_BASE_NAME	"DSL PMI Driver"

/** driver version, what string */
#define DSL_PMI_DRV_WHAT_STR	"@(#)" DSL_PMI_DRV_BASE_NAME ", Version " DSL_PMI_DRV_VER_STR


/* ==========================================================================
   DSL PMI - Access Mode
*/

/* Device access via PCIe interface - set default value if no mode is set from outside (see below) */
#ifndef DSL_PMI_HAVE_PCIE_MODE
#	define DSL_PMI_HAVE_PCIE_MODE  0
#endif

/* Device access via SPI interface */
#ifndef DSL_PMI_HAVE_SPI_MODE
#	define DSL_PMI_HAVE_SPI_MODE  0
#endif

/* Device access via FLASH interface */
#ifndef DSL_PMI_HAVE_FLASH_MODE
#	define DSL_PMI_HAVE_FLASH_MODE  0
#endif

#if ((DSL_PMI_HAVE_PCIE_MODE + DSL_PMI_HAVE_SPI_MODE + DSL_PMI_HAVE_FLASH_MODE) != 1)
#	if ((DSL_PMI_HAVE_PCIE_MODE + DSL_PMI_HAVE_SPI_MODE + DSL_PMI_HAVE_FLASH_MODE) == 0)
		/* No mode selected - Set PCIe as default mode */
#		undef DSL_PMI_HAVE_PCIE_MODE
#		define DSL_PMI_HAVE_PCIE_MODE  1
#	else
#		error "DSL PMI Access Mode - define one access type (PCI | SPI | FLASH)"
#	endif
#endif

#if ((DSL_PMI_HAVE_FLASH_MODE == 1) || (DSL_PMI_HAVE_SPI_MODE == 1))
	/* SPI or FLASH boot mode: Access to the device via SPI
	   Define the access mechanism:
	   - SPI FTDI: access via the FTDI mini module USB -- FTDI -- SPI (WIN32)
	   - SPI Direct: direct SPI access via a VNX201 SPI Peripheral Driver (Linux)
	*/
#	ifndef DSL_PMI_SUPPORT_SPI_ACCESS_DIRECT
#		define DSL_PMI_SUPPORT_SPI_ACCESS_DIRECT 0
#	endif

#	ifndef DSL_PMI_SUPPORT_SPI_ACCESS_FTDI
#		define DSL_PMI_SUPPORT_SPI_ACCESS_FTDI 0
#	endif

#	if ((DSL_PMI_SUPPORT_SPI_ACCESS_DIRECT + DSL_PMI_SUPPORT_SPI_ACCESS_FTDI) != 1)
#		error "DSL PMI SPI Access Mode selected - define one access type (FTDI | SPI Direct)"
#	endif


/* FTDI Access Version
   0: bit aligned FTDI access
   1: byte aligned FTDI access */
#define DSL_PMI_FTDI_ACCESS_BIT_ACC	0
#define DSL_PMI_FTDI_ACCESS_BYTE_ACC	1

#if (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1)
#	ifndef DSL_PMI_FTDI_ACCESS_MODE
		/* select access mode */
#		define DSL_PMI_FTDI_ACCESS_MODE		DSL_PMI_FTDI_ACCESS_BIT_ACC
#	else
#		if (!((DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BIT_ACC) || \
		      (DSL_PMI_FTDI_ACCESS_MODE == DSL_PMI_FTDI_ACCESS_BYTE_ACC)))
#			error "invalid FTDI Access mode setup"
#		endif
#	endif
#endif

#else
#	ifdef DSL_PMI_SUPPORT_SPI_ACCESS_DIRECT
#		undef DSL_PMI_SUPPORT_SPI_ACCESS_DIRECT
#	endif
#	define DSL_PMI_SUPPORT_SPI_ACCESS_DIRECT 0

#	ifdef DSL_PMI_SUPPORT_SPI_ACCESS_FTDI
#		undef DSL_PMI_SUPPORT_SPI_ACCESS_FTDI
#	endif
#	define DSL_PMI_SUPPORT_SPI_ACCESS_FTDI 0

#endif	/* #if ((DSL_PMI_HAVE_FLASH_MODE == 1) || (DSL_PMI_HAVE_SPI_MODE == 1)) */


/** for PCI access use a function - direct access
   Instead of the above mentioned access macros corresponding access functions
   are used for direct access the MEI register.
   Depending on the used OS the corresponding OS access routines are used or a
   direct access to the MEI register address location is done.
   This allows a more flexible adaptation or debugging.
*/
#ifndef DSL_PMI_EXT_PCI_ACCESS
#	define DSL_PMI_EXT_PCI_ACCESS  0
#endif

/** select simulation target */
#ifndef DSL_PMI_SIMULATION
#	define DSL_PMI_SIMULATION  0
#endif

/** select emulation target */
#ifndef DSL_PMI_EMULATION_ACCESS
#	define DSL_PMI_EMULATION_ACCESS  0
#endif


#define DSL_PMI_HW_ACCESS_ALL \
	( DSL_PMI_EXT_PCI_ACCESS \
	+ DSL_PMI_SIMULATION \
	+ DSL_PMI_EMULATION_ACCESS)

#if (DSL_PMI_HW_ACCESS_ALL > 1)
#	error "PMI access - multiple methods selected"
#endif

#if (DSL_PMI_HW_ACCESS_ALL == 0)
#	undef DSL_PMI_EXT_PCI_ACCESS
#	define DSL_PMI_EXT_PCI_ACCESS  1
#endif


/** Platform data version 0: initial and first version */
#define DSL_PMI_PLATFORM_DATA_V0		0
#define DSL_PMI_PLATFORM_DATA_SUPPORT_V0	0
#define DSL_PMI_PLATFORM_DATA_HAVE_V0 \
	(DSL_PMI_PLATFORM_DATA_SUPPORT_V0 << DSL_PMI_PLATFORM_DATA_V0)

/** Platform data version 1: add callback functions */
#define DSL_PMI_PLATFORM_DATA_V1		1
#define DSL_PMI_PLATFORM_DATA_SUPPORT_V1	0
#define DSL_PMI_PLATFORM_DATA_HAVE_V1 \
	(DSL_PMI_PLATFORM_DATA_SUPPORT_V1 << DSL_PMI_PLATFORM_DATA_V1)

/** Platform data version 2: add internal module communication */
#define DSL_PMI_PLATFORM_DATA_V2		2
#define DSL_PMI_PLATFORM_DATA_SUPPORT_V2	1
#define DSL_PMI_PLATFORM_DATA_HAVE_V2 \
	(DSL_PMI_PLATFORM_DATA_SUPPORT_V2 << DSL_PMI_PLATFORM_DATA_V2)

/** Platform data version 3: change address from unsigned int to ptr */
#define DSL_PMI_PLATFORM_DATA_V3		3
#define DSL_PMI_PLATFORM_DATA_SUPPORT_V3	1
#define DSL_PMI_PLATFORM_DATA_HAVE_V3 \
	(DSL_PMI_PLATFORM_DATA_SUPPORT_V3 << DSL_PMI_PLATFORM_DATA_V3)


/** collect all available platform data version */
#define DSL_PMI_PLATFORM_DATA_VERSION_ALL \
	( DSL_PMI_PLATFORM_DATA_HAVE_V0 \
	| DSL_PMI_PLATFORM_DATA_HAVE_V1 \
	| DSL_PMI_PLATFORM_DATA_HAVE_V2 \
	| DSL_PMI_PLATFORM_DATA_HAVE_V3)

/** collect current supported patform data versions */
#define DSL_PMI_PLATFORM_DATA_VERSION_SUPPORTED \
	( DSL_PMI_PLATFORM_DATA_HAVE_V2 \
	| DSL_PMI_PLATFORM_DATA_HAVE_V3)

/** collect version V2 and V3 */
#define DSL_PMI_PLATFORM_DATA_HAVE_V2_V3 \
	( DSL_PMI_PLATFORM_DATA_HAVE_V2 \
	| DSL_PMI_PLATFORM_DATA_HAVE_V3)

/** used platform data versions (currently V2 and V3) */
#define DSL_PMI_PLATFORM_DATA_VERSION_USED \
	(DSL_PMI_PLATFORM_DATA_VERSION_SUPPORTED & DSL_PMI_PLATFORM_DATA_HAVE_V2_V3)


#if (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1)
	/* Check: no platform data support in SPI or FLASH mode */
#	undef DSL_PMI_PLATFORM_DATA_VERSION_USED
#	define DSL_PMI_PLATFORM_DATA_VERSION_USED  0
#endif

/* ==========================================================================
   Base Driver Config
   ========================================================================== */

/** Support Linux Platform Device/Driver concept */
#ifndef DSL_PMI_SUPPORT_LINUX_PLATFORM_DRV
#	define DSL_PMI_SUPPORT_LINUX_PLATFORM_DRV  1
#endif
#if (DSL_PMI_HAVE_PCIE_MODE == 0)
	/* Check: SPI/Flash mode - no platform driver support */
#	undef  DSL_PMI_SUPPORT_LINUX_PLATFORM_DRV
#	define DSL_PMI_SUPPORT_LINUX_PLATFORM_DRV  0
#endif
#if (DSL_PMI_SUPPORT_LINUX_PLATFORM_DRV == 1)
	/* LINUX Platform Support requires platform data V2 or V3 */
#	if (DSL_PMI_PLATFORM_DATA_VERSION_USED == 0)
#		error "LINUX Platform Driver enabled - require platform data V2 or V3"
#	endif
#endif


/** Support Linux SysFS */
#ifndef DSL_PMI_SUPPORT_LINUX_SYS_FS
#	define DSL_PMI_SUPPORT_LINUX_SYS_FS	1
#endif

/** Max number of supported PCIe interfaces */
#ifndef DSL_PMI_MAX_SUPPORTED_PCI_IF
#	define DSL_PMI_MAX_SUPPORTED_PCI_IF	1
#endif

/** Max number of supported devices */
#ifndef DSL_PMI_MAX_SUPPORTED_DEVICES
#	define DSL_PMI_MAX_SUPPORTED_DEVICES	2
#endif

/** Default: maximum number of used DSL PMI devices handled by this driver */
#ifndef DSL_PMI_USED_DEVICES_DEFAULT
#	define DSL_PMI_USED_DEVICES_DEFAULT  1
#endif

/** Limit - max open of the same line device */
#ifndef DSL_PMI_MAX_OPEN
#	define DSL_PMI_MAX_OPEN  10
#endif

/** Maximum number of receive buffer for autonomous messages. */
#ifndef DSL_PMI_DRV_NFC_BUFFER
#	define DSL_PMI_MAX_EVT_BUF_PER_DEV  2
#else
#	if DSL_PMI_DRV_NFC_BUFFER < 2
#		define DSL_PMI_MAX_EVT_BUF_PER_DEV  2
#	else
#		define DSL_PMI_MAX_EVT_BUF_PER_DEV  DSL_PMI_DRV_NFC_BUFFER
#	endif
#endif

/* ==========================================================================
   MISC config
   ========================================================================== */

#ifdef ERROR_PRINT
#	define DSL_PMI_ERROR_PRINT	1
#else
#	define DSL_PMI_ERROR_PRINT	0
#endif

#ifdef DEBUG_PRINT
#	define DSL_PMI_DEBUG_PRINT	1
#	ifdef DSL_PMI_ERROR_PRINT
#		undef DSL_PMI_ERROR_PRINT
#	endif
#	define DSL_PMI_ERROR_PRINT	1
#else
#	define DSL_PMI_DEBUG_PRINT	0
#endif

/** trace / log file names and line number */
#if 0
#	define FILE_AND_LINE_PARAMS  ,int currLine, char *pCurrFile
#	define FILE_AND_LINE_ARGS    ,__LINE__ , __FILE__
#else
#	define FILE_AND_LINE_PARAMS
#	define FILE_AND_LINE_ARGS
#endif

#ifndef DSL_PMI_GLB_MTRACE
/** Message Tracer - global config
   - trace evt (byte 3), rd cmd (byte 2), wr cmd (byte 1)
   - debug level = 1 (low) (bit 0-2)
   - trace cmd (bit 4)
   - trace ack (bit 5)
   - trace payload (bit 7)

   - switched off (bit 31)
*/
#	define DSL_PMI_GLB_MTRACE  0x0281B1B1
#endif

/* ==========================================================================
   DSL PMI - Config HW Features
   ========================================================================== */

/** Enable IRQ handling */
#ifndef DSL_PMI_SUPPORT_IRQ
#	define DSL_PMI_SUPPORT_IRQ  1
#else
#	if (DSL_PMI_SUPPORT_IRQ != 1)
#		undef DSL_PMI_SUPPORT_IRQ
#		define DSL_PMI_SUPPORT_IRQ  0
#	endif
#endif
#if (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1)
	/* FTDI mode - no IRQ support */
#	undef  DSL_PMI_SUPPORT_IRQ
#	define DSL_PMI_SUPPORT_IRQ  0
#endif

/** Decrement counter value to protect "empty" IRQ requests form the OS */
#ifndef DSL_PMI_IRQ_PROTECT_COUNT
#	define DSL_PMI_IRQ_PROTECT_COUNT  1000
#endif

/** wait time after reset */
#ifndef DSL_PMI_RESET_WAIT_MS
#	define DSL_PMI_RESET_WAIT_MS 100
#endif

/* ==========================================================================
   DSL PMI - Config DRV Features
   ========================================================================== */

/** Add statistics */
#ifndef DSL_PMI_SUPPORT_STATISTICS
#	define DSL_PMI_SUPPORT_STATISTICS  1
#else
#	if (DSL_PMI_SUPPORT_STATISTICS != 1)
#		undef  DSL_PMI_SUPPORT_STATISTICS
#		define DSL_PMI_SUPPORT_STATISTICS  0
#	endif
#endif

/** Add message time */
#ifndef DSL_PMI_SUPPORT_MSG_TIME
#	define DSL_PMI_SUPPORT_MSG_TIME  1
#else
#	if (DSL_PMI_SUPPORT_MSG_TIME != 1)
#		undef  DSL_PMI_SUPPORT_MSG_TIME
#		define DSL_PMI_SUPPORT_MSG_TIME  0
#	endif
#endif

/** for debugging - message send and recv time trace */
#ifndef DSL_PMI_SUPPORT_MSG_PROT_TRACE
#	define DSL_PMI_SUPPORT_MSG_PROT_TRACE  0
#else
#	if (DSL_PMI_SUPPORT_MSG_PROT_TRACE != 1)
#		undef  DSL_PMI_SUPPORT_MSG_PROT_TRACE
#		define DSL_PMI_SUPPORT_MSG_PROT_TRACE  0
#	endif
#endif


/** for debugging - trace user instance information */
#ifndef DSL_PMI_SUPPORT_INST_TRACE
#	define DSL_PMI_SUPPORT_INST_TRACE  1
#else
#	if (DSL_PMI_SUPPORT_INST_TRACE != 1)
#		undef  DSL_PMI_SUPPORT_INST_TRACE
#		define DSL_PMI_SUPPORT_INST_TRACE  0
#	endif
#endif

/** for debugging - trace user instance extended information */
#if (DSL_PMI_SUPPORT_INST_TRACE == 1)
#	ifndef DSL_PMI_SUPPORT_INST_TRACE_EXT
#		define DSL_PMI_SUPPORT_INST_TRACE_EXT  1
#	else
#		if (DSL_PMI_SUPPORT_INST_TRACE_EXT != 1)
#			undef  DSL_PMI_SUPPORT_INST_TRACE_EXT
#			define DSL_PMI_SUPPORT_INST_TRACE_EXT  0
#		endif
#	endif
#else
#	ifdef DSL_PMI_SUPPORT_INST_TRACE_EXT
#		undef  DSL_PMI_SUPPORT_INST_TRACE_EXT
#	endif
#	define DSL_PMI_SUPPORT_INST_TRACE_EXT  0
#endif

/** Support Error Strings */
#ifndef DSL_PMI_SUPPORT_ERROR_STR
#	define DSL_PMI_SUPPORT_ERROR_STR  0
#else
#	if (DSL_PMI_SUPPORT_ERROR_STR != 1)
#		undef  DSL_PMI_SUPPORT_ERROR_STR
#		define DSL_PMI_SUPPORT_ERROR_STR  0
#	endif
#endif

/** Add internal periodic task handling */
#ifndef DSL_PMI_SUPPORT_PERIODIC_TASK
#	define DSL_PMI_SUPPORT_PERIODIC_TASK  1
#else
#	if (DSL_PMI_SUPPORT_PERIODIC_TASK != 1)
#		undef  DSL_PMI_SUPPORT_PERIODIC_TASK
#		define DSL_PMI_SUPPORT_PERIODIC_TASK  0
#	endif
#endif

/** define the priority for the internal polling thread */
#ifndef DSL_PMI_POLL_THREAD_PRIORITY
#	define DSL_PMI_POLL_THREAD_PRIORITY		PMIOS_DEFAULT_PRIO
#else
#	if (DSL_PMI_POLL_THREAD_PRIORITY == 0)
#		undef DSL_PMI_POLL_THREAD_PRIORITY
#		define DSL_PMI_POLL_THREAD_PRIORITY	PMIOS_DEFAULT_PRIO
#	endif
#endif

/** define the stack size for the internal polling thread
    If this value is not set from outside or is set to 0 then
    the IFXOS default size will be used */
#ifndef DSL_PMI_POLL_THREAD_STACK_SIZE
#	define DSL_PMI_POLL_THREAD_STACK_SIZE	PMIOS_DEFAULT_STACK_SIZE
#else
#	if (DSL_PMI_POLL_THREAD_STACK_SIZE == 0)
#		undef DSL_PMI_POLL_THREAD_STACK_SIZE
#		define DSL_PMI_POLL_THREAD_STACK_SIZE	PMIOS_DEFAULT_STACK_SIZE
#	endif
#endif

/** min cycle time [ms] within the internal driver poll thread */
#ifndef DSL_PMI_POLL_THREAD_CYCLE_TIME_MS
#	define DSL_PMI_POLL_THREAD_CYCLE_TIME_MS  15
#endif

/** min cycle time [ms] used for timeout handling */
#ifndef DSL_PMI_SLEEP_CYCLE_TIME_MS
#	define DSL_PMI_SLEEP_CYCLE_TIME_MS  20
#endif

/** max wait time for message response */
#ifndef DSL_PMI_MSG_TIMEOUT_MS
#	define DSL_PMI_MSG_TIMEOUT_MS 100
#endif

/** max wait time for init done from fw */
#ifndef DSL_PMI_FW_INIT_TIMEOUT_MS
#	define DSL_PMI_FW_INIT_TIMEOUT_MS 500
#endif

/** Number of FW binaries handled within the driver (curretly fix: 1) */
#ifndef DSL_PMI_MAX_FW_IMAGES
#	define DSL_PMI_MAX_FW_IMAGES  1
#endif

#ifndef DSL_PMI_FWDL_LOAD_IMAGE_TO_DRV_SPACE
#	define DSL_PMI_FWDL_LOAD_IMAGE_TO_DRV_SPACE  1
#endif

/** Default FW subdirectory and file name */
#ifndef FW_DEF_DIR_NAME
#	define FW_DEF_DIR_NAME	"09AA"
#endif
#ifndef FW_DEF_FILE_NAME
#	define FW_DEF_FILE_NAME "xcpe_fw.bin"
#endif

/** Add/inlclude special runtime tests */
#ifndef DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS
#	define DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS  0
#else
#	if (DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS != 1)
#		undef DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS
#		define DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS  0
#	endif
#endif

/* ==========================================================================
   DSL PMI - Config Features (detailed)
   ========================================================================== */

/** For testing - reset behavior like VRX618 */
#ifndef PMI_RESET_FORCE_VRX618
#	define PMI_RESET_FORCE_VRX618	0
#endif

/** Add FW Debug Stream support */
#ifndef DSL_PMI_SUPPORT_DBG_STREAMS
#	define DSL_PMI_SUPPORT_DBG_STREAMS  1
#else
#	if (DSL_PMI_SUPPORT_DBG_STREAMS != 1)
#		undef  DSL_PMI_SUPPORT_DBG_STREAMS
#		define DSL_PMI_SUPPORT_DBG_STREAMS  0
#	endif
#endif
#if (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1)
	/* FTDI Mode - no Debug Stream support */
#	undef  DSL_PMI_SUPPORT_DBG_STREAMS
#	define DSL_PMI_SUPPORT_DBG_STREAMS  0
#endif


/** Add Transparent Forwarding Support */
#ifndef DSL_PMI_SUPPORT_TFW
#	define DSL_PMI_SUPPORT_TFW  1
#else
#	if (DSL_PMI_SUPPORT_TFW != 1)
#		undef  DSL_PMI_SUPPORT_TFW
#		define DSL_PMI_SUPPORT_TFW  0
#	endif
#endif
#if (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1)
	/* FTDI Mode - no TFW support */
#	undef  DSL_PMI_SUPPORT_TFW
#	define DSL_PMI_SUPPORT_TFW  0
#endif


/** Add Event Insert Feature (for debugging) */
#ifndef DSL_PMI_SUPPORT_EVT_INSERT
#	define DSL_PMI_SUPPORT_EVT_INSERT  1
#else
#	if (DSL_PMI_SUPPORT_EVT_INSERT != 1)
#		undef  DSL_PMI_SUPPORT_EVT_INSERT
#		define DSL_PMI_SUPPORT_EVT_INSERT  0
#	endif
#endif

/** Add Firmware Debug Buffer Access */
#ifndef DSL_PMI_SUPPORT_FW_DBG_BUF
#	define DSL_PMI_SUPPORT_FW_DBG_BUF  0
#else
#	if (DSL_PMI_SUPPORT_FW_DBG_BUF != 1)
#		undef  DSL_PMI_SUPPORT_FW_DBG_BUF
#		define DSL_PMI_SUPPORT_FW_DBG_BUF  0
#	endif
#endif
#if (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1)
	/* SPI mode - no FW Debug buffer support */
#	undef  DSL_PMI_SUPPORT_FW_DBG_BUF
#	define DSL_PMI_SUPPORT_FW_DBG_BUF  0
#endif

/** Add Datapath Driver Access */
#ifndef DSL_PMI_SUPPORT_DP_ACCESS
#	define DSL_PMI_SUPPORT_DP_ACCESS  0
#else
#	if (DSL_PMI_SUPPORT_DP_ACCESS != 1)
#		undef  DSL_PMI_SUPPORT_DP_ACCESS
#		define DSL_PMI_SUPPORT_DP_ACCESS  0
#	endif
#endif
#if (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1) || \
    (DSL_PMI_PLATFORM_DATA_VERSION_USED == 0)
	/* Currently the Datapath driver is only available in PCIe mode
	   For the inter-driver communication platform version V2 or V3 support required */
#	undef  DSL_PMI_SUPPORT_DP_ACCESS
#	define DSL_PMI_SUPPORT_DP_ACCESS  0
#endif


/** Add Dynamic Rate Reporting Access */
#ifndef DSL_PMI_SUPPORT_DRR_ACCESS
#	define DSL_PMI_SUPPORT_DRR_ACCESS  0
#else
#	if (DSL_PMI_SUPPORT_DRR_ACCESS != 1)
#		undef  DSL_PMI_SUPPORT_DRR_ACCESS
#		define DSL_PMI_SUPPORT_DRR_ACCESS  0
#	endif
#endif
#if (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1) || \
    (DSL_PMI_PLATFORM_DATA_VERSION_USED == 0)
	/* SPI mode - no Datapath available, the DRR feature is part of the DP driver
	   For the inter-driver communication platform version V2 or V3 support required */
#	undef  DSL_PMI_SUPPORT_DRR_ACCESS
#	define DSL_PMI_SUPPORT_DRR_ACCESS  0
#endif


/** Add Flash Programming */
#ifndef DSL_PMI_SUPPORT_FLASH_PROGRAMMING
#	if (DSL_PMI_HAVE_SPI_MODE == 1) || (DSL_PMI_HAVE_FLASH_MODE == 1)
		/* currently only supported in SPI and FLASH mode */
#		define DSL_PMI_SUPPORT_FLASH_PROGRAMMING  1
#	else
#		define DSL_PMI_SUPPORT_FLASH_PROGRAMMING  0
#	endif
#else
#	if (DSL_PMI_SUPPORT_FLASH_PROGRAMMING != 1)
#		undef  DSL_PMI_SUPPORT_FLASH_PROGRAMMING
#		define DSL_PMI_SUPPORT_FLASH_PROGRAMMING  0
#	endif
#endif

/** Add Memory Protection */
#ifndef DSL_PMI_SUPPORT_MEMORY_PROTECTION
#	define DSL_PMI_SUPPORT_MEMORY_PROTECTION  0
#else
#	if (DSL_PMI_SUPPORT_MEMORY_PROTECTION != 1)
#		undef  DSL_PMI_SUPPORT_MEMORY_PROTECTION
#		define DSL_PMI_SUPPORT_MEMORY_PROTECTION  0
#	endif
#endif

#ifndef DSL_PMI_SUPPORT_THERMAL
#	define DSL_PMI_SUPPORT_THERMAL  0
#else
#	if (DSL_PMI_SUPPORT_THERMAL != 1)
#		undef  DSL_PMI_SUPPORT_THERMAL
#		define DSL_PMI_SUPPORT_THERMAL  0
#	endif
#endif

#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_DSL_PMI_CONFIG_H */
