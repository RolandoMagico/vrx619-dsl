/****************************************************************************

         Copyright (c) 2020 - 2022 MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   VRX618 PMI Driver, Linux SPI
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

#include <linux/spi/spi.h>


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
#include "drv_dsl_pmi_config.h"
#include "drv_dsl_pmi_osmap.h"
#include "drv_dsl_pmi_error.h"
#include "drv_dsl_pmi_debug.h"
#include "drv_dsl_pmi_linux_spi.h"
#include "drv_dsl_pmi_spi_prot.h"
#include "drv_dsl_pmi_api.h"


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


#define PMI_SPI_DEV_GLB_LOCK down(&g_pmi_spi_lock)
#define PMI_SPI_DEV_GLB_UNLOCK up(&g_pmi_spi_lock)

#define PMI_SPI_DEV_ACC_LOCK(P_PMI_SPI_DEV) \
	down(&(P_PMI_SPI_DEV)->pmi_spi_acc_lock)
#define PMI_SPI_DEV_ACC_UNLOCK(P_PMI_SPI_DEV) \
	up(&(P_PMI_SPI_DEV)->pmi_spi_acc_lock)

/* 1 if context is valid else 0 */
#define PMI_SPI_DEV__ISVALID(P_PMI_SPI_DEV) \
	( ((P_PMI_SPI_DEV) == NULL) ? 0 : \
		(((P_PMI_SPI_DEV)->struct_size == sizeof(struct drv_pmi_spi_dev_s)) ? 1 : 0))


#define PMI_DRV_BUF_SHOW_ENABLED	1

#define PMI_DRV_SPI_CTRL_SHOW_SPI_BUF_WR	0x00000001
#define PMI_DRV_SPI_CTRL_SHOW_SPI_BUF_RD	0x00000002

#define PMI_DRV_SPI_CTRL_MASK_ALL \
	(  PMI_DRV_SPI_CTRL_SHOW_SPI_BUF_WR \
	 | PMI_DRV_SPI_CTRL_SHOW_SPI_BUF_RD)

#define PMI_DRV_SPI_CTRL_SHOW_SPI_BUF_MASK \
	(  PMI_DRV_SPI_CTRL_SHOW_SPI_BUF_WR \
	 | PMI_DRV_SPI_CTRL_SHOW_SPI_BUF_RD)


#if (PMI_DRV_BUF_SHOW_ENABLED == 1)
#	define PMI_DRV_BUF_SHOW(SHOW_MASK, P_DESC, P_BUF, LEN_BYTE) \
	do {if (g_pmi_spi_cntl & (SHOW_MASK)) \
		{pmi_drv_buf_show(P_DESC, P_BUF, LEN_BYTE);}} while (0)
#else
#	define PMI_DRV_BUF_SHOW(SHOW_MASK, P_DESC, P_BUF, LEN_BYTE) do {} while(0)
#endif


/* Max number of 32 bit elements per block read/write
*/
#define PMI_SPI_MAX_ELEMENTS_32		64

/* Size of the TX Buffer [byte] */
#define PMI_SPI_MAX_TX_BUF_SIZE_BYTE	0x400
/* Size of the RX Buffer [byte] */
#define PMI_SPI_MAX_RX_BUF_SIZE_BYTE	0x400


#if (DSL_PMI_HAVE_SPI_MODE == 1)
/** Contains the PMI SPI buffers
*/
struct drv_pmi_spi_buffer_s
{
	/** size of the TX transmit buffer used for SPI write */
	unsigned int tx_buf_size_byte;
	/** size of the RX transmit buffer used for SPI read */
	unsigned int rx_buf_size_byte;
	/** points to the TX transmit buffer used for SPI write */
	unsigned char *p_tx_buf;
	/** points to the RX transmit buffer used for SPI read */
	unsigned char *p_rx_buf;
};

/** Contains the PMI SPI device data
*/
struct drv_pmi_spi_dev_s
{
	/** init done / valid */
	unsigned int struct_size;
	/** current SPI interface number */
	unsigned int spi_if_num;
	/** use count */
	unsigned int use_cnt;
	/** block access: max num of 32 elements */
	unsigned int max_num_of_elem32;

	/** keep the SPI device (low level) */
	struct spi_device *p_spi_dev;

	/** protect PMI SPI access */
	struct semaphore pmi_spi_acc_lock;

	/** Linux SPI: trans-action container */
	struct spi_transfer *p_spi_trans;

	/** contains the PMI SPI RX/TX buffers */
	struct drv_pmi_spi_buffer_s spi_buf;

};

/* ==================================================================
   Local Function Definitions
*/

static int pmi_spi_probe(
	struct spi_device* p_spi_dev);

static int pmi_spi_remove(
	struct spi_device* p_spi_dev);

/* ==================================================================
   Local Variables
*/

static unsigned int g_pmi_spi_cntl = 0;

/* global lock for config changes / setup */
static struct semaphore g_pmi_spi_lock;

static struct drv_pmi_spi_dev_s *g_drv_pmi_spi_devs[PMI_SPI_MAX_NUM_OF_SPI_IF] = {NULL};

static const struct of_device_id pmi_spi_match_table[] = {
	/* { .compatible = "intel,pmi-vnx201" }, */
	{ .compatible = "intel,pmi-vnx201-gpio" },
	{},
};
MODULE_DEVICE_TABLE(of, pmi_spi_match_table);

static struct spi_driver pmi_spi_driver =
{
	.driver =
	{
		.name    = "pmi_spi",
		.owner   = THIS_MODULE,
		.bus     = &spi_bus_type,
		.of_match_table = pmi_spi_match_table
	},
	.probe      = pmi_spi_probe,
	.remove     = pmi_spi_remove,
};

#include <linux/gpio.h>

#define PMI_SPI_GPIO_MPP15	47
#define PMI_SPI_GPIO_MPP16	48
#define PMI_SPI_GPIO_SPI_CLK	PMI_SPI_GPIO_MPP16
#define PMI_SPI_GPIO_SPI_MOSI	PMI_SPI_GPIO_MPP15

static int pmi_spi_gpio_alloc(int gpio_num)
{
	int retval, gpio_val = -1;

	if (gpio_is_valid(gpio_num) == false)
	{
		pr_err("pmi_spi_gpio_alloc - is valid: GPIO %d not valid\n", gpio_num);
		return -1;
	}

	if ((retval = gpio_request(gpio_num, "gpio16_try")) != 0)
	{
		pr_err("pmi_spi_gpio_alloc - gpio_request: GPIO %d failed (ret=%d)\n", gpio_num, retval);
		return retval;
	}

	gpio_val = gpio_get_value(gpio_num);
	if ((retval = gpio_direction_output(gpio_num, gpio_val)) != 0)
	{
		pr_err("pmi_spi_gpio_alloc - gpio_direction_output: GPIO %d failed (ret=%d)\n",
			gpio_num, retval);
		gpio_free(gpio_num);
		return -1;
	}

	pr_info("pmi_spi_gpio_alloc: use GPIO %d for clock toggling\n", gpio_num);

	return 0;
}

