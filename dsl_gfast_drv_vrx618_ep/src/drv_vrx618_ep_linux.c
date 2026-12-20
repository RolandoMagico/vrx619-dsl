/****************************************************************************

         Copyright (c) 2016 - 2019 Intel Corporation
         Copyright (c) 2011 - 2016 Lantiq Beteiligungs-GmbH & Co. KG

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   VRX618 PCIe Endpoint Driver, Linux
*/

#if defined(LINUX) && defined(__KERNEL__)

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/types.h>
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,33))
#   include <linux/utsrelease.h>
#else
#   include <generated/utsrelease.h>
#endif

#include <linux/init.h>
#include <linux/device.h>
#include <linux/delay.h>
#include <linux/platform_device.h>

#include <linux/ioport.h>
#include <linux/irq.h>
#include <asm/io.h>

#include <linux/pci.h>
#include <linux/pci_regs.h>

#if defined(CONFIG_PROC_FS)
#  include <linux/proc_fs.h>
#  include <linux/seq_file.h>
#endif

#if (LINUX_VERSION_CODE >= KERNEL_VERSION(2,6,0))
#  undef CONFIG_DEVFS_FS
#endif

#if (LINUX_VERSION_CODE < KERNEL_VERSION(3,10,0))
#define PDE_DATA(inode) PDE(inode)->data
#endif

#include "drv_vrx618_ep_linux.h"
#include "vrx618_dsl_pmi_platform_data.h"
#include "vrx618_aca_dc_platform_data.h"

/* PMI Platform device - still support platform data version (for backward compatibility) */
#define VRX618_PCIE_EP_INIT_PLATFORM_PMI_DEV_V0	0
#define VRX618_PCIE_EP_INIT_PLATFORM_PMI_DEV_V1	1
#define VRX618_PCIE_EP_INIT_PLATFORM_PMI_DEV_V2	1
#define VRX618_PCIE_EP_INIT_PLATFORM_PMI_DEV_V3	1

/* Data Path Platform device - still support platform data version 0 (for backward compatibility) */
#define VRX618_PCIE_EP_INIT_PLATFORM_DP_DEV_V0	1
#define VRX618_PCIE_EP_INIT_PLATFORM_DP_DEV_V1	0
#define VRX618_PCIE_EP_INIT_PLATFORM_DP_DEV_V2	1
#define VRX618_PCIE_EP_INIT_PLATFORM_DP_DEV_V3	1


/* prepare OS mapping */
#define vrxos_memset	memset

#define VRX618_EP_BAR_NUM	0

/* User data for the PCIe Endpoint driver */
struct vrx618_ep_usr_data_s
{
	/* PCI Vendor ID */
	unsigned short vendor_id;
	/* PCI Device ID */
	unsigned short device_id;

	/* Memory base address derived from BAR0 */
	unsigned long phy_addr;
	/* Memory window size [byte] */
	size_t mem_size;
	/* IO mem virtual address */
	void __iomem *p_io_mem;

	/* MSI mode */
	unsigned int msi_mode;
	/* num of irq's */
	unsigned int n_irq;
	/* irq base */
	unsigned int irq_base;
};

/* Device data for the PCIe Endpoint */
struct vrx618_ep_dev_data_s
{
	/* points to the PCI device */
	struct pci_dev *p_pci_dev;
	/* points to the kernel device struct */
	struct device *p_dev;
	/* user data */
	struct vrx618_ep_usr_data_s usr_data;
};

static struct vrx618_ep_dev_data_s vrx618_ep_dev_data;
const char g_dsl_dp_drv_whatversion[] = VRX618_EP_DRV_WHAT_STR;

unsigned char debug_level = 4;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,0))
MODULE_PARM (debug_level, "b");
#else
module_param(debug_level, byte, 0);
#endif
MODULE_PARM_DESC (debug_level, "set to get more (1) or fewer (4) debug outputs");

unsigned int vrx618_pcie_vendor_id = 0;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,0))
MODULE_PARM (vrx618_pcie_vendor_id, "i");
#else
module_param(vrx618_pcie_vendor_id, int, 0);
#endif
MODULE_PARM_DESC (vrx618_pcie_vendor_id, "to set the PCIe VendorId for probing");

unsigned int vrx618_pcie_device_id = 0;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,0))
MODULE_PARM (vrx618_pcie_device_id, "i");
#else
module_param(vrx618_pcie_device_id, int, 0);
#endif
MODULE_PARM_DESC (vrx618_pcie_device_id, "to set the PCIe DeviceId for probing");


