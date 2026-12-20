/****************************************************************************

         Copyright 2020, MaxLinear, Inc.
         Copyright 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   DSL G.Fast VRX618 Datapath Driver - Linux sysfs
*/

/** \defgroup DRV_DP_SYSFS VRX618 DP SysFs
    For startup and debbuging the VRX618 Datapath driver provides a Linux sysfs.
    Therefore some entries within the sysfs are read and writeable, some are read only.
    To read/write an entry the Linux tool cat and echo can be used

   The functions are split into groups:
   - Global - common settings and information
   - Device ACA - ACA setup and ACA FW related information
   - Device Operation - startup and control releated information
   - Device Operation PMAC config - PMAC related information

  @{  */

/** \defgroup DRV_DP_SYSFS_GLB VRX618 DP SysFs - Global
   This chapter describes the common settings and information of the sysfs
   - glb_setup_ctrl
   - glb_umt_period
   - glb_start_mask
   - glb_fw_if_addr
   - glb_osccfg_op
   - glb_fw_file_name
   - glb_fw_dir_name
*/

/** \defgroup DRV_DP_SYSFS_DEV_ACA VRX618 DP SysFs - Device ACA

*/

/** \defgroup DRV_DP_SYSFS_DEV_OP VRX618 DP SysFs - Device Operation

*/

/** \defgroup DRV_DP_SYSFS_DEV_OP_PMAC VRX618 DP SysFs - Device Operation PMAC Config

*/

/**@}*/

#if defined(LINUX) && defined(__KERNEL__)

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/types.h>
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2,6,33))
#	include <linux/utsrelease.h>
#else
#	include <generated/utsrelease.h>
#endif
#include <linux/init.h>
#include <asm/uaccess.h>
#include <linux/device.h>
#include <linux/capability.h>

#include "vrx618_aca_dc_platform_data.h"
#include "drv_dsl_vrx618_dp_config.h"
#include "drv_dsl_vrx618_dp_osmap.h"
#include "drv_dsl_vrx618_dp_linux_sysfs.h"
#include "drv_dsl_vrx618_dp.h"
#include "drv_dsl_vrx618_dp_fw_cfg.h"


#if (DRV_DSL_DP_SUPPORT_LINUX_SYS_FS == 1)

/** @cond */

/* ==================================================================
   Local Macro Definitions
*/
#define DPOS_PSZ	PAGE_SIZE
#define REMAIN_PSZ(BUF)	(DPOS_PSZ - dpos_strlen(BUF))
#define CURR_POS(BUF)	&((BUF)[dpos_strlen(BUF)])

#if 1
#define DSL_DP_SYSFS_BUF_OVF_CHECK(BUF) \
	/*lint -e{717}*/ \
	do {if (REMAIN_PSZ((BUF)) < 0) \
		{pr_err("DSL_DP(%s) - buffer overflow\n", __func__);} \
	} while (0)
#else
#define DSL_DP_SYSFS_BUF_OVF_CHECK(BUF) do {} while(0)
#endif



#if (DRV_DSL_DP_SUPPORT_LINUX_PLATFORM_DRV == 1)
#	define DRV_DSL_DP_SUPPORT_LINUX_PLATFORM_DRV_INFO_STR	"PltDev  <Y>"
#else
#	define DRV_DSL_DP_SUPPORT_LINUX_PLATFORM_DRV_INFO_STR	"PltDev  <N>"
#endif
#if (DRV_DSL_DP_SUPPORT_SIM_ACC == 1)
#	define DRV_DSL_DP_SUPPORT_SIM_ACC_INFO_STR		"SimAcc  <Y>"
#else
#	define DRV_DSL_DP_SUPPORT_SIM_ACC_INFO_STR		"SimAcc  <N>"
#endif
#if (DRV_DSL_DP_EMULATION == 1)
#	define DRV_DSL_DP_EMULATION_INFO_STR			"Emul    <Y>"
#else
#	define DRV_DSL_DP_EMULATION_INFO_STR			"Emul    <N>"
#endif
#if (DRV_DSL_DP_SUPPORT_STATISTICS == 1)
#	define DRV_DSL_DP_SUPPORT_STATISTICS_INFO_STR		"Stat    <Y>"
#else
#	define DRV_DSL_DP_SUPPORT_STATISTICS_INFO_STR		"Stat    <N>"
#endif
#if (DRV_DSL_DP_SUPPORT_BUILTIN_TESTS == 1)
#	define DRV_DSL_DP_SUPPORT_BUILTIN_TESTS_INFO_STR	"BiTest  <Y>"
#else
#	define DRV_DSL_DP_SUPPORT_BUILTIN_TESTS_INFO_STR	"BiTest  <N>"
#endif
#if (DSL_DP_SUPPORT_FCT_TRACE == 1)
#	define DSL_DP_SUPPORT_FCT_TRACE_INFO_STR		"FctTrc  <Y>"
#else
#	define DSL_DP_SUPPORT_FCT_TRACE_INFO_STR		"FctTrc  <N>"
#endif
#if (DSL_DP_SUPPORT_FW_DL_VERIFY == 1)
#	define DSL_DP_SUPPORT_FW_DL_VERIFY_INFO_STR		"DlCheck <Y>"
#else
#	define DSL_DP_SUPPORT_FW_DL_VERIFY_INFO_STR		"DlCheck <N>"
#endif

#if (DRV_DSL_DP_SUPPORT_ATM == 1)
#	define DSL_DP_SUPPORT_TC_LAYER_ATM_INFO_STR		"TC_ATM  <Y>"
#else
#	define DSL_DP_SUPPORT_TC_LAYER_ATM_INFO_STR		"TC_ATM  <N>"
#endif

#if (DRV_DSL_DP_SUPPORT_LINUX_PLATFORM_DRV == 1)

#if (DRV_DSL_DP_PLATFORM_DATA_HAVE_V0)
#	define DRV_DSL_DP_PLATFORM_DATA_V0_INFO_STR	"V0 <Y>"
#else
#	define DRV_DSL_DP_PLATFORM_DATA_V0_INFO_STR	"V0 <N>"
#endif
#if (DRV_DSL_DP_PLATFORM_DATA_HAVE_V1)
#	define DRV_DSL_DP_PLATFORM_DATA_V1_INFO_STR	"V1 <Y>"
#else
#	define DRV_DSL_DP_PLATFORM_DATA_V1_INFO_STR	"V1 <N>"
#endif
#if (DRV_DSL_DP_PLATFORM_DATA_HAVE_V2)
#	define DRV_DSL_DP_PLATFORM_DATA_V2_INFO_STR	"V2 <Y>"
#else
#	define DRV_DSL_DP_PLATFORM_DATA_V2_INFO_STR	"V3 <N>"
#endif
#if (DRV_DSL_DP_PLATFORM_DATA_HAVE_V3)
#	define DRV_DSL_DP_PLATFORM_DATA_V3_INFO_STR	"V3 <Y>"
#else
#	define DRV_DSL_DP_PLATFORM_DATA_V3_INFO_STR	"V3 <N>"
#endif

#if defined(ACA_DATAPATH_PLATFORM_DRV_NAME)
#	define DRV_DSL_PCIE_PLATFORM_DATA_NAME_INFO_STR	ACA_DATAPATH_PLATFORM_DRV_NAME
#else
#	define DRV_DSL_PCIE_PLATFORM_DATA_NAME_INFO_STR	"unknown"
#endif

#if defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V0) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V0 == 1)
#	define DRV_DSL_PCIE_PLATFORM_DATA_V0_INFO_STR	"V0 <Y>"
#else
#	define DRV_DSL_PCIE_PLATFORM_DATA_V0_INFO_STR	"V0 <N>"
#endif
#if defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V1) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V1 == 1)
#	define DRV_DSL_PCIE_PLATFORM_DATA_V1_INFO_STR	"V1 <Y>"
#else
#	define DRV_DSL_PCIE_PLATFORM_DATA_V1_INFO_STR	"V1 <N>"
#endif
#if defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V2) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V2 == 1)
#	define DRV_DSL_PCIE_PLATFORM_DATA_V2_INFO_STR	"V2 <Y>"
#else
#	define DRV_DSL_PCIE_PLATFORM_DATA_V2_INFO_STR	"V2 <N>"
#endif
#if defined(ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V3) && (ACA_DATAPATH_PLATFORM_SUPPORT_VERS_V3 == 1)
#	define DRV_DSL_PCIE_PLATFORM_DATA_V3_INFO_STR	"V3 <Y>"
#else
#	define DRV_DSL_PCIE_PLATFORM_DATA_V3_INFO_STR	"V3 <N>"
#endif

#else
#	define DRV_DSL_DP_PLATFORM_DATA_V0_INFO_STR	"V0 <->"
#	define DRV_DSL_DP_PLATFORM_DATA_V1_INFO_STR	"V1 <->"
#	define DRV_DSL_DP_PLATFORM_DATA_V2_INFO_STR	"V2 <->"
#	define DRV_DSL_DP_PLATFORM_DATA_V3_INFO_STR	"V3 <->"

#	define DRV_DSL_PCIE_PLATFORM_DATA_NAME_INFO_STR	"not built-in"
#	define DRV_DSL_PCIE_PLATFORM_DATA_V0_INFO_STR	"V0 <->"
#	define DRV_DSL_PCIE_PLATFORM_DATA_V1_INFO_STR	"V1 <->"
#	define DRV_DSL_PCIE_PLATFORM_DATA_V2_INFO_STR	"V2 <->"
#	define DRV_DSL_PCIE_PLATFORM_DATA_V3_INFO_STR	"V3 <->"

#endif /* #if (DRV_DSL_DP_SUPPORT_LINUX_PLATFORM_DRV == 1) */


/* config state names */
static const char *p_cfg_state_names[DSL_DP_CFG_STATE_LAST + 1] = DSL_DP_CFG_STATE_STR;
/* TC mode names */
static const char *p_tc_mode_names[DSL_DP_TC_MODE_LAST + 1] = DSL_DP_TC_MODE_STR;
/* TC mode ATM - MPOA type names */
static const char *p_mpoa_type_names[DSL_DP_MPOA_TYPE_LAST + 1] = DSL_DP_MPOA_TYPE_STR;

/** @endcond */

static struct dsl_dp_plat_ctx_s *dev_ctx_check_show(
	char *buf,
	unsigned int dev_num,
	const char *p_desc)
{
	struct dsl_dp_plat_ctx_s *p_tmp = NULL;

	if (!(p_tmp = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		dpos_snprintf(buf, DPOS_PSZ, "%s - missing plat_ctx[%d]\n", p_desc, dev_num);
		return NULL;
	}

	return p_tmp;
}

static struct dsl_dp_plat_ctx_s *dev_ctx_check_store(
	unsigned int dev_num,
	const char *p_desc)
{
	struct dsl_dp_plat_ctx_s *p_tmp = NULL;

	if (!(p_tmp = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("%s - missing plat_ctx[%u]\n", p_desc, dev_num);
		return NULL;
	}

	return p_tmp;
}

/* ==================================================================
   sysfs attributes
*/
/** @cond */
static ssize_t glb_info_version_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

#if (defined(VRX618_DP_EMULATION) && (VRX618_DP_EMULATION == 1))
	dpos_snprintf(buf, DPOS_PSZ, "!!! COMPILED FOR EMULATION !!!\n");
#endif
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), "%s\n", &g_drv_dsl_dp_whatversion[4]);
#if (LINUX_VERSION_CODE < KERNEL_VERSION(4,0,0))
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), "Compiled on %s, %s for Linux kernel %s\n",
		__DATE__, __TIME__, UTS_RELEASE);
#endif

	return dpos_strlen(buf) + 1;
}

static ssize_t glb_info_built_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"DSL DataPath Driver Build Info\n");
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"   Max Devs  = %d  Max PCIe IF = %d  Max EP = %d  Max FW Img = %d\n",
		DRV_DSL_DP_MAX_DEVS, DRV_DSL_DP_MAX_PCI_IF, DSL_DP_MAX_EP, DRV_DSL_DP_MAX_FW_IMAGES);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"Feature:\n");
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"   " DRV_DSL_DP_SUPPORT_LINUX_PLATFORM_DRV_INFO_STR
		" | " DRV_DSL_DP_SUPPORT_SIM_ACC_INFO_STR
		" | " DRV_DSL_DP_EMULATION_INFO_STR
		"\n");
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"   " DRV_DSL_DP_SUPPORT_STATISTICS_INFO_STR
		" | " DRV_DSL_DP_SUPPORT_BUILTIN_TESTS_INFO_STR
		" | " DSL_DP_SUPPORT_FCT_TRACE_INFO_STR
		"\n");
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"   " DSL_DP_SUPPORT_FW_DL_VERIFY_INFO_STR
		" | " DSL_DP_SUPPORT_TC_LAYER_ATM_INFO_STR
		"\n");

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"Platform device Support: Name = " DRV_DSL_PCIE_PLATFORM_DATA_NAME_INFO_STR "\n");
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"   DP Built-In Versions:   "
		"   " DRV_DSL_DP_PLATFORM_DATA_V0_INFO_STR
		" | " DRV_DSL_DP_PLATFORM_DATA_V1_INFO_STR
		" | " DRV_DSL_DP_PLATFORM_DATA_V2_INFO_STR
		" | " DRV_DSL_DP_PLATFORM_DATA_V3_INFO_STR "\n");
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"   PCIe Supported Versions:"
		"   " DRV_DSL_PCIE_PLATFORM_DATA_V0_INFO_STR
		" | " DRV_DSL_PCIE_PLATFORM_DATA_V1_INFO_STR
		" | " DRV_DSL_PCIE_PLATFORM_DATA_V2_INFO_STR
		" | " DRV_DSL_PCIE_PLATFORM_DATA_V3_INFO_STR "\n");

	return dpos_strlen(buf) + 1;
}

/** @endcond */


/** \ingroup DRV_DP_SYSFS_GLB @{ */
/** sysfs:glb_info_version - shows the version info */
/** sysfs:glb_info_built - Shows the built info, like compile options */
/**@}*/
static DEVICE_ATTR(glb_info_version, S_IRUGO, glb_info_version_show, NULL);
static DEVICE_ATTR(glb_info_built, S_IRUGO, glb_info_built_show, NULL);

static struct device_attribute *device_attrs_glb_info[] = {
	&dev_attr_glb_info_version,
	&dev_attr_glb_info_built,
	NULL
};

/* ==================================================================
   Control/Startup FS attributes
*/
/** @cond */
static ssize_t glb_setup_ctrl_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), "0x%08X\n\n",
		(unsigned int)DSL_DP_GLOBAL_CFG_SETUP_CNTRL);


	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), "Usage\n");

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"\t0x00000001: skip HW write (for testing)\n"
		"\t0x00000002: log HW write\n"
		"\t0x00000010: log HW read\n"
		"\t0x00000100: verify FW download\n"
		"\t0x00001000: net dev transmit\n"
		"\t0x00002000: net dev receive\n"
		"\t0x00004000: log net dev buffer\n"
		"\t0x00008000: log net dev buffer data\n"
		"\t0x00010000: log net dev buffer (raw)\n"
		"\t0x00020000: log net dev corrupted buffer\n"
		"\t0x10000000: trace misc\n"
		"\t0x20000000: trace net dev function calls\n"
		"\t0x40000000: trace function calls\n"
		"\t0x80000000: use simulation memory (no HW access)\n");

	return dpos_strlen(buf) + 1;
}

