/****************************************************************************

         Copyright (c) 2020 - 2021, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   DSL Phy Management Interface (PMI), IFXOS DevIO
*/

#if (defined(IFXOS_USE_DEV_IO) && (IFXOS_USE_DEV_IO == 1))


#include "ifx_types.h"
#include "drv_dsl_pmi_config.h"
#include "drv_dsl_pmi_osmap.h"
#include "drv_dsl_pmi_debug.h"


#include "ifxos_event.h"
#include "ifxos_select.h"
#include "ifxos_device_io.h"

#include "drv_dsl_pmi_devio.h"
#include "drv_dsl_pmi_interface.h"
#include "drv_dsl_pmi_error.h"
#include "drv_dsl_pmi_ioctl_fct.h"
#include "drv_dsl_pmi_api.h"

#if (DSL_PMI_SIMULATION == 1)
#	include "pmi_sim_orion_if.h"
#	include "pmi_sim_platform_if.h"
#endif

/* ============================================================================
   Macros
   ========================================================================= */

#ifdef PMI_STATIC
#undef PMI_STATIC
#endif

#ifdef DSL_PMI_DEBUG
#define PMI_STATIC
#else
#define PMI_STATIC   static
#endif

#ifndef PMI_OS_DRV_BASE_DIR
#	define PMI_OS_DRV_BASE_DIR "dev"
#endif

/* ==========================================================================
   Local function declarations (DevIO)
   ========================================================================== */

#if (DSL_PMI_SUPPORT_IRQ == 1)

#endif

PMI_STATIC IFX_long_t pmi_open(
	void *device,
	const IFX_char_t *appendix);

PMI_STATIC IFX_int_t pmi_release(
	void *pprivate);

PMI_STATIC IFX_int_t pmi_read(
	void *pprivate,
	IFX_char_t *pDst,
	const IFX_int_t nLength);

PMI_STATIC IFX_int_t pmi_write(
	void *pprivate,
	const IFX_char_t *pSrc,
	const IFX_int_t nLength);

PMI_STATIC IFX_int_t pmi_poll(
	void *pprivate);

PMI_STATIC IFX_int_t pmi_ioctl(
	void *pprivate,
	IFX_uint_t cmd,
	IFX_ulong_t arg);


/* ==========================================================================
   Local variables declarations (LINUX)
   ========================================================================== */

struct pmi_dev_handle_s
{
	IFX_int_t dev_num;
};

static struct pmi_dev_handle_s pmi_dev_handle[DSL_PMI_MAX_SUPPORTED_DEVICES];
static IFX_int_t g_pmi_drv_number = -1;

#if (DSL_PMI_SUPPORT_THERMAL == 1)
struct thermal_zone_device {
	IFX_int_t dev_num;
};
struct pmi_thermal {
	struct pmi_dev_handle_s *p_pmi_dev;
	struct thermal_zone_device *tzd;
	int dev_idx;
};

static struct pmi_thermal thermal[DSL_PMI_MAX_SUPPORTED_DEVICES]
	= { {IFX_NULL, IFX_NULL, -1} };
#endif

#ifdef DEBUG_PMI
static IFX_uint32_t debug_level = 0x333333 /* PMI_PRN_HIGH */;
#else
static IFX_uint32_t debug_level = 0x444444 /* PMI_PRN_OFF */;
#endif

/* ============================================================================
   PMI driver interrupt functions (LINUX) - wrapping
   ========================================================================= */

/* ============================================================================
   Local function declaration (LINUX)
   ========================================================================= */

#if (DSL_PMI_SIMULATION == 1)

#if (defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2 == 1)) || \
    (defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3 == 1))

