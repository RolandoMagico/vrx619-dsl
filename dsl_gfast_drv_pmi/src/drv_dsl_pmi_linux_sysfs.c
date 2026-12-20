/****************************************************************************

         Copyright (c) 2020 - 2022, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation
         Copyright (c) 2011 - 2016 Lantiq Beteiligungs-GmbH & Co. KG

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   IVE Driver, Linux
*/

#if defined(LINUX) && defined(__KERNEL__)

#include <linux/kernel.h>
#ifdef MODULE
#	include <linux/module.h>
#endif
#include <linux/version.h>
#include <linux/types.h>
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,33))
#	include <linux/utsrelease.h>
#else
#	include <generated/utsrelease.h>
#endif
#include <linux/init.h>
#include <linux/device.h>


#include "ifx_types.h"
#include "drv_dsl_pmi_config.h"
#include "drv_dsl_pmi_osmap.h"
#include "drv_dsl_pmi_debug.h"
#include "drv_dsl_pmi_error.h"

#include "drv_dsl_pmi_interface.h"
#include "drv_dsl_pmi_api.h"
#include "drv_dsl_pmi_builtin_test.h"
#include "drv_dsl_pmi_tfw.h"
#include "drv_dsl_pmi_linux_sysfs.h"
#if (DSL_PMI_HAVE_SPI_MODE == 1)
#	include "drv_dsl_pmi_linux_spi.h"
#endif

#define PMIOS_PSZ	PAGE_SIZE
#define REMAIN_PSZ(BUF)	(PMIOS_PSZ - strlen(BUF))
#define CURR_POS(BUF)	&((BUF)[strlen(BUF)])

/* ==================================================================
   Local Macro Definitions
*/

#if (DSL_PMI_DEBUG_PRINT == 1)
#	define DSL_PMI_DEBUG_PRINT_INFO_STR		"Dbg     <Y>"
#else
#	define DSL_PMI_DEBUG_PRINT_INFO_STR		"Dbg     <N>"
#endif
#if (DSL_PMI_ERROR_PRINT == 1)
#	define DSL_PMI_ERROR_PRINT_INFO_STR		"Err     <Y>"
#else
#	define DSL_PMI_ERROR_PRINT_INFO_STR		"Err     <N>"
#endif
#if (DSL_PMI_SUPPORT_ERROR_STR == 1)
#	define DSL_PMI_SUPPORT_ERROR_STR_INFO_STR	"ErrStr  <Y>"
#else
#	define DSL_PMI_SUPPORT_ERROR_STR_INFO_STR	"ErrStr  <N>"
#endif
#if (DSL_PMI_SUPPORT_STATISTICS == 1)
#	define DSL_PMI_SUPPORT_STATISTICS_INFO_STR	"Stat    <Y>"
#else
#	define DSL_PMI_SUPPORT_STATISTICS_INFO_STR	"Stat    <N>"
#endif
#if (DSL_PMI_SUPPORT_MSG_TIME == 1)
#	define DSL_PMI_SUPPORT_MSG_TIME_INFO_STR	"MsgTime <Y>"
#else
#	define DSL_PMI_SUPPORT_MSG_TIME_INFO_STR	"MsgTime <N>"
#endif
#if (DSL_PMI_SUPPORT_IRQ == 1)
#	define DSL_PMI_SUPPORT_IRQ_INFO_STR		"IRQ     <Y>"
#else
#	define DSL_PMI_SUPPORT_IRQ_INFO_STR		"IRQ     <N>"
#endif
#if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
#	define DSL_PMI_SUPPORT_PERIODIC_TASK_INFO_STR	"DrvThr  <Y>"
#else
#	define DSL_PMI_SUPPORT_PERIODIC_TASK_INFO_STR	"DrvThr  <N>"
#endif
#if (DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS == 1)
#	define DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS_INFO_STR	"Test    <Y>"
#else
#	define DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS_INFO_STR	"Test    <N>"
#endif
#if (DSL_PMI_SUPPORT_TFW == 1)
#	define DSL_PMI_SUPPORT_TFW_INFO_STR		"TFW     <Y>"
#else
#	define DSL_PMI_SUPPORT_TFW_INFO_STR		"TFW     <N>"
#endif
#if (DSL_PMI_SUPPORT_DBG_STREAMS == 1)
#	define DSL_PMI_SUPPORT_DBG_STREAMS_INFO_STR	"DbgStr  <Y>"
#else
#	define DSL_PMI_SUPPORT_DBG_STREAMS_INFO_STR	"DbgStr  <N>"
#endif
#if (DSL_PMI_SUPPORT_FW_DBG_BUF == 1)
#	define DSL_PMI_SUPPORT_FW_DBG_BUF_INFO_STR	"FwBuf   <Y>"
#else
#	define DSL_PMI_SUPPORT_FW_DBG_BUF_INFO_STR	"FwBuf   <N>"
#endif
#if (DSL_PMI_SUPPORT_FLASH_PROGRAMMING == 1)
#	define DSL_PMI_SUPPORT_FLASH_PROG_INFO_STR	"FlaProg <Y>"
#else
#	define DSL_PMI_SUPPORT_FLASH_PROG_INFO_STR	"FlaProg <N>"
#endif
#if (DSL_PMI_SUPPORT_EVT_INSERT == 1)
#	define DSL_PMI_SUPPORT_EVT_INSERT_INFO_STR	"EvtIns  <Y>"
#else
#	define DSL_PMI_SUPPORT_EVT_INSERT_INFO_STR	"EvtIns  <N>"
#endif

#if (DSL_PMI_SUPPORT_DP_ACCESS == 1)
#	define DSL_PMI_SUPPORT_DP_ACCESS_INFO_STR	"DpAcc   <Y>"
#else
#	define DSL_PMI_SUPPORT_DP_ACCESS_INFO_STR	"DpAcc   <N>"
#endif
#if (DSL_PMI_SUPPORT_DRR_ACCESS == 1)
#	define DSL_PMI_SUPPORT_DP_DRR_INFO_STR		"DpDrr   <Y>"
#else
#	define DSL_PMI_SUPPORT_DP_DRR_INFO_STR		"DpDrr   <N>"
#endif
#if (DSL_PMI_SUPPORT_THERMAL == 1)
#	define DSL_PMI_SUPPORT_THERMAL_INFO_STR		"Therm   <Y>"
#else
#	define DSL_PMI_SUPPORT_THERMAL_INFO_STR		"Therm   <N>"
#endif

#if (DSL_PMI_HAVE_PCIE_MODE == 1)
#	define DSL_PMI_HAVE_PCIE_MODE_INFO_STR		"PciMode <Y>"
#else
#	define DSL_PMI_HAVE_PCIE_MODE_INFO_STR		"PciMode <N>"
#endif
#if (DSL_PMI_HAVE_SPI_MODE == 1)
#	define DSL_PMI_HAVE_SPI_MODE_INFO_STR		"SpiMode <Y>"
#else
#	define DSL_PMI_HAVE_SPI_MODE_INFO_STR		"SpiMode <N>"
#endif
#if (DSL_PMI_HAVE_FLASH_MODE == 1)
#	define DSL_PMI_HAVE_FLASH_MODE_INFO_STR		"FlaMode <Y>"
#else
#	define DSL_PMI_HAVE_FLASH_MODE_INFO_STR		"FlaMode <N>"
#endif

#if (DSL_PMI_SUPPORT_SPI_ACCESS_DIRECT == 1)
#	define DSL_PMI_HAVE_SPI_DIRECT_INFO_STR		"SpiAcc  <Y>"
#else
#	define DSL_PMI_HAVE_SPI_DIRECT_INFO_STR		"SpiAcc  <N>"
#endif
#if (DSL_PMI_SUPPORT_SPI_ACCESS_FTDI == 1)
#	define DSL_PMI_HAVE_SPI_FTDI_INFO_STR		"SpiFtdi <Y>"
#else
#	define DSL_PMI_HAVE_SPI_FTDI_INFO_STR		"SpiFtdi <N>"
#endif

#if (DSL_PMI_SUPPORT_LINUX_PLATFORM_DRV == 1)
#	define DSL_PMI_HAVE_PLATFORM_DRV_INFO_STR	"PlatDev <Y>"
#else
#	define DSL_PMI_HAVE_PLATFORM_DRV_INFO_STR	"PlatDev <N>"
#endif


#if (DSL_PMI_SUPPORT_LINUX_PLATFORM_DRV == 1)

#if (DSL_PMI_PLATFORM_DATA_HAVE_V0)
#	define DSL_PMI_PLATFORM_DATA_V0_INFO_STR	"V0 <Y>"
#else
#	define DSL_PMI_PLATFORM_DATA_V0_INFO_STR	"V0 <N>"
#endif
#if (DSL_PMI_PLATFORM_DATA_HAVE_V1)
#	define DSL_PMI_PLATFORM_DATA_V1_INFO_STR	"V1 <Y>"
#else
#	define DSL_PMI_PLATFORM_DATA_V1_INFO_STR	"V1 <N>"
#endif
#if (DSL_PMI_PLATFORM_DATA_HAVE_V2)
#	define DSL_PMI_PLATFORM_DATA_V2_INFO_STR	"V2 <Y>"
#else
#	define DSL_PMI_PLATFORM_DATA_V2_INFO_STR	"V3 <N>"
#endif
#if (DSL_PMI_PLATFORM_DATA_HAVE_V3)
#	define DSL_PMI_PLATFORM_DATA_V3_INFO_STR	"V3 <Y>"
#else
#	define DSL_PMI_PLATFORM_DATA_V3_INFO_STR	"V3 <N>"
#endif

