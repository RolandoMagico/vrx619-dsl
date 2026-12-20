/****************************************************************************

         Copyright (c) 2020 - 2022, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   IVE Driver, Linux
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
#include <linux/platform_device.h>
#include <linux/cdev.h>
#include <linux/firmware.h>

#include <linux/ioport.h>
#include <linux/irq.h>
#include <asm/io.h>

#include <linux/pci.h>
#include <linux/pci_regs.h>

#include <linux/namei.h> /* kern_path */

#include "drv_dsl_pmi_config.h"

#if (DSL_PMI_SUPPORT_THERMAL == 1)
#include <linux/thermal.h>
#endif

#if (DSL_PMI_SUPPORT_MEMORY_PROTECTION == 1)
#	include <soc/mxl/mxl_sec.h>
#	include <linux/dma-mapping.h>
#endif

#if (LINUX_VERSION_CODE >= KERNEL_VERSION(2,6,0))
#  undef CONFIG_DEVFS_FS
#endif

#if (LINUX_VERSION_CODE < KERNEL_VERSION(3,10,0))
#define PDE_DATA(inode) PDE(inode)->data
#endif


#if (LINUX_VERSION_CODE < KERNEL_VERSION(3,10,0))
#define PDE_DATA(inode) PDE(inode)->data
#endif



#include "ifx_types.h"
#include "drv_dsl_pmi_osmap.h"
#include "drv_dsl_pmi_debug.h"

#include "ifxos_event.h"
#include "ifxos_select.h"
#include "ifxos_device_io.h"

#if (DSL_PMI_HAVE_SPI_MODE == 1)
#	include "drv_dsl_pmi_linux_spi.h"
#endif

#if (DSL_PMI_SUPPORT_FW_DBG_BUF == 1)
#   include "drv_dsl_pmi_fw_dbg_buf_api.h"
#endif
#if (DSL_PMI_SUPPORT_THERMAL == 1)
#	include "drv_dsl_pmi_fw_include.h"
#endif

#if (DSL_PMI_PLATFORM_DATA_VERSION_USED)
	/* Platform device - include PMI platform data */
#	include "vrx618_dsl_pmi_platform_data.h"
#	include "vrx618_dsl_pcie_callback_data.h"
#endif

#include "drv_dsl_pmi_linux.h"
#include "drv_dsl_pmi_linux_sysfs.h"
#include "drv_dsl_pmi_devio.h"
#include "drv_dsl_pmi_interface.h"
#include "drv_dsl_pmi_error.h"
#include "drv_dsl_pmi_ioctl_fct.h"
#include "drv_dsl_pmi_api.h"

#if (DSL_PMI_SUPPORT_MEMORY_PROTECTION == 1)
extern const struct dma_map_ops mixcoherent_dma_ops;
#endif

#if defined(DSL_GFAST_PMI_PLATFORM_SIMULATION) && (DSL_GFAST_PMI_PLATFORM_SIMULATION ==1)
#	if !(DSL_PMI_SIMULATION == 1)
#		error "Error - Simulation platform header included"
#	endif
#endif

/* ==================================================================
   Local Macro Definitions
*/
#ifdef PMI_STATIC
#undef PMI_STATIC
#endif

#ifdef DEBUG_PMI
#define PMI_STATIC
#else
#define PMI_STATIC   static
#endif


#define DSL_PMI_SUPPORT_FCT_TRACE	1

#if (DSL_PMI_SUPPORT_FCT_TRACE == 1)
#	define DSL_PMI_FCT_TRACE \
		/*lint -e{717}*/ \
		do {if (PMI_G_CFG_DBG_CONTROL_FCT_TRACE_ISSET) { \
			pr_info("==> DSL_PMI: %s() - enter\n", __func__);}} while (0)

#	define DSL_PMI_FCT_TRACE_STR(P_STR) \
		/*lint -e{717}*/ \
		do {if (PMI_G_CFG_DBG_CONTROL_FCT_TRACE_ISSET) { \
			pr_info("==> DSL_PMI: %s() - enter (%s)\n", __func__, P_STR);}} while (0)
#else
#	define DSL_PMI_FCT_TRACE
#	define DSL_PMI_FCT_TRACE_STR(P_STR)
#endif

/* ==================================================================
   Local Function Definitions
*/
PMI_STATIC int pmi_open(
	struct inode *inode,
	struct file *filp);
PMI_STATIC int pmi_release(
	struct inode *inode,
	struct file *filp);
PMI_STATIC ssize_t pmi_write(
	struct file *filp,
	const char *buf,
	size_t count,
	loff_t *ppos);
PMI_STATIC ssize_t pmi_read(
	struct file *filp,
	char *buf,
	size_t length,
	loff_t *ppos);
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,36))
PMI_STATIC int pmi_ioctl(
	struct inode *inode,
	struct file *filp,
	unsigned int cmd,
	unsigned long arg);
#else
PMI_STATIC long pmi_unlocked_ioctl(
	struct file *filp,
	unsigned int cmd,
	unsigned long arg);
#endif
PMI_STATIC unsigned int pmi_poll(
	struct file *filp,
	poll_table *table);
#if (DSL_PMI_SUPPORT_THERMAL == 1)
static void pmi_thermal_unregister(
	void );
#endif
#if (DSL_PMI_SUPPORT_MEMORY_PROTECTION == 1)
PMI_STATIC IFX_int_t dsl_pmi_fw_img_buffer_unprotect(
	const IFX_uint8_t dev_num,
	IFX_uint8_t **pp_fw_buf,
	const IFX_uint_t mem_size_byte);
#endif

/* ==================================================================
   Local Variables
*/
static unsigned char major_number = 0;
module_param(major_number, byte, 0);
MODULE_PARM_DESC(major_number, "to override automatic major number");

/* install parameter debug_level: LOW (1), NORMAL (2), HIGH (3), OFF (4) */
#ifdef DEBUG_PMI
static unsigned int debug_level = 0x333333 /* PMI_PRN_HIGH */;
#else
static unsigned int debug_level = 0x333333;
#endif
module_param(debug_level, int, 0);
MODULE_PARM_DESC(debug_level, "set the printout level for the PMI, PCI_ACC, PMI_REG modules");

/* Driver callbacks (LINUX) */
static struct file_operations pmi_fops =
{
	owner: THIS_MODULE,
	read: pmi_read,
	write: pmi_write,
	poll: pmi_poll,
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,36))
	ioctl: pmi_ioctl,
#else
	unlocked_ioctl: pmi_unlocked_ioctl,
#endif
	open: pmi_open,
	release: pmi_release
};

static struct class *p_pmi_class;
static struct device *p_pmi_devices[DSL_PMI_MAX_SUPPORTED_DEVICES];
static dev_t pmi_first_dev;
static struct cdev *p_pmi_cdevs[DSL_PMI_MAX_SUPPORTED_DEVICES];

#if (DSL_PMI_SUPPORT_THERMAL == 1)
struct pmi_thermal {
	struct device *p_pmi_dev;
	struct thermal_zone_device *tzd;
	int dev_idx;
};
static struct pmi_thermal thermal[DSL_PMI_MAX_SUPPORTED_DEVICES]
	= { {IFX_NULL, IFX_NULL, -1} };
#endif

/* ==================================================================
   Local Functions
*/

static void pmi_instance_info_show(
	const char *p_descr,
	struct dsl_pmi_user_instance_s *p_instance,
	IFX_int_t dev_num)
{
#if (DSL_PMI_SUPPORT_INST_TRACE == 1)
#	if (DSL_PMI_SUPPORT_INST_TRACE_EXT == 1)
	pr_info("%s - pmi[%02d-%02d]: use_cnt=%d, ioctl_last=0x%08X, "
		"task_pid=%d, task_vid=%d, task_name=%s\n",
		p_descr, dev_num, p_instance->instance,
		p_instance->inst_trace.inst_use_cnt, p_instance->inst_trace.inst_ioctl_last,
		p_instance->inst_trace.inst_task_pid, p_instance->inst_trace.inst_task_vid,
		p_instance->inst_trace.inst_task_name);
#	else
	pr_info("%s - pmi[%02d-%02d] use_cnt=%d, ioctl_last=0x%08X \n",
		p_descr, dev_num, p_instance->instance,
		p_instance->inst_trace.inst_use_cnt, p_instance->inst_trace.inst_ioctl_last);
#	endif
#endif
	return;
}

static void pmi_instance_info_show_all(void)
{
#if (DSL_PMI_SUPPORT_INST_TRACE == 1)
	IFX_int_t dev_num, inst_num;
	struct dsl_pmi_dev_context_s *p_device = IFX_NULL;

	for (dev_num = 0; dev_num < DSL_PMI_G_CFG_USED_DEVS; dev_num++)
	{
		if (!p_dsl_pmi_drv_dev_context[dev_num])
			{continue;}
		p_device = p_dsl_pmi_drv_dev_context[dev_num];
		for (inst_num = 0; inst_num < DSL_PMI_MAX_OPEN; inst_num++)
		{
			if (p_device->p_inst[inst_num] == IFX_NULL)
				{continue;}
			pmi_instance_info_show("Show Inst", p_device->p_inst[inst_num], dev_num);
		}
	}
	return;
#else
	return;
#endif
}