static void pmi_spi_gpio_toggle(int gpio_num)
{
	int retval, gpio_val = -1;

	if (gpio_is_valid(gpio_num) == false)
	{
		pr_err("pmi_spi_gpio_alloc - is valid: GPIO %d not valid\n", gpio_num);
		return;
	}
	if ((retval = gpio_request(gpio_num, "gpio16_try")) != 0)
	{
		pr_err("pmi_spi_gpio_alloc - gpio_request: GPIO %d failed (ret=%d)\n", gpio_num, retval);
		return;
	}

	gpio_val = 1 /* gpio_get_value(gpio_num) */;
	if ((retval = gpio_direction_output(gpio_num, gpio_val)) != 0)
	{
		pr_err("pmi_spi_gpio_alloc - gpio_direction_output: GPIO %d failed (ret=%d)\n",
			gpio_num, retval);
		gpio_free(gpio_num);
		return;
	}
	gpio_set_value(gpio_num, gpio_val ? 0 : 1);
	gpio_set_value(gpio_num, gpio_val);

	gpio_free(gpio_num);

	return;
}


void gpio_try(const char *p_descr)
{
	int retval, gpio_num = PMI_SPI_GPIO_MPP16;

	pr_info("=== gpio_try: gpio=%d enter (%s)\n", gpio_num, p_descr);

	if (gpio_is_valid(gpio_num) == false)
		{pr_info("*  gpio_try - is valid: GPIO %d not valid\n", gpio_num);}
	else
		{pr_info("*  gpio_try - is valid: GPIO %d valid\n", gpio_num);}


	if ((retval = gpio_request(gpio_num, "gpio16_try")) != 0)
	{
		pr_info("*  gpio_try - gpio_request: GPIO %d failed (ret=%d)\n", gpio_num, retval);
		return;
	}
	else
	{
		int gpio_val1 = -1, gpio_val2 = -1, new_val = -1;

		gpio_val1 = gpio_get_value(gpio_num);
		new_val = gpio_val1 ? 0: 1;
		if ((retval = gpio_direction_output(gpio_num, gpio_val1)) != 0)
		{
			pr_info("*  gpio_try - gpio_direction_output: GPIO %d failed (ret=%d)\n",
				gpio_num, retval);
			gpio_free(gpio_num);
			return;
		}
		else
		{
			pr_info("*  gpio_try - gpio_direction_output: GPIO %d (val=%d)\n",
				gpio_num, gpio_val1);
		}

		gpio_set_value(gpio_num, new_val);
		gpio_val2 = gpio_get_value(gpio_num);
		pr_info("*  gpio_try - set: GPIO %d - toggle init=%d --> %d (new=%d)\n",
			gpio_num, gpio_val1, gpio_val2, new_val);

		gpio_set_value(gpio_num, gpio_val1);
		gpio_val1 = gpio_get_value(gpio_num);
		pr_info("*  gpio_try - set: GPIO %d - back=%d --> %d\n",
			gpio_num, gpio_val2, gpio_val1);

		gpio_free(gpio_num);
	}

	pr_info("=== gpio_try: gpio=%d exit\n", gpio_num);
	return;
}

static void pmi_drv_buf_show(
	const char *p_desc,
	unsigned char *p_buf,
	unsigned int len_byte)
{
	unsigned int i, j;
	unsigned char dump_buf[64];

	pr_debug("%s: len = %d\n", p_desc ? p_desc : "unknown", len_byte);
	for (i = 0, j = 0; i < len_byte; i++)
	{
		sprintf(&dump_buf[j * 3], "%02X ",  p_buf[i]);
		j++;
		if (j > 15)
		{
			dump_buf[j * 3] = 0;
			pr_debug("%s\n", dump_buf);
			j = 0;
		}
	}
	if (j > 0)
	{
		dump_buf[j * 3] = 0;
		pr_debug("%s\n", dump_buf);
	}
	pr_debug("\n");

	return;
}

/* ==================================================================
   Local Functions
*/

/* Store the given SPI device context to the global structure
*/
static int pmi_spi_dev_ctx_store(
	unsigned int spi_if_num,
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev)
{
	if (spi_if_num < PMI_SPI_MAX_NUM_OF_SPI_IF)
	{
		PMI_SPI_DEV_GLB_LOCK;
		if (g_drv_pmi_spi_devs[spi_if_num])
		{
			/* in use */
			PMI_SPI_DEV_GLB_UNLOCK;
			return -1;
		}
		p_pmi_spi_dev->use_cnt = 0;
		g_drv_pmi_spi_devs[spi_if_num] = p_pmi_spi_dev;
		PMI_SPI_DEV_GLB_UNLOCK;
	}
	else
	{
		return -1;
	}

	return 0;
}

/* Remove the SPI device context from the global structure and return it.
*/
static int pmi_spi_dev_ctx_remove(
	unsigned int spi_if_num,
	struct drv_pmi_spi_dev_s **pp_pmi_spi_dev)
{
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev = NULL;

	if (spi_if_num < PMI_SPI_MAX_NUM_OF_SPI_IF)
	{
		PMI_SPI_DEV_GLB_LOCK;
		p_pmi_spi_dev = g_drv_pmi_spi_devs[spi_if_num];
		g_drv_pmi_spi_devs[spi_if_num] = NULL;
		PMI_SPI_DEV_GLB_UNLOCK;
	}
	else
	{
		*pp_pmi_spi_dev = NULL;
		return -1;
	}
	*pp_pmi_spi_dev = p_pmi_spi_dev;

	return 0;
}

/* Get the SPI device context based on the SPI interface number
*/
static struct drv_pmi_spi_dev_s *pmi_spi_dev_ctx_get(
	unsigned int spi_if_num)
{
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev = NULL;

	PMI_SPI_DEV_GLB_LOCK;
	if (spi_if_num < PMI_SPI_MAX_NUM_OF_SPI_IF)
	{
		p_pmi_spi_dev = g_drv_pmi_spi_devs[spi_if_num];
		if (PMI_SPI_DEV__ISVALID(p_pmi_spi_dev))
		{
			p_pmi_spi_dev->use_cnt++;
		}
	}
	PMI_SPI_DEV_GLB_UNLOCK;

	return p_pmi_spi_dev;
}


/* Put back the given SPI device
*/
static int pmi_spi_dev_ctx_put(
	struct drv_pmi_spi_dev_s **pp_pmi_spi_dev)
{
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev = *pp_pmi_spi_dev;

