#!/bin/sh
echo "ASW: App initialization"

if [ -f /asw/target_dir/start.sh ]; then
	echo "APP: startup found, executing..."
	# -3 hidden feature of ESME to start all run groups without external input.
	# Necessary to run on read-only partitions.
	nohup /asw/target_dir/start.sh -3 > /asw/target_dir/start.log 2>&1 &
else
	echo "APP: start not found"
fi

ifconfig vlan2 create
if_up -p vlan2
ifconfig vlan2 vlan 2 vlandev dwceqos0
ifconfig vlan2 vlanpcp 5
ifconfig vlan2 172.16.2.60 netmask 255.255.255.0 up

# /etc/init.d/firewall.sh already loaded /etc/pf_bosch.conf and enabled pf
# at IFS boot, but vlan2 did not exist yet, so the vlan2-bound rules
# (block in on vlan2 / rdr on vlan2 / pass in on vlan2 ...) might have
# been parsed against a non-existent interface. Now that vlan2 is up,
# reload the same ruleset so those rules attach correctly.
if [ -f /etc/pf_bosch.conf ]; then
	if /system/sbin/pfctl -f /etc/pf_bosch.conf >/dev/null 2>&1; then
		echo "PF: reloaded /etc/pf_bosch.conf after vlan2 came up"
	else
		echo "PF: reload of /etc/pf_bosch.conf failed (vlan2 rules may not be active)"
	fi
fi

#echo "BSW: App initialization"

# Temporary remount to rw : to be fixed
mount -o remount,rw /opt/ /opt/

# Key inject APP
if [ -x /opt/app/secmanager/bin/keyinject_app ]; then
 	echo "KEYINJECT_APP: Found and executable, starting..."
 	nohup /opt/app/secmanager/bin/keyinject_app > /dev/slog2/stdout 2>&1 &
else
 	echo "KEYINJECT_APP: Not found or not executable, skipping."
fi

REBOOT_GAP_FILE="/ota/bsw/persist/reboot_gap"
if [ ! -f "$REBOOT_GAP_FILE" ]; then
	echo "0" > "$REBOOT_GAP_FILE"
	echo "REBOOT_GAP: created $REBOOT_GAP_FILE with 0"
fi
GAP_VAL=$(cat "$REBOOT_GAP_FILE")
if [ "$GAP_VAL" != "0" ]; then
	GAP_VAL=$((GAP_VAL + 1))
	echo "$GAP_VAL" > "$REBOOT_GAP_FILE"
	echo "REBOOT_GAP: incremented to $GAP_VAL"
fi

if [ "$GAP_VAL" -eq 2 ]; then
	echo "REBOOT_GAP: GAP_VAL=2, vlan2 down"
	ifconfig vlan2 destroy
fi

if [ -f /opt/vrte/etc/startup.sh ]; then
	echo "VRTE: startup found, executing..."
	/opt/vrte/etc/startup.sh
else
	echo "VRTE: startup not found"
fi

# DoIP broker (GWM-only sidecar)
# ARA::DM (Exe_Diag_App) is launched asynchronously by the EXM that
# /opt/vrte/etc/startup.sh kicks off, so DM's specific-bind sockets
# (172.16.2.60:13400 / 172.16.2.255:13400) appear with some delay.
# The broker MUST start AFTER those binds exist, otherwise the BSD
# UDP demux would deliver the unicast / subnet-broadcast traffic to
# the broker's INADDR_ANY socket and DM would see nothing. We wait
# in a backgrounded subshell so this script does not block.
#
# Respawn policy: the broker is the ONLY responder for the limited
# broadcast 255.255.255.255, so a crash leaves DoIP discovery dead
# until the next reboot. We therefore wrap the launch in a
# while-true loop with a small backoff, all inside a backgrounded
# subshell so init_cpj_gwm.sh stays non-blocking.
DOIP_BROKER_BIN="/opt/app/diag_app/bin/doip_broker"
DOIP_BROKER_CFG="/opt/app/diag_app/etc/doip_broker.conf"
# Respawn pacing.  We start at DOIP_BROKER_BACKOFF_MIN and double on
# every "fast crash" (broker exits within DOIP_BROKER_HEALTHY_S of
# starting), capped at DOIP_BROKER_BACKOFF_MAX. Once the broker has
# stayed up for >= DOIP_BROKER_HEALTHY_S we reset back to MIN. This
# avoids 0.5 Hz log-spam if the broker is mis-configured, while still
# recovering quickly from one-off panics.
DOIP_BROKER_BACKOFF_MIN=2
DOIP_BROKER_BACKOFF_MAX=30
DOIP_BROKER_HEALTHY_S=30
# Bind-wait budget: DM cold-start on this platform measured up to ~70 s
# in worst-case ARXML signature-check builds. 120 s leaves headroom.
DOIP_BROKER_DM_WAIT_TICKS=240   # 240 * 0.5 s = 120 s
if [ -x "$DOIP_BROKER_BIN" ]; then
	(
		echo "DOIP_BROKER: waiting for ARA::DM to bind 172.16.2.60:13400"
		i=0
		while [ "$i" -lt "$DOIP_BROKER_DM_WAIT_TICKS" ]; do
			if netstat -an 2>/dev/null | grep -E '^udp4[[:space:]].*172\.16\.2\.60\.13400' >/dev/null; then
				break
			fi
			sleep 0.5
			i=$((i + 1))
		done
		if [ "$i" -ge "$DOIP_BROKER_DM_WAIT_TICKS" ]; then
			echo "DOIP_BROKER: ARA::DM never bound after $((DOIP_BROKER_DM_WAIT_TICKS / 2))s; starting broker anyway"
		fi
		echo "DOIP_BROKER: starting $DOIP_BROKER_BIN with respawn"
		backoff=$DOIP_BROKER_BACKOFF_MIN
		while true; do
			t_start=$(date +%s 2>/dev/null || echo 0)
			"$DOIP_BROKER_BIN" "$DOIP_BROKER_CFG" \
				> /dev/slog2/stdout 2>&1
			rc=$?
			t_end=$(date +%s 2>/dev/null || echo 0)
			uptime=$((t_end - t_start))
			if [ "$uptime" -ge "$DOIP_BROKER_HEALTHY_S" ]; then
				backoff=$DOIP_BROKER_BACKOFF_MIN
			else
				backoff=$((backoff * 2))
				[ "$backoff" -gt "$DOIP_BROKER_BACKOFF_MAX" ] && backoff=$DOIP_BROKER_BACKOFF_MAX
			fi
			echo "DOIP_BROKER: exited rc=$rc after ${uptime}s, restarting in ${backoff}s"
			sleep "$backoff"
		done
	) &
else
	echo "DOIP_BROKER: $DOIP_BROKER_BIN not found, skipping"
fi