static int sim_pmi_fct_cb_pmi_op(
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
#endif

/*
   Simulation: probe devices:
   --> physical and virtual address
*/
static IFX_int_t pmi_dev_probe_sim(
	IFX_uint_t pcie_devid,
	struct dsl_drv_pmi_if_data_s *p_if_data)
{
	struct pmi_sim_device_pcie_if_s dev_probe;

	pmios_memset(&dev_probe, 0x0, sizeof(struct pmi_sim_device_pcie_if_s));
	if (pmi_sim_platform_probe(pcie_devid, &dev_probe) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("DSL PMI[xx]: device probing failed (PCIe devId = %d)" PMI_CRLF,
			pcie_devid));
		return PMI_ERR(RET_PMI_NODEV);
	}

	DRV_PMI_IF_DATA_PHY_ADDR_P_SET(p_if_data, dev_probe.p_dev_addr_phy);
	DRV_PMI_IF_DATA_MEM_SIZE_SET(p_if_data, dev_probe.size_byte);
	DRV_PMI_IF_DATA_VIRT_ADDR_P_SET(p_if_data, dev_probe.p_dev_addr_virt);

	DSL_PMI_IF_DATA_USE_CNT_SET(p_if_data, 0);
	DSL_PMI_IF_DATA_CTRL_SET(p_if_data, DRV_PMI_PCIE_IF_DATA_CNTRL__VALID);
	DSL_PMI_IF_DATA_STATE_SET(p_if_data, e_dsl_pmi_if_init);

#if (DSL_PMI_HAVE_PCIE_MODE == 1)
	p_if_data->pcie_if_data.vers_cntrl = dev_probe.vers_cntrl;
	p_if_data->pcie_if_data.pci_vendor_id = dev_probe.pcie_vendorid;
	p_if_data->pcie_if_data.pci_device_id = dev_probe.pcie_devid;
	p_if_data->pcie_if_data.irq = 9999;

#if (defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2 == 1)) || \
    (defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3 == 1))
	/* keep register callback function (for unregistration) and register PMI global function */
	if (dev_probe.pcie_ep_pmi_cb_register.f_register_cb_pmi_operation)
	{
		p_if_data->pcie_if_data.pcie_register_cb_v1.f_register_cb_pmi_operation =
			dev_probe.pcie_ep_pmi_cb_register.f_register_cb_pmi_operation;
		(void)dev_probe.pcie_ep_pmi_cb_register.f_register_cb_pmi_operation(
			sim_pmi_fct_cb_pmi_op);
	}

	/* Take over PCIe EP callback functions
	*/
	if (dev_probe.pcie_ep_cb.f_cb_pcie_pmi_operation)
	{
		p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_pmi_operation =
			dev_probe.pcie_ep_cb.f_cb_pcie_pmi_operation;
	}

	if (dev_probe.pcie_ep_cb.f_cb_pcie_dp_operation)
	{
		p_if_data->pcie_if_data.pcie_cb_fct_v1.f_cb_pcie_dp_operation =
			dev_probe.pcie_ep_cb.f_cb_pcie_dp_operation;
	}
#endif
#endif

	return IFX_SUCCESS;
}
#endif	/* #if (DSL_PMI_SIMULATION == 1) */


/*
   probe devices:
   --> physical and virtual address
*/
static IFX_int_t pmi_dev_probe(
	IFX_uint_t n_pcie_if)
{
	IFX_int_t retval = IFX_SUCCESS;
	IFX_uint_t i;

	struct dsl_drv_pmi_if_data_s *p_if_data = IFX_NULL;

	(void)drv_pmi_cfg_lock_get();
	for (i = 0; i < n_pcie_if; i++)
	{
		if (!DSL_PMI_GLB_IF_NUM_ISVALID(i))
			{continue;}
		p_if_data = DSL_PMI_GLB_IF_DATA_GET(i);
		if (DSL_PMI_IF_DATA_INUSE(p_if_data))
			{continue;}
#		if (DSL_PMI_SIMULATION == 1)
		retval = pmi_dev_probe_sim(i, p_if_data);
#		endif
	}
	(void)drv_pmi_cfg_lock_release();

	return retval;
}



#if (DSL_PMI_SUPPORT_IRQ == 1)


#endif	/* #if (DSL_PMI_SUPPORT_IRQ == 1) */

/**
   Open a device from the OS open call.

\param
   device private device data
\param
   appendix remaing part of string used during open()

\return
   NULL - on failure,
   non zero value on success
*/
PMI_STATIC IFX_long_t pmi_open(
	void *device,
	const IFX_char_t *appendix)
{
	IFX_int_t retval;
	IFX_uint8_t dev_num;
	struct pmi_dev_handle_s *p_handle = (struct pmi_dev_handle_s *)device;
	struct dsl_pmi_user_instance_s *p_instance = IFX_NULL;

	dev_num = (IFX_uint8_t)p_handle->dev_num;
	if (dev_num >= DSL_PMI_G_CFG_USED_DEVS)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - open, invalid device num %d" PMI_CRLF, dev_num));
		errno = PMI_ERR(RET_PMI_NODEV);
		return 0;
	}

	if (g_dsl_pmi_exit_activ)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - open dev[%d] instance failed - exit pending" PMI_CRLF,
			dev_num));
		errno = PMI_ERR(RET_PMI_CFG_SHUTDOWN);
		return 0;
	}

	retval = drv_pmi_instance_open(&p_instance, dev_num);
	if (retval)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - open, can't create dev[%d] instance" PMI_CRLF, dev_num));
		errno = retval;
		return 0;
	}

	return (IFX_long_t)p_instance;
}

