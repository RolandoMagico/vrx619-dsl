#ifndef _DRV_ACA_DC_PLATFORM_DATA_H
#define _DRV_ACA_DC_PLATFORM_DATA_H
/****************************************************************************

         Copyright (c) 2016 - 2017 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   VRX618 PCIe Endpoint Driver - Platform data for the DataPath Driver
*/

#include "vrx618_dsl_pcie_callback_data.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define ACA_DATAPATH_PLATFORM_DRV_NAME	"aca_datapath"


/** Support of different platform data versions - version 0 */
#define ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V0	1
/** Platform data Version V0 */
#define ACA_DATAPATH_PLATFORM_DATA_VERS_V0	0x0000

/** Support of different platform data versions - version 1 */
#define ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V1	1
/** Platform data Version V1 */
#define ACA_DATAPATH_PLATFORM_DATA_VERS_V1	0x0001

/** Support of different platform data versions - version 2 */
#define ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V2	1
/** Platform data Version V1 */
#define ACA_DATAPATH_PLATFORM_DATA_VERS_V2	0x0002

/** Support of different platform data versions - version 2 */
#define ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V3	1
/** Platform data Version V3 */
#define ACA_DATAPATH_PLATFORM_DATA_VERS_V3	0x0003

/** Platform data Version Mask */
#define ACA_DATAPATH_PLATFORM_DATA_VERS_MASK	0x0000FFFF

/** Platform data Feature Mask */
#define ACA_DATAPATH_PLATFORM_DRV_FEAT_MASK	0xFFFF0000
/** Platform data Feature: data from PMI simulation */
#define ACA_DATAPATH_PLATFORM_DRV_FEAT_SIM	0x8000


struct drv_datapath_ep_callbacks_s
{
	unsigned int (*f_aca_umt_msg_addr_get)(void);
};


/** Datapath driver - Platform data
*/
struct drv_datapath_platform_data_s
{
	/** struct size, for checks */
	unsigned int struct_size;
	/** PCIe probe - vendor ID */
	unsigned int pci_vendor_id;
	/** PCIe probe - device ID */
	unsigned int pci_device_id;

	/** PCIe probe - physical base address of the device */
	unsigned int phy_addr;
	/** PCIe probe - size of the physical memory range */
	unsigned int phy_mem_size__byte;
	/** PCIe probe - virtual base address of the device */
	unsigned int virt_addr;

	/** HW access callback functions */
	struct drv_datapath_ep_callbacks_s ep_cb;
};


/** Datapath driver - Platform data (Version V1)
*/
struct drv_datapath_platform_data_v1_s
{
	/** struct size, for checks */
	unsigned int struct_size;
	/** platform data version and feature control */
	unsigned int vers_cntrl;

	/** PCIe probe - vendor ID */
	unsigned int pci_vendor_id;
	/** PCIe probe - device ID */
	unsigned int pci_device_id;

	/** PCIe probe - physical base address of the device */
	unsigned int phy_addr;
	/** PCIe probe - size of the physical memory range */
	unsigned int phy_mem_size__byte;
	/** PCIe probe - virtual base address of the device */
	unsigned int virt_addr;

	/** list of PCIe endpoint callbacks */
	struct drv_pcie_ep_callbacks_s pcie_ep_cb;
};


/** PCIe callback register functions (datapath, version 1)

   This structurs provides callback functions to register the corresponding
   callback functions from the datapath driver module.
\note
   Mostly the callback functions are not under the control of the PCIe EP driver.
   Therefore the PCIe EP driver provides only corresponding wrapper functions and
   the callback functions itself must be set from outside.
   If a callback function is not set, the wrapper function returns an error (-1).

   Datapath driver related callbacks:
   The datapath driver is responsible to setup and control the driver configuration
   and settings. Therefore the driver provides callback functions to configure
   up/down the driver itself and to enter/exit DSL line showtime state within the
   datapath driver.
*/
struct drv_pcie_ep_dp_cb_register_v1_s
{
	/** DP callback register function - datapath driver generic operation */
	int (*fct_dp_cb_register_dp_op)(
		fct_cb_dp_op p_fct_dp_op);
};

/** Datapath driver - Platform data (Version V2)
*/
struct drv_datapath_platform_data_v2_s
{
	/** struct size, for checks */
	unsigned int struct_size;
	/** platform data version and feature control */
	unsigned int vers_cntrl;

	/** PCIe probe - vendor ID */
	unsigned int pci_vendor_id;
	/** PCIe probe - device ID */
	unsigned int pci_device_id;

	/** PCIe probe - physical base address of the device */
	unsigned int phy_addr;
	/** PCIe probe - size of the physical memory range */
	unsigned int phy_mem_size__byte;
	/** PCIe probe - virtual base address of the device */
	unsigned int virt_addr;

	/** PCIe endpoint operation callbacks */
	struct drv_pcie_ep_callbacks_v1_s pcie_ep_cb;

	/** PCIe endpoint callbacks to register the PMI related functions */
	struct drv_pcie_ep_dp_cb_register_v1_s pcie_ep_dp_cb_register;
};

/** Datapath driver - Platform data (Version V3)
*/
struct drv_datapath_platform_data_v3_s
{
	/** struct size, for checks */
	unsigned int struct_size;
	/** platform data version and feature control */
	unsigned int vers_cntrl;

	/** PCIe probe - vendor ID */
	unsigned int pci_vendor_id;
	/** PCIe probe - device ID */
	unsigned int pci_device_id;
#ifndef VENDOR_ORIGINAL_CODE
	/** PCIe probe - Linux device structure */
	struct pci_dev *pci_dev;
#endif

	/** PCIe probe - physical base address of the device */
	void *p_phy_addr;
	/** PCIe probe - size of the physical memory range */
	unsigned int phy_mem_size__byte;
	/** PCIe probe - virtual base address of the device */
	void *p_virt_addr;

	/** PCIe endpoint operation callbacks */
	struct drv_pcie_ep_callbacks_v1_s pcie_ep_cb;

	/** PCIe endpoint callbacks to register the PMI related functions */
	struct drv_pcie_ep_dp_cb_register_v1_s pcie_ep_dp_cb_register;
};

#ifdef __cplusplus
}
#endif

#endif	/* #ifndef _DRV_ACA_DC_PLATFORM_DATA_H */