static ssize_t glb_setup_ctrl_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned long setup_ctrl = DSL_DP_GLOBAL_CFG_SETUP_CNTRL;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "0x%lx", &setup_ctrl) == 1)
	{
		DSL_DP_GLOBAL_CFG_SETUP_CNTRL = setup_ctrl;
		ret = size;
	}

	return ret;
}

static ssize_t glb_umt_period_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	dpos_snprintf(buf, DPOS_PSZ, "%d\n",
		(unsigned int)DSL_DP_GLOBAL_CFG_UMT_PERIOD);

	return dpos_strlen(buf) + 1;
}

static ssize_t glb_umt_period_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned long umt_period = DSL_DP_GLOBAL_CFG_UMT_PERIOD;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "%li", (long *)&umt_period) == 1)
	{
		DSL_DP_GLOBAL_CFG_UMT_PERIOD = umt_period;
		ret = size;
	}

	return ret;
}

static ssize_t glb_start_mask_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	dpos_snprintf(buf, DPOS_PSZ, "0x%08X \n",
		(unsigned int)DSL_DP_GLOBAL_CFG_ACA_START_SEL);

	return dpos_strlen(buf) + 1;
}

static ssize_t glb_start_mask_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned long start_mask = DSL_DP_GLOBAL_CFG_ACA_START_SEL;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "0x%lx", &start_mask) == 1)
	{
		DSL_DP_GLOBAL_CFG_ACA_START_SEL = start_mask;
		ret = size;
	}

	return ret;
}

static ssize_t glb_fw_if_addr_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	dpos_snprintf(buf, DPOS_PSZ, "0x%08X \n", DSL_DP_GLOBAL_CFG_ACA_FW_IF_LOC);
	return dpos_strlen(buf) + 1;
}

static ssize_t glb_fw_if_addr_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int fw_if_addr = DSL_DP_GLOBAL_CFG_ACA_FW_IF_LOC;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "0x%x", &fw_if_addr) == 1)
	{
		DSL_DP_GLOBAL_CFG_ACA_FW_IF_LOC = fw_if_addr;
		ret = size;
	}

	return ret;
}

static ssize_t glb_osccfg_op_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	dpos_snprintf(buf, DPOS_PSZ, "0x%08X \n",
		(unsigned int)DSL_DP_GLOBAL_CFG_OSCCFG_OP);

	return dpos_strlen(buf) + 1;
}

static ssize_t glb_osccfg_op_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int osccfg_op = DSL_DP_GLOBAL_CFG_OSCCFG_OP;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "0x%x", &osccfg_op) == 1)
	{
		DSL_DP_GLOBAL_CFG_OSCCFG_OP = osccfg_op;
		ret = size;
	}

	return ret;
}

static ssize_t glb_fw_file_name_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	dpos_snprintf(buf, DPOS_PSZ, "%s\n", DSL_DP_GLOBAL_CFG_ACA_FW_FILE_NAME);

	return dpos_strlen(buf) + 1;
}

static ssize_t glb_fw_file_name_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "%64s", DSL_DP_GLOBAL_CFG_ACA_FW_FILE_NAME) != 1)
	{
		DSL_DP_GLOBAL_CFG_ACA_FW_FILE_NAME[0] = '\0';
		return ret;
	}
	DSL_DP_GLOBAL_CFG_ACA_FW_FILE_NAME[ACA_FW_FILE_NAME_LEN - 1] = '\0';
	ret = size;

	return ret;

}


static ssize_t glb_fw_dir_name_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	dpos_snprintf(buf, DPOS_PSZ, "%s\n", DSL_DP_GLOBAL_CFG_ACA_FW_DIR_NAME);

	return dpos_strlen(buf) + 1;
}

static ssize_t glb_fw_dir_name_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "%64s", DSL_DP_GLOBAL_CFG_ACA_FW_DIR_NAME) != 1)
	{
		DSL_DP_GLOBAL_CFG_ACA_FW_DIR_NAME[0] = '\0';
		return ret;
	}
	DSL_DP_GLOBAL_CFG_ACA_FW_DIR_NAME[ACA_FW_FILE_NAME_LEN - 1] = '\0';
	ret = size;

	return ret;
}


static ssize_t glb_def_tc_mode_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	dpos_snprintf(buf, DPOS_PSZ, "%d\n",
		DSL_DP_GLOBAL_CFG_DEF_TC_MODE);

	return dpos_strlen(buf) + 1;
}

static ssize_t glb_def_tc_mode_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	int tc_mode = DSL_DP_GLOBAL_CFG_DEF_TC_MODE;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "%d", &tc_mode) == 1)
	{
		if (DSL_DP_TC_MODE_ISVALID(tc_mode))
		{
			DSL_DP_GLOBAL_CFG_DEF_TC_MODE = tc_mode;
			ret = size;
		}
	}

	return ret;
}

static ssize_t glb_tc_mode_names_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	enum dsl_dp_tc_mode_e e_idx;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	for (e_idx = DSL_DP_TC_MODE_FIRST; e_idx < DSL_DP_TC_MODE_LAST; e_idx++)
	{
		dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"%s (%d) - ", p_tc_mode_names[e_idx], e_idx);
	}
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"%s (%d)\n", p_tc_mode_names[DSL_DP_TC_MODE_LAST], DSL_DP_TC_MODE_LAST);

	return dpos_strlen(buf) + 1;
}


static ssize_t glb_atm_mpoa_type_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	dpos_snprintf(buf, DPOS_PSZ, "%d \n",
		(unsigned int)DSL_DP_GLOBAL_CFG_ATM_MPOA_TYPE);

	return dpos_strlen(buf) + 1;
}

static ssize_t glb_atm_mpoa_type_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	int mpoa_type = DSL_DP_GLOBAL_CFG_ATM_MPOA_TYPE;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "%d", &mpoa_type) == 1)
	{
		DSL_DP_GLOBAL_CFG_ATM_MPOA_TYPE = mpoa_type;
		ret = size;
	}

	return ret;
}

static ssize_t glb_atm_mpoa_type_names_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	enum dsl_dp_mpoa_type_e e_idx;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	for (e_idx = DSL_DP_MPOA_TYPE_FIRST; e_idx < DSL_DP_MPOA_TYPE_LAST; e_idx++)
	{
		dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"%s (%d) - ", p_mpoa_type_names[e_idx], e_idx);
	}
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"%s (%d)\n", p_mpoa_type_names[DSL_DP_MPOA_TYPE_LAST], DSL_DP_MPOA_TYPE_LAST);

	return dpos_strlen(buf) + 1;
}


static ssize_t glb_atm_mpoa_pt_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	dpos_snprintf(buf, DPOS_PSZ, "%d \n",
		(unsigned int)DSL_DP_GLOBAL_CFG_ATM_MPOA_PT);

	return dpos_strlen(buf) + 1;
}

static ssize_t glb_atm_mpoa_pt_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	int mpoa_pt = DSL_DP_GLOBAL_CFG_ATM_MPOA_PT;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "%d", &mpoa_pt) == 1)
	{
		DSL_DP_GLOBAL_CFG_ATM_MPOA_PT = mpoa_pt;
		ret = size;
	}

	return ret;
}

static ssize_t glb_atm_vcc_action_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	dpos_snprintf(buf, DPOS_PSZ, "EOALLC=0x%X, EOAVCMUX=0x%X \n",
		(unsigned int)DSL_DP_GLOBAL_CFG_ATM_VCC_ACTION_EOA_LLC,
		(unsigned int)DSL_DP_GLOBAL_CFG_ATM_VCC_ACTION_EOA_VCMUX);

	return dpos_strlen(buf) + 1;
}

static ssize_t glb_atm_vcc_action_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int vcc_action_eoallc = DSL_DP_GLOBAL_CFG_ATM_VCC_ACTION_EOA_LLC;
	unsigned int vcc_action_eoavcmux = DSL_DP_GLOBAL_CFG_ATM_VCC_ACTION_EOA_VCMUX;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "EOALLC=0x%x, EOAVCMUX=0x%x", &vcc_action_eoallc, &vcc_action_eoavcmux) == 2)
	{
		DSL_DP_GLOBAL_CFG_ATM_VCC_ACTION_EOA_LLC = vcc_action_eoallc;
		DSL_DP_GLOBAL_CFG_ATM_VCC_ACTION_EOA_VCMUX = vcc_action_eoavcmux;
		ret = size;
	}
	else
	{
		pr_err("Usage: EOALLC=0x..., EOAVCMUX=0x...\n");
		ret = -EINVAL;
	}


	return ret;
}

/** \ingroup DRV_DP_SYSFS_GLB @{ */

/** sysfs:glb_setup_ctrl - controls the startup of the datapath driver
   Via the setup_ctrl mask you can change the trace and printout behavior while
   startup and runtime.
   (see insmod arg: setup_ctrl)
   - 0x00000002: log HW write
   - 0x00000010: log HW read
   - 0x00000100: verify FW download
   - 0x00001000: net dev transmit
   - 0x00002000: net dev receive
   - 0x00004000: log net dev buffer
   - 0x00008000: log net dev buffer data
   - 0x10000000: trace misc
   - 0x20000000: trace net dev function calls
   - 0x40000000: trace function calls

   The following flags are for testing and should not used while normal opertation:
   - 0x00000001: skip HW write (for testing)
   - 0x80000000: use simulation memory (no HW access)

\remarks
   - rd/wr */
static DEVICE_ATTR(glb_setup_ctrl,  S_IRUGO | S_IWUSR, glb_setup_ctrl_show, glb_setup_ctrl_store);

/** sysfs:glb_umt_period - Set the used UMT period
   (see insmod arg: umt_period)
\remarks
   - rd/wr
   - default value is 200
   - for emulation setup use 200 * 1000 */
static DEVICE_ATTR(glb_umt_period,  S_IRUGO | S_IWUSR, glb_umt_period_show, glb_umt_period_store);

/** sysfs:glb_start_mask -  */
static DEVICE_ATTR(glb_start_mask,  S_IRUGO | S_IWUSR, glb_start_mask_show, glb_start_mask_store);


/** sysfs:glb_fw_if_addr - set the Host Interface (HIF) address (for testing only)
   With the new ACA FW version the HIF address would be parsed out from the
   ACA FW file - For testing only !

\remarks
   - rd/wr */
static DEVICE_ATTR(glb_fw_if_addr,  S_IRUGO | S_IWUSR, glb_fw_if_addr_show, glb_fw_if_addr_store);

/** sysfs:glb_osccfg_op - set the OSCCFG check mask for the startup
   The OSCCFG register configures the internal clocks. For startup and ACA FW download
   dedicated clocks must be enabled. If not this might lead to a system crash.
   To avoid this the datapath driver checks while startup the OSCCFg register
   against a dedicated default value (see DSL_DP_CLK_PER_REG_OSCCFG_USE).
   If other clocks are necessary or not necessary the check mask can be changed
   before startup.
\remarks
   - It is in the responsibility of the DSL FW to enable the corresponing clocks.
   - rd/wr */
static DEVICE_ATTR(glb_osccfg_op,  S_IRUGO | S_IWUSR, glb_osccfg_op_show, glb_osccfg_op_store);

/** sysfs:glb_fw_file_name - Set the file name of the ACA FW
\remarks
   - rd/wr
   - default file name is aca_fw.bin */
static DEVICE_ATTR(glb_fw_file_name,  S_IRUGO | S_IWUSR, glb_fw_file_name_show, glb_fw_file_name_store);

/** sysfs:glb_fw_dir_name - Set directory name of the ACA FW.
\remarks
   - rd/wr
   - default directory is /lib/firmware/09AA/ */
static DEVICE_ATTR(glb_fw_dir_name,  S_IRUGO | S_IWUSR, glb_fw_dir_name_show, glb_fw_dir_name_store);

/** sysfs:glb_def_tc_mode - Set the used default TC mode
   (see insmod arg: tc_mode)
*/
static DEVICE_ATTR(glb_def_tc_mode,  S_IRUGO | S_IWUSR, glb_def_tc_mode_show, glb_def_tc_mode_store);

/** sysfs: glb_tc_mode_names - Shows the datapath TC mode names.
\remarks
   - rd only */
static DEVICE_ATTR(glb_tc_mode_names,  S_IRUGO, glb_tc_mode_names_show, NULL);

/** sysfs:glb_atm_mpoa_pt - Set the used ATM VCC action field
*/
static DEVICE_ATTR(glb_atm_vcc_action,  S_IRUGO | S_IWUSR, glb_atm_vcc_action_show, glb_atm_vcc_action_store);

/** sysfs:glb_atm_mpoa_type - Set the used ATM MPOA type
   (set -1 to use the VPC specific mpoa type )
*/
static DEVICE_ATTR(glb_atm_mpoa_type,  S_IRUGO | S_IWUSR, glb_atm_mpoa_type_show, glb_atm_mpoa_type_store);

/** sysfs: glb_atm_mpoa_type_names - Shows the datapath ATM MPOA type names.
\remarks
   - rd only */
static DEVICE_ATTR(glb_atm_mpoa_type_names,  S_IRUGO, glb_atm_mpoa_type_names_show, NULL);
/** @endcond */

/** sysfs:glb_atm_mpoa_pt - Set the used ATM MPOA pass through
*/
static DEVICE_ATTR(glb_atm_mpoa_pt,  S_IRUGO | S_IWUSR, glb_atm_mpoa_pt_show, glb_atm_mpoa_pt_store);

/**@}*/
/** @cond */

static struct device_attribute *device_attrs_glb_cntrl[] = {
	&dev_attr_glb_setup_ctrl,
	&dev_attr_glb_umt_period,
	&dev_attr_glb_start_mask,
	&dev_attr_glb_fw_if_addr,
	&dev_attr_glb_osccfg_op,
	&dev_attr_glb_fw_file_name,
	&dev_attr_glb_fw_dir_name,
	&dev_attr_glb_def_tc_mode,
	&dev_attr_glb_tc_mode_names,
	&dev_attr_glb_atm_mpoa_type,
	&dev_attr_glb_atm_mpoa_type_names,
	&dev_attr_glb_atm_mpoa_pt,
	&dev_attr_glb_atm_vcc_action,
	NULL
};


static ssize_t dev_statistic_info_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (DSL_DP_DEV_NUM_CHECK(dev_num) < 0)
	{
		dpos_snprintf(buf, DPOS_PSZ, "VRX618_DP - statistic_info_show failed\n");
		return dpos_strlen(buf) + 1;
	}

	dpos_snprintf(buf, DPOS_PSZ, "VRX618_DP - statistic_info_show\n");

	return dpos_strlen(buf) + 1;
}