	PMI_SPI_DEV_GLB_LOCK;
	if (PMI_SPI_DEV__ISVALID(p_pmi_spi_dev))
	{
		if (p_pmi_spi_dev->use_cnt > 0)
			{p_pmi_spi_dev->use_cnt--;}
		else
			{p_pmi_spi_dev->use_cnt = 0;}
		*pp_pmi_spi_dev = NULL;
	}
	else
	{
		PMI_SPI_DEV_GLB_UNLOCK;
		return -1;
	}
	PMI_SPI_DEV_GLB_UNLOCK;

	return 0;
}


static int pmi_spi_device_ctx_release(
	struct drv_pmi_spi_dev_s **pp_pmi_spi_dev)
{
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev = *pp_pmi_spi_dev;
	*pp_pmi_spi_dev = NULL;

	if (PMI_SPI_DEV__ISVALID(p_pmi_spi_dev))
	{
		/* free RX/TX buffer - if necessary
		   release lock
		*/
	}
	kfree(p_pmi_spi_dev);

	return 0;
}

/* Setup PMI SPI buffer context

   N: number of 32 bit values to read/write

   Block wise access - READ:
   - TX Buffer:
     9 byte (initial cmd) + n * 5 byte (auto-in cmd) + 1 byte (final status)
   - RX Buffer:
     N * 5 byte (status + data) + 1 byte (final status)

   Block wise access - WRITE:
   - TX Buffer:
     9 byte (initial cmd) + n * 5 byte (auto-in cmd) + 1 byte (final status)
   - RX Buffer:
     N * 5 byte (status + data) + 1 byte (final status)

   SPI transfers:
     N + 1 (final status)
*/
static int pmi_spi_device_ctx_create(
	unsigned int spi_if_num,
	unsigned int max_num_of_elem32,
	struct drv_pmi_spi_dev_s **pp_pmi_spi_dev)
{
	unsigned int tx_buf_size_byte, rx_buf_size_byte;
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev = IFX_NULL;
	struct drv_pmi_spi_buffer_s *p_spi_buf = IFX_NULL;

	max_num_of_elem32 = (max_num_of_elem32 == 0) ? 2 :
		((max_num_of_elem32 > PMI_SPI_MAX_ELEMENTS_32) ?
			PMI_SPI_MAX_ELEMENTS_32 : max_num_of_elem32);
	tx_buf_size_byte =
		PMI_SPI_CMD_HALF_DUP_SEND_AD32 +
		(max_num_of_elem32 * PMI_SPI_CMD_FULL_DUP_REQ_D32) +
		PMI_SPI_CMD_FULL_DUP_REQ_STATUS;
	rx_buf_size_byte =
		(max_num_of_elem32 * PMI_SPI_CMD_FULL_DUP_REQ_D32_RECV) +
		PMI_SPI_CMD_FULL_DUP_REQ_STATUS_RECV;

	if ((tx_buf_size_byte >= PMI_SPI_MAX_TX_BUF_SIZE_BYTE) ||
	    (rx_buf_size_byte >= PMI_SPI_MAX_RX_BUF_SIZE_BYTE))
		{return -1;}
	if (spi_if_num >= PMI_SPI_MAX_NUM_OF_SPI_IF)
		{return -1;}

	p_pmi_spi_dev = (struct drv_pmi_spi_dev_s *)kzalloc(
		sizeof(struct drv_pmi_spi_dev_s) +
		(max_num_of_elem32 + 1) * sizeof(struct spi_transfer) +
		tx_buf_size_byte + rx_buf_size_byte,
		GFP_KERNEL);
	if (p_pmi_spi_dev == IFX_NULL)
		{return -1;}

	/* setup context */
	sema_init(&p_pmi_spi_dev->pmi_spi_acc_lock, 1);
	p_pmi_spi_dev->p_spi_trans = (struct spi_transfer *)&p_pmi_spi_dev[1];
	p_spi_buf = &p_pmi_spi_dev->spi_buf;
	p_spi_buf->p_tx_buf = (unsigned char *)&p_pmi_spi_dev->p_spi_trans[max_num_of_elem32 + 1];
	p_spi_buf->tx_buf_size_byte = tx_buf_size_byte;
	p_spi_buf->p_rx_buf = p_spi_buf->p_tx_buf + tx_buf_size_byte;
	p_spi_buf->rx_buf_size_byte = rx_buf_size_byte;

	p_pmi_spi_dev->spi_if_num = spi_if_num;
	p_pmi_spi_dev->max_num_of_elem32 = max_num_of_elem32;
	p_pmi_spi_dev->struct_size = sizeof(struct drv_pmi_spi_dev_s);
	*pp_pmi_spi_dev = p_pmi_spi_dev;

	pr_info("%s[%d]: max_elem=%d tx_buf_len=%d, rx_buf_len=%d\n",
		__func__, p_pmi_spi_dev->spi_if_num, p_pmi_spi_dev->max_num_of_elem32,
		p_spi_buf->tx_buf_size_byte, p_spi_buf->rx_buf_size_byte);

	return 0;
}


/* Probe PMI SPI device
   - alloc dev context + RX/TX transmit buffer
   - SPI basic init
   - take over the low level SPI device
   - save the context
*/
static int pmi_spi_probe(
	struct spi_device* p_spi_dev)
{
	unsigned int spi_if_num = 0;
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev = NULL;

	pr_info("%s: PMI Driver - SPI Probe\n", __func__);

	if (spi_if_num >= PMI_SPI_MAX_NUM_OF_SPI_IF)
		{return -1;}

	p_pmi_spi_dev = pmi_spi_dev_ctx_get(spi_if_num);
	if (p_pmi_spi_dev)
	{
		if (PMI_SPI_DEV__ISVALID(p_pmi_spi_dev))
		{
			(void)pmi_spi_dev_ctx_put(&p_pmi_spi_dev);
			return -EEXIST;
		}
		/* context invalid - cleanup/free */
		(void)pmi_spi_device_ctx_release(&p_pmi_spi_dev);
	}

	if (pmi_spi_device_ctx_create(spi_if_num,
		PMI_SPI_MAX_ELEMENTS_32, &p_pmi_spi_dev) != 0)
	{
		return -1;
	}

	PMI_SPI_DEV_ACC_LOCK(p_pmi_spi_dev);
	/* p_spi_dev->mode = SPI_MODE_3; */
	p_pmi_spi_dev->p_spi_dev = p_spi_dev;
	PMI_SPI_DEV_ACC_UNLOCK(p_pmi_spi_dev);

	if (pmi_spi_dev_ctx_store(spi_if_num, p_pmi_spi_dev))
	{
		(void)pmi_spi_device_ctx_release(&p_pmi_spi_dev);
		return -EEXIST;
	}
	pr_info("%s: PMI Driver - SPI Probe - done\n", __func__);

