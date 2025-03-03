#!/bin/bash

/usr/hobot/bin/ts2phc -c /dev/ptp0 -s eth0 generic --ts2phc.channel 0
#config rtc
devmem 0x33000080 32 0x0
sleep 2
# 获取第二个值
result=$(cat /sys/class/ptp/ptp0/fifo | awk '{print $2}')

# 判断result是否为空值或者非数字
if [ -z "$result" ]; then
  echo "/sys/class/ptp/ptp0/fifo中未找到有效值"
  exit 1
fi

if ! echo "$result" | grep -qE '^[0-9]+$'; then
  echo "/sys/class/ptp/ptp0/fifo中的值不是一个数字"
  exit 1
fi

echo $result
