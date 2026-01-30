#!/bin/sh
UNAME=$(uname)

if [ "${UNAME}" = "Linux" ]; then
        if cat "/proc/cmdline" | grep -q "hobotboot.secureboot=1"; then
                /usr/bin/hobot-log-start hsm
        else
                systemctl stop hobot-log-hsm.service
        fi
elif [ "${UNAME}" = "QNX" ]; then
        if cat /sys/class/boardinfo/cmdline | grep -q "hobotboot.secureboot=1"; then
                /system/bin/hobot-log-start hsm &
                [ -d /tmp/initrc ] || mkdir -p /tmp/initrc
                echo "$!" > /tmp/initrc/$$.pid
        fi
fi
