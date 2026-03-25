#!/bin/ksh

param=""
type="-emu-rpmb"

content=$(cat /sys/class/boardinfo/cmdline)
secureboot_value=$(echo $content | awk -F'hobotboot.secureboot=' '{print $2}' | awk '{print $1}')

if [[ -n "$secureboot_value" && "$secureboot_value" != "0" ]]; then
	dbg_hex=$(provision_tool --debug_ctrl_read | awk '{print $2}')

	dbg_bit=$(( (0x${dbg_hex} >> 2) & 1 ))

	lifecycle=$(provision_tool --get-lifecycle | awk '{print $2}')

	if [ "$dbg_bit" -eq 0 ] && [ "$lifecycle" -ge 4 ]; then
        type=""
    fi
fi

/system/sbin/tee-supplicant${type}  -d "/dev/teepriv0" &
[ -d /tmp/initrc ] || mkdir -p /tmp/initrc
echo "$!" > /tmp/initrc/$$.pid

exit 0