#if defined(DSL_GFAST_PMI_PLATFORM_DRV_NAME)
#	define DSL_PMI_PCIE_PLATFORM_DATA_NAME_INFO_STR	DSL_GFAST_PMI_PLATFORM_DRV_NAME
#else
#	define DSL_PMI_PCIE_PLATFORM_DATA_NAME_INFO_STR	"unknown"
#endif


#if defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V0) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V0 == 1)
#	define DSL_PMI_PCIE_PLATFORM_DATA_V0_INFO_STR	"V0 <Y>"
#else
#	define DSL_PMI_PCIE_PLATFORM_DATA_V0_INFO_STR	"V0 <N>"
#endif
#if defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V1) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V1 == 1)
#	define DSL_PMI_PCIE_PLATFORM_DATA_V1_INFO_STR	"V1 <Y>"
#else
#	define DSL_PMI_PCIE_PLATFORM_DATA_V1_INFO_STR	"V1 <N>"
#endif
#if defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V2 == 1)
#	define DSL_PMI_PCIE_PLATFORM_DATA_V2_INFO_STR	"V2 <Y>"
#else
#	define DSL_PMI_PCIE_PLATFORM_DATA_V2_INFO_STR	"V2 <N>"
#endif
#if defined(DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3) && (DSL_GFAST_PMI_PLATFORM_SUPPORT_VERS_V3 == 1)
#	define DSL_PMI_PCIE_PLATFORM_DATA_V3_INFO_STR	"V3 <Y>"
#else
#	define DSL_PMI_PCIE_PLATFORM_DATA_V3_INFO_STR	"V3 <N>"
#endif

#else
#	define DSL_PMI_PLATFORM_DATA_V0_INFO_STR	"V0 <->"
#	define DSL_PMI_PLATFORM_DATA_V1_INFO_STR	"V1 <->"
#	define DSL_PMI_PLATFORM_DATA_V2_INFO_STR	"V2 <->"
#	define DSL_PMI_PLATFORM_DATA_V3_INFO_STR	"V3 <->"

#	define DSL_PMI_PCIE_PLATFORM_DATA_NAME_INFO_STR	"not built-in"
#	define DSL_PMI_PCIE_PLATFORM_DATA_V0_INFO_STR	"V0 <->"
#	define DSL_PMI_PCIE_PLATFORM_DATA_V1_INFO_STR	"V1 <->"
#	define DSL_PMI_PCIE_PLATFORM_DATA_V2_INFO_STR	"V2 <->"
#	define DSL_PMI_PCIE_PLATFORM_DATA_V3_INFO_STR	"V3 <->"

#endif /* #if (DSL_PMI_SUPPORT_LINUX_PLATFORM_DRV == 1) */


#if (DSL_PMI_SUPPORT_LINUX_SYS_FS == 1)
/* ==================================================================
   sysfs attributes
*/
static ssize_t version_info_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

#if (defined(DSL_PMI_SIMULATION) && (DSL_PMI_SIMULATION == 1))
	sprintf(buf, "!!! COMPILED FOR SIMULATION !!!" PMI_CRLF);
#endif
	sprintf(&buf[strlen(buf)], "%s" PMI_CRLF, &g_dsl_pmi_drv_whatversion[4]);

	return strlen(buf) + 1;
}
static DEVICE_ATTR(version_info,  S_IRUGO, version_info_show, NULL);

static ssize_t built_info_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	sprintf(buf, "Config - Basic:" PMI_CRLF);
	sprintf(&buf[strlen(buf)], " Max Devs  = %d   Used Devs = %d (%s) Platform Data Version Used = 0x%02X" PMI_CRLF,
		DSL_PMI_MAX_SUPPORTED_DEVICES, DSL_PMI_G_CFG_USED_DEVS,
		(g_dsl_pmi_drv_config_locked) ? "LOCKED" : "UNLOCKED",
		DSL_PMI_PLATFORM_DATA_VERSION_USED);
	sprintf(&buf[strlen(buf)],
		"   " DSL_PMI_HAVE_PCIE_MODE_INFO_STR
		" | " DSL_PMI_HAVE_SPI_MODE_INFO_STR
		" | " DSL_PMI_HAVE_FLASH_MODE_INFO_STR
		PMI_CRLF);
	sprintf(&buf[strlen(buf)],
		"   " DSL_PMI_HAVE_SPI_DIRECT_INFO_STR
		" | " DSL_PMI_HAVE_SPI_FTDI_INFO_STR
		" | " DSL_PMI_SUPPORT_FLASH_PROG_INFO_STR
		PMI_CRLF);
	sprintf(&buf[strlen(buf)], "Feature:" PMI_CRLF);
	sprintf(&buf[strlen(buf)],
		"   " DSL_PMI_SUPPORT_PERIODIC_TASK_INFO_STR
		" | " DSL_PMI_SUPPORT_IRQ_INFO_STR
		PMI_CRLF);
	sprintf(&buf[strlen(buf)],
		"   " DSL_PMI_DEBUG_PRINT_INFO_STR
		" | " DSL_PMI_ERROR_PRINT_INFO_STR
		" | " DSL_PMI_SUPPORT_ERROR_STR_INFO_STR
		PMI_CRLF);
	sprintf(&buf[strlen(buf)],
		"   " DSL_PMI_SUPPORT_STATISTICS_INFO_STR
		" | " DSL_PMI_SUPPORT_MSG_TIME_INFO_STR
		" | " DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS_INFO_STR
		PMI_CRLF);
	sprintf(&buf[strlen(buf)],
		"   " DSL_PMI_SUPPORT_FW_DBG_BUF_INFO_STR
		" | " DSL_PMI_SUPPORT_THERMAL_INFO_STR
		PMI_CRLF);
	sprintf(&buf[strlen(buf)],
		"   " DSL_PMI_SUPPORT_EVT_INSERT_INFO_STR
		" | " DSL_PMI_SUPPORT_DBG_STREAMS_INFO_STR
		" | " DSL_PMI_SUPPORT_FW_DBG_BUF_INFO_STR
		PMI_CRLF);
	sprintf(&buf[strlen(buf)],
		"   " DSL_PMI_HAVE_PLATFORM_DRV_INFO_STR
		" | " DSL_PMI_SUPPORT_DP_ACCESS_INFO_STR
		" | " DSL_PMI_SUPPORT_DP_DRR_INFO_STR
		PMI_CRLF);

	sprintf(&buf[strlen(buf)], "Platform device Support: Name = "
		DSL_PMI_PCIE_PLATFORM_DATA_NAME_INFO_STR PMI_CRLF);
	sprintf(&buf[strlen(buf)],
		"   Drv Built-In Versions:  "
		"   " DSL_PMI_PLATFORM_DATA_V0_INFO_STR
		" | " DSL_PMI_PLATFORM_DATA_V1_INFO_STR
		" | " DSL_PMI_PLATFORM_DATA_V2_INFO_STR
		" | " DSL_PMI_PLATFORM_DATA_V3_INFO_STR
		PMI_CRLF);
	sprintf(&buf[strlen(buf)],
		"   PCIe Supported Versions:"
		"   " DSL_PMI_PCIE_PLATFORM_DATA_V0_INFO_STR
		" | " DSL_PMI_PCIE_PLATFORM_DATA_V1_INFO_STR
		" | " DSL_PMI_PCIE_PLATFORM_DATA_V2_INFO_STR
		" | " DSL_PMI_PCIE_PLATFORM_DATA_V3_INFO_STR
		PMI_CRLF);

	return strlen(buf) + 1;
}

static DEVICE_ATTR(built_info,  S_IRUGO, built_info_show, NULL);


static ssize_t statistic_info_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
#if (DSL_PMI_SUPPORT_STATISTICS == 1)

	int dev_num = MINOR(dev->devt);
	struct dsl_pmi_ioctl_dev_statistic_s *p_stat;
#if (DSL_PMI_SUPPORT_MSG_TIME == 1)
	struct pmi_msg_time_s *p_msg_tstat;
#endif

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dev_num >= DSL_PMI_MAX_SUPPORTED_DEVICES)
	{
		sprintf(buf, "sysfs - statistic_info: invalid dev_num=%d" PMI_CRLF, dev_num);
		return strlen(buf) + 1;
	}

	if (p_dsl_pmi_drv_dev_context[dev_num] == IFX_NULL)
	{
		sprintf(buf, "sysfs - statistic_info: dev[%d] not init" PMI_CRLF, dev_num);
		return strlen(buf) + 1;
	}

	p_stat = &p_dsl_pmi_drv_dev_context[dev_num]->dev_statistic;

	sprintf(buf, "Dev[%02d] - Statistics[%02d]" PMI_CRLF, dev_num, p_stat->dev_num);
	sprintf(&buf[strlen(buf)],
		" INT: MSI0 = %d, MSI1 = %d, MSG0 = %d, MISC = %d" PMI_CRLF
		" MSG: recv = %d, revcerr = %d, send = %d, senderr = %d, Ext EVT = %d" PMI_CRLF
		"      ACK = %d, ACK discard = %d, EVT = %d, EVT discard = %d" PMI_CRLF
		"      EVT dist = %d, EVT TAN Mismatch = %d" PMI_CRLF
		" MIS: L = %d, L err = %d, DL = %d, DL err = %d, RST SW = %d, RST HW = %d" PMI_CRLF,
		p_stat->int_msi0, p_stat->int_msi1, p_stat->int_msg0, p_stat->int_misc,
		p_stat->recvmsg, p_stat->recvmsgerr, p_stat->sendmsg, p_stat->sendmsgerr, p_stat->insextevt,
		p_stat->recvack, p_stat->recvackdiscard, p_stat->recvnfc, p_stat->recvnfcdiscard,
		p_stat->recvnfcdist, p_stat->recvnfctanmismatch,
		p_stat->fwload, p_stat->fwloaderr, p_stat->fwdl, p_stat->fwdlerr,
		p_stat->drvswrst, p_stat->mdihwrst);