unsigned char plform_dev_reg_skip = 0;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,0))
MODULE_PARM (plform_dev_reg_skip, "b");
#else
module_param(plform_dev_reg_skip, byte, 0);
#endif
MODULE_PARM_DESC (plform_dev_reg_skip, "skip platform device create - show data");


static const char ep_drv_name[] = VRX618_EP_DRV_NAME;

static void devobj_release_pmi(struct device *dev)
{
	pr_info("VRX618 PCIe EP release PMI platform device object\n");

	return;
}
static struct drv_pmi_platform_data_v1_s pmi_platform_data_v1;
static struct drv_pmi_platform_data_v2_s pmi_platform_data_v2;
static struct drv_pmi_platform_data_v3_s pmi_platform_data_v3;
static struct platform_device platform_device_pmi = {
	.name = DSL_GFAST_PMI_PLATFORM_DRV_NAME,
	.id = 0,
	.dev = {.platform_data = &pmi_platform_data_v1,
		.release = devobj_release_pmi,},
};
static unsigned int g_pmi_pl_data_version = DSL_GFAST_PMI_PLATFORM_DATA_VERS_V3;

module_param(g_pmi_pl_data_version, int, 0);
MODULE_PARM_DESC(g_pmi_pl_data_version, "to override default PMI platform data version");


static void devobj_release_dp(struct device *dev)
{
	pr_info("VRX618 PCIe EP release DP platform device object\n");

	return;
}
static struct drv_datapath_platform_data_s datapath_platform_data;
static struct drv_datapath_platform_data_v2_s datapath_platform_data_v2;
static struct drv_datapath_platform_data_v3_s datapath_platform_data_v3;
static struct platform_device platform_device_datapath = {
	.name = ACA_DATAPATH_PLATFORM_DRV_NAME,
	.id = 0,
	.dev = {.platform_data = &datapath_platform_data,
		.release = devobj_release_dp,},
};
static unsigned int g_dp_pl_data_version = ACA_DATAPATH_PLATFORM_DATA_VERS_V3;

module_param(g_dp_pl_data_version, int, 0);
MODULE_PARM_DESC(g_dp_pl_data_version, "to override default DP platform data version");

/** Keeps the callback functions from the other modules
   The functions must be set from the corresponding module (have a look to the
   corresponding set callback functions) and they are called via the corresponding
   wrapper function */
static struct drv_pcie_ep_callbacks_v1_s pcie_ep_cb_v1;


/* PMI callback register function - device register access */
static int pmi_cb_register_pmi_operation(
	fct_cb_pmi_op p_fct_cb_pmi_op)
{
	/* ToDo - clarify lock */

	pcie_ep_cb_v1.f_cb_pmi_op = p_fct_cb_pmi_op;

	return 0;
}


/* PMI callback register function - device register access */
static int dp_cb_register_dp_operation(
	fct_cb_dp_op p_fct_cb_dp_op)
{
	/* ToDo - clarify lock */

	pcie_ep_cb_v1.f_cb_dp_op = p_fct_cb_dp_op;

	return 0;
}

/* Callback Wrapper PMI - callback handler */
static int wrap_cb_pmi_operation(
	int pcie_if_num, int dev_num,
	unsigned int lock_cntrl, void *p_cb_op_data)
{
	if (pcie_ep_cb_v1.f_cb_pmi_op)
		{return pcie_ep_cb_v1.f_cb_pmi_op(
			pcie_if_num, dev_num, lock_cntrl, p_cb_op_data);}

#	if defined(DSL_GFAST_CB_ERR_NOT_REGISTERED)
	return DSL_GFAST_CB_ERR_NOT_REGISTERED;
#	else
	return -1;
#	endif
}

/* Callback Wrapper Datapath - callback handler */
static int wrap_cb_dp_operation(
	int pcie_if_num, unsigned int lock_cntrl, void *p_cb_op_data)
{
	if (pcie_ep_cb_v1.f_cb_dp_op)
		{return pcie_ep_cb_v1.f_cb_dp_op(pcie_if_num, lock_cntrl, p_cb_op_data);}

#	if defined(DSL_GFAST_CB_ERR_NOT_REGISTERED)
	return DSL_GFAST_CB_ERR_NOT_REGISTERED;
#	else
	return -1;
#	endif
}


static int pmi_platform_data_set_v1(
	struct vrx618_ep_dev_data_s *p_ep_dev_data)
{
	struct vrx618_ep_usr_data_s *p_usr_data = &p_ep_dev_data->usr_data;

	pr_info("%s - enter\n", __func__);

	vrxos_memset(&pmi_platform_data_v1, 0x0, sizeof(struct drv_pmi_platform_data_v1_s));