/**
   Open a device from the OS open call.

\param
   inode pointer to the inode
\param
   filp pointer to the file descriptor

\return
   0:    open SUCCESSFULL
   -1:   Error while open device.

*/
PMI_STATIC int pmi_open(
	struct inode *inode,
	struct file *filp)
{
	IFX_int_t retval;
	IFX_uint8_t dev_num;
	struct dsl_pmi_user_instance_s *p_instance = IFX_NULL;

	dev_num = (IFX_uint8_t)MINOR(inode->i_rdev);
	if (dev_num >= DSL_PMI_G_CFG_USED_DEVS)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - open, invalid device num %d" PMI_CRLF,
			dev_num));
		return -ENODEV;
	}

#	if (DSL_PMI_SUPPORT_FCT_TRACE == 1)
	pr_info("%s - enter (dev_num=%d)\n", __func__, dev_num);
#	endif

	(void)drv_pmi_cfg_lock_get();
	if (g_dsl_pmi_exit_activ)
	{
		(void)drv_pmi_cfg_lock_release();
		PMI_USR_ERR(PMI, ("DSL PMI - open dev[%d] instance failed - exit pending" PMI_CRLF,
			dev_num));
		return -ENODEV;
	}
	(void)drv_pmi_cfg_lock_release();

	retval = drv_pmi_instance_open(&p_instance, dev_num);
	if (retval)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - open, can't create dev[%d] instance" PMI_CRLF,
			dev_num));
		return -ENODEV;
	}

	(void)drv_pmi_cfg_lock_get();
	if (g_dsl_pmi_exit_activ)
	{
		(void)drv_pmi_cfg_lock_release();
		(void)drv_pmi_instance_close(&p_instance);
		PMI_USR_ERR(PMI, ("DSL PMI - open dev[%d] instance failed - exit pending" PMI_CRLF,
			dev_num));
		return -ENODEV;
	}
	p_instance->p_inst_filp = filp;
	filp->private_data = (void*)p_instance;
	DSL_PMI_INST_USE_CNT_SET(p_instance, 0);

	(void)drv_pmi_cfg_lock_release();

	return 0;
}

/**
   Release (close) the device.

\param
   inode pointer to the inode
\param
   filp pointer to the file descriptor

\return
   0 - on success
*/
PMI_STATIC IFX_int_t pmi_release(
	struct inode *inode,
	struct file  *filp)
{
	struct dsl_pmi_user_instance_s *p_instance = IFX_NULL;

	DSL_PMI_FCT_TRACE;
	/* dump_stack(); */
#if (DSL_PMI_SUPPORT_THERMAL == 1)
	/* unregister the temperature device */
	pmi_thermal_unregister();
#endif

	(void)drv_pmi_cfg_lock_get();
	p_instance = (struct dsl_pmi_user_instance_s *)filp->private_data;
	if (p_instance) {p_instance->p_inst_filp = IFX_NULL;}
	filp->private_data = IFX_NULL;
	(void)drv_pmi_cfg_lock_release();

	if (p_instance)
		{return drv_pmi_instance_close(&p_instance);}

	return 0;
}

/**
   Reads data from the device.

\param
   filp pointer to the file descriptor
\param
   buf destination buffer
\param
   count max size of data to read
\param
   ppos unused

\return
   len - data length
*/
PMI_STATIC ssize_t pmi_read(
	struct file *filp,
	char *buf,
	size_t count,
	loff_t *ppos)
{
	/* Not supported */
	return 0;
}

/**
   Writes data to the device.

\param
   filp pointer to the file descriptor
\param
   buf source buffer
\param
   count data length
\param
   ppos unused

\return
   length or a negative error code
*/
PMI_STATIC ssize_t pmi_write(
	struct file *filp,
	const char *buf,
	size_t count,
	loff_t *ppos)
{
	/* Not supported */
	return 0;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,36))
/**
   Configuration / Control for the device.

\param
   inode pointer to the inode
\param
   filp pointer to the file descriptor
\param
   cmd function id's
\param
   arg optional argument

\return
   0 and positive values - success,
   negative value - ioctl failed
*/
PMI_STATIC int pmi_ioctl(
	struct inode *inode,
	struct file *filp,
	unsigned int cmd,
	unsigned long arg)
#else
/**
   Configuration / Control for the device
   (Kernel version > 2.6.36).

\param
   filp pointer to the file descriptor
\param
   cmd function id's
\param
   arg optional argument

\return
   0 and positive values - success,
   negative value - ioctl failed
*/
PMI_STATIC long pmi_unlocked_ioctl(
	struct file *filp,
	unsigned int cmd,
	unsigned long arg)
#endif
{
	int cmd_retval = -1;
	IFX_uint_t size = _IOC_SIZE_PMI(cmd);
	union dsl_pmi_ioctl_args_u fio_args;
	struct dsl_pmi_user_instance_s *p_instance = IFX_NULL;

	if ((char *)arg == IFX_NULL)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - ioctl, missing args" PMI_CRLF));
		return PMI_ERR(RET_PMI_NO_ARGS);
	}

	(void)drv_pmi_cfg_lock_get();
	if (g_dsl_pmi_exit_activ)
	{
		(void)drv_pmi_cfg_lock_release();
		return PMI_ERR(RET_PMI_CFG_SHUTDOWN);
	}
	p_instance = (struct dsl_pmi_user_instance_s *)filp->private_data;
	(void)drv_pmi_cfg_lock_release();

	if (p_instance == IFX_NULL)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - ioctl, no instance" PMI_CRLF));
		fio_args.cntrl.nerror = PMI_ERR(RET_PMI_CFG_INVALID);
		fio_args.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_cntrl_s);
		pmios_cpy_to_user((char *)arg, &fio_args, fio_args.cntrl.nlength);
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	(void)pmios_lockget(&p_instance->i_lock);
	DSL_PMI_INST_USE_CNT_INC(p_instance);
	DSL_PMI_INST_IOCTL_LAST_SET(p_instance, cmd);
	DSL_PMI_INST_TASK_PID_SET(p_instance);
	DSL_PMI_INST_TASK_VID_SET(p_instance);
	DSL_PMI_INST_TASK_NAME_SET(p_instance);

	(void)drv_pmi_process_irq_poll_passiv();

	if ((cmd_retval = dsl_pmi_fio_cmd_check(cmd)) != IFX_SUCCESS)
	{
		IFX_int_t dev_num = (p_instance->p_device == IFX_NULL) ?
			-1 : p_instance->p_device->dev_if.device_num;

		PMI_USR_ERR(PMI, ("DSL PMI[%02d-%02d] - ioctl, invalid cmd=0x%08X" PMI_CRLF,
			dev_num, p_instance->instance, cmd));
		pmi_instance_info_show("fio cmd check", p_instance, dev_num);
		fio_args.cntrl.nerror = cmd_retval;
		fio_args.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_cntrl_s);
		goto PMI_IOCTL_END;
	}
	pmios_cpy_from_user(&fio_args, (char *)arg, size);
	if (fio_args.cntrl.nlength != size)
	{
		PMI_USR_ERR(PMI,
			("DSL PMI - ioctl, invalid cmd setup (type=0x%X, nr=0x%X, size=0x%X), struct size=0x%X (%d)" PMI_CRLF,
			_IOC_TYPE_PMI(cmd), _IOC_NR_PMI(cmd), size,
			fio_args.cntrl.nlength, fio_args.cntrl.nlength));
		cmd_retval = PMI_ERR(RET_PMI_IOCTL_INVAL_SIZE);
		fio_args.cntrl.nerror = cmd_retval;
		fio_args.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_cntrl_s);
		goto PMI_IOCTL_END;
	}
	if ((cmd_retval = drv_pmi_fio_driver_state_check(p_instance, cmd, &fio_args)) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - ioctl, invalid drv state" PMI_CRLF));
		fio_args.cntrl.nerror = cmd_retval;
		fio_args.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_cntrl_s);
		goto PMI_IOCTL_END;
	}

	/* ToDo poll all devices in POLLING mode */

	cmd_retval = dsl_pmi_fio_cmd_exec(p_instance, cmd, &fio_args);

PMI_IOCTL_END:
	DSL_PMI_INST_USE_CNT_DEC(p_instance);
	(void)pmios_lockrelease(&p_instance->i_lock);

	pmios_cpy_to_user((char *)arg, &fio_args, fio_args.cntrl.nlength);

	return (cmd_retval < 0) ? IFX_ERROR : IFX_SUCCESS;

}