#if (DSL_PMI_SUPPORT_MSG_TIME == 1)
	p_msg_tstat = &p_dsl_pmi_drv_dev_context[dev_num]->msg_tstat;
	sprintf(&buf[strlen(buf)], " Msg Send Time: min = %d, max = %d" PMI_CRLF,
			(unsigned int)p_msg_tstat->min_time, (unsigned int)p_msg_tstat->max_time);
	sprintf(&buf[strlen(buf)],
		" Msg Send - max Evt recv until ACK: " PMI_CRLF
		"     ack = %d, tout = %d, disc = %d (curr = %d)" PMI_CRLF,
		p_msg_tstat->msg_cnt_max_ack, p_msg_tstat->msg_cnt_max_tout,
		p_msg_tstat->msg_cnt_max_disc, p_msg_tstat->msg_cnt);

#endif

	return strlen(buf) + 1;
#else
		sprintf(buf, "sysfs - statistic_info: not compiled in" PMI_CRLF);
		return strlen(buf) + 1;
#endif
}

static ssize_t statistic_info_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
#if (DSL_PMI_SUPPORT_STATISTICS == 1)
	int dev_num = MINOR(dev->devt);
	unsigned int rst_mask = 0;
	ssize_t ret = -EINVAL;

	struct dsl_pmi_ioctl_dev_statistic_s *p_stat;

#	if (DSL_PMI_SUPPORT_MSG_TIME == 1)
	struct pmi_msg_time_s *p_msg_tstat;
#	endif

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dev_num >= DSL_PMI_MAX_SUPPORTED_DEVICES)
	{
		pr_err("sysfs - statistic_info_store: invalid dev_num=%d" PMI_CRLF, dev_num);
		return -EINVAL;
	}

	if (p_dsl_pmi_drv_dev_context[dev_num] == IFX_NULL)
	{
		pr_err("sysfs - statistic_info_store: dev[%d] not init" PMI_CRLF, dev_num);
		return -EINVAL;
	}
	if (sscanf(buf, "%u", &rst_mask) != 1)
	{
		pr_err("sysfs - statistic_info_store: invalid arg" PMI_CRLF);
		return -EINVAL;
	}

	if (rst_mask & 0x1)
	{
		p_stat = &p_dsl_pmi_drv_dev_context[dev_num]->dev_statistic;
		memset((void *)p_stat, 0x0, sizeof(struct dsl_pmi_ioctl_dev_statistic_s));
	}

#	if (DSL_PMI_SUPPORT_MSG_TIME == 1)
	if (rst_mask & 0x2)
	{
		p_msg_tstat = &p_dsl_pmi_drv_dev_context[dev_num]->msg_tstat;
		memset((void *)p_msg_tstat, 0x0, sizeof(struct pmi_msg_time_s));
	}
#	endif
	ret = size;

	return ret;
#else
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	pr_err("sysfs - statistic_info_store (reset): not compiled in" PMI_CRLF);

	return ret;
#endif
}

static DEVICE_ATTR(statistic_info,  S_IRUGO | S_IWUSR, statistic_info_show, statistic_info_store);


static ssize_t statistic_thr_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
#if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
	int i;
	volatile struct dsl_pmi_thr_statistics_s *p_thr_stats;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	for (i = 0; i < DRV_PMI_N_PERIODIC_THREADS; i++)
	{
		p_thr_stats = &g_dsl_pmi_thr_statistics[i];
		sprintf(buf, "pmi_thr[%02d] - Statistics" PMI_CRLF, i);
		sprintf(&buf[strlen(buf)], "  max_loop_ms = %5ld, max_process_ms = %5ld, max_sleep_ms = %5ld" PMI_CRLF,
			p_thr_stats->max_loop_ms, p_thr_stats->max_process_ms, p_thr_stats->max_sleep_ms);
		sprintf(&buf[strlen(buf)], "  sleep_full_cnt = %d, sleep_act_cnt = %d, "
			"sleep_half_cnt = %d, sleep_zero_cnt = %d" PMI_CRLF,
			p_thr_stats->sleep_full_cnt, p_thr_stats->sleep_act_cnt,
			p_thr_stats->sleep_half_cnt, p_thr_stats->sleep_zero_cnt);

	}

	return strlen(buf) + 1;
#else
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	sprintf(buf, "sysfs - statistic_thr: not compiled in" PMI_CRLF);
	return strlen(buf) + 1;
#endif
}


static ssize_t statistic_thr_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
#if (DSL_PMI_SUPPORT_PERIODIC_TASK == 1)
	unsigned int thr_num = 99;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%u", &thr_num) == 1)
	{
		if (thr_num < DRV_PMI_N_PERIODIC_THREADS)
		{
			memset((void *)&g_dsl_pmi_thr_statistics[thr_num], 0x0, sizeof(struct dsl_pmi_thr_statistics_s));
			ret = size;
		}
	}

	return ret;
#else
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	pr_err("sysfs - statistic_thr (reset): not compiled in" PMI_CRLF);
	return ret;
#endif
}

static DEVICE_ATTR(statistic_thr, S_IRUGO | S_IWUSR, statistic_thr_show, statistic_thr_store);


static ssize_t instance_info_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
#if (DSL_PMI_SUPPORT_INST_TRACE == 1)
	int dev_num = MINOR(dev->devt);
	int i;
	unsigned short *p_tmp;
	struct dsl_pmi_dev_context_s *p_device;
	struct dsl_pmi_user_instance_s *p_inst;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dev_num >= DSL_PMI_MAX_SUPPORTED_DEVICES)
	{
		sprintf(buf, "sysfs - instance_info: invalid dev_num=%d" PMI_CRLF, dev_num);
		return strlen(buf) + 1;
	}

	if (p_dsl_pmi_drv_dev_context[dev_num] == IFX_NULL)
	{
		sprintf(buf, "sysfs - instance_info: dev[%d] not init" PMI_CRLF, dev_num);
		return strlen(buf) + 1;
	}
	p_device = p_dsl_pmi_drv_dev_context[dev_num];

	sprintf(buf, "Dev[%02d] - Instance Info" PMI_CRLF, dev_num);
	for (i = 0; i < DSL_PMI_MAX_OPEN; i++)
	{
		if (p_device->p_inst[i])
		{
			p_inst = p_device->p_inst[i];

			sprintf(&buf[strlen(buf)],
				"Inst[%02d]  ioctl_last=0x%08X (type=0x%X, nr=0x%X, size=0x%X)" PMI_CRLF,
				DRV_PMI_INST_NUM_GET(p_inst), DSL_PMI_INST_IOCTL_LAST_GET(p_inst),
				_IOC_TYPE_PMI(DSL_PMI_INST_IOCTL_LAST_GET(p_inst)),
				_IOC_NR_PMI(DSL_PMI_INST_IOCTL_LAST_GET(p_inst)),
				_IOC_SIZE_PMI(DSL_PMI_INST_IOCTL_LAST_GET(p_inst)));
#			if (DSL_PMI_SUPPORT_INST_TRACE_EXT == 1)
			sprintf(&buf[strlen(buf)],
				"  use_cnt=%d task_pid=%d, task_vid=%d, task_name=%s" PMI_CRLF,
				DSL_PMI_INST_USE_CNT_GET(p_inst), DSL_PMI_INST_TASK_PID_GET(p_inst),
				DSL_PMI_INST_TASK_VID_GET(p_inst),
				(strlen(p_inst->inst_trace.inst_task_name) > 0) ?
					p_inst->inst_trace.inst_task_name : "not_set" );
#			endif

			p_tmp = (unsigned short *)&p_inst->cmd_data.cmd;
			sprintf(&buf[strlen(buf)],
				"  CMD Buf: 0x%04X 0x%04X 0x%04X 0x%04X 0x%04X 0x%04X" PMI_CRLF,
				p_tmp[0], p_tmp[1], p_tmp[2], p_tmp[3], p_tmp[4], p_tmp[5]);
			p_tmp = (unsigned short *)&p_inst->cmd_data.ack;
			sprintf(&buf[strlen(buf)],
				"  ACK Buf: 0x%04X 0x%04X 0x%04X 0x%04X 0x%04X 0x%04X" PMI_CRLF,
				p_tmp[0], p_tmp[1], p_tmp[2], p_tmp[3], p_tmp[4], p_tmp[5]);
			if (p_inst->p_evt_data != IFX_NULL)
			{
				sprintf(&buf[strlen(buf)],
					"  Evt: n_evt_buffers=%2d, evt_ctrl=0x%08X, fifo_count=%d" PMI_CRLF,
					p_inst->p_evt_data->n_evt_buffers,
					p_inst->p_evt_data->evt_cntrl,
					pmios_vfifo_get_count(&p_inst->p_evt_data->vfifo));
			}
		}
	}

	return strlen(buf) + 1;
