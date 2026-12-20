#ifndef _DRV_DSL_PMI_OSMAP_H
#define _DRV_DSL_PMI_OSMAP_H
/****************************************************************************

         Copyright (c) 2020 - 2022, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/* ==========================================================================
   Description : IFX OS mapping of the used DSL PMI driver OS functions.
   ========================================================================== */

/** \file
   Mapping of the OS functions used by the DSL PMI driver.
*/

#ifdef __cplusplus
extern "C"
{
#endif

/* ==========================================================================
   includes - not mapped functions
   ========================================================================== */
/** Not Mapped Functions
   For this function there is no special mapped IFXOS function. They are only
   mapped to the corresponding standard function. */

#include "ifxos_common.h"

#if defined(IFXOS_HAVE_VERSION_CHECK)
#	if (!IFXOS_VERSION_CHECK_EG_THAN(1,1,2))
#		error "IFXOS_VERSION_CHECK: require at least IFX OS version 1.1.2"
#	endif
#else
#	error "IFXOS_VERSION_CHECK: require at least IFX OS version 1.1.2"
#endif

#if defined(LINUX) && defined(__KERNEL__)
#	include <linux/kernel.h>
#	include <linux/ctype.h>
#	include <linux/capability.h>
#else
#	include "ifxos_std_defs.h"
#	include <math.h>
#endif


/* ==========================================================================
   OS default defines
   ========================================================================== */
#include "ifx_types.h"

/**
   This is the addr pointer datatype (On 32bit systems it is 4 byte wide).
*/
typedef IFX_ulong_t IFX_addr_t;


#ifndef HAVE_IFX_UINTPTR_T
typedef IFX_ulong_t	IFX_uintptr_t;
#endif

/* ==========================================================================
   Function map - Standard Functions.
   ========================================================================== */

#define pmios_sprintf  (void)sprintf
#define pmios_strcpy   (void)strcpy
#define pmios_strncpy  (void)strncpy
#define pmios_strncmp  strncmp
#define pmios_strlen   strlen
#define pmios_memset   (void)memset
#define pmios_memcpy   (void)memcpy

#if ( defined(LINUX) && defined(__KERNEL__) )
#	define pmios_strtoul  simple_strtoul

#	define INTEL_SDL_CAPABLE_CHECK(ACC_PROP) \
		/*lint -e{717}*/ \
		do { if (!capable(ACC_PROP)) \
			{pr_err("Permission denied" PMI_CRLF); return -EPERM;} \
		} while (0)

#else
#	define pmios_strtoul  strtoul
#	define INTEL_SDL_CAPABLE_CHECK(ACC_PROP)
#endif

/* ==========================================================================
   includes - IFXOS mapped functions
   ========================================================================== */

#include "ifxos_common.h"
#include "ifxos_print.h"
#include "ifxos_copy_user_space.h"
#include "ifxos_memory_map.h"
#include "ifxos_memory_alloc.h"
#include "ifxos_time.h"
#include "ifxos_lock.h"

#if !defined(VENDOR_ORIGINAL_CODE) && !defined(__BIG_ENDIAN)
#define __BIG_ENDIAN	IFXOS_BIG_ENDIAN
#endif

#include "ifxos_event.h"
#include "ifxos_select.h"
#include "ifxos_thread.h"

#if (defined(IFXOS_USE_DEV_IO) && (IFXOS_USE_DEV_IO == 1))
#	include "ifxos_device_access.h"
#	include "ifxos_file_access.h"
#endif

#include "ifx_fifo.h"

/* ==========================================================================
   IFXOS mapped functions
   ========================================================================== */

/* common defines - ifxos_common.h" */
#define PMIOS_BYTE_ORDER	IFXOS_BYTE_ORDER
#define PMIOS_LITTLE_ENDIAN	IFXOS_LITTLE_ENDIAN
#define PMIOS_BIG_ENDIAN	IFXOS_BIG_ENDIAN

/* Function map - IFXOS Printout and debug. */
#define PMI_CRLF  IFXOS_CRLF
#define PMIOS_PRINT_INT_DBG	IFXOS_DBG_PRINT_INT
#define PMIOS_PRINT_USR_DBG	IFXOS_DBG_PRINT_USR
#define PMIOS_PRINT_INT_ERR	IFXOS_ERR_PRINT_INT
#define PMIOS_PRINT_USR_ERR	IFXOS_ERR_PRINT_USR

/* Function map - Driver User Space data exchange. */
#define pmios_cpy_to_user	IFXOS_CpyToUser
#define pmios_cpy_from_user	IFXOS_CpyFromUser


/* Function map - Virtual address mapping. */
#define pmios_phy2virtmap	IFXOS_Phy2VirtMap
#define pmios_phy2virtunmap	IFXOS_Phy2VirtUnmap


/* Function map - Memory Functions. */
#define pmios_memalloc	IFXOS_MemAlloc
#define pmios_memfree	IFXOS_MemFree


/* Function map - File Functions. */
#define pmios_fileload	IFXOS_FileLoad


/* Function map - Time and Wait Functions and Defines. */
#define pmios_sleep_ms		IFXOS_MSecSleep
#define pmios_elapsedtimeget_ms	IFXOS_ElapsedTimeMSecGet


/* Function map - Lock handling. */
#define pmios_lock_t  IFXOS_lock_t

#if ( defined(IFXOS_HAVE_NAMED_LOCK) && (IFXOS_HAVE_NAMED_LOCK == 1) )
#  define pmios_lockinit(lock_id, name, idx)	IFXOS_NamedLockInit(lock_id, name, idx)
#else
#  define pmios_lockinit(lock_id, name, idx)	IFXOS_LockInit(lock_id)
#endif

#define pmios_lockget		IFXOS_LockGet
#define pmios_lockrelease	IFXOS_LockRelease
#define pmios_lockdelete	IFXOS_LockDelete


/* Function map - Event handling. */
#define pmios_event_t		IFXOS_event_t
#define pmios_evt_init		IFXOS_EventInit
#define pmios_evt_delete	IFXOS_EventDelete
#define pmios_evt_wakeup	IFXOS_EventWakeUp
#define pmios_evt_wait_timeout	IFXOS_EventWait


/* Function map - Poll/Select handling. */
#define PMIOS_SEL_WAKEUP_TYPE_RD	IFXOS_DRV_SEL_NOT_USED_FOR_THIS_OS

#define pmios_drv_select_queue_t	IFXOS_drvSelectQueue_t
#define pmios_drv_select_osarg_t	IFXOS_drvSelectOSArg_t
#define pmios_drv_select_table_t	IFXOS_drvSelectTable_t
#define pmios_drv_select_queue_init	IFXOS_DrvSelectQueueInit
#define pmios_drv_select_queue_wakeup	IFXOS_DrvSelectQueueWakeUp
#define pmios_drv_select_queue_addtask	IFXOS_DrvSelectQueueAddTask


/* Function map - Thread/Task Handling */
#define PMIOS_THREAD_NAME_LEN		IFXOS_THREAD_NAME_LEN
#if defined(IFXOS_THREAD_PRIO_HIGH)
#	define PMIOS_DEFAULT_PRIO	IFXOS_THREAD_PRIO_HIGH
#else
#	if defined(LINUX) && !defined(__KERNEL__)
#		define PMIOS_DEFAULT_PRIO		0
#	else
#		error "cannot define periodic thread prio"
#	endif
#endif
#define PMIOS_DEFAULT_STACK_SIZE		IFXOS_DEFAULT_STACK_SIZE
#define PMIOS_THREAD_DELETE_WAIT_FOREVER	IFXOS_THREAD_DELETE_WAIT_FOREVER

#define pmios_thr_params_t	IFXOS_ThreadParams_t
#define pmios_thr_function_t	IFXOS_ThreadFunction_t
#define pmios_thr_ctrl_t	IFXOS_ThreadCtrl_t

#define pmios_thr_init		IFXOS_ThreadInit
#define pmios_thr_delete	IFXOS_ThreadDelete
#define pmios_thr_shutdown	IFXOS_ThreadShutdown
#define pmios_thr_prio_modify	IFXOS_ThreadPriorityModify


/* Function map - Variable FIFO Handling */

/* Missing function in the IFXOS header ifx_fifo.h */
extern IFX_uint32_t IFX_Var_Fifo_getRoom (IFX_VFIFO *pFifo);

#define pmios_vfifo	IFX_VFIFO
#define pmios_vfifo_init	IFX_Var_Fifo_Init
#define pmios_vfifo_clear	IFX_Var_Fifo_Clear
#define pmios_vfifo_get_count	IFX_Var_Fifo_getCount
#define pmios_vfifo_is_empty	IFX_Var_Fifo_isEmpty
#define pmios_vfifo_is_full	IFX_Var_Fifo_isFull
#define pmios_vfifo_space_get	IFX_Var_Fifo_getRoom
#define pmios_vfifo_read_element	IFX_Var_Fifo_readElement
#define pmios_vfifo_peek_element	IFX_Var_Fifo_peekElement
#define pmios_vfifo_write_element	IFX_Var_Fifo_writeElement

#if ( defined(LINUX) && defined(__KERNEL__) )
#	include <linux/crc32.h>
#	define pmios_crc32_calc	crc32_le
#else
#	include "ifx_crc.h"
#	define pmios_crc32_calc	IFX_CalcChecksumCRC32
#endif

/* Converts memory addresses
   from 64/32bit host address space
   to 32bit PCI addressing mode
*/
union pmi_addr_u
{
	IFX_void_t* p_addr;
	IFX_ulong_t l_addr;
	struct
	{
#if defined(IFX_64) && (IFX_64 == 1)
#	if PMIOS_BYTE_ORDER == PMIOS_LITTLE_ENDIAN
		IFX_uint32_t low32;
		IFX_uint32_t high32;
#	else
		IFX_uint32_t high32;
		IFX_uint32_t low32;
#	endif
#else
		IFX_uint32_t low32;
#endif /* defined(IFX_64) && (IFX_64 == 1) */
	};
};

static inline int pmios_smp_processor_id(void)
{
#	if defined(LINUX) && defined(__KERNEL__)
	return smp_processor_id();
#	else
	return -1;
#	endif
}

#ifdef __cplusplus
/* extern "C" */
}
#endif

#endif   /* #define _DRV_DSL_PMI_OSMAP_H */

