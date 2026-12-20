#ifndef _DRV_DSL_PMI_DEBUG_H
#define _DRV_DSL_PMI_DEBUG_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/


/** \file
   DSL PMI Driver / Debug defines.
*/
#ifdef __cplusplus
   extern "C" {
#endif

/* ============================================================================
   Global Includes
   ========================================================================= */
#include "ifx_types.h"
#include "drv_dsl_pmi_config.h"
#include "drv_dsl_pmi_osmap.h"

#if (   !defined(IFXOS_HAVE_PRINT) \
     || (defined(IFXOS_HAVE_PRINT) && (IFXOS_HAVE_PRINT == 0)) )
#	ifdef DSL_PMI_DEBUG_PRINT
#		undef DSL_PMI_DEBUG_PRINT
#	endif

#	ifdef DSL_PMI_ERROR_PRINT
#		undef DSL_PMI_ERROR_PRINT
#	endif

#	define DSL_PMI_DEBUG_PRINT	0
#	define DSL_PMI_ERROR_PRINT	0
#endif      /* #if ( !defined(IFXOS_HAVE_PRINT) || ... ) */


/* ============================================================================
   DSL PMI Driver Printout - Printout Levels
   ========================================================================= */

#define PMI_PRN_OFF	4
#define PMI_PRN_HIGH	3
#define PMI_PRN_NORMAL	2
#define PMI_PRN_LOW	1

#define PMI_PRN_ERR	PMI_PRN_HIGH
#define PMI_PRN_WRN	PMI_PRN_NORMAL

/* ============================================================================
   DSL PMI Driver Printout - Macros for Printout Level Handling
   ========================================================================= */
#if ((DSL_PMI_DEBUG_PRINT == 1) || (DSL_PMI_ERROR_PRINT == 1))

/** PRINTOUT - Declare a print level variables for a given module. */
#define PMI_PRN_MODULE_DECL(moduel_name) \
	/*lint -e{752}*/ \
	extern volatile IFX_uint32_t pmi_prn_usr_module_##moduel_name; \
	/*lint -e{752}*/ \
	extern volatile IFX_uint32_t pmi_prn_int_module_##moduel_name

/** PRINTOUT - Create a print level variables for a given module. */
#define PMI_PRN_MODULE_CREATE(moduel_name, init_level) \
	volatile IFX_uint32_t pmi_prn_usr_module_##moduel_name = init_level; \
	volatile IFX_uint32_t pmi_prn_int_module_##moduel_name = init_level


/** DEBUG PRINTOUT - Set the debug level (user print) for a given module. */
#define PMI_PRN_USR_LEVEL_SET(moduel_name, new_level) \
	{ pmi_prn_usr_module_##moduel_name = (IFX_uint32_t)\
	   ((new_level>PMI_PRN_OFF) ?  PMI_PRN_OFF : \
	    ((new_level<PMI_PRN_LOW) ? PMI_PRN_OFF :  new_level)); }

/** DEBUG PRINTOUT - Set the debug level (interrupt print) for a given module. */
#define PMI_PRN_INT_LEVEL_SET(moduel_name, new_level) \
	{ pmi_prn_int_module_##moduel_name = (IFX_uint32_t)\
	  ((new_level>PMI_PRN_OFF) ?  PMI_PRN_OFF : \
	   ((new_level<PMI_PRN_LOW) ? PMI_PRN_OFF :  new_level)); }

/** DEBUG PRINTOUT - Get the debug level (user print) for a given module. */
#define PMI_PRN_USR_LEVEL_GET(moduel_name)  pmi_prn_usr_module_##moduel_name

/** DEBUG PRINTOUT - Get the debug level (interrupt print) for a given module. */
#define PMI_PRN_INT_LEVEL_GET(moduel_name)  pmi_prn_int_module_##moduel_name

#else  /* #if (DSL_PMI_DEBUG_PRINT == 1) || (DSL_PMI_ERROR_PRINT == 1) */

#define PMI_PRN_MODULE_DECL(moduel_name)  /*lint -e{19} */
#define PMI_PRN_MODULE_CREATE(moduel_name, init_level)  /*lint -e{19} */

#define PMI_PRN_USR_LEVEL_SET(moduel_name, new_level)  /*lint -e{19} */
#define PMI_PRN_INT_LEVEL_SET(moduel_name, new_level)  /*lint -e{19} */