/**
   LINUX: The select function of the driver.
   A user space program may sleep until the driver wakes it up.

\param
      filp pointer to the file descriptor
\param
      table used poll table

\return
   \li POLLIN - data available
   \li 0 - no data
   \li POLLERR - device pointer is zero
*/
PMI_STATIC unsigned int pmi_poll(struct file *filp, poll_table *table)
{
	struct dsl_pmi_user_instance_s *p_instance = IFX_NULL;

	(void)drv_pmi_cfg_lock_get();
	if (!g_dsl_pmi_exit_activ)
		{p_instance = (struct dsl_pmi_user_instance_s *)filp->private_data;}
	(void)drv_pmi_cfg_lock_release();

	if (p_instance == IFX_NULL)
		return POLLERR;
	else if (p_instance->p_device == IFX_NULL)
		return POLLERR;

	pmios_drv_select_queue_addtask(
		(pmios_drv_select_osarg_t*)filp,
		(pmios_drv_select_queue_t*)&p_instance->p_device->evt_wakeup_list,
		(pmios_drv_select_table_t*)table);

	if (p_instance->p_evt_data)
	{
		if (!pmios_vfifo_is_empty(&p_instance->p_evt_data->vfifo))
		{
			PMI_USR_DBG(PMI, PMI_PRN_LOW, ("DRV_PMI: pollin" PMI_CRLF));
			return POLLIN;
		}
		else
		{
			p_instance->p_device->b_evt_need_wakeup = IFX_TRUE;
		}
	}

	return 0;
}


static int pmi_init__basic(void)
{
	int result;
	struct device *p_pmi_dev;
	char buf[64];

	pmios_memset(&(p_pmi_class), 0x00, sizeof(p_pmi_class));
	pmios_memset(&(p_pmi_devices), 0x00, sizeof(void*) * DSL_PMI_MAX_SUPPORTED_DEVICES);
	pmios_memset(&(p_pmi_cdevs), 0x00, sizeof(struct cdev *) * DSL_PMI_MAX_SUPPORTED_DEVICES);

	if (drv_pmi_set_startup_params(debug_level) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - module create, set startup failed" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}
	if (drv_pmi_basic_data_init() != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - module create, init data failed" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}

	if ( major_number != 0 )
	{
		pmi_first_dev = MKDEV(major_number, 0);
		result = register_chrdev_region(pmi_first_dev, DSL_PMI_MAX_SUPPORTED_DEVICES, DRV_DSL_PMI_NAME);
	}
	else
	{
		result = alloc_chrdev_region(&pmi_first_dev, 0, DSL_PMI_MAX_SUPPORTED_DEVICES, DRV_DSL_PMI_NAME);
	}

	if ( result < 0 )
	{
		PMI_USR_ERR(PMI, ("init - can't get major num <%d>" PMI_CRLF, MAJOR(pmi_first_dev)));
		return result;
	}

	p_pmi_class = class_create("pmidev");
	if (IS_ERR(p_pmi_class))
	{
		PMI_USR_ERR(PMI, ("init - can't create class" PMI_CRLF));
		result = PTR_ERR(p_pmi_class);
		goto DRV_DSL_GFAST_PMI_INIT_BASIC_ERR;
	}

	p_pmi_cdevs[0] = cdev_alloc();
	if (p_pmi_cdevs[0] != IFX_NULL)
	{
		p_pmi_cdevs[0]->ops = &pmi_fops;
		p_pmi_cdevs[0]->owner = THIS_MODULE;
	}
	else
	{
		PMI_USR_ERR(PMI, ("init - can't add cdev <dev_node=%d>" PMI_CRLF, MINOR(pmi_first_dev)));
		goto DRV_DSL_GFAST_PMI_INIT_BASIC_ERR;
	}

	result = cdev_add(p_pmi_cdevs[0], pmi_first_dev, 1);
	if (result < 0)
	{
		PMI_USR_ERR(PMI, ("init - can't add cdev <dev_node=%d> to system (result=%d)" PMI_CRLF,
			MINOR(pmi_first_dev), result));
		goto DRV_DSL_GFAST_PMI_INIT_BASIC_ERR;
	}

	pmios_sprintf(buf, "%s_%s%d", DRV_DSL_PMI_NAME, DRV_DSL_PMI_DEV_NAME_PREFIX, 0);
	p_pmi_dev = device_create(p_pmi_class, NULL, pmi_first_dev, NULL, buf);
	if (IS_ERR(p_pmi_dev))
	{
		PMI_USR_ERR(PMI, ("init - can't create device node <%s>" PMI_CRLF, buf));
		result = PTR_ERR(p_pmi_dev);
		goto DRV_DSL_GFAST_PMI_INIT_BASIC_ERR;
	}

	(void)drv_dsl_gfast_pmi_sysfs_register(p_pmi_dev);

#if (DSL_PMI_SUPPORT_MEMORY_PROTECTION == 1)
	/* initialize the dma mask, required for virt/phys mapping of the dynamic firewall */
	p_pmi_dev->dma_mask = kzalloc(sizeof(*p_pmi_dev->dma_mask), GFP_KERNEL);
	dma_set_mask(p_pmi_dev, DMA_BIT_MASK(32));
	set_dma_ops(p_pmi_dev,&mixcoherent_dma_ops);
#endif

	p_pmi_devices[0] = p_pmi_dev;

	return 0;

DRV_DSL_GFAST_PMI_INIT_BASIC_ERR:

	if (p_pmi_cdevs[0])
	{
		cdev_del(p_pmi_cdevs[0]);
		p_pmi_cdevs[0] = NULL;
	}

	if (!IS_ERR(p_pmi_class))
	{
		class_destroy(p_pmi_class);
		p_pmi_class = IFX_NULL;
	}

	unregister_chrdev_region(pmi_first_dev, DSL_PMI_MAX_SUPPORTED_DEVICES);

	return result;
}

static void pmi_exit__basic(void)
{
	IFX_uint8_t dev_num;
	dev_t curr_dev;

	/* release the devices */
	for (dev_num = 0; dev_num < DSL_PMI_G_CFG_USED_DEVS; dev_num++)
	{
		if (!p_dsl_pmi_drv_dev_context[dev_num])
			continue;

		(void)drv_pmi_device_delete(dev_num);
	}

	if (!IS_ERR(p_pmi_class))
	{
		for (dev_num = 0; dev_num < DSL_PMI_MAX_SUPPORTED_DEVICES; dev_num++)
		{
			if (p_pmi_devices[dev_num] && !IS_ERR(p_pmi_devices[dev_num]))
			{
				(void)drv_dsl_gfast_pmi_sysfs_unregister(p_pmi_devices[dev_num]);

				curr_dev = MKDEV(MAJOR(pmi_first_dev), MINOR(pmi_first_dev) + dev_num);

				device_destroy(p_pmi_class, curr_dev);
				p_pmi_devices[dev_num] = IFX_NULL;
			}

			if (p_pmi_cdevs[dev_num])
			{
				cdev_del(p_pmi_cdevs[dev_num]);
				p_pmi_cdevs[dev_num] = IFX_NULL;
			}
		}
		class_destroy(p_pmi_class);
		p_pmi_class = IFX_NULL;
	}
	unregister_chrdev_region(pmi_first_dev, DSL_PMI_MAX_SUPPORTED_DEVICES);

	(void)drv_pmi_basic_data_release();

	return;
}

#if (DSL_PMI_SUPPORT_LINUX_PLATFORM_DRV == 1)
/* ==================================================================
   DSL G.FAST PMI Platform Driver
*/

#if (defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2 == 1)) || \
    (defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3 == 1))

static int pmi_fct_cb_pmi_op(
	int pcie_if_num, int dev_num, unsigned int lock_cntrl,
	void *p_cb_op_data)
{
	int retval = IFX_SUCCESS;
	unsigned int op_cmd_id, op_data_size;
	struct dsl_gfast_pmi_op_hdr_s *p_pmi_data = p_cb_op_data;

	if (!p_pmi_data)
		{return -1;}

	op_cmd_id = DSL_GFAST_PMI_OP_DATA_FCT_ID_GET(p_pmi_data);
	op_data_size = DSL_GFAST_PMI_OP_DATA_SIZE_GET(p_pmi_data);

	switch (op_cmd_id)
	{
#	if defined(DSL_GFAST_PMI_OP_DEV_REG_RD)
	case DSL_GFAST_PMI_OP_DEV_REG_RD:
	{
		struct dsl_gfast_pmi_op_dev_reg_s *p_dev_reg = p_cb_op_data;

		if (op_data_size != sizeof(struct dsl_gfast_pmi_op_dev_reg_s))
			{return -1;}
		retval = drv_pmi_shared_dev_reg_rd(
			pcie_if_num, dev_num, lock_cntrl,
			p_dev_reg->apr_idx, p_dev_reg->dev_addr24, &p_dev_reg->regval);
	}
	break;
#	endif
#	if defined(DSL_GFAST_PMI_OP_DEV_REG_WR)
	case DSL_GFAST_PMI_OP_DEV_REG_WR:
	{
		struct dsl_gfast_pmi_op_dev_reg_s *p_dev_reg = p_cb_op_data;

		if (op_data_size != sizeof(struct dsl_gfast_pmi_op_dev_reg_s))
			{return -1;}
		retval = drv_pmi_shared_dev_reg_wr(
			pcie_if_num, dev_num, lock_cntrl,
			p_dev_reg->apr_idx, p_dev_reg->dev_addr24, p_dev_reg->regval);
	}
	break;
#	endif
#	if defined(DSL_GFAST_PMI_OP_DEV_REG_RD_MOD_WR)
	case DSL_GFAST_PMI_OP_DEV_REG_RD_MOD_WR:
	{
		struct dsl_gfast_pmi_op_dev_reg_s *p_dev_reg = p_cb_op_data;

		if (op_data_size != sizeof(struct dsl_gfast_pmi_op_dev_reg_s))
			{return -1;}
		retval = drv_pmi_shared_dev_reg_rd_mod_wr(
			pcie_if_num, dev_num, lock_cntrl,
			p_dev_reg->apr_idx, p_dev_reg->dev_addr24,
			p_dev_reg->wr_mask, &p_dev_reg->regval);
	}
	break;
#	endif

#	if defined(DSL_GFAST_PMI_OP_MSI_INT_MASK_RD)
	case DSL_GFAST_PMI_OP_MSI_INT_MASK_RD:
	{
		struct dsl_gfast_pmi_op_dev_reg_s *p_dev_reg = p_cb_op_data;

		if (op_data_size != sizeof(struct dsl_gfast_pmi_op_dev_reg_s))
			{return -1;}
		retval = drv_pmi_shared_msi_int_mask_rd(
			pcie_if_num, dev_num, lock_cntrl,
			p_dev_reg->apr_idx, &p_dev_reg->regval);
	}
	break;
#	endif
#	if defined(DSL_GFAST_PMI_OP_MSI_INT_MASK_WR)
	case DSL_GFAST_PMI_OP_MSI_INT_MASK_WR:
	{
		struct dsl_gfast_pmi_op_dev_reg_s *p_dev_reg = p_cb_op_data;

		if (op_data_size != sizeof(struct dsl_gfast_pmi_op_dev_reg_s))
			{return -1;}
		retval = drv_pmi_shared_msi_int_mask_wr(
			pcie_if_num, dev_num, lock_cntrl,
			p_dev_reg->apr_idx, p_dev_reg->regval);
	}
	break;
#	endif
#	if defined(DSL_GFAST_PMI_OP_MSI_INT_MASK_RD_MOD_WR)
	case DSL_GFAST_PMI_OP_MSI_INT_MASK_RD_MOD_WR:
	{
		struct dsl_gfast_pmi_op_dev_reg_s *p_dev_reg = p_cb_op_data;

		if (op_data_size != sizeof(struct dsl_gfast_pmi_op_dev_reg_s))
			{return -1;}
		retval = drv_pmi_shared_msi_int_mask_rd_mod_wr(
			pcie_if_num, dev_num, lock_cntrl,
			p_dev_reg->apr_idx, p_dev_reg->wr_mask, &p_dev_reg->regval);
	}
	break;
#	endif

#	if defined(DSL_GFAST_PMI_OP_OSCCFG_RD)
	case DSL_GFAST_PMI_OP_OSCCFG_RD:
	{
		struct dsl_gfast_pmi_op_dev_reg_s *p_dev_reg = p_cb_op_data;

		if (op_data_size != sizeof(struct dsl_gfast_pmi_op_dev_reg_s))
			{return -1;}
		retval = drv_pmi_shared_osccfg_rd(
			pcie_if_num, dev_num, lock_cntrl,
			p_dev_reg->apr_idx, &p_dev_reg->regval);
	}
	break;
#	endif
#	if defined(DSL_GFAST_PMI_OP_OSCCFG_WR)
	case DSL_GFAST_PMI_OP_OSCCFG_WR:
	{
		struct dsl_gfast_pmi_op_dev_reg_s *p_dev_reg = p_cb_op_data;

		if (op_data_size != sizeof(struct dsl_gfast_pmi_op_dev_reg_s))
			{return -1;}
		retval = drv_pmi_shared_osccfg_wr(
			pcie_if_num, dev_num, lock_cntrl,
			p_dev_reg->apr_idx, p_dev_reg->regval);
	}
	break;
#	endif
#	if defined(DSL_GFAST_PMI_OP_OSCCFG_RD_MOD_WR)
	case DSL_GFAST_PMI_OP_OSCCFG_RD_MOD_WR:
	{
		struct dsl_gfast_pmi_op_dev_reg_s *p_dev_reg = p_cb_op_data;

		if (op_data_size != sizeof(struct dsl_gfast_pmi_op_dev_reg_s))
			{return -1;}
		retval = drv_pmi_shared_osccfg_rd_mod_wr(
			pcie_if_num, dev_num, lock_cntrl,
			p_dev_reg->apr_idx, p_dev_reg->wr_mask, &p_dev_reg->regval);
	}
	break;
#	endif

#	if defined(DSL_GFAST_PMI_OP_DEV_OPEN)
	case DSL_GFAST_PMI_OP_DEV_OPEN:
	{
		/* struct dsl_gfast_pmi_op_hdr_s *p_dev_open = p_cb_op_data; */

		if (op_data_size != sizeof(struct dsl_gfast_pmi_op_hdr_s))
			{return -1;}
		retval = drv_pmi_shared_internal_dev_open(
			pcie_if_num, dev_num, lock_cntrl);
	}
	break;
#	endif

#	if defined(DSL_GFAST_PMI_OP_DEV_CLOSE)
	case DSL_GFAST_PMI_OP_DEV_CLOSE:
	{
		/* struct dsl_gfast_pmi_op_hdr_s *p_dev_close = p_cb_op_data; */

		if (op_data_size != sizeof(struct dsl_gfast_pmi_op_hdr_s))
			{return -1;}
		retval = drv_pmi_shared_internal_dev_close(
			pcie_if_num, dev_num, lock_cntrl);
	}
	break;
#	endif

#	if defined(DSL_GFAST_PMI_OP_DEV_MSG_SEND)
	case DSL_GFAST_PMI_OP_DEV_MSG_SEND:
	{
		struct dsl_pmi_ioctl_dev_message_send_s ioctl_arg;

		struct dsl_gfast_pmi_op_dev_msg_send_s *p_dev_msg_send = p_cb_op_data;

		if (op_data_size != sizeof(struct dsl_gfast_pmi_op_dev_msg_send_s))
			{return -1;}

		pmios_memset(&ioctl_arg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_message_send_s));
		ioctl_arg.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_dev_message_s);

		ioctl_arg.wrmsg.msgid = p_dev_msg_send->cmd_msg.msgid;
		ioctl_arg.wrmsg.control = p_dev_msg_send->cmd_msg.control;
		ioctl_arg.wrmsg.offset = p_dev_msg_send->cmd_msg.offset;
		ioctl_arg.wrmsg.paylsize_byte = p_dev_msg_send->cmd_msg.paylsize_byte;
		ioctl_arg.wrmsg.ppayload = p_dev_msg_send->cmd_msg.ppayload;

		ioctl_arg.ackmsg.paylsize_byte = p_dev_msg_send->ack_msg.paylsize_byte;
		ioctl_arg.ackmsg.ppayload = p_dev_msg_send->ack_msg.ppayload;

		retval = drv_pmi_shared_internal_dev_msg_send(
			pcie_if_num, dev_num, lock_cntrl, &ioctl_arg);

		p_dev_msg_send->cmd_msg.ret_code = ioctl_arg.wrmsg.ret_code;

		p_dev_msg_send->ack_msg.msgid = ioctl_arg.ackmsg.msgid;
		p_dev_msg_send->ack_msg.control = ioctl_arg.ackmsg.control;
		p_dev_msg_send->ack_msg.offset = ioctl_arg.ackmsg.offset;
		p_dev_msg_send->ack_msg.paylsize_byte = ioctl_arg.ackmsg.paylsize_byte;
		p_dev_msg_send->ack_msg.ret_code = ioctl_arg.ackmsg.ret_code;
	}
	break;
#	endif

	default:
		/* ToDo: for backward compatibility - remove it with later version */
#		if defined(DSL_GFAST_PMI_OP_ERR_UNKNOWN)
		retval = DSL_GFAST_PMI_OP_ERR_UNKNOWN;
#		else
		retval = -1;
#		endif
	}

	return retval;
}

