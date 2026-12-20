dnl Process this file with autoconf to produce a configure script.

AC_REVISION($Revision: 1.10 $)
AC_INIT([VRX618 Phy Management Interface Driver],[1.4.5],[],[dsl_gfast_drv_pmi])
AC_CONFIG_MACRO_DIR([m4])
AC_CONFIG_AUX_DIR([pmi_aux])

AC_CONFIG_SRCDIR(src/Makefile.am)
AM_INIT_AUTOMAKE([-Wno-portability tar-pax])
CONFIGURE_OPTIONS="$ac_configure_args"
AC_SUBST(CONFIGURE_OPTIONS)

# Checks for programs.
AC_PROG_CC
AC_PROG_CXX
AM_PROG_CC_C_O
AC_PROG_INSTALL
AC_PROG_LN_S
AM_PROG_INSTALL_STRIP
LT_INIT

dnl Select OS
AM_CONDITIONAL(ENABLE_LINUX, true)
AM_CONDITIONAL(ENABLE_ECOS, false)
AM_CONDITIONAL(ENABLE_GENERIC, false)
AM_CONDITIONAL(ENABLE_LINT, false)
AM_CONDITIONAL(ENABLE_ALL_STATIC, false)

PMI_DRV_TARGET_OPTIONS=-DPMI_OPTIONS

if 0; then
AC_CHECK_HEADERS([safe_lib.h],
                 [safec_path=yes; AC_MSG_NOTICE([SAFE C library detected]); break;],
                 [AC_MSG_NOTICE([SAFE C library not available])],
                 [])
fi

dnl enable linux kernel support
AC_ARG_ENABLE(linux-kernel,
	AS_HELP_STRING(--enable-linux-kernel,Enable support for linux kernel),
	[
	if test -z "$ARCH" ; then
		[ARCH=`$CC -dumpmachine | sed -e s'/-.*//' \
		-e 's/i[3-9]86/i386/' \
		-e 's/mipsel/mips/' \
		-e 's/powerpc/ppc/' \
		-e 's/sh[234]/sh/' \
		`]
	fi
	if test -n "$ARCH" ; then
		echo "Set the kernel architecture to $ARCH"
		AC_SUBST([KERNEL_ARCH],[$ARCH])
	else
		AC_MSG_ERROR([Kernel architecture not set!])
	fi

	if test "$enableval" = yes; then
		echo Enable Linux Kernel compile
		AM_CONDITIONAL(INCLUDE_LINUX_KERNEL, true)
	else
		echo Disable Linux Kernel compile
		AM_CONDITIONAL(INCLUDE_LINUX_KERNEL, false)
	fi
	],
	[
	echo Disable Linux Kernel compile
	AM_CONDITIONAL(INCLUDE_LINUX_KERNEL, false)
	]
)

dnl Set kernel build path
AC_ARG_ENABLE(kernelbuild,
	AS_HELP_STRING(--enable-kernelbuild=x,Set the target kernel build path (only for kernel 2.6.x)),
	[
		if test -e $enableval/include/linux/autoconf.h -o -e $enableval/include/generated/autoconf.h; then
		AC_SUBST([KERNEL_BUILD_PATH],[$enableval])
		else
		AC_MSG_ERROR([The kernel build directory is not valid or not configured!])
		fi
	],
	[
		if test -z $KERNEL_BUILD_PATH; then
		# assume kernel was build in source dir...
		AC_SUBST([KERNEL_BUILD_PATH],[$KERNEL_INCL_PATH/..])
		fi
	]
)

dnl Enable the eCos operating system, disable Linux
AC_ARG_ENABLE(ecos,
	AS_HELP_STRING(
		[--enable-ecos],
		[Enable eCos]
	),
	[
		if test "$enableval" = yes; then
			echo Enable eCos operating system
			AM_CONDITIONAL(ENABLE_ECOS, true)
			AM_CONDITIONAL(ENABLE_GENERIC, false)
			AM_CONDITIONAL(ENABLE_LINUX, false)
		fi
	]
)

dnl Enable the generic operating system
AC_ARG_ENABLE(generic,
	AS_HELP_STRING(
		[--enable-generic],
		[Enable generic OS]
	),
	[
		if test "$enableval" = yes; then
			echo Enable generic operating system
			AM_CONDITIONAL(ENABLE_ECOS, false)
			AM_CONDITIONAL(ENABLE_GENERIC, true)
			AM_CONDITIONAL(ENABLE_LINUX, false)
		fi
	]
)

