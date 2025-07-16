#!/bin/bash
img_path="."
dfu_path=""

check_status() {
    if [[ $2 == *"Download done"* ]]; then
        echo "download '$1' success"
    else
        echo "$2"
        exit 1
    fi
}

echo "please input disk image file: flash_disk_xxxx.img"
read -p "" disk_img

# bootrom dfu, start hsm
echo "------------ start download hsm ------------"
output=$(dfu-util -d,3652:6610 -a 0 -D "$img_path/cmd_load_hsmfw_ohp" ${dfu_path} 2>&1)
check_status "$img_path/cmd_load_hsmfw" "$output"
output=$(dfu-util -d,3652:6610 -a 0 -D "$img_path/hsmfw_se_ohp_hr.pkg" ${dfu_path} 2>&1)
check_status "$img_path/hsmfw_se.pkg" "$output"
output=$(dfu-util -d,3652:6610 -a 0 -D "$img_path/cmd_exit_hsmfw_ohp" ${dfu_path} 2>&1)
check_status "$img_path/cmd_exit_hsmfw" "$output"
echo "waiting for hsm start..."
sleep 5

# start sbl
echo "------------ start download sbl ------------"
output=$(dfu-util -d,3652:6615 -a 0 -D "$img_path/fpt.img" ${dfu_path} -R 2>&1)
check_status "$img_path/fpt.img" "$output"
sleep 3
output=$(dfu-util -d,3652:6615 -a 0 -D "$img_path/keyimage_ohp.img" ${dfu_path} -R 2>&1)
check_status "$img_path/keyimage_ohp.img" "$output"
sleep 3
output=$(dfu-util -d,3652:6615 -a 0 -D "$img_path/SBL.img" ${dfu_path} -R 2>&1)
check_status "$img_path/SBL.img" "$output"
sleep 3
output=$(dfu-util -d,3652:6615 -a 0 -D "$img_path/hsmrca_ohp_hr.pkg" ${dfu_path} -R 2>&1)
check_status "$img_path/hsmrca_ohp_hr.pkg" "$output"
echo "waiting for sbl start..."
sleep 5

# download disk
echo "------------ start download disk ------------"
output=$(dfu-util -d,3652:6620  -a 1 -D "$disk_img" ${dfu_path} 2>&1)
check_status "disk.img" "$output"
echo "-------------- download success, please reboot your board. --------------"