#else
	sprintf(buf, "sysfs - instance_info: not compiled in" PMI_CRLF);
	return strlen(buf) + 1;
#endif	/* #if (DSL_PMI_SUPPORT_INST_TRACE == 1) */
}
static DEVICE_ATTR(instance_info,  S_IRUGO, instance_info_show, NULL);


static struct device_attribute *pmi_device_attrs[] = {
	&dev_attr_version_info,
	&dev_attr_built_info,
	&dev_attr_statistic_info,
	&dev_attr_statistic_thr,
	&dev_attr_instance_info,
	NULL
};

static int pmi_sysfs_reg(struct device *dev)
{
	int i;

	for (i = 0; pmi_device_attrs[i]; i++)
		{device_create_file(dev, pmi_device_attrs[i]);}

	return IFX_SUCCESS;
}

static int pmi_sysfs_unreg(struct device *dev)
{
	int i;

	for (i = 0; pmi_device_attrs[i]; i++)
		{device_remove_file(dev, pmi_device_attrs[i]);}

	return IFX_SUCCESS;
}


/* ==================================================================
   debug fs attributes
*/

static ssize_t debug_level_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	sprintf(buf, "Debug_Level=0x%08X (Log/Trace: REG_ACC=%d/%d, PCIE_ACC=%d/%d, PMI=%d/%d)" PMI_CRLF,
		DSL_PMI_G_CFG_DBG_LEVEL,
		(DSL_PMI_G_CFG_DBG_LEVEL >> 16) & 0x0000000F,
		(DSL_PMI_G_CFG_DBG_LEVEL >> 20) & 0x0000000F,
		(DSL_PMI_G_CFG_DBG_LEVEL >>  8) & 0x0000000F,
		(DSL_PMI_G_CFG_DBG_LEVEL >> 12) & 0x0000000F,
		DSL_PMI_G_CFG_DBG_LEVEL         & 0x0000000F,
		(DSL_PMI_G_CFG_DBG_LEVEL >>  4) & 0x0000000F);

	return strlen(buf) + 1;
}

static ssize_t debug_level_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dbg_level = DSL_PMI_G_CFG_DBG_LEVEL;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%u", &dbg_level) == 1)
	{
		drv_pmi_dbglevel_set(dbg_level);
		ret = size;
	}

	return ret;
}

static DEVICE_ATTR(debug_level, S_IRUGO | S_IWUSR, debug_level_show, debug_level_store);

static ssize_t glb_msg_trace_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	sprintf(buf, "glb_msg_trace=0x%08X " PMI_CRLF
		"0xMMEERRWW: MM=Misc EE=EVT RR=RdCMD WW=WrCMD" PMI_CRLF
		"MISC: Bit[7]=OFF" PMI_CRLF
		"      Bit[3-0]=Format (0=Msg, 1=RAW, 2=Py, 3=control_pmi)" PMI_CRLF
		"MSG: EVT, RD/WR Cmd" PMI_CRLF
		"      Bit[7]=Payload, [5]=ACK, [4]=CMD" PMI_CRLF
		"      Bit[2-0]=Debug Level" PMI_CRLF,
		DSL_PMI_G_CFG_MTRACE);

	return strlen(buf) + 1;
}

static ssize_t glb_msg_trace_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int mt_trace = DSL_PMI_G_CFG_MTRACE;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%i", (int*)&mt_trace) == 1)
	{
		DSL_PMI_G_CFG_MTRACE = mt_trace;
		ret = size;
	}

	return ret;
}

static DEVICE_ATTR(glb_msg_trace,  S_IRUGO | S_IWUSR, glb_msg_trace_show, glb_msg_trace_store);



static ssize_t block_tout_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	sprintf(buf, "block_tout=0x%08X " PMI_CRLF,
		DSL_PMI_G_CFG_BLOCK_TOUT);

	return strlen(buf) + 1;
}

static ssize_t block_tout_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int block_tout = DSL_PMI_G_CFG_BLOCK_TOUT;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%u", &block_tout) == 1)
	{
		DSL_PMI_G_CFG_BLOCK_TOUT = block_tout;
		ret = size;
	}

	return ret;
}

static DEVICE_ATTR(block_tout,  S_IRUGO | S_IWUSR, block_tout_show, block_tout_store);


static ssize_t osccfg_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	sprintf(buf, "osccfg=0x%08X " PMI_CRLF,
		DSL_PMI_G_CFG_OSCCFG);

	return strlen(buf) + 1;
}

static ssize_t osccfg_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int osccfg = DSL_PMI_G_CFG_OSCCFG;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%i", (int*)&osccfg) == 1)
	{
		DSL_PMI_G_CFG_OSCCFG = osccfg;
		ret = size;
	}

	return ret;
}

static DEVICE_ATTR(osccfg,  S_IRUGO | S_IWUSR, osccfg_show, osccfg_store);

static ssize_t glb_fw_file_name_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"%s" PMI_CRLF PMI_CRLF, DSL_PMI_G_CFG_FW_FILE_NAME);

	return strlen(buf) + 1;
}

static ssize_t glb_fw_file_name_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%64s", DSL_PMI_G_CFG_FW_FILE_NAME) != 1)
	{
		DSL_PMI_G_CFG_FW_FILE_NAME[0] = '\0';
		return ret;
	}
	DSL_PMI_G_CFG_FW_FILE_NAME[DSL_PMI_FW_FILE_NAME_LEN_MAX - 1] = '\0';
	ret = size;

	return ret;
}

static DEVICE_ATTR(glb_fw_file_name,  S_IRUGO | S_IWUSR, glb_fw_file_name_show, glb_fw_file_name_store);

static ssize_t glb_fw_dir_name_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"%s" PMI_CRLF PMI_CRLF, DSL_PMI_G_CFG_FW_DIR_NAME);

	return strlen(buf) + 1;
}

static ssize_t glb_fw_dir_name_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%64s", DSL_PMI_G_CFG_FW_DIR_NAME) != 1)
	{
		DSL_PMI_G_CFG_FW_DIR_NAME[0] = '\0';
		return ret;
	}
	DSL_PMI_G_CFG_FW_DIR_NAME[DSL_PMI_FW_FILE_NAME_LEN_MAX - 1] = '\0';
	ret = size;

	return ret;
}

static DEVICE_ATTR(glb_fw_dir_name,  S_IRUGO | S_IWUSR, glb_fw_dir_name_show, glb_fw_dir_name_store);

static ssize_t force_dev_type_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	sprintf(buf, "force_dev_type=0x%08X " PMI_CRLF,
		DSL_PMI_G_CFG_FORCED_DEV_TYPE);

	return strlen(buf) + 1;
}

static ssize_t force_dev_type_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_type = DSL_PMI_G_CFG_FORCED_DEV_TYPE;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%i", (int*)&dev_type) == 1)
	{
		DSL_PMI_G_CFG_FORCED_DEV_TYPE = dev_type;
		ret = size;
	}

	return ret;
}

static DEVICE_ATTR(force_dev_type,  S_IRUGO | S_IWUSR, force_dev_type_show, force_dev_type_store);


static ssize_t force_run_state_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	sprintf(buf, "force_run_state=0x%08X " PMI_CRLF,
		DSL_PMI_G_CFG_FORCE_RUN_STATE);

	return strlen(buf) + 1;
}

static ssize_t force_run_state_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int run_state = DSL_PMI_G_CFG_FORCE_RUN_STATE;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%i", (int*)&run_state) == 1)
	{
		DSL_PMI_G_CFG_FORCE_RUN_STATE = run_state;
		ret = size;
	}

	return ret;
}

static DEVICE_ATTR(force_run_state,  S_IRUGO | S_IWUSR, force_run_state_show, force_run_state_store);


static ssize_t pss_addr_mb_desc_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	sprintf(buf, "pss_addr_mb_desc=0x%08X " PMI_CRLF,
		DSL_PMI_G_CFG_MBOX_DESC_LOCATION);

	return strlen(buf) + 1;
}

static ssize_t pss_addr_mb_desc_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int pss_addr_mb_desc = DSL_PMI_G_CFG_MBOX_DESC_LOCATION;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%i", (int*)&pss_addr_mb_desc) == 1)
	{
		DSL_PMI_G_CFG_MBOX_DESC_LOCATION = pss_addr_mb_desc;
		ret = size;
	}

	return ret;
}

static DEVICE_ATTR(pss_addr_mb_desc,  S_IRUGO | S_IWUSR, pss_addr_mb_desc_show, pss_addr_mb_desc_store);


static ssize_t p0_start_addr_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	sprintf(buf, "p0_start_addr=0x%08X " PMI_CRLF,
		DSL_PMI_G_CFG_P0_START_ADDR);

	return strlen(buf) + 1;
}

static ssize_t p0_start_addr_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int p0_start_addr = DSL_PMI_G_CFG_P0_START_ADDR;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%i", (int*)&p0_start_addr) == 1)
	{
		DSL_PMI_G_CFG_P0_START_ADDR = p0_start_addr;
		ret = size;
	}

	return ret;
}

static DEVICE_ATTR(p0_start_addr,  S_IRUGO | S_IWUSR, p0_start_addr_show, p0_start_addr_store);


