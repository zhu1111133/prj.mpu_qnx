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

echo "BSW: App initialization"

# Temporary remount to rw : to be fixed
mount -o remount,rw /opt/ /opt/

# Key inject APP
if [ -x /opt/app/secmanager/bin/keyinject_app ]; then
 	echo "KEYINJECT_APP: Found and executable, starting..."
 	nohup /opt/app/secmanager/bin/keyinject_app > /dev/slog2/stdout 2>&1 &
else
 	echo "KEYINJECT_APP: Not found or not executable, skipping."
fi

if [ -f /opt/vrte/etc/startup.sh ]; then
	echo "VRTE: startup found, executing..."
	/opt/vrte/etc/startup.sh
else
	echo "VRTE: startup not found"
fi

wait_for_if_up() {
    local iface="$1"
    local timeout=100
    local count=0
    while ! ifconfig "$iface" | grep -q "status: active"; do
        count=$((count + 1))
        if [ "$count" -ge "$timeout" ]; then
            echo "ERROR: $iface not up after $timeout seconds" >&2
            return 1
        fi
    done
    return 0
}

# Enable ARP on a specific VLAN interface if present
enable_vlan_arp() {
    local vlan_id="$1"
    local vlan_if="vlan${vlan_id}"

    if ifconfig "$vlan_if" > /dev/null 2>&1; then
        # Ensure interface is up before enabling ARP
        if wait_for_if_up "$vlan_if"; then
          if ! ifconfig "$vlan_if" arp; then
            echo "WARN: failed to enable ARP on $vlan_if" >&2
          fi
        else
          echo "WARN: VLAN interface $vlan_if not ready" >&2
        fi
    else
        echo "WARN: VLAN interface $vlan_if not found" >&2
    fi
}

# Helper function to add static ARP entry
add_arp_entry() {
	local ip="$1"
	local mac="$2"
	local vlan_id="$3"

	enable_vlan_arp "$vlan_id"
  
	if arp -s "$ip" "$mac"; then
		echo "ARP entry added: $ip -> $mac"
	else
		echo "ERROR: failed to add ARP entry for $ip -> $mac" >&2
	fi
}

# ARP setup based on project variant
buildinfo_file="/opt/buildinfo.txt"
if [ ! -r "$buildinfo_file" ]; then
	echo "ERROR: cannot read $buildinfo_file" >&2
else
	customer=$(grep '^CUSTOMER=' "$buildinfo_file" | cut -d= -f2)
	case "$customer" in
		pk2c)
			echo "Setting up ARP entries for variant $customer"
			add_arp_entry "192.168.12.1"  "AA:BB:CC:DD:00:01" "120"
			add_arp_entry "192.168.18.1" "AA:BB:CC:DD:00:01" "180"
			add_arp_entry "172.31.11.4"  "AA:BB:CC:DD:00:04" "110"
			add_arp_entry "172.31.11.10" "AA:BB:CC:DD:00:10" "110"
			add_arp_entry "172.31.14.4"  "AA:BB:CC:DD:00:04" "140"
			;;
		l42p)
			echo "Setting up ARP entries for variant $customer"
			add_arp_entry "172.31.18.4"  "AA:BB:CC:DD:00:04" "180"
			add_arp_entry "172.31.11.10" "AA:BB:CC:DD:00:10" "110"
			add_arp_entry "172.31.14.4"  "AA:BB:CC:DD:00:04" "140"
			;;
		*)
			echo "ERROR: unsupported customer variant: $customer" >&2
			;;
	esac
fi
