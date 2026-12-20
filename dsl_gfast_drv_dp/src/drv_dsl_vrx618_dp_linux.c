/****************************************************************************

         Copyright (c) 2016 - 2018 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/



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
#include <linux/fs.h>
#include <linux/ioport.h>
#include <linux/irq.h>
#include <asm/io.h>
#include <linux/pci.h>
#include <linux/pci_regs.h>
#include <linux/platform_device.h>
#include <linux/cdev.h>
#include <linux/firmware.h>


#if (LINUX_VERSION_CODE >= KERNEL_VERSION(2,6,0))
#  undef CONFIG_DEVFS_FS
#endif

#if (LINUX_VERSION_CODE < KERNEL_VERSION(3,10,0))
#define PDE_DATA(inode) PDE(inode)->data
#endif

#include "vrx618_aca_dc_platform_data.h"
#include "drv_dsl_vrx618_dp_config.h"
#include "drv_dsl_vrx618_dp_osmap.h"
#include "drv_dsl_vrx618_dp_if.h"
#include "drv_dsl_vrx618_dp_linux_sysfs.h"
#include "drv_dsl_vrx618_dp.h"
#include "drv_dsl_vrx618_dp_aca_fw.h"
#include "drv_dsl_vrx618_dp_atm.h"

#ifndef ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V1
#	error "VRX618 PCIe Driver - require platform device data version 1"
#endif

#if defined(SUPPORT_DRR_FEATURE) && (SUPPORT_DRR_FEATURE == 1)
#	include "drv_dsl_vrx618_drr_callback_if.h"
#	include "drv_dsl_vrx618_drr_sysfs_if.h"
#	if defined(SUPPORT_DRR_IDC_FEATURE) && (SUPPORT_DRR_IDC_FEATURE == 1)
#		include "drv_dsl_vrx618_drr_idc_if.h"
#	endif
#endif

/* === insmod arguments ===================
*/

/* FW image - subdir */
static char *p_fw_dir_name = ACA_FW_DEF_DIR_NAME;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,0))
MODULE_PARM (p_fw_dir_name, "s");
#else
module_param(p_fw_dir_name, charp, 0000);
#endif
MODULE_PARM_DESC (p_fw_dir_name, "sub directory of the ACA FW");

/* FW image - file name */
static char *p_fw_file_name = ACA_FW_DEF_FILE_NAME;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,0))
MODULE_PARM (p_fw_file_name, "s");
#else
module_param(p_fw_file_name, charp, 0000);
#endif
MODULE_PARM_DESC (p_fw_file_name, "filename of the ACA FW");

/* setup and startup control, allows to control HW access and log */
static unsigned int setup_cntrl = DSL_DP_SETUP_CNTRL_TRACE_FCT;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,0))
MODULE_PARM (setup_cntrl, "i");
#else
module_param(setup_cntrl, uint, 0);
#endif
MODULE_PARM_DESC (setup_cntrl, "setup control B[0] skip reg wr, B[2] prn reg wr");

/* startup state allows to start the driver until the given state with the insmod */
static unsigned int startup_state = 0;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,0))
MODULE_PARM (startup_state, "i");
#else
module_param(startup_state, uint, 0);
#endif
MODULE_PARM_DESC (startup_state, "startup state");

/* UMT handling - period of UMT trigger */
static unsigned int umt_period = 0;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,0))
MODULE_PARM (umt_period, "i");
#else
module_param(umt_period, uint, 0);
#endif
MODULE_PARM_DESC (umt_period, "UMT period, default=200, emulation=200*1000");

/* TC Mode - selects the TC mode while driver init */
static int tc_mode = -1;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,0))
MODULE_PARM (tc_mode, "i");
#else
module_param(tc_mode, int, 0);
#endif
MODULE_PARM_DESC (tc_mode, "TC Mode: NONE=0, PTM=1, PTM_BND=2, ATM=3");

/* FCS Switch - selects the FCS calculation */
static int fcs_switch = -1;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,0))
MODULE_PARM (fcs_switch, "i");
#else
module_param(fcs_switch, int, 0);
#endif
MODULE_PARM_DESC (fcs_switch, "FCS switch: OFF=0, ON=1");

/* FW interface - address of the FW interface structure */
static unsigned int fw_if_addr = 0;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,0))
MODULE_PARM (fw_if_addr, "i");
#else
module_param(fw_if_addr, uint, 0);
#endif
MODULE_PARM_DESC (fw_if_addr, "destination address of the ACA FW interface block");

/* start mask: control of the RX/TX IN/OUT processing */
static unsigned int start_mask = ACA_DIR_TXIN_EN;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,0))
MODULE_PARM (start_mask, "i");
#else
module_param(start_mask, uint, 0);
#endif
MODULE_PARM_DESC (start_mask, "ACA Start selection (TXIN/TXOUT/RXIN/RXOUT)");

static unsigned char major_number = 0;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,0))
MODULE_PARM(major_number, "b");
#else
module_param(major_number, byte, 0);
#endif
MODULE_PARM_DESC (major_number, "to override automatic major number");



/* === own Linux device ===================
*/

static struct class *p_dp_class;
static struct device *p_dp_devices[DRV_DSL_DP_MAX_DEVS];
static dev_t dp_first_dev;
static struct cdev *p_dp_cdevs[DRV_DSL_DP_MAX_DEVS];
/* Driver callbacks (LINUX) */
static struct file_operations dp_fops =
{
	owner: THIS_MODULE
};


/* === local functions ===================
*/

static int dp_init__dev_basic(void)
{
	int result, dev_num = 0;

	dpos_memset(&(p_dp_class), 0x00, sizeof(p_dp_class));
	dpos_memset(&(p_dp_devices), 0x00, sizeof(void*) * DRV_DSL_DP_MAX_DEVS);
	dpos_memset(&(p_dp_cdevs), 0x00, sizeof(struct cdev *) * DRV_DSL_DP_MAX_DEVS);

	if ( major_number != 0 )
	{
		dp_first_dev = MKDEV(major_number, 0);
		result = register_chrdev_region(dp_first_dev, DRV_DSL_DP_MAX_DEVS, DRV_DSL_DP_DEV_NAME);
	}
	else
	{
		result = alloc_chrdev_region(&dp_first_dev, 0, DRV_DSL_DP_MAX_DEVS, DRV_DSL_DP_DEV_NAME);
	}
	if ( result < 0 )
	{
		pr_err("DSL_DP(%s): init - can't get major num <%d>\n",
			__func__, MAJOR(dp_first_dev));
		return result;
	}

	p_dp_class = class_create(THIS_MODULE, "dsl_dp");
	if (IS_ERR(p_dp_class))
	{
		pr_err("DSL_DP(%s): init - can't create class (dsl_dp)\n", __func__);
		result = PTR_ERR(p_dp_class);
		goto DP_INIT_DEV_BASIC_ERR;
	}

	p_dp_cdevs[dev_num] = cdev_alloc();
	if (p_dp_cdevs[dev_num] != NULL)
	{
		p_dp_cdevs[dev_num]->ops = &dp_fops;
		p_dp_cdevs[dev_num]->owner = THIS_MODULE;
	}
	else
	{
		pr_err("DSL_DP(%s): init - can't add cdev <dev_node=%d>\n",
			__func__, MINOR(dp_first_dev));
		goto DP_INIT_DEV_BASIC_ERR;
	}

	result = cdev_add(p_dp_cdevs[dev_num], dp_first_dev, 1);
	if (result < 0)
	{
		pr_err("DSL_DP(%s): init - can't add cdev <dev_node=%d> to system (result=%d)\n",
			__func__, MINOR(dp_first_dev), result);
		goto DP_INIT_DEV_BASIC_ERR;
	}

	p_dp_devices[dev_num] = device_create(
		p_dp_class, NULL, dp_first_dev, NULL,
		"%s_%d", DRV_DSL_DP_DEV_NAME, dev_num);
	if (IS_ERR(p_dp_devices[dev_num]))
	{
		pr_err("DSL_DP(%s): init - can't create device node <%s_%d>\n",
			__func__, DRV_DSL_DP_DEV_NAME, dev_num);
		result = PTR_ERR(p_dp_devices[dev_num]);
		goto DP_INIT_DEV_BASIC_ERR;
	}

	(void)drv_dsl_dp_sysfs_register(p_dp_devices[dev_num]);

#if defined(SUPPORT_DRR_FEATURE) && (SUPPORT_DRR_FEATURE == 1)
	(void)drv_dsl_drr_sysfs_register(p_dp_devices[dev_num]);
#endif

	return 0;

DP_INIT_DEV_BASIC_ERR:

	if (p_dp_cdevs[dev_num])
	{
		cdev_del(p_dp_cdevs[dev_num]);
		p_dp_cdevs[dev_num] = NULL;
	}
	if (!IS_ERR(p_dp_class))
	{
		class_destroy(p_dp_class);
		p_dp_class = NULL;
	}
	unregister_chrdev_region(dp_first_dev, DRV_DSL_DP_MAX_DEVS);

	return result;
}

