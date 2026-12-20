# vrx619-dsl

Kernel drivers for the MaxLinear (formerly Intel/Lantiq) VRX618/VRX619 DSL
chips, ported from AVM's GPL release for the FRITZ!Box 7590 AX to current
Linux kernels for OpenWrt.

**Work in progress.** On a FRITZ!Box 7590 AX v2 the endpoint and PMI drivers
bring the line up (VDSL2 profile 35b) and the datapath driver passes traffic:
the box logs in by PPPoE and downloads with 261 Mbit/s on a line that is
trained with 276/44 Mbit/s. Upload, routed throughput and long-term operation
are not tested yet.

The drivers alone do not bring the line up. Firmware and some programs from
FRITZ!OS are needed as well, see below. They are proprietary, not part of this
repository and must not be redistributed: take them from the FRITZ!OS image of
your own box.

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

## Files from FRITZ!OS

The paths are those of FRITZ!OS 08.25 for the FRITZ!Box 7590 AX. The firmware
runs on the DSL chip:

| FRITZ!OS | OpenWrt | Loaded by |
|---|---|---|
| `/lib/modules/dsp_vr12/xcpe_fw_image.bin` | `/lib/firmware/09AA/xcpe_fw.bin` | PMI driver |
| `/lib/firmware/09AA/aca_fw.bin` | `/lib/firmware/09AA/aca_fw.bin` | datapath driver |

The programs control the chip and the line. They are linked against musl and
run on OpenWrt, the example below expects them in `/usr/lib/vrx619-dsl`:

| Program | Purpose |
|---|---|
| `control_pmi` | prepares the chip before the firmware is loaded |
| `dsl_daemon` | loads the firmware, trains and supervises the line |
| `dsl_pipe` | sends commands to `dsl_daemon` |

There is no open replacement for them yet. They need these libraries:
`libavmcsock.so.2`, `libavmwdt.so.1`, `libbacktrace.so.1`, `libcli.so.1`,
`libcontrol_pmi.so.0`, `libcore.so.0`, `libdslsmiface.so.2`,
`libfbconf.so.1`, `libifxos.so.0`, `libled2.so.2`, `libsafec.so.3`,
`libsvctl.so.1` and `libz.so.1`.

With the unpacked root filesystem of FRITZ!OS in `$ROOTFS` this collects
everything in `files/`:

    mkdir -p files/lib/firmware/09AA files/usr/lib/vrx619-dsl
    cp $ROOTFS/lib/modules/dsp_vr12/xcpe_fw_image.bin files/lib/firmware/09AA/xcpe_fw.bin
    cp $ROOTFS/lib/firmware/09AA/aca_fw.bin files/lib/firmware/09AA/
    for f in control_pmi dsl_daemon dsl_pipe; do
        cp $ROOTFS/usr/sbin/$f files/usr/lib/vrx619-dsl/
    done
    for l in avmcsock.so.2 avmwdt.so.1 backtrace.so.1 cli.so.1 control_pmi.so.0 \
             core.so.0 dslsmiface.so.2 fbconf.so.1 ifxos.so.0 led2.so.2 \
             safec.so.3 svctl.so.1 z.so.1; do
        for d in lib usr/lib; do
            for p in $ROOTFS/$d/lib$l $ROOTFS/$d/lib$l.*; do
                [ -f "$p" ] && cp -L "$p" files/usr/lib/vrx619-dsl/lib$l
            done
        done
    done

`libavm_event.so.1` is needed too, but the one of FRITZ!OS depends on the
vendor kernel. `examples/avm_event.c` is a stand-in for it:

    mips-openwrt-linux-musl-gcc -Os -shared -fPIC \
        -Wl,-soname,libavm_event.so.1 -o libavm_event.so.1 examples/avm_event.c

## Bringing the line up

`examples/` has a service for OpenWrt which does all of this:

| File | Install as |
|---|---|
| `vrx619-dsl.sh` | `/usr/lib/vrx619-dsl/vrx619-dsl.sh` |
| `vrx619-dsl.init` | `/etc/init.d/vrx619-dsl` |

The order matters:

1. Load `dsl_gfast_drv_vrx618_ep` and `dsl_gfast_drv_pmi`.
2. Run `control_pmi -I 1` and `control_pmi -D 0 -1 99`.
3. Start `dsl_daemon -f /lib/firmware/09AA/xcpe_fw.bin -c2 -m1` and wait until
   `dsl_pipe ssg 0` reports `nLineStatus=1`. Something has to read
   `/tmp/pipe/dms_0_event` from then on.
4. Load `dsl_gfast_drv_dp` and write 5 to `dev_op_cfg_state`.
5. Configure the line with `dsl_pipe` and activate it with `dsl_pipe la 0`.

The configuration in the example is the one FRITZ!OS uses for Annex B. The
line came up about two minutes after that. It then took up to 90 seconds
until the first packets were received, the reason is not known.

The network device `ptm0` carries Ethernet frames. Lines may need a VLAN tag,
the one tested uses VLAN 7. With PPPoE in `/etc/config/network`:

    config interface 'dsl'
        option proto 'pppoe'
        option device 'ptm0.7'
        option username '...'
        option password '...'

Files installed by hand are lost on a `sysupgrade`. Add them to
`/etc/sysupgrade.conf`, including the links in `/etc/rc.d`, or build them into
the image.

## License

GPL-2.0 or BSD-2-Clause, see the `LICENSE` file of each driver. The files in
`examples/` are under the same terms.
