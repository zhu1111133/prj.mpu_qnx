#!/bin/bash
bin_path=""
dfu_path=""
mcu_bin=""

# replace with your image path: /path/to/your/img_packages
default_bin_path="out/j6e/evm"

if [ $# -eq 0 ]; then
    echo "using default path: $default_bin_path"
    bin_path="$default_bin_path"
else
    bin_path="$1"
fi

if [ x$2 != x"" ];then
    dfu_path="-p $2"
fi

if [ -z "$bin_path" ]; then
    echo "Usage: $0 /path/to/your/binpath"
    exit 0
fi

check_status() {
    if [[ $2 == *"Download done"* ]]; then
        echo "download '$1' success"
    else
        echo "$2"
        exit 1
    fi
}

get_mcu_img() {
    if [[ $1 == *"J6M EVM V1.0"* ]]; then
        mcu_bin="J6M_MCU_EVM_V1.0.bin"
    elif [[ $1 == *"J6M Matrix V1.0"* ]]; then
        mcu_bin="J6M_MCU_Matrix_V1.0.bin"
    elif [[ $1 == *"J6M Matrix V2.0"* ]]; then
        mcu_bin="J6M_MCU_Matrix_V2.0.bin"
    elif [[ $1 == *"J6M Matrix V1.1"* ]]; then
        mcu_bin="J6M_MCU_Matrix_V1.1.bin"
    elif [[ $1 == *"J6M SIP_Matrix V1.0"* ]]; then
        mcu_bin="J6M_MCU_SIP_Matrix_V1.0.bin"
    elif [[ $1 == *"J6M SIP_Matrix V1.1"* ]]; then
        mcu_bin="J6M_MCU_SIP_Matrix_V1.1.bin"
    elif [[ $1 == *"J6M SIP_Matrix V2.0"* ]]; then
        mcu_bin="J6M_MCU_SIP_Matrix_V2.0.bin"
    elif [[ $1 == *"J6M Matrix_GALAXY V1.1"* ]]; then
        mcu_bin="J6M_MCU_Matrix_GALAXY_V1.1.bin"
    elif [[ $1 == *"J6E EVM V1.0"* ]]; then
        mcu_bin="J6E_MCU_EVM_V1.0.bin"
    elif [[ $1 == *"J6E Matrix V1.0"* ]]; then
        mcu_bin="J6E_MCU_Matrix_V1.0.bin"
    elif [[ $1 == *"J6E Matrix V2.0"* ]]; then
        mcu_bin="J6E_MCU_Matrix_V2.0.bin"
    elif [[ $1 == *"J6E Matrix V1.1"* ]]; then
        mcu_bin="J6E_MCU_Matrix_V1.1.bin"
    elif [[ $1 == *"J6E SIP_Matrix V1.0"* ]]; then
        mcu_bin="J6E_MCU_SIP_Matrix_V1.0.bin"
    elif [[ $1 == *"J6E SIP_Matrix V1.1"* ]]; then
        mcu_bin="J6E_MCU_SIP_Matrix_V1.1.bin"
    elif [[ $1 == *"J6E SIP_Matrix V2.0"* ]]; then
        mcu_bin="J6E_MCU_SIP_Matrix_V2.0.bin"
    elif [[ $1 == *"J6E Galaxy V1.0"* ]]; then
        mcu_bin="J6E_MCU_Galaxy_V1.0.bin"
    elif [[ $1 == *"J6M Brandy V1.0"* ]]; then
        mcu_bin="J6M_MCU_Brandy_V1.0.bin"
    elif [[ $1 == *"J6M Brandy V2.0"* ]]; then
        mcu_bin="J6M_MCU_Brandy_V2.0.bin"
    elif [[ $1 == *"J6E SIP_Starfish V1.0"* ]]; then
        mcu_bin="J6E_MCU_SIP_Starfish_V1.0.bin"
    elif [[ $1 == *"J6E SIP_Starfish V2.0"* ]]; then
        mcu_bin="J6E_MCU_SIP_Starfish_V2.0.bin"
    elif [[ $1 == *"J6M SIP_Starfish V2.0"* ]]; then
        mcu_bin="J6M_MCU_SIP_Starfish_V2.0.bin"
    else
        echo "!! no mcu interface or mcu interface not support now !!"
        echo "!! run dfu-util -l to check your board type and add it in this script !!"
        exit 1
    fi
}

# bootrom dfu, start sbl
echo "------------ start download sbl ------------"
output=$(dfu-util -d,3652:6610 -a 0 -D "$bin_path/cmd_load_sbl" ${dfu_path} 2>&1)
check_status "$bin_path/cmd_load_sbl" "$output"
output=$(dfu-util -d,3652:6610 -a 0 -D "$bin_path/sbl.pkg" ${dfu_path} 2>&1)
check_status "$bin_path/sbl.pkg" "$output"
output=$(dfu-util -d,3652:6610 -a 0 -D "$bin_path/cmd_exit" ${dfu_path} 2>&1)
check_status "$bin_path/cmd_exit" "$output"
echo "waiting for sbl start..."
sleep 5


# start spl
echo "------------ start download spl ------------"
output=$(dfu-util -d,3652:6620 -a 0 -D "$bin_path/u-boot-spl_ddr.bin" ${dfu_path} -R 2>&1)
check_status "$bin_path/u-boot-spl_ddr.bin" "$output"
echo "waiting for spl start..."
sleep 3

# start mcu
echo "------------ start download mcu ------------"
output=$(dfu-util ${dfu_path} -l 2>&1)
get_mcu_img "$output"
output=$(dfu-util -d,3652:6620 -a 0 -D "$bin_path/$mcu_bin" ${dfu_path} -R 2>&1)
check_status "$bin_path/$mcu_bin" "$output"
echo "waiting for mcu start..."
sleep 20

# sbl dfu, start uboot
echo "------------ start download bl31 optee uboot ------------"
output=$(dfu-util -d,3652:6625 -a 0 -D "$bin_path/hobot-j6e-bl31.dtb" ${dfu_path} 2>&1)
check_status "$bin_path/hobot-j6e-bl31.dtb" "$output"
output=$(dfu-util -d,3652:6625 -a 1 -D "$bin_path/bl31.bin" ${dfu_path} 2>&1)
check_status "$bin_path/bl31.bin" "$output"
output=$(dfu-util -d,3652:6625 -a 2 -D "$bin_path/tee-pager_v2.bin" ${dfu_path} 2>&1)
check_status "$bin_path/tee-pager_v2.bin" "$output"
output=$(dfu-util -d,3652:6625 -a 3 -D "$bin_path/u-boot.bin" ${dfu_path} -R 2>&1)
check_status "$bin_path/u-boot.bin" "$output"

echo "------------ download all success, start uboot... ------------"