#endif /* (defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2 == 1)) || \
	  (defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3 == 1)) */

#if (defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2 == 1))

static int pmi_platform_data_cb_set_v2(
	struct dsl_drv_pmi_if_data_s *p_if_data,
	struct drv_pmi_platform_data_v2_s *p_data_v2)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2)
	if (p_data_v2 != IFX_NULL)
	{
		/* keep register callback function (for unregistration) and register PMI global function */
		if (p_data_v2->pcie_ep_pmi_cb_register.fct_pmi_cb_register_pmi_op)
		{
			p_if_data->pcie_if_data.pcie_register_cb_v1.f_register_cb_pmi_operation =
				p_data_v2->pcie_ep_pmi_cb_register.fct_pmi_cb_register_pmi_op;
			(void)p_if_data->pcie_if_data.pcie_register_cb_v1.f_register_cb_pmi_operation(
				pmi_fct_cb_pmi_op);
		}
	}
	else
	{
		/* unregister PMI global functions */
		if (p_if_data->pcie_if_data.pcie_register_cb_v1.f_register_cb_pmi_operation)
		{
			(void)p_if_data->pcie_if_data.pcie_register_cb_v1.f_register_cb_pmi_operation(IFX_NULL);
		}
	}

	return IFX_SUCCESS;
#else
	pr_info("PMI[--]: ERROR pmi_platform_data_cb_set_v2 (v2), %s - platform data version V2 not compiled in\n",
		DSL_GFAST_PMI_PLATFORM_DRV_NAME);

	return -1;
#endif	/* #if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2) */
}

