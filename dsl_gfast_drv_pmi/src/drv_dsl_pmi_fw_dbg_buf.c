/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/


/** \file
   Phy Management Interface (PMI) Driver - FW Debug Buffer functionality.
*/

#include "drv_dsl_pmi_config.h"

#if (DSL_PMI_SUPPORT_FW_DBG_BUF == 1)

#include <linux/slab.h>			/* kzalloc/kfree */
#include <asm/io.h>			/* virt_to_phys */

#include "drv_dsl_pmi_error.h"
#include "drv_dsl_pmi_debug.h"
#include "drv_dsl_pmi_interface.h"
#include "drv_dsl_pmi_api.h"		/* drv_pmi_usr_msg_send */

#include "drv_dsl_pmi_fw_include.h"	/* struct vrx618_extlog_base_configure_s */

#include "drv_dsl_pmi_fw_dbg_buf.h"
#include "drv_dsl_pmi_fw_dbg_buf_api.h"

#define PMI_FW_DBG_BUF_MAX_SIZE			4 * 1024 * 1024	/* 4MB */
#define PMI_FW_DBG_BUF_BOUNDARY_MASK		0xF0000000	/* 28bit border */
#define PMI_FW_DBG_BUF_GET_HIGHEST_NIBBLE(n)	(((n) & PMI_FW_DBG_BUF_BOUNDARY_MASK) >> 28)

static IFX_int_t pmi_fw_dbg_buf_msg_send(
	struct dsl_pmi_user_instance_s *p_instance,
	IFX_uint32_t size)
{
	IFX_int_t retval = IFX_SUCCESS;
	uint32 phys_addr = 0;

	struct dsl_pmi_ioctl_dev_message_s wrmsg;
	struct dsl_pmi_ioctl_dev_message_s ackmsg;
	struct vrx618_extlog_base_configure_s cmd_configure;
	struct dsl_pmi_dev_context_s *p_device = IFX_NULL;

	p_device = p_instance->p_device;

	pmios_memset(&wrmsg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_message_s));
	pmios_memset(&ackmsg, 0x0, sizeof(struct dsl_pmi_ioctl_dev_message_s));

	phys_addr = virt_to_phys(p_device->fw_dbg_buf.p_base_addr);
	cmd_configure.BaseAddr.Lsw = (uint16)(phys_addr & 0x0000FFFF);
	cmd_configure.BaseAddr.Msw = (uint16)((phys_addr >> 16) & 0x0000FFFF);

	cmd_configure.Size.Lsw = (uint16)((size) & 0x0000FFFF);
	cmd_configure.Size.Msw = (uint16)((size >> 16) & 0x0000FFFF);

	wrmsg.msgid = VRX618_CMD_DBG_EXTLOG_BASE_CONFIGURE;
	wrmsg.control = 0x00D0;
	wrmsg.offset = 0;
	wrmsg.paylsize_byte = sizeof(struct vrx618_extlog_base_configure_s);
	wrmsg.ppayload = (unsigned short *)&cmd_configure;
	if ((retval = drv_pmi_usr_msg_send(
		p_instance, &wrmsg, &ackmsg, IFX_TRUE)) != IFX_SUCCESS)
	{
		PMI_USR_ERR(PMI,
			("PMI[%02d]: %s - send msg buffer configuration failed (ret=%d)!" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), __func__,
			retval));
		return retval;
	}

	return retval;
}

static IFX_int_t pmi_fw_dbg_buf_check_boundary(
	uint32 addr,
	uint32 size)
{
	uint32 orig_nibble, mod_nibble;

	orig_nibble = PMI_FW_DBG_BUF_GET_HIGHEST_NIBBLE(addr);
	mod_nibble = PMI_FW_DBG_BUF_GET_HIGHEST_NIBBLE(addr + size);

	return orig_nibble == mod_nibble ? IFX_SUCCESS : IFX_ERROR;
}