/**
   Release (close) the device.

\param
   pprivate  private device data

\return
   IFX_SUCCESS - on success.
   IFX_ERROR - if privat dynamic data has be lost.
*/
PMI_STATIC IFX_int_t pmi_release(
	void *pprivate)
{
	struct dsl_pmi_user_instance_s *p_instance = (struct dsl_pmi_user_instance_s *)pprivate;

	if (p_instance)
		{return drv_pmi_instance_close(&p_instance);}

	errno = PMI_ERR(RET_PMI_NODEV);
	return IFX_ERROR;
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
PMI_STATIC IFX_int_t pmi_read(
	void *pprivate,
	IFX_char_t *pDst,
	const IFX_int_t nLength)
{
	errno = PMI_ERR(RET_PMI_NOT_SUPPORTED);
	return IFX_ERROR;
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
PMI_STATIC IFX_int_t pmi_write(
	void *pprivate,
	const IFX_char_t *pSrc,
	const IFX_int_t nLength)
{
	errno = PMI_ERR(RET_PMI_NOT_SUPPORTED);
	return IFX_ERROR;
}

/**
   Configuration / Control for the device.

\param
   pprivate private dynamic control data (per open instance)
\param
   cmd function id's
\param
   arg optional argument

\return
   0 and positive values - success,
   negative value - ioctl failed
*/
PMI_STATIC IFX_int_t pmi_ioctl(
	void *pprivate,
	IFX_uint_t cmd,
	IFX_ulong_t arg)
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
	p_instance = (struct dsl_pmi_user_instance_s *)pprivate;
	(void)drv_pmi_cfg_lock_release();

	if (p_instance == IFX_NULL)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - ioctl, no instance" PMI_CRLF));
		fio_args.cntrl.nerror = PMI_ERR(RET_PMI_CFG_INVALID);
		fio_args.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_cntrl_s);
		pmios_cpy_to_user((char *)arg, &fio_args, fio_args.cntrl.nlength);
		return IFX_ERROR;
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
		PMI_USR_ERR(PMI, ("DSL PMI - ioctl, invalid cmd" PMI_CRLF));
		fio_args.cntrl.nerror = cmd_retval;
		fio_args.cntrl.nlength = sizeof(struct dsl_pmi_ioctl_cntrl_s);
		goto PMI_IOCTL_END;
	}

	pmios_cpy_from_user(&fio_args, (char *)arg, size);
	if (fio_args.cntrl.nlength != size)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - ioctl, invalid cmd setup" PMI_CRLF));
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
   The select function of the driver.
   A user space program may sleep until the driver wakes it up.

\param
   pprivate private dynamic control data (per open instance)

\return
   = 1 data available
   = 0 no data
   < 0 error occurred
*/
PMI_STATIC IFX_int_t pmi_poll(
	void *pprivate)
{
	struct dsl_pmi_user_instance_s *p_instance = IFX_NULL;

	(void)drv_pmi_cfg_lock_get();
	if (!g_dsl_pmi_exit_activ)
		{p_instance = (struct dsl_pmi_user_instance_s *)pprivate;}
	(void)drv_pmi_cfg_lock_release();

	if (p_instance == IFX_NULL)
		return IFX_ERROR;
	else if (p_instance->p_device == IFX_NULL)
		return IFX_ERROR;

	if (p_instance->p_evt_data)
	{
		if (!pmios_vfifo_is_empty(&p_instance->p_evt_data->vfifo))
			return 1;
		else
			p_instance->p_device->b_evt_need_wakeup = IFX_TRUE;
	}

	return 0;
}


