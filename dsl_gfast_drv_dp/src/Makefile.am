## Process this file with automake to produce Makefile.in

AUTOMAKE_OPTIONS = -Wall -Wno-portability

#         This strip the module and later use abi checks from the kernel build system
INSTALL_PROGRAM = $(MAKE) ARCH=$(KERNEL_ARCH) \
	-C $(KERNEL_BUILD_PATH) O=$(KERNEL_BUILD_PATH) \
	M=$(CURDIR) \
	INSTALL_MOD_PATH=$(DESTDIR) \
	INSTALL_MOD_DIR=kernel/drivers/dsl \
	modules_install

dsl_gfast_drv_dp_sources = \
   drv_dsl_vrx618_dp.c \
   drv_dsl_vrx618_dp_atm.c \
   drv_dsl_vrx618_dp_fw_cfg.c \
   drv_dsl_vrx618_dp_aca_fw.c \
   drv_dsl_vrx618_dp_aca.c \
   drv_dsl_vrx618_dp_linux.c \
   drv_dsl_vrx618_dp_linux_sysfs.c

dsl_gfast_drv_dp_headers = \
   drv_dsl_vrx618_dp_config.h \
   drv_dsl_vrx618_dp_osmap.h \
   drv_dsl_vrx618_dp_sys_info.h \
   drv_dsl_vrx618_dp.h \
   drv_dsl_vrx618_dp_aca_fw.h \
   drv_dsl_vrx618_dp_aca_fw_if.h \
   drv_dsl_vrx618_dp_aca_defines.h \
   drv_dsl_vrx618_dp_reg_defines.h \
   drv_dsl_vrx618_dp_aca.h \
   drv_dsl_vrx618_dp_atm.h \
   drv_dsl_vrx618_dp_fw_cfg.h \
   drv_dsl_vrx618_dp_fw_msg_include.h \
   drv_dsl_vrx618_dp_linux_sysfs.h

dsl_gfast_drv_dp_fw_headers = \
   fw_include/lib_dsl_orion_msg_hmh_host_messages_types_px.h \
   fw_include/lib_dsl_orion_msg_hmh_host_messages.h \
   fw_include/lib_dsl_orion_msg_hmh_host_messages_defines.h \
   fw_include/lib_dsl_orion_msg_hmh_host_messages_defines_p0.h \
   fw_include/lib_dsl_orion_msg_hmh_host_messages_error.h \
   fw_include/lib_dsl_orion_msg_cnth_host_messages_defines.h \
   fw_include/lib_dsl_orion_msg_ipd_host_messages_defines.h \
   fw_include/lib_dsl_orion_msg_ipd_host_messages_defines_p0.h \
   fw_include/lib_dsl_orion_msg_mtk_host_messages_defines_px.h \
   fw_include/lib_dsl_orion_msg_ipd_host_messages_p0.h

dsl_gfast_drv_dp_includes = \
   include/drv_dsl_vrx618_dp_if.h \
   include/drv_dsl_vrx618_dp_linux.h

dsl_gfast_drv_drr_sources = \
   drr/drv_dsl_vrx618_drr.c \
   drr/drv_dsl_vrx618_drr_idc.c \
   drr/drv_dsl_vrx618_drr_qfl.c \
   drr/drv_dsl_vrx618_drr_linux_proc.c \
   drr/drv_dsl_vrx618_drr_linux_sysfs.c \
   drr/drv_dsl_vrx618_drr_stat.c

dsl_gfast_drv_drr_headers = \
   drr/drv_dsl_vrx618_drr.h \
   drr/drv_dsl_vrx618_drr_qfl.h \
   drr/drv_dsl_vrx618_drr_stat.h

dsl_gfast_drv_drr_includes = \
   include/drv_dsl_vrx618_drr_if.h \
   include/drv_dsl_vrx618_drr_idc_if.h \
   include/drv_dsl_vrx618_drr_sysfs_if.h \
   include/drv_dsl_vrx618_drr_callback_if.h

EXTRA_DIST = \
   $(dsl_gfast_drv_dp_sources) \
   $(dsl_gfast_drv_dp_headers) \
   $(dsl_gfast_drv_dp_fw_headers) \
   $(dsl_gfast_drv_dp_includes) \
   $(dsl_gfast_drv_drr_sources) \
   $(dsl_gfast_drv_drr_headers) \
   $(dsl_gfast_drv_drr_includes)