IFX_int_t pmi_fw_dbg_buf_setup(
	struct dsl_pmi_user_instance_s *p_instance,
	IFX_uint32_t size)
{
	struct dsl_pmi_dev_context_s *p_device = IFX_NULL;

	if (p_instance == IFX_NULL)
	{
		PMI_USR_ERR(PMI, ("PMI[]: %s - instance is unavailable!" PMI_CRLF,
				__func__));
		return IFX_ERROR;
	}

	p_device = p_instance->p_device;

	if (p_device == IFX_NULL)
	{
		PMI_USR_ERR(PMI, ("PMI[]: %s - device is unavailable!" PMI_CRLF,
				__func__));
		return IFX_ERROR;
	}

	if (p_device->fw_dbg_buf.p_base_addr != IFX_NULL)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: %s - Buffer with size[%u] already sat up!" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), __func__,
			p_device->fw_dbg_buf.size));
		return IFX_ERROR;
	}

	if (size == 0
	    || size > PMI_FW_DBG_BUF_MAX_SIZE)
	{
		PMI_USR_DBG(PMI, PMI_PRN_HIGH,
			("PMI[%02d]: %s - Buffer size (in bytes) must be in range <1;%u>!" PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_device), __func__,
			(IFX_uint32_t)(PMI_FW_DBG_BUF_MAX_SIZE)));
		return IFX_ERROR;
	}

	p_device->fw_dbg_buf.p_base_addr = kzalloc(size, GFP_KERNEL);

	if (p_device->fw_dbg_buf.p_base_addr == IFX_NULL)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: %s - Buffer mem allocation failed!" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), __func__));
		return IFX_ERROR;
	}
	else
	{
		uint32 phys_addr = 0;

		phys_addr = virt_to_phys(p_device->fw_dbg_buf.p_base_addr);

		if (pmi_fw_dbg_buf_check_boundary(phys_addr, size) == IFX_SUCCESS)
		{
			p_device->fw_dbg_buf.size = size;

			PMI_USR_DBG(PMI, PMI_PRN_LOW,
				("PMI[%02d]: %s - Buffer allocated at %p "\
				"(virt_to_phys[0x%08lX]) with size[0x%08X]." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), __func__,
				p_device->fw_dbg_buf.p_base_addr,
				phys_addr,
				p_device->fw_dbg_buf.size));
		}
		else
		{
			kfree(p_device->fw_dbg_buf.p_base_addr);
			p_device->fw_dbg_buf.p_base_addr = IFX_NULL;

			PMI_USR_ERR(PMI, ("PMI[%02d]: %s - Buffer size[0x%08X] "\
					"crossed 28bit boundary (virt_to_phys[0x%08lX])!" PMI_CRLF,
					DRV_PMI_DEVICE_NUM_GET(p_device), __func__,
					size,
					phys_addr));
			return IFX_ERROR;
		}
	}

	return IFX_SUCCESS;
}

IFX_int_t pmi_fw_dbg_buf_availability_set(
	struct dsl_pmi_user_instance_s *p_instance,
	IFX_boolean_t enable)
{
	struct dsl_pmi_dev_context_s *p_device = IFX_NULL;
	IFX_int_t retval = IFX_SUCCESS;

	if (p_instance == IFX_NULL)
	{
		PMI_USR_ERR(PMI, ("PMI[]: %s - instance is unavailable!" PMI_CRLF,
				__func__));
		return PMI_ERR(RET_PMI_INTERNAL);
	}
	p_device = p_instance->p_device;

	if (p_device == IFX_NULL)
	{
		PMI_USR_ERR(PMI, ("PMI[]: %s - device is unavailable!" PMI_CRLF,
				__func__));
		return PMI_ERR(RET_PMI_INTERNAL);
	}
	if (p_device->fw_dbg_buf.p_base_addr == IFX_NULL)
	{
		PMI_USR_ERR(PMI, ("PMI[%02d]: %s - Buffer not allocated!" PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_device), __func__));
		return PMI_ERR(RET_PMI_CFG_NOINIT);
	}
	PMI_USR_DBG(PMI, PMI_PRN_LOW,
		("PMI[%02d]: %s - Buffer will be %s." PMI_CRLF,
		DRV_PMI_DEVICE_NUM_GET(p_device), __func__,
		enable == IFX_FALSE ? "disabled" : "enabled"));
	retval = pmi_fw_dbg_buf_msg_send(
			p_instance,
			enable ? p_device->fw_dbg_buf.size : 0);
	if (retval == IFX_SUCCESS)
		{p_device->fw_dbg_buf.enabled = enable;}

	return retval;
}