static void dp_exit__dev_basic(void)
{
	unsigned char dev_num;
	dev_t curr_dev;

	if (!IS_ERR(p_dp_class))
	{
		for (dev_num = 0; dev_num < DRV_DSL_DP_MAX_DEVS; dev_num++)
		{
			if (p_dp_devices[dev_num] && !IS_ERR(p_dp_devices[dev_num]))
			{
				(void)drv_dsl_dp_sysfs_unregister(p_dp_devices[dev_num]);

#if defined(SUPPORT_DRR_FEATURE) && (SUPPORT_DRR_FEATURE == 1)
				(void)drv_dsl_drr_sysfs_unregister(p_dp_devices[dev_num]);
#endif

				curr_dev = MKDEV(MAJOR(dp_first_dev), MINOR(dp_first_dev) + dev_num);
				device_destroy(p_dp_class, curr_dev);

				p_dp_devices[dev_num] = NULL;
			}

			if (p_dp_cdevs[dev_num])
			{
				cdev_del(p_dp_cdevs[dev_num]);
				p_dp_cdevs[dev_num] = NULL;
			}
		}
		pr_info("DSL_DP(%s): class_destroy()\n", __func__);
		class_destroy(p_dp_class);
		p_dp_class = NULL;
	}
	unregister_chrdev_region(dp_first_dev, DRV_DSL_DP_MAX_DEVS);

	return;
}

#if (DRV_DSL_DP_SUPPORT_SIM_ACC == 1)

/* Datapath driver - Platform data (for simulated access)
*/
static struct drv_datapath_platform_data_v1_s dp_pl_data_sim = {
	.struct_size = sizeof(struct drv_datapath_platform_data_v1_s),
	.vers_cntrl = ACA_DATAPATH_PLATFORM_DATA_VERS_V1,
	.pci_vendor_id = 0x8086,
	.pci_device_id = 0x09AA,
	.phy_addr = 0xB4000000,
	.phy_mem_size__byte = 0x800000,
};


static int dp_platform_data_release__sim(
	struct drv_datapath_platform_data_v1_s *p_pl_data,
	unsigned int pcie_if_num)
{
	unsigned char *p_pcie_addr_win = (unsigned char *)p_pl_data->virt_addr;

	p_pl_data->virt_addr = 0;
	if (p_pcie_addr_win)
		{dpos_vfree(p_pcie_addr_win);}

	return 0;
}

static int dp_platform_data_set__sim(
	struct drv_datapath_platform_data_v1_s *p_pl_data,
	unsigned int pcie_if_num)
{
	unsigned char *p_pcie_addr_win = NULL;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data = NULL;

	if (p_pl_data == NULL)
	{
		pr_err("DSL_DP(%s) - missing platform data\n", __func__);
		return -1;
	}
	if (p_pl_data->struct_size != sizeof(struct drv_datapath_platform_data_v1_s))
	{
		pr_err("DSL_DP(%s) - struct size missmatch, (struct_size=%d) != (sizeof=%d)\n",
			__func__, p_pl_data->struct_size,
			sizeof(struct drv_datapath_platform_data_v1_s));
		return -1;
	}

	/* allocate memory */
	if ((p_pcie_addr_win = vmalloc(p_pl_data->phy_mem_size__byte)) == NULL)
	{
		pr_err("DSL_DP(%s) - mem alloc failed (size = %0xX)\n",
			__func__, p_pl_data->phy_mem_size__byte);
		return -1;
	}

	pr_info("DSL_DP(%s) - Platform Data: %s\n", __func__, ACA_DATAPATH_PLATFORM_DRV_NAME);
	pr_info("\tstruct_size=%d, pci_vendor_id=0x%X, pci_device_id=0x%X\n",
		p_pl_data->struct_size, p_pl_data->pci_vendor_id, p_pl_data->pci_device_id);
	pr_info("\tphy_addr=0x%08X, phy_mem_size__byte=0x%X, virt_addr=0x%08X\n",
		p_pl_data->phy_addr, p_pl_data->phy_mem_size__byte, (unsigned int)p_pcie_addr_win);

	p_if_data = &g_drv_dsl_dp_pcie_ep_if_data[pcie_if_num];
	p_if_data->vers_cntrl = p_pl_data->vers_cntrl;
	p_if_data->pci_vendor_id = p_pl_data->pci_vendor_id;
	p_if_data->pci_device_id = p_pl_data->pci_device_id;
	p_if_data->phy_mem_size__byte = p_pl_data->phy_mem_size__byte;
	DSL_DP_PCIE_PHY_ADDR_P_SET(p_if_data, NULL);
	DSL_DP_PCIE_PHY_ADDR_LOW_SET(p_if_data, p_pl_data->phy_addr);
	DSL_DP_PCIE_VIRT_ADDR_P_SET(p_if_data, p_pcie_addr_win);
	p_if_data->use_cnt = 0;
	p_if_data->ctrl_flags =
		(DSL_DP_PCIE_IF_DATA_CNTRL__VALID | DSL_DP_SETUP_CNTRL_SIMULATON);

#	if (DRV_DSL_DP_PLATFORM_DATA_VERSION_SUPPORTED & DRV_DSL_DP_PLATFORM_DATA_HAVE_V1)
	p_if_data->pcie_cb_fct_v0.f_aca_umt_msg_addr_get = p_pl_data->pcie_ep_cb.f_aca_umt_msg_addr_get;
	p_if_data->pcie_cb_fct_v0.f_cb_reg_rd_mod_wr__osccfg = p_pl_data->pcie_ep_cb.f_cb_reg_rd_mod_wr__osccfg;
#	else
#		error "VRX618 Datapath simulation: Platform device data version 1 required"
#	endif
	return 0;
}

/*
   - take over platform device data
   - setup datapath (simulation)
*/
static int dp_probe__sim(
	struct drv_datapath_platform_data_v1_s *p_pl_data)
{
	int retval = 0;
	unsigned int dev_num = DSL_DP_DEF_DEV_NUM, cfg_state = startup_state;
	unsigned int pcie_if_num = DSL_DP_DEF_PCI_IF;
	unsigned int ep_id = DSL_DP_DEF_EP_ID;

	DSL_DP_FCT_TRACE;

	DSL_DP_DEV_NUM_CHECK_EXIT(dev_num);
	DSL_DP_PCI_IF_NUM_CHECK_EXIT(pcie_if_num);
	DSL_DP_EP_ID_CHECK_EXIT(ep_id);

	if ((retval = dp_platform_data_set__sim(p_pl_data, pcie_if_num)) != 0)
		{return retval;}

	/* setup device config - dev_num, pcie_if_num, ep_id */
	if ((retval = drv_dsl_dp_init__dev_cfg(dev_num, pcie_if_num, ep_id,
			(enum dsl_dp_fcs_mode_e)DSL_DP_GLOBAL_CFG_FCS_SWITCH))) != 0)
		{return retval;}

	if ((retval = drv_dsl_dp_cfg_startup(dev_num, pcie_if_num, cfg_state,
			(enum dsl_dp_tc_mode_e)DSL_DP_GLOBAL_CFG_DEF_TC_MODE)) != 0)
	{
		pr_err("DSL_DP(%s) - datapath startup failed (SIM)\n", __func__);
		(void)dp_platform_data_release__sim(p_pl_data, pcie_if_num);
		return retval;
	}

	return retval;
}

#endif	/* #if (DRV_DSL_DP_SUPPORT_SIM_ACC == 1) */


#if defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V0) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V0 == 1)
static int dp_platform_data_get_v0(
	struct drv_datapath_platform_data_s *p_pl_data,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
#if (DRV_DSL_DP_PLATFORM_DATA_VERSION_USED && DRV_DSL_DP_PLATFORM_DATA_HAVE_V0)
	pr_info("DSL_DP(%s) - Platform Data (Vers V0): %s\n",
		__func__, ACA_DATAPATH_PLATFORM_DRV_NAME);
	pr_info("\tstruct_size=%d, vers_cntrl=0x--\n",
		p_pl_data->struct_size);
	pr_info("\tpci_vendor_id=0x%X, pci_device_id=0x%X\n",
		p_pl_data->pci_vendor_id, p_pl_data->pci_device_id);
	pr_info("\tphy_addr=0x%08X, phy_mem_size__byte=0x%X, virt_addr=0x%08X\n",
		p_pl_data->phy_addr, p_pl_data->phy_mem_size__byte, p_pl_data->virt_addr);

	if ((p_pl_data->phy_addr == 0) || (p_pl_data->phy_mem_size__byte == 0) ||
	    (p_pl_data->virt_addr == 0))
	{
		pr_err("DSL_DP(%s) - device not visible "
			"(phy_addr=0x%08X, phy_mem_size__byte=%d, virt_addr=0x%08X)\n",
			__func__, p_pl_data->phy_addr, p_pl_data->phy_mem_size__byte,
			p_pl_data->virt_addr);
		return -1;
	}

	p_if_data->vers_cntrl = ACA_DATAPATH_PLATFORM_DATA_VERS_V0;
	p_if_data->pci_vendor_id = p_pl_data->pci_vendor_id;
	p_if_data->pci_device_id = p_pl_data->pci_device_id;
	p_if_data->phy_mem_size__byte = p_pl_data->phy_mem_size__byte;
	DSL_DP_PCIE_PHY_ADDR_P_SET(p_if_data, NULL);
	DSL_DP_PCIE_PHY_ADDR_LOW_SET(p_if_data, p_pl_data->phy_addr);
	DSL_DP_PCIE_VIRT_ADDR_P_SET(p_if_data, NULL);
	DSL_DP_PCIE_VIRT_ADDR_LOW_SET(p_if_data, p_pl_data->virt_addr);
	p_if_data->pcie_cb_fct_v0.f_aca_umt_msg_addr_get = p_pl_data->ep_cb.f_aca_umt_msg_addr_get;
	p_if_data->pcie_cb_fct_v0.f_cb_reg_rd_mod_wr__osccfg = NULL;

	p_if_data->use_cnt = 0;
	p_if_data->ctrl_flags = DSL_DP_PCIE_IF_DATA_CNTRL__VALID;

	return 0;
#else
	pr_err("DSL_DP(%s) - platform data v0 not compiled in\n", __func__);

	return -1;
#endif
}
#endif /* #if defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V0) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V0 == 1) */