	return 0;
}

static int pmi_spi_remove(
	struct spi_device* p_spi_dev)
{
	unsigned int spi_if_num = 0;
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev = NULL;

	pr_info("%s: PMI Driver - SPI Remove\n", __func__);

	(void)pmi_spi_dev_ctx_remove(spi_if_num, &p_pmi_spi_dev);
	(void)pmi_spi_device_ctx_release(&p_pmi_spi_dev);

	return 0;
}

#if 0
/* Read given number of bytes via SPI

*/
static int pmi_drv_spi_rd8(
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev,
	unsigned int cnt_byte,
	unsigned char *p_buf)
{
	return -1;
}

/* Write given number of bytes via SPI

*/
static int pmi_drv_spi_wr8(
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev,
	unsigned int cnt_byte,
	unsigned char *p_buf)
{
	return -1;
}
#endif

static int pmi_drv_spi_sync(
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev,
	const void *p_tx_buf, unsigned n_tx,
	void *p_rx_buf, unsigned n_rx)

{
	struct spi_message spi_msg;
	struct spi_transfer spi_trans;

	if (n_rx < n_tx) {
		return IFX_ERROR;
	}

	memset(&spi_trans, 0, sizeof(spi_trans));
	spi_trans.tx_buf = p_tx_buf;
	spi_trans.rx_buf = p_rx_buf;
	spi_trans.len = n_tx;

	spi_message_init(&spi_msg);
	spi_message_add_tail(&spi_trans, &spi_msg);

	return spi_sync(p_pmi_spi_dev->p_spi_dev, &spi_msg);
}


/* Read 32 bit value via SPI
   - Lock Interface struct
   - create write cmd --> write
   - create read cmd --> write and read
   - check status
*/
static int pmi_drv_spi_rd32(
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev,
	unsigned int src_addr32,
	unsigned int *p_val32)
{
	int retval = 0, cmd_rd_size, cmd_stat_data32_size, recv_data_size = 0, wait_cnt = 0;
	unsigned char *p_cmd_stat_data32, *p_cmd_rd;
	unsigned int val32 = 0xDEADDEAD;
	struct spi_message spi_msg;
	struct spi_transfer spi_tr[2];

	PMI_SPI_DEV_ACC_LOCK(p_pmi_spi_dev);

	/* Read32: Prepare Read Status + Data32 Command. */
	p_cmd_stat_data32 = p_pmi_spi_dev->spi_buf.p_tx_buf;
	cmd_stat_data32_size = drv_pmi_spi_cmd_setup_recv_data32(p_cmd_stat_data32,
		p_pmi_spi_dev->spi_buf.tx_buf_size_byte, &recv_data_size);
	if ((cmd_stat_data32_size <= 0) ||
	    (cmd_stat_data32_size != recv_data_size) || /* sync wr/rd */
	    (recv_data_size >= p_pmi_spi_dev->spi_buf.rx_buf_size_byte))
	{
		retval = IFX_ERROR;
		goto PMI_DRV_SPI_RD32_EXIT;
	}

	/* Read32: Prepare Read Data Command. */
	p_cmd_rd = &p_pmi_spi_dev->spi_buf.p_tx_buf[cmd_stat_data32_size];
	if ((cmd_rd_size = drv_pmi_spi_cmd_setup_send_rd32(
			p_cmd_rd, p_pmi_spi_dev->spi_buf.tx_buf_size_byte - cmd_stat_data32_size,
			src_addr32, IFX_NULL)) <= 0)
	{
		retval = cmd_rd_size;
		goto PMI_DRV_SPI_RD32_EXIT;
	}

	/* Read32: check previous status ?
	   --> single status cmd required */

	/* Setup one SPI msg for both (rd cmd and rd data/status)
	*/
	memset(spi_tr, 0, sizeof(spi_tr));
	spi_tr[0].tx_buf = p_cmd_rd;
	spi_tr[0].len = cmd_rd_size;
	spi_tr[0].cs_change = 1;
	spi_tr[1].tx_buf = p_cmd_stat_data32;
	spi_tr[1].rx_buf = p_pmi_spi_dev->spi_buf.p_rx_buf;
	spi_tr[1].len = cmd_stat_data32_size;
	/* spi_tr[1].cs_change = 1; */
	spi_message_init(&spi_msg);
	spi_message_add_tail(&spi_tr[0], &spi_msg);
	spi_message_add_tail(&spi_tr[1], &spi_msg);

	PMI_DRV_BUF_SHOW(PMI_DRV_SPI_CTRL_SHOW_SPI_BUF_RD, "Read32 - write RD cmd",
		p_cmd_rd, cmd_rd_size);
	PMI_DRV_BUF_SHOW(PMI_DRV_SPI_CTRL_SHOW_SPI_BUF_RD, "Read32 - write status/data cmd",
		p_cmd_stat_data32, cmd_stat_data32_size);
	if ((retval = spi_sync(p_pmi_spi_dev->p_spi_dev, &spi_msg)) < 0)
	{
		pr_err("%s: SPI transfer failed (retval=%d)", __func__, retval);
		goto PMI_DRV_SPI_RD32_EXIT;
	}
	PMI_DRV_BUF_SHOW(PMI_DRV_SPI_CTRL_SHOW_SPI_BUF_RD, "Read32 - recv status/data",
		p_pmi_spi_dev->spi_buf.p_rx_buf, recv_data_size);

	if ((retval = drv_pmi_spi_status_data32_check(
			p_pmi_spi_dev->spi_buf.p_rx_buf, recv_data_size,
			IFX_NULL, &val32)) == DRV_PMI_SPI_STATUS_CHECK_OP_BUSY)
	{
		pmios_sleep_ms(10);
		wait_cnt = 4;
		while (wait_cnt > 0)
		{
			PMI_DRV_BUF_SHOW(PMI_DRV_SPI_CTRL_SHOW_SPI_BUF_RD, "Read32 - write status/data cmd",
				p_cmd_stat_data32, cmd_stat_data32_size);
			if ((retval = pmi_drv_spi_sync(p_pmi_spi_dev,
					p_cmd_stat_data32, cmd_stat_data32_size,
					p_pmi_spi_dev->spi_buf.p_rx_buf, recv_data_size)) < 0)
			{
				retval = IFX_ERROR;
				break;
			}
			PMI_DRV_BUF_SHOW(PMI_DRV_SPI_CTRL_SHOW_SPI_BUF_RD, "Read32 - recv status/data",
				p_pmi_spi_dev->spi_buf.p_rx_buf, recv_data_size);
			if ((retval = drv_pmi_spi_status_data32_check(
					p_pmi_spi_dev->spi_buf.p_rx_buf, recv_data_size,
					IFX_NULL, &val32)) == DRV_PMI_SPI_STATUS_CHECK_OP_BUSY)
			{
				wait_cnt--;
				pmios_sleep_ms(10);
				continue;
			}

			/* done, error or abort */
			break;
		}
	}

	switch (retval)
	{
	case DRV_PMI_SPI_STATUS_CHECK_OP_DONE:
		if (p_val32)
			{*p_val32 = val32;}
		break;
	case DRV_PMI_SPI_STATUS_CHECK_OP_ABORT:
	case DRV_PMI_SPI_STATUS_CHECK_OP_BUSY:
	default:
		/* error or timeout (wait_cnt) */
		retval = (retval > 0) ? IFX_ERROR : retval;
	}

PMI_DRV_SPI_RD32_EXIT:
	PMI_SPI_DEV_ACC_UNLOCK(p_pmi_spi_dev);

	return retval;
}

