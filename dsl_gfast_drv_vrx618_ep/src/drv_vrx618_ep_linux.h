#ifndef _DRV_VRX618_EP_LINUX_H
#define _DRV_VRX618_EP_LINUX_H
/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   VRX618 PCIe Endpoint Driver - Platform data for the DataPath Driver
*/

#ifdef __cplusplus
extern "C"
{
#endif


#ifndef _MKSTR_1
#	define _MKSTR_1(x)  #x
#	define _MKSTR(x)  _MKSTR_1(x)
#endif

/** driver version, revision number */
#define VRX618_EP_DRV_VER_REVISION	1
/** driver version, feature step */
#define VRX618_EP_DRV_VER_FEATURE	2
/** driver version, minor steps (internal, fixes) */
#define VRX618_EP_DRV_VER_MINOR		1
/** driver version, build steps (internal, debug steps) */
#define VRX618_EP_DRV_VER_BUILD_STEP	0

/** VRX618 PCI EP Driver Version */
#define VRX618_EP_DRV_VERSION \
		(  (VRX618_EP_DRV_VER_REVISION << 24) \
		 | (VRX618_EP_DRV_VER_FEATURE  << 16) \
		 | (VRX618_EP_DRV_VER_MINOR  << 8) \
		 | (VRX618_EP_DRV_VER_BUILD_STEP) )


/** VRX618 PCI EP Driver version as string */
#if (VRX618_EP_DRV_VER_BUILD_STEP == 0)
#define VRX618_EP_DRV_VER_STR \
	_MKSTR(VRX618_EP_DRV_VER_REVISION) "." \
	_MKSTR(VRX618_EP_DRV_VER_FEATURE) "." \
	_MKSTR(VRX618_EP_DRV_VER_MINOR) "\0"
#else
#define VRX618_EP_DRV_VER_STR \
	_MKSTR(VRX618_EP_DRV_VER_REVISION) "." \
	_MKSTR(VRX618_EP_DRV_VER_FEATURE) "." \
	_MKSTR(VRX618_EP_DRV_VER_MINOR) "." \
	_MKSTR(VRX618_EP_DRV_VER_BUILD_STEP) ".\0"
#endif

/** VRX618 PCI EP Driver version, base name */
#define VRX618_EP_DRV_BASE_NAME  "VRX618 PCI EP Driver"

/** VRX618 PCI EP Driver version, what string */
#define VRX618_EP_DRV_WHAT_STR  "@(#)" VRX618_EP_DRV_BASE_NAME ", Version " VRX618_EP_DRV_VER_STR

/** VRX618 PCI EP Driver version, base name */
#define VRX618_EP_DRV_NAME  "vrx618_ep"


/* defines the vendor ID */
#define VRX618_PCI_VENDORID	0x8086
/* defines the device ID */
#define VRX618_PCI_DEVICEID	0x09AA


#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_VRX618_EP_LINUX_H */


