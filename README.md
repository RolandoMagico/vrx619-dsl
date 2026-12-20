# vrx619-dsl

Kernel drivers for the MaxLinear (formerly Intel/Lantiq) VRX618/VRX619 DSL
chips, ported from AVM's GPL release for the FRITZ!Box 7590 AX to current
Linux kernels for OpenWrt.

**Work in progress.** On a FRITZ!Box 7590 AX v2 the endpoint and PMI drivers
bring the line up (VDSL2 profile 35b) and the datapath driver passes traffic:
a PPPoE server on the line answers. Throughput has not been measured yet.

## Origin

The tag `avm-08.55` is the unchanged code from AVM's GPL release 08.55 for the
FRITZ!Box 7590 AX. Everything after it is a change to AVM's code.

| Directory | Module | Purpose | Ported |
|---|---|---|---|
| `dsl_gfast_drv_vrx618_ep` | `dsl_gfast_drv_vrx618_ep.ko` | PCIe endpoint (8086:09aa) | works |
| `dsl_gfast_drv_pmi` | `dsl_gfast_drv_pmi.ko` | PHY management interface: firmware download, messages, `/dev/dsl_pmi_dev0` | works |
| `dsl_gfast_drv_dp` | `dsl_gfast_drv_dp.ko` | datapath, network device `ptm0` | PTM works, ATM no |

## Datapath

The vendor driver connects the rings of the chip to the buffer manager, the
packet DMA and the UMT of the SoC and registers with a datapath library which
only exists in the vendor kernel. `drv_dsl_vrx618_dp_swp.c` replaces all of
this: the rings are in host memory, the CPU polls them with a timer and NAPI
and copies the packets. The counters are in
`/sys/class/dsl_dp/dsl_dp_0/dev_statistic_info`.

The datapath is started with

    echo 5 > /sys/class/dsl_dp/dsl_dp_0/dev_op_cfg_state

## Building

`Kbuild` in the top directory builds the modules as external modules. They
need the header files and symbols of lib_ifxos (OpenWrt package
`ltq-ifxos`):

    make -C <kernel> M=$PWD IFXOS_INCLUDE=<ifxos headers> \
        KBUILD_EXTRA_SYMBOLS=<ifxos Module.symvers> modules

## Firmware

The chip needs firmware which is not part of this repository and must not be
redistributed. The PMI driver loads it from `/lib/firmware/09AA/xcpe_fw.bin`,
the datapath driver needs `/lib/firmware/09AA/aca_fw.bin`.

## License

GPL-2.0 or BSD-2-Clause, see the `LICENSE` file of each driver.