/* Write 32 bit value via SPI
   - Lock Interface struct
   - create write cmd --> write
   - create read cmd --> write and read
   - check status
*/
static int pmi_drv_spi_wr32(
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev,
	unsigned int dest_addr32,
	unsigned int val32)
{
	int retval = 0, cmd_wr_size, cmd_stat_size, recv_data_size = 0, wait_cnt = 0;
	unsigned char *p_cmd_stat, *p_cmd_wr;
	struct spi_message spi_msg;
	struct spi_transfer spi_tr[2];

	PMI_SPI_DEV_ACC_LOCK(p_pmi_spi_dev);

	/* Write32: Prepare Read Status Command. */
	p_cmd_stat = p_pmi_spi_dev->spi_buf.p_tx_buf;
	cmd_stat_size = drv_pmi_spi_cmd_setup_recv_status(
			p_cmd_stat, p_pmi_spi_dev->spi_buf.tx_buf_size_byte, &recv_data_size);
	if ((cmd_stat_size <= 0) ||
	    (cmd_stat_size != recv_data_size) || /* sync wr/rd */
	    (recv_data_size >= p_pmi_spi_dev->spi_buf.rx_buf_size_byte))
	{
		retval = IFX_ERROR;
		goto PMI_DRV_SPI_WR32_EXIT;
	}

	/* Write32: Prepare Write Data Command. */
	p_cmd_wr = &p_pmi_spi_dev->spi_buf.p_tx_buf[cmd_stat_size];
	if ((cmd_wr_size = drv_pmi_spi_cmd_setup_send_wr32(
			p_cmd_wr, p_pmi_spi_dev->spi_buf.tx_buf_size_byte - cmd_stat_size,
			dest_addr32, val32, IFX_NULL)) <= 0)
	{
		retval = cmd_wr_size;
		goto PMI_DRV_SPI_WR32_EXIT;
	}

	/* Write32: check previous status ? */

	/* Setup one SPI msg for both (wr cmd and rd status)
	*/
	memset(spi_tr, 0, sizeof(spi_tr));
	spi_tr[0].tx_buf = p_cmd_wr;
	spi_tr[0].len = cmd_wr_size;
	spi_tr[0].cs_change = 1;
	spi_tr[1].tx_buf = p_cmd_stat;
	spi_tr[1].rx_buf = p_pmi_spi_dev->spi_buf.p_rx_buf;
	spi_tr[1].len = cmd_stat_size;
	/* spi_tr[1].cs_change = 1; */
	spi_message_init(&spi_msg);
	spi_message_add_tail(&spi_tr[0], &spi_msg);
	spi_message_add_tail(&spi_tr[1], &spi_msg);

	PMI_DRV_BUF_SHOW(PMI_DRV_SPI_CTRL_SHOW_SPI_BUF_WR, "Write32 - write WR cmd",
		p_cmd_wr, cmd_wr_size);
	PMI_DRV_BUF_SHOW(PMI_DRV_SPI_CTRL_SHOW_SPI_BUF_WR, "Write32 - write status cmd",
		p_cmd_stat, cmd_stat_size);
	if ((retval = spi_sync(p_pmi_spi_dev->p_spi_dev, &spi_msg)) < 0)
	{
		pr_err("%s: SPI transfer failed (retval=%d)", __func__, retval);
		goto PMI_DRV_SPI_WR32_EXIT;
	}
	PMI_DRV_BUF_SHOW(PMI_DRV_SPI_CTRL_SHOW_SPI_BUF_WR, "Write32 - recv status",
		p_pmi_spi_dev->spi_buf.p_rx_buf, recv_data_size);

	if ((retval = drv_pmi_spi_status_check(
			p_pmi_spi_dev->spi_buf.p_rx_buf,
			recv_data_size, IFX_NULL)) == DRV_PMI_SPI_STATUS_CHECK_OP_BUSY)
	{
		pmios_sleep_ms(10);
		wait_cnt = 4;
		while (wait_cnt > 0)
		{
			PMI_DRV_BUF_SHOW(PMI_DRV_SPI_CTRL_SHOW_SPI_BUF_WR, "Write32 - write status cmd",
				p_cmd_stat, cmd_stat_size);
			if ((retval = pmi_drv_spi_sync(p_pmi_spi_dev,
					p_cmd_stat, cmd_stat_size,
					p_pmi_spi_dev->spi_buf.p_rx_buf, recv_data_size)) < 0)
			{
				retval = IFX_ERROR;
				break;
			}
			PMI_DRV_BUF_SHOW(PMI_DRV_SPI_CTRL_SHOW_SPI_BUF_WR, "Write32 - recv status",
				p_pmi_spi_dev->spi_buf.p_rx_buf, recv_data_size);
			if ((retval = drv_pmi_spi_status_check(
					p_pmi_spi_dev->spi_buf.p_rx_buf,
					recv_data_size, IFX_NULL)) == DRV_PMI_SPI_STATUS_CHECK_OP_BUSY)
			{
				wait_cnt--;
				pmios_sleep_ms(10);
				continue;
			}
			/* done, error or abort */
			break;
		}
	}

	if (retval != DRV_PMI_SPI_STATUS_CHECK_OP_DONE)
	{
		/* error or timeout (wait_cnt) */
		retval = (retval > 0) ? IFX_ERROR : retval;
	}

PMI_DRV_SPI_WR32_EXIT:
	PMI_SPI_DEV_ACC_UNLOCK(p_pmi_spi_dev);

	return retval;
}