static ssize_t dev_aca_fw_info_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int i, dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dsl_dp_aca_fw_info_s *p_fw_info = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		dpos_snprintf(buf, DPOS_PSZ, "ACA FW info - missing plat_ctx[%d]\n", dev_num);
		return dpos_strlen(buf) + 1;
	}
	p_fw_info = &p_plat_ctx->aca_fw_info[DSL_DP_EP_ID_GET(p_plat_ctx)];

	if (   (p_fw_info->fw_len_byte == 0)
	    || (p_fw_info->p_fw_data == 0)
	    || (dpos_strlen(p_fw_info->fw_full_name) == 0))
	{
		dpos_snprintf(buf, DPOS_PSZ, "ACA FW info - no FW (ep_id=%d)\n",
			DSL_DP_EP_ID_GET(p_plat_ctx));
		return dpos_strlen(buf) + 1;
	}

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"ACA FW - File=%s, len=%d\n",
		p_fw_info->fw_full_name, p_fw_info->fw_len_byte);

	switch (p_fw_info->img_hdr_u.img_hdr_raw.hdr_field[ACA_FW_IMAGE_HDR_V2__MAGIC_POS])
	{
#	if (DRV_DSL_DP_SUPPORT_ACA_FW_VERS_V2 == 1)
	case ACA_FW_IMAGE_HDR_V2__MAGIC_VAL:
	case ACA_FW_IMAGE_HDR_V2__MAGIC_VAL_TMP:
	{
		struct aca_fw_image_hdr_v2_s *p_hdr_v2 = &p_fw_info->img_hdr_u.img_hdr_v2;
		dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"ACA FW Hdr V2: version=0x%04X, SOC=0x%X (%s), Chip=0x%X (%s)\n"
			"               Built=0x%X (%s), FW=0x%X(%s)\n",
			ACA_FW_IM_HDR_V2__VERSION_GET(p_hdr_v2),
			ACA_FW_IM_HDR_V2__SOC_TYPE_GET(p_hdr_v2),
			ACA_FW_IMG_SOC_TYPE_V2_NAME_GET(ACA_FW_IM_HDR_V2__SOC_TYPE_GET(p_hdr_v2)),
			ACA_FW_IM_HDR_V2__CHIP_TYPE_GET(p_hdr_v2),
			ACA_FW_IMG_CHIP_TYPE_V2_NAME_GET(ACA_FW_IM_HDR_V2__CHIP_TYPE_GET(p_hdr_v2)),
			ACA_FW_IM_HDR_V2__BUILT_TYPE_GET(p_hdr_v2),
			ACA_FW_IMG_BUILT_TYPE_V2_NAME_GET(ACA_FW_IM_HDR_V2__BUILT_TYPE_GET(p_hdr_v2)),
			ACA_FW_IM_HDR_V2__FW_TYPE_GET(p_hdr_v2),
			ACA_FW_IMG_FW_TYPE_V2_NAME_GET(ACA_FW_IM_HDR_V2__FW_TYPE_GET(p_hdr_v2)));
		dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"               hdr_size=%d, fw_size=%d, num_section=%d\n",
			p_hdr_v2->hdr_size, p_hdr_v2->fw_size, p_hdr_v2->num_section);
		break;
	}
#	endif
	default:
	{
#	if (DRV_DSL_DP_SUPPORT_ACA_FW_VERS_V1 == 1)
		struct aca_fw_image_hdr_v1_s *p_hdr_v1 = &p_fw_info->img_hdr_u.img_hdr_v1;
		dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"ACA FW Hdr V1: vers=0x%08X, type=0x%08X - IMG=0x%X (%s), SOC=0x%X (%s)\n",
			p_hdr_v1->ver, p_hdr_v1->type,
			ACA_FW_IM_HDR_V1__TYPE_IMG_GET(p_hdr_v1),
			ACA_FW_IMG_TYPE_V1_NAME_GET(ACA_FW_IM_HDR_V1__TYPE_IMG_GET(p_hdr_v1)),
			ACA_FW_IM_HDR_V1__TYPE_SOC_GET(p_hdr_v1),
			ACA_FW_SOC_TYPE_V1_NAME_GET(ACA_FW_IM_HDR_V1__TYPE_SOC_GET(p_hdr_v1)));
		dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"               hdr_size=%d, fw_size=%d, n_section=%d\n",
			p_hdr_v1->hdr_size, p_hdr_v1->fw_size, p_hdr_v1->num_section);
#	else
		struct aca_fw_image_hdr_raw_s *p_hdr_raw = &p_fw_info->img_hdr_u.img_hdr_raw;
		dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"ACA FW Hdr raw: 0x%08X, 0x%08X\n"
			"                0x%08X, 0x%08X, 0x%08X\n",
			p_hdr_raw->hdr_field[0], p_hdr_raw->hdr_field[1], p_hdr_raw->hdr_field[2],
			p_hdr_raw->hdr_field[3], p_hdr_raw->hdr_field[4]);
#	endif
		break;
	}
	}	/* switch (...) */

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"Mem Layout:\n");
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  Sec_ID=0x4 - txin_buf:      addr=0x%08X, size=0x%X\n",
		p_fw_info->mem_layout.fw_sec_txin_buf.buf_ring_addr,
		p_fw_info->mem_layout.fw_sec_txin_buf.buf_ring_size);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  Sec_ID=0x5 - txin_pd_ring:  addr=0x%08X, size=0x%X\n",
		p_fw_info->mem_layout.fw_sec_txin_pd_ring.buf_ring_addr,
		p_fw_info->mem_layout.fw_sec_txin_pd_ring.buf_ring_size);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  Sec_ID=0x6 - txout_buf:     addr=0x%08X, size=0x%X\n",
		p_fw_info->mem_layout.fw_sec_txout_buf.buf_ring_addr,
		p_fw_info->mem_layout.fw_sec_txout_buf.buf_ring_size);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  Sec_ID=0x7 - txout_pd_ring: addr=0x%08X, size=0x%X\n",
		p_fw_info->mem_layout.fw_sec_txout_pd_ring.buf_ring_addr,
		p_fw_info->mem_layout.fw_sec_txout_pd_ring.buf_ring_size);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  Sec_ID=0x8 - rxout_buf:     addr=0x%08X, size=0x%X\n",
		p_fw_info->mem_layout.fw_sec_rxout_buf.buf_ring_addr,
		p_fw_info->mem_layout.fw_sec_rxout_buf.buf_ring_size);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  Sec_ID=0x9 - rxout_pd_ring: addr=0x%08X, size=0x%X\n",
		p_fw_info->mem_layout.fw_sec_rxout_pd_ring.buf_ring_addr,
		p_fw_info->mem_layout.fw_sec_rxout_pd_ring.buf_ring_size);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  Sec_ID=0xA - rxin_buf:      addr=0x%08X, size=0x%X\n",
		p_fw_info->mem_layout.fw_sec_rxin_buf.buf_ring_addr,
		p_fw_info->mem_layout.fw_sec_rxin_buf.buf_ring_size);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  Sec_ID=0xB - rxin_pd_ring:  addr=0x%08X, size=0x%X\n",
		p_fw_info->mem_layout.fw_sec_rxin_pd_ring.buf_ring_addr,
		p_fw_info->mem_layout.fw_sec_rxin_pd_ring.buf_ring_size);

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"FW DL Sections: n_section=%d\n", p_fw_info->fw_dl_sections.fw_num);
	for (i = 0; i < p_fw_info->fw_dl_sections.fw_num; i++)
	{
		dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"  FW Sec[%d]: id=%2d, load_addr=0x%08X, size=0x%08X, base=0x%08X\n",
			i, p_fw_info->fw_dl_sections.fw_addr[i].fw_id,
			p_fw_info->fw_dl_sections.fw_addr[i].fw_load_addr,
			p_fw_info->fw_dl_sections.fw_addr[i].fw_size,
			(unsigned int)p_fw_info->fw_dl_sections.fw_addr[i].fw_base);
	}


	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"ADMA Desc Base: n_channels=%d\n", p_fw_info->chan_num);
	for (i = 0; i < p_fw_info->chan_num; i++)
	{
		dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"  Ch[%d]=0x%08X", i, p_fw_info->adma_desc_base[i]);
	}
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), "\n");

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"VRX618 IPTC SIFS register config: (valid tags = %d)\n",
		p_fw_info->iptc_sifs.num_of_tags);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  TX IN:  sifs_txin_base[0x%X] =0x%08X, sifs_txin_size[0x%X] =0x%X\n",
		p_fw_info->iptc_sifs.fw_sifs_txin.ring_start_reg_off,
		p_fw_info->iptc_sifs.fw_sifs_txin.ring_start_addr,
		p_fw_info->iptc_sifs.fw_sifs_txin.ring_size_reg_off,
		p_fw_info->iptc_sifs.fw_sifs_txin.ring_size);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  TX OUT: sifs_txout_base[0x%X]=0x%08X, sifs_txout_size[0x%X]=0x%X\n",
		p_fw_info->iptc_sifs.fw_sifs_txout.ring_start_reg_off,
		p_fw_info->iptc_sifs.fw_sifs_txout.ring_start_addr,
		p_fw_info->iptc_sifs.fw_sifs_txout.ring_size_reg_off,
		p_fw_info->iptc_sifs.fw_sifs_txout.ring_size);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  TX IN:  sifs_rxin_base[0x%X] =0x%08X, sifs_rxin_size[0x%X] =0x%X\n",
		p_fw_info->iptc_sifs.fw_sifs_rxin.ring_start_reg_off,
		p_fw_info->iptc_sifs.fw_sifs_rxin.ring_start_addr,
		p_fw_info->iptc_sifs.fw_sifs_rxin.ring_size_reg_off,
		p_fw_info->iptc_sifs.fw_sifs_rxin.ring_size);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  TX OUT: sifs_rxout_base[0x%X]=0x%08X, sifs_rxout_size[0x%X]=0x%X\n",
		p_fw_info->iptc_sifs.fw_sifs_rxout.ring_start_reg_off,
		p_fw_info->iptc_sifs.fw_sifs_rxout.ring_start_addr,
		p_fw_info->iptc_sifs.fw_sifs_rxout.ring_size_reg_off,
		p_fw_info->iptc_sifs.fw_sifs_rxout.ring_size);

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"ACA FW host IF: struct_size=%d, aca_init_start_addr=0x%08X\n",
		p_fw_info->host_init.struct_size,
		p_fw_info->host_init.aca_init_start_addr);

	DSL_DP_SYSFS_BUF_OVF_CHECK(buf);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_aca_hif_struct_show(
	struct dsl_dp_aca_hif_s *p_aca_hif,
	char *buf)
{
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"ACA Host Interface: task_mask=0x%X\n", p_aca_hif->task_mask);

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"txin:\n");
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  soc_desc_base=0x%08X, soc_desc_num=0x%X\n",
		p_aca_hif->txin.soc_desc_base, p_aca_hif->txin.soc_desc_num);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  pp_buf_base  =0x%08X, pp_buf_num  =0x%X\n",
		p_aca_hif->txin.pp_buf_base, p_aca_hif->txin.pp_buf_num);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  pd_desc_base =0x%08X, pd_desc_num =0x%X, pd_desc_threshold=0x%X\n",
		p_aca_hif->txin.pd_desc_base, p_aca_hif->txin.pd_desc_num,
		p_aca_hif->txin.pd_desc_threshold);

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"txout:\n");
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  soc_desc_base=0x%08X, soc_desc_num=0x%X\n",
		p_aca_hif->txout.soc_desc_base, p_aca_hif->txout.soc_desc_num);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  pp_buf_base  =0x%08X, pp_buf_num  =0x%X\n",
		p_aca_hif->txout.pp_buf_base, p_aca_hif->txout.pp_buf_num);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  pd_desc_base =0x%08X, pd_desc_num =0x%X, pd_desc_threshold=0x%X\n",
		p_aca_hif->txout.pd_desc_base, p_aca_hif->txout.pd_desc_num,
		p_aca_hif->txout.pd_desc_threshold);

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"rxin:\n");
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  soc_desc_base=0x%08X, soc_desc_num=0x%X\n",
		p_aca_hif->rxin.soc_desc_base, p_aca_hif->rxin.soc_desc_num);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  pp_buf_base  =0x%08X, pp_buf_num  =0x%X\n",
		p_aca_hif->rxin.pp_buf_base, p_aca_hif->rxin.pp_buf_num);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  pd_desc_base =0x%08X, pd_desc_num =0x%X, pd_desc_threshold=0x%X\n",
		p_aca_hif->rxin.pd_desc_base, p_aca_hif->rxin.pd_desc_num,
		p_aca_hif->rxin.pd_desc_threshold);

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"rxout:\n");
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  soc_desc_base=0x%08X, soc_desc_num=0x%X\n",
		p_aca_hif->rxout.soc_desc_base, p_aca_hif->rxout.soc_desc_num);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  pp_buf_base  =0x%08X, pp_buf_num  =0x%X\n",
		p_aca_hif->rxout.pp_buf_base, p_aca_hif->rxout.pp_buf_num);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  pd_desc_base =0x%08X, pd_desc_num =0x%X, pd_desc_threshold=0x%X\n",
		p_aca_hif->rxout.pd_desc_base, p_aca_hif->rxout.pd_desc_num,
		p_aca_hif->rxout.pd_desc_threshold);

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"dbg_base=0x%08X, dbg_size=0x%X,\n"
		"magic=0x%08X\n",
		p_aca_hif->dbg_base, p_aca_hif->dbg_size,
		p_aca_hif->magic);

	DSL_DP_SYSFS_BUF_OVF_CHECK(buf);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_aca_hif_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dsl_dp_aca_hif_s *p_aca_hif = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		dpos_snprintf(buf, DPOS_PSZ, "ACA HIF - missing plat_ctx[%d]\n", dev_num);
		return dpos_strlen(buf) + 1;
	}
	p_aca_hif = &p_plat_ctx->aca_hif;

	return dev_aca_hif_struct_show(p_aca_hif, buf);
}