static ssize_t fwdl_control_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	sprintf(buf,
		"fwdl_control=0x%08X" PMI_CRLF
		"   0x01: skip CRC check" PMI_CRLF
		"   0x02: skip dev rst" PMI_CRLF
		"   0x04: skip dev start" PMI_CRLF
		"   0x10: show img hdr" PMI_CRLF,
		DSL_PMI_G_CFG_FWDL_CNTRL);

	return strlen(buf) + 1;
}

static ssize_t fwdl_control_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int fwdl_control = DSL_PMI_G_CFG_FWDL_CNTRL;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%i", (int*)&fwdl_control) == 1)
	{
		DSL_PMI_G_CFG_FWDL_CNTRL = (fwdl_control & DSL_PMI_IOCTL_FW_DL_CNTRL_ALL);
		ret = size;
	}

	return ret;
}

static DEVICE_ATTR(fwdl_control,  S_IRUGO | S_IWUSR, fwdl_control_show, fwdl_control_store);


static ssize_t test_mem_map_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
#if (DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS == 1)
	int cnt = 0;
	unsigned int mem_mask = 0;
	struct pmi_mem_entry_s *p_entry = &pmi_test_mem_table[0];

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	sprintf(buf, "Built-in test: mem map" PMI_CRLF);
	sprintf(&buf[strlen(buf)],
		"\t        address    size            w/r." PMI_CRLF);
	while (p_entry->mem_addr != 0xFFFFFFFF)
	{
		sprintf(&buf[strlen(buf)],
			"\t[%02d]: 0x%08X 0x%06X (%6d) %c/%c  %s" PMI_CRLF,
			cnt, p_entry->mem_addr, p_entry->mem_size, p_entry->mem_size,
			(p_entry->mem_ctrl & PMI_MEM_ACC_WR) ? 'w' : '-',
			(p_entry->mem_ctrl & PMI_MEM_ACC_RD) ? 'r' : '-',
			p_entry->p_descr);

		mem_mask |= (0x1 << cnt);
		cnt++;
		p_entry++;
	}
	pmi_test_mem_table_cnt = cnt;

	sprintf(&buf[strlen(buf)],
		"\t==> n_blocks=%d, sel_mask=0x%08X" PMI_CRLF, cnt, mem_mask);
	sprintf(&buf[strlen(buf)],
		"Usage Set: \n"
		"echo <idx> <addr> <size_byte> > test_mem_map" PMI_CRLF);

	return strlen(buf) + 1;
#else
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	sprintf(buf, "sysfs - built-in test: not compiled in" PMI_CRLF);
	return strlen(buf) + 1;
#endif
}

static ssize_t test_mem_map_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
#if (DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS == 1)
	int cnt = pmi_test_mem_table_cnt, idx = -1;
	unsigned int addr = 0, size_byte = 0;
	ssize_t ret = -EINVAL;
	struct pmi_mem_entry_s *p_entry = &pmi_test_mem_table[0];

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%i %i %i", &idx, &addr, &size_byte) == 3)
	{
		if (cnt == -1)
		{
			while (p_entry->mem_addr != 0xFFFFFFFF)
			{
				p_entry++;
				cnt++;
			}
			pmi_test_mem_table_cnt = cnt;
		}
		if ((idx >= 0) && (idx < cnt))
		{
			pmi_test_mem_table[idx].mem_addr = addr;
			pmi_test_mem_table[idx].mem_size = size_byte;
			ret = size;
		}
	}

	return ret;
#else
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	return -EINVAL;
#endif
}

static DEVICE_ATTR(test_mem_map,  S_IRUGO | S_IWUSR, test_mem_map_show, test_mem_map_store);


static ssize_t test_pss_sel_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

#if (DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS == 1)
	sprintf(buf, "test_pss_sel=%X " PMI_CRLF,
		DSL_PMI_G_CFG_TEST_PSS_SEL);

	return strlen(buf) + 1;
#else
	sprintf(buf, "sysfs - built-in test: not compiled in" PMI_CRLF);
	return strlen(buf) + 1;
#endif
}

static ssize_t test_pss_sel_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{

#if (DSL_PMI_SUPPORT_DRV_BUILTIN_TESTS == 1)
	unsigned int test_pss_sel = DSL_PMI_G_CFG_TEST_PSS_SEL;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%i", &test_pss_sel) == 1)
	{
		if (test_pss_sel == 0 || test_pss_sel == 1)
		{
			DSL_PMI_G_CFG_TEST_PSS_SEL = test_pss_sel;
			ret = size;
		}
	}

	return ret;
#else
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	return -EINVAL;
#endif
}

static DEVICE_ATTR(test_pss_sel, S_IRUGO | S_IWUSR, test_pss_sel_show, test_pss_sel_store);


static ssize_t debug_control_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	sprintf(buf, "debug_control=0x%08X" PMI_CRLF, DSL_PMI_G_CFG_DBG_CONTROL);

	return strlen(buf) + 1;
}

static ssize_t debug_control_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	int debug_control = 0;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%i", &debug_control) == 1)
	{
		DSL_PMI_G_CFG_DBG_CONTROL = (IFX_uint_t)debug_control;
		ret = size;
	}

	return ret;
}

static DEVICE_ATTR(debug_control, S_IRUGO | S_IWUSR, debug_control_show, debug_control_store);

static struct device_attribute *pmi_device_attrs_dbg[] = {
	&dev_attr_debug_level,
	&dev_attr_glb_msg_trace,
	&dev_attr_block_tout,
	&dev_attr_osccfg,
	&dev_attr_glb_fw_file_name,
	&dev_attr_glb_fw_dir_name,
	&dev_attr_force_dev_type,
	&dev_attr_force_run_state,
	&dev_attr_pss_addr_mb_desc,
	&dev_attr_p0_start_addr,
	&dev_attr_fwdl_control,
	&dev_attr_test_mem_map,
	&dev_attr_test_pss_sel,
	&dev_attr_debug_control,
	NULL
};


static int pmi_sysfs_debug_reg(struct device *dev)
{
	int i;

	for (i = 0; pmi_device_attrs_dbg[i]; i++)
		{device_create_file(dev, pmi_device_attrs_dbg[i]);}

	return IFX_SUCCESS;
}

static int pmi_sysfs_debug_unreg(struct device *dev)
{
	int i;

	for (i = 0; pmi_device_attrs_dbg[i]; i++)
		{device_remove_file(dev, pmi_device_attrs_dbg[i]);}

	return IFX_SUCCESS;
}

/* ==================================================================
   Bonding fs attributes
*/

static ssize_t icb_setup_ctrl_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"0x%08X" PMI_CRLF PMI_CRLF, DSL_PMI_G_CFG_ICB_CNTRL);

	snprintf(CURR_POS(buf), REMAIN_PSZ(buf), "Usage" PMI_CRLF);
	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"\t0x0001: Skip TX Delay config write" PMI_CRLF
		"\t0x0002: Skip RX Delay config write" PMI_CRLF
		"\t0x0004: Skip clock enable setup" PMI_CRLF
		"\t0x0008: force ICB link up" PMI_CRLF
		"\t0x0100: select internal Clk termination" PMI_CRLF);

	return strlen(buf) + 1;
}

static ssize_t icb_setup_ctrl_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int icb_cntrl = 0;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%u", &icb_cntrl) == 1)
	{
		DSL_PMI_G_CFG_ICB_CNTRL = icb_cntrl;
		ret = size;
	}

	return ret;
}
static DEVICE_ATTR(icb_setup_ctrl, S_IRUGO | S_IWUSR, icb_setup_ctrl_show, icb_setup_ctrl_store);


static ssize_t icb_link_up_timeout_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"0x%08X" PMI_CRLF PMI_CRLF, DSL_PMI_G_CFG_ICB_LINK_UP_TO);

	return strlen(buf) + 1;
}

static ssize_t icb_link_up_timeout_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int icb_link_up_timeout_ms = 0;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%u", &icb_link_up_timeout_ms) == 1)
	{
		DSL_PMI_G_CFG_ICB_LINK_UP_TO = icb_link_up_timeout_ms;
		ret = size;
	}

	return ret;
}

static DEVICE_ATTR(icb_link_up_timeout_ms, S_IRUGO | S_IWUSR, icb_link_up_timeout_show, icb_link_up_timeout_store);


static ssize_t icb_tx_del_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"%d" PMI_CRLF PMI_CRLF, DSL_PMI_G_CFG_ICB_TX_DELAY);

	return strlen(buf) + 1;
}

static ssize_t icb_tx_del_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int del_ps = 0;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%u", &del_ps) == 1)
	{
		if (drv_pmi_icb_del_ps_calc_set(0, del_ps) == IFX_SUCCESS)
			{ret = size;}
	}

	return ret;
}

static DEVICE_ATTR(icb_tx_del_ps, S_IRUGO | S_IWUSR, icb_tx_del_show, icb_tx_del_store);


static ssize_t icb_rx_del_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"%d" PMI_CRLF PMI_CRLF, DSL_PMI_G_CFG_ICB_RX_DELAY);

	return strlen(buf) + 1;
}

static ssize_t icb_rx_del_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int del_ps = 0;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%u", &del_ps) == 1)
	{
		if (drv_pmi_icb_del_ps_calc_set(1, del_ps) == IFX_SUCCESS)
			{ret = size;}
	}

	return ret;
}

static DEVICE_ATTR(icb_rx_del_ps, S_IRUGO | S_IWUSR, icb_rx_del_show, icb_rx_del_store);