	/* PMI Platform data (Version 1): fill in from PCI probing */
	pmi_platform_data_v1.struct_size = sizeof(struct drv_pmi_platform_data_v1_s);
	pmi_platform_data_v1.vers_cntrl = DSL_GFAST_PMI_PLATFORM_DATA_VERS_V1;
	pmi_platform_data_v1.phy_addr = p_usr_data->phy_addr;
	pmi_platform_data_v1.phy_mem_size__byte = p_usr_data->mem_size;
	pmi_platform_data_v1.virt_addr = (unsigned long)p_usr_data->p_io_mem;
	pmi_platform_data_v1.irq = 0;
	pmi_platform_data_v1.pci_vendor_id = p_usr_data->vendor_id;
	pmi_platform_data_v1.pci_device_id = p_usr_data->device_id;

	/*
	   ToDo - setup callbacks for the global register access here
	*/

	pr_info("%s - %s PMI Platform device \n",
		__func__, (plform_dev_reg_skip == 0) ? "register" : "show");
	pr_info("   PMI Dev: phy_addr=0x%08X phy_mem_size__byte=%d (0x%X)\n",
		pmi_platform_data_v1.phy_addr, pmi_platform_data_v1.phy_mem_size__byte,
		pmi_platform_data_v1.phy_mem_size__byte);
	pr_info("            virt_addr=0x%08lX irq=%d\n",
		pmi_platform_data_v1.virt_addr, pmi_platform_data_v1.irq);
	pr_info("            pci_vendor_id=0x%04X pci_device_id=0x%04X\n",
		pmi_platform_data_v1.pci_vendor_id, pmi_platform_data_v1.pci_device_id);

	return 0;
}

static int pmi_platform_data_set_v2(
	struct vrx618_ep_dev_data_s *p_ep_dev_data)
{
	struct vrx618_ep_usr_data_s *p_usr_data = &p_ep_dev_data->usr_data;

	pr_info("%s - enter\n", __func__);

	vrxos_memset(&pmi_platform_data_v2, 0x0, sizeof(struct drv_pmi_platform_data_v2_s));

	/* PMI Platform data (Version 2): fill in from PCI probing */
	pmi_platform_data_v2.struct_size = sizeof(struct drv_pmi_platform_data_v2_s);
	pmi_platform_data_v2.vers_cntrl = DSL_GFAST_PMI_PLATFORM_DATA_VERS_V2;
	pmi_platform_data_v2.phy_addr = p_usr_data->phy_addr;
	pmi_platform_data_v2.phy_mem_size__byte = p_usr_data->mem_size;
	pmi_platform_data_v2.virt_addr = (unsigned long)p_usr_data->p_io_mem;
	pmi_platform_data_v2.irq = 0;
	pmi_platform_data_v2.pci_vendor_id = p_usr_data->vendor_id;
	pmi_platform_data_v2.pci_device_id = p_usr_data->device_id;

	/* setup PMI callback register functions */
	pmi_platform_data_v2.pcie_ep_pmi_cb_register.fct_pmi_cb_register_pmi_op =
		pmi_cb_register_pmi_operation;

	/* Setup callback wrapper function */
	pmi_platform_data_v2.pcie_ep_cb.f_cb_pmi_op = wrap_cb_pmi_operation;
	pmi_platform_data_v2.pcie_ep_cb.f_cb_dp_op = wrap_cb_dp_operation;

	pr_info("%s - %s PMI Platform device \n",
		__func__, (plform_dev_reg_skip == 0) ? "register" : "show");
	pr_info("   PMI Dev: phy_addr=0x%08X phy_mem_size__byte=%d (0x%X)\n",
		pmi_platform_data_v2.phy_addr, pmi_platform_data_v2.phy_mem_size__byte,
		pmi_platform_data_v2.phy_mem_size__byte);
	pr_info("            virt_addr=0x%08lX irq=%d\n",
		pmi_platform_data_v2.virt_addr, pmi_platform_data_v2.irq);
	pr_info("            pci_vendor_id=0x%04X pci_device_id=0x%04X\n",
		pmi_platform_data_v2.pci_vendor_id, pmi_platform_data_v2.pci_device_id);

	return 0;
}


static int pmi_platform_data_set_v3(
	struct vrx618_ep_dev_data_s *p_ep_dev_data)
{
	struct vrx618_ep_usr_data_s *p_usr_data = &p_ep_dev_data->usr_data;

	pr_info("%s - enter\n", __func__);

	vrxos_memset(&pmi_platform_data_v3, 0x0, sizeof(struct drv_pmi_platform_data_v3_s));