/* Takeover platform data (version 2)

\note
   With the platform data version 2 the concept has been changed.
   There are callback functions related to the PMI driver and to the datapath
   driver. Those modules have to set the corresponding callbacks in the PCIe EP
   driver.
   The PCIe EP driver provides a set of callback functions which are wrapper
   functions. Thise wrapper functions would call a previous set callback function.
   If the corresponding callback function is not set the PCIe EP wrapper function
   returns -1.
*/
static int pmi_platform_data_get_v2(
	struct platform_device *pdev,
	struct dsl_drv_pmi_if_data_s *p_if_data,
	struct drv_pmi_platform_data_v2_s *p_data_v2)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2)
	pr_info("PMI[--]: pmi_platform_probe (v2) - Platform Data: %s\n", DSL_GFAST_PMI_PLATFORM_DRV_NAME);
	pr_info("\tstruct_size=%d, pci_vendor_id=0x%X, pci_device_id=0x%X\n",
		p_data_v2->struct_size, p_data_v2->pci_vendor_id, p_data_v2->pci_device_id);
	pr_info("\tphy_addr=0x%08X, phy_mem_size__byte=0x%X, virt_addr=0x%08lX, irq=%d\n",

		p_data_v2->phy_addr, p_data_v2->phy_mem_size__byte,
		p_data_v2->virt_addr, p_data_v2->irq);

	DRV_PMI_IF_DATA_PHY_ADDR_L_SET(p_if_data, 0);
	DRV_PMI_IF_DATA_PHY_ADDR_LOW_SET(p_if_data, p_data_v2->phy_addr);
	DRV_PMI_IF_DATA_VIRT_ADDR_L_SET(p_if_data, 0);
	DRV_PMI_IF_DATA_VIRT_ADDR_LOW_SET(p_if_data, p_data_v2->virt_addr);
	DRV_PMI_IF_DATA_MEM_SIZE_SET(p_if_data, p_data_v2->phy_mem_size__byte);

	p_if_data->pcie_if_data.vers_cntrl = p_data_v2->vers_cntrl & DSL_GFAST_PMI_PLATFORM_DATA_VERS_MASK;
	p_if_data->pcie_if_data.irq = p_data_v2->irq;
	p_if_data->pcie_if_data.pci_vendor_id = p_data_v2->pci_vendor_id;
	p_if_data->pcie_if_data.pci_device_id = p_data_v2->pci_device_id;

	/* Register PMI related callback functions within the PCIe EP driver to
	   export this functions to other modules */
	pmi_platform_data_cb_set_v2(p_if_data, p_data_v2);

	/* Take over PCIe EP callback functions
	*/
	if (p_data_v2->pcie_ep_cb.f_cb_pmi_op)
		{p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_pmi_operation =
			p_data_v2->pcie_ep_cb.f_cb_pmi_op;}
	if (p_data_v2->pcie_ep_cb.f_cb_dp_op)
		{p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation =
			p_data_v2->pcie_ep_cb.f_cb_dp_op;}

	return 0;
#else
	pr_info("PMI[--]: ERROR pmi_platform_probe (v2), %s - platform data version V2 received, but not compiled in\n",
		DSL_GFAST_PMI_PLATFORM_DRV_NAME);

	return -1;
#endif	/* #if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V2) */
}
#endif /* #if defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2 == 1) */


#if (defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3 == 1))

static int pmi_platform_data_cb_set_v3(
	struct dsl_drv_pmi_if_data_s *p_if_data,
	struct drv_pmi_platform_data_v3_s *p_data_v3)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V3)
	if (p_data_v3 != IFX_NULL)
	{
		/* keep register callback function (for unregistration) and register PMI global function */
		if (p_data_v3->pcie_ep_pmi_cb_register.fct_pmi_cb_register_pmi_op)
		{
			p_if_data->pcie_if_data.pcie_register_cb_v1.f_register_cb_pmi_operation =
				p_data_v3->pcie_ep_pmi_cb_register.fct_pmi_cb_register_pmi_op;
			(void)p_if_data->pcie_if_data.pcie_register_cb_v1.f_register_cb_pmi_operation(
				pmi_fct_cb_pmi_op);
		}
	}
	else
	{
		/* unregister PMI global functions */
		if (p_if_data->pcie_if_data.pcie_register_cb_v1.f_register_cb_pmi_operation)
		{
			(void)p_if_data->pcie_if_data.pcie_register_cb_v1.f_register_cb_pmi_operation(IFX_NULL);
		}
	}

	return IFX_SUCCESS;
#else
	pr_info("PMI[--]: ERROR pmi_platform_data_cb_set_v3 (v3), %s - platform data version V3 not compiled in\n",
		DSL_GFAST_PMI_PLATFORM_DRV_NAME);

	return -1;
#endif	/* #if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V3) */
}

/* Takeover platform data (version 3)

\note
   With the platform data version 3 the concept has been changed.
   The VRX618 has still a 32 bit based PCIe interface but host is now 64 bit.
   Out form this the VRX618 device has to be physically mapped into the lower 4 GByte address space (32 Bit)
   of the 64 Bit Linux address space.
*/
static int pmi_platform_data_get_v3(
	struct platform_device *pdev,
	struct dsl_drv_pmi_if_data_s *p_if_data,
	struct drv_pmi_platform_data_v3_s *p_data_v3)
{
#if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V3)

	pr_info("PMI[--]: pmi_platform_probe (v3) - Platform Data: %s\n", DSL_GFAST_PMI_PLATFORM_DRV_NAME);
	pr_info("\tstruct_size=%d, vers_cntrl=0x%08X, pci_vendor_id=0x%X, pci_device_id=0x%X\n",
		p_data_v3->struct_size, p_data_v3->vers_cntrl, p_data_v3->pci_vendor_id, p_data_v3->pci_device_id);
	pr_info("\tp_phy_addr=0x%08lX, p_virt_addr=0x%08lX, phy_mem_size__byte=0x%X, irq=%d\n",
		(IFX_uintptr_t)p_data_v3->p_phy_addr, (IFX_uintptr_t)p_data_v3->p_virt_addr,
		p_data_v3->phy_mem_size__byte, p_data_v3->irq);
	if (p_data_v3->vers_cntrl & (DSL_GFAST_PMI_PLATFORM_DRV_FEAT_SIM << 16))
		{pr_info("!!! Platform Data V3 - simulation !!!\n");}

	DRV_PMI_IF_DATA_PHY_ADDR_P_SET(p_if_data, p_data_v3->p_phy_addr);
	DRV_PMI_IF_DATA_VIRT_ADDR_P_SET(p_if_data, p_data_v3->p_virt_addr);
	DRV_PMI_IF_DATA_MEM_SIZE_SET(p_if_data, p_data_v3->phy_mem_size__byte);

	p_if_data->pcie_if_data.vers_cntrl = p_data_v3->vers_cntrl & DSL_GFAST_PMI_PLATFORM_DATA_VERS_MASK;
	p_if_data->pcie_if_data.irq = p_data_v3->irq;
	p_if_data->pcie_if_data.pci_vendor_id = p_data_v3->pci_vendor_id;
	p_if_data->pcie_if_data.pci_device_id = p_data_v3->pci_device_id;

	/* Register PMI related callback functions within the PCIe EP driver to
	   export this functions to other modules */
	pmi_platform_data_cb_set_v3(p_if_data, p_data_v3);

	/* Take over PCIe EP callback functions
	*/
	if (p_data_v3->pcie_ep_cb.f_cb_pmi_op)
		{p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_pmi_operation =
			p_data_v3->pcie_ep_cb.f_cb_pmi_op;}
	if (p_data_v3->pcie_ep_cb.f_cb_dp_op)
		{p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation =
			p_data_v3->pcie_ep_cb.f_cb_dp_op;}

	return 0;
#else
	pr_info("PMI[--]: ERROR pmi_platform_probe (v3), %s - platform data version V3 received, but not compiled in\n",
		DSL_GFAST_PMI_PLATFORM_DRV_NAME);

	return -1;
#endif	/* #if (DSL_PMI_PLATFORM_DATA_VERSION_USED && DSL_PMI_PLATFORM_DATA_HAVE_V3) */
}

#endif	/* (defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3 == 1)) */
#endif	/* #if (DSL_PMI_SUPPORT_LINUX_PLATFORM_DRV == 1) */

static void pmi_exit__instance_terminate_all(void)
{
	IFX_int_t dev_num, inst_num;
	struct dsl_pmi_dev_context_s *p_device = IFX_NULL;
	struct dsl_pmi_user_instance_s *p_instance = IFX_NULL;
	struct file *filp = IFX_NULL;

	/* step over all devices */
	for (dev_num = 0; dev_num < DSL_PMI_G_CFG_USED_DEVS; dev_num++)
	{
		if (!p_dsl_pmi_drv_dev_context[dev_num])
			{continue;}
		p_device = p_dsl_pmi_drv_dev_context[dev_num];

		/* step over the device instances */
		for (inst_num = 0; inst_num < DSL_PMI_MAX_OPEN; inst_num++)
		{
			if (p_device->p_inst[inst_num] == IFX_NULL)
				{continue;}
			filp = (struct file *)p_device->p_inst[inst_num]->p_inst_filp;
			if (filp == IFX_NULL)
				{continue;}

			/* take it out and remove it from the OS device */
			(void)drv_pmi_cfg_lock_get();
			p_instance = (struct dsl_pmi_user_instance_s *)filp->private_data;
			filp->private_data = IFX_NULL;
			(void)drv_pmi_cfg_lock_release();

			if (p_instance)
			{
				pmi_instance_info_show("Close Inst", p_instance, dev_num);
				(void)drv_pmi_instance_close(&p_instance);
			}
		}
	}

	return;
}