static ssize_t dev_sys_dyn_cfg_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dsl_dp_subif_s *p_subif = NULL;
	struct dsl_dp_plat_umt_s *p_umt = NULL;
	struct dsl_dp_plat_dma_s *p_dma = NULL;
	struct dsl_dp_hif_soc_setup_dyn_s *p_dyn = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		dpos_snprintf(buf, DPOS_PSZ, "PCIe IF Data - missing plat_ctx[%d]\n", dev_num);
		return dpos_strlen(buf) + 1;
	}
	p_subif = &p_plat_ctx->sub_if;
	p_umt = &p_plat_ctx->umt_ctx[DSL_DP_EP_ID_GET(p_plat_ctx)];
	p_dma = &p_plat_ctx->dma_ctx[DSL_DP_EP_ID_GET(p_plat_ctx)];

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"Dev[%02d] - System Config (ep_id=%d): port_id=%d, owner=%s\n",
		dev_num, DSL_DP_EP_ID_GET(p_plat_ctx), p_plat_ctx->port_id,
		(p_plat_ctx->owner) ? p_plat_ctx->owner->name : "");

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  SubIf: SubIfNum=%d, NetDevName=%s\n",
		p_subif->subif_num,
		(p_subif->p_dp_net_dev) ? p_subif->p_dp_net_dev->p_net_dev->name : "not_set");

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  UMT: cbm_id=%d, period=%d, p_dst_phy=0x%08lX, p_dst_virt=0x%08lX\n",
		p_umt->cbm_id, p_umt->period,
		DSL_DP_ADDR_L_GET(p_umt->u_dst_phy),
		DSL_DP_ADDR_L_GET(p_umt->u_dst_virt));

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  DMA: ds_dnum=%d, dma_chan=0x%08X, dma_cid=%d\n",
		p_dma->ds_dnum, p_dma->dma_chan, p_dma->chan);

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  CBM: soc cfg\n");
	p_dyn = &p_plat_ctx->hif_soc_cfg[DSL_DP_EP_ID_GET(p_plat_ctx)].txin.setup_dyn;
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"    txin:  dbase=0x%08X dnum=%d, hd_size_in_dw=%d\n",
		p_dyn->desc_base, p_dyn->desc_num, p_dyn->hd_size_in_dw);
	p_dyn = &p_plat_ctx->hif_soc_cfg[DSL_DP_EP_ID_GET(p_plat_ctx)].txout.setup_dyn;
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"    txout: dbase=0x%08X dnum=%d, hd_size_in_dw=%d\n",
		p_dyn->desc_base, p_dyn->desc_num, p_dyn->hd_size_in_dw);
	p_dyn = &p_plat_ctx->hif_soc_cfg[DSL_DP_EP_ID_GET(p_plat_ctx)].rxin.setup_dyn;
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"    rxin:  dbase=0x%08X dnum=%d, hd_size_in_dw=%d\n",
		p_dyn->desc_base, p_dyn->desc_num, p_dyn->hd_size_in_dw);
	p_dyn = &p_plat_ctx->hif_soc_cfg[DSL_DP_EP_ID_GET(p_plat_ctx)].rxout.setup_dyn;
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"    rxout: dbase=0x%08X dnum=%d, hd_size_in_dw=%d\n",
		p_dyn->desc_base, p_dyn->desc_num, p_dyn->hd_size_in_dw);

	DSL_DP_SYSFS_BUF_OVF_CHECK(buf);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pcie_if_data_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dsl_dp_pcie_ep_if_data_s *p_if_data = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		dpos_snprintf(buf, DPOS_PSZ, "PCIe IF Data - missing plat_ctx[%d]\n", dev_num);
		return dpos_strlen(buf) + 1;
	}

	if (!(p_if_data = DSL_DP_GLB_PCIE_EP_IF_DATA_GET(DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx))))
	{
		dpos_snprintf(buf, DPOS_PSZ, "PCIe IF Data - plat_ctx[%d], invalid pcie_if_data[%d]\n",
			dev_num, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx));
		return dpos_strlen(buf) + 1;
	}

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"Dev[%02d] - PCIe IF Data[%02d]:\n", dev_num, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx));

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  ctrl_flags=0X%08X, vers_cntrl=0x%08X, use_cnt=%d\n",
		p_if_data->ctrl_flags, p_if_data->vers_cntrl, p_if_data->use_cnt);
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  pci_vendor_id=0X%08X, pci_device_id=0x%08X\n",
		p_if_data->pci_vendor_id, p_if_data->pci_device_id);

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  p_phy_addr=0X%08lX, phy_mem_size__byte=0x%X, virt_addr=0x%08lX\n",
		DSL_DP_PCIE_PHY_ADDR_L_GET(p_if_data), p_if_data->phy_mem_size__byte,
		DSL_DP_PCIE_VIRT_ADDR_L_GET(p_if_data));

#if (DRV_DSL_DP_PLATFORM_DATA_VERSION_SUPPORTED & DRV_DSL_DP_PLATFORM_DATA_HAVE_V0) || \
    (DRV_DSL_DP_PLATFORM_DATA_VERSION_SUPPORTED & DRV_DSL_DP_PLATFORM_DATA_HAVE_V1)
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  pcie_ep_callbacks:\n");
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"    aca_umt_msg_addr_get() \t(%s)\n",
		(p_if_data->pcie_cb_fct_v0.f_aca_umt_msg_addr_get) ? "<set>" : "<not set>");
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"    reg_rd_mod_wr__osccfg() \t(%s)\n",
		(p_if_data->pcie_cb_fct_v0.f_cb_reg_rd_mod_wr__osccfg) ? "<set>" : "<not set>");
#elif (DRV_DSL_DP_PLATFORM_DATA_VERSION_SUPPORTED & DRV_DSL_DP_PLATFORM_DATA_HAVE_V2)
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  pcie_ep_callbacks (V1):\n");
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"    datapath OP \t%s\n"
		"    PMI OP \t %s\n",
		(p_if_data->pcie_cb_fct_v1.f_cb_pcie_dp_operation) ? "+" : "-",
		(p_if_data->pcie_cb_fct_v1.f_cb_pcie_pmi_operation) ? "+" : "-");
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"    aca_umt_msg_addr_get() \t(%s)\n",
		(p_if_data->pcie_cb_fct_v1.f_cb_pcie_aca_umt_msg_addr_get) ? "+" : "-");
#else
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"  pcie_ep_callbacks (unknown data version):\n");
#endif

	return dpos_strlen(buf) + 1;
}

/* configure the PMAC
   /sys/class/dsl_dp/dsl_dp_0/dev_cfg_pmac_egress (see: struct egress_pmac)
   - flags=0x00000086,
   - cfg=[0x00004000 0x04000000]

   [flags]: 0x00000086
       0x0001: EG_PMAC_F_L2HDR_RM
     * 0x0002: EG_PMAC_F_FCS
     * 0x0004: EG_PMAC_F_PMAC
       0x0008: EG_PMAC_F_RXID
       0x0010: EG_PMAC_F_RESDW1
       0x0020: EG_PMAC_F_RES1DW0
       0x0040: EG_PMAC_F_RES2DW0
     * 0x0080: EG_PMAC_F_TCENA (commented out)
       0x0100: EG_PMAC_F_DECFLG
       0x0200: EG_PMAC_F_ENCFLG
       0x0400: EG_PMAC_F_MPE1FLG
       0x0800: EG_PMAC_F_MPE2FLG

   [cfg 0]: 0x00004000                          flags=0x00000086
      0xFF000000:  rx_dma_chan: 8;         -->  flag: 0x008 EG_PMAC_F_RXID
      0x00800000:  rm_l2hdr: 1;            -->  flag: 0x001 EG_PMAC_F_L2HDR_RM
      0x007F8000:  num_l2hdr_bytes_rm: 8;  -->  flag: 0x001 EG_PMAC_F_L2HDR_RM
      0x00004000:  fcs: 1;                 --> *flag: 0x002 EG_PMAC_F_FCS
      0x00002000:  pmac: 1;                --> *flag: 0x004 EG_PMAC_F_PMAC
      0x00001FE0:  dst_port: 8;            -->  flag:
      0x0000001E:  res_dw1: 4;             -->  flag: 0x010 EG_PMAC_F_RESDW1
      0x00000001:  padding by compiler ???
   [cfg 1]: 0x04000000
      0xE0000000:  res1_dw0: 3;            -->  flag: 0x020 EG_PMAC_F_RES1DW0
      0x18000000:  res2_dw0: 2;            -->  flag: 0x040 EG_PMAC_F_RES2DW0
      0x04000000:  tc_enable: 1;           --> *flag: 0x080 EG_PMAC_F_TCENA (commented out)
      0x03FC0000:  traffic_class: 8;       -->  flag:
      0x0003FC00:  flow_id: 8;             -->  flag:
      0x00000200:  dec_flag: 1;            -->  flag: 0x100 EG_PMAC_F_DECFLG
      0x00000100:  enc_flag: 1;            -->  flag: 0x200 EG_PMAC_F_ENCFLG
      0x00000080:  mpe1_flag: 1;           -->  flag: 0x400 EG_PMAC_F_MPE1FLG
      0x00000040:  mpe2_flag: 1;           -->  flag: 0x800 EG_PMAC_F_MPE2FLG
      0x0000003E:  res_eg: 5;              -->  flag:
      0x00000001:  padding by compiler ???
*/
static ssize_t dev_cfg_pmac_egress_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int *p_cfg = NULL;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		dpos_snprintf(buf, DPOS_PSZ, "Dev cfg pmac egress - missing plat_ctx[%d]\n", dev_num);
		return dpos_strlen(buf) + 1;
	}

	p_cfg = (unsigned int *)&p_plat_ctx->pmac_cfg.eg_pmac;
	dpos_snprintf(buf, DPOS_PSZ, "PMAC egress:\n"
		"  flags=0x%08X, cfg=[0x%08x 0x%08X]\n",
		p_plat_ctx->pmac_cfg.eg_pmac_flags, p_cfg[0], p_cfg[1]);

	return dpos_strlen(buf) + 1;
}

/*
echo flags=0x00000086, cfg=[0x00004000 0x04000000] > /sys/class/dsl_dp/dsl_dp_0/dev_cfg_pmac_egress
*/
static ssize_t dev_cfg_pmac_egress_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	int glb = 0;
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int egress_cfg[3] = {0, 0, 0};
	ssize_t ret = -EINVAL;
	unsigned int *p_cfg = NULL;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_dp_pmac_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("Dev cfg pmac egress store - missing plat_ctx[%u]\n", dev_num);
		return ret;
	}

	if (dpos_sscanf(buf, "glb=%d, flags=0x%08x, cfg=[0x%08x 0x%08x]",
		&glb, &egress_cfg[0], &egress_cfg[1], &egress_cfg[2]) != 4)
	{
		pr_err("Dev cfg pmac egress store - invalid args\n");
		pr_err("Usage: glb=<0/1>, flags=0x..., cfg=[0x... 0x...]\n");
		return ret;
	}

	if ((DSL_DP_CFG_STATE_GET(p_plat_ctx) >= e_cfg_state_dynamic) && (glb == 0))
	{
		pr_err("Dev cfg pmac egress store - invalid dev[%02u] state=%d (%s), cfg already set\n",
			dev_num, DSL_DP_CFG_STATE_GET(p_plat_ctx),
			p_cfg_state_names[DSL_DP_CFG_STATE_GET(p_plat_ctx)]);
		return ret;
	}

	if (glb)
		{p_dp_pmac_cfg = &g_dp_glb_pmac_cfg;}
	else
		{p_dp_pmac_cfg = &p_plat_ctx->pmac_cfg;}

	p_cfg = (unsigned int *)&p_dp_pmac_cfg->eg_pmac;
	p_dp_pmac_cfg->eg_pmac_flags = egress_cfg[0];
	p_cfg[0] = egress_cfg[1];
	p_cfg[1] = egress_cfg[2];

	g_dp_pmac_cfg_eg = glb;
	ret = size;

	return ret;
}

static ssize_t dev_cfg_pmac_igress_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int *p_cfg = NULL;
	unsigned char *p_hdr = NULL;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		dpos_snprintf(buf, DPOS_PSZ, "Dev cfg pmac igress - missing plat_ctx[%d]\n", dev_num);
		return dpos_strlen(buf) + 1;
	}

	p_cfg = (unsigned int *)&p_plat_ctx->pmac_cfg.ig_pmac;
	p_hdr = (unsigned char *)&p_plat_ctx->pmac_cfg.ig_pmac.def_pmac_hdr[0];
	dpos_snprintf(buf, DPOS_PSZ, "PMAC igress:\n"
		"  flags=0x%08X, cfg=[0x%08X], pmac_hdr=[%02X %02X %02X %02X %02X %02X %02X %02X]\n",
		p_plat_ctx->pmac_cfg.ig_pmac_flags, p_cfg[0],
		(unsigned int)p_hdr[0], (unsigned int)p_hdr[1], (unsigned int)p_hdr[2],
		(unsigned int)p_hdr[3], (unsigned int)p_hdr[4], (unsigned int)p_hdr[5],
		(unsigned int)p_hdr[6], (unsigned int)p_hdr[7]);

	return dpos_strlen(buf) + 1;
}

/*
   echo flags=0x0000FFCB, cfg=[0x07808000], pmac_hdr=[00 00 70 00 80 00 FF FF] > /sys/class/dsl_dp/dsl_dp_0/dev_cfg_pmac_igress
*/
static ssize_t dev_cfg_pmac_igress_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	int glb = 0, i;
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	ssize_t ret = -EINVAL;
	unsigned int igress_cfg[2] = {0, 0};
	unsigned int pmac_hdr[8] = {0, 0, 0, 0, 0, 0, 0, 0};
	unsigned int *p_cfg = NULL;
	unsigned char *p_hdr = NULL;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_dp_pmac_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = DSL_DP_GLB_DEV_CTX_GET(dev_num)))
	{
		pr_err("Dev cfg pmac igress store - missing plat_ctx[%u]\n", dev_num);
		return ret;
	}

	if (dpos_sscanf(buf, "glb=%d, flags=0x%08x, cfg=[0x%08x], pmac_hdr=[%02x %02x %02x %02x %02x %02x %02x %02x]",
		&glb, &igress_cfg[0], &igress_cfg[1],
		&pmac_hdr[0], &pmac_hdr[1], &pmac_hdr[2], &pmac_hdr[3],
		&pmac_hdr[4], &pmac_hdr[5], &pmac_hdr[6], &pmac_hdr[7]) != 11)
	{
		pr_err("Dev cfg pmac igress store - invalid args\n");
		pr_err("Usage: glb=<0/1>, flags=<0x...>, cfg=[0x...], , pmac_hdr=[...]\n");
		return ret;
	}

	if ((DSL_DP_CFG_STATE_GET(p_plat_ctx) >= e_cfg_state_dynamic) && (glb == 0))
	{
		pr_err("Dev cfg pmac igress store - invalid dev[%02u] state=%d (%s), cfg already set\n",
			dev_num, DSL_DP_CFG_STATE_GET(p_plat_ctx),
			p_cfg_state_names[DSL_DP_CFG_STATE_GET(p_plat_ctx)]);
		return ret;
	}

	if (glb)
		{p_dp_pmac_cfg = &g_dp_glb_pmac_cfg;}
	else
		{p_dp_pmac_cfg = &p_plat_ctx->pmac_cfg;}

	p_cfg = (unsigned int *)&p_dp_pmac_cfg->ig_pmac;
	p_hdr = (unsigned char *)&p_dp_pmac_cfg->ig_pmac.def_pmac_hdr[0];

	p_dp_pmac_cfg->ig_pmac_flags = igress_cfg[0];
	p_cfg[0] = igress_cfg[1];
	for (i = 0; i < 8; i++)
		{p_hdr[i] = (unsigned char)(pmac_hdr[i] & 0xFF);}

	g_dp_pmac_cfg_ig = glb;
	ret = size;

	return ret;
}

static ssize_t dev_cfg_pmac_igress_use_glb_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	dpos_snprintf(buf, DPOS_PSZ, "%d \n", g_dp_pmac_cfg_ig);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_cfg_pmac_igress_use_glb_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	int glb = 0;
	ssize_t ret = -EINVAL;

	if (dpos_sscanf(buf, "%d", &glb) == 1)
	{
		g_dp_pmac_cfg_ig = glb;
		ret = size;
	}

	return ret;
}


static ssize_t dev_cfg_pmac_egress_use_glb_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	dpos_snprintf(buf, DPOS_PSZ, "%d \n", g_dp_pmac_cfg_eg);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_cfg_pmac_egress_use_glb_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	int glb = 0;
	ssize_t ret = -EINVAL;

	if (dpos_sscanf(buf, "%d", &glb) == 1)
	{
		g_dp_pmac_cfg_eg = glb;
		ret = size;
	}

	return ret;
}

/** @endcond */


/** \ingroup DRV_DP_SYSFS_GLB @{ */


/** sysfs:dev_statistic_info - Shows the statistic information.
   Currently not supported.
\remarks
   - rd only */
static DEVICE_ATTR(dev_statistic_info,  S_IRUGO, dev_statistic_info_show, NULL);

/** sysfs:dev_aca_fw_info - Shows ACA FW information.
   The ACA FW is parsed by the datapath driver and all information are collected
   for the system setup.
\remarks
   - rd only */
static DEVICE_ATTR(dev_aca_fw_info,  S_IRUGO, dev_aca_fw_info_show, NULL);

/** sysfs:dev_aca_hif - Shows the calculated ACA Host Interface (HIF) block.
   Based on the parsed FW informations and system constant and dynamic valus
   the so called HIF block is initialized and later this block will be written
   to the device.
\remarks
   - rd only */
static DEVICE_ATTR(dev_aca_hif,  S_IRUGO, dev_aca_hif_show, NULL);

/** sysfs:dev_sys_dyn_cfg - Shows dynamic configuration settings.
   Dedicated settings for setup the HIF block are dynamic and are requested
   from the system.
\remarks
   - rd only */
static DEVICE_ATTR(dev_sys_dyn_cfg,  S_IRUGO, dev_sys_dyn_cfg_show, NULL);

/** sysfs:dev_pcie_if_data - Shows the PCIe interface information.
   The datapath driver receives the PCIe interface information from the
   VRX618 PCIe Endpoint driver.
\remarks
   - rd only */
static DEVICE_ATTR(dev_pcie_if_data,  S_IRUGO, dev_pcie_if_data_show, NULL);


/** sysfs:dev_cfg_pmac_egress - SET the PMAC cfg egress (not recommended).
   This interface access the PMAC settings in a direct way - not recommended,
   instead use the corresponding "dev_pmac_ig_*" entries.
\remarks
   - rd/wr */
static DEVICE_ATTR(dev_cfg_pmac_egress,  S_IRUGO | S_IWUSR, dev_cfg_pmac_egress_show, dev_cfg_pmac_egress_store);
/** sysfs:dev_cfg_pmac_egress - SET the PMAC cfg igress (not recommended).
   This interface access the PMAC settings in a direct way - not recommended,
   instead use the corresponding "dev_pmac_ig_*" entries.
\remarks
   - rd/wr */
static DEVICE_ATTR(dev_cfg_pmac_igress,  S_IRUGO | S_IWUSR, dev_cfg_pmac_igress_show, dev_cfg_pmac_igress_store);

/** sysfs:dev_cfg_pmac_igress_use_glb - select the PMAC config to use
*/
static DEVICE_ATTR(dev_cfg_pmac_igress_use_glb,  S_IRUGO | S_IWUSR, dev_cfg_pmac_igress_use_glb_show, dev_cfg_pmac_igress_use_glb_store);

/** sysfs:dev_cfg_pmac_egress_use_glb - select the PMAC config to use
*/
static DEVICE_ATTR(dev_cfg_pmac_egress_use_glb,  S_IRUGO | S_IWUSR, dev_cfg_pmac_egress_use_glb_show, dev_cfg_pmac_egress_use_glb_store);


/**@}*/
/** @cond */

static struct device_attribute *device_attrs_dev_stat[] = {
	&dev_attr_dev_statistic_info,
	&dev_attr_dev_aca_fw_info,
	&dev_attr_dev_aca_hif,
	&dev_attr_dev_sys_dyn_cfg,
	&dev_attr_dev_pcie_if_data,
	&dev_attr_dev_cfg_pmac_egress,
	&dev_attr_dev_cfg_pmac_igress,
	&dev_attr_dev_cfg_pmac_egress_use_glb,
	&dev_attr_dev_cfg_pmac_igress_use_glb,
	NULL
};


/*
   0x00800000:  rm_l2hdr: 1;            -->  flag: 0x001 EG_PMAC_F_L2HDR_RM
   0x007F8000:  num_l2hdr_bytes_rm: 8;  -->  flag: 0x001 EG_PMAC_F_L2HDR_RM
*/
static ssize_t dev_pmac_eg_l2hdr_rm_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacEg L2HDR_RM")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC EG - L2HDR_RM: ctrl=%d cfg=%d %d\n"
		"(Usage: ctrl=<0/1>, cfg=<L2HDR_RM enable> <num of bytes to remove>\n",
		(p_cfg->eg_pmac_flags & EG_PMAC_F_L2HDR_RM) ? 1 : 0,
		p_cfg->eg_pmac.rm_l2hdr, p_cfg->eg_pmac.num_l2hdr_bytes_rm);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_eg_l2hdr_rm_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%u %u", &crtl, &val_cfg[0], &val_cfg[1]) == 3)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 1, EG_PMAC_F_L2HDR_RM, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   0x00004000:  fcs: 1;                 --> *flag: 0x002 EG_PMAC_F_FCS
*/
static ssize_t dev_pmac_eg_fcs_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacEg FCS")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC EG - FCS: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<EG_PMAC_F_FCS enable>\n",
		(p_cfg->eg_pmac_flags & EG_PMAC_F_FCS) ? 1 : 0,
		p_cfg->eg_pmac.fcs);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_eg_fcs_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%u", &crtl, &val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 1, EG_PMAC_F_FCS, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   0x00002000:  pmac: 1;                --> *flag: 0x004 EG_PMAC_F_PMAC
*/
static ssize_t dev_pmac_eg_pmac_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacEg PMAC")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC EG - PMAC: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<EG_PMAC_F_PMAC enable>\n",
		(p_cfg->eg_pmac_flags & EG_PMAC_F_PMAC) ? 1 : 0,
		p_cfg->eg_pmac.pmac);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_eg_pmac_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%u", &crtl, &val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 1, EG_PMAC_F_PMAC, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   0xFF000000:  rx_dma_chan: 8;         -->  flag: 0x008 EG_PMAC_F_RXID
*/
static ssize_t dev_pmac_eg_rxid_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacEg RXID")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC EG - PMAC: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<rx_dma_chan>\n",
		(p_cfg->eg_pmac_flags & EG_PMAC_F_RXID) ? 1 : 0,
		p_cfg->eg_pmac.rx_dma_chan);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_eg_rxid_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%i", &crtl, (int *)&val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 1, EG_PMAC_F_RXID, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   0x0000001E:  res_dw1: 4;             -->  flag: 0x010 EG_PMAC_F_RESDW1
*/
static ssize_t dev_pmac_eg_resdw1_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacEg RESDW1")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC EG - PMAC: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<EG_PMAC_F_RESDW1 enable>\n",
		(p_cfg->eg_pmac_flags & EG_PMAC_F_RESDW1) ? 1 : 0,
		p_cfg->eg_pmac.res_dw1);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_eg_resdw1_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%i", &crtl, (int *)&val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 1, EG_PMAC_F_RESDW1, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   0xE0000000:  res1_dw0: 3;            -->  flag: 0x020 EG_PMAC_F_RES1DW0
*/
static ssize_t dev_pmac_eg_res1dw0_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacEg RES1DW0")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC EG - PMAC: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<EG_PMAC_F_RES1DW0 enable>\n",
		(p_cfg->eg_pmac_flags & EG_PMAC_F_RES1DW0) ? 1 : 0,
		p_cfg->eg_pmac.res1_dw0);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_eg_res1dw0_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%i", &crtl, (int *)&val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 1, EG_PMAC_F_RES1DW0, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   0x18000000:  res2_dw0: 2;            -->  flag: 0x040 EG_PMAC_F_RES2DW0
*/
static ssize_t dev_pmac_eg_res2dw0_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacEg RES2DW0")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC EG - PMAC: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<EG_PMAC_F_RES2DW0 enable>\n",
		(p_cfg->eg_pmac_flags & EG_PMAC_F_RES2DW0) ? 1 : 0,
		p_cfg->eg_pmac.res2_dw0);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_eg_res2dw0_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%i", &crtl, (int *)&val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 1, EG_PMAC_F_RES2DW0, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   0x04000000:  tc_enable: 1;           --> *flag: 0x080 EG_PMAC_F_TCENA (commented out)
*/
static ssize_t dev_pmac_eg_tcena_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacEg TCENA")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC EG - PMAC: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<EG_PMAC_F_TCENA enable>\n",
		(p_cfg->eg_pmac_flags & EG_PMAC_F_TCENA) ? 1 : 0,
		p_cfg->eg_pmac.tc_enable);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_eg_tcena_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%u", &crtl, &val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 1, EG_PMAC_F_TCENA, crtl, &val_cfg[0]) == 0)
		{
			ret = size;
		}
	}

	return ret;
}

/*
   0x00000200:  dec_flag: 1;            -->  flag: 0x100 EG_PMAC_F_DECFLG
*/
static ssize_t dev_pmac_eg_decrypt_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacEg DECFLG")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC EG - PMAC: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<EG_PMAC_F_DECFLG enable>\n",
		(p_cfg->eg_pmac_flags & EG_PMAC_F_DECFLG) ? 1 : 0,
		p_cfg->eg_pmac.dec_flag);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_eg_decrypt_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%u", &crtl, &val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 1, EG_PMAC_F_DECFLG, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   0x00000100:  enc_flag: 1;            -->  flag: 0x200 EG_PMAC_F_ENCFLG
*/
static ssize_t dev_pmac_eg_encrypt_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacEg ENCFLG")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC EG - PMAC: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<EG_PMAC_F_ENCFLG enable>\n",
		(p_cfg->eg_pmac_flags & EG_PMAC_F_ENCFLG) ? 1 : 0,
		p_cfg->eg_pmac.enc_flag);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_eg_encrypt_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%u", &crtl, &val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 1, EG_PMAC_F_ENCFLG, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   0x00000080:  mpe1_flag: 1;           -->  flag: 0x400 EG_PMAC_F_MPE1FLG
*/
static ssize_t dev_pmac_eg_mpe1_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacEg MPE1FLG")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC EG - PMAC: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<EG_PMAC_F_MPE1FLG enable>\n",
		(p_cfg->eg_pmac_flags & EG_PMAC_F_MPE2FLG) ? 1 : 0,
		p_cfg->eg_pmac.mpe1_flag);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_eg_mpe1_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%u", &crtl, &val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 1, EG_PMAC_F_MPE1FLG, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   0x00000040:  mpe2_flag: 1;           -->  flag: 0x800 EG_PMAC_F_MPE2FLG
*/
static ssize_t dev_pmac_eg_mpe2_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacEg MPE2FLG")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC EG - PMAC: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<EG_PMAC_F_MPE2FLG enable>\n",
		(p_cfg->eg_pmac_flags & EG_PMAC_F_MPE2FLG) ? 1 : 0,
		p_cfg->eg_pmac.mpe2_flag);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_eg_mpe2_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%u", &crtl, &val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 1, EG_PMAC_F_MPE2FLG, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   /sys/class/dsl_dp/dsl_dp_0/dev_cfg_pmac_igress
   - flags=0x0000FFCB,
   - cfg=[0x07808000], pmac_hdr=[00 00 70 00 80 00 FF FF]

   [flags]: 0x0000FFCB
     * 0x0001: IG_PMAC_F_ERR_DISC
     * 0x0002: IG_PMAC_F_PRESENT
       0x0004: IG_PMAC_F_SUBIF
     * 0x0008: IG_PMAC_F_SPID
       0x0010: IG_PMAC_F_CLASSENA
       0x0020: IG_PMAC_F_CLASS
       0x0040: IG_PMAC_F_PMAPENA
       0x0080: IG_PMAC_F_PMAP
       0x0100: IG_PMAC_F_PMACHDR1
       ...
       0x8000: IG_PMAC_F_PMACHDR8

   [cfg 0]: 0x07808000                          flags=0x0000FFCB
      0xFF000000:  tx_dma_chan: 8;         -->  flag:
      0x00800000:  err_disc: 1;            --> *flag: 0x001 IG_PMAC_F_ERR_DISC
      0x00400000:  pmac: 1;                --> *flag: 0x002 IG_PMAC_F_PRESENT
      0x00200000:  def_pmac: 1;            -->  flag:
      0x00100000:  def_pmac_pmap: 1;       -->  flag: 0x080 IG_PMAC_F_PMAP
      0x00080000:  def_pmac_en_pmap: 1;    -->  flag: 0x040 IG_PMAC_F_PMAPENA
      0x00040000:  def_pmac_tc: 1;         -->  flag: 0x020 IG_PMAC_F_CLASS
      0x00020000:  def_pmac_en_tc: 1;      -->  flag: 0x010 IG_PMAC_F_CLASSENA
      0x00010000:  def_pmac_subifid: 1;    -->  flag: 0x004 IG_PMAC_F_SUBIF
      0x00008000:  def_pmac_src_port: 1;   --> *flag: 0x008 IG_PMAC_F_SPID
      0x00007FFF:  res_ing: 15;

*/

/*
   0x00800000:  err_disc: 1;            --> *flag: 0x001 IG_PMAC_F_ERR_DISC
*/
static ssize_t dev_pmac_ig_err_disc_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacIg ERR_DISC")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC IG - PMAC: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<IG_PMAC_F_ERR_DISC enable>\n",
		(p_cfg->ig_pmac_flags & IG_PMAC_F_ERR_DISC) ? 1 : 0,
		p_cfg->ig_pmac.err_disc);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_ig_err_disc_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%u", &crtl, &val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 0, IG_PMAC_F_ERR_DISC, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   0x00400000:  pmac: 1;                --> *flag: 0x002 IG_PMAC_F_PRESENT
*/
static ssize_t dev_pmac_ig_present_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacIg PRESENT")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC IG - PMAC: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<IG_PMAC_F_PRESENT enable>\n",
		(p_cfg->ig_pmac_flags & IG_PMAC_F_PRESENT) ? 1 : 0,
		p_cfg->ig_pmac.pmac);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_ig_present_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%u", &crtl, &val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 0, IG_PMAC_F_PRESENT, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   0x00010000:  def_pmac_subifid: 1;    -->  flag: 0x004 IG_PMAC_F_SUBIF
*/
static ssize_t dev_pmac_ig_subif_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacIg SUBIF")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC IG - PMAC: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<IG_PMAC_F_SUBIF enable>\n",
		(p_cfg->ig_pmac_flags & IG_PMAC_F_SUBIF) ? 1 : 0,
		p_cfg->ig_pmac.def_pmac_subifid);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_ig_subif_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%u", &crtl, &val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 0, IG_PMAC_F_SUBIF, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   0x00008000:  def_pmac_src_port: 1;   --> *flag: 0x008 IG_PMAC_F_SPID
*/
static ssize_t dev_pmac_ig_src_port_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacIg SPID")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC IG - PMAC: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<IG_PMAC_F_SPID enable>\n",
		(p_cfg->ig_pmac_flags & IG_PMAC_F_SPID) ? 1 : 0,
		p_cfg->ig_pmac.def_pmac_src_port);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_ig_src_port_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%u", &crtl, &val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 0, IG_PMAC_F_SPID, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   0x00020000:  def_pmac_en_tc: 1;      -->  flag: 0x010 IG_PMAC_F_CLASSENA
*/
static ssize_t dev_pmac_ig_class_ena_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacIg CLASSENA")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC IG - PMAC: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<IG_PMAC_F_CLASSENA enable>\n",
		(p_cfg->ig_pmac_flags & IG_PMAC_F_CLASSENA) ? 1 : 0,
		p_cfg->ig_pmac.def_pmac_en_tc);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_ig_class_ena_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%u", &crtl, &val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 0, IG_PMAC_F_CLASSENA, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   0x00040000:  def_pmac_tc: 1;         -->  flag: 0x020 IG_PMAC_F_CLASS