#if defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V1) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V1 == 1)
static int dp_platform_data_get_v1(
	struct drv_datapath_platform_data_v1_s *p_pl_data,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
#if (DRV_DSL_DP_PLATFORM_DATA_VERSION_USED && DRV_DSL_DP_PLATFORM_DATA_HAVE_V1)
	pr_info("DSL_DP(%s) - Platform Data (Vers V1): %s\n",
		__func__, ACA_DATAPATH_PLATFORM_DRV_NAME);
	pr_info("\tstruct_size=%d, vers_cntrl=0x%XX\n",
		p_pl_data->struct_size, p_pl_data->vers_cntrl);
	pr_info("\tpci_vendor_id=0x%X, pci_device_id=0x%X\n",
		p_pl_data->pci_vendor_id, p_pl_data->pci_device_id);
	pr_info("\tphy_addr=0x%08X, phy_mem_size__byte=0x%X, virt_addr=0x%08X\n",
		p_pl_data->phy_addr, p_pl_data->phy_mem_size__byte, p_pl_data->virt_addr);

	if ((p_pl_data->vers_cntrl & ACA_DATAPATH_PLATFORM_DATA_VERS_MASK) !=
		ACA_DATAPATH_PLATFORM_DATA_VERS_V1)
	{
		pr_err("DSL_DP(%s) - version V1 missmatch (vers_cntrl=0x%08X)\n",
			__func__, p_pl_data->vers_cntrl);
		return -1;
	}
	if ((p_pl_data->phy_addr == 0) || (p_pl_data->phy_mem_size__byte == 0) ||
	    (p_pl_data->virt_addr == 0))
	{
		pr_err("DSL_DP(%s) - device not visible "
			"(phy_addr=0x%08X, phy_mem_size__byte=%d, virt_addr=0x%08X)\n",
			__func__, p_pl_data->phy_addr, p_pl_data->phy_mem_size__byte,
			p_pl_data->virt_addr);
		return -1;
	}

	p_if_data->vers_cntrl = p_pl_data->vers_cntrl;
	p_if_data->pci_vendor_id = p_pl_data->pci_vendor_id;
	p_if_data->pci_device_id = p_pl_data->pci_device_id;
	p_if_data->phy_mem_size__byte = p_pl_data->phy_mem_size__byte;
	DSL_DP_PCIE_PHY_ADDR_P_SET(p_if_data, NULL);
	DSL_DP_PCIE_PHY_ADDR_LOW_SET(p_if_data, p_pl_data->phy_addr);
	DSL_DP_PCIE_VIRT_ADDR_P_SET(p_if_data, NULL);
	DSL_DP_PCIE_VIRT_ADDR_LOW_SET(p_if_data, p_pl_data->virt_addr);
	p_if_data->pcie_cb_fct_v0.f_aca_umt_msg_addr_get = p_pl_data->pcie_ep_cb.f_aca_umt_msg_addr_get;
	p_if_data->pcie_cb_fct_v0.f_cb_reg_rd_mod_wr__osccfg = p_pl_data->pcie_ep_cb.f_cb_reg_rd_mod_wr__osccfg;

	p_if_data->use_cnt = 0;
	p_if_data->ctrl_flags = DSL_DP_PCIE_IF_DATA_CNTRL__VALID;

	return 0;
#else
	pr_err("DSL_DP(%s) - platform data v1 not compiled in\n", __func__);

	return -1;
#endif
}
#endif /* #if defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V1) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V1 == 1) */


#if (defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V2) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V2 == 1)) || \
    (defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V3) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V3 == 1))

#if (DRV_DSL_DP_PLATFORM_DATA_HAVE_V2_V3)

static unsigned int dp_dp2pcie_cfg_state(
	enum dsl_dp_cfg_state_e e_dp_cfg_state)
{
#if defined(DSL_GFAST_PCIEP_CB_CFG_STATE_INIT) && (DSL_GFAST_PCIEP_CB_CFG_STATE_INIT == 0)

	unsigned int pcie_cfg_state = DSL_GFAST_PCIEP_CB_CFG_STATE_INIT;

	switch (e_dp_cfg_state)
	{
	case e_cfg_state_init:
		pcie_cfg_state = DSL_GFAST_PCIEP_CB_CFG_STATE_INIT;
		break;
	case e_cfg_state_const:
		pcie_cfg_state = DSL_GFAST_PCIEP_CB_CFG_STATE_CONST;
		break;
	case e_cfg_state_dynamic:
		pcie_cfg_state = DSL_GFAST_PCIEP_CB_CFG_STATE_DYNAMIC;
		break;
	case e_cfg_state_write:
		pcie_cfg_state = DSL_GFAST_PCIEP_CB_CFG_STATE_WRITE;
		break;
	case e_cfg_state_dev_start:
		pcie_cfg_state = DSL_GFAST_PCIEP_CB_CFG_STATE_DEV_START;
		break;
	case e_cfg_state_dev_run:
		pcie_cfg_state = DSL_GFAST_PCIEP_CB_CFG_STATE_DEV_RUN;
		break;
	case e_cfg_state_dev_fail:
		pcie_cfg_state = DSL_GFAST_PCIEP_CB_CFG_STATE_FAIL;
		break;
	default:
		break;
	}
	return pcie_cfg_state;
#else
	return (unsigned int)e_dp_cfg_state;
#endif
}

static enum dsl_dp_cfg_state_e dp_pcie2dp_cfg_state(
	unsigned int pcie_cfg_state)
{
#if defined(DSL_GFAST_PCIEP_CB_CFG_STATE_INIT) && (DSL_GFAST_PCIEP_CB_CFG_STATE_INIT == 0)
	enum dsl_dp_cfg_state_e e_dp_cfg_state = e_cfg_state_init;

	switch (pcie_cfg_state)
	{
	case DSL_GFAST_PCIEP_CB_CFG_STATE_INIT:
		e_dp_cfg_state = e_cfg_state_init;
		break;
	case DSL_GFAST_PCIEP_CB_CFG_STATE_CONST:
		e_dp_cfg_state = e_cfg_state_const;
		break;
	case DSL_GFAST_PCIEP_CB_CFG_STATE_DYNAMIC:
		e_dp_cfg_state = e_cfg_state_dynamic;
		break;
	case DSL_GFAST_PCIEP_CB_CFG_STATE_WRITE:
		e_dp_cfg_state = e_cfg_state_write;
		break;
	case DSL_GFAST_PCIEP_CB_CFG_STATE_DEV_START:
		e_dp_cfg_state = e_cfg_state_dev_start;
		break;
	case DSL_GFAST_PCIEP_CB_CFG_STATE_DEV_RUN:
		e_dp_cfg_state = e_cfg_state_dev_run;
		break;
	case DSL_GFAST_PCIEP_CB_CFG_STATE_FAIL:
		e_dp_cfg_state = e_cfg_state_dev_fail;
		break;
	default:
		break;
	}

	return e_dp_cfg_state;
#else
	return (enum dsl_dp_cfg_state_e)pcie_cfg_state;
#endif
}

static unsigned int dp_dp2pcie_tc_mode(
	enum dsl_dp_tc_mode_e e_dp_tc_mode)
{
#if defined(DSL_GFAST_PCIEP_CB_HAVE_TC_MODE) && (DSL_GFAST_PCIEP_CB_HAVE_TC_MODE == 1)
	unsigned int pcie_tc_mode = DSL_GFAST_PCIEP_CB_TC_MODE_NONE;

