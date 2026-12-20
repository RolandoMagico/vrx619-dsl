
/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   RX618 PCIe Endpoint Driver - Callback function for global access
*/


#include "drv_vrx618_ep_aca.h"


/** global access - common register read */
int pcie_ep_glb_cb_reg_rd(
	int pcie_if_num,
	unsigned int lock_cntrl,
	unsigned int apr_idx,
	unsigned int dev_addr24,
	unsigned int *p_regval)
{
	/* currently not implemented */
	return -1;
}

/** global access - common register write */
int pcie_ep_glb_cb_reg_wr(
	int pcie_if_num,
	unsigned int lock_cntrl,
	unsigned int apr_idx,
	unsigned int dev_addr24,
	unsigned int regval)
{
	/* currently not implemented */
	return -1;
}

/** global access - common register read modify write */
int pcie_ep_glb_cb_reg_rd_mod_wr(
	int pcie_if_num,
	unsigned int lock_cntrl,
	unsigned int apr_idx,
	unsigned int dev_addr24,
	unsigned int wr_mask,
	unsigned int *p_regval)
{
	/* currently not implemented */
	return -1;
}

/** global access - MSI_INT_MASK register read */
int pcie_ep_glb_cb_reg_rd__msi_int_mask(
	int pcie_if_num,
	unsigned int lock_cntrl,
	unsigned int apr_idx,
	unsigned int *p_regval)
{
	/* currently not implemented */
	return -1;
}

/** global access - MSI_INT_MASK register write */
int pcie_ep_glb_cb_reg_wr__msi_int_mask(
	int pcie_if_num,
	unsigned int lock_cntrl,
	unsigned int apr_idx,
	unsigned int regval)
{
	/* currently not implemented */
	return -1;
}

/** global access - MSI_INT_MASK register read modify write */
int pcie_ep_glb_cb_reg_rd_mod_wr__msi_int_mask(
	int pcie_if_num,
	unsigned int lock_cntrl,
	unsigned int apr_idx,
	unsigned int wr_mask,
	unsigned int *p_regval)
{
	/* currently not implemented */
	return -1;
}

/** global access - OSCCFG register read */
int pcie_ep_glb_cb_reg_rd__osccfg(
	int pcie_if_num,
	unsigned int lock_cntrl,
	unsigned int apr_idx,
	unsigned int *p_regval)
{
	/* currently not implemented */
	return -1;
}

/** global access - OSCCFG register write */
int pcie_ep_glb_cb_reg_wr__osccfg(
	int pcie_if_num,
	unsigned int lock_cntrl,
	unsigned int apr_idx,
	unsigned int regval)
{
	/* currently not implemented */
	return -1;
}

/** global access - OSCCFG register read modify write */
int pcie_ep_glb_cb_reg_rd_mod_wr__osccfg(
	int pcie_if_num,
	unsigned int lock_cntrl,
	unsigned int apr_idx,
	unsigned int wr_mask,
	unsigned int *p_regval)
{
	/* currently not implemented */
	return -1;
}

