#ifndef _DRV_VRX618_EP_ACA_H
#define _DRV_VRX618_EP_ACA_H
/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   VRX618 PCIe Endpoint Driver - Callback function for global access
*/

#ifdef __cplusplus
extern "C"
{
#endif


/** global access - common register read */
extern int pcie_ep_glb_cb_reg_rd(
	int pcie_if_num,
	unsigned int lock_cntrl,
	unsigned int apr_idx,
	unsigned int dev_addr24,
	unsigned int *p_regval);

/** global access - common register write */
extern int pcie_ep_glb_cb_reg_wr(
	int pcie_if_num,
	unsigned int lock_cntrl,
	unsigned int apr_idx,
	unsigned int dev_addr24,
	unsigned int regval);

/** global access - common register read modify write */
extern int pcie_ep_glb_cb_reg_rd_mod_wr(
	int pcie_if_num,
	unsigned int lock_cntrl,
	unsigned int apr_idx,
	unsigned int dev_addr24,
	unsigned int wr_mask,
	unsigned int *p_regval);

/** global access - MSI_INT_MASK register read */
extern int pcie_ep_glb_cb_reg_rd__msi_int_mask(
	int pcie_if_num,
	unsigned int lock_cntrl,
	unsigned int apr_idx,
	unsigned int *p_regval);

/** global access - MSI_INT_MASK register write */
extern int pcie_ep_glb_cb_reg_wr__msi_int_mask(
	int pcie_if_num,
	unsigned int lock_cntrl,
	unsigned int apr_idx,
	unsigned int regval);

/** global access - MSI_INT_MASK register read modify write */
extern int pcie_ep_glb_cb_reg_rd_mod_wr__msi_int_mask(
	int pcie_if_num,
	unsigned int lock_cntrl,
	unsigned int apr_idx,
	unsigned int wr_mask,
	unsigned int *p_regval);

/** global access - OSCCFG register read */
extern int pcie_ep_glb_cb_reg_rd__osccfg(
	int pcie_if_num,
	unsigned int lock_cntrl,
	unsigned int apr_idx,
	unsigned int *p_regval);

/** global access - OSCCFG register write */
extern int pcie_ep_glb_cb_reg_wr__osccfg(
	int pcie_if_num,
	unsigned int lock_cntrl,
	unsigned int apr_idx,
	unsigned int regval);

/** global access - OSCCFG register read modify write */
extern int pcie_ep_glb_cb_reg_rd_mod_wr__osccfg(
	int pcie_if_num,
	unsigned int lock_cntrl,
	unsigned int apr_idx,
	unsigned int wr_mask,
	unsigned int *p_regval);

#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_VRX618_EP_ACA_H */


