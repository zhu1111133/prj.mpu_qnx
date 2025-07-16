#!/bin/bash
declare -i pre_lock_status=0
declare -i lock_status=0
echo "Max96793 disable tx streaming by default"
i2ctransfer -f -y 4 w3@0x42 0x00 0x02 0x03
while true
do
        sleep 0.1
        reg_ctrl3=$(i2ctransfer -f -y 4 w2@0x42 0x00 0x13 r1 2>&1)
        if [[ "$reg_ctrl3" == *"Error"* ]]; then
            echo "Access max96793 failed 0"
                exit 1
        fi
        decimal_value0=$(printf "%d" "$reg_ctrl3")
        decimal_value0=$((decimal_value0>>3))
        lock_status=$(( decimal_value0 & 0x01 ))
        if [ $pre_lock_status -ne $lock_status ]; then
                if [ $lock_status -eq 0 ]; then
                        echo "Max96793 unlocked, disable tx streaming"
                        i2ctransfer -f -y 4 w3@0x42 0x00 0x02 0x03
                else
                        echo "Max96793 locked, sleep 1s then try to recover video"
                        sleep 1
                        echo "Max96793 enable tx streaming"
                        i2ctransfer -f -y 4 w3@0x42 0x00 0x02 0x43
                fi
        fi
        pre_lock_status=lock_status
done