	switch (e_dp_tc_mode)
	{
	case e_tc_mode_none:
		pcie_tc_mode = DSL_GFAST_PCIEP_CB_TC_MODE_NONE;
		break;
	case e_tc_mode_ptm:
		pcie_tc_mode = DSL_GFAST_PCIEP_CB_TC_MODE_PTM;
		break;
	case e_tc_mode_ptm_bnd:
		pcie_tc_mode = DSL_GFAST_PCIEP_CB_TC_MODE_PTM_BND;
		break;
	case e_tc_mode_atm:
		pcie_tc_mode = DSL_GFAST_PCIEP_CB_TC_MODE_ATM;
		break;
	default:
		break;
	}
	return pcie_tc_mode;
#else
	return (unsigned int)e_dp_tc_mode;
#endif	/* #if defined(DSL_GFAST_PCIEP_CB_HAVE_TC_MODE) && (DSL_GFAST_PCIEP_CB_HAVE_TC_MODE == 1) */
}

static enum dsl_dp_tc_mode_e dp_pcie2dp_tc_mode(
	unsigned int pcie_tc_mode)
{
#if defined(DSL_GFAST_PCIEP_CB_HAVE_TC_MODE) && (DSL_GFAST_PCIEP_CB_HAVE_TC_MODE == 1)
	enum dsl_dp_tc_mode_e e_dp_tc_mode = e_tc_mode_none;

	switch (pcie_tc_mode)
	{
	case DSL_GFAST_PCIEP_CB_TC_MODE_NONE:
		e_dp_tc_mode = e_tc_mode_none;
		break;
	case DSL_GFAST_PCIEP_CB_TC_MODE_PTM:
		e_dp_tc_mode = e_tc_mode_ptm;
		break;
	case DSL_GFAST_PCIEP_CB_TC_MODE_PTM_BND:
		e_dp_tc_mode = e_tc_mode_ptm_bnd;
		break;
	case DSL_GFAST_PCIEP_CB_TC_MODE_ATM:
		e_dp_tc_mode = e_tc_mode_atm;
		break;
	default:
		break;
	}
	return pcie_tc_mode;
#else
	if ((pcie_tc_mode >= DSL_DP_TC_MODE_FIRST) && (pcie_tc_mode <= DSL_DP_TC_MODE_LAST))
		{return (enum dsl_dp_cfg_state_e)pcie_tc_mode;}
	else
		{return e_tc_mode_none;}
#endif	/* #if defined(DSL_GFAST_PCIEP_CB_HAVE_TC_MODE) && (DSL_GFAST_PCIEP_CB_HAVE_TC_MODE == 1) */
}

#if defined(DSL_GFAST_DP_OP_FCS_CFG_SET)
static unsigned int dp_dp2pcie_fcs_mode(
	enum dsl_dp_fcs_mode_e e_dp_fcs_mode)
{
	unsigned int pcie_fcs_mode = DSL_GFAST_PCIEP_CB_FCS_OFF;

	switch (e_dp_fcs_mode)
	{
	case e_fcs_off:
		pcie_fcs_mode = DSL_GFAST_PCIEP_CB_FCS_OFF;
		break;
	case e_fcs_on:
		pcie_fcs_mode = DSL_GFAST_PCIEP_CB_FCS_ON;
		break;
	default:
		break;
	}
	return pcie_fcs_mode;
}

static enum dsl_dp_fcs_mode_e dp_pcie2dp_fcs_mode(
	unsigned int pcie_fcs_mode)
{
	enum dsl_dp_tc_mode_e e_dp_fcs_mode = e_tc_mode_none;

	switch (pcie_fcs_mode)
	{
	case DSL_GFAST_PCIEP_CB_FCS_OFF:
		e_dp_fcs_mode = e_fcs_off;
		break;
	case DSL_GFAST_PCIEP_CB_FCS_ON:
		e_dp_fcs_mode = e_fcs_on;
		break;
	default:
		break;
	}
	return e_dp_fcs_mode;
}
#endif	/* #if defined(DSL_GFAST_DP_OP_FCS_CFG_SET) */