AC_ARG_ENABLE(lint,
	AS_HELP_STRING(
		[--enable-lint],[enable automatic checks with (Flexe)Lint.]
	),
	[
		if test "$enableval" = yes; then
			AM_CONDITIONAL(ENABLE_LINT, true)
			AC_SUBST([ENABLE_LINT],[yes])
		else
			AM_CONDITIONAL(ENABLE_LINT, false)
			AC_SUBST([ENABLE_LINT],[no])
		fi
	],
	[
		AM_CONDITIONAL(ENABLE_LINT, false)
		AC_SUBST([ENABLE_LINT],[no])
	]
)

dnl set libifxos.a library path
DEFAULT_IFXOS_LIBRARY_PATH='.'
AC_ARG_ENABLE(ifxos-library,
	AS_HELP_STRING(
		[--enable-ifxos-library=-L/path/to/your/lib_ifxos/src] ,
		[Set the lib_ifxos library path. In this location the libifxos.a should be found]
	),
	[
	 if test -n "$enableval"; then
		 echo Set the libifxos.a library path to $enableval
		 AC_SUBST([IFXOS_LIBRARY_PATH],[$enableval])
	 else
		 echo Set the lib_board_config library path $DEFAULT_IFXOS_LIBRARY_PATH
		 AC_SUBST([IFXOS_LIBRARY_PATH],[$DEFAULT_IFXOS_LIBRARY_PATH])
	 fi
	],
	[
		echo Set the libifxos.a library path $DEFAULT_IFXOS_LIBRARY_PATH
		AC_SUBST([IFXOS_LIBRARY_PATH],[$DEFAULT_IFXOS_LIBRARY_PATH])
	]
)

dnl set lib_ifxos include path
DEFAULT_IFXOS_INCLUDE_PATH='./lib_ifxos/src/include'
AC_ARG_ENABLE(ifxos-include,
	AC_HELP_STRING(
		[--enable-ifxos-include=-I/path/to/your/lib_ifxos/src/include],
		[Set the lib_ifxos include path.]
	),
	[
	 if test -n "$enableval"; then
		 echo Set the lib_ifxos include path $enableval
		 AC_SUBST([IFXOS_INCLUDE_PATH],[$enableval])
	 else
		 echo -e Set the default lib_ifxos include path $DEFAULT_IFXOS_INCLUDE_PATH
		 AC_SUBST([IFXOS_INCLUDE_PATH],[$DEFAULT_IFXOS_INCLUDE_PATH])
	 fi
	],
	[
		echo -e Set the default lib_ifxos include path $DEFAULT_IFXOS_INCLUDE_PATH
		AC_SUBST([IFXOS_INCLUDE_PATH],[$DEFAULT_IFXOS_INCLUDE_PATH])
	]
)

dnl set system SAFE C include path
DEFAULT_SAFEC_INCL_PATH=''
AC_ARG_ENABLE(safec-include,
	AS_HELP_STRING(
		[--enable-safec-include= -I/path/to/your/SEFEC/include],[Set the SAFE C include path]
	),
	[
	if test -n "$enableval"; then
		echo Set the SAFE C include path to $enableval
		AC_SUBST([SAFEC_INCL_PATH],[$enableval])
	else
		echo Set the SAFE C include path to $DEFAULT_SAFEC_INCL_PATH
		AC_SUBST([SAFEC_INCL_PATH],[$DEFAULT_SAFEC_INCL_PATH])
	fi
	],
	[
		echo Set the SAFE C include path to $DEFAULT_SAFEC_INCL_PATH
		AC_SUBST([SAFEC_INCL_PATH],[$DEFAULT_SAFEC_INCL_PATH])
	]
)

dnl set driver include path
DEFAULT_DRIVER_INCLUDE_PATH=''
AC_ARG_ENABLE(driver-include,
	AS_HELP_STRING([--enable-driver-include=-I/path/to/your/driver/include],[set the driver include path]),
	[
	if test -n "$enableval"; then
		echo Set the driver include path to $enableval
		AC_SUBST([DRIVER_INCLUDE_PATH],[$enableval])

	else
		echo Set the driver include path to $DEFAULT_DRIVER_INCLUDE_PATH
		AC_SUBST([DRIVER_INCLUDE_PATH],[$DEFAULT_DRIVER_INCLUDE_PATH])
	fi
	],
	[
		echo Set the driver include path to $DEFAULT_DRIVER_INCLUDE_PATH
		AC_SUBST([DRIVER_INCLUDE_PATH],[$DEFAULT_DRIVER_INCLUDE_PATH])
	]
)

