#!/bin/bash

err=0
blacklist_paths=("/dev/autofs" "/dev/block" "/dev/bsg" "/dev/char"\
		 "/dev/disk" "/dev/dri" "/dev/full" "/dev/kmsg"\
		 "/dev/mapper" "/dev/mqueue" "/dev/net" "/dev/disk"\
		 "/dev/pts" "/dev/urandom" "/dev/random" "/dev/zero"\
		 "/dev/null" "/dev/usb-ffs" "/dev/snd" "/dev/shm" "/dev")

dev_check() {
	local dev=$1

	for tmp in "${blacklist_paths[@]}"; do
		if [[ "$dev" == "$tmp"* ]]; then
			return 0
		fi
	done
	return 1
}

for file in /dev; do
	skip_check=false
	if [ "$skip_check" == false ] && [ -d "$file" ]; then
	find "$file" -maxdepth 1 -group root | while read -r file; do
		if [ -L "$file" ]; then
			continue
		fi
		permissions=$(stat -c "%A" "$file")

		if [[ ${permissions:7:1} == "r" ]]; then
			dev_check "${file}"
			if [[ $? -eq 1 ]]; then
				((err++))
				echo "Error: $file has read permission for others ($permissions)"
			fi
		fi

		if [[ ${permissions:8:1} == "w" ]]; then
			dev_check "${file}"
			if [[ $? -eq 1 ]]; then
				((err++))
				echo "Error: $file has write permission for others ($permissions)"
			fi
		fi

		if [[ ${permissions:9:1} == "x" ]]; then
			dev_check "${file}"
			if [[ $? -eq 1 ]]; then
				((err++))
				echo "Error: $file has execute permission for others ($permissions)"
			fi
		fi

	done
	fi
done

if [ "$err" -ne 0 ]; then
    echo "err count $err"
    exit 1
fi

echo "dac check success"
exit 0