	/* PMI Platform data (Version 3): fill in from PCI probing */
	pmi_platform_data_v3.struct_size = sizeof(struct drv_pmi_platform_data_v3_s);
	pmi_platform_data_v3.vers_cntrl = DSL_GFAST_PMI_PLATFORM_DATA_VERS_V3;
	pmi_platform_data_v3.p_phy_addr = (void *)p_usr_data->phy_addr;
	pmi_platform_data_v3.phy_mem_size__byte = p_usr_data->mem_size;
	pmi_platform_data_v3.p_virt_addr = p_usr_data->p_io_mem;
	pmi_platform_data_v3.irq = 0;
	pmi_platform_data_v3.pci_vendor_id = p_usr_data->vendor_id;
	pmi_platform_data_v3.pci_device_id = p_usr_data->device_id;

	/* setup PMI callback register functions */
	pmi_platform_data_v3.pcie_ep_pmi_cb_register.fct_pmi_cb_register_pmi_op =
		pmi_cb_register_pmi_operation;

	/* Setup callback wrapper function */
	pmi_platform_data_v3.pcie_ep_cb.f_cb_pmi_op = wrap_cb_pmi_operation;
	pmi_platform_data_v3.pcie_ep_cb.f_cb_dp_op = wrap_cb_dp_operation;

	pr_info("%s - %s PMI Platform device \n",
		__func__, (plform_dev_reg_skip == 0) ? "register" : "show");
	pr_info("   PMI Dev: phy_addr=%p phy_mem_size__byte=%d (0x%X)\n",
		pmi_platform_data_v3.p_phy_addr, pmi_platform_data_v3.phy_mem_size__byte,
		pmi_platform_data_v3.phy_mem_size__byte);
	pr_info("            virt_addr=%p irq=%d\n",
		pmi_platform_data_v3.p_virt_addr, pmi_platform_data_v3.irq);
	pr_info("            pci_vendor_id=0x%04X pci_device_id=0x%04X\n",
		pmi_platform_data_v3.pci_vendor_id, pmi_platform_data_v3.pci_device_id);

	return 0;
}


static int dp_platform_data_set_v0(
	struct vrx618_ep_dev_data_s *p_ep_dev_data)
{
	struct vrx618_ep_usr_data_s *p_usr_data = &p_ep_dev_data->usr_data;

	pr_info("%s - enter\n", __func__);

	vrxos_memset(&datapath_platform_data, 0x0, sizeof(struct drv_datapath_platform_data_s));
	datapath_platform_data.struct_size = sizeof(struct drv_datapath_platform_data_s);
	datapath_platform_data.pci_vendor_id = p_usr_data->vendor_id;
	datapath_platform_data.pci_device_id = p_usr_data->device_id;
	datapath_platform_data.phy_addr = p_usr_data->phy_addr;
	datapath_platform_data.phy_mem_size__byte = p_usr_data->mem_size;
	datapath_platform_data.virt_addr = (unsigned long)p_usr_data->p_io_mem;

	pr_info("%s - %s Datapath Platform device \n",
		__func__, (plform_dev_reg_skip == 0) ? "register" : "show");
	pr_info("   PMI Dev: phy_addr=0x%08X phy_mem_size__byte=%d (0x%X)\n",
		datapath_platform_data.phy_addr, datapath_platform_data.phy_mem_size__byte,
		datapath_platform_data.phy_mem_size__byte);
	pr_info("            virt_addr=0x%08X irq=n/a\n",
		datapath_platform_data.virt_addr);
	pr_info("            pci_vendor_id=0x%04X pci_device_id=0x%04X\n",
		datapath_platform_data.pci_vendor_id, datapath_platform_data.pci_device_id);

	return 0;
}

static int dp_platform_data_set_v2(
	struct vrx618_ep_dev_data_s *p_ep_dev_data)
{
	struct vrx618_ep_usr_data_s *p_usr_data = &p_ep_dev_data->usr_data;

	pr_info("%s - enter\n", __func__);

	vrxos_memset(&datapath_platform_data_v2, 0x0, sizeof(struct drv_datapath_platform_data_v2_s));
	datapath_platform_data_v2.struct_size = sizeof(struct drv_datapath_platform_data_v2_s);
	datapath_platform_data_v2.vers_cntrl = ACA_DATAPATH_PLATFORM_DATA_VERS_V2;
	datapath_platform_data_v2.pci_vendor_id = p_usr_data->vendor_id;
	datapath_platform_data_v2.pci_device_id = p_usr_data->device_id;
	datapath_platform_data_v2.phy_addr = p_usr_data->phy_addr;
	datapath_platform_data_v2.phy_mem_size__byte = p_usr_data->mem_size;
	datapath_platform_data_v2.virt_addr = (unsigned long)p_usr_data->p_io_mem;


