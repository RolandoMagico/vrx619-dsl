#ifndef _DRV_DSL_VRX618_DP_OSMAP_H
#define _DRV_DSL_VRX618_DP_OSMAP_H
/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/* ==========================================================================
   Description : OS mapping of the used DSL G.Fast Datapath driver OS functions.
   ========================================================================== */

/** \file
   Mapping of the OS functions used by the DSL G.Fast Datapath driver.
*/

#ifdef __cplusplus
extern "C"
{
#endif

/* ==========================================================================
   includes - not mapped functions
   ========================================================================== */

#if defined(LINUX) && defined(__KERNEL__)
#	include <linux/kernel.h>
#	include <linux/ctype.h>
#	include <linux/vmalloc.h>
#	include <linux/delay.h>
#	include <asm/byteorder.h>
#	include <linux/capability.h>
#else
#	error "not defined for user space"
#endif

/* Determine the target type */
#if defined(__x86_64__) \
	|| defined(__LP64__) || defined(_LP64) \
	|| defined (__amd64) \
	|| defined (powerpc64) || defined (__powerpc64__) || defined (__ppc64__) \
	|| defined (__64BIT__) \
	|| defined (__ia64__) || defined (__ia64)
	/* X86_64 */
#	ifndef DP_64
#		define DP_64 1
#	endif /* DP_64 */
#else
/* not 64 bit system */
#endif /* 64 bit determination */


/* Determine the endianess

\attention
   Under Linux only the _LITTLE_ENDIAN or the __BIG_ENDIAN is set, so avoid
   to use this settings directly !!!
*/
#ifndef DPOS_LITTLE_ENDIAN
#	define DPOS_LITTLE_ENDIAN	1234
#endif
#ifndef DPOS_BIG_ENDIAN
#	define DPOS_BIG_ENDIAN		4321
#endif

#if !defined(VENDOR_ORIGINAL_CODE) && defined(__BYTE_ORDER__)
#if (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
#	undef __BYTE_ORDER
#	define __BYTE_ORDER		__LITTLE_ENDIAN
#	define DPOS_BYTE_ORDER		DPOS_LITTLE_ENDIAN
#elif (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#	undef __BYTE_ORDER
#	define __BYTE_ORDER		__BIG_ENDIAN
#	define DPOS_BYTE_ORDER		IFXOS_BIG_ENDIAN
#endif
#else // !defined(VENDOR_ORIGINAL_CODE) && defined(__BYTE_ORDER__)
#if defined ( __LITTLE_ENDIAN )
#	define __BYTE_ORDER		__LITTLE_ENDIAN
#	define DPOS_BYTE_ORDER		DPOS_LITTLE_ENDIAN
#elif defined ( __BIG_ENDIAN )
#	define __BYTE_ORDER		__BIG_ENDIAN
#	define DPOS_BYTE_ORDER		IFXOS_BIG_ENDIAN
#else
#	error "DP - missing endian definiton"
#endif
#endif //!defined(VENDOR_ORIGINAL_CODE) && defined(__BYTE_ORDER__)

/* ==========================================================================
   Function map - Standard Functions.
   ========================================================================== */
#define dpos_memset	memset
#define dpos_memcpy	memcpy
#define dpos_vmalloc	vmalloc
#define dpos_vfree	vfree

#define dpos_strlen	strlen
#define dpos_strncpy	strncpy

#define dpos_snprintf	snprintf
#define dpos_sprintf	sprintf
#define dpos_sscanf	sscanf

#define dpos_be32_to_cpu	be32_to_cpu

#define dpos_msleep	msleep

#if ( defined(LINUX) && defined(__KERNEL__) )
#	define INTEL_SDL_CAPABLE_CHECK(ACC_PROP) \
		/*lint -e{717}*/ \
		do { if (!capable(ACC_PROP)) \
			{pr_err("Permission denied\n"); return -EPERM;} \
		} while (0)
#else
#	define INTEL_SDL_CAPABLE_CHECK(ACC_PROP)
#endif

/* Converts memory addresses
   from 64/32bit host address space
   to 32bit PCI addressing mode
*/
union dp_addr_u
{
	void* p_addr;
	ulong l_addr;
	struct
	{
#if defined(DP_64) && (DP_64 == 1)
#	if DPOS_BYTE_ORDER == DPOS_LITTLE_ENDIAN
		u32 low32;
		u32 high32;
#	else
		u32 high32;
		u32 low32;
#	endif
#else
		u32 low32;
#endif /* defined(DP_64) && (DP_64 == 1) */
	};
};

#ifdef __cplusplus
/* extern "C" */
}
#endif

#endif   /* #define _DRV_DSL_VRX618_DP_OSMAP_H */

