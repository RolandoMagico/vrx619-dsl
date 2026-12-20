#ifndef _DRV_DSL_PMI_USER_CONFIG_H
#define _DRV_DSL_PMI_USER_CONFIG_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   User specific configuration options.
*/

/*
   This file contains the collection of the available compile option for the
                  VRX618 Phy Management Interface (PMI) Driver

   The compile options and settings below can be set from outside (from the build
   process or the options can be changed here and the file can be included.

   It will be included by the standard "drv_pmi_config.h" if the compile option
   "DRV_DSL_PMI_HAVE_USER_CONFIG" is defined and set to "1"

   Note:
   Under LINUX the suggested way is to use the GNU auto tools, so the
   corresponding configure script will set all required options within the
   build process.

*/

/*
   ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! !
   The following compile options must be further set from outside:
   # OS Selection:
      LINUX:
         -DLINUX, [-D__KERNEL__]
      VxWorks:
         -DVXWORKS
      eCos:
         -DECOS
      Windows (Simulation):
         -DWIN32
      IFXOS Generic OS:
         -DGENERIC_OS

   Note:
      For LINUX and VxWorks a own driver interface is available
      (see drv_dsl_pmi_linux.c, drv_dsl_pmi_vxworks.c)

      All other OS use the IFXOS Device IO interface for communication between
      driver and user application (see drv_dsl_pmi_dev_io.c).
         -DIFXOS_USE_DEV_IO=1

   Note:
      The "GENERIC_OS" provides an frame work for customer which implement thier
      own OS abstraction layer.
      In our environment we use the "GENERIC_OS" for LINT processing without any
      OS dependencies.

   ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! !
*/

#ifdef __cplusplus
   extern "C" {
#endif

/* ==========================================================================
   Basic Driver Setup
   ==================
   The IVE Driver is compiled per default for max 64 physical devices.

   The required user configuration can be set while the driver startup and basic
   initialisation.

   If no specific configuration is set, the compiled default settings are used.
   The following settings will change the VINAX driver default settings.
   ========================================================================== */

/** Defines the default for the number of used physical DSL PMI Devices. */
/* #define DSL_PMI_USED_DEVICES_DEFAULT  2 */

/** Number of max parallel open instances of one line.
   Note:
      The driver allows to open one line device from different applications.
      This is the number of max parallel open instances of the same line. */
/* #define DSL_PMI_MAX_OPEN  10 */

/** Defines the buffer size to keep received autonomous modem messages.
    Therefore the driver will setup a FIFO with
    \ref DSL_PMI_DRV_NFC_BUFFER * (max message size).
    Further the FIFO accepts a variable element size, means only the required
    space is used for smaller events.

   Note:
      The driver distributes a upcoming autonomous messages (NFC) to all open
      instances (user) of those lines which have also enabled the NFC feature.
      Per default, the NFC feature is disabled. If there is no waiting user
      the driver discards an autonomous message.
   Note:
      For big host message support the buffer size should be at least the
      max transmit window size + 2.
*/
/* #define DSL_PMI_DRV_NFC_BUFFER  4 */



/* ==========================================================================
   Basic Driver Setup - IVE MEI Register Access (MEI)

   Per default the access to the IVE MEI Register is done via simple memory
   read/write operations.
   If additional address translation is necessary there is a possibility to
   replace the default access sequence by a customer specific sequence.
   (see drv_ive_mei_access_fct.c")
   ========================================================================== */

/** For the MEI register access use a function (Debugging, user access). */
/* #define DSL_PMI_EXT_MEI_ACCESS  1 */

/** For the MEI register access use a function which makes the access per pointer. */
/* #define DSL_PMI_EXT_MEI_ACCESS_INDIRECT  1 */

/** For the MEI register access use the default macro with access per pointer. */
/* #define DSL_PMI_MEI_ACCESS_USE_INDIRECT  1 */


/* ==========================================================================
   Misc Driver Setup
   =================
   Debug and Error Printouts
   For the debug and error printous the driver use separate functions. This
   allows to disable the debug printouts and to keep the error printouts.

   Note:
      Enabling Debug Printouts also enables ERROR Printouts!
   ========================================================================== */

/** IVE Driver compile with ERROR Printouts */
#define ERROR_PRINT

/** IVE Driver compile with DEBUG Printouts */
#define DEBUG_PRINT


/* ==========================================================================
   Basic Feature Setup
   ===================
   To adapt the driver there are several features and options within the driver
   which are configurable and can be disabled / enabled while compile time

   ========================================================================== */

/** IVE Driver does not support interrupt requests.
   Note:
      To be able to support interrupt the OS system must be able to recognize
      and handle a interrupt. */
/* #define DSL_PMI_SUPPORT_IRQ  0 */


/** IVE Driver Peroidic Task - for active polling mode the driver creates
   while initialisation an internal periodic task.
   Note:
      Must be enabled if internal polling is used. */
#define DSL_PMI_SUPPORT_PERIODIC_TASK  1


/** IVE Driver Statistics - collects the driver statistics
   - message send / receive / autonomous messages
   - HW reset, FW download
   - etc */
#define DSL_PMI_SUPPORT_STATISTICS  1

/** PMI Driver Error Strings - add error strings to the driver */
#define DSL_PMI_SUPPORT_ERROR_STR  1

/** PMI Driver Message Time - measure the time for message send and recv */
#define DSL_PMI_SUPPORT_MSG_TIME  1

/** PMI Driver Message Protocol - message send and recv status and time trace */
#define DSL_PMI_SUPPORT_MSG_PROT_TRACE  1

/** PMI Driver User Instance - trace user instance information
   (Debugging, OS dependand) */
#define DSL_PMI_SUPPORT_INST_TRACE  1
/** PMI Driver User Instance - trace user instance extended information
   (Debugging, OS dependand) */
#define DSL_PMI_SUPPORT_INST_TRACE_EXT  0


/* ==========================================================================
   Runtime Settings
   ================
   To adapt the driver runtime and OS specific behaviour to the used system.
   ========================================================================== */

/* ==========================================================================
   Runtime Settings - Periodic Polling Thread (activ polling)
   ========================================================================== */
/** Priority of the Periodic Polling Thread
   Note:
      Depends on the used OS

   !!! Attention !!!
   In combination with the upper layer SW (DSL API) which use the IVE MEI Driver
   it is important that the IVE MEI Driver Periodic task will have the highest priority.
   Note:
      Set this value to "0" to get the default highest priority from the IFXOS (IFXOS_THREAD_PRIO_HIGHEST). */
/* #define DSL_PMI_POLL_THREAD_PRIORITY  0 */


/** Stack size of the Periodic Polling Thread

   Note:
      Set this value to "0" to get the default stack size from the IFXOS (IFXOS_DEFAULT_STACK_SIZE). */
/* #define DSL_PMI_POLL_THREAD_STACK_SIZE  0 */


/** Internal cycle time used by the driver Periodic Polling Thread */
/* #define DSL_PMI_POLL_THREAD_CYCLE_TIME_MS  10 */


/* ==========================================================================
   Driver Built-in Test and Debug Settings
   ========================================================================== */

/** Add the internal built-in test for IVE Device HW testing */
/* #define DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS */

#ifdef __cplusplus
}
#endif

#endif      /* #ifndef _DRV_DSL_PMI_USER_CONFIG_H */