static int dp_fct_cb_dp_op(
	int pcie_if_num, unsigned int lock_cntrl,
	void *p_cb_op_data)
{
	int retval = 0;
	unsigned int op_cmd_id, op_data_size;
	struct dsl_gfast_dp_op_hdr_s *p_dp_data = p_cb_op_data;

	DSL_DP_FCT_TRACE;

	if (!p_dp_data)
		{return -1;}

	op_cmd_id = DSL_GFAST_DP_OP_DATA_FCT_ID_GET(p_dp_data);
	op_data_size = DSL_GFAST_DP_OP_DATA_SIZE_GET(p_dp_data);

#	if defined(SUPPORT_DRR_FEATURE) && (SUPPORT_DRR_FEATURE == 1)
#	if defined(SUPPORT_DRR_IDC_FEATURE) && (SUPPORT_DRR_IDC_FEATURE == 1)
	/**
	 * Entry point for DRR Add-on because
	 * callback numbers starts with value 0x0101 */
	if (DSL_GFAST_DRR_CHECK_BIT(op_cmd_id))
	{
		retval = drr_fct_cb_drr_op(p_cb_op_data);
		return retval;
	}
#	endif
#	endif

	switch (op_cmd_id)
	{
#	if defined(DSL_GFAST_DP_OP_CFG_STATE_GET)
	case DSL_GFAST_DP_OP_CFG_STATE_GET:
	{
		enum dsl_dp_cfg_state_e e_dp_cfg_state = e_cfg_state_init;
		enum dsl_dp_tc_mode_e e_dp_tc_mode = e_tc_mode_none;
		struct dsl_gfast_dp_op_cfg_state_s *p_cfg_state = p_cb_op_data;

#		if (DSL_DP_SUPPORT_FCT_TRACE == 1)
		if (DSL_DP_SETUP_CNTRL_FCT_TRACE_ISSET)
			{pr_info("==> DSL_DP: %s() - DSL_GFAST_DP_OP_CFG_STATE_GET(0x%X), size=%d (%d)\n",
			__func__, op_cmd_id, op_data_size, sizeof(struct dsl_gfast_dp_op_cfg_state_s));}
#		endif

		if (op_data_size != sizeof(struct dsl_gfast_dp_op_cfg_state_s))
			{return -1;}

		retval = drv_dsl_dp_shared_cfg_state(
			pcie_if_num, lock_cntrl, 0 /* get */,
			&e_dp_cfg_state, &e_dp_tc_mode);
		p_cfg_state->cfg_state = dp_dp2pcie_cfg_state(e_dp_cfg_state);
#		if defined(DSL_GFAST_PCIEP_CB_HAVE_TC_MODE) && (DSL_GFAST_PCIEP_CB_HAVE_TC_MODE == 1)
		p_cfg_state->tc_mode = dp_dp2pcie_tc_mode(e_dp_tc_mode);
#		endif
	}
	break;
#	endif
#	if defined(DSL_GFAST_DP_OP_CFG_STATE_SET)
	case DSL_GFAST_DP_OP_CFG_STATE_SET:
	{
		enum dsl_dp_cfg_state_e e_dp_cfg_state;
		enum dsl_dp_tc_mode_e e_dp_tc_mode;
		struct dsl_gfast_dp_op_cfg_state_s *p_cfg_state = p_cb_op_data;

		if (op_data_size != sizeof(struct dsl_gfast_dp_op_cfg_state_s))
			{return -1;}

		e_dp_cfg_state = dp_pcie2dp_cfg_state(p_cfg_state->cfg_state);
#		if defined(DSL_GFAST_PCIEP_CB_HAVE_TC_MODE) && (DSL_GFAST_PCIEP_CB_HAVE_TC_MODE == 1)
		e_dp_tc_mode = dp_pcie2dp_tc_mode(p_cfg_state->tc_mode);
#		else
		e_dp_tc_mode = (enum dsl_dp_tc_mode_e)DSL_DP_GLOBAL_CFG_DEF_TC_MODE;
#		endif
		if (e_dp_tc_mode == e_tc_mode_none)
			{e_dp_tc_mode = (enum dsl_dp_tc_mode_e)DSL_DP_GLOBAL_CFG_DEF_TC_MODE;}
		retval = drv_dsl_dp_shared_cfg_state(
			pcie_if_num, lock_cntrl, 1 /* set */,
			&e_dp_cfg_state, &e_dp_tc_mode);
		p_cfg_state->cfg_state = dp_dp2pcie_cfg_state(e_dp_cfg_state);
#		if defined(DSL_GFAST_PCIEP_CB_HAVE_TC_MODE) && (DSL_GFAST_PCIEP_CB_HAVE_TC_MODE == 1)
		p_cfg_state->tc_mode = dp_dp2pcie_tc_mode(e_dp_tc_mode);
#		endif
	}
	break;
#	endif

#	if defined(DSL_GFAST_DP_OP_SHOWTIME_CFG_GET)
	case DSL_GFAST_DP_OP_SHOWTIME_CFG_GET:
	{
		struct dsl_gfast_dp_op_showtime_cfg_s *p_st_cfg = p_cb_op_data;

		if (op_data_size != sizeof(struct dsl_gfast_dp_op_showtime_cfg_s))
			{return -1;}
		retval = drv_dsl_dp_shared_line_showtime_cfg(
			pcie_if_num, p_st_cfg->line_num, lock_cntrl,
			0 /* get */, &p_st_cfg->st_state);
	}
	break;
#	endif
#	if defined(DSL_GFAST_DP_OP_SHOWTIME_CFG_SET)
	case DSL_GFAST_DP_OP_SHOWTIME_CFG_SET:
	{
		struct dsl_gfast_dp_op_showtime_cfg_s *p_st_cfg = p_cb_op_data;

		if (op_data_size != sizeof(struct dsl_gfast_dp_op_showtime_cfg_s))
			{return -1;}
		retval = drv_dsl_dp_shared_line_showtime_cfg(
			pcie_if_num, p_st_cfg->line_num, lock_cntrl,
			1 /* set */, &p_st_cfg->st_state);
	}
	break;
#	endif

#	if defined(DSL_GFAST_DP_OP_HIF_ACT_CNT_GET)
	case DSL_GFAST_DP_OP_HIF_ACT_CNT_GET:
	{
		struct dsl_gfast_dp_op_hif_act_cnt_s *p_hif_act_cnt = p_cb_op_data;
		unsigned int dev_counter[DSL_DP_ACA_NUM_ACT_CNT] = {0, 0, 0, 0, 0};

		if (op_data_size != sizeof(struct dsl_gfast_dp_op_hif_act_cnt_s))
			{return -1;}

		retval = drv_dsl_dp_shared_act_cnt_get(
			pcie_if_num, DSL_DP_ACA_NUM_ACT_CNT, dev_counter);
		if (!retval)
		{
			/* take over counter */
			p_hif_act_cnt->total_act_cnt = dev_counter[DSL_DP_ACA_ACT_TOTAL_CNT_IDX];
			p_hif_act_cnt->txin_act_cnt = dev_counter[DSL_DP_ACA_ACT_TXIN_CNT_IDX];
			p_hif_act_cnt->txout_act_cnt = dev_counter[DSL_DP_ACA_ACT_TXOUT_CNT_IDX];
			p_hif_act_cnt->rxin_act_cnt = dev_counter[DSL_DP_ACA_ACT_RXIN_CNT_IDX];
			p_hif_act_cnt->rxout_act_cnt = dev_counter[DSL_DP_ACA_ACT_RXOUT_CNT_IDX];
		}
	}
	break;
#	endif

#	if defined(DSL_GFAST_DP_OP_HIF_HD_CNT_GET)
	case DSL_GFAST_DP_OP_HIF_HD_CNT_GET:
	{
		struct dsl_gfast_dp_op_hif_hd_cnt_s *p_hif_hd_cnt = p_cb_op_data;
		unsigned int dev_counter[DSL_DP_ACA_NUM_HD_CNT] = {0, 0, 0, 0};

		if (op_data_size != sizeof(struct dsl_gfast_dp_op_hif_hd_cnt_s))
			{return -1;}

		retval = drv_dsl_dp_shared_hd_cnt_get(
			pcie_if_num, DSL_DP_ACA_NUM_HD_CNT, dev_counter);
		if (!retval)
		{
			/* take over counter */
			p_hif_hd_cnt->txin_hd_cnt = dev_counter[DSL_DP_ACA_HD_TXIN_CNT_IDX];
			p_hif_hd_cnt->txout_hd_cnt = dev_counter[DSL_DP_ACA_HD_TXOUT_CNT_IDX];
			p_hif_hd_cnt->rxin_hd_cnt = dev_counter[DSL_DP_ACA_HD_RXIN_CNT_IDX];
			p_hif_hd_cnt->rxout_hd_cnt = dev_counter[DSL_DP_ACA_HD_RXOUT_CNT_IDX];
		}
	}
	break;
#	endif

#	if defined(DSL_GFAST_DP_OP_TRAFFIC_CNTRL)
	case DSL_GFAST_DP_OP_TRAFFIC_CNTRL:
	{
		struct dsl_gfast_dp_op_traffic_ctrl_s *p_traffic_ctrl = p_cb_op_data;
		unsigned int lost_counter[DSL_DP_ACA_NUM_LOST_CNT] = {0, 0};

		if (op_data_size != sizeof(struct dsl_gfast_dp_op_traffic_ctrl_s))
			{return -1;}

		retval = drv_dsl_dp_shared_traffic_cntrl(pcie_if_num,
			p_traffic_ctrl->op_mask, p_traffic_ctrl->timeout_ms,
			DSL_DP_ACA_NUM_LOST_CNT, lost_counter);
		if (!retval)
		{
			p_traffic_ctrl->tx_buffer_lost = lost_counter[DSL_DP_ACA_LOST_TX_CNT_IDX];
			p_traffic_ctrl->rx_buffer_lost = lost_counter[DSL_DP_ACA_LOST_RX_CNT_IDX];
		}
	}
	break;
#	endif

#if defined(DSL_GFAST_PCIEP_CB_HAVE_TC_MODE) && (DSL_GFAST_PCIEP_CB_HAVE_TC_MODE == 1)
#	if defined(DSL_GFAST_DP_OP_TC_MODE_SWITCH)
	case DSL_GFAST_DP_OP_TC_MODE_SWITCH:
	{
		enum dsl_dp_cfg_state_e e_dp_tc_cfg_state;
		enum dsl_dp_tc_mode_e e_dp_tc_mode;
		struct dsl_gfast_dp_op_cfg_state_s *p_cfg_state = p_cb_op_data;

		if (op_data_size != sizeof(struct dsl_gfast_dp_op_cfg_state_s))
			{return -1;}

		e_dp_tc_mode = dp_pcie2dp_tc_mode(p_cfg_state->tc_mode);
		if (e_dp_tc_mode == e_tc_mode_none)
			{e_dp_tc_mode = (enum dsl_dp_tc_mode_e)DSL_DP_GLOBAL_CFG_DEF_TC_MODE;}
		retval = drv_dsl_dp_shared_tc_mode_switch(
			pcie_if_num, lock_cntrl,
			&e_dp_tc_cfg_state, &e_dp_tc_mode);
		p_cfg_state->cfg_state = dp_dp2pcie_cfg_state(e_dp_tc_cfg_state);
		p_cfg_state->tc_mode = dp_dp2pcie_tc_mode(e_dp_tc_mode);
	}
	break;
#	endif

#	if defined(DSL_GFAST_DP_OP_TC_CFG_STATE_GET)
	case DSL_GFAST_DP_OP_TC_CFG_STATE_GET:
	{
		enum dsl_dp_cfg_state_e e_dp_tc_cfg_state = e_cfg_state_init;
		enum dsl_dp_tc_mode_e e_dp_tc_mode = e_tc_mode_none;
		struct dsl_gfast_dp_op_cfg_state_s *p_cfg_state = p_cb_op_data;

		if (op_data_size != sizeof(struct dsl_gfast_dp_op_cfg_state_s))
			{return -1;}

		retval = drv_dsl_dp_shared_tc_cfg_state(
			pcie_if_num, lock_cntrl, 0 /* get */,
			&e_dp_tc_cfg_state, &e_dp_tc_mode);
		p_cfg_state->cfg_state = dp_dp2pcie_cfg_state(e_dp_tc_cfg_state);
		p_cfg_state->tc_mode = dp_dp2pcie_tc_mode(e_dp_tc_mode);
	}
	break;
#	endif


#	if defined(DSL_GFAST_DP_OP_TC_CFG_STATE_SET) && (DSL_GFAST_PCIEP_CB_HAVE_TC_MODE)
	case DSL_GFAST_DP_OP_TC_CFG_STATE_SET:
	{
		enum dsl_dp_cfg_state_e e_dp_tc_cfg_state;
		enum dsl_dp_tc_mode_e e_dp_tc_mode;
		struct dsl_gfast_dp_op_cfg_state_s *p_cfg_state = p_cb_op_data;

		if (op_data_size != sizeof(struct dsl_gfast_dp_op_cfg_state_s))
			{return -1;}

		e_dp_tc_cfg_state = dp_pcie2dp_cfg_state(p_cfg_state->cfg_state);
		e_dp_tc_mode = dp_pcie2dp_tc_mode(p_cfg_state->tc_mode);
		if (e_dp_tc_mode == e_tc_mode_none)
			{e_dp_tc_mode = (enum dsl_dp_tc_mode_e)DSL_DP_GLOBAL_CFG_DEF_TC_MODE;}
		retval = drv_dsl_dp_shared_tc_cfg_state(
			pcie_if_num, lock_cntrl, 1 /* set */,
			&e_dp_tc_cfg_state, &e_dp_tc_mode);
		p_cfg_state->cfg_state = dp_dp2pcie_cfg_state(e_dp_tc_cfg_state);
		p_cfg_state->tc_mode = dp_dp2pcie_tc_mode(e_dp_tc_mode);
	}
	break;
#	endif

#	if defined(DSL_GFAST_DP_OP_FCS_CFG_SET)
	case DSL_GFAST_DP_OP_FCS_CFG_SET:
	{
		enum dsl_dp_fcs_mode_e e_dp_fcs_mode;
		struct dsl_gfast_dp_op_fcs_cfg_s *p_fcs_cfg = p_cb_op_data;
		if (op_data_size != sizeof(struct dsl_gfast_dp_op_cfg_state_s))
			{return -1;}

		e_dp_fcs_mode = dp_pcie2dp_fcs_mode(p_fcs_cfg->fcs_mode);
		retval = drv_dsl_dp_shared_fcs_set(
			pcie_if_num, lock_cntrl,
			e_cfg_egress, &e_dp_fcs_mode);
		p_fcs_cfg->fcs_mode = dp_dp2pcie_fcs_mode(e_dp_fcs_mode);
	}
	break;
#	endif
#endif /* #if defined(DSL_GFAST_PCIEP_CB_HAVE_TC_MODE) && (DSL_GFAST_PCIEP_CB_HAVE_TC_MODE == 1) */

	default:
		/* ToDo: for backward compatibility - remove it with later version */
#		if defined(DSL_GFAST_DP_OP_ERR_UNKNOWN)
		retval = DSL_GFAST_DP_OP_ERR_UNKNOWN;
#		else
		retval = -1;
#		endif
	}

	return retval;
}