dnl Build the applications as static
AC_ARG_ENABLE(all-static,
	AS_HELP_STRING(
		[--enable-all-static],
		[Build the applications as static]
	),
	[
		case $enableval in
		0|no|NO)
			AM_CONDITIONAL(ENABLE_ALL_STATIC, false)
			AC_SUBST([ENABLE_ALL_STATIC],[no])
			;;
		1|yes|YES)
			AM_CONDITIONAL(ENABLE_ALL_STATIC, true)
			AC_SUBST([ENABLE_ALL_STATIC],[yes])
			;;
		*)
			AM_CONDITIONAL(ENABLE_ALL_STATIC, false)
			AC_SUBST([ENABLE_ALL_STATIC],[no])
			;;
		esac
	],
	[
		AM_CONDITIONAL(ENABLE_ALL_STATIC, false)
		AC_SUBST([ENABLE_ALL_STATIC],[no])
	]
)

dnl Selects the device boot cfg PCIe
AM_CONDITIONAL(ENABLE_DEV_BOOT_CONFIG_PCIE, false)
AC_ARG_ENABLE(dev-boot-config-pcie,
	AS_HELP_STRING(
		[--enable-dev-boot-config-pcie=x],
		[Selects the device boot cfg PCIe]
	),
	[
		case $enableval in
		0|no|NO)
			AM_CONDITIONAL(ENABLE_DEV_BOOT_CONFIG_PCIE, false)
			AC_SUBST([ENABLE_DEV_BOOT_CONFIG_PCIE],[no])
			;;
		1|yes|YES)
			AM_CONDITIONAL(ENABLE_DEV_BOOT_CONFIG_PCIE, true)
			AC_SUBST([ENABLE_DEV_BOOT_CONFIG_PCIE],[yes])
			;;
		*)
			;;
		esac
	]
)

dnl Selects the device boot cfg FLASH
AM_CONDITIONAL(ENABLE_DEV_BOOT_CONFIG_FLASH, false)
AC_ARG_ENABLE(dev-boot-config-flash,
	AS_HELP_STRING(
		[--enable-dev-boot-config-flash=x],
		[Selects the device boot cfg FLASH]
	),
	[
		case $enableval in
		0|no|NO)
			AM_CONDITIONAL(ENABLE_DEV_BOOT_CONFIG_FLASH, false)
			AC_SUBST([ENABLE_DEV_BOOT_CONFIG_FLASH],[no])
			;;
		1|yes|YES)
			AM_CONDITIONAL(ENABLE_DEV_BOOT_CONFIG_FLASH, true)
			AC_SUBST([ENABLE_DEV_BOOT_CONFIG_FLASH],[yes])
			;;
		*)
			;;
		esac
	]
)

dnl Selects the device boot cfg SPI
AM_CONDITIONAL(ENABLE_DEV_BOOT_CONFIG_SPI, false)
AC_ARG_ENABLE(dev-boot-config-spi,
	AS_HELP_STRING(
		[--enable-dev-boot-config-spi=x],
		[Selects the device boot cfg SPI]
	),
	[
		case $enableval in
		0|no|NO)
			AM_CONDITIONAL(ENABLE_DEV_BOOT_CONFIG_SPI, false)
			AC_SUBST([ENABLE_DEV_BOOT_CONFIG_SPI],[no])
			;;
		1|yes|YES)
			AM_CONDITIONAL(ENABLE_DEV_BOOT_CONFIG_SPI, true)
			AC_SUBST([ENABLE_DEV_BOOT_CONFIG_SPI],[yes])
			;;
		*)
			;;
		esac
	]
)

dnl Select SPI Device Access - Direct (via SPI device)
AM_CONDITIONAL(ENABLE_SPI_ACCESS_DIRECT, false)
AC_ARG_ENABLE(spi-dev_access-direct,
	AS_HELP_STRING(
		[--enable-spi-dev_access-direct=x],
		[Select SPI Device Access - Direct (via SPI device)]
	),
	[
		case $enableval in
		0|no|NO)
			AM_CONDITIONAL(ENABLE_SPI_ACCESS_DIRECT, false)
			AC_SUBST([ENABLE_SPI_ACCESS_DIRECT],[no])
			;;
		1|yes|YES)
			AM_CONDITIONAL(ENABLE_SPI_ACCESS_DIRECT, true)
			AC_SUBST([ENABLE_SPI_ACCESS_DIRECT],[yes])
			;;
		*)
			;;
		esac
	]
)

dnl Select SPI Device Access - FTDI (via USB - FTDI)
AM_CONDITIONAL(ENABLE_SPI_ACCESS_FTDI, false)
AC_ARG_ENABLE(spi-dev_access-ftdi,
	AS_HELP_STRING(
		[--enable-spi-dev_access-ftdi=x],
		[Select SPI Device Access - FTDI (via USB - FTDI)]
	),
	[
		case $enableval in
		0|no|NO)
			AM_CONDITIONAL(ENABLE_SPI_ACCESS_FTDI, false)
			AC_SUBST([ENABLE_SPI_ACCESS_FTDI],[no])
			;;
		1|yes|YES)
			AM_CONDITIONAL(ENABLE_SPI_ACCESS_FTDI, true)
			AC_SUBST([ENABLE_SPI_ACCESS_FTDI],[yes])
			;;
		*)
			;;
		esac
	]
)