/* Read 32 bit value via SPI
   - Lock Interface struct
   - create write cmd --> write
   - create read cmds --> write and read
   - check status
*/
static int pmi_drv_spi_blk_rd32(
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev,
	unsigned int src_addr32,
	unsigned int cnt_32,
	unsigned int *p_data32)
{
	int retval = 0;
	unsigned int i, spi_status = 0;
	int cmd_rd_size, cmd_next_size, remain_tx;
	int recv_next_size = 0, remain_rx;
	unsigned char *p_cmd_rd, *p_cmd_next, *p_recv_next;
	struct spi_message spi_msg;
	struct spi_transfer spi_tr, *p_spi_tr_next;

	p_spi_tr_next = p_pmi_spi_dev->p_spi_trans;
	spi_message_init(&spi_msg);
	memset(&spi_tr, 0, sizeof(spi_tr));
	memset(p_spi_tr_next, 0, ((cnt_32 + 1) * sizeof(struct spi_transfer)));

	remain_tx = p_pmi_spi_dev->spi_buf.tx_buf_size_byte;
	remain_rx = p_pmi_spi_dev->spi_buf.rx_buf_size_byte;

	PMI_SPI_DEV_ACC_LOCK(p_pmi_spi_dev);

	/* Block Read32: Prepare initial Read Data Command. */
	p_cmd_rd = p_pmi_spi_dev->spi_buf.p_tx_buf;
	if ((cmd_rd_size = drv_pmi_spi_cmd_setup_send_rd32(
			p_cmd_rd, remain_tx, src_addr32, IFX_NULL)) <= 0)
	{
		pr_err("%s: SPI initial cmd prepare failed (remain_tx=%d)", __func__, remain_tx);
		retval = cmd_rd_size;
		goto PMI_DRV_SPI_BLK_RD32_EXIT;
	}
	spi_tr.tx_buf = p_cmd_rd;
	spi_tr.len = cmd_rd_size;
	spi_tr.cs_change = 1;
	spi_message_add_tail(&spi_tr, &spi_msg);

	/* Block Read32: Prepare auto-inc Read Data Commands. */
	p_cmd_next = p_cmd_rd + cmd_rd_size;
	remain_tx -= cmd_rd_size;
	p_recv_next = p_pmi_spi_dev->spi_buf.p_rx_buf;
	for (i = 0; i < cnt_32; i++)
	{
		cmd_next_size = drv_pmi_spi_cmd_setup_recv_blk_data32(
			p_cmd_next, remain_tx, &recv_next_size);
		if ((cmd_next_size <= 0) ||
		    (cmd_next_size != recv_next_size) || /* sync wr/rd */
		    (recv_next_size >= remain_rx))
		{
			pr_err("%s: SPI block prepare failed", __func__);
			retval = IFX_ERROR;
			goto PMI_DRV_SPI_BLK_RD32_EXIT;
		}
		p_spi_tr_next[i].tx_buf = p_cmd_next;
		p_spi_tr_next[i].rx_buf = p_recv_next;
		p_spi_tr_next[i].len = cmd_next_size;
		p_spi_tr_next[i].cs_change = 1;
		spi_message_add_tail(&p_spi_tr_next[i], &spi_msg);

		p_cmd_next += cmd_next_size;
		remain_tx -= cmd_next_size;
		p_recv_next += recv_next_size;
		remain_rx -= recv_next_size;
	}


	/* Block Read32: Prepare final status Read Data Command. */
	cmd_next_size = drv_pmi_spi_cmd_setup_recv_status(
			p_cmd_next, remain_tx, &recv_next_size);
	if ((cmd_next_size <= 0) ||
	    (cmd_next_size != recv_next_size) || /* sync wr/rd */
	    (recv_next_size >= remain_rx))
	{
		pr_err("%s: SPI final status prepare failed", __func__);
		retval = IFX_ERROR;
		goto PMI_DRV_SPI_BLK_RD32_EXIT;
	}
	p_spi_tr_next[i].tx_buf = p_cmd_next;
	p_spi_tr_next[i].rx_buf = p_recv_next;
	p_spi_tr_next[i].len = cmd_next_size;
	/* p_spi_tr_next[i].cs_change = 1; */
	spi_message_add_tail(&p_spi_tr_next[i], &spi_msg);

	if ((retval = spi_sync(p_pmi_spi_dev->p_spi_dev, &spi_msg)) < 0)
	{
		pr_err("%s: SPI transfer failed (retval=%d)", __func__, retval);
		goto PMI_DRV_SPI_BLK_RD32_EXIT;
	}

	/* Check final status request */
	if ((retval = drv_pmi_spi_status_check(
			p_recv_next, recv_next_size,
			&spi_status)) == DRV_PMI_SPI_STATUS_CHECK_OP_DONE)
	{
		/* Check status and parse data */
		retval = drv_pmi_spi_blk_status_data32_check(
				p_pmi_spi_dev->spi_buf.p_rx_buf,
				p_pmi_spi_dev->spi_buf.rx_buf_size_byte,
				cnt_32, &spi_status, p_data32);
	}

	switch (retval)
	{
	case DRV_PMI_SPI_STATUS_CHECK_OP_DONE:
		retval = IFX_SUCCESS;
		break;
	case DRV_PMI_SPI_STATUS_CHECK_OP_ABORT:
	case DRV_PMI_SPI_STATUS_CHECK_OP_BUSY:
	default:
		/* error or timeout (wait_cnt) */
		pr_err("%s: SPI Status failed (retval=%d, status=%d)",
			__func__, retval, spi_status);
		retval = (retval > 0) ? IFX_ERROR : retval;
	}

PMI_DRV_SPI_BLK_RD32_EXIT:
	PMI_SPI_DEV_ACC_UNLOCK(p_pmi_spi_dev);

	return retval;
}


