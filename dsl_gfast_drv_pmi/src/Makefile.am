## Process this file with automake to produce Makefile.in

AUTOMAKE_OPTIONS = -Wall -Wno-portability


# PMI Device Driver - Common Include files
dsl_gfast_drv_pmi_interface_headers = \
	include/drv_dsl_pmi_interface.h\
	include/drv_dsl_pmi_ioctl.h\
	include/drv_dsl_pmi_error.h\
	include/dsl_pmi_msg_defines.h\
	include/drv_dsl_pmi_user_config.h\
	include/drv_dsl_pmi_linux.h\
	include/drv_dsl_pmi_linux_spi.h\
	include/drv_dsl_pmi_devio.h\
	include/drv_dsl_pmi_vxworks.h

# PMI Device Driver - Common Include files
dsl_gfast_drv_pmi_headers = \
	fw_include/pswh_host_messages.h\
	fw_include/hmh_host_messages_types.h\
	drv_dsl_pmi_osmap.h\
	drv_dsl_pmi_config.h\
	drv_dsl_pmi_debug.h\
	drv_dsl_pmi_api.h\
	drv_dsl_pmi_ioctl_fct.h\
	drv_dsl_pmi_fw_dbg_buf.h\
	drv_dsl_pmi_fw_dbg_buf_api.h\
	drv_dsl_pmi_fw_dl.h\
	drv_dsl_pmi_fw_flash.h\
	drv_dsl_pmi_fw_include.h\
	drv_dsl_pmi_builtin_test.h\
	drv_dsl_pmi_reg_defines.h\
	drv_dsl_pmi_dev_access.h\
	drv_dsl_pmi_statistics.h\
	drv_dsl_pmi_fw_defines.h\
	drv_dsl_pmi_spi_prot.h\
	drv_dsl_pmi_dbg_streams.h\
	drv_dsl_pmi_dbg_streams_api.h\
	drv_dsl_pmi_evt_ins.h\
	drv_dsl_pmi_evt_ins_api.h\
	drv_dsl_pmi_tfw.h\
	drv_dsl_pmi_tfw_api.h\
	drv_dsl_pmi_linux_sysfs.h

# drv_dsl_pmi_download.h


# PMI Device Driver - Common files
dsl_gfast_drv_pmi_sources = \
	drv_dsl_pmi_common.c\
	drv_dsl_pmi_builtin_test.c\
	drv_dsl_pmi_ioctl_fct.c\
	drv_dsl_pmi_dev_access_pcie.c\
	drv_dsl_pmi_dev_access_spi.c\
	drv_dsl_pmi_fw_dbg_buf.c\
	drv_dsl_pmi_fw_dl.c\
	drv_dsl_pmi_spi_prot.c\
	drv_dsl_pmi_fw_flash.c\
	drv_dsl_pmi_dbg_streams.c\
	drv_dsl_pmi_evt_ins.c\
	drv_dsl_pmi_tfw.c\
	drv_dsl_pmi_error_str.c

dsl_gfast_drv_pmi_sources_kernel = \
	$(dsl_gfast_drv_pmi_sources) \
	drv_dsl_pmi_linux.c\
	drv_dsl_pmi_linux_spi.c\
	drv_dsl_pmi_linux_sysfs.c

dsl_gfast_drv_pmi_sources_devio = \
	drv_dsl_pmi_devio.c

EXTRA_DIST = \
	$(dsl_gfast_drv_pmi_sources_kernel) \
	$(dsl_gfast_drv_pmi_sources_devio) \
	$(dsl_gfast_drv_pmi_headers) \
	$(dsl_gfast_drv_pmi_interface_headers)

include_HEADERS = \
	$(dsl_gfast_drv_pmi_interface_headers)


dsl_gfast_drv_pmi_compile_flags = \
	$(PMI_DRV_TARGET_OPTIONS)\
	-DMODULE \
	-DEXPORT_SYMTAB \
	-fno-strict-overflow -fno-delete-null-pointer-checks -fwrapv

if PMI_SUPPORT_FW_DBG_BUF_SET
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_FW_DBG_BUF=1
endif

if PMI_SUPPORT_DBG_STREAMS_SET
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_DBG_STREAMS=1
endif

if PMI_SUPPORT_TFW_SET
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_TFW=1
endif

if PMI_SUPPORT_INST_TRACE
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_INST_TRACE=1
endif

if PMI_SUPPORT_INST_TRACE_EXT
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_INST_TRACE_EXT=1
endif

if PMI_SUPPORT_EVT_INSERT_SET
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_EVT_INSERT=1
endif

if PMI_SUPPORT_DRV_STATISTIC_SET
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_STATISTICS=1
endif

if PMI_SUPPORT_DP_ACCESS_SET
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_DP_ACCESS=1
endif

if PMI_SUPPORT_DRR_ACCESS_SET
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_DRR_ACCESS=1
endif

if PMI_SUPPORT_THERMAL_SET
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_THERMAL=1
endif

if PMI_SUPPORT_ERROR_STR_SET
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_ERROR_STR=1
endif

if PMI_SUPPORT_LNX_PLATFORM_DRV_SET
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_LINUX_PLATFORM_DRV=1
else
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_LINUX_PLATFORM_DRV=0
endif

if PMI_SUPPORT_FLASH_ACCESS_SET
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_FLASH_PROGRAMMING=1
else
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_FLASH_PROGRAMMING=0
endif

if PMI_SUPPORT_MEMORY_PROTECTION
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_MEMORY_PROTECTION=1
else
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_MEMORY_PROTECTION=0
endif