dnl Enable debugging mode
AC_ARG_ENABLE(debug-print,
	AS_HELP_STRING(
		[--enable-debug-print],
		[Enable debug output messages]
	),
	[
		echo Set Enable debug output messages = $enableval
		case $enableval in
		0|no)
			PMI_DRV_TARGET_OPTIONS="$PMI_DRV_TARGET_OPTIONS -DDEBUG_PRINT_NO"
			;;
		1|yes)
			PMI_DRV_TARGET_OPTIONS="$PMI_DRV_TARGET_OPTIONS -DDEBUG_PRINT"
			;;
		*) AC_MSG_ERROR([ Enable debug output messages, use enable or disable ]);
			;;
		esac
	]
)

dnl Enable debugging mode
AC_ARG_ENABLE(error-print,
	AS_HELP_STRING(
		[--enable-error-print],
		[Enable error messages]
	),
	[
		echo Set Enable error messages = $enableval
		case $enableval in
		0|no)
			PMI_DRV_TARGET_OPTIONS="$PMI_DRV_TARGET_OPTIONS -DERROR_PRINT_NO"
			;;
		1|yes)
			PMI_DRV_TARGET_OPTIONS="$PMI_DRV_TARGET_OPTIONS -DERROR_PRINT"
			;;
		*) AC_MSG_ERROR([ Enable error messages, use enable or disable ]);
			;;
		esac
	]
)

dnl Set target driver cflags
AM_CONDITIONAL(ADD_DRV_CFLAGS_SET, false)
AC_ARG_ENABLE(add-drv-cflags,
	AS_HELP_STRING(
		[--enable-add-drv-cflags=x],
		[Set add driver cflags]
	),
	[
		if test -n "$enableval"; then
			echo Set add drv cflags = $enableval
			AM_CONDITIONAL(ADD_DRV_CFLAGS_SET, true)
			AC_SUBST([ADD_DRV_CFLAGS_SET],[$enableval])
		fi
	]
)

dnl Enable debugging mode
AC_ARG_ENABLE(debug,
	AS_HELP_STRING(
		[--enable-debug],
		[Compilation with Debug Enable]
	),
	[
		if test "$enableval" = yes; then
			AM_CONDITIONAL(ENABLE_DEBUG, true)
			AC_SUBST([ENABLE_DEBUG],[yes])
		else
			AM_CONDITIONAL(ENABLE_DEBUG, false)
			AC_SUBST([ENABLE_DEBUG],[no])
		fi
	],
	[
		AM_CONDITIONAL(ENABLE_DEBUG, false)
		AC_SUBST([ENABLE_DEBUG],[no])
	]
)

dnl Enable PMI Orion Device Simulation
AM_CONDITIONAL(PMI_SIMULATION_SET, false)
AC_ARG_ENABLE(simulation,
	AS_HELP_STRING(
		[--enable-simulation=x],
		[Enable PMI Device Simulation]
	),
	[
		echo Set PMI Simulation Module = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(PMI_SIMULATION_SET, false)
			AC_SUBST([PMI_SIMULATION_SET],[no])
			;;
		1|yes)
			AM_CONDITIONAL(PMI_SIMULATION_SET, true)
			AC_SUBST([PMI_SIMULATION_SET],[yes])
			;;
		*) AC_MSG_ERROR([ PMI Device Simulation, use enable or disable ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(PMI_SIMULATION_SET, false)
		AC_SUBST([PMI_SIMULATION_SET],[no])
	]
)


dnl Enable PMI Device Emulation
AM_CONDITIONAL(PMI_EMULATION_SET, false)
AC_ARG_ENABLE(emulation,
	AS_HELP_STRING(
		[--enable-emulation=x],
		[Enable PMI Device Emulation Module]
	),
	[
		echo Set PMI Device Emulation = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(PMI_EMULATION_SET, false)
			AC_SUBST([PMI_EMULATION_SET],[no])
			;;
		1|yes)
			AM_CONDITIONAL(PMI_EMULATION_SET, true)
			AC_SUBST([PMI_EMULATION_SET],[yes])
			;;
		*) AC_MSG_ERROR([ PMI Device EMULATION, use enable or disable ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(PMI_EMULATION_SET, false)
		AC_SUBST([PMI_EMULATION_SET],[no])
	]
)

dnl set the max number of PMI devices to be supported
AM_CONDITIONAL(PMI_MAX_SUPPORTED_DEVICES, false)
AC_ARG_WITH(supported-devices,
	[--with-supported-devices=value   Maximum PMI devices to support.],
	[
		if test "$withval" = yes; then
			AC_MSG_ERROR([ Please provide a value for the maximum supported devices ]);
		fi
		AC_MSG_RESULT(PMI: maximum number of supported devices = $withval)
		AC_DEFINE_UNQUOTED(PMI_MAX_SUPPORTED_DEVICES,$withval,
			[Maximum PMI devices to support])
		AC_SUBST([PMI_MAX_SUPPORTED_DEVICES],[$withval])
		AM_CONDITIONAL(PMI_MAX_SUPPORTED_DEVICES, true)
	]
)

dnl Enable FW Debug Buffer
AM_CONDITIONAL(PMI_SUPPORT_FW_DBG_BUF_SET, false)
AC_ARG_ENABLE(fw-dbg-buf,
	AS_HELP_STRING(
		[--enable-fw-dbg-buf=x],
		[Enable FW Debug Buffer]
	),
	[
		echo Set Enable FW Debug Buffer = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(PMI_SUPPORT_FW_DBG_BUF_SET, false)
			AC_SUBST([PMI_SUPPORT_FW_DBG_BUF_SET],[no])
			;;
		1|yes)
			AM_CONDITIONAL(PMI_SUPPORT_FW_DBG_BUF_SET, true)
			AC_SUBST([PMI_SUPPORT_FW_DBG_BUF_SET],[yes])
			;;
		*) AC_MSG_ERROR([ Enable FW Debug Buffer, use enable or disable
				 ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(PMI_SUPPORT_FW_DBG_BUF_SET, false)
		AC_SUBST([PMI_SUPPORT_FW_DBG_BUF_SET],[no])
	]
)

dnl Enable Debug Streams
AM_CONDITIONAL(PMI_SUPPORT_DBG_STREAMS_SET, true)
AC_ARG_ENABLE(dbg-streams,
	AS_HELP_STRING(
		[--enable-dbg-streams=x],
		[Enable Debug Streams]
	),
	[
		echo Set Enable Debug Streams = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(PMI_SUPPORT_DBG_STREAMS_SET, false)
			AC_SUBST([PMI_SUPPORT_DBG_STREAMS_SET],[no])
			;;
		1|yes)
			AM_CONDITIONAL(PMI_SUPPORT_DBG_STREAMS_SET, true)
			AC_SUBST([PMI_SUPPORT_DBG_STREAMS_SET],[yes])
			;;
		*) AC_MSG_ERROR([ Enable Debug Streams, use enable or disable ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(PMI_SUPPORT_DBG_STREAMS_SET, true)
		AC_SUBST([PMI_SUPPORT_DBG_STREAMS_SET],[yes])
	]
)

dnl EOC Transparent Forwarding (TFW)
AM_CONDITIONAL(PMI_SUPPORT_TFW_SET, true)
AC_ARG_ENABLE(tfw,
	AS_HELP_STRING(
		[--enable-tfw=x],
		[Enable EOC Transparent Forwarding]
	),
	[
		echo Set Enable TFW = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(PMI_SUPPORT_TFW_SET, false)
			AC_SUBST([PMI_SUPPORT_TFW_SET],[no])
			;;
		1|yes)
			AM_CONDITIONAL(PMI_SUPPORT_TFW_SET, true)
			AC_SUBST([PMI_SUPPORT_TFW_SET],[yes])
			;;
		*) AC_MSG_ERROR([ Enable TFW, use enable or disable ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(PMI_SUPPORT_TFW_SET, false)
		AC_SUBST([PMI_SUPPORT_TFW_SET],[no])
	]
)

dnl PMI Instance trace (basic)
AM_CONDITIONAL(PMI_SUPPORT_INST_TRACE, true)
AC_ARG_ENABLE(inst-trace,
	AS_HELP_STRING(
		[--enable-inst-trace=x],
		[Enable User Instance trace (basic)]
	),
	[
		echo Set Enable Instance Trace = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(PMI_SUPPORT_INST_TRACE, false)
			AC_SUBST([PMI_SUPPORT_INST_TRACE],[no])
			;;
		1|yes)
			AM_CONDITIONAL(PMI_SUPPORT_INST_TRACE, true)
			AC_SUBST([PMI_SUPPORT_INST_TRACE],[yes])
			;;
		*) AC_MSG_ERROR([ Enable TFW, use enable or disable ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(PMI_SUPPORT_INST_TRACE, true)
		AC_SUBST([PMI_SUPPORT_INST_TRACE],[yes])
	]
)

dnl PMI Instance trace (additional, Linux)
AM_CONDITIONAL(PMI_SUPPORT_INST_TRACE_EXT, false)
AC_ARG_ENABLE(inst-trace-ext,
	AS_HELP_STRING(
		[--enable-inst-trace-ext=x],
		[Enable PMI Instance trace (ext)]
	),
	[
		echo Set Enable Instance Trace Ext = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(PMI_SUPPORT_INST_TRACE_EXT, false)
			AC_SUBST([PMI_SUPPORT_INST_TRACE_EXT],[no])
			;;
		1|yes)
			AM_CONDITIONAL(PMI_SUPPORT_INST_TRACE_EXT, true)
			AC_SUBST([PMI_SUPPORT_INST_TRACE_EXT],[yes])
			;;
		*) AC_MSG_ERROR([ Enable PMI Instance Trace Ext, use enable or disable ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(PMI_SUPPORT_INST_TRACE_EXT, true)
		AC_SUBST([PMI_SUPPORT_INST_TRACE_EXT],[yes])
	]
)

dnl Enable Event Insert (debugging)
AM_CONDITIONAL(PMI_SUPPORT_EVT_INSERT_SET, true)
AC_ARG_ENABLE(dbg-evtinsert,
	AS_HELP_STRING(
		[--enable-dbg-evtinsert=x],
		[Enable Event Insert (debugging)]
	),
	[
		echo Set Enable Event Insert = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(PMI_SUPPORT_EVT_INSERT_SET, false)
			AC_SUBST([PMI_SUPPORT_EVT_INSERT_SET],[no])
			;;
		1|yes)
			AM_CONDITIONAL(PMI_SUPPORT_EVT_INSERT_SET, true)
			AC_SUBST([PMI_SUPPORT_EVT_INSERT_SET],[yes])
			;;
		*) AC_MSG_ERROR([ Enable Event Insert, use enable or disable ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(PMI_SUPPORT_EVT_INSERT_SET, false)
		AC_SUBST([PMI_SUPPORT_EVT_INSERT_SET],[no])
	]
)


dnl Enable Driver Buildin Tests
AC_ARG_ENABLE(builtin-tests,
	AS_HELP_STRING(
		[--enable-builtin-tests=x],
		[Enable Driver Buildin Tests]
	),
	[
		echo Set Enable Driver Buildin Tests = $enableval
		case $enableval in
		0|no)
			PMI_DRV_TARGET_OPTIONS="$PMI_DRV_TARGET_OPTIONS -DDSL_PMI_SUPPORT_DRV_BUILTIN_TESTS=0"
			;;
		1|yes)
			PMI_DRV_TARGET_OPTIONS="$PMI_DRV_TARGET_OPTIONS -DDSL_PMI_SUPPORT_DRV_BUILTIN_TESTS=1"
			;;
		*) AC_MSG_ERROR([ Enable Driver Buildin Tests, use enable or disable ]);
			;;
		esac
	]
)

dnl Enable Driver Statistics
AM_CONDITIONAL(PMI_SUPPORT_DRV_STATISTIC_SET, false)
AC_ARG_ENABLE(statistics,
	AS_HELP_STRING(
		[--enable-statistics=x],
		[Enable Driver Statistics]
	),
	[
		echo Set Enable Driver Statistics = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(PMI_SUPPORT_DRV_STATISTIC_SET, false)
			AC_SUBST([PMI_SUPPORT_DRV_STATISTIC_SET],[no])
			;;
		1|yes)
			AM_CONDITIONAL(PMI_SUPPORT_DRV_STATISTIC_SET, true)
			AC_SUBST([PMI_SUPPORT_DRV_STATISTIC_SET],[yes])
			;;
		*) AC_MSG_ERROR([ Enable Driver Statistics, use enable or disable ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(PMI_SUPPORT_DRV_STATISTIC_SET, false)
		AC_SUBST([PMI_SUPPORT_DRV_STATISTIC_SET],[no])
	]
)

dnl Enable Error Strings
AM_CONDITIONAL(PMI_SUPPORT_ERROR_STR_SET, false)
AC_ARG_ENABLE(err-string,
	AS_HELP_STRING(
		[--enable-err-string=x],
		[Enable Error Strings]
	),
	[
		echo Set Enable Error Strings = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(PMI_SUPPORT_ERROR_STR_SET, false)
			AC_SUBST([PMI_SUPPORT_ERROR_STR_SET],[no])
			;;
		1|yes)
			AM_CONDITIONAL(PMI_SUPPORT_ERROR_STR_SET, true)
			AC_SUBST([PMI_SUPPORT_ERROR_STR_SET],[yes])
			;;
		*) AC_MSG_ERROR([ Enable Error Strings, use enable or disable ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(PMI_SUPPORT_ERROR_STR_SET, false)
		AC_SUBST([PMI_SUPPORT_ERROR_STR_SET],[no])
	]
)