static int pmi_module_create__basic(void)
{
	IFX_uint8_t dev_num;
	IFX_int_t retval;
	char buf[64];

	if (drv_pmi_set_startup_params(debug_level) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - module create basic, set startup failed" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}

	PMI_USR_DBG(PMI, PMI_PRN_NORMAL, ("%s" PMI_CRLF, &g_dsl_pmi_drv_whatversion[4]));
	PMI_USR_DBG(PMI, PMI_PRN_NORMAL, ("(c) Copyright 2010, Lantiq Deutschland GmbH" PMI_CRLF));

	for (dev_num = 0; dev_num < DSL_PMI_MAX_SUPPORTED_DEVICES; dev_num++)
	{
		pmi_dev_handle[dev_num].dev_num = -1;
	}

	if (drv_pmi_basic_data_init() != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - module create basic, init data failed" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}

	g_pmi_drv_number = (IFX_int_t)DEVIO_driver_install(
		pmi_open, pmi_release, pmi_read, pmi_write, pmi_ioctl, pmi_poll);
	if (g_pmi_drv_number == IFX_ERROR)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - module create basic, can't install driver" PMI_CRLF));
		return PMI_ERR(RET_PMI_OS);
	}

	dev_num = 0;
	pmios_sprintf(buf, "/%s/%s_%s%d",
		PMI_OS_DRV_BASE_DIR, DRV_DSL_PMI_NAME, DRV_DSL_PMI_DEV_NAME_PREFIX, dev_num);
	if (DEVIO_device_add (
		&pmi_dev_handle[dev_num], buf, (unsigned int)g_pmi_drv_number) == (unsigned int)-1)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - module create basic, can't add control device" PMI_CRLF));
		retval = PMI_ERR(RET_PMI_OS);
		goto PMI_MODULE_CREATE__BASIC_ERROR;
	}
	pmi_dev_handle[dev_num].dev_num = (IFX_int_t)dev_num;

	return IFX_SUCCESS;

PMI_MODULE_CREATE__BASIC_ERROR:

	if (g_pmi_drv_number != -1)
	{
	    DEVIO_driver_remove ((unsigned int)g_pmi_drv_number, 1);
	    g_pmi_drv_number = -1;
	}

	return retval;
}

static void pmi_module_delete__basic(void)
{
	IFX_uint8_t dev_num, i;

	g_dsl_pmi_exit_activ = 1;

	drv_pmi_dev_wakeup_all();

#	if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
	/* first - stop polling threads or IRQ */
	for (i = 0; i < DRV_PMI_N_PERIODIC_THREADS; i++)
	{
		(void)drv_pmi_irqpoll_thr_shutdown(i);
	}
#	endif

	/* release the IRQ list */
	for (dev_num = 0; dev_num < DSL_PMI_G_CFG_USED_DEVS; dev_num++)
	{
		if (!p_dsl_pmi_drv_dev_context[dev_num])
			continue;
	}

	(void)drv_pmi_cfg_lock_get();
	/* additinal device cleanups and set to ooo state */
	if (g_dsl_pmi_drv_config_locked)
		{(void)drv_pmi_dev_state_ooo_all(1);}
	(void)drv_pmi_cfg_lock_release();

	/* release the devices */
	for (dev_num = 0; dev_num < DSL_PMI_G_CFG_USED_DEVS; dev_num++)
	{
		if (!p_dsl_pmi_drv_dev_context[dev_num])
			continue;

		(void)drv_pmi_device_delete(dev_num);
	}

	if (g_pmi_drv_number != -1)
	{
		for (dev_num = 0; dev_num < DSL_PMI_MAX_SUPPORTED_DEVICES; dev_num++)
		{
			if (pmi_dev_handle[dev_num].dev_num != -1)
			{
				DEVIO_device_delete (&pmi_dev_handle[dev_num]);
				pmi_dev_handle[dev_num].dev_num = -1;
			}
		}
		DEVIO_driver_remove ((unsigned int)g_pmi_drv_number, 1);
		g_pmi_drv_number = -1;
	}

	(void)drv_pmi_basic_data_release();

	return;
}


/**
   Initialize the module (support devfs - device file system)

\return
   Error code or 0 on success

\remarks
   Called by the kernel.
*/
int dsl_pmi_module_create(void)
{
	IFX_int_t retval;

	if (g_pmi_drv_number != -1)
	{
		PMI_USR_DBG(PMI, PMI_PRN_NORMAL, ("DSL PMI - module create already done" PMI_CRLF));
		return IFX_SUCCESS;
	}

	g_dsl_pmi_exit_activ = 0;

	if ((retval = pmi_module_create__basic()) != IFX_SUCCESS)
		{return retval;}

	/* Linux: Register Platform driver
	   Simulation: Probe interface data (from PMI Simulation) */

	if ((retval = pmi_dev_probe(DSL_PMI_MAX_SUPPORTED_PCI_IF)) != IFX_SUCCESS)
	{
		pmi_module_delete__basic();
		return retval;
	}

	return IFX_SUCCESS;
}