#endif /* #if (DRV_DSL_DP_PLATFORM_DATA_HAVE_V2_V3) */

#endif /* #if (defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V2) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V2 == 1)) || \
	      (defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V3) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V3 == 1)) */



#if (defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V2) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V2 == 1))

static int dp_platform_data_cb_set_v2(
	struct dsl_dp_pcie_ep_if_data_s *p_if_data,
	struct drv_datapath_platform_data_v2_s *p_data_v2)
{
#if (DRV_DSL_DP_PLATFORM_DATA_VERSION_USED && DRV_DSL_DP_PLATFORM_DATA_HAVE_V2)
	if (p_data_v2 != NULL)
	{
		/* keep register callback function (for unregistration) and register PMI global function */
		if (p_data_v2->pcie_ep_dp_cb_register.fct_dp_cb_register_dp_op)
		{
			p_if_data->pcie_register_cb_v1.f_register_cb_dp_operation =
				p_data_v2->pcie_ep_dp_cb_register.fct_dp_cb_register_dp_op;
			(void)p_if_data->pcie_register_cb_v1.f_register_cb_dp_operation(
				dp_fct_cb_dp_op);
		}
	}
	else
	{
		/* unregister datapath operation handler */
		if (p_if_data->pcie_register_cb_v1.f_register_cb_dp_operation)
		{
			(void)p_if_data->pcie_register_cb_v1.f_register_cb_dp_operation(NULL);
		}
	}

	return 0;
#else
	pr_info("PMI[--]: ERROR dp_platform_data_cb_set_v2 (v2), %s - platform data version V2 not compiled in\n",
		ACA_DATAPATH_PLATFORM_DRV_NAME);

	return -1;
#endif
}


static int dp_platform_data_get_v2(
	struct drv_datapath_platform_data_v2_s *p_pl_data,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
#if (DRV_DSL_DP_PLATFORM_DATA_VERSION_USED && DRV_DSL_DP_PLATFORM_DATA_HAVE_V2)
	pr_info("DSL_DP(%s) - Platform Data (Vers V2): %s\n",
		__func__, ACA_DATAPATH_PLATFORM_DRV_NAME);
	pr_info("\tstruct_size=%d, vers_cntrl=0x%XX\n",
		p_pl_data->struct_size, p_pl_data->vers_cntrl);
	pr_info("\tpci_vendor_id=0x%X, pci_device_id=0x%X\n",
		p_pl_data->pci_vendor_id, p_pl_data->pci_device_id);
	pr_info("\tphy_addr=0x%08X, phy_mem_size__byte=0x%X, virt_addr=0x%08X\n",
		p_pl_data->phy_addr, p_pl_data->phy_mem_size__byte, p_pl_data->virt_addr);

	if ((p_pl_data->vers_cntrl & ACA_DATAPATH_PLATFORM_DATA_VERS_MASK) !=
		ACA_DATAPATH_PLATFORM_DATA_VERS_V2)
	{
		pr_err("DSL_DP(%s) - version V2 missmatch (vers_cntrl=0x%08X)\n",
			__func__, p_pl_data->vers_cntrl);
		return -1;
	}
	if ((p_pl_data->phy_addr == 0) || (p_pl_data->phy_mem_size__byte == 0) ||
	    (p_pl_data->virt_addr == 0))
	{
		pr_err("DSL_DP(%s) - device not visible "
			"(phy_addr=0x%08X, phy_mem_size__byte=%d, virt_addr=0x%08X)\n",
			__func__, p_pl_data->phy_addr, p_pl_data->phy_mem_size__byte,
			p_pl_data->virt_addr);
		return -1;
	}

	p_if_data->vers_cntrl = p_pl_data->vers_cntrl;
	p_if_data->pci_vendor_id = p_pl_data->pci_vendor_id;
	p_if_data->pci_device_id = p_pl_data->pci_device_id;
	p_if_data->phy_mem_size__byte = p_pl_data->phy_mem_size__byte;
	DSL_DP_PCIE_PHY_ADDR_P_SET(p_if_data, NULL);
	DSL_DP_PCIE_PHY_ADDR_LOW_SET(p_if_data, p_pl_data->phy_addr);
	DSL_DP_PCIE_VIRT_ADDR_P_SET(p_if_data, NULL);
	DSL_DP_PCIE_VIRT_ADDR_LOW_SET(p_if_data, p_pl_data->virt_addr);

	(void)dp_platform_data_cb_set_v2(p_if_data, p_pl_data);
	if (p_pl_data->pcie_ep_cb.f_cb_dp_op)
		{p_if_data->pcie_cb_fct_v1.f_cb_pcie_dp_operation =
			p_pl_data->pcie_ep_cb.f_cb_dp_op;}
	if (p_pl_data->pcie_ep_cb.f_cb_pmi_op)
		{p_if_data->pcie_cb_fct_v1.f_cb_pcie_pmi_operation =
			p_pl_data->pcie_ep_cb.f_cb_pmi_op;}
	if (p_pl_data->pcie_ep_cb.f_aca_umt_msg_addr_get)
		{p_if_data->pcie_cb_fct_v1.f_cb_pcie_aca_umt_msg_addr_get =
			p_pl_data->pcie_ep_cb.f_aca_umt_msg_addr_get;}

	p_if_data->pcie_cb_fct_v1.f_cb_pcie_if_user_down = NULL;
	p_if_data->pcie_cb_fct_v1.f_cb_pcie_if_user_up = NULL;

	p_if_data->use_cnt = 0;
	p_if_data->ctrl_flags = DSL_DP_PCIE_IF_DATA_CNTRL__VALID;

	return 0;
#else
	pr_err("DSL_DP(%s) - platform data v1 not compiled in\n", __func__);

	return -1;
#endif
}
#endif	/* #if (defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V2) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V2 == 1)) */


#if (defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V3) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V3 == 1))

static int dp_platform_data_cb_set_v3(
	struct dsl_dp_pcie_ep_if_data_s *p_if_data,
	struct drv_datapath_platform_data_v3_s *p_data_v3)
{
#if (DRV_DSL_DP_PLATFORM_DATA_VERSION_USED && DRV_DSL_DP_PLATFORM_DATA_HAVE_V3)
	if (p_data_v3 != NULL)
	{
		/* keep register callback function (for unregistration) and register PMI global function */
		if (p_data_v3->pcie_ep_dp_cb_register.fct_dp_cb_register_dp_op)
		{
			p_if_data->pcie_register_cb_v1.f_register_cb_dp_operation =
				p_data_v3->pcie_ep_dp_cb_register.fct_dp_cb_register_dp_op;
			(void)p_if_data->pcie_register_cb_v1.f_register_cb_dp_operation(
				dp_fct_cb_dp_op);
		}
	}
	else
	{
		/* unregister datapath operation handler */
		if (p_if_data->pcie_register_cb_v1.f_register_cb_dp_operation)
		{
			(void)p_if_data->pcie_register_cb_v1.f_register_cb_dp_operation(NULL);
		}
	}

	return 0;
#else
	pr_info("PMI[--]: ERROR dp_platform_data_cb_set_v3 (v3), %s - platform data version V3 not compiled in\n",
		ACA_DATAPATH_PLATFORM_DRV_NAME);

	return -1;
#endif
}


static int dp_platform_data_get_v3(
	struct drv_datapath_platform_data_v3_s *p_pl_data,
	struct dsl_dp_pcie_ep_if_data_s *p_if_data)
{
#if (DRV_DSL_DP_PLATFORM_DATA_VERSION_USED && DRV_DSL_DP_PLATFORM_DATA_HAVE_V3)
	pr_info("DSL_DP(%s) - Platform Data (Vers V3): %s\n",
		__func__, ACA_DATAPATH_PLATFORM_DRV_NAME);
	pr_info("\tstruct_size=%d, vers_cntrl=0x%XX\n",
		p_pl_data->struct_size, p_pl_data->vers_cntrl);
	pr_info("\tpci_vendor_id=0x%X, pci_device_id=0x%X\n",
		p_pl_data->pci_vendor_id, p_pl_data->pci_device_id);
	pr_info("\tphy_addr=0x%pX, phy_mem_size__byte=0x%X, virt_addr=0x%pX\n",
		p_pl_data->p_phy_addr, p_pl_data->phy_mem_size__byte, p_pl_data->p_virt_addr);