*/
static ssize_t dev_pmac_ig_class_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacIg CLASS")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC IG - PMAC: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<IG_PMAC_F_CLASS enable>\n",
		(p_cfg->ig_pmac_flags & IG_PMAC_F_CLASS) ? 1 : 0,
		p_cfg->ig_pmac.def_pmac_tc);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_ig_class_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%u", &crtl, &val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 0, IG_PMAC_F_CLASS, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   0x00080000:  def_pmac_en_pmap: 1;    -->  flag: 0x040 IG_PMAC_F_PMAPENA
*/
static ssize_t dev_pmac_ig_pmap_ena_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacIg PMAPENA")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC IG - PMAC: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<IG_PMAC_F_PMAPENA enable>\n",
		(p_cfg->ig_pmac_flags & IG_PMAC_F_PMAPENA) ? 1 : 0,
		p_cfg->ig_pmac.def_pmac_en_pmap);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_ig_pmap_ena_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%u", &crtl, &val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 0, IG_PMAC_F_PMAPENA, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   0x00100000:  def_pmac_pmap: 1;       -->  flag: 0x080 IG_PMAC_F_PMAP
*/
static ssize_t dev_pmac_ig_pmap_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacIg PMAP")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	dpos_snprintf(buf, DPOS_PSZ,
		"PMAC IG - PMAC: ctrl=%d cfg=%d\n"
		"(Usage: ctrl=<0/1>, cfg=<IG_PMAC_F_PMAP enable>\n",
		(p_cfg->ig_pmac_flags & IG_PMAC_F_PMAP) ? 1 : 0,
		p_cfg->ig_pmac.def_pmac_pmap);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_ig_pmap_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int crtl, val_cfg[2] = {0, 0};
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "ctrl=%u, cfg=%u", &crtl, &val_cfg[0]) == 2)
	{
		if (drv_dsl_dp_pmac_cfg_set(
				dev_num, 0, IG_PMAC_F_PMAP, crtl, &val_cfg[0]) == 0)
			{ret = size;}
	}

	return ret;
}

/*
   IG_PMAC_F_PMACHDR1 .. IG_PMAC_F_PMACHDR8
*/
static ssize_t dev_pmac_ig_pmac_hdr_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;
	unsigned char *p_hdr = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevPmacIg PMAC_HDR")))
		{return dpos_strlen(buf) + 1;}

	p_cfg = &p_plat_ctx->pmac_cfg;
	p_hdr = (unsigned char *)&p_cfg->ig_pmac.def_pmac_hdr[0];
	dpos_snprintf(buf, DPOS_PSZ, "PMAC igress:\n"
		"PMAC IG - PMAC: ctrl=0x%02X, pmac_hdr=[%02X %02X %02X %02X %02X %02X %02X %02X]\n"
		"(Usage: ctrl=0x<mask 0-7>, pmac_hdr=[<byte0> <byte1> ... <byte7>] (in hex)\n",
		(p_cfg->ig_pmac_flags >> 8) & 0xFF,
		(unsigned int)p_hdr[0], (unsigned int)p_hdr[1], (unsigned int)p_hdr[2],
		(unsigned int)p_hdr[3], (unsigned int)p_hdr[4], (unsigned int)p_hdr[5],
		(unsigned int)p_hdr[6], (unsigned int)p_hdr[7]);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_pmac_ig_pmac_hdr_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int igress_cfg[2] = {0, 0};
	unsigned int pmac_hdr[8] = {0, 0, 0, 0, 0, 0, 0, 0};
	ssize_t ret = -EINVAL;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dp_pmac_cfg *p_cfg = NULL;
	unsigned char *p_hdr = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_store(
			dev_num, "DevPmacIg PMAC_HDR")))
		{return dpos_strlen(buf) + 1;}
	if (DSL_DP_CFG_STATE_GET(p_plat_ctx) >= e_cfg_state_dynamic)
	{
		pr_err("DevPmacIg PMAC_HDR - invalid dev[%02u] state=%d (%s), cfg already set\n",
			dev_num, DSL_DP_CFG_STATE_GET(p_plat_ctx),
			p_cfg_state_names[DSL_DP_CFG_STATE_GET(p_plat_ctx)]);
		return ret;
	}

	p_cfg = &p_plat_ctx->pmac_cfg;
	if (dpos_sscanf(buf, "ctrl=0x%x, pmac_hdr=[%02x %02x %02x %02x %02x %02x %02x %02x]",
		&igress_cfg[0],
		&pmac_hdr[0], &pmac_hdr[1], &pmac_hdr[2], &pmac_hdr[3],
		&pmac_hdr[4], &pmac_hdr[5], &pmac_hdr[6], &pmac_hdr[7]) == 9)
	{
		int i;

		p_hdr = (unsigned char *)&p_cfg->ig_pmac.def_pmac_hdr[0];
		p_cfg->ig_pmac_flags |= ((igress_cfg[0] & 0xFF) << 8);
		for (i = 0; i < 8; i++)
			{p_hdr[i] = (unsigned char)(pmac_hdr[i] & 0xFF);}

		ret = size;
	}

	return ret;
}

/** @endcond */

static DEVICE_ATTR(dev_pmac_eg_l2hdr_rm, S_IRUGO | S_IWUSR, dev_pmac_eg_l2hdr_rm_show, dev_pmac_eg_l2hdr_rm_store);
static DEVICE_ATTR(dev_pmac_eg_fcs,      S_IRUGO | S_IWUSR, dev_pmac_eg_fcs_show, dev_pmac_eg_fcs_store);
static DEVICE_ATTR(dev_pmac_eg_pmac,     S_IRUGO | S_IWUSR, dev_pmac_eg_pmac_show, dev_pmac_eg_pmac_store);
static DEVICE_ATTR(dev_pmac_eg_rxid,     S_IRUGO | S_IWUSR, dev_pmac_eg_rxid_show, dev_pmac_eg_rxid_store);
static DEVICE_ATTR(dev_pmac_eg_resdw1,   S_IRUGO | S_IWUSR, dev_pmac_eg_resdw1_show, dev_pmac_eg_resdw1_store);
static DEVICE_ATTR(dev_pmac_eg_res1dw0,  S_IRUGO | S_IWUSR, dev_pmac_eg_res1dw0_show, dev_pmac_eg_res1dw0_store);
static DEVICE_ATTR(dev_pmac_eg_res2dw0,  S_IRUGO | S_IWUSR, dev_pmac_eg_res2dw0_show, dev_pmac_eg_res2dw0_store);
static DEVICE_ATTR(dev_pmac_eg_tcena,    S_IRUGO | S_IWUSR, dev_pmac_eg_tcena_show, dev_pmac_eg_tcena_store);
static DEVICE_ATTR(dev_pmac_eg_decrypt,  S_IRUGO | S_IWUSR, dev_pmac_eg_decrypt_show, dev_pmac_eg_decrypt_store);
static DEVICE_ATTR(dev_pmac_eg_encrypt,  S_IRUGO | S_IWUSR, dev_pmac_eg_encrypt_show, dev_pmac_eg_encrypt_store);
static DEVICE_ATTR(dev_pmac_eg_mpe1,     S_IRUGO | S_IWUSR, dev_pmac_eg_mpe1_show, dev_pmac_eg_mpe1_store);
static DEVICE_ATTR(dev_pmac_eg_mpe2,     S_IRUGO | S_IWUSR, dev_pmac_eg_mpe2_show, dev_pmac_eg_mpe2_store);
static DEVICE_ATTR(dev_pmac_ig_err_disc,  S_IRUGO | S_IWUSR, dev_pmac_ig_err_disc_show, dev_pmac_ig_err_disc_store);
static DEVICE_ATTR(dev_pmac_ig_present,   S_IRUGO | S_IWUSR, dev_pmac_ig_present_show, dev_pmac_ig_present_store);
static DEVICE_ATTR(dev_pmac_ig_subif,     S_IRUGO | S_IWUSR, dev_pmac_ig_subif_show, dev_pmac_ig_subif_store);
static DEVICE_ATTR(dev_pmac_ig_src_port,  S_IRUGO | S_IWUSR, dev_pmac_ig_src_port_show, dev_pmac_ig_src_port_store);
static DEVICE_ATTR(dev_pmac_ig_class_ena, S_IRUGO | S_IWUSR, dev_pmac_ig_class_ena_show, dev_pmac_ig_class_ena_store);
static DEVICE_ATTR(dev_pmac_ig_class,     S_IRUGO | S_IWUSR, dev_pmac_ig_class_show, dev_pmac_ig_class_store);
static DEVICE_ATTR(dev_pmac_ig_pmap_ena,  S_IRUGO | S_IWUSR, dev_pmac_ig_pmap_ena_show, dev_pmac_ig_pmap_ena_store);
static DEVICE_ATTR(dev_pmac_ig_pmap,      S_IRUGO | S_IWUSR, dev_pmac_ig_pmap_show, dev_pmac_ig_pmap_store);
static DEVICE_ATTR(dev_pmac_ig_pmac_hdr,  S_IRUGO | S_IWUSR, dev_pmac_ig_pmac_hdr_show, dev_pmac_ig_pmac_hdr_store);

/**@}*/
/** @cond */

static struct device_attribute *device_attrs_pmac_cfg[] = {
	&dev_attr_dev_pmac_eg_l2hdr_rm,
	&dev_attr_dev_pmac_eg_fcs,
	&dev_attr_dev_pmac_eg_pmac,
	&dev_attr_dev_pmac_eg_rxid,
	&dev_attr_dev_pmac_eg_resdw1,
	&dev_attr_dev_pmac_eg_res1dw0,
	&dev_attr_dev_pmac_eg_res2dw0,
	&dev_attr_dev_pmac_eg_tcena,
	&dev_attr_dev_pmac_eg_decrypt,
	&dev_attr_dev_pmac_eg_encrypt,
	&dev_attr_dev_pmac_eg_mpe1,
	&dev_attr_dev_pmac_eg_mpe2,
	&dev_attr_dev_pmac_ig_err_disc,
	&dev_attr_dev_pmac_ig_present,
	&dev_attr_dev_pmac_ig_subif,
	&dev_attr_dev_pmac_ig_src_port,
	&dev_attr_dev_pmac_ig_class_ena,
	&dev_attr_dev_pmac_ig_class,
	&dev_attr_dev_pmac_ig_pmap_ena,
	&dev_attr_dev_pmac_ig_pmap,
	&dev_attr_dev_pmac_ig_pmac_hdr,
	NULL
};

static ssize_t dev_op_cfg_state_names_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	enum dsl_dp_cfg_state_e e_idx;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	for (e_idx = DSL_DP_CFG_STATE_FIRST; e_idx < DSL_DP_CFG_STATE_LAST; e_idx++)
	{
		dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"%s (%d) - ", p_cfg_state_names[e_idx], e_idx);
	}
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"%s (%d)\n", p_cfg_state_names[DSL_DP_CFG_STATE_LAST], DSL_DP_CFG_STATE_LAST);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_op_cfg_state_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevOp cfg state")))
		{return dpos_strlen(buf) + 1;}

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	dpos_snprintf(buf, DPOS_PSZ, "%d  (tc_mode=%d  %s)\n",
		DSL_DP_CFG_STATE_GET(p_plat_ctx),
		DSL_DP_DEV_TC_MODE_GET(p_plat_ctx),
		(DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) <= DSL_DP_TC_MODE_LAST) ?
			p_tc_mode_names[DSL_DP_DEV_TC_MODE_GET(p_plat_ctx)] : "invalid");
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_op_cfg_state_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	int retval = 0, cfg_state = 0, tc_mode = DSL_DP_GLOBAL_CFG_DEF_TC_MODE;
	ssize_t ret = -EINVAL;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_store(
			dev_num, "DevOp cfg state")))
		{return dpos_strlen(buf) + 1;}

	if ((retval = dpos_sscanf(buf, "%d %d", &cfg_state, &tc_mode)) < 1)
		{return ret;}

	if (!DSL_DP_CFG_STATE_ISVALID(cfg_state) || !DSL_DP_TC_MODE_ISVALID(tc_mode))
	{
		pr_err("DevOp cfg state - plat_ctx[%u] cfg_state=%d || tc_mode=%d invalid\n",
			dev_num, cfg_state, tc_mode);
		return ret;
	}

	pr_info("DevOp cfg state - plat_ctx[%d]: cfg_state=%d tc_mode=%d (retval=%d)\n",
		dev_num, cfg_state, tc_mode, retval);

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	if (cfg_state >= DSL_DP_CFG_STATE_GET(p_plat_ctx))
	{
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		if ((retval = drv_dsl_dp_cfg_startup(
			dev_num, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx),
			(enum dsl_dp_cfg_state_e)cfg_state,
			(enum dsl_dp_tc_mode_e)tc_mode)) != 0)
		{
			pr_err("DevOp cfg state - plat_ctx[%u] cfg_startup failed\n", dev_num);
			return ret;
		}
	}
	else
	{
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		if ((retval = drv_dsl_dp_cfg_shutdown(
			dev_num, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx),
			(enum dsl_dp_cfg_state_e)cfg_state)) != 0)
		{
			pr_err("DevOp cfg state - plat_ctx[%u] cfg_shutdown failed\n", dev_num);
			return ret;
		}
	}
	return size;
}

static ssize_t dev_op_cfg_state_tc_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevOp cfg state TC")))
		{return dpos_strlen(buf) + 1;}

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	dpos_snprintf(buf, DPOS_PSZ, "%d  (cfg_state=%d, tc_mode=%d  %s)\n",
		DSL_DP_CFG_STATE_TC_GET(p_plat_ctx),
		DSL_DP_CFG_STATE_GET(p_plat_ctx),
		DSL_DP_DEV_TC_MODE_GET(p_plat_ctx),
		(DSL_DP_DEV_TC_MODE_GET(p_plat_ctx) <= DSL_DP_TC_MODE_LAST) ?
			p_tc_mode_names[DSL_DP_DEV_TC_MODE_GET(p_plat_ctx)] : "invalid");
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_op_cfg_state_tc_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	int retval = 0, cfg_state_tc = 0, tc_mode = DSL_DP_GLOBAL_CFG_DEF_TC_MODE;
	ssize_t ret = -EINVAL;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_store(
			dev_num, "DevOp cfg state TC")))
		{return dpos_strlen(buf) + 1;}

	if ((retval = dpos_sscanf(buf, "%d %d", &cfg_state_tc, &tc_mode)) != 2)
	{
		pr_err("DevOp cfg state tc - args invalid (retval=%d\n", retval);
		return ret;
	}

	if (!DSL_DP_CFG_STATE_ISVALID(cfg_state_tc) || !DSL_DP_TC_MODE_ISVALID(tc_mode))
	{
		pr_err("DevOp cfg state tc - plat_ctx[%u] cfg_state_tc=%d || tc_mode=%d invalid\n",
			dev_num, cfg_state_tc, tc_mode);
		return ret;
	}

	pr_info("DevOp cfg state tc - plat_ctx[%d]: cfg_state_tc=%d tc_mode=%d (retval=%d)\n",
		dev_num, cfg_state_tc, tc_mode, retval);

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	if (cfg_state_tc >= DSL_DP_CFG_STATE_TC_GET(p_plat_ctx))
	{
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		if ((retval = drv_dsl_dp_cfg_tc_up(
			dev_num, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx),
			(enum dsl_dp_cfg_state_e)cfg_state_tc, (enum dsl_dp_tc_mode_e)tc_mode)) != 0)
		{
			pr_err("DevOp cfg state tc - plat_ctx[%u] startup cfg_state_tc failed\n",
				dev_num);
			return ret;
		}
	}
	else
	{
		DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);
		if ((retval = drv_dsl_dp_cfg_tc_down(
			dev_num, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx),
			(enum dsl_dp_cfg_state_e)cfg_state_tc)) != 0)
		{
			pr_err("DevOp cfg state - plat_ctx[%u] shutdown cfg_state_tc failed failed\n", dev_num);
			return ret;
		}
	}

	return size;
}