/* Write 32 bit value via SPI
   - Lock Interface struct
   - create write cmd --> write
   - create read cmd --> write and read
   - check status
*/
static int pmi_drv_spi_blk_wr32(
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev,
	unsigned int dest_addr32,
	unsigned int cnt_32,
	unsigned int *p_data32)
{

	int retval = 0;
	unsigned int i, spi_status = 0;
	int cmd_wr_size, cmd_next_size, remain_tx;
	int recv_next_size = 0, remain_rx;
	unsigned char *p_cmd_wr, *p_cmd_next, *p_recv_next;
	unsigned int *p_curr_data = p_data32;
	struct spi_message spi_msg;
	struct spi_transfer spi_tr, *p_spi_tr_next;

	p_spi_tr_next = p_pmi_spi_dev->p_spi_trans;
	spi_message_init(&spi_msg);
	memset(&spi_tr, 0, sizeof(spi_tr));
	memset(p_spi_tr_next, 0, ((cnt_32 + 1) * sizeof(struct spi_transfer)));

	remain_tx = p_pmi_spi_dev->spi_buf.tx_buf_size_byte;
	remain_rx = p_pmi_spi_dev->spi_buf.rx_buf_size_byte;

	PMI_SPI_DEV_ACC_LOCK(p_pmi_spi_dev);


	/* Block Write32: Prepare initial Write Data Command. */
	p_cmd_wr = p_pmi_spi_dev->spi_buf.p_tx_buf;
	if ((cmd_wr_size = drv_pmi_spi_cmd_setup_send_wr32(
			p_cmd_wr, remain_tx, dest_addr32, *p_curr_data, IFX_NULL)) <= 0)
	{
		pr_err("%s: SPI initial cmd prepare failed (remain_tx=%d)", __func__, remain_tx);
		retval = cmd_wr_size;
		goto PMI_DRV_SPI_BLK_WR32_EXIT;
	}
	spi_tr.tx_buf = p_cmd_wr;
	spi_tr.len = cmd_wr_size;
	spi_tr.cs_change = 1;
	spi_message_add_tail(&spi_tr, &spi_msg);

	/* Block Write32: Prepare auto-inc Wr Data Commands. */
	p_cmd_next = p_cmd_wr + cmd_wr_size;
	remain_tx -= cmd_wr_size;
	p_recv_next = p_pmi_spi_dev->spi_buf.p_rx_buf;
	for (i = 1, p_curr_data = &p_data32[1]; i < cnt_32; i++, p_curr_data++)
	{
		cmd_next_size = drv_pmi_spi_cmd_setup_send_blk_data32(
			p_cmd_next, remain_tx, *p_curr_data, &recv_next_size);
		if ((cmd_next_size <= 0) ||
		    (cmd_next_size != recv_next_size) || /* sync wr/rd */
		    (recv_next_size >= remain_rx))
		{
			pr_err("%s: SPI block prepare failed", __func__);
			retval = IFX_ERROR;
			goto PMI_DRV_SPI_BLK_WR32_EXIT;
		}
		p_spi_tr_next[i].tx_buf = p_cmd_next;
		p_spi_tr_next[i].rx_buf = p_recv_next;
		p_spi_tr_next[i].len = cmd_next_size;
		p_spi_tr_next[i].cs_change = 1;
		spi_message_add_tail(&p_spi_tr_next[i], &spi_msg);

		p_cmd_next += cmd_next_size;
		remain_tx -= cmd_next_size;
		p_recv_next += recv_next_size;
		remain_rx -= recv_next_size;
	}

	/* Block Write32: Prepare final status Read Command. */
	cmd_next_size = drv_pmi_spi_cmd_setup_recv_status(
			p_cmd_next, remain_tx, &recv_next_size);
	if ((cmd_next_size <= 0) ||
	    (cmd_next_size != recv_next_size) || /* sync wr/rd */
	    (recv_next_size >= remain_rx))
	{
		pr_err("%s: SPI final status prepare failed", __func__);
		retval = IFX_ERROR;
		goto PMI_DRV_SPI_BLK_WR32_EXIT;
	}
	p_spi_tr_next[i].tx_buf = p_cmd_next;
	p_spi_tr_next[i].rx_buf = p_recv_next;
	p_spi_tr_next[i].len = cmd_next_size;
	/* p_spi_tr_next[i].cs_change = 1; */
	spi_message_add_tail(&p_spi_tr_next[i], &spi_msg);

	if ((retval = spi_sync(p_pmi_spi_dev->p_spi_dev, &spi_msg)) < 0)
	{
		pr_err("%s: SPI transfer failed (retval=%d)", __func__, retval);
		goto PMI_DRV_SPI_BLK_WR32_EXIT;
	}

	/* Check final status request */
	if ((retval = drv_pmi_spi_status_check(
			p_recv_next, recv_next_size,
			&spi_status)) == DRV_PMI_SPI_STATUS_CHECK_OP_DONE)
	{
		/* Check status and parse data */
		retval = drv_pmi_spi_blk_status_check(
				p_pmi_spi_dev->spi_buf.p_rx_buf,
				p_pmi_spi_dev->spi_buf.rx_buf_size_byte,
				cnt_32, &spi_status);
	}

	switch (retval)
	{
	case DRV_PMI_SPI_STATUS_CHECK_OP_DONE:
		retval = IFX_SUCCESS;
		break;
	case DRV_PMI_SPI_STATUS_CHECK_OP_ABORT:
	case DRV_PMI_SPI_STATUS_CHECK_OP_BUSY:
	default:
		/* error or timeout (wait_cnt) */
		pr_err("%s: SPI Status failed (retval=%d, status=%d)",
			__func__, retval, spi_status);
		retval = (retval > 0) ? IFX_ERROR : retval;
	}

PMI_DRV_SPI_BLK_WR32_EXIT:
	PMI_SPI_DEV_ACC_UNLOCK(p_pmi_spi_dev);

	return retval;
}

#endif /* #if (DSL_PMI_HAVE_SPI_MODE == 1) */

/* ==================================================================
   Global Functions
*/