static ssize_t icb_tx_cfg_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	snprintf(buf, PMIOS_PSZ,
		"ICB TX Cfg: kval=0x%04X mreq=0x%04X mblk=0x%04X dellen=0x%04X" PMI_CRLF
		"(Usage: kval=<kval> mreq=<mreq> mblk=<mblk> dellen=<dellen>" PMI_CRLF,
		DSL_PMI_G_CFG_ICB_TX_KVAL, DSL_PMI_G_CFG_ICB_TX_MREQ,
		DSL_PMI_G_CFG_ICB_TX_MBLK, DSL_PMI_G_CFG_ICB_TX_DELLEN);

	return strlen(buf) + 1;
}

static ssize_t icb_tx_cfg_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int val_cfg[4] = {0, 0, 0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "kval=0x%04X mreq=0x%04X mblk=0x%04X dellen=0x%04X",
		&val_cfg[0], &val_cfg[1], &val_cfg[2], &val_cfg[3]) == 4)
	{
		(void)drv_pmi_icb_del_reg_calc_set(
			0, (IFX_uint_t)val_cfg[0],
			(IFX_uint_t)val_cfg[1], (IFX_uint_t)val_cfg[2]);
		DSL_PMI_G_CFG_ICB_TX_DELLEN = val_cfg[3];
	}

	return ret;
}

static DEVICE_ATTR(icb_tx_cfg, S_IRUGO | S_IWUSR, icb_tx_cfg_show, icb_tx_cfg_store);

static ssize_t icb_rx_cfg_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	snprintf(buf, PMIOS_PSZ,
		"ICB RX Cfg: kval=0x%04X mreq=0x%04X mblk=0x%04X dellen=0x%04X" PMI_CRLF
		"(Usage: kval=<kval> mreq=<mreq> mblk=<mblk> dellen=<dellen>" PMI_CRLF,
		DSL_PMI_G_CFG_ICB_RX_KVAL, DSL_PMI_G_CFG_ICB_RX_MREQ,
		DSL_PMI_G_CFG_ICB_RX_MBLK, DSL_PMI_G_CFG_ICB_RX_DELLEN);

	return strlen(buf) + 1;
}

static ssize_t icb_rx_cfg_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int val_cfg[4] = {0, 0, 0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "kval=0x%04X mreq=0x%04X mblk=0x%04X dellen=0x%04X",
		&val_cfg[0], &val_cfg[1], &val_cfg[2], &val_cfg[3]) == 4)
	{
		(void)drv_pmi_icb_del_reg_calc_set(
			1, (IFX_uint_t)val_cfg[0],
			(IFX_uint_t)val_cfg[1], (IFX_uint_t)val_cfg[2]);
		DSL_PMI_G_CFG_ICB_RX_DELLEN = val_cfg[3];
	}

	return ret;
}

static DEVICE_ATTR(icb_rx_cfg, S_IRUGO | S_IWUSR, icb_rx_cfg_show, icb_rx_cfg_store);

static struct device_attribute *pmi_device_attrs_icb[] = {
	&dev_attr_icb_setup_ctrl,
	&dev_attr_icb_link_up_timeout_ms,
	&dev_attr_icb_tx_del_ps,
	&dev_attr_icb_rx_del_ps,
	&dev_attr_icb_tx_cfg,
	&dev_attr_icb_rx_cfg,
	NULL
};

static int pmi_sysfs_icb_reg(struct device *dev)
{
	int i;

	for (i = 0; pmi_device_attrs_icb[i]; i++)
		{device_create_file(dev, pmi_device_attrs_icb[i]);}

	return IFX_SUCCESS;
}

static int pmi_sysfs_icb_unreg(struct device *dev)
{
	int i;

	for (i = 0; pmi_device_attrs_icb[i]; i++)
		{device_remove_file(dev, pmi_device_attrs_icb[i]);}

	return IFX_SUCCESS;
}


#if (DSL_PMI_SUPPORT_TFW == 1)

static ssize_t pmi_tfw_cfg_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	int dev_num = MINOR(dev->devt);
	struct pmi_tfw_context_s *p_tfw_ctx = IFX_NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dev_num >= DSL_PMI_MAX_SUPPORTED_DEVICES)
	{
		snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"sysfs - TFW config: invalid dev_num=%d" PMI_CRLF, dev_num);
		return strlen(buf) + 1;
	}
	if ((p_dsl_pmi_drv_dev_context[dev_num] == IFX_NULL) ||
	    (p_dsl_pmi_drv_dev_context[dev_num]->p_tfw_ctx == IFX_NULL))
	{
		snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"sysfs - TFW config: dev[%d] not init" PMI_CRLF, dev_num);
		return strlen(buf) + 1;
	}
	p_tfw_ctx = p_dsl_pmi_drv_dev_context[dev_num]->p_tfw_ctx;

	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"Dev[%02d] - TFW Config" PMI_CRLF, dev_num);
	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  e_tfw_payl_filter_mode=%d, drv_data_trans=%d, window_size=%d "
		"  tfw_sec_buf_size=%d, tfw_buffer_size=%d (0x%X)"  PMI_CRLF,
		p_tfw_ctx->e_tfw_payl_filter_mode, p_tfw_ctx->e_drv_data_trans,
		p_tfw_ctx->user_window_size, p_tfw_ctx->tfw_buf.tfw_sec_buf_size,
		p_tfw_ctx->tfw_buf.tfw_buffer_size, p_tfw_ctx->tfw_buf.tfw_buffer_size);

	return strlen(buf) + 1;
}
static DEVICE_ATTR(tfw_cfg, S_IRUGO, pmi_tfw_cfg_show, NULL);

static ssize_t pmi_tfw_status_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	int dev_num = MINOR(dev->devt);
	struct pmi_tfw_context_s *p_tfw_ctx = IFX_NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dev_num >= DSL_PMI_MAX_SUPPORTED_DEVICES)
	{
		snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"sysfs - TFW Status: invalid dev_num=%d" PMI_CRLF, dev_num);
		return strlen(buf) + 1;
	}
	if ((p_dsl_pmi_drv_dev_context[dev_num] == IFX_NULL) ||
	    (p_dsl_pmi_drv_dev_context[dev_num]->p_tfw_ctx == IFX_NULL))
	{
		snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"sysfs - TFW Status: dev[%d] not init" PMI_CRLF, dev_num);
		return strlen(buf) + 1;
	}
	p_tfw_ctx = p_dsl_pmi_drv_dev_context[dev_num]->p_tfw_ctx;

	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"Dev[%02d] - TFW Status" PMI_CRLF, dev_num);
	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  drv_data_trans=%d, window_size=%d" PMI_CRLF
		"  tfw_sec_buf_size=%d (0x%X), tfw_buffer_size=%d (0x%X)" PMI_CRLF
		"  tfw_wr_data_size=%d, tfw_flush_data_size=%d tfw_total_data_size=%d" PMI_CRLF,
		p_tfw_ctx->e_drv_data_trans, p_tfw_ctx->user_window_size,
		p_tfw_ctx->tfw_buf.tfw_sec_buf_size, p_tfw_ctx->tfw_buf.tfw_sec_buf_size,
		p_tfw_ctx->tfw_buf.tfw_buffer_size, p_tfw_ctx->tfw_buf.tfw_buffer_size,
		p_tfw_ctx->tfw_buf.tfw_wr_data_size, p_tfw_ctx->tfw_buf.tfw_flush_data_size,
		p_tfw_ctx->tfw_buf.tfw_total_data_size);

	return strlen(buf) + 1;
}
static DEVICE_ATTR(tfw_status, S_IRUGO, pmi_tfw_status_show, NULL);

static ssize_t pmi_tfw_statistic_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	int dev_num = MINOR(dev->devt);
	struct dsl_pmi_tfw_statistic_s *p_stat;

#	if (DSL_PMI_SUPPORT_STATISTICS == 1)

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dev_num >= DSL_PMI_MAX_SUPPORTED_DEVICES)
	{
		snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"sysfs - TFW statistic_info: invalid dev_num=%d" PMI_CRLF, dev_num);
		return strlen(buf) + 1;
	}
	if (p_dsl_pmi_drv_dev_context[dev_num] == IFX_NULL)
	{
		snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"sysfs - TFW statistic_info: dev[%d] not init" PMI_CRLF, dev_num);
		return strlen(buf) + 1;
	}
	p_stat = &p_dsl_pmi_drv_dev_context[dev_num]->tfw_statistic;

	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"Dev[%02d] - TFW Statistics" PMI_CRLF, dev_num);
	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		" d2h_msg_total=%d, d2h_msg_total_size=%d" PMI_CRLF
		" d2h_msg_total_disc=%d, d2h_msg_total_disc_size=%d" PMI_CRLF
		" evt_proc=%d, evt_proc_size=%d" PMI_CRLF
		" evt_proc_disc=%d, evt_proc_disc_size=%d" PMI_CRLF
		" evt_b2u=%d, evt_b2u_size=%d" PMI_CRLF
		" n_sect_ind_start=%d, n_sect_ind_stop=%d, n_sect_ind_flush=%d" PMI_CRLF,
		p_stat->tfw_d2h_msg_total, p_stat->tfw_d2h_msg_total_size,
		p_stat->tfw_d2h_msg_total_disc, p_stat->tfw_d2h_msg_total_disc_size,
		p_stat->tfw_evt_proc, p_stat->tfw_evt_proc_size,
		p_stat->tfw_evt_proc_disc, p_stat->tfw_evt_proc_disc_size,
		p_stat->tfw_evt_b2u, p_stat->tfw_evt_b2u_size,
		p_stat->tfw_n_sect_ind_start, p_stat->tfw_n_sect_ind_stop,p_stat->tfw_n_sect_ind_flush);

	return strlen(buf) + 1;