	/* setup PMI callback register functions */
	datapath_platform_data_v2.pcie_ep_dp_cb_register.fct_dp_cb_register_dp_op =
		dp_cb_register_dp_operation;

	/* Setup callback wrapper function */
	datapath_platform_data_v2.pcie_ep_cb.f_cb_pmi_op = wrap_cb_pmi_operation;
	datapath_platform_data_v2.pcie_ep_cb.f_cb_dp_op  = wrap_cb_dp_operation;

	pr_info("%s - %s Datapath Platform device \n",
		__func__, (plform_dev_reg_skip == 0) ? "register" : "show");
	pr_info("   PMI Dev: phy_addr=0x%08X phy_mem_size__byte=%d (0x%X)\n",
		datapath_platform_data_v2.phy_addr, datapath_platform_data_v2.phy_mem_size__byte,
		datapath_platform_data_v2.phy_mem_size__byte);
	pr_info("            virt_addr=0x%08X irq=n/a\n",
		datapath_platform_data_v2.virt_addr);
	pr_info("            pci_vendor_id=0x%04X pci_device_id=0x%04X\n",
		datapath_platform_data_v2.pci_vendor_id, datapath_platform_data_v2.pci_device_id);

	return 0;
}

static int dp_platform_data_set_v3(
	struct vrx618_ep_dev_data_s *p_ep_dev_data)
{
	struct vrx618_ep_usr_data_s *p_usr_data = &p_ep_dev_data->usr_data;

	pr_info("%s - enter\n", __func__);

	vrxos_memset(&datapath_platform_data_v3, 0x0, sizeof(struct drv_datapath_platform_data_v3_s));
	datapath_platform_data_v3.struct_size = sizeof(struct drv_datapath_platform_data_v3_s);
	datapath_platform_data_v3.vers_cntrl = ACA_DATAPATH_PLATFORM_DATA_VERS_V3;
	datapath_platform_data_v3.pci_vendor_id = p_usr_data->vendor_id;
	datapath_platform_data_v3.pci_device_id = p_usr_data->device_id;
#ifndef VENDOR_ORIGINAL_CODE
	datapath_platform_data_v3.pci_dev = p_ep_dev_data->p_pci_dev;
#endif
	datapath_platform_data_v3.p_phy_addr = (void *)p_usr_data->phy_addr;
	datapath_platform_data_v3.phy_mem_size__byte = p_usr_data->mem_size;
	datapath_platform_data_v3.p_virt_addr = p_usr_data->p_io_mem;


	/* setup PMI callback register functions */
	datapath_platform_data_v3.pcie_ep_dp_cb_register.fct_dp_cb_register_dp_op =
		dp_cb_register_dp_operation;

	/* Setup callback wrapper function */
	datapath_platform_data_v3.pcie_ep_cb.f_cb_pmi_op = wrap_cb_pmi_operation;
	datapath_platform_data_v3.pcie_ep_cb.f_cb_dp_op  = wrap_cb_dp_operation;

	pr_info("%s - %s Datapath Platform device \n",
		__func__, (plform_dev_reg_skip == 0) ? "register" : "show");
	pr_info("   PMI Dev: phy_addr=0x%p phy_mem_size__byte=%d (0x%X)\n",
		datapath_platform_data_v3.p_phy_addr, datapath_platform_data_v3.phy_mem_size__byte,
		datapath_platform_data_v3.phy_mem_size__byte);
	pr_info("            virt_addr=0x%p irq=n/a\n",
		datapath_platform_data_v3.p_virt_addr);
	pr_info("            pci_vendor_id=0x%04X pci_device_id=0x%04X\n",
		datapath_platform_data_v3.pci_vendor_id, datapath_platform_data_v3.pci_device_id);

	return 0;
}


static int platform_device_pmi_setup(
	struct vrx618_ep_dev_data_s *p_ep_dev_data)
{
	int retval = 0;

	/*
	   - setup resources and platform data
	*/

	/* ToDo: clarify - use resources or platform data for mem range transfere */

	pr_info("%s - enter\n", __func__);