/**
   Clean up the module if unloaded.

\remarks
   Called by the kernel.
*/
int dsl_pmi_module_delete(void)
{

	PMI_USR_DBG(PMI, PMI_PRN_NORMAL, ("DSL GFAST PMI driver unload" PMI_CRLF));
	/* g_dsl_pmi_exit_activ = 1; */

	/* Linux: Unregister Platform driver
	   Simulation: relese interface data (from PMI Simulation) */

	/* check: device release done ?
	   unregister platform device should trigger device release ?
	*/

	/* release driver setup */
	pmi_module_delete__basic();

	return IFX_SUCCESS;
}

int dsl_pmi_module_create_cfg_set(
	unsigned int new_dbg_level)
{
	debug_level = new_dbg_level;
	return 0;
}

#if (DSL_PMI_HAVE_SPI_MODE == 1)

#if (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1)
extern IFX_int_t dsl_pmi_ftdi_if_set(IFX_int_t ftdi_if_num, IFX_void_t *p_ftdi_if);
#endif

int dsl_pmi_module_ftdi_if_set(
	int ftdi_if_num, void* p_ftdi_if)
{
#if (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1)
	return dsl_pmi_ftdi_if_set(ftdi_if_num, p_ftdi_if);
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}
#endif	/* #if (DSL_PMI_HAVE_SPI_MODE == 1) */


/* ============================================================================
   Global OS shared function
   ========================================================================= */

/**
   Register the additional devices after config is locked.

\param
   n_devices number of devices.

\return
   = 0 if success
   < 0 in case of error.
*/
IFX_int_t dsl_pmi_register_devices(
	IFX_uint8_t n_used_devs)
{
	IFX_uint8_t dev_num;
	IFX_char_t buf[64];

	if (g_pmi_drv_number != -1)
	{
		for (dev_num = 0; dev_num < n_used_devs; dev_num++)
		{
			if (dev_num == 0)
				{continue;}   /* first device, init already done in ive_init() */

			if (pmi_dev_handle[dev_num].dev_num == -1)
			{
				pmios_sprintf(buf, "/%s/%s_%s%d",
					PMI_OS_DRV_BASE_DIR, DRV_DSL_PMI_NAME, DRV_DSL_PMI_DEV_NAME_PREFIX, dev_num);
				if (DEVIO_device_add (
					&pmi_dev_handle[dev_num], buf,
					(unsigned int)g_pmi_drv_number) == (unsigned int)-1)
				{
					PMI_USR_ERR(PMI, ("DSL PMI - init, can't add device[%d]" PMI_CRLF, dev_num));
					return PMI_ERR(RET_PMI_OS);
				}
				pmi_dev_handle[dev_num].dev_num = (IFX_int_t)dev_num;
			}
		}
	}
	else
	{
		PMI_USR_ERR(PMI, ("DSL PMI - reg devs, no driver installed" PMI_CRLF));
		return PMI_ERR(RET_PMI_CREATE);
	}

	return IFX_SUCCESS;
}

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

IFX_int_t dsl_pmi_fw_img_buffer_alloc(
	const IFX_uint8_t dev_num,
	const IFX_uint_t mem_size_byte,
	IFX_uint8_t **pp_fw_buf)
{
	int retval = 0;
	IFX_uint8_t *p_buf = IFX_NULL;

	p_buf = (IFX_uint8_t *)pmios_memalloc(mem_size_byte);
	if (!p_buf)
	{
		retval = IFX_ERROR;
	}
	else
	{
		*pp_fw_buf = p_buf;
	}

	return retval;
}

IFX_void_t dsl_pmi_fw_img_buffer_free(
	const IFX_uint8_t dev_num,
	IFX_uint8_t **pp_fw_buf,
	IFX_uint_t fw_buf_size_byte)
{
	pmios_memfree(*pp_fw_buf);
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
	unsigned char *p_data;
	IFX_uint8_t *p_firmware = IFX_NULL;
	IFX_size_t n_firmware_size = 0;

	snprintf(p_full_name, fullname_len,
		"%s/%s", (p_dir_name) ? p_dir_name : ".", p_file_name);
	if ((retval = pmios_fileload(
			p_full_name, &p_firmware, &n_firmware_size)) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - firmware load (%s) failed" PMI_CRLF,
			p_full_name));
		return IFX_ERROR;
	}

	/*
		ToDo - check FW size against min size
	*/

	if ((p_data = pmios_memalloc(n_firmware_size)) == NULL)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - firmware mem alloc(%d) failed" PMI_CRLF,
			n_firmware_size));
		retval = IFX_ERROR;
	}
	else
	{
		if (*pp_data != NULL)
		{
			pmios_memfree((void *)*pp_data);
		}

		pmios_memcpy(p_data, p_firmware, n_firmware_size);
		*pp_data = p_data;
		*p_data_size_byte = (IFX_uint_t)n_firmware_size;
	}

	/* free local handle */
	if (p_firmware != IFX_NULL)
	{
		pmios_memfree(p_firmware);
		p_firmware = IFX_NULL;
	}

	return retval;
}