if INCLUDE_LINUX_KERNEL

bin_PROGRAMS = dsl_gfast_drv_dp.ko
AM_CFLAGS= -DLINUX -DVRX618_DEVEL_OFF

dsl_gfast_drv_dp_compile_flags = -DDSL_DP_OPTIONS \
	-fno-strict-overflow -fno-delete-null-pointer-checks -fwrapv

if DSL_GFAST_SUPPORT_DRR_FEATURE
   dsl_gfast_drv_dp_compile_flags += -DSUPPORT_DRR_FEATURE=1

if DSL_GFAST_SUPPORT_DRR_DCDP_API
   dsl_gfast_drv_dp_compile_flags += -DSUPPORT_DRR_DCDP_API=1
endif

if DSL_GFAST_SUPPORT_DRR_IDC_FEATURE
   dsl_gfast_drv_dp_compile_flags += -DSUPPORT_DRR_IDC_FEATURE=1
endif

endif DSL_GFAST_SUPPORT_DRR_FEATURE

if DSL_DP_ENABLE_TC_ATM_SET
dsl_gfast_drv_dp_compile_flags += -DDRV_DSL_DP_SUPPORT_ATM=$(DSL_DP_ENABLE_TC_ATM)
endif

if DSL_DP_DRV_UGW_VERSION_SET
dsl_gfast_drv_dp_compile_flags += \
	-DDSL_DP_IFACE_UGW_VERS=$(DSL_DP_DRV_UGW_VERSION)
endif

endif INCLUDE_LINUX_KERNEL

include_HEADERS = \
   $(dsl_gfast_drv_dp_includes)

if DSL_GFAST_SUPPORT_DRR_FEATURE

include_HEADERS += \
   $(dsl_gfast_drv_drr_includes)

endif


if INCLUDE_LINUX_KERNEL

clean-generic:
	@echo "Cleanup Linux kernel object build"
	@- find . -name ".*.cmd" | xargs rm -f
	@- find . -name "*.o" | xargs rm -f
	@- rm -f Module.symvers Kbuild
	@- rm -rf .tmp_versions *.mod.c *.order

dsl_gfast_drv_dp_ko_SOURCES = ../ChangeLog

if DSL_GFAST_SUPPORT_DRR_FEATURE

dsl_gfast_drv_dp_sources += \
   $(dsl_gfast_drv_drr_sources)

endif

dsl_gfast_drv_dp_ko_OBJS = "$(subst .c,.o,$(filter %.c,$(dsl_gfast_drv_dp_sources)))"
dsl_gfast_drv_dp.ko$(EXEEXT): $(dsl_gfast_drv_dp_sources)
	@echo "dsl_gfast_drv_dp: Making Linux kernel object"
	@if test ! -e drv_dsl_vrx618_dp_linux.c ; then \
		echo "copy source files (as links only!)"; \
		for f in $(filter %.c,$(dsl_gfast_drv_dp_sources)); do \
			mkdir -p $(PWD)/`dirname $$f`/ ; \
			cp -sf $(addprefix @abs_srcdir@/,$$f) $(PWD)/`dirname $$f`/ ; \
		done \
	fi
	@echo "# dsl_gfast_drv_dp: Generated to build Linux kernel object" > $(PWD)/Kbuild
	@echo "obj-m := $(subst .ko,.o,$@)"			>> $(PWD)/Kbuild
	@echo "$(subst .ko,,$@)-y := $(dsl_gfast_drv_dp_ko_OBJS)"	>> $(PWD)/Kbuild
	@echo "EXTRA_CFLAGS := $(AM_CFLAGS) $(dsl_gfast_drv_dp_compile_flags) -DHAVE_CONFIG_H -I@abs_srcdir@ -I@abs_top_srcdir@/src -I@abs_top_srcdir@/src/include -I@abs_top_srcdir@/src/fw_include @DRIVER_INCLUDE_PATH@" >> $(PWD)/Kbuild

	$(MAKE) CONFIG_DEBUG_SECTION_MISMATCH=y ARCH=@KERNEL_ARCH@ -C @KERNEL_BUILD_PATH@ O=@KERNEL_BUILD_PATH@ M=$(PWD) modules

endif INCLUDE_LINUX_KERNEL

