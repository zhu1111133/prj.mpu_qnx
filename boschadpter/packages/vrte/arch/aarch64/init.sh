#!/bin/ksh
board_id_file="/sys/class/boardinfo/adc_boardid"
default_board_id="unknown"

ota_mode_sign_file="/ota/ota_mode_signature.txt"
default_ota_mode_sign="0000"

asw_start_script="/asw/target_dir/start.sh"
asw_start_log="/asw/target_dir/start.log"

vrte_start_script="/opt/vrte/etc/startup.sh"
vrte_start_log="/opt/vrte/etc/start.log"

#assign default values
board_id="$default_board_id"
ota_mode_sign="$default_ota_mode_sign"

# Get the board_id
if [ -r "$board_id_file" ]; then
    tmp=$(tr -d ' \n' < "$board_id_file")
    if [ -n "$tmp" ]; then
        board_id="$tmp"
    fi
fi
echo "board_id: $board_id"

# Get the ota_mode_sign
if [ -r "$ota_mode_sign_file" ]; then
    tmp=$(tr -d ' \n' < "$ota_mode_sign_file")
    if [ -n "$tmp" ]; then
        ota_mode_sign="$tmp"
    fi
fi
echo "ota_mode_sign: $ota_mode_sign"

# Decide the system mode
if [ "$ota_mode_sign" = "ABFC" ]; then
    echo "FOTA SOFTWARE MODE, skipping ASW"
    # Acknowledge OTA_MODE
    if ! echo "FDE8" > "$ota_mode_sign_file" 2>/dev/null; then
        echo "Warning: cannot write to $ota_mode_sign_file"
    fi
else
    echo "DEFAULT SOFTWARE MODE"

    # reset to default mode   
    if ! echo "$default_ota_mode_sign" > "$ota_mode_sign_file" 2>/dev/null; then
        echo "Warning: cannot write to $ota_mode_sign_file"
    fi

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
    echo "KEYINJECT_APP: Set ownership to 6001:6001 for /opt/app/secmanager/bin and /opt/app/secmanager/etc"
    echo "KEYINJECT_APP: Found and executable, starting..."
    on -T keyinject_app_t -u 6001:6001 nohup /opt/app/secmanager/bin/keyinject_app > /dev/slog2/stdout 2>&1 &
    sleep 1 && pidin users | grep keyinject_app | while read pid uid gid name; do
    echo "KEYINJECT_APP: pid=$pid uid=$uid gid=$gid name=$name"
    done
else
    echo "KEYINJECT_APP: Not found or not executable, skipping."
fi

# Start VRTE
case "$board_id" in
    0x7|0x17)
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