#!/bin/bash
echo 0 >/sys/devices/system/bpu/bpu0/devfreq/28108000.bpu/device/power_level

echo -2 >/sys/devices/system/bpu/bpu0/devfreq/28108000.bpu/device/power_level
bpu_freq=$(cat /sys/devices/system/bpu/bpu0/devfreq/28108000.bpu/cur_freq)
if [[ $bpu_freq -eq 666670000 ]];then
    echo "BPU_freq_2 : Setup successful  PASS"
else
    echo "BPU_freq_2 : Setup failure FAIL"
fi

echo 1 >/sys/devices/system/bpu/bpu0/devfreq/28108000.bpu/device/power_level

exit 0
