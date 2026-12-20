#ifndef _DRV_DSL_PMI_PLATFORM_DATA_H
#define _DRV_DSL_PMI_PLATFORM_DATA_H
/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   VRX618 PCIe Endpoint Driver - Platform data for the DSL GFAST Phy Managemen Interface (PMI) Driver

\attention
   If the platform device platform data are changed the platform driver in the
   PMI driver must be also adapted!
*/

#include "vrx618_dsl_pcie_callback_data.h"

#ifdef __cplusplus
extern "C"
{
#endif

/*
   Virtual and physical base address
   IRQ
   PCIe Device ID

   Check:
   - callback: IRQ Mask update
   - callback: PCI Device Identifier
*/
#define DSL_GFAST_PMI_PLATFORM_DRV_NAME	"vrx618_pmi"


/** Support of different platform data versions - version 0 */
#define DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V0	1
/** Platform data Version V0 */
#define DSL_GFAST_PMI_PLATFORM_DATA_VERS_V0	0x0000

/** Support of different platform data versions - version 1 */
#define DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V1	1
/** Platform data Version V1 */
#define DSL_GFAST_PMI_PLATFORM_DATA_VERS_V1	0x0001

/** Support of different platform data versions - version 2 */
#define DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2	1
/** Platform data Version V1 */
#define DSL_GFAST_PMI_PLATFORM_DATA_VERS_V2	0x0002

/** Support of different platform data versions - version 3 */
#define DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3  1
/** Platform data Version V3 */
#define DSL_GFAST_PMI_PLATFORM_DATA_VERS_V3     0x0003


/** Platform data Version Mask */
#define DSL_GFAST_PMI_PLATFORM_DATA_VERS_MASK	0x0000FFFF

/** Platform data Feature Mask */
#define DSL_GFAST_PMI_PLATFORM_DRV_FEAT_MASK	0xFFFF0000
/** Platform data Feature: data from PMI simulation */
#define DSL_GFAST_PMI_PLATFORM_DRV_FEAT_SIM	0x8000


/** DSL GFAST PMI driver - Platform data default version V0
   Keep it for backward compatibility, remove it later
*/
struct drv_pmi_platform_data_s
{
	/** struct size, for checks */
	unsigned int struct_size;
	/** PCIe probe - physical base address of the device */
	unsigned int phy_addr;
	/** PCIe probe - size of the physical memory range */
	unsigned int phy_mem_size__byte;
	/** PCIe probe - virtual base address of the device */
	unsigned long virt_addr;
	/** PCIe probe - used IRQ */
	unsigned int irq;
	/** PCIe probe - vendor ID */
	unsigned int pci_vendor_id;
	/** PCIe probe - device ID */
	unsigned int pci_device_id;
};


/** DSL GFAST PMI driver - Platform data Version V1
*/
struct drv_pmi_platform_data_v1_s
{
	/** struct size, for checks */
	unsigned int struct_size;
	/** platform data version and feature control */
	unsigned int vers_cntrl;

	/** PCIe probe - physical base address of the device */
	unsigned int phy_addr;
	/** PCIe probe - size of the physical memory range */
	unsigned int phy_mem_size__byte;
	/** PCIe probe - virtual base address of the device */
	unsigned long virt_addr;
	/** PCIe probe - used IRQ */
	unsigned int irq;
	/** PCIe probe - vendor ID */
	unsigned int pci_vendor_id;
	/** PCIe probe - device ID */
	unsigned int pci_device_id;
	/** list of PCIe endpoint callbacks */
	struct drv_pcie_ep_callbacks_s pcie_ep_cb;
};



/** PCIe callback register functions (Version 1)

   This structurs provides callback functions to register the corresponding
   callback functions from the PMI driver module.
\note
   Mostly the callback functions are not under the control of the PCIe EP driver.
   Therefore the PCIe EP driver provides only corresponding wrapper functions and
   the callback functions itself must be set from outside.
   If a callback function is not set, the wrapper function returns an error (-1).

   PMI driver related callbacks:
   For the device access in PCIe mode a indirect addressing is used. Therefore
   an address page registers (APR) are required and must be used for the address
   decoding. The VRX618 PMI driver is the responsible instance for control and
   manage the available APR register. Out from this the corresponding callback
   function must be provided by the PMI driver.
*/
struct drv_pcie_ep_pmi_cb_register_v1_s
{
	/** PMI callback register function - PMI driver generic operation */
	int (*fct_pmi_cb_register_pmi_op)(
		fct_cb_pmi_op p_fct_pmi_op);
};


/** DSL GFAST PMI driver - Platform data Version V2
*/
struct drv_pmi_platform_data_v2_s
{
	/** struct size, for checks */
	unsigned int struct_size;
	/** platform data version and feature control */
	unsigned int vers_cntrl;

	/** PCIe probe - physical base address of the device */
	unsigned int phy_addr;
	/** PCIe probe - size of the physical memory range */
	unsigned int phy_mem_size__byte;
	/** PCIe probe - virtual base address of the device */
	unsigned long virt_addr;
	/** PCIe probe - used IRQ */
	unsigned int irq;
	/** PCIe probe - vendor ID */
	unsigned int pci_vendor_id;
	/** PCIe probe - device ID */
	unsigned int pci_device_id;
	/** PCIe endpoint operation callbacks */
	struct drv_pcie_ep_callbacks_v1_s pcie_ep_cb;

	/** PCIe endpoint callbacks to register the PMI related functions */
	struct drv_pcie_ep_pmi_cb_register_v1_s pcie_ep_pmi_cb_register;
};


/** DSL GFAST PMI driver - Platform data Version V3
*/
struct drv_pmi_platform_data_v3_s
{
	/** struct size, for checks */
	unsigned int struct_size;
	/** platform data version and feature control */
	unsigned int vers_cntrl;

	/** PCIe probe - physical base address of the device */
	void *p_phy_addr;
	/** PCIe probe - size of the physical memory range */
	unsigned int phy_mem_size__byte;
	/** PCIe probe - virtual base address of the device */
	void *p_virt_addr;
	/** PCIe probe - used IRQ */
	unsigned int irq;
	/** PCIe probe - vendor ID */
	unsigned int pci_vendor_id;
	/** PCIe probe - device ID */
	unsigned int pci_device_id;
	/** PCIe endpoint operation callbacks */
	struct drv_pcie_ep_callbacks_v1_s pcie_ep_cb;

	/** PCIe endpoint callbacks to register the PMI related functions */
	struct drv_pcie_ep_pmi_cb_register_v1_s pcie_ep_pmi_cb_register;
};


#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_DSL_PMI_PLATFORM_DATA_H */