dnl support LINUX Platform Driver/Device concept
AM_CONDITIONAL(PMI_SUPPORT_LNX_PLATFORM_DRV_SET, true)
AC_ARG_ENABLE(platform-drv,
	AS_HELP_STRING(
		[--enable-platform-drv=x],
		[Enable LINUX Platform Driver/Device]
	),
	[
		echo Set Enable LINUX Platform Driver/Device = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(PMI_SUPPORT_LNX_PLATFORM_DRV_SET, false)
			AC_SUBST([PMI_SUPPORT_LNX_PLATFORM_DRV_SET],[no])
			;;
		1|yes)
			AM_CONDITIONAL(PMI_SUPPORT_LNX_PLATFORM_DRV_SET, true)
			AC_SUBST([PMI_SUPPORT_LNX_PLATFORM_DRV_SET],[yes])
			;;
		*) AC_MSG_ERROR([Enable LINUX Platform Driver/Device, use enable or disable ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(PMI_SUPPORT_LNX_PLATFORM_DRV_SET, true)
		AC_SUBST([PMI_SUPPORT_LNX_PLATFORM_DRV_SET],[yes])
	]
)

dnl support VRX618 Flash access
AM_CONDITIONAL(PMI_SUPPORT_FLASH_ACCESS_SET, false)
AC_ARG_ENABLE(flash-access,
	AS_HELP_STRING(
		[--enable-flash-access=x],
		[Enable VRX618 Flash access]
	),
	[
		echo Set VRX618 Flash access = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(PMI_SUPPORT_FLASH_ACCESS_SET, false)
			AC_SUBST([PMI_SUPPORT_FLASH_ACCESS_SET],[no])
			;;
		1|yes)
			AM_CONDITIONAL(PMI_SUPPORT_FLASH_ACCESS_SET, true)
			AC_SUBST([PMI_SUPPORT_FLASH_ACCESS_SET],[yes])
			;;
		*)
			AM_CONDITIONAL(PMI_SUPPORT_FLASH_ACCESS_SET, false)
			AC_SUBST([PMI_SUPPORT_FLASH_ACCESS_SET],[no])
			;;
		esac
	],
	[
		AM_CONDITIONAL(PMI_SUPPORT_FLASH_ACCESS_SET, false)
		AC_SUBST([PMI_SUPPORT_FLASH_ACCESS_SET],[no])
	]
)

dnl Enable Datapath access
AM_CONDITIONAL(PMI_SUPPORT_DP_ACCESS_SET, true)
AC_ARG_ENABLE(dp-access,
	AS_HELP_STRING(
		[--enable-dp-access=x],
		[Enable Datapath access]
	),
	[
		echo Set Enable Datapath access = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(PMI_SUPPORT_DP_ACCESS_SET, false)
			AC_SUBST([PMI_SUPPORT_DP_ACCESS_SET],[no])
			;;
		1|yes)
			AM_CONDITIONAL(PMI_SUPPORT_DP_ACCESS_SET, true)
			AC_SUBST([PMI_SUPPORT_DP_ACCESS_SET],[yes])
			;;
		*) AC_MSG_ERROR([ Enable Datapath access, use enable or disable ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(PMI_SUPPORT_DP_ACCESS_SET, true)
		AC_SUBST([PMI_SUPPORT_DP_ACCESS_SET],[yes])
	]
)

dnl Enable DRR access
AM_CONDITIONAL(PMI_SUPPORT_DRR_ACCESS_SET, false)
AC_ARG_ENABLE(drr-access,
	AS_HELP_STRING(
		[--enable-drr-access=x],
		[Enable DRR access]
	),
	[
		echo Set Enable DRR access = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(PMI_SUPPORT_DRR_ACCESS_SET, false)
			AC_SUBST([PMI_SUPPORT_DRR_ACCESS_SET],[no])
			;;
		1|yes)
			AM_CONDITIONAL(PMI_SUPPORT_DRR_ACCESS_SET, true)
			AC_SUBST([PMI_SUPPORT_DRR_ACCESS_SET],[yes])
			;;
		*) AC_MSG_ERROR([ Enable DRR access, use enable or disable ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(PMI_SUPPORT_DRR_ACCESS_SET, false)
		AC_SUBST([PMI_SUPPORT_DRR_ACCESS_SET],[no])
	]
)

dnl Enable Thermal Zone support
AM_CONDITIONAL(PMI_SUPPORT_THERMAL_SET, false)
AC_ARG_ENABLE(thermal-support,
	AS_HELP_STRING(
		[--enable-thermal-support=x],
		[Enable Thermal Zone support]
	),
	[
		echo Set Enable Thermal Zone support = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(PMI_SUPPORT_THERMAL_SET, false)
			AC_SUBST([PMI_SUPPORT_THERMAL_SET],[no])
			;;
		1|yes)
			AM_CONDITIONAL(PMI_SUPPORT_THERMAL_SET, true)
			AC_SUBST([PMI_SUPPORT_THERMAL_SET],[yes])
			;;
		*) AC_MSG_ERROR([ Enable Thermal Zone support, use enable or disable ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(PMI_SUPPORT_THERMAL_SET, true)
		AC_SUBST([PMI_SUPPORT_THERMAL_SET],[yes])
	]
)