#if (DSL_PMI_SUPPORT_THERMAL == 1)
/*
	This is simulation of the pmi_thermal_zone_get_temp function
	in drv_dsl_pmi_linux.c
*/
static int pmi_thermal_zone_get_temp(void *p_data, int *p_temperature)
{
#define THERMAL_TEMP_INVALID -274000
	struct pmi_thermal *p_thermal = p_data;
	struct pmi_dev_handle_s *p_pmi_dev;
	struct dsl_pmi_user_instance_s *p_instance;
	unsigned int dev_num;
	int res = 0;

	*p_temperature = THERMAL_TEMP_INVALID;

	if (!p_data)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - %s: invalid data ptr" PMI_CRLF,
			__func__));
		return -1;
	}
	p_pmi_dev = p_thermal->p_pmi_dev;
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

static void pmi_thermal_thermal_zone_register(struct pmi_thermal *p_thermal)
{
	/* check if already registered */
	if (p_thermal->tzd)
	{
		PMI_USR_DBG(PMI, PMI_PRN_NORMAL,
			("PMI Thermal zone already registered" PMI_CRLF));
		return;
	}

	p_thermal->tzd = (struct thermal_zone_device *)
		pmios_memalloc(sizeof(struct thermal_zone_device));
	if (!p_thermal->tzd) {
		PMI_USR_ERR(PMI, ("PMI Failed to register thermal zone device" PMI_CRLF));
		p_thermal->tzd = NULL;
		return;
	}
	p_thermal->tzd->dev_num = p_thermal->dev_idx;

	return;
}

static void pmi_thermal_thermal_zone_unregister(struct pmi_thermal *p_thermal)
{
	if (!p_thermal->tzd)
		return;

	if (p_thermal->tzd) {
		pmios_memfree(p_thermal->tzd);
		p_thermal->tzd = NULL;
	}
}

IFX_int_t dsl_pmi_thermal_device_init(
	const IFX_uint8_t dev_num)
{
	if (dev_num >= DSL_PMI_MAX_SUPPORTED_DEVICES)
	{
		PMI_USR_ERR(PMI, ("PMI[xx]: thermal init - max. device number exceeded" PMI_CRLF));
		return PMI_ERR(RET_PMI_CFG_INVALID);
	}

	if (pmi_dev_handle[dev_num].dev_num != -1)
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
	if (dev_num >= DSL_PMI_G_CFG_USED_DEVS)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - %s: invalid device num %d" PMI_CRLF,
			__func__, dev_num));
		return;
	}

	if (pmi_dev_handle[dev_num].dev_num == -1)
	{
		PMI_USR_ERR(PMI, ("DSL PMI - %s: invalid device ptr" PMI_CRLF,
			__func__));
		return;
	}

	if (thermal[dev_num].p_pmi_dev == IFX_NULL ||
		 thermal[dev_num].dev_idx == -1)
	{
		thermal[dev_num].p_pmi_dev = &pmi_dev_handle[dev_num];
		thermal[dev_num].dev_idx = pmi_dev_handle[dev_num].dev_num;
	}

	PMI_USR_DBG(PMI, PMI_PRN_LOW,
		("DSL PMI - %s: device %d ptr %p \n", __func__,
			dev_num, &pmi_dev_handle[dev_num]));

	pmi_thermal_thermal_zone_register(&thermal[dev_num]);
}

IFX_int_t dsl_pmi_thermal_zone_get_temp(
	IFX_uint8_t dev_num,
	IFX_int_t *p_temperature)
{
	if (thermal[dev_num].p_pmi_dev == IFX_NULL ||
		thermal[dev_num].dev_idx == -1)
	{
		return -1;
	}

	return pmi_thermal_zone_get_temp((void *)&thermal[dev_num], p_temperature);
}

IFX_void_t dsl_pmi_thermal_device_unregister(
	const IFX_uint8_t dev_num)
{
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
#endif

#endif /* #if (defined(IFXOS_USE_DEV_IO) && (IFXOS_USE_DEV_IO == 1)) */
