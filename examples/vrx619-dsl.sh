#!/bin/sh
# SPDX-License-Identifier: GPL-2.0 OR BSD-2-Clause
#
# Keeps the DSL line of a FRITZ!Box 7590 AX up: drivers, AVM's dsl_daemon and
# the datapath (network device ptm0). Started by /etc/init.d/vrx619-dsl through
# procd. The state is written to /tmp/dsl-status.
# The info LED blinks while the line trains and is lit when it is up.
D=/usr/lib/vrx619-dsl
FW=/lib/firmware/09AA/xcpe_fw.bin
SYS=/sys/class/dsl_dp/dsl_dp_0
export LD_LIBRARY_PATH=$D PATH=$D:$PATH
DP=; EP=

say() { logger -t vrx619-dsl "$*"; }
up() { cut -d. -f1 /proc/uptime; }
led() {
	local l=/sys/class/leds/green:info
	[ -d $l ] || return
	echo none > $l/trigger
	case $1 in
	blink) echo timer > $l/trigger;;
	on) echo 255 > $l/brightness;;
	*) echo 0 > $l/brightness;;
	esac
}
status() { printf 'state=%s\nsince=%s\ndown=%s\nup=%s\n' "$1" "$(up)" "$2" "$3" > /tmp/dsl-status; }

finish() {
	trap '' INT TERM
	say "stopping"
	[ -n "$DP" ] && { timeout 5 dsl_pipe ld 0 >/dev/null 2>&1; kill $DP 2>/dev/null; sleep 2; kill -9 $DP 2>/dev/null; }
	[ -n "$EP" ] && kill $EP 2>/dev/null
	if [ -d $SYS ]; then
		echo 0 > $SYS/dev_op_cfg_state
		sleep 1
	fi
	# rmmod takes only one module per call
	for m in dsl_gfast_drv_dp dsl_gfast_drv_pmi dsl_gfast_drv_vrx618_ep; do
		[ -d /sys/module/$m ] && rmmod $m
	done
	led off; status off
	exit ${1:-0}
}
trap 'finish 0' INT TERM

for f in dsl_daemon dsl_pipe control_pmi; do
	[ -x $D/$f ] || { say "$D/$f is missing"; exit 1; }
done
mkdir -p /tmp/pipe /var/dsl/pipe /var/dsl/echotest
# libdslsmiface derives its IPC key from this path
[ -e /usr/lib/libdslsmiface.so.2 ] || ln -s $D/libdslsmiface.so.2 /usr/lib/libdslsmiface.so.2

led blink; status start
modprobe drv_ifxos
modprobe dsl_gfast_drv_vrx618_ep && modprobe dsl_gfast_drv_pmi || { say "loading the drivers failed"; finish 1; }
sleep 1
timeout 20 control_pmi -I 1 >/dev/null 2>&1
timeout 20 control_pmi -D 0 -1 99 >/dev/null 2>&1

rm -f /tmp/pipe/dms_0_*
dsl_daemon -f $FW -c2 -m1 >/dev/null 2>&1 </dev/null &
DP=$!
i=0
until timeout 10 dsl_pipe ssg 0 2>/dev/null | grep -q 'nLineStatus=1\b'; do
	i=$((i+1)); [ $i -gt 30 ] && { say "dsl_daemon does not get ready"; finish 1; }
	kill -0 $DP 2>/dev/null || { say "dsl_daemon has exited"; finish 1; }
	sleep 1
done
# somebody has to read the event pipe
( while :; do cat /tmp/pipe/dms_0_event >/dev/null 2>&1; sleep 1; done ) &
EP=$!

modprobe dsl_gfast_drv_dp && sleep 1 && echo 5 > $SYS/dev_op_cfg_state || { say "the datapath does not start"; finish 1; }

# Set the line up like FRITZ!OS does: Annex B, ADSL + VDSL, one chip
while read c; do
	timeout 15 dsl_pipe $c </dev/null >/dev/null 2>&1 || say "dsl_pipe $c failed"
done <<'X'
lvig -1
mfcs -1 40 0
g997xtusecs -1 10 0 0 0 0 4 1 7 7
locs -1 0x1 0 0 1 1
fprcs -1 0x1B
vpcs -1 1ff
lllcs 0 1 0 0 2 1
ld 0
la 0
X
say "line activated"

# dsl_pipe often returns the answer to the previous question first. So the
# state is taken from the driver, and of the two rates the higher one is taken
# as downstream and the lower one as upstream.
is_up() { grep -q 'Line\[0\]: 1' $SYS/dev_op_line_showtime; }
rates() {
	local n=0 w=
	while [ $n -lt 12 ]; do
		w="$w
$(timeout 10 dsl_pipe g997csg 0 0 $((n/2%2)) </dev/null 2>/dev/null | sed -n 's/.*ActualDataRate=\([1-9][0-9]*\).*/\1/p')"
		[ $(echo "$w" | grep . | sort -nu | wc -l) -ge 2 ] && break
		n=$((n+1)); sleep 1
	done
	echo "$w" | grep . | sort -nu
}
OLD=; IDLE=0; RETRY=0
while :; do
	kill -0 $DP 2>/dev/null || { say "dsl_daemon has crashed"; DP=; finish 1; }
	if is_up; then
		if [ "$OLD" != 1 ]; then
			OLD=1; IDLE=0; RETRY=6; led on; status up
			say "line is up"
		fi
		# the upstream rate is not available right after the line came up
		if [ $RETRY -gt 0 ]; then
			RETRY=$((RETRY-1))
			R=$(rates); R1=$(echo "$R" | tail -1); R0=$(echo "$R" | head -1)
			[ "$R0" = "$R1" ] && R0=
			status up "$R1" "$R0"
			[ -n "$R0" ] && { RETRY=0; say "rate: $((R1/1000)) / $((R0/1000)) kbit/s"; }
		fi
	else
		if [ "$OLD" != 0 ]; then
			[ "$OLD" = 1 ] && say "line lost"
			OLD=0; led blink; status training
		fi
		# 511 = idle: activate the line again after two minutes
		Z=$(timeout 10 dsl_pipe lsg 0 </dev/null 2>/dev/null | sed -n 's/.*nLineState=\([0-9]*\).*/\1/p' | tail -1)
		[ "$Z" = 511 ] && IDLE=$((IDLE+1)) || IDLE=0
		[ $IDLE -ge 24 ] && { say "line idle, activating it again"; timeout 15 dsl_pipe la 0 </dev/null >/dev/null 2>&1; IDLE=0; }
	fi
	sleep 5 & wait $!
done
