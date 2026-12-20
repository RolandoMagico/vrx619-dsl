#ifndef _DRV_DSL_PMI_FW_FLASH_H
#define _DRV_DSL_PMI_FW_FLASH_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Phy Management Interface (PMI) Driver - VRX618 FW download function
   for FLASH boot mode.
*/

#ifdef __cplusplus
   extern "C" {
#endif

struct pmi_fw_flash_buffer_cntrl_s
{
	unsigned int base_addr;
	unsigned int wr_cnt_addr;
	unsigned int rd_cnt_addr;
	unsigned int sector_size;
	unsigned int sectors_num;
};

#ifdef __cplusplus
}
#endif

#endif      /* #ifndef _DRV_DSL_PMI_FW_FLASH_H */

