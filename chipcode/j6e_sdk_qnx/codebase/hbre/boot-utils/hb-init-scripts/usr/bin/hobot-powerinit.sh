#!/bin/bash

chmod a-w /sys/devices/system/cpu/cpu*/online
echo 300000 > /sys/power/pm_freeze_timeout

exit 0