#define PMI_PRN_USR_LEVEL_GET(moduel_name)  PMI_PRN_OFF
#define PMI_PRN_INT_LEVEL_GET(moduel_name)  PMI_PRN_OFF

#endif  /* #if (DSL_PMI_DEBUG_PRINT == 1) || (DSL_PMI_ERROR_PRINT == 1)  */


#if (DSL_PMI_DEBUG_PRINT == 1)
/* ============================================================================
   MEI3 Driver Printout - Macros for Debug Printouts
   ========================================================================= */

/** Debug printout - triggered from user call */
#define PMI_USR_DBG(module_name, dbg_level, print_message) \
	/*lint -e{717}*/ \
	do { \
		if (dbg_level >= pmi_prn_usr_module_##module_name) \
		{ PMIOS_PRINT_USR_DBG print_message ; }\
} while(0)

/** Debug printout - triggered from interrupt call */
#define PMI_INT_DBG(module_name, dbg_level, print_message) \
	/*lint -e{717}*/ \
	do { \
		if (dbg_level >= pmi_prn_int_module_##module_name) \
		{ PMIOS_PRINT_INT_DBG print_message ; }\
	} while(0)

#define DSL_PMI_DBG_VAR_USE(VAR_NAME)		VAR_NAME
#define DSL_PMI_DBG_VAR_DECL(VAR_TPYE, VAR_NAME)	VAR_TPYE VAR_NAME
#define DSL_PMI_DBG_VAR_DEFINE(VAR_TPYE, VAR_NAME, INIT_VAL)	VAR_TPYE VAR_NAME = INIT_VAL
#define DSL_PMI_DBG_VAR_SEP ,

#else

#define DSL_PMI_DBG_VAR_USE(VAR_NAME)  /*lint -e{19} */
#define DSL_PMI_DBG_VAR_DECL(VAR_TPYE, VAR_NAME)  /*lint -e{19} */
#define DSL_PMI_DBG_VAR_DEFINE(VAR_TPYE, VAR_NAME, VALUE) /*lint -e{19} */
#define DSL_PMI_DBG_VAR_SEP

#define PMI_USR_DBG(module_name, dbg_level, print_message)  /*lint -e{19} */
#define PMI_INT_DBG(module_name, dbg_level, print_message)  /*lint -e{19} */

#endif  /* #if (DSL_PMI_DEBUG_PRINT == 1) */


#if (DSL_PMI_ERROR_PRINT == 1)

/* ============================================================================
   MEI3 Driver Printout - Macros for Error Printouts
   ========================================================================= */

/** ERROR printout - triggered from user call */
#define PMI_USR_ERR(module_name, print_message) \
	/*lint -e{717}*/ \
	do { \
		if(PMI_PRN_ERR >= pmi_prn_usr_module_##module_name) \
		{ \
			(void) PMIOS_PRINT_USR_ERR print_message ; \
		} \
	} while(0)

/** ERROR printout - triggered from interrupt call */
#define PMI_INT_ERR(module_name, print_message) \
	/*lint -e{717}*/ \
	do { \
		if(PMI_PRN_ERR >= pmi_prn_int_module_##module_name) \
		{ \
			(void) PMIOS_PRINT_INT_ERR print_message ; \
		} \
	} while(0)

/** WARNING printout - triggered from user call */
#define PMI_USR_WRN(module_name, print_message) \
	/*lint -e{717}*/ \
	do { \
		if(PMI_PRN_WRN >= pmi_prn_usr_module_##module_name) \
		{ \
			(void) PMIOS_PRINT_USR_ERR print_message ; \
		} \
	} while(0)

/** WARNING printout - triggered from interrupt call */
#define PMI_INT_WRN(module_name, print_message) \
	/*lint -e{717}*/ \
	do { \
		if(PMI_PRN_WRN >= pmi_prn_int_module_##module_name) \
		{ \
			(void) PMIOS_PRINT_INT_ERR print_message ; \
		} \
	} while(0)

#else
#define PMI_USR_ERR(module_name, print_message)  /*lint -e{19} */
#define PMI_INT_ERR(module_name, print_message)  /*lint -e{19} */
#define PMI_USR_WRN(module_name, print_message)  /*lint -e{19} */
#define PMI_INT_WRN(module_name, print_message)  /*lint -e{19} */
#endif      /* #if (DSL_PMI_ERROR_PRINT == 1) */

#ifdef __cplusplus
}
#endif

#endif      /* #ifndef _DRV_DSL_PMI_DEBUG_H */