static ssize_t dev_op_cfg_state_tc_switch_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	int retval = 0, tc_mode = DSL_DP_GLOBAL_CFG_DEF_TC_MODE;
	ssize_t ret = -EINVAL;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_store(
			dev_num, "DevOp cfg state TC")))
		{return dpos_strlen(buf) + 1;}

	if ((retval = dpos_sscanf(buf, "%d", &tc_mode)) != 1)
		{return ret;}

	if (!DSL_DP_TC_MODE_ISVALID(tc_mode))
	{
		pr_err("DevOp cfg state - plat_ctx[%u] tc mode switch, tc_mode=%d invalid\n",
			dev_num, tc_mode);
		return ret;
	}

	if ((retval = drv_dsl_dp_cfg_tc_switch(
		dev_num, DSL_DP_PCIE_IF_NUM_GET(p_plat_ctx),
		(enum dsl_dp_tc_mode_e)tc_mode)) != 0)
	{
		pr_err("DevOp cfg state - plat_ctx[%u] tc mode switch failed "
			"(cfg_state=%d, cfg_state_tc=%d, tc_mode=%d (curr), tc_mode=%d (new))\n",
			dev_num, DSL_DP_CFG_STATE_GET(p_plat_ctx),
			DSL_DP_CFG_STATE_TC_GET(p_plat_ctx),
			DSL_DP_DEV_TC_MODE_GET(p_plat_ctx), tc_mode);
		return ret;
	}

	return size;
}

static ssize_t dev_op_cfg_state_fcs_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevOp cfg FCS switch")))
		{return dpos_strlen(buf) + 1;}

	DSL_DP_CTX_LOCK_GET(p_plat_ctx);
	dpos_snprintf(buf, DPOS_PSZ, "FCS switch (configured=%d, used=%d)\n",
		DSL_DP_GLOBAL_CFG_FCS_SWITCH,
		p_plat_ctx->e_fcs_mode);
	DSL_DP_CTX_LOCK_RELEASE(p_plat_ctx);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_op_cfg_state_fcs_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	int fcs_tx_mode = DSL_DP_GLOBAL_CFG_FCS_SWITCH;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "%i", &fcs_tx_mode) == 1)
	{
		if (!DSL_DP_DEV_FCS_MODE_ISVALID(fcs_tx_mode))
		{
			pr_err("DSL_DP - FCS TX mode invalid (fcs_tx_mode=%d)\n",
				fcs_tx_mode);
			return ret;
		}
		DSL_DP_GLOBAL_CFG_FCS_SWITCH = fcs_tx_mode;
		ret = size;
	}

	return ret;
}

static ssize_t dev_op_fw_run_state_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt), fw_magic = 0;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "ACA FW run state")))
		{return dpos_strlen(buf) + 1;}

	(void)drv_dsl_dp_device_magic_get(p_plat_ctx, &fw_magic);
	dpos_snprintf(buf, DPOS_PSZ, "0x%08X \n", fw_magic);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_op_aca_dev_start_stop_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt), task_mask = 0;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevOp dev start/stop")))
		{return dpos_strlen(buf) + 1;}

	if (drv_dsl_dp_aca_device_start_stop_stat_get(p_plat_ctx, &task_mask) != 0)
	{
		dpos_snprintf(buf, DPOS_PSZ, "DevOp dev start/stop - status get failed\n");
		return dpos_strlen(buf) + 1;
	}

	dpos_snprintf(buf, DPOS_PSZ, "0x%X\n", task_mask);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_op_aca_dev_start_stop_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt), task_mask = 0;
	int retval = 0;
	ssize_t ret = -EINVAL;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_store(
			dev_num, "DevOp dev start/stop")))
		{return dpos_strlen(buf) + 1;}

	if (dpos_sscanf(buf, "0x%x", &task_mask) != 1)
		{return ret;}

	if (DSL_DP_CFG_STATE_GET(p_plat_ctx) < e_cfg_state_write)
		{return ret;}

	if (task_mask)
	{
		if ((retval = drv_dsl_dp_aca_device_start(p_plat_ctx, task_mask)) != 0)
			{return ret;}
	}
	else
	{
		if ((retval = drv_dsl_dp_aca_device_stop(p_plat_ctx)) != 0)
			{return ret;}
	}

	return size;
}

static ssize_t dev_op_line_showtime_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	int retval = -1;
	unsigned int i, dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int b_showtime[DSL_DP_MAX_LINES];

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if ((retval = drv_dsl_dp_line_cfg_showtime_get(
			dev_num, DSL_DP_MAX_LINES, b_showtime)) != 0)
	{
		dpos_snprintf(buf, DPOS_PSZ,
			"DevOp[%02d] showtime - state get failed (ret=%d)\n",
			dev_num, retval);
		return dpos_strlen(buf) + 1;
	}

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), "Showtime State:");
	for (i = 0; i < DSL_DP_MAX_LINES; i++)
	{
		dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"\tLine[%d]: %d", i, b_showtime[i]);
	}
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), "\n\n");

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), "Usage - Showtime Set:\n");
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"\techo Line[<line num>]: <state>  > sysfs-entry\n");

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_op_line_showtime_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	int retval = 0;
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int line_num, line_state;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "Line[%u]: %u", &line_num, &line_state) != 2)
		{return ret;}

	if ((retval = drv_dsl_dp_line_cfg_showtime_set(
			dev_num, line_num, line_state)) != 0)
	{
		pr_err("DevOp[%02u] showtime set <Line[%u]: %u> failed (ret=%d)\n",
			dev_num, line_num, line_state, retval);
		return ret;
	}

	return size;
}

static ssize_t dev_op_net_dev_prio_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	int retval = 0;
	unsigned int i, dev_num = (unsigned int)MINOR(dev->devt);
	u32 queue_map[DSL_DP_PTM_PRIO_Q_NUM];

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	retval = drv_dsl_dp_net_dev_prio_get(
			dev_num, DSL_DP_PTM_PRIO_Q_NUM, queue_map);

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), "PRIO: ");
	for (i = 0; i < DSL_DP_PTM_PRIO_Q_NUM; i++)
	{
		dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), " %2d", i);
	}
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), "\n");

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), "QUEUE:");
	for (i = 0; i < DSL_DP_PTM_PRIO_Q_NUM; i++)
	{
		dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), " %2d", queue_map[i]);
	}
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), "\n\n");

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), "Usage - Set:\n");
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
		"\techo QUEUE: <queue table> > sysfs-entry\n");

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_op_net_dev_prio_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	int retval = 0;
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	ssize_t ret = -EINVAL;
	u32 queue_map[DSL_DP_PTM_PRIO_Q_NUM];

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	dpos_memset(queue_map, 0x0, sizeof(queue_map));
	if ((retval = dpos_sscanf(buf, "QUEUE: %u %u %u %u %u %u %u %u",
			&queue_map[0], &queue_map[1], &queue_map[2], &queue_map[3],
			&queue_map[4], &queue_map[5], &queue_map[6], &queue_map[7])) != 8)
	{
		pr_err("DevOp[%02u] prio set failed, invalid arg (=%d)\n",
			dev_num, retval);
		return ret;
	}

	if ((retval = drv_dsl_dp_net_dev_prio_set(
			dev_num, DSL_DP_PTM_PRIO_Q_NUM, queue_map)) != 0)
	{
		pr_err("DevOp[%02u] prio set failed (ret=%d)\n",
			dev_num, retval);
		return ret;
	}

	return size;
}

static ssize_t dev_op_net_dev_prio_test_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	int prio_test = 0;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if ((prio_test = drv_dsl_dp_net_dev_prio_test_get(dev_num)) < 0)
	{
		dpos_snprintf(buf, DPOS_PSZ,
			"DevOp[%02d] net_dev_prio_test - prio get failed (ret=%d)\n",
			dev_num, prio_test);
		return dpos_strlen(buf) + 1;
	}
	dpos_snprintf(buf, DPOS_PSZ, "%d\n", prio_test);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_op_net_dev_prio_test_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	int retval=0, prio_test = 0;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "%d", &prio_test) != 1)
		{return ret;}

	if ((retval = drv_dsl_dp_net_dev_prio_test_set(
			dev_num, prio_test)) != 0)
	{
		pr_err("DevOp[%02u] net_dev_prio_test - prio set failed (ret=%d)\n",
			dev_num, retval);
		return ret;
	}

	return size;
}


static ssize_t dev_op_net_dev_prio_stat_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	int retval = 0;
	unsigned int i, dev_num = (unsigned int)MINOR(dev->devt);
	u32 prio_q_map_stat[DSL_DP_PTM_PRIO_Q_NUM];

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if ((retval = drv_dsl_dp_net_dev_prio_stat_get(
			dev_num, DSL_DP_PTM_PRIO_Q_NUM, prio_q_map_stat)) != 0)
	{
		dpos_snprintf(buf, DPOS_PSZ,
			"DevOp[%02d] net_dev_prio_stat - statistics get failed (ret=%d)\n",
			dev_num, retval);
		return dpos_strlen(buf) + 1;
	}

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), "PRIO_STAT: ");
	for (i = 0; i < DSL_DP_PTM_PRIO_Q_NUM; i++)
	{
		dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), " %6d", prio_q_map_stat[i]);
	}
	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), "\n\n");

	return dpos_strlen(buf) + 1;

}

/* -X 0x5C0E8 -c 4 */
static ssize_t dev_op_hd_cnt_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int dev_counter[DSL_DP_ACA_NUM_HD_CNT] = {0, 0, 0, 0};
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevOp Host Descriptor counter get - invalid dev_num")))
		{return dpos_strlen(buf) + 1;}

	if (drv_dsl_dp_device_hd_cnt_get(p_plat_ctx, DSL_DP_ACA_NUM_HD_CNT, dev_counter) != 0)
	{
		dpos_snprintf(buf, DPOS_PSZ, "DevOp Host Descriptor counter get - failed\n");
		return dpos_strlen(buf) + 1;
	}

	dpos_snprintf(buf, DPOS_PSZ, "ACA HD Counter (TXIN|TXOUT|RXIN|RXOUT): \n"
		"\t0x%08X 0x%08X 0x%08X 0x%08X\n",
		dev_counter[DSL_DP_ACA_HD_TXIN_CNT_IDX], dev_counter[DSL_DP_ACA_HD_TXOUT_CNT_IDX],
		dev_counter[DSL_DP_ACA_HD_RXIN_CNT_IDX], dev_counter[DSL_DP_ACA_HD_RXOUT_CNT_IDX]);

	return dpos_strlen(buf) + 1;
}


/* -X 0x5C0D4 -c 5 */
static ssize_t dev_op_act_cnt_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int dev_counter[DSL_DP_ACA_NUM_ACT_CNT] = {0, 0, 0, 0, 0};
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "DevOp Activation counter get - invalid dev_num")))
		{return dpos_strlen(buf) + 1;}

	if (drv_dsl_dp_device_act_cnt_get(p_plat_ctx, DSL_DP_ACA_NUM_ACT_CNT, dev_counter) != 0)
	{
		dpos_snprintf(buf, DPOS_PSZ, "DevOp Activation counter get - failed\n");
		return dpos_strlen(buf) + 1;
	}

	dpos_snprintf(buf, DPOS_PSZ, "ACA ACT Counter (TOTAL|TXIN|TXOUT|RXIN|RXOUT): \n"
		"0x%08X 0x%08X 0x%08X 0x%08X 0x%08X\n",
		dev_counter[DSL_DP_ACA_ACT_TOTAL_CNT_IDX],
		dev_counter[DSL_DP_ACA_ACT_TXIN_CNT_IDX], dev_counter[DSL_DP_ACA_ACT_TXOUT_CNT_IDX],
		dev_counter[DSL_DP_ACA_ACT_RXIN_CNT_IDX], dev_counter[DSL_DP_ACA_ACT_RXOUT_CNT_IDX]);

	return dpos_strlen(buf) + 1;
}


static ssize_t dev_op_pmi_open_close_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	int retval = 0, b_open = 0;
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int line_num = 0;
	ssize_t ret = -EINVAL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (dpos_sscanf(buf, "%u %d", &line_num, &b_open) != 2)
		{return ret;}

	if (b_open)
	{
		if ((retval = drv_dsl_pmi_op_inst_open(line_num)) != 0)
		{
			pr_err("DevOp[%02u] PMI Instance Close <Line[%u]> failed (ret=%d)\n",
				dev_num, line_num, retval);
			return ret;
		}
	}
	else
	{
		if ((retval = drv_dsl_pmi_op_inst_close(line_num)) != 0)
		{
			pr_err("DevOp[%02u] PMI Instance Close <Line[%u]> failed (ret=%d)\n",
				dev_num, line_num, retval);
			return ret;
		}
	}

	return size;
}

static ssize_t dev_op_pmi_msg_send_store(
	struct device *dev, struct device_attribute *attr,
	const char *buf, size_t size)
{
	int retval = 0, wq_exec = 0;
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	unsigned int line_num, msg_op;
	ssize_t ret = -EINVAL;
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_store(
			dev_num, "DevOp pmi msg send")))
		{return dpos_strlen(buf) + 1;}

	if (dpos_sscanf(buf, "%u 0x%x %d", &line_num, &msg_op, &wq_exec) != 3)
	{
		pr_err("Usage: Dev Msg send, Args: <Line> <msg_id (pre-defined, HEX)> <wq_exec>\n");
		return ret;
	}

	if ((retval = dp_drv_fw_msg_send__pmi_cb_from_ctx(
		p_plat_ctx, line_num, msg_op, wq_exec)) != 0)
	{
		pr_err("DevOp[%02u] PMI Dev Msg(0x%04X) Send <Line[%u]> failed (ret=%d)\n",
			dev_num, msg_op, line_num, retval);
		return ret;
	}

	return size;
}