	switch (g_pmi_pl_data_version) {
#if (VRX618_PCIE_EP_INIT_PLATFORM_PMI_DEV_V1 == 1)
	case DSL_GFAST_PMI_PLATFORM_DATA_VERS_V1:
		pmi_platform_data_set_v1(p_ep_dev_data);
		platform_device_pmi.dev.platform_data = &pmi_platform_data_v1;
		break;
#endif
#if (VRX618_PCIE_EP_INIT_PLATFORM_PMI_DEV_V2 == 1)
	case DSL_GFAST_PMI_PLATFORM_DATA_VERS_V2:
		pmi_platform_data_set_v2(p_ep_dev_data);
		platform_device_pmi.dev.platform_data = &pmi_platform_data_v2;
		break;
#endif
#if (VRX618_PCIE_EP_INIT_PLATFORM_PMI_DEV_V3 == 1)
	case DSL_GFAST_PMI_PLATFORM_DATA_VERS_V3:
		pmi_platform_data_set_v3(p_ep_dev_data);
		platform_device_pmi.dev.platform_data = &pmi_platform_data_v3;
		break;
#endif
#if (VRX618_PCIE_EP_INIT_PLATFORM_PMI_DEV_V0 == 1)
	case DSL_GFAST_PMI_PLATFORM_DATA_VERS_V0: /* not supported anymore */
#endif
	default:
		/* error not supported platform data version */
		return -1;
	}

	if (plform_dev_reg_skip == 0)
	{
		pr_info("%s - register PMI platform device\n", __func__);
		retval = platform_device_register(&platform_device_pmi);
	}

	return retval;
}

static void platform_device_pmi_release(
	unsigned int pcie_devid)
{
	pr_info("%s - enter, pcie_devid=%d\n", __func__, pcie_devid);

	platform_device_unregister(&platform_device_pmi);

	/* cleaning device structure */
	vrxos_memset(&platform_device_pmi.dev, 0x0, sizeof(struct device));
	platform_device_pmi.dev.platform_data = &pmi_platform_data_v1;
	platform_device_pmi.dev.release = devobj_release_pmi;

	return;
}

static int platform_device_datapath_setup(
	struct vrx618_ep_dev_data_s *p_ep_dev_data)
{
	int retval = 0;

	pr_info("%s - enter\n", __func__);

	switch (g_dp_pl_data_version) {
#if (VRX618_PCIE_EP_INIT_PLATFORM_DP_DEV_V0 == 1)
	case ACA_DATAPATH_PLATFORM_DATA_VERS_V0:
		dp_platform_data_set_v0(p_ep_dev_data);
		platform_device_datapath.dev.platform_data = &datapath_platform_data;
		break;
#endif
#if (VRX618_PCIE_EP_INIT_PLATFORM_DP_DEV_V3 == 1)
	case ACA_DATAPATH_PLATFORM_DATA_VERS_V3:
		dp_platform_data_set_v3(p_ep_dev_data);
		platform_device_datapath.dev.platform_data = &datapath_platform_data_v3;
		break;
#endif
#if (VRX618_PCIE_EP_INIT_PLATFORM_DP_DEV_V2 == 1)
	case ACA_DATAPATH_PLATFORM_DATA_VERS_V2:
		dp_platform_data_set_v2(p_ep_dev_data);
		platform_device_datapath.dev.platform_data = &datapath_platform_data_v2;
		break;
#endif
#if (VRX618_PCIE_EP_INIT_PLATFORM_DP_DEV_V1 == 1)
	case ACA_DATAPATH_PLATFORM_DATA_VERS_V1: /* not supported */
#endif
	default:
		/* error not supported platform data version */
		return -1;
	}

	if (plform_dev_reg_skip == 0)
	{
		pr_info("%s - register datapath platform device\n", __func__);
		retval = platform_device_register(&platform_device_datapath);
	}

	return retval;
}

static void platform_device_datapath_release(
	unsigned int pcie_devid)
{
	pr_info("%s - enter, pcie_devid=%d\n", __func__, pcie_devid);

	platform_device_unregister(&platform_device_datapath);

	/* cleaning device structure */
	vrxos_memset(&platform_device_datapath.dev, 0x0, sizeof(struct device));
	platform_device_datapath.dev.platform_data = &datapath_platform_data;
	platform_device_datapath.dev.release = devobj_release_dp;

	return;
}

/*
   - enable PCI device
   - check and map memory region
   - check and configure DMA
   - check and configure MSI
   - setup and takeover the collected data (priv driver data)
   - ACA setup and init
*/
static int drv_vrx618_ep_probe(
	struct pci_dev *p_pci_dev,
	const struct pci_device_id *p_pci_dev_id)
{
	int retval = 0, n_vec = 0;
	unsigned long phy_addr;
	void __iomem *p_io_mem;
	size_t mem_size;
	struct vrx618_ep_dev_data_s *p_ep_dev_data = &vrx618_ep_dev_data;
	struct vrx618_ep_usr_data_s *p_usr_data = &p_ep_dev_data->usr_data;

	pr_info("%s - enter\n", __func__);

	if ((retval = pci_enable_device(p_pci_dev)) != 0)
	{
		dev_err(&p_pci_dev->dev,
			"can't enable PCI device %d\n", retval);
		goto DRV_VRX618_EP_PROBE_ERR_ENABLE;
	}
	if ((retval = pci_request_region(p_pci_dev, VRX618_EP_BAR_NUM, ep_drv_name)) != 0)
	{
		dev_err(&p_pci_dev->dev,
			"PCI MMIO reservation error: %d\n", retval);
		goto DRV_VRX618_EP_PROBE_ERR_REQ_REGION;
	}

	/* Target structures have a limit of 32 bit DMA pointers.
	   DMA pointers can be wider than 32 bits by default on some systems. */
	if ((retval = pci_set_dma_mask(p_pci_dev, DMA_BIT_MASK(32))) != 0)
	{
		dev_err(&p_pci_dev->dev,
			"32-bit DMA not available: %d\n", retval);
		goto DRV_VRX618_EP_PROBE_ERR_DMA_MASK;
	}
	if ((retval = pci_set_consistent_dma_mask(p_pci_dev, DMA_BIT_MASK(32))) != 0)
	{
		dev_err(&p_pci_dev->dev,
			"cannot enable 32-bit consistent DMA, retval=%d\n", retval);
		goto DRV_VRX618_EP_PROBE_ERR_DMA_MASK;
	}

	/* Set bus master bit in PCI_COMMAND to enable DMA */
	pci_set_master(p_pci_dev);
	/* ToDo: clarify, some delay may need due to BME reset */
	udelay(1);

	/* Arrange for access to Target SoC registers. */
	p_io_mem = pci_iomap(p_pci_dev, VRX618_EP_BAR_NUM, 0);
	if (!p_io_mem)
	{
		dev_err(&p_pci_dev->dev, "PCI iomap error\n");
		retval = -EIO;
		goto DRV_VRX618_EP_PROBE_ERR_IOMAP;
	}
	phy_addr = pci_resource_start(p_pci_dev, VRX618_EP_BAR_NUM);
	mem_size = pci_resource_len(p_pci_dev, VRX618_EP_BAR_NUM);

#if (LINUX_VERSION_CODE < KERNEL_VERSION(3,14,0))
#	warning "you have to upgrade your kernel version"
	n_vec = 4;
#else
	n_vec = pci_msi_vec_count(p_pci_dev);
#endif

#if 0
	/* Overwrite maximum vector number according to the specific requirement */
	if (n_vec > DC_EP_DEFAULT_MSI_VECTOR)
	{
		n_vec = DC_EP_DEFAULT_MSI_VECTOR;
		msi_mode = DC_EP_4_MSI_MODE;
	}
	else
	{
		msi_mode = DC_EP_8_MSI_MODE;
	}
#endif

	/*
	   count found devices
	   prepare privat data
	   --> pci_set_drvdata(pdev, priv);
	   Fill privat data:
	   - PCI_dev, PCI device ID
	   - memory mapped info (phy, virt, size)
	   - IRQ, MSI
	   --> ret = dc_ep_msi_enable(pdev, nvec);

	   xChange Info - Bonding ?
	   --> dc_ep_info_xchange(pdev, cards_found);
	   ACA Info
	   --> dc_aca_info_init(priv);
	*/
	p_ep_dev_data->p_pci_dev = p_pci_dev;
	p_usr_data->vendor_id = p_pci_dev->vendor;
	p_usr_data->device_id = p_pci_dev->device;
	p_usr_data->phy_addr = phy_addr;
	p_usr_data->mem_size = mem_size;
	p_usr_data->p_io_mem = p_io_mem;

	p_usr_data->msi_mode = 4;
	p_usr_data->n_irq = 4;
	p_usr_data->irq_base = p_pci_dev->irq;

	/* setup and register platform devices */
	if ((retval = platform_device_pmi_setup(p_ep_dev_data)) != 0)
	{
		dev_err(&p_pci_dev->dev, "PCI setup - PMI setup error\n");
		goto DRV_VRX618_EP_PROBE_ERR_SETUP;
	}
	if ((retval = platform_device_datapath_setup(p_ep_dev_data)) != 0)
	{
		dev_err(&p_pci_dev->dev, "PCI setup - datapath setup error\n");
		platform_device_pmi_release(0);
		goto DRV_VRX618_EP_PROBE_ERR_SETUP;
	}

	/* set the driver data */
	pci_set_drvdata(p_pci_dev, p_ep_dev_data);

	return retval;

DRV_VRX618_EP_PROBE_ERR_SETUP:
	pci_iounmap(p_pci_dev, p_io_mem);

DRV_VRX618_EP_PROBE_ERR_IOMAP:
	pci_clear_master(p_pci_dev);

DRV_VRX618_EP_PROBE_ERR_DMA_MASK:
	pci_release_region(p_pci_dev, VRX618_EP_BAR_NUM);

DRV_VRX618_EP_PROBE_ERR_REQ_REGION:
	pci_disable_device(p_pci_dev);

DRV_VRX618_EP_PROBE_ERR_ENABLE:

	return retval;
}

