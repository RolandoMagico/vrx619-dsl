#ifndef _DRV_DSL_VRX618_DP_CONFIG_H
#define _DRV_DSL_VRX618_DP_CONFIG_H
/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/


/** \file
   DSL G.Fast VRX618 Datapath Driver - driver configuration.
*/


#ifdef __cplusplus
	extern "C" {
#endif

/* get user configuration file */
#if defined(DRV_DSL_VRX618_DP_HAVE_USER_CONFIG) && (DRV_DSL_VRX618_DP_HAVE_USER_CONFIG == 1)
#  include "drv_dsl_vrx618_dp_user_config.h"
#endif

/* ==========================================================================
   Driver Version and Basics
   ========================================================================== */
#ifndef _MKSTR_1
#	define _MKSTR_1(x)  #x
#	define _MKSTR(x)  _MKSTR_1(x)
#endif

/** driver version, revision number */
#define DRV_DSL_DP_VER_REVISION	1
/** driver version, feature step */
#define DRV_DSL_DP_VER_FEATURE	1
/** driver version, minor steps (internal, fixes) */
#define DRV_DSL_DP_VER_MINOR		9
/** driver version, build steps (internal, debug steps) */
#define DRV_DSL_DP_VER_BUILD_STEP	0

/** VRX618 Datapath Driver Version */
#define DRV_DSL_DP_VERSION \
		(  (DRV_DSL_DP_VER_REVISION << 24) \
		 | (DRV_DSL_DP_VER_FEATURE  << 16) \
		 | (DRV_DSL_DP_VER_MINOR  << 8) \
		 | (DRV_DSL_DP_VER_BUILD_STEP) )


/** driver version as string */
#if (DRV_DSL_DP_VER_BUILD_STEP == 0)
#define DRV_DSL_DP_VER_STR \
	_MKSTR(DRV_DSL_DP_VER_REVISION) "." \
	_MKSTR(DRV_DSL_DP_VER_FEATURE) "." \
	_MKSTR(DRV_DSL_DP_VER_MINOR) "\0"
#else
#define DRV_DSL_DP_VER_STR \
	_MKSTR(DRV_DSL_DP_VER_REVISION) "." \
	_MKSTR(DRV_DSL_DP_VER_FEATURE) "." \
	_MKSTR(DRV_DSL_DP_VER_MINOR) "." \
	_MKSTR(DRV_DSL_DP_VER_BUILD_STEP) ".\0"
#endif

/** VRX618 Datapath Driver version base name */
#define DRV_DSL_DP_BASE_NAME  "VRX618 Driver DataPath"
/** driver version, what string */
#define DRV_DSL_DP_WHAT_STR	"@(#)" DRV_DSL_DP_BASE_NAME ", Version " DRV_DSL_DP_VER_STR

/** Max number of supported devices */
#define DRV_DSL_DP_MAX_DEVS	1

/** Max number of supported PCIe device interfaces */
#define DRV_DSL_DP_MAX_PCI_IF	1

/** Max number of supported endpoints */
#define DSL_DP_MAX_EP		1

/** Max number of supported lines per instance */
#define DSL_DP_MAX_LINES	2

/** DSL DP - ATM device name */
#define DRV_DSL_DP_ATM_DEV_NAME		"atm-device-0"

/* ==========================================================================
   Base Driver Config
   ========================================================================== */

/** Support Linux Platform Device/Driver concept */
#ifndef DRV_DSL_DP_SUPPORT_LINUX_PLATFORM_DRV
#	define DRV_DSL_DP_SUPPORT_LINUX_PLATFORM_DRV	1
#endif

/** Support Linux SysFS */
#ifndef DRV_DSL_DP_SUPPORT_LINUX_SYS_FS
#	define DRV_DSL_DP_SUPPORT_LINUX_SYS_FS	1
#endif

/* ==========================================================================
   DSL DP - Config HW+FW Features
   ========================================================================== */

/** Support ACA FW version V1 */
#ifndef DRV_DSL_DP_SUPPORT_ACA_FW_VERS_V1
#	define DRV_DSL_DP_SUPPORT_ACA_FW_VERS_V1	1
#endif

/** Support ACA FW version V2 */
#ifndef DRV_DSL_DP_SUPPORT_ACA_FW_VERS_V2
#	define DRV_DSL_DP_SUPPORT_ACA_FW_VERS_V2	1
#endif

/* ==========================================================================
   DSL DP - Config DRV Features
   ========================================================================== */

/** support simulated access (for testing) */
#ifndef DRV_DSL_DP_SUPPORT_SIM_ACC
#	define DRV_DSL_DP_SUPPORT_SIM_ACC	0
#endif

/** select emulation target */
#ifndef DRV_DSL_DP_EMULATION
#	define DRV_DSL_DP_EMULATION		0
#endif

/** Add statistics */
#ifndef DRV_DSL_DP_SUPPORT_STATISTICS
#	define DRV_DSL_DP_SUPPORT_STATISTICS	1
#else
#	if (DRV_DSL_DP_SUPPORT_STATISTICS != 1)
#		undef  DRV_DSL_DP_SUPPORT_STATISTICS
#		define DRV_DSL_DP_SUPPORT_STATISTICS	0
#	endif
#endif

/** Number of FW binaries handled within the driver (curretly fix: 1) */
#ifndef DRV_DSL_DP_MAX_FW_IMAGES
#	define DRV_DSL_DP_MAX_FW_IMAGES	1
#endif

/** Add/inlclude special runtime tests */
#ifndef DRV_DSL_DP_SUPPORT_BUILTIN_TESTS
#	define DRV_DSL_DP_SUPPORT_BUILTIN_TESTS	0
#else
#	if (DRV_DSL_DP_SUPPORT_BUILTIN_TESTS != 1)
#		undef DRV_DSL_DP_SUPPORT_BUILTIN_TESTS
#		define DRV_DSL_DP_SUPPORT_BUILTIN_TESTS	0
#	endif
#endif


/** Platform data version 0: initial and first version */
#define DRV_DSL_DP_PLATFORM_DATA_V0		0
#define DRV_DSL_DP_PLATFORM_DATA_SUPPORT_V0	0
#define DRV_DSL_DP_PLATFORM_DATA_HAVE_V0 \
	(DRV_DSL_DP_PLATFORM_DATA_SUPPORT_V0 << DRV_DSL_DP_PLATFORM_DATA_V0)

/** Platform data version 1: add callback functions */
#define DRV_DSL_DP_PLATFORM_DATA_V1		1
#define DRV_DSL_DP_PLATFORM_DATA_SUPPORT_V1	0
#define DRV_DSL_DP_PLATFORM_DATA_HAVE_V1 \
	(DRV_DSL_DP_PLATFORM_DATA_SUPPORT_V1 << DRV_DSL_DP_PLATFORM_DATA_V1)

/** Platform data version 2: add internal module communication */
#define DRV_DSL_DP_PLATFORM_DATA_V2		2
#define DRV_DSL_DP_PLATFORM_DATA_SUPPORT_V2	1
#define DRV_DSL_DP_PLATFORM_DATA_HAVE_V2 \
	(DRV_DSL_DP_PLATFORM_DATA_SUPPORT_V2 << DRV_DSL_DP_PLATFORM_DATA_V2)

/** Platform data version 3: change address from unsigned int to ptr */
#define DRV_DSL_DP_PLATFORM_DATA_V3		3
#define DRV_DSL_DP_PLATFORM_DATA_SUPPORT_V3	1
#define DRV_DSL_DP_PLATFORM_DATA_HAVE_V3 \
	(DRV_DSL_DP_PLATFORM_DATA_SUPPORT_V3 << DRV_DSL_DP_PLATFORM_DATA_V3)


/** collect all available platform data version */
#define DRV_DSL_DP_PLATFORM_DATA_VERSION_ALL \
	( DRV_DSL_DP_PLATFORM_DATA_HAVE_V0 \
	| DRV_DSL_DP_PLATFORM_DATA_HAVE_V1 \
	| DRV_DSL_DP_PLATFORM_DATA_HAVE_V2 \
	| DRV_DSL_DP_PLATFORM_DATA_HAVE_V3)

/** collect current supported patform data versions */
#define DRV_DSL_DP_PLATFORM_DATA_VERSION_SUPPORTED \
	( DRV_DSL_DP_PLATFORM_DATA_HAVE_V2 \
	| DRV_DSL_DP_PLATFORM_DATA_HAVE_V3)

/** collect version V2 and V3 */
#define DRV_DSL_DP_PLATFORM_DATA_HAVE_V2_V3 \
	( DRV_DSL_DP_PLATFORM_DATA_HAVE_V2 \
	| DRV_DSL_DP_PLATFORM_DATA_HAVE_V3)

/** used platform data versions (currently V2 and V3) */
#define DRV_DSL_DP_PLATFORM_DATA_VERSION_USED \
	(DRV_DSL_DP_PLATFORM_DATA_VERSION_SUPPORTED & DRV_DSL_DP_PLATFORM_DATA_HAVE_V2_V3)

/* ==========================================================================
   DSL DP - ATM config
   ========================================================================== */

/** Support ATM Layer */
#ifndef DRV_DSL_DP_SUPPORT_ATM
#	define DRV_DSL_DP_SUPPORT_ATM	0
#else
#	if (DRV_DSL_DP_SUPPORT_ATM != 0) && (DRV_DSL_DP_SUPPORT_ATM != 1)
#		error "ATM is not correct configured"
#	endif
#endif

/* ==========================================================================
   MISC config
   ========================================================================== */


/* for testing - enable debug mode
   - compile static functions as global
*/
#ifndef DSL_DP_DEBUG
#	define DSL_DP_DEBUG	1
#endif

/* for testing - support function trace */
#ifndef DSL_DP_SUPPORT_FCT_TRACE
#	define DSL_DP_SUPPORT_FCT_TRACE	1
#endif

#ifndef DSL_DP_DEBUG_LOG
#	define DSL_DP_DEBUG_LOG	1
#endif

/* for testing - support FW verification after FW download */
#ifndef DSL_DP_SUPPORT_FW_DL_VERIFY
#	define DSL_DP_SUPPORT_FW_DL_VERIFY	1
#endif

/** trace / log file names and line number */
#if 0
#	define FILE_AND_LINE_PARAMS  ,int currLine, char *pCurrFile
#	define FILE_AND_LINE_ARGS    ,__LINE__ , __FILE__
#else
#	define FILE_AND_LINE_PARAMS
#	define FILE_AND_LINE_ARGS
#endif

#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_DSL_VRX618_DP_CONFIG_H */