	if ((p_pl_data->vers_cntrl & ACA_DATAPATH_PLATFORM_DATA_VERS_MASK) !=
		ACA_DATAPATH_PLATFORM_DATA_VERS_V3)
	{
		pr_err("DSL_DP(%s) - version V3 missmatch (vers_cntrl=0x%08X)\n",
			__func__, p_pl_data->vers_cntrl);
		return -1;
	}
	if ((p_pl_data->p_phy_addr == NULL) || (p_pl_data->phy_mem_size__byte == 0) ||
	    (p_pl_data->p_virt_addr == NULL))
	{
		pr_err("DSL_DP(%s) - device not visible "
			"(phy_addr=0x%pX, phy_mem_size__byte=%d, virt_addr=0x%pX)\n",
			__func__, p_pl_data->p_phy_addr, p_pl_data->phy_mem_size__byte,
			p_pl_data->p_virt_addr);
		return -1;
	}

	p_if_data->vers_cntrl = p_pl_data->vers_cntrl;
	p_if_data->pci_vendor_id = p_pl_data->pci_vendor_id;
	p_if_data->pci_device_id = p_pl_data->pci_device_id;
	p_if_data->phy_mem_size__byte = p_pl_data->phy_mem_size__byte;
	DSL_DP_PCIE_PHY_ADDR_P_SET(p_if_data, p_pl_data->p_phy_addr);
	DSL_DP_PCIE_VIRT_ADDR_P_SET(p_if_data, p_pl_data->p_virt_addr);

	(void)dp_platform_data_cb_set_v3(p_if_data, p_pl_data);

	if (p_pl_data->pcie_ep_cb.f_cb_dp_op)
		{p_if_data->pcie_cb_fct_v1.f_cb_pcie_dp_operation =
			p_pl_data->pcie_ep_cb.f_cb_dp_op;}
	if (p_pl_data->pcie_ep_cb.f_cb_pmi_op)
		{p_if_data->pcie_cb_fct_v1.f_cb_pcie_pmi_operation =
			p_pl_data->pcie_ep_cb.f_cb_pmi_op;}
	if (p_pl_data->pcie_ep_cb.f_aca_umt_msg_addr_get)
		{p_if_data->pcie_cb_fct_v1.f_cb_pcie_aca_umt_msg_addr_get =
			p_pl_data->pcie_ep_cb.f_aca_umt_msg_addr_get;}

	p_if_data->pcie_cb_fct_v1.f_cb_pcie_if_user_down = NULL;
	p_if_data->pcie_cb_fct_v1.f_cb_pcie_if_user_up = NULL;

	p_if_data->use_cnt = 0;
	p_if_data->ctrl_flags = DSL_DP_PCIE_IF_DATA_CNTRL__VALID;

	return 0;
#else
	pr_err("DSL_DP(%s) - platform data v3 not compiled in\n", __func__);

	return -1;
#endif
}
#endif	/* #if (defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V3) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V3 == 1)) */

static unsigned int dp_platform_data_vers_get(
	struct drv_datapath_platform_data_s *p_pl_data)
{
	unsigned int pl_vers = 9999;

	switch(p_pl_data->struct_size)
	{
#	if defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V0) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V0 == 1)
	case sizeof(struct drv_datapath_platform_data_s):
		pl_vers = ACA_DATAPATH_PLATFORM_DATA_VERS_V0;
		break;
#	endif
#	if defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V1) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V1 == 1)
	case sizeof(struct drv_datapath_platform_data_v1_s):
		pl_vers = ((struct drv_datapath_platform_data_v1_s *)p_pl_data)->vers_cntrl &
				ACA_DATAPATH_PLATFORM_DATA_VERS_MASK;
		break;
#	endif

	default:
#		if defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V2) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V2 == 1)
		if (p_pl_data->struct_size == sizeof(struct drv_datapath_platform_data_v2_s))
		{
			pl_vers = ((struct drv_datapath_platform_data_v2_s *)p_pl_data)->vers_cntrl &
				ACA_DATAPATH_PLATFORM_DATA_VERS_MASK;
			break;
		}
#		endif
#		if defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V3) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V3 == 1)
		if (p_pl_data->struct_size == sizeof(struct drv_datapath_platform_data_v3_s))
		{
			pl_vers = ((struct drv_datapath_platform_data_v3_s *)p_pl_data)->vers_cntrl &
				ACA_DATAPATH_PLATFORM_DATA_VERS_MASK;
			break;
		}
#		endif

		break;
	}

	return pl_vers;
}


static int dp_platform_data_get(
	struct drv_datapath_platform_data_s *p_pl_data,
	unsigned int pcie_if_num)
{
	int retval = -1;
	unsigned int pl_vers;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num);

	if (p_pl_data == NULL)
	{
		pr_err("DSL_DP(%s) - missing platform data\n", __func__);
		return -1;
	}

	if (p_if_data == NULL)
	{
		pr_err("DSL_DP(%s) - invalid PCIe IF num (=%d)\n", __func__, pcie_if_num);
		return -1;
	}


	switch ((pl_vers = dp_platform_data_vers_get(p_pl_data)))
	{
#	if defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V0) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V0 == 1)
	case ACA_DATAPATH_PLATFORM_DATA_VERS_V0:
		retval = dp_platform_data_get_v0(
			(struct drv_datapath_platform_data_s *)p_pl_data, p_if_data);
		break;
#	endif
#	if defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V1) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V1 == 1)
	case ACA_DATAPATH_PLATFORM_DATA_VERS_V1:
		retval = dp_platform_data_get_v1(
			(struct drv_datapath_platform_data_v1_s *)p_pl_data, p_if_data);
		break;
#	endif
#	if defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V2) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V2 == 1)
	case ACA_DATAPATH_PLATFORM_DATA_VERS_V2:
		retval = dp_platform_data_get_v2(
			(struct drv_datapath_platform_data_v2_s *)p_pl_data, p_if_data);
		break;
#	endif
#	if defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V3) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V3 == 1)
	case ACA_DATAPATH_PLATFORM_DATA_VERS_V3:
		retval = dp_platform_data_get_v3(
			(struct drv_datapath_platform_data_v3_s *)p_pl_data, p_if_data);
		break;
#	endif
	default:
		pr_err("DSL_DP(%s) - struct size missmatch, struct_size=%d, version=%d\n",
			__func__, p_pl_data->struct_size, 9999);
		return -1;
	}

	return retval;
}

static int dp_platform_data_reset(
	unsigned int pcie_if_num)
{
	struct dsl_dp_pcie_ep_if_data_s *p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(pcie_if_num);

	if (p_if_data == NULL)
	{
		pr_err("DSL_DP(%s) - invalid PCIe IF num (=%d)\n", __func__, pcie_if_num);
		return -1;
	}
	if (p_if_data->use_cnt)
		{pr_info("DSL_DP(%s) - in use (use_cnt=%d)\n", __func__, p_if_data->use_cnt);}

	p_if_data->ctrl_flags &= ~(DSL_DP_PCIE_IF_DATA_CNTRL__VALID);

	return 0;
}

/*
   - take over platform device data
   - setup datapath emulation
*/
static int dp_probe(
	struct platform_device *p_pl_dev)
{
	int retval = 0;
	unsigned int dev_num = DSL_DP_DEF_DEV_NUM, cfg_state = startup_state;
	unsigned int pcie_if_num = DSL_DP_DEF_PCI_IF;
	unsigned int ep_id = DSL_DP_DEF_EP_ID;

	if (p_pl_dev == NULL)
	{
		pr_err("DSL_DP(%s) - missing device data\n", __func__);
		return -1;
	}

	DSL_DP_DEV_NUM_CHECK_EXIT(dev_num);
	DSL_DP_PCI_IF_NUM_CHECK_EXIT(pcie_if_num);
	DSL_DP_EP_ID_CHECK_EXIT(ep_id);

	if ((retval = dp_platform_data_get(
			p_pl_dev->dev.platform_data, pcie_if_num)) != 0)
		{return retval;}

	/* setup device config - dev_num, pcie_if_num, ep_id */
	if ((retval = drv_dsl_dp_init__dev_cfg(dev_num, pcie_if_num, ep_id,
			(enum dsl_dp_fcs_mode_e)DSL_DP_GLOBAL_CFG_FCS_SWITCH)) != 0)
		{return retval;}

	if ((retval = drv_dsl_dp_cfg_startup(dev_num, pcie_if_num, cfg_state,
			(enum dsl_dp_tc_mode_e)DSL_DP_GLOBAL_CFG_DEF_TC_MODE)) != 0)
	{
		pr_err("DSL_DP(%s) - datapath startup failed\n", __func__);
		return retval;
	}

