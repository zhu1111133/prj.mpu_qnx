#!/bin/bash
img_path=".."
dfu_path=""

check_status() {
    if [[ $2 == *"Download done"* ]]; then
        echo "download '$1' success"
    else
        echo "$2"
        exit 1
    fi
}

function goto
{
    label=$1
    cmd=$(sed -n "/$label:/{:a;n;p;ba};" $0 | grep -v ':$')
    eval "$cmd"
    exit
}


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

goto select_option

select_option:
echo "Please select one option:"
echo "1. Flash KDS"
echo "2. Clear NVM"
echo "3. Exit"
read -p "" option
echo "."

if [ $option == 1 ]; then
    goto flash_kds
elif [ $option == 2 ]; then
    goto clear_nvm
elif [ $option == 3 ]; then
    echo "-------------- exit dfu flash, please reboot your board. --------------"
    goto end
else
    echo "invalid option !!!!"
    echo "."
    goto select_option
fi

flash_kds:
echo "flash kds block would change the board id. please enter yes to continue, and other words to back."
read -p "" permit

if [ $permit == "yes" ]; then
    echo "please input KDS image file that matches your board: kds_xxxx.img"
    read kds_img

    echo "------------ start download kds ------------"
    # DFU download kds image
    output=$(dfu-util -d,3652:6620  -a 3 -D "$kds_img" ${dfu_path} 2>&1)
    check_status "kds.img" "$output"
    echo "-------------- download success --------------"
fi
goto select_option

clear_nvm:
echo "are you sure to clear all nvm data? please enter yes to continue, and other words to back."
read -p "" permit

if [ $permit == "yes" ]; then
    echo "-------------- start clear nvm --------------"
    # DFU clear nvm image
    output=$(dfu-util -d,3652:6620  -a 4 -D "./nvm_default.img" ${dfu_path} 2>&1)
    check_status "nvm_default.img" "$output"
    echo "-------------- download success --------------"
fi
goto select_option

end:
