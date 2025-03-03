#!/bin/bash
waitfor /sys/kernel/debug/reboot_reason 3
waitfor /proc/bootloader_log 3
/system/bin/hobot-log &
sleep 1
waitfor /sys/class/remoteproc/remoteproc1/log 3
waitfor /sys/class/remoteproc/remoteproc0/log 3
waitfor /proc/bpu0_msg 3
/system/bin/hobot-log-start dsp0 &
/system/bin/hobot-log-start mcu &
/system/bin/hobot-log-start qnx &
/system/bin/hobot-log-start qnx_app &
/system/bin/hobot-log-start bpu &
/system/bin/hobot-log-start bl31 &