static void drv_vrx618_ep_remove(
	struct pci_dev *p_pci_dev)
{
	struct vrx618_ep_dev_data_s *p_ep_dev_data = NULL;
	struct vrx618_ep_usr_data_s *p_usr_data = NULL;

	pr_info("%s - enter\n", __func__);

	/* get and clear driver data */
	p_ep_dev_data = pci_get_drvdata(p_pci_dev);
	pci_set_drvdata(p_pci_dev, NULL);

	if (p_ep_dev_data)
	{
		platform_device_datapath_release(0);
		platform_device_pmi_release(0);

		p_usr_data = &p_ep_dev_data->usr_data;
		if (p_usr_data->p_io_mem != NULL)
		{
			pci_iounmap(p_pci_dev, p_usr_data->p_io_mem);
			pci_release_region(p_pci_dev, VRX618_EP_BAR_NUM);
		}
		pci_clear_master(p_pci_dev);
		pci_disable_device(p_pci_dev);
	}

	return;
}

static struct pci_device_id vrx618_ids[] =
{
	{PCI_DEVICE(VRX618_PCI_VENDORID, VRX618_PCI_DEVICEID)},
	{PCI_DEVICE(0, 0)},
	{0, },
};
MODULE_DEVICE_TABLE(pci, vrx618_ids);

static struct pci_driver vrx618_ep_pci_driver = {
	.name = ep_drv_name,
	.id_table = vrx618_ids,
	.probe = drv_vrx618_ep_probe,
	.remove = drv_vrx618_ep_remove,
	.shutdown = drv_vrx618_ep_remove,
	/* PM not supported */
	/* AER is controlled by RC */
};


static int __init drv_vrx618_ep_init(void)
{
	pr_info("%s \n", &g_dsl_dp_drv_whatversion[4]);
	pr_info("(c) Copyright 2016, Intel Deutschland GmbH \n");

	vrxos_memset(&vrx618_ep_dev_data, 0x0, sizeof(struct vrx618_ep_dev_data_s));

	/* update the vendor and device ID if set from outside */
	if (vrx618_pcie_vendor_id != 0)
		{vrx618_ids[0].vendor = vrx618_pcie_vendor_id;}
	if (vrx618_pcie_device_id != 0)
		{vrx618_ids[0].device = vrx618_pcie_device_id;}

	pr_info("%s - use PCIe Vendor=%04X, Device=0x%04X\n",
		__func__, vrx618_ids[0].vendor, vrx618_ids[0].device);

	if (pci_register_driver(&vrx618_ep_pci_driver) < 0) {
		pr_err("%s: No devices found, driver not installed.\n",
			__func__);
		return -ENODEV;
	}

#if 0
	pr_info("%s - Testing, call probe manually\n", __func__);
	retval = drv_vrx618_ep_probe(NULL, NULL);
#endif

	return 0;
}
module_init (drv_vrx618_ep_init);

static void __exit drv_vrx618_ep_exit(void)
{
	/* unregister PCIe EP driver:
	   --> remove function (drv_vrx618_ep_remove) will be called for cleanup
	*/
	pci_unregister_driver(&vrx618_ep_pci_driver);

	pr_info("%s: %s driver unloaded\n", __func__,
		VRX618_EP_DRV_NAME);
}
module_exit (drv_vrx618_ep_exit);

MODULE_AUTHOR("www.intel.com");
MODULE_DESCRIPTION("Intel(R) VRX618 PCIe EP/ACA Driver");
#if (LINUX_VERSION_CODE < KERNEL_VERSION(5,15,0))
MODULE_SUPPORTED_DEVICE("VRX618 PCIe ACA Endpoint Interface");
#endif
MODULE_LICENSE("Dual BSD/GPL");


#endif	/* #if defined(LINUX) && defined(__KERNEL__) */