#	else
	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"sysfs - TFW statistic_info: not compiled in" PMI_CRLF);
	return strlen(buf) + 1;
#	endif
}
static DEVICE_ATTR(tfw_statistic, S_IRUGO, pmi_tfw_statistic_show, NULL);


/* Buffer show
   - TFW internal buffer
     - start offset + size

   - Node Dir show
     - single node / all nodes
     - Datagram show + payload
*/

static void tfw_buffer__print(
	char *buf,
	struct pmi_tfw_buffer_s *p_tfw_buf,
	unsigned char *p_start,
	unsigned int show_size)
{
	unsigned int i;

	for (i = 0; i < show_size; i++)
	{
		if (!(i & 0xF))
		{
			snprintf(CURR_POS(buf), REMAIN_PSZ(buf), PMI_CRLF);
		}
		snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			" %02X", *p_start++);
		if (p_start >= p_tfw_buf->p_tfw_buf_end)
			{p_start = p_tfw_buf->p_tfw_buf_start;}
	}
	snprintf(CURR_POS(buf), REMAIN_PSZ(buf), PMI_CRLF);

	return;
}


static unsigned int tfw_buffer_show_offset = 0x0;
static unsigned int tfw_buffer_show_size = 0x0;
static unsigned int tfw_buffer_show_ctrl = 0x0;

static ssize_t pmi_tfw_buffer_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	int dev_num = MINOR(dev->devt);
	unsigned char *p_start;
	struct pmi_tfw_context_s *p_tfw_ctx = IFX_NULL;
	struct pmi_tfw_buffer_s *p_tfw_buf;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dev_num >= DSL_PMI_MAX_SUPPORTED_DEVICES)
	{
		snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"sysfs - TFW Buffer Show: invalid dev_num=%d" PMI_CRLF, dev_num);
		return strlen(buf) + 1;
	}
	if ((p_dsl_pmi_drv_dev_context[dev_num] == IFX_NULL) ||
	    (p_dsl_pmi_drv_dev_context[dev_num]->p_tfw_ctx == IFX_NULL))
	{
		snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"sysfs - TFW Buffer Show: dev[%d] not init" PMI_CRLF, dev_num);
		return strlen(buf) + 1;
	}
	p_tfw_ctx = p_dsl_pmi_drv_dev_context[dev_num]->p_tfw_ctx;
	p_tfw_buf = &p_tfw_ctx->tfw_buf;

	if ((tfw_buffer_show_offset >= p_tfw_buf->tfw_buffer_size) ||
	    (tfw_buffer_show_size >= p_tfw_buf->tfw_buffer_size))
	{
		snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"sysfs - TFW Buffer Show: dev[%d] invalid offset=%d, size=%d (buffer_size=%d)" PMI_CRLF,
			dev_num, tfw_buffer_show_offset, tfw_buffer_show_size, p_tfw_buf->tfw_buffer_size);
		return strlen(buf) + 1;
	}
	p_start = p_tfw_buf->p_tfw_buf_start + tfw_buffer_show_offset;

	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"Dev[%02d] - TFW Buffer Show: offset=0x%04X, size=0x%X (%d)" PMI_CRLF,
		dev_num, tfw_buffer_show_offset, tfw_buffer_show_size, tfw_buffer_show_size);
	tfw_buffer__print(buf, p_tfw_buf, p_start, tfw_buffer_show_size);

	return strlen(buf) + 1;
}

static ssize_t pmi_tfw_buffer_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	int retval = -1;
	int show_offset = 0, show_size = 0, show_ctrl = 0;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	retval = sscanf(buf, "%i %i %i", &show_offset, &show_size, &show_ctrl);
	if (retval == 3)
	{
		tfw_buffer_show_offset = (unsigned int)show_offset;
		tfw_buffer_show_size = (unsigned int)(show_size > 1024) ? 1024 : show_size;
		tfw_buffer_show_ctrl = (unsigned int)show_ctrl;
		ret = size;
	}
	else
	{
		pr_info("Usage: setup TFW Buffer show:" PMI_CRLF
			" echo <start_off> <size> <cntrl_mask> > sys-fs entry" PMI_CRLF
			"  <start_off>:  start offset within the TFW buffer" PMI_CRLF
			"  <size>:       number of bytes to show (max 1024)" PMI_CRLF
			"  <cntrl_mask>: currently not used" PMI_CRLF);
	}

	return ret;
}
static DEVICE_ATTR(tfw_buffer, S_IRUGO | S_IWUSR, pmi_tfw_buffer_show, pmi_tfw_buffer_store);


#if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)
#include "drv_dsl_pmi_fw_include.h"

/* show node - start at the current write position (decrement) */
#define PMI_SYS_TFW_NODE_SHOW_START_NODE_WR	0x01u
/* show node - start at the current read position (increment) */
#define PMI_SYS_TFW_NODE_SHOW_START_NODE_RD	0x02u

/* show node - show only used nodes */
#define PMI_SYS_TFW_NODE_SHOW_USED		0x10u
/* show node - show buffer content (FW EOC Msg header) */
#define PMI_SYS_TFW_NODE_SHOW_BUF_SHOW		0x20u

static unsigned int tfw_node_show_start_off = 0x0;
static unsigned int tfw_node_show_cnt = 0x0;
static unsigned int tfw_node_show_ctrl = 0x0;

static void tfw_node__print(
	char *buf,
	struct pmi_tfw_buffer_s *p_tfw_buf,
	unsigned int node_curr,
	unsigned int show_ctrl)
{
	unsigned int buffer_show_size = sizeof(struct vrx618_fw_tfw_eoc_dgr_hdr_s);
	struct pmi_tfw_buffer_dgr_node_s *p_node_curr = &p_tfw_buf->p_node_root[node_curr];

	if ((show_ctrl & PMI_SYS_TFW_NODE_SHOW_USED) &&
	    (p_node_curr->p_fw_eoc_msg_start == IFX_NULL))
		{return;}

	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  Node[%02d] - fw_eoc_msg=0x%pX, eoc_dgr=0x%pX, total_len=0x%X (%d) (waiting=%d)" PMI_CRLF,
		node_curr, p_node_curr->p_fw_eoc_msg_start, p_node_curr->p_eoc_dgr_start,
		p_node_curr->fw_eoc_msg_total_len, p_node_curr->fw_eoc_msg_total_len,
		p_node_curr->waiting_data);

	if ((show_ctrl & PMI_SYS_TFW_NODE_SHOW_BUF_SHOW) &&
	    (p_node_curr->p_fw_eoc_msg_start != IFX_NULL))
		{tfw_buffer__print(buf, p_tfw_buf,
			p_node_curr->p_fw_eoc_msg_start, buffer_show_size);}

	return;
}

static ssize_t pmi_tfw_node_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	int dev_num = MINOR(dev->devt);
	unsigned int i, node_curr, node_cnt;
	struct pmi_tfw_context_s *p_tfw_ctx = IFX_NULL;
	struct pmi_tfw_buffer_s *p_tfw_buf;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dev_num >= DSL_PMI_MAX_SUPPORTED_DEVICES)
	{
		snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"sysfs - TFW Buffer Show: invalid dev_num=%d" PMI_CRLF, dev_num);
		return strlen(buf) + 1;
	}
	if ((p_dsl_pmi_drv_dev_context[dev_num] == IFX_NULL) ||
	    (p_dsl_pmi_drv_dev_context[dev_num]->p_tfw_ctx == IFX_NULL))
	{
		snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"sysfs - TFW Buffer Show: dev[%d] not init" PMI_CRLF, dev_num);
		return strlen(buf) + 1;
	}
	p_tfw_ctx = p_dsl_pmi_drv_dev_context[dev_num]->p_tfw_ctx;
	p_tfw_buf = &p_tfw_ctx->tfw_buf;

	if ((p_tfw_ctx->e_tfw_payl_filter_mode != e_tfw_payl_filter_mode_eoc_msg) ||
	    (p_tfw_buf->p_node_root == IFX_NULL))
	{
		snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"sysfs - TFW Buffer Show: dev[%d] EOC msg not configured (filter=%d)" PMI_CRLF,
			dev_num, p_tfw_ctx->e_tfw_payl_filter_mode);
		return strlen(buf) + 1;
	}

	switch (tfw_node_show_ctrl & 0x3)
	{
	case PMI_SYS_TFW_NODE_SHOW_START_NODE_WR:
		node_curr = p_tfw_buf->curr_node_wr;
	break;
	case PMI_SYS_TFW_NODE_SHOW_START_NODE_RD:
		node_curr = p_tfw_buf->curr_node_rd;
	break;
	default:
		node_curr = (tfw_node_show_start_off >= p_tfw_buf->n_nodes) ? 0 : tfw_node_show_start_off;
	}
	node_cnt = ((tfw_node_show_cnt > p_tfw_buf->n_nodes) || (tfw_node_show_cnt == 0)) ?
		1 : tfw_node_show_cnt;

	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"Dev[%02d] - TFW Node Show: nodes=%d, curr_wr=%d, curr_rd=%d" PMI_CRLF,
		dev_num, p_tfw_buf->n_nodes, p_tfw_buf->curr_node_wr, p_tfw_buf->curr_node_rd);
	for (i = 0; i < node_cnt; i++)
	{
		tfw_node__print(buf, p_tfw_buf, node_curr, tfw_node_show_ctrl);

		if ((tfw_node_show_ctrl & 0x3) == PMI_SYS_TFW_NODE_SHOW_START_NODE_WR)
		{
			if (node_curr == 0)
				{node_curr = p_tfw_buf->n_nodes;}
			node_curr--; /* show previous written nodes - dec*/
		}
		else
		{
			if (node_curr >= p_tfw_buf->n_nodes)
				{node_curr = 0;}
			node_curr++;
		}
	}

	return strlen(buf) + 1;
}

