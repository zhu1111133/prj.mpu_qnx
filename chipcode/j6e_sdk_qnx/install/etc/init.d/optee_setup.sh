#!/bin/sh

/system/sbin/tee-supplicant-qnx.sh

content=$(cat /sys/class/boardinfo/cmdline)
secureboot_value=$(echo $content | awk -F'hobotboot.secureboot=' '{print $2}' | awk '{print $1}')

if [ -z "$secureboot_value" ]; then
    echo "The value of hobotboot.secureboot is NULL, board is no security"
elif [ "$secureboot_value" = "0" ]; then
    echo "The value of hobotboot.secureboot is 0, board is no security"
else
    echo "The value of hobotboot.secureboot is not 0, board is security"
    echo "Optee setup start"
    # mkdosfs /dev/hd0.7CFCAC52-2035-5B40-9333-F4B1C087E9AD.22
    # mount -t dos /dev/hd0.7CFCAC52-2035-5B40-9333-F4B1C087E9AD.22 /data
    # io-sock -m fdt -m phy_fdt -d eqos -m realtek -o bootverbose
    mkdir /userdata/optee
    touch /userdata/optee/storage_socket;chmod 777 /userdata/optee/storage_socket
    touch /userdata/optee/userkeylist; chmod 777 /userdata/optee/userkeylist
    touch /userdata/optee/userkeylist_tmp; chmod 777 /userdata/optee/userkeylist_tmp
    hb_st_server &
    echo "Optee setup end"
fi

exit 0