/* stop and release PMI Driver resources
   - FW debug buffer: if enabled send release msg to the FW
   - set the exit indication
     --> wakeup all remaining user
     --> trigger a re-scheduling
   - close / terminate all user instances
   - close all internal instances
   - stop PMI periodic polling task
   - unregister PMI callbacks
   - set all devices to OoO
*/
static int pmi_exit__release(void)
{
	IFX_uint8_t i;
	struct dsl_drv_pmi_if_data_s *p_if_data = IFX_NULL;

	DSL_PMI_FCT_TRACE;
	/* dump_stack(); */

#	if (DSL_PMI_SUPPORT_FW_DBG_BUF == 1)
	(void)pmi_fw_dbg_buf_release_all();
	DSL_PMI_FCT_TRACE_STR("pmi_fw_dbg_buf_release_all() done");
#	endif

	pmi_instance_info_show_all();
	g_dsl_pmi_exit_activ = 1;

#	if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
	/* first - stop polling threads or IRQ */
	for (i = 0; i < DRV_PMI_N_PERIODIC_THREADS; i++)
	{
		(void)drv_pmi_irqpoll_thr_shutdown(i);
	}
	DSL_PMI_FCT_TRACE_STR("drv_pmi_irqpoll_thr_stop() done");
#	endif

	/* Todo - wakeup all waiting user */
	drv_pmi_dev_wakeup_all();
	schedule();

	/* close / terminate all user instances */
	pmi_exit__instance_terminate_all();

	/* close all internal instances */
	DSL_PMI_FCT_TRACE_STR("drv_pmi_internal_inst_close_all(b_lock=1)");
	(void)drv_pmi_internal_inst_close_all(/*b_lock =*/ 1);

#if (DSL_PMI_SUPPORT_THERMAL == 1)
	/* unregister the temperature device */
	pmi_thermal_unregister();
#endif

	DSL_PMI_FCT_TRACE_STR("drv_pmi_internal_inst_therm_close_all(b_lock=1)");
	(void)drv_pmi_internal_inst_therm_close_all(/*b_lock =*/ 1);

	(void)drv_pmi_cfg_lock_get();

	p_if_data = DSL_PMI_GLB_IF_DATA_GET(0);
#	if (DSL_PMI_SUPPORT_LINUX_PLATFORM_DRV == 1)
	switch (p_if_data->pcie_if_data.vers_cntrl & DSL_GFAST_PMI_PLATFORM_DATA_VERS_MASK)
	{
#	if (defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2 == 1))
	case DSL_GFAST_PMI_PLATFORM_DATA_VERS_V2:
		/* unregister PMI global callbacks */
		(void)pmi_platform_data_cb_set_v2(p_if_data, IFX_NULL);
		break;
#	endif
#	if (defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3 == 1))
	case DSL_GFAST_PMI_PLATFORM_DATA_VERS_V3:
		/* unregister PMI global callbacks */
		(void)pmi_platform_data_cb_set_v3(p_if_data, IFX_NULL);
		break;
#	endif
	default:
		break;
	}
#	endif

	/* cleanup all devices and set to out-of-order state, if previously initialized*/
	if (g_dsl_pmi_drv_config_locked)
		{(void)drv_pmi_dev_state_ooo_all(1);}

	(void)drv_pmi_cfg_lock_release();

	if (g_dsl_pmi_exit_activ)
	{
		/* rmmod is triggered:
		   - wake up all instances
		   - clean up and remove the instances here
		*/
		/* drv_pmi_dev_wakeup_all(); */
		/* clarify - scheduling required
		schedule(); */
		/* pmi_exit__instance_terminate_all(); */
	}

	return 0;
}


#if (DSL_PMI_SUPPORT_LINUX_PLATFORM_DRV == 1)

/*
   - check platfrom data
     - available, valid (size check)
   - take over platform data
   - PMI driver Setup
     - basic init PMI device (based on received platform data)
     - create PMI device
     -
   -
*/
static int pmi_platform_probe(
	struct platform_device *pdev)
{
	int b_get_data_done = 0;
	struct dsl_drv_pmi_if_data_s *p_if_data = IFX_NULL;

	DSL_PMI_FCT_TRACE;

	if (pdev == NULL)
	{
		pr_info("PMI[--]: pmi_platform_probe, missing device data\n");
		return -1;
	}
	if (pdev->dev.platform_data == NULL)
	{
		pr_info("PMI[--]: pmi_platform_probe, missing platform data\n");
		return -1;
	}

	g_dsl_pmi_exit_activ = 0;
	(void)drv_pmi_cfg_lock_get();
	p_if_data = DSL_PMI_GLB_IF_DATA_GET(0);

#	if defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2 == 1)
	{
		struct drv_pmi_platform_data_v2_s *p_data_v2 = pdev->dev.platform_data;

		if ((p_data_v2->struct_size == sizeof(struct drv_pmi_platform_data_v2_s)) &&
		    ((p_data_v2->vers_cntrl & DSL_GFAST_PMI_PLATFORM_DATA_VERS_MASK) == DSL_GFAST_PMI_PLATFORM_DATA_VERS_V2))
		{
			if (pmi_platform_data_get_v2(pdev, p_if_data, p_data_v2) == 0)
				{b_get_data_done = 1;}
		}
	}
#	endif
#	if defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3 == 1)
	{
		struct drv_pmi_platform_data_v3_s *p_data_v3 = pdev->dev.platform_data;

		if ((p_data_v3->struct_size == sizeof(struct drv_pmi_platform_data_v3_s)) &&
		    ((p_data_v3->vers_cntrl & DSL_GFAST_PMI_PLATFORM_DATA_VERS_MASK) == DSL_GFAST_PMI_PLATFORM_DATA_VERS_V3))
		{
			if (pmi_platform_data_get_v3(pdev, p_if_data, p_data_v3) == 0)
				{b_get_data_done = 1;}
		}
	}
#	endif
	if (!b_get_data_done)
	{
		struct drv_pmi_platform_data_s *p_data_v0 = pdev->dev.platform_data;
		pr_info("PMI[--]: ERROR pmi_platform_probe - no valid platform version found, given struct_size=%d)\n",
			p_data_v0->struct_size);
		(void)drv_pmi_cfg_lock_release();

		return -1;
	}

	DSL_PMI_IF_DATA_USE_CNT_SET(p_if_data, 0);
	DSL_PMI_IF_DATA_CTRL_SET(p_if_data, DRV_PMI_PCIE_IF_DATA_CNTRL__VALID);
	DSL_PMI_IF_DATA_STATE_SET(p_if_data, e_dsl_pmi_if_init);

	/* Bring back devices out of Out-of-Order state, if previously configured */
	if (g_dsl_pmi_drv_config_locked)
		{(void)drv_pmi_dev_state_ooo_all(0);}

	(void)drv_pmi_cfg_lock_release();

	return 0;
}

static void pmi_platform_remove(
	struct platform_device *pdev)
{
	DSL_PMI_FCT_TRACE;

	if (g_dsl_pmi_exit_activ)
	{
		pr_info("%s - exit already pending, skip\n", __func__);
		return;
	}

	(void)pmi_exit__release();
}

static void pmi_platform_shutdown(
	struct platform_device *pdev)
{
	DSL_PMI_FCT_TRACE;

	if (g_dsl_pmi_exit_activ)
	{
		pr_info("%s - exit already pending, skip\n", __func__);
		return;
	}

	pmi_exit__release();
	return;
}

static int fw_file_check(
	char *p_fw_file_path
)
{
	unsigned int kern_path_flags = 0;
	struct path path;
	/* fw_full_path will collect standard fw path,
	   fw dir name and fw file name */
	char fw_full_path[3 * DSL_PMI_FW_FILE_NAME_LEN_MAX] = { 0 };

	DSL_PMI_FCT_TRACE;

	snprintf(fw_full_path, sizeof(fw_full_path),
		"%s/%s", "/lib/firmware", p_fw_file_path);

	if (kern_path(fw_full_path, kern_path_flags, &path))
    {
        pr_err("%s - kern_path (%s) failed!\n",
            __func__, fw_full_path);
        return -1;
    }
    else if (S_ISLNK(path.dentry->d_inode->i_mode))
    {
        pr_err("%s - symlink detected (%s)!\n",
            __func__, fw_full_path);
        return -1;
    }
    else if (path.dentry->d_inode->i_nlink > 1)
    {
        pr_err("%s - hardlink detected (%s) %d > 1!\n",
            __func__, fw_full_path, path.dentry->d_inode->i_nlink);
        return -1;
    }

	return 0;
}