/* Basic init of the SPI Driver
   - basic struct
   - register SPI Driver
*/
int pmi_drv_spi_init(void)
{
#if (DSL_PMI_HAVE_SPI_MODE == 1)
	int retval = 0;

	sema_init(&g_pmi_spi_lock, 1);

	PMI_SPI_DEV_GLB_LOCK;
	pmios_memset(g_drv_pmi_spi_devs, 0x00,
		sizeof(void*) * PMI_SPI_MAX_NUM_OF_SPI_IF);
	PMI_SPI_DEV_GLB_UNLOCK;

	/* (void)pmi_spi_gpio_alloc(PMI_SPI_GPIO_SPI_CLK); */

	/* register PMI SPI driver */
	retval = spi_register_driver(&pmi_spi_driver);
	pr_info("%s: PMI Driver - SPI init, retval=%d ({intel,pmi-vnx201-gpio})\n",
		__func__, retval);

	return 0;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

int pmi_drv_spi_exit(void)
{
#if (DSL_PMI_HAVE_SPI_MODE == 1)
	pr_info("%s: PMI Driver - SPI exit\n", __func__);

	/* ToDo:
	   - clean up structures
	*/

	spi_unregister_driver(&pmi_spi_driver);

	return 0;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

/* Request and return the SPI Interface Context

*/
int dsl_pmi_spi_if_ctx_get(
	int spi_if_num,
	struct drv_pmi_spi_dev_s **pp_pmi_spi_dev)
{
#if (DSL_PMI_HAVE_SPI_MODE == 1)
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev = IFX_NULL;

	pr_info("%s: PMI Driver - SPI Context Get\n", __func__);
	if ((p_pmi_spi_dev = pmi_spi_dev_ctx_get(spi_if_num)) == IFX_NULL)
		{return PMI_ERR(RET_PMI_NODEV);}
	if (pp_pmi_spi_dev)
	{
		*pp_pmi_spi_dev = p_pmi_spi_dev;
		return IFX_SUCCESS;
	}

	return PMI_ERR(RET_PMI_INVAL_ARGS);
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

/* Read given number of 32 bit words via SPI

*/
int pmi_drv_spi_read32(
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev,
	unsigned int src_addr32,
	unsigned int cnt_32,
	unsigned int *p_buf32)
{
#if (DSL_PMI_HAVE_SPI_MODE == 1)
	int retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);

	if (!PMI_SPI_DEV__ISVALID(p_pmi_spi_dev) || !p_buf32)
		{return PMI_ERR(RET_PMI_INVAL_ARGS);}

	if (!p_pmi_spi_dev->p_spi_dev)
		{return PMI_ERR(RET_PMI_NODEV);}

	if (cnt_32 == 1)
	{
		/* setup 32 bit single read operation */
		retval = pmi_drv_spi_rd32(
			p_pmi_spi_dev, src_addr32, p_buf32);
	}
	else
	{
#if 0
		/* ToDo: setup 32 bit block read operation
		   Workaround: use single access loop */
		unsigned int i, curr_addr = src_addr32, *p_curr_buf;
		for (i = 0, p_curr_buf = p_buf32; i < cnt_32; i++, p_curr_buf++)
		{
			if ((retval = pmi_drv_spi_rd32(
					p_pmi_spi_dev, curr_addr, p_curr_buf)) != 0)
				{return PMI_ERR(RET_PMI_OP_ACC_ERR);}
			curr_addr += 4;
		}
#else
		int rettmp = PMI_ERR(RET_PMI_NOT_IMPLEMENTED), remain_cnt = cnt_32;
		unsigned int curr_rd_cnt = 0, curr_addr = src_addr32;
		unsigned int *p_curr_buf = p_buf32;

		while (remain_cnt > 0)
		{
			curr_rd_cnt = (remain_cnt > p_pmi_spi_dev->max_num_of_elem32) ?
				p_pmi_spi_dev->max_num_of_elem32 : remain_cnt;

			if ((rettmp = pmi_drv_spi_blk_rd32(
				p_pmi_spi_dev, curr_addr, curr_rd_cnt, p_curr_buf)) != IFX_SUCCESS)
			{
				break;
			}
			remain_cnt -= curr_rd_cnt;
			curr_addr += (curr_rd_cnt * sizeof(unsigned int));
			p_curr_buf += curr_rd_cnt;
		}
		retval = rettmp;
#endif
	}

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

/* Write given number of 32 bit words via SPI

*/
int pmi_drv_spi_write32(
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev,
	unsigned int dest_addr32,
	unsigned int cnt_32,
	unsigned int *p_buf32)
{
#if (DSL_PMI_HAVE_SPI_MODE == 1)
	int retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);

	if (!PMI_SPI_DEV__ISVALID(p_pmi_spi_dev) || !p_buf32)
		{return PMI_ERR(RET_PMI_INVAL_ARGS);}
	if (!p_pmi_spi_dev->p_spi_dev)
		{return PMI_ERR(RET_PMI_NODEV);}

	if (cnt_32 == 1)
	{
		/* setup 32 bit single write operation */
		retval = pmi_drv_spi_wr32(
			p_pmi_spi_dev, dest_addr32, *p_buf32);
	}
	else
	{
#if 0
		/* ToDo: setup 32 bit block write operation
		   Workaround: use single access loop */
		unsigned int i, curr_addr = dest_addr32, *p_curr_buf;

		for (i = 0, p_curr_buf = p_buf32; i < cnt_32; i++, p_curr_buf++)
		{
			if ((retval = pmi_drv_spi_wr32(
					p_pmi_spi_dev, curr_addr, *p_curr_buf)) != 0)
				{return PMI_ERR(RET_PMI_OP_ACC_ERR);}
			curr_addr += 4;
		}
#else
		int rettmp = PMI_ERR(RET_PMI_NOT_IMPLEMENTED), remain_cnt = cnt_32;
		unsigned int curr_wr_cnt = 0, curr_addr = dest_addr32;
		unsigned int *p_curr_buf = p_buf32;

		while (remain_cnt > 0)
		{
			curr_wr_cnt = (remain_cnt > p_pmi_spi_dev->max_num_of_elem32) ?
				p_pmi_spi_dev->max_num_of_elem32 : remain_cnt;

			if ((rettmp = pmi_drv_spi_blk_wr32(
				p_pmi_spi_dev, curr_addr, curr_wr_cnt, p_curr_buf)) != IFX_SUCCESS)
			{
				break;
			}
			remain_cnt -= curr_wr_cnt;
			curr_addr += (curr_wr_cnt * sizeof(unsigned int));
			p_curr_buf += curr_wr_cnt;
		}
		retval = rettmp;
#endif
	}

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

/* PMI SPI Interface - control mask set

*/
unsigned int pmi_drv_spi_ctrl_set(
	unsigned int spi_ctrl)
{
#if (DSL_PMI_HAVE_SPI_MODE == 1)
	g_pmi_spi_cntl = spi_ctrl & PMI_DRV_SPI_CTRL_MASK_ALL;

	return g_pmi_spi_cntl;
#else
	return 0;
#endif
}

/* PMI SPI Interface - control mask get

*/
unsigned int pmi_drv_spi_ctrl_get(void)
{
#if (DSL_PMI_HAVE_SPI_MODE == 1)
	return g_pmi_spi_cntl;
#else
	return 0;
#endif
}

/* Raw Access: read given number of 32 bit words via SPI

*/
int pmi_drv_spi_raw_read32(
	unsigned int spi_if_num,
	unsigned int src_addr32,
	unsigned int cnt_32,
	unsigned int *p_buf32)
{
#if (DSL_PMI_HAVE_SPI_MODE == 1)
	int retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev = IFX_NULL;

	p_pmi_spi_dev = pmi_spi_dev_ctx_get(spi_if_num);
	retval = pmi_drv_spi_read32(p_pmi_spi_dev, src_addr32, cnt_32, p_buf32);
	(void)pmi_spi_dev_ctx_put(&p_pmi_spi_dev);

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}


/* Raw Access: Write given number of 32 bit words via SPI

*/
int pmi_drv_spi_raw_write32(
	unsigned int spi_if_num,
	unsigned int dest_addr32,
	unsigned int cnt_32,
	unsigned int *p_buf32)
{
#if (DSL_PMI_HAVE_SPI_MODE == 1)
	int retval = PMI_ERR(RET_PMI_NOT_IMPLEMENTED);
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev = IFX_NULL;

	p_pmi_spi_dev = pmi_spi_dev_ctx_get(spi_if_num);
	retval = pmi_drv_spi_write32(p_pmi_spi_dev, dest_addr32, cnt_32, p_buf32);
	(void)pmi_spi_dev_ctx_put(&p_pmi_spi_dev);

	return retval;
#else
	return PMI_ERR(RET_PMI_NOT_BUILT_IN);
#endif
}

#endif	/* #if defined(LINUX) && defined(__KERNEL__) */

