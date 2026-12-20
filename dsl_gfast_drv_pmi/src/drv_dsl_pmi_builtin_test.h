#ifndef _DRV_DSL_PMI_BUILTIN_TEST_H
#define _DRV_DSL_PMI_BUILTIN_TEST_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Phy Management Interface (PMI) Driver - built-in test function.
*/

#ifdef __cplusplus
   extern "C" {
#endif

#include "ifx_types.h"
#include "drv_dsl_pmi_interface.h"
#include "drv_dsl_pmi_api.h"

/* ============================================================================
   Exports
   ========================================================================= */

#define PMI_MEM_ACC_RD	0x1
#define PMI_MEM_ACC_WR	0x2
#define PMI_MEM_ACC (PMI_MEM_ACC_WR | PMI_MEM_ACC_RD)

struct pmi_mem_entry_s
{
	IFX_uint32_t mem_addr;
	IFX_uint32_t mem_size;
	IFX_uint32_t mem_ctrl;
	const IFX_char_t *p_descr;
};

extern int pmi_test_mem_table_cnt;
extern struct pmi_mem_entry_s pmi_test_mem_table[];

extern IFX_int_t drv_pmi_test_control(
	struct dsl_pmi_dev_context_s *p_device,
	struct dsl_pmi_ioctl_dev_test_control_s *p_test_control);

#ifdef __cplusplus
}
#endif

#endif      /* #ifndef _DRV_DSL_PMI_BUILTIN_TEST_H */