static ssize_t dev_op_atm_pvc_info_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dsl_dp_atm_pvc_s *p_curr_pvc = NULL;
	int i;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "ATM pvc info")))
		{return dpos_strlen(buf) + 1;}

	for (i = 0; i < DSL_DP_ATM_PVC_NUMBER; i++) {
		dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf), "%d. PVC - ", i);

		p_curr_pvc = &p_plat_ctx->atm_ctx.atm_pvc[i];
		if (!p_curr_pvc->p_atm_vcc)
		{
			dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),"not connected\n");
			continue;
		}

		dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"\nATM PVC info\n"
			"  atm_pvc_id=%d, vci=%d, vpi=%d\n"
			"  net_dev name=%s, atm_port=%d, subif_id=%d\n"
			"  mpoa_type=%d, mpoa_mode=%d\n",
			p_curr_pvc->atm_pvc_id, p_curr_pvc->p_atm_vcc->vci, p_curr_pvc->p_atm_vcc->vpi,
			p_curr_pvc->p_net_dev->name, p_curr_pvc->atm_port, p_curr_pvc->subif_id,
			p_curr_pvc->mpoa_type, p_curr_pvc->mpoa_mode);

		dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"\nATM PVC statistics:\n"
			"aal5_rx_pkts=%llu\n"
			"aal5_rx_bytes=%llu\n"
			"aal5_rx_errors=%llu\n"
			"aal5_rx_dropped=%llu\n\n"

			"oam_rx_pkts=%llu\n"
			"oam_rx_bytes=%llu\n"
			"oam_rx_errors=%llu\n"
			"oam_rx_dropped=%llu\n\n"

			"aal5_tx_pkts=%llu\n"
			"aal5_tx_bytes=%llu\n"
			"aal5_tx_errors=%llu\n"
			"aal5_tx_dropped=%llu\n\n"

			"oam_tx_pkts=%llu\n"
			"oam_tx_bytes=%llu\n"
			"oam_tx_errors=%llu\n"
			"oam_tx_dropped=%llu\n\n",
			p_curr_pvc->pvc_atm_stats.aal5_rx_pkts, p_curr_pvc->pvc_atm_stats.aal5_rx_bytes,
			p_curr_pvc->pvc_atm_stats.aal5_rx_errors, p_curr_pvc->pvc_atm_stats.aal5_rx_dropped,
			p_curr_pvc->pvc_atm_stats.oam_rx_pkts, p_curr_pvc->pvc_atm_stats.oam_rx_bytes,
			p_curr_pvc->pvc_atm_stats.oam_rx_errors, p_curr_pvc->pvc_atm_stats.oam_rx_dropped,
			p_curr_pvc->pvc_atm_stats.aal5_tx_pkts, p_curr_pvc->pvc_atm_stats.aal5_tx_bytes,
			p_curr_pvc->pvc_atm_stats.aal5_tx_errors, p_curr_pvc->pvc_atm_stats.aal5_tx_dropped,
			p_curr_pvc->pvc_atm_stats.oam_tx_pkts, p_curr_pvc->pvc_atm_stats.oam_tx_bytes,
			p_curr_pvc->pvc_atm_stats.oam_tx_errors, p_curr_pvc->pvc_atm_stats.oam_tx_dropped);
	}

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_op_atm_port_info_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dsl_dp_atm_port_s *p_atm_port = NULL;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "ATM port info")))
		{return dpos_strlen(buf) + 1;}

	p_atm_port = &p_plat_ctx->atm_ctx.atm_port[DSL_DP_ATM_PORT_NUMBER];

	dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
			"atm_port_id=%d, atm_dev_cfg_state=%d\n"
			"tx_max_cell_rate=%d, tx_used_cell_rate=%d\n",
			p_atm_port->atm_port_id, p_atm_port->atm_dev_cfg_state,
			p_atm_port->tx_max_cell_rate, p_atm_port->tx_used_cell_rate);

	return dpos_strlen(buf) + 1;
}

static ssize_t dev_op_atm_prio_table_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned int dev_num = (unsigned int)MINOR(dev->devt);
	struct dsl_dp_plat_ctx_s *p_plat_ctx = NULL;
	struct dsl_dp_atm_ctx_s *p_atm_ctx = NULL;
	int pvc_idx, i;

	INTEL_SDL_CAPABLE_CHECK(CAP_NET_ADMIN);

	if (!(p_plat_ctx = dev_ctx_check_show(
			buf, dev_num, "ATM priority table")))
		{return dpos_strlen(buf) + 1;}

	p_atm_ctx = &p_plat_ctx->atm_ctx;

	for (pvc_idx = 0; pvc_idx < DSL_DP_ATM_PVC_NUMBER; pvc_idx++)
	{
		if (p_atm_ctx->pvc_tbl & BIT(pvc_idx))
		{
			struct dsl_dp_atm_pvc_s *p_atm_pvc = &p_atm_ctx->atm_pvc[pvc_idx];
			dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
					"PVC(%d:%d): Phy_Qid: ",
					p_atm_pvc->p_atm_vcc->vpi,
					p_atm_pvc->p_atm_vcc->vci);

			for (i = 0; i < DSL_DP_ATM_PVC_NUMBER; i++) {
				if (p_atm_pvc->sw_txq_tbl & BIT(i))
					dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
						"%d ", i);
			}
			dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),"\n    Prio: ");

			for (i = 0; i < DSL_DP_ATM_PVC_NUMBER; i++) {
				dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
						"%d ", i);
			}
			dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),"\n    Qid:  ");
			for (i = 0; i < DSL_DP_ATM_PVC_NUMBER; i++) {
				dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),
#if 0
						(i < 10?"%d ":"%d  "), p_atm_pvc->prio_queue_map[i]);
#else
						"%d ", p_atm_pvc->prio_queue_map[i]);
#endif
			}
			dpos_snprintf(CURR_POS(buf), REMAIN_PSZ(buf),"\n");
		}
	}

	return dpos_strlen(buf) + 1;
}

/** @endcond */


/** \ingroup DRV_DP_SYSFS_GLB @{ */


/** sysfs:dev_op_cfg_state_names - Shows the datapath config state names.
\remarks
   - rd only */
static DEVICE_ATTR(dev_op_cfg_state_names,  S_IRUGO, dev_op_cfg_state_names_show, NULL);

/** sysfs:dev_op_cfg_state - Set/get the datapath config state.
   While startup of the datapath driver, the driver steps through dedicated
   configuration states. A configuration state can be entered by writing to
   this entry.
\remarks
   - rd/wr */
static DEVICE_ATTR(dev_op_cfg_state,  S_IRUGO | S_IWUSR, dev_op_cfg_state_show, dev_op_cfg_state_store);


/** sysfs:dev_op_cfg_state_tc - Set/get the TC mode config state
   This allows to shutdown/startup of TC mode config to do a TC mode switch of the
   datapath driver.

\remarks
   - wr */
static DEVICE_ATTR(dev_op_cfg_state_tc,  S_IRUGO | S_IWUSR, dev_op_cfg_state_tc_show, dev_op_cfg_state_tc_store);

/** sysfs:dev_op_cfg_state_tc - Trigger a TC mode change / show current state
   This allows to trigger TC mode switch of the datapath driver. Therefore the driver steps
   down to the required TC config state, changes the TC mode and goes back to the current
   driver config state.

\remarks
   - rd/wr */
static DEVICE_ATTR(dev_op_cfg_state_tc_switch,  S_IWUSR, NULL, dev_op_cfg_state_tc_switch_store);

/** sysfs:dev_op_cfg_state_fcs - Set/get the FCS mode state
   This allows to toggle FCS switch to configure PMAC FCS of the host platform.

\remarks
   - wr */
static DEVICE_ATTR(dev_op_cfg_state_fcs,  S_IRUGO | S_IWUSR, dev_op_cfg_state_fcs_show, dev_op_cfg_state_fcs_store);

/** sysfs:dev_op_fw_run_state - Shows the FW run status.
   The ACA FW signals his run status via a magic numer (0x25062016).
\remarks
   - rd only */
static DEVICE_ATTR(dev_op_fw_run_state,  S_IRUGO, dev_op_fw_run_state_show, NULL);

/** sysfs:dev_op_aca_dev_start_stop - Allows to start and stop the ACA device.
\remarks
   - rd/wr */
static DEVICE_ATTR(dev_op_aca_dev_start_stop,  S_IRUGO | S_IWUSR, dev_op_aca_dev_start_stop_show, dev_op_aca_dev_start_stop_store);
/** sysfs:dev_op_line_showtime - Set the line showtime status.
\remarks
   - rd/wr
   - There are 2 lines possible (bonding setup)
   - If at least one line is in showtime the net carrier is on */
static DEVICE_ATTR(dev_op_line_showtime,  S_IRUGO | S_IWUSR, dev_op_line_showtime_show, dev_op_line_showtime_store);

static DEVICE_ATTR(dev_op_net_dev_prio,  S_IRUGO | S_IWUSR, dev_op_net_dev_prio_show, dev_op_net_dev_prio_store);
static DEVICE_ATTR(dev_op_net_dev_prio_test,  S_IRUGO | S_IWUSR, dev_op_net_dev_prio_test_show, dev_op_net_dev_prio_test_store);
static DEVICE_ATTR(dev_op_net_dev_prio_stat,  S_IRUGO, dev_op_net_dev_prio_stat_show, NULL);


/** sysfs:dev_op_hd_cnt - Shows the Host descriptor RX/TX counter from the ACA FW.
\remarks
   - rd only */
static DEVICE_ATTR(dev_op_hd_cnt,  S_IRUGO, dev_op_hd_cnt_show, NULL);

/** sysfs:dev_op_act_cnt - Shows the Activation counter from the ACA FW.
\remarks
   - rd only */
static DEVICE_ATTR(dev_op_act_cnt,  S_IRUGO, dev_op_act_cnt_show, NULL);


/** sysfs:dev_op_pmi_open_close - Trigger the open/close of a PMI internal instance
   This allows to open/close a PMI internal instance to send messages.
   (The instance itself would be kept within the PMI driver)

\remarks
   - wr only */
static DEVICE_ATTR(dev_op_pmi_open_close,  S_IWUSR, NULL, dev_op_pmi_open_close_store);

/** sysfs:dev_op_pmi_msg_send - PMI Message send
   This allows to send a DSL FW message via the previous open PMI internal instance.

\remarks
   - wr only */
static DEVICE_ATTR(dev_op_pmi_msg_send,  S_IWUSR, NULL, dev_op_pmi_msg_send_store);

/** sysfs:dev_op_act_cnt - Shows the Activation counter from the ACA FW.
\remarks
   - rd only */
static DEVICE_ATTR(dev_op_atm_pvc_info,  S_IRUGO, dev_op_atm_pvc_info_show, NULL);

/** sysfs:dev_op_act_cnt - Shows the Activation counter from the ACA FW.
\remarks
   - rd only */
static DEVICE_ATTR(dev_op_atm_port_info,  S_IRUGO, dev_op_atm_port_info_show, NULL);

/** sysfs:dev_op_atm_prio_table - Shows ATM priority table.
\remarks
   - rd only */
static DEVICE_ATTR(dev_op_atm_prio_table,  S_IRUGO, dev_op_atm_prio_table_show, NULL);

/**@}*/
/** @cond */

static struct device_attribute *device_attrs_dev_op[] = {
	&dev_attr_dev_op_cfg_state_names,
	&dev_attr_dev_op_cfg_state,
	&dev_attr_dev_op_cfg_state_tc,
	&dev_attr_dev_op_cfg_state_tc_switch,
	&dev_attr_dev_op_cfg_state_fcs,
	&dev_attr_dev_op_fw_run_state,
	&dev_attr_dev_op_aca_dev_start_stop,
	&dev_attr_dev_op_line_showtime,
	&dev_attr_dev_op_net_dev_prio,
	&dev_attr_dev_op_net_dev_prio_test,
	&dev_attr_dev_op_net_dev_prio_stat,
	&dev_attr_dev_op_hd_cnt,
	&dev_attr_dev_op_act_cnt,
	&dev_attr_dev_op_pmi_open_close,
	&dev_attr_dev_op_pmi_msg_send,
	&dev_attr_dev_op_atm_pvc_info,
	&dev_attr_dev_op_atm_port_info,
	&dev_attr_dev_op_atm_prio_table,
	NULL
};


static int sysfs_glb_info_reg(struct device *dev)
{
	int i;

	for (i = 0; device_attrs_glb_info[i]; i++)
		{device_create_file(dev, device_attrs_glb_info[i]);}

	return 0;
}

static int sysfs_glb_info_unreg(struct device *dev)
{
	int i;

	for (i = 0; device_attrs_glb_info[i]; i++)
		{device_remove_file(dev, device_attrs_glb_info[i]);}

	return 0;
}

static int sysfs_glb_cntrl_reg(struct device *dev)
{
	int i;

	for (i = 0; device_attrs_glb_cntrl[i]; i++)
		{device_create_file(dev, device_attrs_glb_cntrl[i]);}

	return 0;
}

static int sysfs_glb_cntrl_unreg(struct device *dev)
{
	int i;

	for (i = 0; device_attrs_glb_cntrl[i]; i++)
		{device_remove_file(dev, device_attrs_glb_cntrl[i]);}

	return 0;
}

static int sysfs_dev_stat_reg(struct device *dev)
{
	int i;

	for (i = 0; device_attrs_dev_stat[i]; i++)
		{device_create_file(dev, device_attrs_dev_stat[i]);}

	return 0;
}

static int sysfs_dev_stat_unreg(struct device *dev)
{
	int i;

	for (i = 0; device_attrs_dev_stat[i]; i++)
		{device_remove_file(dev, device_attrs_dev_stat[i]);}

	return 0;
}

static int sysfs_dev_pmac_cfg_reg(struct device *dev)
{
	int i;

	for (i = 0; device_attrs_pmac_cfg[i]; i++)
		{device_create_file(dev, device_attrs_pmac_cfg[i]);}

	return 0;
}

static int sysfs_dev_pmac_cfg_unreg(struct device *dev)
{
	int i;

	for (i = 0; device_attrs_pmac_cfg[i]; i++)
		{device_remove_file(dev, device_attrs_pmac_cfg[i]);}

	return 0;
}

static int sysfs_dev_op_reg(struct device *dev)
{
	int i;

	for (i = 0; device_attrs_dev_op[i]; i++)
		{device_create_file(dev, device_attrs_dev_op[i]);}

	return 0;
}

static int sysfs_dev_op_unreg(struct device *dev)
{
	int i;

	for (i = 0; device_attrs_dev_op[i]; i++)
		{device_remove_file(dev, device_attrs_dev_op[i]);}

	return 0;
}

/** @endcond */

#endif	/* #if (DRV_DSL_DP_SUPPORT_LINUX_SYS_FS == 1) */


/* ==================================================================
   Global Functions
*/


/** @cond */
int drv_dsl_dp_sysfs_register(struct device *dev)
{
#if (DRV_DSL_DP_SUPPORT_LINUX_SYS_FS == 1)
	int retval = 0;

	if ((retval = sysfs_glb_info_reg(dev)) != 0)
		{return retval;}

	if ((retval = sysfs_glb_cntrl_reg(dev)) != 0)
		{return retval;}

	if ((retval = sysfs_dev_stat_reg(dev)) != 0)
		{return retval;}

	if ((retval = sysfs_dev_pmac_cfg_reg(dev)) != 0)
		{return retval;}

	if ((retval = sysfs_dev_op_reg(dev)) != 0)
		{return retval;}

	return retval;
#else
	return 0;
#endif
}

int drv_dsl_dp_sysfs_unregister(struct device *dev)
{
#if (DRV_DSL_DP_SUPPORT_LINUX_SYS_FS == 1)
	int retval = 0;

	if ((retval = sysfs_glb_info_unreg(dev)) != 0)
		{return retval;}

	if ((retval = sysfs_glb_cntrl_unreg(dev)) != 0)
		{return retval;}

	if ((retval = sysfs_dev_stat_unreg(dev)) != 0)
		{return retval;}

	if ((retval = sysfs_dev_pmac_cfg_unreg(dev)) != 0)
		{return retval;}

	if ((retval = sysfs_dev_op_unreg(dev)) != 0)
		{return retval;}

	return retval;
#else
	return 0;
#endif
}
/** @endcond */

#endif	/* #if defined(LINUX) && defined(__KERNEL__) */

