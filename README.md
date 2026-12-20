# vrx619-dsl

Kernel drivers for the MaxLinear (formerly Intel/Lantiq) VRX618/VRX619 DSL
chips, ported from AVM's GPL release for the FRITZ!Box 7590 AX to current
Linux kernels for OpenWrt.

**Work in progress, there is no DSL sync yet.**

## Origin

The tag `avm-08.55` is the unchanged code from AVM's GPL release 08.55 for the
FRITZ!Box 7590 AX. Everything after it is a change to AVM's code.

| Directory | Module | Purpose | Ported |
|---|---|---|---|
| `dsl_gfast_drv_vrx618_ep` | `dsl_gfast_drv_vrx618_ep.ko` | PCIe endpoint (8086:09aa) | builds |
| `dsl_gfast_drv_pmi` | `dsl_gfast_drv_pmi.ko` | PHY management interface: firmware download, messages, `/dev/dsl_pmi_dev0` | builds |
| `dsl_gfast_drv_dp` | `dsl_gfast_drv_dp.ko` | datapath (PTM/ATM) | no |

## Building

`Kbuild` in the top directory builds the modules as external modules. They
need the header files and symbols of lib_ifxos (OpenWrt package
`ltq-ifxos`):

    make -C <kernel> M=$PWD IFXOS_INCLUDE=<ifxos headers> \
        KBUILD_EXTRA_SYMBOLS=<ifxos Module.symvers> modules

## Firmware

The chip needs firmware which is not part of this repository and must not be
redistributed. The PMI driver loads it from `/lib/firmware/09AA/xcpe_fw.bin`.

## License

GPL-2.0 or BSD-2-Clause, see the `LICENSE` file of each driver.