AM_CONDITIONAL(BUILD_CONTROL_PMI, true)
dnl Build the PMI Control Application (default enabled)
AC_ARG_ENABLE(control-pmi,
	AS_HELP_STRING(
		[--enable-control-pmi],
		[Enable PMI Control Application.]
	),
	[
		echo Enable PMI Control Application = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(BUILD_CONTROL_PMI, false)
			AC_SUBST([BUILD_CONTROL_PMI],[no])
			;;
		1|yes)
			AM_CONDITIONAL(BUILD_CONTROL_PMI, true)
			AC_SUBST([BUILD_CONTROL_PMI],[yes])
			;;
		*) AC_MSG_ERROR([ Enable PMI Control Application build, use enable or disable ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(BUILD_CONTROL_PMI, true)
		AC_SUBST([BUILD_CONTROL_PMI],[yes])
	]
)

AM_CONDITIONAL([INCLUDE_SAFEC_LIBRARY], false)
dnl Enable SAFE C support
AC_ARG_ENABLE(safec-support,
	AS_HELP_STRING(
		[--enable-safec-support],[Enable SAFE C support.]
	),
	[
		echo Enable SAFE C support = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(INCLUDE_SAFEC_LIBRARY, false)
			;;
		1|yes)
			if test "x$safec_path" = "xyes"; then
				AC_CHECK_LIB([safec-1.0], [strcat_s],
					     [safec_lib_ver=1; break;],,,)
				AC_CHECK_LIB([safec-3.3], [_strcat_s_chk],
					     [safec_lib_ver=3; break;],,,)

				case $safec_lib_ver in
				1 )
					AC_MSG_NOTICE([SAFE C library ver1.0 detected])
					AC_DEFINE([SUPPORT_SAFEC_LIBRARY],[1],
						  [Available SAFE C library ver1.0])
					AM_CONDITIONAL([INCLUDE_SAFEC_LIBRARY], true)
					AC_SUBST([SAFEC_LIB_NAME], [safec-1.0])
					;;
				3 )
					AC_MSG_NOTICE([SAFE C library ver3.3 detected])
					AC_DEFINE([SUPPORT_SAFEC_LIBRARY],[3],
						  [Available SAFE C library ver3.3])
					AM_CONDITIONAL([INCLUDE_SAFEC_LIBRARY], true)
					AC_SUBST([SAFEC_LIB_NAME], [safec-3.3])
					;;
				* )
					;;
				esac
			fi
			;;
		*) AC_MSG_ERROR([ Enable SAFE C support, use enable or disable ]);
			;;
		esac
	],
	[
		echo Enable SAFE C support = no
		AM_CONDITIONAL(INCLUDE_SAFEC_LIBRARY, false)
	]
)

PKG_CHECK_MODULES([LIBSAFEC], [libsafec],
	[
		AC_DEFINE([SUPPORT_SAFEC_LIBRARY],[1], [libsafec support])
		AM_CONDITIONAL([AVM_LIBSAFEC_SUPPORT], true)
	],
	[AM_CONDITIONAL([AVM_LIBSAFEC_SUPPORT], false)])

dnl Enable Memory Protection
AM_CONDITIONAL(PMI_SUPPORT_MEMORY_PROTECTION, false)
AC_ARG_ENABLE(memory-protection,
	AS_HELP_STRING(
		[--enable-memory-protection=x],
		[Enable Memory Protection]
	),
	[
		echo Set Enable Memory Protection = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(PMI_SUPPORT_MEMORY_PROTECTION, false)
			AC_SUBST([PMI_SUPPORT_MEMORY_PROTECTION],[no])
			;;
		1|yes)
			AM_CONDITIONAL(PMI_SUPPORT_MEMORY_PROTECTION, true)
			AC_SUBST([PMI_SUPPORT_MEMORY_PROTECTION],[yes])
			;;
		*) AC_MSG_ERROR([ Enable Memory Protection, use enable or disable ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(PMI_SUPPORT_MEMORY_PROTECTION, false)
		AC_SUBST([PMI_SUPPORT_MEMORY_PROTECTION],[no])
	]
)


# dnl export target options
AC_SUBST([PMI_DRV_TARGET_OPTIONS],[$PMI_DRV_TARGET_OPTIONS])

AC_CONFIG_FILES([Makefile src/Makefile application/control_pmi/src/Makefile])
AC_OUTPUT