	return retval;
}

static int dp_remove(
	struct platform_device *p_pl_dev)
{
	int retval = 0, tmp;
	unsigned int pcie_if_num = DSL_DP_DEF_PCI_IF;

	if (p_pl_dev == NULL)
	{
		pr_err("DSL_DP(%s) - missing device data\n", __func__);
		return -1;
	}

	if ((tmp = drv_dsl_dp_cfg_shutdown_all_devs()) != 0)
		{pr_err("DSL_DP(%s) - datapath shutdown devs failed\n", __func__);}
	retval = retval ? retval : tmp;

	if ((tmp = dp_platform_data_reset(pcie_if_num)) != 0)
		{pr_err("DSL_DP(%s) - PCIe IF reset failed\n", __func__);}
	retval = retval ? retval : tmp;

	return retval;
}


static struct platform_driver platform_driver_dp = {
	.probe = dp_probe,
	.remove = dp_remove,
	.driver = {
		.name = ACA_DATAPATH_PLATFORM_DRV_NAME,
		.owner = THIS_MODULE,
	},
};

/* take over driver config from install (insmod)
*/
static void dp_glb_drv_cfg_setup(void)
{
	enum dsl_dp_tc_mode_e e_tc_mode;
	enum dsl_dp_fcs_mode_e e_fcs_mode;

	if (setup_cntrl != 0)
		{DSL_DP_GLOBAL_CFG_SETUP_CNTRL =
			(unsigned long)(setup_cntrl & DSL_DP_SETUP_CNTRL_ALL);}
	if (umt_period != 0)
		{DSL_DP_GLOBAL_CFG_UMT_PERIOD = (unsigned long)umt_period;}
	if (fw_if_addr != 0)
		{DSL_DP_GLOBAL_CFG_ACA_FW_IF_LOC = fw_if_addr;}
	if ((start_mask & ACA_DIR_MASK_ALL_EN) != 0)
		{DSL_DP_GLOBAL_CFG_ACA_START_SEL =
			(unsigned long)(start_mask & ACA_DIR_MASK_ALL_EN);}

	if (fcs_switch != -1)
		{e_fcs_mode = (enum dsl_dp_fcs_mode_e)DSL_DP_DEV_FCS_MODE_VALIDATE((int)fcs_switch);}
	else
		{e_fcs_mode = (enum dsl_dp_fcs_mode_e)DSL_DP_GLOBAL_CFG_FCS_SWITCH;}

	DSL_DP_GLOBAL_CFG_FCS_SWITCH = e_fcs_mode;

	if (tc_mode != -1)
		{e_tc_mode = (enum dsl_dp_tc_mode_e)DSL_DP_TC_MODE_VALIDATE((int)tc_mode);}
	else
		{e_tc_mode = (enum dsl_dp_tc_mode_e)DSL_DP_GLOBAL_CFG_DEF_TC_MODE;}

#	if (DRV_DSL_DP_SUPPORT_ATM != 1)
	if (e_tc_mode == e_tc_mode_atm)
		{e_tc_mode = e_tc_mode_none;}
#	endif
	DSL_DP_GLOBAL_CFG_DEF_TC_MODE = e_tc_mode;

	if (p_fw_dir_name)
	{
		dpos_strncpy(DSL_DP_GLOBAL_CFG_ACA_FW_DIR_NAME,
			p_fw_dir_name, (ACA_FW_FILE_NAME_LEN - 1));
		DSL_DP_GLOBAL_CFG_ACA_FW_DIR_NAME[ACA_FW_FILE_NAME_LEN - 1] = '\0';
	}
	else
	{
		DSL_DP_GLOBAL_CFG_ACA_FW_DIR_NAME[0] = '\0';
	}

	if (p_fw_file_name)
	{	dpos_strncpy(DSL_DP_GLOBAL_CFG_ACA_FW_FILE_NAME,
			p_fw_file_name, (ACA_FW_FILE_NAME_LEN - 1));
		DSL_DP_GLOBAL_CFG_ACA_FW_FILE_NAME[ACA_FW_FILE_NAME_LEN - 1] = '\0';
	}
	else
	{
		DSL_DP_GLOBAL_CFG_ACA_FW_FILE_NAME[0] = '\0';
	}

	return;
}


static int __init drv_dsl_dp_init(void)
{
	int retval = 0;

	printk(KERN_INFO "%s \n", &g_drv_dsl_dp_whatversion[4]);
	printk(KERN_INFO "(c) Copyright 2019, Intel Deutschland GmbH \n");

	if ((retval = drv_dsl_dp_init__basic()) < 0)
		{return retval;}

	dp_glb_drv_cfg_setup();

	if ((retval = dp_init__dev_basic()) < 0)
		{return retval;}

#if (DRV_DSL_DP_SUPPORT_SIM_ACC == 1)
	if (DSL_DP_SETUP_CNTRL_SIMULATON_ISSET)
	{
		retval = dp_probe__sim(&dp_pl_data_sim);
	}
	else
#endif
	{
		retval = platform_driver_register(&platform_driver_dp);
	}

	if (retval < 0)
	{
		drv_dsl_dp_exit__basic();
		dp_exit__dev_basic();
		return retval;
	}

#if defined(SUPPORT_DRR_FEATURE) && (SUPPORT_DRR_FEATURE == 1)
	gp_dp_drr_callback_netdevice_get = drv_dsl_dp_drr_netdevice_get;
#endif

	return 0;
}
module_init (drv_dsl_dp_init);

static void __exit drv_dsl_dp_exit(void)
{
	unsigned int pcie_if_num = DSL_DP_DEF_PCI_IF;

#if (DRV_DSL_DP_SUPPORT_SIM_ACC == 1)
	if (DSL_DP_SETUP_CNTRL_SIMULATON_ISSET)
	{
		if (drv_dsl_dp_cfg_shutdown_all_devs() != 0)
			{pr_err("DSL_DP(%s) - datapath shutdown failed\n", __func__);}
		(void)dp_platform_data_release__sim(&dp_pl_data_sim, pcie_if_num);
	}
	else
#endif
	{
		/* unregister --> dp_remove will be called */
		platform_driver_unregister(&platform_driver_dp);
	}
	drv_dsl_dp_exit__basic();
	dp_exit__dev_basic();
	if (dp_platform_data_reset(pcie_if_num) != 0)
		{pr_err("DSL_DP(%s) - PCIe IF reset failed\n", __func__);}

#if defined(SUPPORT_DRR_FEATURE) && (SUPPORT_DRR_FEATURE == 1)
	gp_dp_drr_callback_netdevice_get = NULL;
#endif

	return;
}
module_exit (drv_dsl_dp_exit);

MODULE_AUTHOR("www.intel.com");
MODULE_DESCRIPTION("Intel(R) VRX618 DP Driver");
MODULE_SUPPORTED_DEVICE("VRX618 PCIe ACA Interface");
MODULE_LICENSE("Dual BSD/GPL");



int dsl_dp_fw_file_load(
	const unsigned int dev_num,
	const char *p_dir_name,
	const char *p_file_name,
	const unsigned int fullname_len,
	char *p_full_name,
	unsigned int *p_data_len,
	unsigned char **pp_data)
{
	int retval = 0;
	unsigned char *p_data;
	const struct firmware *p_fw;

	DSL_DP_FCT_TRACE;

	dpos_snprintf(p_full_name, fullname_len,
		"%s/%s", (p_dir_name) ? p_dir_name : ".", p_file_name);
	if ((retval = request_firmware(&p_fw, p_full_name, p_dp_devices[dev_num])) != 0)
	{
		pr_err("DSL_DP(%s) - request_firmware(%s) failed\n",
			__func__, p_full_name);
		return -1;
	}

	/*
	   ToDo - check FW size against min size
	*/

	if ((p_data = dpos_vmalloc(p_fw->size)) == NULL)
	{
		pr_err("DSL_DP(%s) - mem alloc(%d) failed\n",
			__func__, p_fw->size);
		retval = -1;
	}
	else
	{
		if (*pp_data != NULL)
			{dpos_vfree((void *)*pp_data);}

		dpos_memcpy(p_data, p_fw->data, p_fw->size);
		*pp_data = p_data;
		*p_data_len = (unsigned int)p_fw->size;
	}
	release_firmware(p_fw);

	return retval;
}

int dsl_dp_fw_file_release(
	char *p_full_name,
	unsigned int *p_data_len,
	unsigned char **pp_data)
{
	const unsigned char *p_data;

	DSL_DP_FCT_TRACE;

	/* ToDo - check use count */

	p_data = *pp_data;
	*pp_data = NULL;
	*p_data_len = 0;
	p_full_name[0] = '\0';

	if (p_data != NULL)
		{dpos_vfree((void *)p_data);}

	return 0;
}


struct device *dsl_dp_device_get(
		unsigned int dev_num)
{
	if (dev_num >= DRV_DSL_DP_MAX_DEVS)
		{return NULL;}

	return p_dp_devices[dev_num];
}

