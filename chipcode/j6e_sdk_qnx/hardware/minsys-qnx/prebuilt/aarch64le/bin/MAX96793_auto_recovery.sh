#!/bin/bash
while true
do
	sleep 0.1
	link_reg=$(i2ctransfer -f -y 4 w2@0x42 0x00 0x13 r1 2>&1)
	if [[ "$link_reg" == *"Error"* ]]; then
	    echo "Access max96793 failed 0"
		exit 1
	fi
	decimal_value0=$(printf "%d" "$link_reg")
	lock_status=$(( decimal_value0 & 0x08 ))
	if [ $lock_status -eq 0 ]; then
		echo "Max96793 unlocked"
		while true
		do
			sleep 0.1
			link_reg=$(i2ctransfer -f -y 4 w2@0x42 0x00 0x13 r1 2>&1)
			if [[ "$link_reg" == *"Error"* ]]; then
				echo "Access max96793 failed 1"
				exit 1
			fi
			decimal_value0=$(printf "%d" "$link_reg")
			lock_status=$(( decimal_value0 & 0x08 ))
			if [ $lock_status -eq 8 ]; then
				echo "Max96793 Recovery Success"
				#disable 793 mipiout
				i2ctransfer -f -y 4 w3@0x42 0x00 0x02 0x03
				sleep 0.1
				#enable 793 mipiout
				i2ctransfer -f -y 4 w3@0x42 0x00 0x02 0x43
				break
			fi
		done
	fi
done