static struct platform_driver platform_driver_pmi = {
	.probe = pmi_platform_probe,
	.remove = pmi_platform_remove,
	.shutdown = pmi_platform_shutdown,
	.driver = {
		.name = DSL_GFAST_PMI_PLATFORM_DRV_NAME,
		.owner = THIS_MODULE,
	},
};

#endif /* #if (DSL_PMI_SUPPORT_LINUX_PLATFORM_DRV == 1) */

IFX_int_t dsl_pmi_register_isr(
	IFX_uint_t irq_num,
	struct dsl_pmi_dev_context_s *p_device)
{
#if (DSL_PMI_SUPPORT_IRQ == 1)
	PMI_USR_ERR(PMI, ("DSL PMI - register isr, not implemented" PMI_CRLF));
	return PMI_ERR(RET_PMI_NOT_SUPPORTED);
#else
	PMI_USR_ERR(PMI, ("DSL PMI - register isr, not supported" PMI_CRLF));
	return PMI_ERR(RET_PMI_NOT_SUPPORTED);
#endif
}


IFX_int_t dsl_pmi_register_devices(
	IFX_uint8_t n_used_devs)
{
	int result = 0;
	IFX_uint8_t dev_num;
	struct device *p_pmi_dev;
	IFX_char_t buf[64];
	dev_t curr_dev;

	DSL_PMI_FCT_TRACE;

	if (IS_ERR(p_pmi_class))
	{
		PMI_USR_ERR(PMI, ("reg devs - dev class invalid" PMI_CRLF));
		return PMI_ERR(RET_PMI_CREATE);
	}

	for (dev_num = 0; dev_num < n_used_devs; dev_num++)
	{
		if (dev_num == 0)
			continue;   /* first device, init already done in pmi_init__basic() */

		if (!p_pmi_devices[dev_num] && !p_pmi_cdevs[dev_num])
		{
			p_pmi_cdevs[dev_num] = cdev_alloc();
			if (p_pmi_cdevs[dev_num] != IFX_NULL)
			{
				p_pmi_cdevs[dev_num]->ops = &pmi_fops;
				p_pmi_cdevs[dev_num]->owner = THIS_MODULE;
			}
			else
			{
				PMI_USR_ERR(PMI, ("reg devs - can't alloc cdev <dev_node=%d>"
						  PMI_CRLF, MINOR(pmi_first_dev) + dev_num));
				return PMI_ERR(RET_PMI_OS);
			}

			curr_dev = MKDEV(MAJOR(pmi_first_dev), MINOR(pmi_first_dev) + dev_num);

			result = cdev_add(p_pmi_cdevs[dev_num], curr_dev, 1);
			if (result < 0)
			{
				cdev_del(p_pmi_cdevs[dev_num]);
				p_pmi_cdevs[dev_num] = IFX_NULL;

				PMI_USR_ERR(PMI, ("reg devs - can't add cdev <dev_node=%d> to system (result=%d)" PMI_CRLF,
					MINOR(curr_dev), result));
				return PMI_ERR(RET_PMI_OS);
			}

			pmios_sprintf(buf, "%s_%s%d", DRV_DSL_PMI_NAME, DRV_DSL_PMI_DEV_NAME_PREFIX, dev_num);
			p_pmi_dev = device_create(p_pmi_class, NULL, curr_dev, NULL, buf);
			if (IS_ERR(p_pmi_dev))
			{
				cdev_del(p_pmi_cdevs[dev_num]);
				p_pmi_cdevs[dev_num] = IFX_NULL;

				result = PTR_ERR(p_pmi_dev);
				PMI_USR_ERR(PMI, ("reg devs - can't create device <%s> (result=%d)" PMI_CRLF,
					buf, result));
				return PMI_ERR(RET_PMI_OS);
			}

			(void)drv_dsl_gfast_pmi_sysfs_register(p_pmi_dev);

			p_pmi_devices[dev_num] = p_pmi_dev;
		}
	}

	return IFX_SUCCESS;
}

IFX_int_t dsl_pmi_fw_img_buffer_alloc(
	const IFX_uint8_t dev_num,
	const IFX_uint_t mem_size_byte,
	IFX_uint8_t **pp_fw_buf)
{
	int retval = 0;
	IFX_uint8_t *p_buf = IFX_NULL;
#if (DSL_PMI_SUPPORT_MEMORY_PROTECTION == 1)
	struct mxl_fw_dl_data data = { 0 };

	data.sai = -1; /* SAI of the HW module */
	data.opt = MXL_FW_OPT_SKIP_FWRULE | MXL_FW_OPT_SKIP_HW_FWRULE;
	p_buf = (IFX_uint8_t *)mxl_soc_alloc_firmware_buf(
		p_pmi_devices[dev_num], DSL_PMI_ROUNDUP4K(mem_size_byte), &data);
#else
	p_buf = (IFX_uint8_t *)pmios_memalloc(mem_size_byte);
#endif
	if (!p_buf)
	{
		return IFX_ERROR;
	}

#if (DSL_PMI_SUPPORT_MEMORY_PROTECTION == 1)
	/* set buffer writable */
	retval = dsl_pmi_fw_img_buffer_unprotect(
		/*dev_num*/0, &p_buf, DSL_PMI_ROUNDUP4K(mem_size_byte));
	if (retval < 0)
	{
		(void)dsl_pmi_fw_img_buffer_free(dev_num, &p_buf, mem_size_byte);
		return IFX_ERROR;
	}
#endif

	*pp_fw_buf = p_buf;

	return retval;
}

#if (DSL_PMI_SUPPORT_MEMORY_PROTECTION == 1)
IFX_int_t dsl_pmi_fw_img_buffer_protect(
	const IFX_uint8_t dev_num,
	IFX_uint8_t **pp_fw_buf,
	const IFX_uint_t mem_size_byte)
{
	int retval = 0;
	struct mxl_fw_dl_data data = { 0 };

	data.sai = -1; /* SAI of the HW module */
	retval = mxl_soc_request_protect_buf(p_pmi_devices[dev_num],
		(const void*)*pp_fw_buf, mem_size_byte, &data);
	if (retval < 0)
	{
		pr_info("%s - FW buffer protection failed!" PMI_CRLF,
			__func__);
		return IFX_ERROR;
	}

	return IFX_SUCCESS;
}

PMI_STATIC IFX_int_t dsl_pmi_fw_img_buffer_unprotect(
	const IFX_uint8_t dev_num,
	IFX_uint8_t **pp_fw_buf,
	const IFX_uint_t mem_size_byte)
{
	int retval = 0;
	struct mxl_fw_dl_data data = { 0 };

	data.sai = -1; /* SAI of the HW module */
	retval = mxl_soc_request_unprotect_buf(p_pmi_devices[dev_num],
		(const void*)*pp_fw_buf, mem_size_byte, &data);
	if (retval < 0)
	{
		pr_info("%s - FW buffer unprotection failed!" PMI_CRLF,
			__func__);
		return IFX_ERROR;
	}

	return IFX_SUCCESS;
}
#endif /* (DSL_PMI_SUPPORT_MEMORY_PROTECTION == 1) */

IFX_void_t dsl_pmi_fw_img_buffer_free(
	const IFX_uint8_t dev_num,
	IFX_uint8_t **pp_fw_buf,
	IFX_uint_t fw_buf_size_byte)
{
#if (DSL_PMI_SUPPORT_MEMORY_PROTECTION == 1)
	struct mxl_fw_dl_data data = { 0 };

	mxl_soc_free_firmware_buf(p_pmi_devices[dev_num],
		(const void*)*pp_fw_buf, DSL_PMI_ROUNDUP4K(fw_buf_size_byte), &data);
#else
	pmios_memfree(*pp_fw_buf);
#endif
}

IFX_int_t dsl_pmi_fw_file_load(
	const IFX_uint8_t dev_num,
	const IFX_char_t *p_dir_name,
	const IFX_char_t *p_file_name,
	const IFX_uint_t fullname_len,
	IFX_char_t *p_full_name,
	IFX_uint_t *p_data_size_byte,
	IFX_uint8_t **pp_data)
{
	int retval = 0;
	IFX_uint8_t *p_data = IFX_NULL;
	const struct firmware *p_firmware;

	snprintf(p_full_name, fullname_len,
		"%s/%s", (p_dir_name) ? p_dir_name : ".", p_file_name);
	if (fw_file_check(p_full_name) != 0)
	{
		pr_info("%s - firmware check (%s) failed!" PMI_CRLF,
			__func__, p_full_name);
		return IFX_ERROR;
	}

	if ((retval = request_firmware(
			&p_firmware, p_full_name, p_pmi_devices[dev_num])) != 0)
	{
		pr_info("%s - firmware load (%s) failed!" PMI_CRLF,
			__func__, p_full_name);
		return IFX_ERROR;
	}

	/*
		ToDo - check FW size against min size
	*/

	if (dsl_pmi_fw_img_buffer_alloc(
			dev_num, p_firmware->size, &p_data) != IFX_SUCCESS)
	{
		pr_info("%s - mem alloc failed (size=%zu)!" PMI_CRLF,
			__func__, p_firmware->size);
		retval = IFX_ERROR;
	}
	else
	{
		if (*pp_data != NULL)
		{
			if (*p_data_size_byte)
				dsl_pmi_fw_img_buffer_free(dev_num, pp_data, *p_data_size_byte);
			else
				pmios_memfree(*pp_data);
		}

		pmios_memcpy(p_data, p_firmware->data, p_firmware->size);
		*pp_data = p_data;
		*p_data_size_byte = (unsigned int)p_firmware->size;
	}
	release_firmware(p_firmware);

	return retval;
}

