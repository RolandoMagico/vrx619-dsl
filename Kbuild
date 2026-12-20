# SPDX-License-Identifier: GPL-2.0-only OR BSD-2-Clause
#
# VRX618/VRX619 DSL drivers
#
# The drivers use the OS abstraction library lib_ifxos, IFXOS_INCLUDE has to
# point to its header files.

obj-m += dsl_gfast_drv_vrx618_ep.o
obj-m += dsl_gfast_drv_pmi.o
obj-m += dsl_gfast_drv_dp.o

ep := dsl_gfast_drv_vrx618_ep/src
pmi := dsl_gfast_drv_pmi/src
dp := dsl_gfast_drv_dp/src

dsl_gfast_drv_vrx618_ep-y := \
	$(ep)/drv_vrx618_ep_linux.o \
	$(ep)/drv_vrx618_ep_aca.o

dsl_gfast_drv_pmi-y := \
	$(pmi)/drv_dsl_pmi_common.o \
	$(pmi)/drv_dsl_pmi_builtin_test.o \
	$(pmi)/drv_dsl_pmi_ioctl_fct.o \
	$(pmi)/drv_dsl_pmi_dev_access_pcie.o \
	$(pmi)/drv_dsl_pmi_fw_dbg_buf.o \
	$(pmi)/drv_dsl_pmi_fw_dl.o \
	$(pmi)/drv_dsl_pmi_dbg_streams.o \
	$(pmi)/drv_dsl_pmi_evt_ins.o \
	$(pmi)/drv_dsl_pmi_tfw.o \
	$(pmi)/drv_dsl_pmi_error_str.o \
	$(pmi)/drv_dsl_pmi_linux.o \
	$(pmi)/drv_dsl_pmi_linux_sysfs.o

dsl_gfast_drv_dp-y := \
	$(dp)/drv_dsl_vrx618_dp.o \
	$(dp)/drv_dsl_vrx618_dp_swp.o \
	$(dp)/drv_dsl_vrx618_dp_aca.o \
	$(dp)/drv_dsl_vrx618_dp_aca_fw.o \
	$(dp)/drv_dsl_vrx618_dp_fw_cfg.o \
	$(dp)/drv_dsl_vrx618_dp_atm.o \
	$(dp)/drv_dsl_vrx618_dp_linux.o \
	$(dp)/drv_dsl_vrx618_dp_linux_sysfs.o

ccflags-y := \
	-DLINUX \
	-fno-strict-overflow -fno-delete-null-pointer-checks -fwrapv \
	-I$(src)/$(ep) \
	-I$(src)/$(ep)/include \
	-I$(src)/$(pmi) \
	-I$(src)/$(pmi)/include \
	-I$(src)/$(pmi)/fw_include \
	-I$(src)/$(dp) \
	-I$(src)/$(dp)/include \
	-I$(src)/$(dp)/fw_include \
	-I$(IFXOS_INCLUDE) \
	-DDSL_PMI_HAVE_PCIE_MODE=1 \
	-DDSL_PMI_SUPPORT_LINUX_PLATFORM_DRV=1 \
	-DDSL_PMI_SUPPORT_DP_ACCESS=1 \
	-DDSL_PMI_SUPPORT_ERROR_STR=1 \
	-DDEBUG_PRINT