IFX_int_t pmi_fw_dbg_buf_release_all(void)
{
	IFX_int_t dev_num, retval = IFX_SUCCESS, tmp_ret;
	struct dsl_pmi_dev_context_s *p_tmp_device = IFX_NULL;
	struct dsl_pmi_user_instance_s *p_tmp_instance = IFX_NULL;

	for (dev_num = 0; dev_num < DSL_PMI_G_CFG_USED_DEVS; dev_num++)
	{
		if ((p_tmp_device = p_dsl_pmi_drv_dev_context[dev_num]) == IFX_NULL)
			{continue;}
		if (p_tmp_device->fw_dbg_buf.p_base_addr == IFX_NULL)
			{continue;}

		tmp_ret = drv_pmi_instance_open(&p_tmp_instance, dev_num);
		if (tmp_ret)
		{
			PMI_USR_ERR(PMI,
				("PMI[]: %s - can't create dev[%d] instance!" PMI_CRLF,
				__func__, dev_num));
			retval = PMI_ERR(RET_PMI_INTERNAL);
		}

		tmp_ret = pmi_fw_dbg_buf_release(
				p_tmp_instance,
				p_tmp_instance->p_device, 1);

		if (tmp_ret != IFX_SUCCESS)
		{
			retval = (retval != IFX_SUCCESS) ? retval : tmp_ret;
		}

		if (p_tmp_instance)
		{
			(void)drv_pmi_instance_close(&p_tmp_instance);
			p_tmp_instance = IFX_NULL;
		}
	}

	return retval;
}

IFX_int_t pmi_fw_dbg_buf_release(
	struct dsl_pmi_user_instance_s *p_instance,
	struct dsl_pmi_dev_context_s *p_device,
	const int b_force)
{
	IFX_int_t retval = IFX_SUCCESS;
	struct dsl_pmi_dev_context_s *p_tmp_device = IFX_NULL;

	if (p_instance == IFX_NULL)
	{
		PMI_USR_ERR(PMI, ("PMI[]: %s - instance is unavailable!" PMI_CRLF,
				__func__));
	}
	p_tmp_device = (p_instance == IFX_NULL) ? p_device : p_instance->p_device;
	if (p_tmp_device == IFX_NULL)
	{
		PMI_USR_ERR(PMI, ("PMI[]: %s - device is unavailable!" PMI_CRLF,
				__func__));
		return PMI_ERR(RET_PMI_INTERNAL);
	}

	if (p_tmp_device->fw_dbg_buf.p_base_addr == IFX_NULL)
	{
		p_tmp_device->fw_dbg_buf.size = 0;
		p_tmp_device->fw_dbg_buf.enabled = IFX_FALSE;

		PMI_USR_DBG(PMI, PMI_PRN_LOW,
			("PMI[%02d]: %s - Buffer already released." PMI_CRLF,
			DRV_PMI_DEVICE_NUM_GET(p_tmp_device), __func__));
		return IFX_SUCCESS;
	}

	/* disable feature on FW side */
	if ((p_instance != IFX_NULL) &&
	    (DRV_PMI_DEVICE_STATE_CHECK_EG(p_tmp_device, e_dsl_pmi_device_cfg_state_dev_op)))
	{
		retval = pmi_fw_dbg_buf_msg_send(p_instance, 0);
	}
	else if (DRV_PMI_DEVICE_STATE_CHECK_EG(
			p_tmp_device, e_dsl_pmi_device_cfg_state_dev_op))
	{
			PMI_USR_ERR(PMI,
				("PMI[%02d]: %s - Warning, missing instance, cannot disable FW Dbg Buffer." PMI_CRLF,
				DRV_PMI_DEVICE_NUM_GET(p_tmp_device), __func__));
	}

	if ((retval == IFX_SUCCESS) || (b_force == 1))
	{
		p_tmp_device->fw_dbg_buf.enabled = IFX_FALSE;
		kfree(p_tmp_device->fw_dbg_buf.p_base_addr);
		p_tmp_device->fw_dbg_buf.p_base_addr = IFX_NULL;
		p_tmp_device->fw_dbg_buf.size = 0;
	}

	return retval;
}

IFX_int_t pmi_fw_dbg_buf_status_get(
	struct dsl_pmi_user_instance_s *p_instance,
	IFX_uint32_t *p_size,
	IFX_boolean_t *p_availability)
{
	struct dsl_pmi_dev_context_s *p_device = IFX_NULL;

	if (p_instance == IFX_NULL)
	{
		PMI_USR_ERR(PMI, ("PMI[]: %s - instance is unavailable!" PMI_CRLF,
				__func__));
		return IFX_ERROR;
	}

	p_device = p_instance->p_device;

	if (p_device == IFX_NULL)
	{
		PMI_USR_ERR(PMI, ("PMI[]: %s - device is unavailable!" PMI_CRLF,
				__func__));
		return IFX_ERROR;
	}

	*p_size = 0;
	*p_availability = IFX_FALSE;

	if (p_device->fw_dbg_buf.p_base_addr != IFX_NULL)
	{
		*p_size = p_device->fw_dbg_buf.size;
		*p_availability = p_device->fw_dbg_buf.enabled;
	}

	return IFX_SUCCESS;
}

#endif /** #if (DSL_PMI_SUPPORT_FW_DBG_BUF == 1) */