#if (DSL_PMI_SUPPORT_THERMAL == 1)
static int pmi_thermal_zone_get_temp(void *p_data,  int *p_temperature)
{
	struct pmi_thermal *p_thermal = p_data;
	struct dsl_pmi_user_instance_s *p_instance;
	unsigned int dev_num;
	int res = 0;
	
	DSL_PMI_FCT_TRACE;

	if (!p_data)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - %s: invalid data ptr" PMI_CRLF,
			__func__));
		return -1;
	}

	if (!p_temperature)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - %s: invalid temperature ptr" PMI_CRLF,
			__func__));
		return -1;
	}

	*p_temperature = THERMAL_TEMP_INVALID;

	dev_num = p_thermal->dev_idx;

	if (dev_num >= DSL_PMI_G_CFG_USED_DEVS)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - %s: invalid device num %d" PMI_CRLF,
			__func__, dev_num));
		return -1;
	}

	p_instance = p_dsl_pmi_drv_internal_inst_therm[dev_num];
	if (!p_instance)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - %s: invalid instance ptr" PMI_CRLF,
			__func__));
		return -1;
	}

	res = pmi_fw_temp_read_msg_send(p_instance, p_temperature);
	return res;
}

static struct thermal_zone_of_device_ops tzd_ops = {
	.get_temp = pmi_thermal_zone_get_temp
};

static void pmi_thermal_thermal_zone_register(struct pmi_thermal *p_thermal)
{
	struct device *p_dev = p_thermal->p_pmi_dev;
	struct device_node *p_np;
	
	DSL_PMI_FCT_TRACE;

	/* check if already registered */
	if (p_thermal->tzd)
	{
		PMI_USR_DBG(PMI, PMI_PRN_NORMAL,
			("DRV_PMI: Thermal zone already registered" PMI_CRLF));
		return;
	}

	/* */
	if (!p_dev->of_node) {
		/* PCI  device has no node in the DT, search for compatible devices */
		for_each_compatible_node(p_np, NULL, "mxl,vrx") {
			/* unsigned int dev_idx; 
			
			if (of_property_read_u32(p_np, "index", &dev_idx) == 0) {
				if (dev_idx == p_thermal->dev_idx) {*/
					pr_warn("WR: %s:  found DT node for PCI dev!!!! \n", __func__);
					p_dev->of_node = of_node_get(p_np);
					break;
			/*	}
			}*/
		}
	}

	if (!p_dev->of_node)
		return;

	p_thermal->tzd =
		devm_thermal_zone_of_sensor_register(p_dev, 0, p_thermal, &tzd_ops);
	if (IS_ERR(p_thermal->tzd)) {
		PMI_USR_ERR(PMI, ("PMI Failed to register thermal zone device"
		       "( err %ld)", PTR_ERR(p_thermal->tzd)));
		p_thermal->tzd = NULL;
	}

	return; 
}

static void pmi_thermal_thermal_zone_unregister(struct pmi_thermal *p_thermal)
{
	DSL_PMI_FCT_TRACE;

	if (!p_thermal->tzd)
		return;

	if (p_thermal->tzd) {
		PMI_USR_DBG(PMI, PMI_PRN_NORMAL,
			("PMI Unregistering thermal zone device %d" PMI_CRLF,
			p_thermal->dev_idx));
		thermal_zone_device_unregister(p_thermal->tzd);
		p_thermal->tzd = NULL;
	}
}

static void pmi_thermal_unregister()
{
	unsigned int i;

	DSL_PMI_FCT_TRACE;

	for (i = 0; i < DSL_PMI_G_CFG_USED_DEVS; i++)
		pmi_thermal_thermal_zone_unregister(&thermal[i]);
}

IFX_int_t dsl_pmi_thermal_device_init(
	const IFX_uint8_t dev_num)
{
	DSL_PMI_FCT_TRACE;

	if (dev_num >= DSL_PMI_MAX_SUPPORTED_DEVICES)
	{
		PMI_USR_ERR(PMI, ("PMI[xx]: thermal init - max. device number exceeded" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	if (p_pmi_devices[dev_num])
	{
		if (drv_pmi_internal_dev_therm_open(dev_num))
		{		
			PMI_USR_ERR(PMI,
				("PMI[%02d]: %s - opening  instance for therm failed !" PMI_CRLF,
				dev_num, __func__));
			return PMI_ERR(RET_PMI_OP_FAILED);
		}
	}

	return IFX_SUCCESS;
}

IFX_void_t dsl_pmi_thermal_device_register(
	const IFX_uint8_t dev_num)
{
	DSL_PMI_FCT_TRACE;

	if (dev_num >= DSL_PMI_G_CFG_USED_DEVS)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - %s: invalid device num %d" PMI_CRLF,
			__func__, dev_num));
		return;
	}

	if (IS_ERR(p_pmi_devices[dev_num]))
	{
		PMI_USR_ERR(PMI, ("DSL PMI - %s: invalid device ptr" PMI_CRLF,
			__func__));
		return;
	}

	if (thermal[dev_num].p_pmi_dev == IFX_NULL ||
		 thermal[dev_num].dev_idx == -1)
	{
		thermal[dev_num].p_pmi_dev = p_pmi_devices[dev_num];
		thermal[dev_num].dev_idx = dev_num;
	}

	PMI_INT_DBG(PMI, PMI_PRN_LOW,
		("DSL PMI - %s: device %d ptr %p \n", __func__,
		dev_num, p_pmi_devices[dev_num]));

	pmi_thermal_thermal_zone_register(&thermal[dev_num]);
}

IFX_int_t dsl_pmi_thermal_zone_get_temp(
	IFX_uint8_t dev_num,
	IFX_int_t *p_temperature)
{
	if (dev_num >= DSL_PMI_MAX_SUPPORTED_DEVICES ||
		p_temperature == IFX_NULL ||
		thermal[dev_num].p_pmi_dev == IFX_NULL ||
		thermal[dev_num].dev_idx == -1)
	{
		return -1;
	}

	return pmi_thermal_zone_get_temp((void *)&thermal[dev_num], p_temperature);
}

IFX_void_t dsl_pmi_thermal_device_unregister(
	const IFX_uint8_t dev_num)
{
	DSL_PMI_FCT_TRACE;

	if (dev_num >= DSL_PMI_G_CFG_USED_DEVS)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - %s: invalid device num %d" PMI_CRLF,
			__func__, dev_num));
		return;
	}

	pmi_thermal_thermal_zone_unregister(&thermal[dev_num]);

	thermal[dev_num].p_pmi_dev = IFX_NULL;
	thermal[dev_num].dev_idx = -1;
}

#endif /*DSL_PMI_SUPPORT_THERMAL */

/*
   - basic init PMI device (common, global data structures)
   - register char dev, driver class
     --> device create within the probe (per instance)
*/
static int __init drv_dsl_gfast_pmi_init(void)
{
	int retval = 0;

	pr_info("%s" PMI_CRLF, &g_dsl_pmi_drv_whatversion[4]);
	pr_info("(c) Copyright 2016, Intel Deutschland GmbH" PMI_CRLF);

	g_dsl_pmi_exit_activ = 0;
	if ((retval = pmi_init__basic()) < 0)
		{return retval;}

#if (DSL_PMI_SUPPORT_LINUX_PLATFORM_DRV == 1)
	if ((retval = platform_driver_register(&platform_driver_pmi)) < 0)
	{
		pmi_exit__basic();
		return retval;
	}
#endif

#if (DSL_PMI_HAVE_SPI_MODE == 1)
	(void)pmi_drv_spi_init();
#endif

	return 0;
}
module_init (drv_dsl_gfast_pmi_init);

static void __exit drv_dsl_gfast_pmi_exit(void)
{
	pr_info("%s: %s driver unloaded\n", __func__, DRV_DSL_PMI_NAME);

	/* g_dsl_pmi_exit_activ = 1; */

#if (DSL_PMI_SUPPORT_LINUX_PLATFORM_DRV == 1)
	/* the platform device unreg will trigger the pmi_exit__release() call */
	platform_driver_unregister(&platform_driver_pmi);
#endif

#if (DSL_PMI_HAVE_SPI_MODE == 1)
	(void)pmi_exit__release();
	(void)pmi_drv_spi_exit();
#endif

	/* check: device release done ?
	   unregister platform device should trigger device release ?
	*/

	/* release driver setup */
	pmi_exit__basic();

	return;
}
module_exit (drv_dsl_gfast_pmi_exit);


MODULE_AUTHOR("www.intel.com");
MODULE_DESCRIPTION("Intel(R) VRX618 DSL/G-FAST PMI Driver");
#if (LINUX_VERSION_CODE < KERNEL_VERSION(5,15,0))
MODULE_SUPPORTED_DEVICE("VRX618 DSL/G-FAST PMI Interface");
#endif
MODULE_LICENSE("Dual BSD/GPL");

#endif	/* #if defined(LINUX) && defined(__KERNEL__) */