static ssize_t pmi_tfw_node_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	int retval = -1;
	int show_start_off = 0, show_cnt = 0, show_ctrl = 0;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	retval = sscanf(buf, "%i %i %i", &show_start_off, &show_cnt, &show_ctrl);
	if (retval == 3)
	{
		tfw_node_show_start_off = (unsigned int)show_start_off;
		tfw_node_show_cnt = (unsigned int)show_cnt;
		tfw_node_show_ctrl = (unsigned int)show_ctrl;
		ret = size;
	}
	else
	{
		pr_info("Usage: setup TFW Node show:" PMI_CRLF
			" echo <start_off> <cnt> <cntrl_mask> > sys-fs entry" PMI_CRLF
			"  <start_off>:  start offset within the node table" PMI_CRLF
			"  <cnt>:        number of nodes to show" PMI_CRLF
			"  <cntrl_mask>: controls the start and printout" PMI_CRLF
			"   0x00: start with the given offset" PMI_CRLF
			"   0x01: start with wr node" PMI_CRLF
			"   0x02: start with rd node" PMI_CRLF
			"   -----" PMI_CRLF
			"   0x10: show in use nodes only" PMI_CRLF
			"   0x20: show buffer (FW EOC Msg Header)" PMI_CRLF);
	}

	return ret;
}
static DEVICE_ATTR(tfw_node, S_IRUGO | S_IWUSR, pmi_tfw_node_show, pmi_tfw_node_store);

#endif /* #if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)  */


static struct device_attribute *pmi_device_attrs_tfw[] = {
	&dev_attr_tfw_cfg,
	&dev_attr_tfw_status,
	&dev_attr_tfw_statistic,
	&dev_attr_tfw_buffer,
#	if (PMI_TFW_EOC_DGR_NODE_SUPPORT == 1)
 	&dev_attr_tfw_node,
#	endif
	NULL
};

static int pmi_sysfs_tfw_reg(struct device *dev)
{
	int i;

	for (i = 0; pmi_device_attrs_tfw[i]; i++)
		{device_create_file(dev, pmi_device_attrs_tfw[i]);}

	return IFX_SUCCESS;
}

static int pmi_sysfs_tfw_unreg(struct device *dev)
{
	int i;

	for (i = 0; pmi_device_attrs_tfw[i]; i++)
		{device_remove_file(dev, pmi_device_attrs_tfw[i]);}

	return IFX_SUCCESS;
}
#endif /* #if (DSL_PMI_SUPPORT_TFW == 1) */


#if (DSL_PMI_HAVE_SPI_MODE == 1)

static ssize_t spi_pmi_ctrl_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int spi_ctrl = 0;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	spi_ctrl = pmi_drv_spi_ctrl_get();
	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"0x%08X" PMI_CRLF PMI_CRLF, spi_ctrl);
	snprintf(CURR_POS(buf), REMAIN_PSZ(buf), "Usage" PMI_CRLF);
	snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"\t0x0001: Show WR SPI buffer" PMI_CRLF
		"\t0x0002: Show RD SPI buffer" PMI_CRLF);

	return strlen(buf) + 1;
}

static ssize_t spi_pmi_ctrl_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int spi_ctrl = 0;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (sscanf(buf, "%x", &spi_ctrl) == 1)
	{
		(void)pmi_drv_spi_ctrl_set(spi_ctrl);
		ret = size;
	}

	return ret;
}
static DEVICE_ATTR(spi_pmi_ctrl, S_IRUGO | S_IWUSR, spi_pmi_ctrl_show, spi_pmi_ctrl_store);


/* keep the interface and address for the next spi read access
   0x1 is an invalid rd32 address, must be set before for read32
   - therefore use the spi raw write without a wr-value */
static unsigned int curr_spi_if_num = 0x0;
static unsigned int curr_spi_dest_addr32 = 0x1;

static ssize_t spi_raw_acc_read32_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int val32 = 0;
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if ((curr_spi_dest_addr32 & 0x3) || (curr_spi_if_num >= PMI_SPI_MAX_NUM_OF_SPI_IF))
	{
		snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"Invalid address setup (if=0x%X, dest_addr32=0x%08X)" PMI_CRLF PMI_CRLF,
			curr_spi_if_num, curr_spi_dest_addr32);
		return strlen(buf) + 1;
	}

	if (pmi_drv_spi_raw_read32(curr_spi_if_num, curr_spi_dest_addr32, 1, &val32) == 0)
	{
		snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"SPI RD[%02d]: 0x%08X = 0x%08X" PMI_CRLF PMI_CRLF,
			curr_spi_if_num, curr_spi_dest_addr32, val32);
	}
	else
	{
		snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"SPI RD[%02d]: 0x%08X = failed" PMI_CRLF PMI_CRLF,
			curr_spi_if_num, curr_spi_dest_addr32);
	}

	return strlen(buf) + 1;
}

static ssize_t spi_raw_acc_write32_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	int retval = -1;
	unsigned int spi_if_num = 0, spi_dest_addr32 = 0x1, val32 = 0;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	retval = sscanf(buf, "%x %x %x", &spi_if_num, &spi_dest_addr32, &val32);
	if ((retval == 2) || (retval == 3))
	{
		if ((spi_dest_addr32 & 0x3) || (spi_if_num >= PMI_SPI_MAX_NUM_OF_SPI_IF))
			{return ret;}

		curr_spi_if_num = spi_if_num;
		curr_spi_dest_addr32 = spi_dest_addr32;
		if (retval == 2)
		{
			ret = size;
			return ret;
		}
		if (pmi_drv_spi_raw_write32(spi_if_num, spi_dest_addr32, 1, &val32) == 0)
		{
			ret = size;
		}
	}

	return ret;
}

static DEVICE_ATTR(spi_raw_acc, S_IRUGO | S_IWUSR, spi_raw_acc_read32_show, spi_raw_acc_write32_store);

static struct device_attribute *pmi_device_attrs_spi[] = {
	&dev_attr_spi_pmi_ctrl,
	&dev_attr_spi_raw_acc,
	NULL
};

static int pmi_sysfs_spi_reg(struct device *dev)
{
	int i;

	for (i = 0; pmi_device_attrs_spi[i]; i++)
		{device_create_file(dev, pmi_device_attrs_spi[i]);}

	return IFX_SUCCESS;
}

static int pmi_sysfs_spi_unreg(struct device *dev)
{
	int i;

	for (i = 0; pmi_device_attrs_spi[i]; i++)
		{device_remove_file(dev, pmi_device_attrs_spi[i]);}

	return IFX_SUCCESS;
}
#endif /* #if (DSL_PMI_HAVE_SPI_MODE == 1) */


#endif	/* #if (DSL_PMI_SUPPORT_LINUX_SYS_FS == 1) */


/* ==================================================================
   Global Functions
*/



int drv_dsl_gfast_pmi_sysfs_register(struct device *dev)
{
#if (DSL_PMI_SUPPORT_LINUX_SYS_FS == 1)
	int retval = IFX_SUCCESS;

	if ((retval = pmi_sysfs_reg(dev)) != IFX_SUCCESS)
		{return retval;}
	if ((retval = pmi_sysfs_debug_reg(dev)) != IFX_SUCCESS)
		{return retval;}
	if ((retval = pmi_sysfs_icb_reg(dev)) != IFX_SUCCESS)
		{return retval;}
#	if (DSL_PMI_SUPPORT_TFW == 1)
	if ((retval = pmi_sysfs_tfw_reg(dev)) != IFX_SUCCESS)
		{return retval;}
#	endif
#	if (DSL_PMI_HAVE_SPI_MODE == 1)
	if ((retval = pmi_sysfs_spi_reg(dev)) != IFX_SUCCESS)
		{return retval;}
#	endif

	return retval;
#else
	return 0;
#endif
}

int drv_dsl_gfast_pmi_sysfs_unregister(struct device *dev)
{
#if (DSL_PMI_SUPPORT_LINUX_SYS_FS == 1)
	int retval = IFX_SUCCESS;

	if ((retval = pmi_sysfs_unreg(dev)) != IFX_SUCCESS)
		{return retval;}
	if ((retval = pmi_sysfs_debug_unreg(dev)) != IFX_SUCCESS)
		{return retval;}
	if ((retval = pmi_sysfs_icb_unreg(dev)) != IFX_SUCCESS)
		{return retval;}
#	if (DSL_PMI_SUPPORT_TFW == 1)
	if ((retval = pmi_sysfs_tfw_unreg(dev)) != IFX_SUCCESS)
		{return retval;}
#	endif
#	if (DSL_PMI_HAVE_SPI_MODE == 1)
	if ((retval = pmi_sysfs_spi_unreg(dev)) != IFX_SUCCESS)
		{return retval;}
#	endif

	return retval;
#else
	return 0;
#endif
}


#endif	/* #if defined(LINUX) && defined(__KERNEL__) */

