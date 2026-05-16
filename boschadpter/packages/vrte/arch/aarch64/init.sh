#!/bin/ksh
board_id_file="/sys/class/boardinfo/adc_boardid"
default_board_id="unknown"

# SRAM OTA mode flag address and expected FOTA signature
sram_ota_flag_addr="0x3FFFF000"
fota_signature="0xA6A6A6A6"

asw_start_script="/asw/target_dir/start.sh"
asw_start_log="/asw/target_dir/start.log"

vrte_start_script="/opt/vrte/etc/startup.sh"
vrte_start_log="/opt/vrte/etc/start.log"

#assign default values
board_id="$default_board_id"
ota_mode_sign="0x00000000"

# Get the board_id
if [ -r "$board_id_file" ]; then
    tmp=$(tr -d ' \n' < "$board_id_file")
    if [ -n "$tmp" ]; then
        board_id="$tmp"
    fi
fi
echo "board_id: $board_id"

# Get the OTA mode flag from SRAM
if command -v devmem >/dev/null 2>&1; then
    # Read 32-bit value from SRAM at 0x3FFFF000
    ota_mode_sign=$(devmem "$sram_ota_flag_addr" 32 2>/dev/null)
    if [ -n "$ota_mode_sign" ]; then
        echo "ota_mode_sign (from SRAM): $ota_mode_sign"
    else
        echo "Warning: failed to read SRAM at $sram_ota_flag_addr, defaulting to 0x00000000"
        ota_mode_sign="0x00000000"
    fi
else
    echo "Warning: devmem command not found, cannot read SRAM, defaulting to 0x00000000"
    ota_mode_sign="0x00000000"
fi

# Decide the system mode
if [ "$ota_mode_sign" = "$fota_signature" ]; then
    echo "FOTA SOFTWARE MODE (SRAM flag=$fota_signature), skipping ASW"
else
    echo "DEFAULT SOFTWARE MODE (SRAM flag=$ota_mode_sign)"

    # start ASW
    if [ -x "$asw_start_script" ]; then
		echo "ASW: startup found, executing..."
        nohup "$asw_start_script" -3 >/dev/null 2>&1 &
    else
        echo "ASW startup not found: $asw_start_script"
    fi
fi

# BSW APP initialization
echo "BSW: App initialization"

# Temporary remount to rw : to be fixed
mount -o remount,rw /opt 2>/dev/null

# Key inject APP
if [ -x /opt/app/secmanager/bin/keyinject_app ]; then
    chmod -R 550 /opt/app/secmanager/bin
    chmod -R 550 /opt/app/secmanager/etc
    chown -R 6001:6001 /opt/app/secmanager/bin
    chown -R 6001:6001 /opt/app/secmanager/etc
    echo "KEYINJECT_APP: Found and executable, starting..."
    on -T keyinject_app_t -u 6001:6001 nohup /opt/app/secmanager/bin/keyinject_app > /dev/slog2/stdout 2>&1 &
    #sleep 1 && pidin users | grep keyinject_app | while read pid uid gid name; do
    #echo "KEYINJECT_APP: pid=$pid uid=$uid gid=$gid name=$name"
    #done
else
    echo "KEYINJECT_APP: Not found or not executable, skipping."
fi

# Start VRTE
case "$board_id" in
    0x2288028|0x2290028)
		echo "1-Box configuration, Enable vRTE"
		if [ -x "$vrte_start_script" ]; then
			echo "VRTE startup found, executing..."
        	nohup "$vrte_start_script" -3 > /dev/null 2>&1 &
    	else
        	echo "VRTE start not found: $vrte_start_script"
    	fi
		;;
	*)
        echo "2-Box configuration, Do Not Enable vRTE"
		;;
esac