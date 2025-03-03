#!/bin/bash

systemctl unset-environment LD_PRELOAD

[ -e /sys/kernel/debug/reboot_reason/reboot_reason ] && echo 0xdead0001 > /sys/kernel/debug/reboot_reason/reboot_reason

for file in /sys/devices/platform/soc/*.wdt/reboot_handle; do
  if [ -e "$file" ]; then
    echo 1 > "$file"
  fi
done
