dnl Process this file with autoconf to produce a configure script.

AC_REVISION($Revision: 1.10 $)
AC_INIT([VRX618 DSL Datapath Driver],[1.1.9],[],[dsl_gfast_drv_dp])
AC_CONFIG_SRCDIR(src/Makefile.am)
AM_INIT_AUTOMAKE([-Wno-portability tar-pax])
CONFIGURE_OPTIONS="$ac_configure_args"
AC_SUBST(CONFIGURE_OPTIONS)

# Checks for programs.
AC_PROG_CC
AC_PROG_CXX

# Checks for libraries.

# Checks for header files.

# Checks for typedefs, structures, and compiler characteristics.

# Checks for library functions.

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

dnl set the used UGW version from outside
AM_CONDITIONAL(DSL_DP_DRV_UGW_VERSION_SET, false)
AC_ARG_WITH(ugw-version,
	[--with-ugw-version=value   UGW version.],
	[
		if test "$withval" = yes; then
			AC_MSG_ERROR([ Please provide a value (7,8) for the UGW version ]);
		fi
		AC_MSG_RESULT(DSL DP: set UGW version = $withval)
		AC_DEFINE_UNQUOTED(DSL_DP_DRV_UGW_VERSION,$withval,
			[UGW version])
		AC_SUBST([DSL_DP_DRV_UGW_VERSION],[$withval])
		AM_CONDITIONAL(DSL_DP_DRV_UGW_VERSION_SET, true)
	]
)

dnl Enable ATM Support
AM_CONDITIONAL(DSL_DP_ENABLE_TC_ATM_SET, false)
AC_ARG_ENABLE(tc-atm,
	AS_HELP_STRING(
		[--enable-tc-atm=x],
		[Enable TC Layer ATM]
	),
	[
		echo Set Enable TC Layer ATM = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(DSL_DP_ENABLE_TC_ATM_SET, false)
			AC_SUBST([DSL_DP_ENABLE_TC_ATM],[0])
			;;
		1|yes)
			AM_CONDITIONAL(DSL_DP_ENABLE_TC_ATM_SET, true)
			AC_SUBST([DSL_DP_ENABLE_TC_ATM],[1])
			;;
		*) AC_MSG_ERROR([ Enable TC Layer ATM, use enable or disable ]);
			;;
		esac
	]
)


dnl Enable DRR feature
AM_CONDITIONAL(DSL_GFAST_SUPPORT_DRR_FEATURE, false)
AC_ARG_ENABLE(drr-feature,
	AS_HELP_STRING(
		[--enable-drr-feature=x],
		[Enable Dynamic Rate Reporting]
	),
	[
		echo Set Enable Dynamic Rate Reporting = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(DSL_GFAST_SUPPORT_DRR_FEATURE, false)
			AC_SUBST([DSL_GFAST_SUPPORT_DRR_FEATURE],[no])
			;;
		1|yes)
			AM_CONDITIONAL(DSL_GFAST_SUPPORT_DRR_FEATURE, true)
			AC_SUBST([DSL_GFAST_SUPPORT_DRR_FEATURE],[yes])
			;;
		*) AC_MSG_ERROR([ Enable Dynamic Rate Reporting, use enable or disable ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(DSL_GFAST_SUPPORT_DRR_FEATURE, false)
		AC_SUBST([DSL_GFAST_SUPPORT_DRR_FEATURE],[no])
	]
)

dnl Enable DRR Inter-Driver Communication feature
AM_CONDITIONAL(DSL_GFAST_SUPPORT_DRR_IDC_FEATURE, false)
AC_ARG_ENABLE(drr-idc-feature,
	AS_HELP_STRING(
		[--enable-drr-idc-feature=x],
		[Enable Dynamic Rate Reporting Inter-Driver Comm]
	),
	[
		echo Set Enable Dynamic Rate Reporting Inter-Driver Comm = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(DSL_GFAST_SUPPORT_DRR_IDC_FEATURE, false)
			AC_SUBST([DSL_GFAST_SUPPORT_DRR_IDC_FEATURE],[no])
			;;
		1|yes)
			AM_CONDITIONAL(DSL_GFAST_SUPPORT_DRR_IDC_FEATURE, true)
			AC_SUBST([DSL_GFAST_SUPPORT_DRR_IDC_FEATURE],[yes])
			;;
		*) AC_MSG_ERROR([ Enable Dynamic Rate Reporting Inter-Driver
				 Comm, use enable or disable ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(DSL_GFAST_SUPPORT_DRR_IDC_FEATURE, false)
		AC_SUBST([DSL_GFAST_SUPPORT_DRR_IDC_FEATURE],[no])
	]
)

dnl enable DCDP support in DRR
AM_CONDITIONAL(DSL_GFAST_SUPPORT_DRR_DCDP_API, false)
AC_ARG_ENABLE(drr-dcdp-api,
	AS_HELP_STRING(
		[--enable-drr-dcdp-api=x],
		[Enable DCDP API support in Dynamic Resource Reporting]
	),
	[
		echo Set Enable DCDP API support in Dynamic Resource Reporting = $enableval
		case $enableval in
		0|no)
			AM_CONDITIONAL(DSL_GFAST_SUPPORT_DRR_DCDP_API, false)
			AC_SUBST([DSL_GFAST_SUPPORT_DRR_DCDP_API],[no])
			;;
		1|yes)
			AM_CONDITIONAL(DSL_GFAST_SUPPORT_DRR_DCDP_API, true)
			AC_SUBST([DSL_GFAST_SUPPORT_DRR_DCDP_API],[yes])
			;;
		*) AC_MSG_ERROR([ Enable DCDP API support in Dynamic Resource Reporting, use enable or disable ]);
			;;
		esac
	],
	[
		AM_CONDITIONAL(DSL_GFAST_SUPPORT_DRR_DCDP_API, false)
		AC_SUBST([DSL_GFAST_SUPPORT_DRR_DCDP_API],[no])
	]
)


AC_CONFIG_FILES([Makefile
                 src/Makefile])
AC_OUTPUT