if PMI_EMULATION_SET
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_EMULATION=1
endif

if PMI_SIMULATION_SET
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SIMULATION=1 -DDSL_PMI_SW_SIMULATION=1
endif

# There a 4 boot modes (pinstrap)
# 0: PCIe: device is coming up in PCIe mode
# 1: FLASH: booting from flash
# 2: SPI_ booting via SPI interface
# 3: Bonding: booting via master (PCIe mode)
if ENABLE_DEV_BOOT_CONFIG_PCIE
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_HAVE_PCIE_MODE=1
endif

if ENABLE_DEV_BOOT_CONFIG_FLASH
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_HAVE_FLASH_MODE=1
endif

if ENABLE_DEV_BOOT_CONFIG_SPI
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_HAVE_SPI_MODE=1

# access the device via low level SPI Linux driver or via USB FTDI module
if ENABLE_SPI_ACCESS_DIRECT
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_SPI_ACCESS_DIRECT=1
endif
if ENABLE_SPI_ACCESS_FTDI
dsl_gfast_drv_pmi_compile_flags += -DDSL_PMI_SUPPORT_SPI_ACCESS_FTDI=1
endif

endif ENABLE_DEV_BOOT_CONFIG_SPI


if INCLUDE_LINUX_KERNEL
bin_PROGRAMS = dsl_gfast_drv_pmi.ko
AM_CFLAGS = -DLINUX

else !INCLUDE_LINUX_KERNEL

dsl_gfast_drv_pmi_compile_flags += -DIFXOS_USE_DEV_IO=1

if ENABLE_DEBUG
dsl_gfast_drv_pmi_compile_flags += -O1 -g
else
dsl_gfast_drv_pmi_compile_flags += -O1
endif

AM_CFLAGS= -DLINUX -Wall -Wno-unused-parameter -Wno-unused-variable -Os -ffunction-sections -fdata-sections -funit-at-a-time
lib_LIBRARIES = libdsl_gfast_drv_pmi.a
libdsl_gfast_drv_pmi_a_SOURCES = \
	$(dsl_gfast_drv_pmi_sources) \
	$(dsl_gfast_drv_pmi_sources_devio) \
	$(dsl_gfast_drv_pmi_headers) \
	$(dsl_gfast_drv_pmi_interface_headers)

libdsl_gfast_drv_pmi_a_CFLAGS = \
	$(AM_CFLAGS) \
	-I@srcdir@ \
	-I@srcdir@/include \
	-I@srcdir@/fw_include \
	@IFXOS_INCLUDE_PATH@ \
	@DRIVER_INCLUDE_PATH@ \
	$(dsl_gfast_drv_pmi_compile_flags)

endif !INCLUDE_LINUX_KERNEL

if ADD_DRV_CFLAGS_SET
AM_CFLAGS += $(ADD_DRV_CFLAGS_SET)
endif

if INCLUDE_LINUX_KERNEL

clean-generic:
	@echo "Cleanup Linux kernel object build"
	@- find . -name ".*.cmd" | xargs rm -f
	@- find . -name "*.o" | xargs rm -f
	@- rm -f Module.symvers Kbuild
	@- rm -rf .tmp_versions *.mod.c *.order

dsl_gfast_drv_pmi_ko_SOURCES = ../ChangeLog

dsl_gfast_drv_pmi_ko_OBJS = "$(subst .c,.o,$(filter %.c,$(dsl_gfast_drv_pmi_sources_kernel)))"
dsl_gfast_drv_pmi.ko$(EXEEXT): $(dsl_gfast_drv_pmi_sources_kernel)
	@echo "dsl_gfast_drv_pmi: Making Linux kernel object"
	@if test ! -e drv_dsl_pmi_linux.c ; then \
		echo "copy source files (as links only!)"; \
		for f in $(filter %.c,$(dsl_gfast_drv_pmi_sources_kernel)); do \
			mkdir -p $(PWD)/`dirname $$f`/ ; \
			cp -sf $(addprefix @abs_srcdir@/,$$f) $(PWD)/`dirname $$f`/ ; \
		done \
	fi
	@echo "# dsl_gfast_drv_pmi: Generated to build Linux kernel object" > $(PWD)/Kbuild
	@echo "obj-m := $(subst .ko,.o,$@)"			>> $(PWD)/Kbuild
	@echo "$(subst .ko,,$@)-y := $(dsl_gfast_drv_pmi_ko_OBJS)"	>> $(PWD)/Kbuild
	@echo "EXTRA_CFLAGS := $(AM_CFLAGS) $(dsl_gfast_drv_pmi_compile_flags) -DHAVE_CONFIG_H -I@abs_srcdir@  -I@abs_top_srcdir@/src -I@abs_top_srcdir@/src/include -I@abs_top_srcdir@/src/fw_include @IFXOS_INCLUDE_PATH@ @DRIVER_INCLUDE_PATH@" >> $(PWD)/Kbuild

	$(MAKE) CONFIG_DEBUG_SECTION_MISMATCH=y ARCH=@KERNEL_ARCH@ -C @KERNEL_BUILD_PATH@ O=@KERNEL_BUILD_PATH@ M=$(PWD) modules

endif INCLUDE_LINUX_KERNEL

install-exec-hook: $(bin_PROGRAMS)
	@for p in $(bin_PROGRAMS); do \
	   $(STRIP) --strip-debug $(DESTDIR)$(bindir)/$$p; \
		echo "  $(STRIP) --strip-debug $(DESTDIR)$(bindir)/$$p"; \
	done
