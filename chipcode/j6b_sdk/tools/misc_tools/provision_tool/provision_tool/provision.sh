#!/bin/ksh

provision_mode="debug"
provision_step=""

function burn_efuse
{
	if [ ! -f /userdata/efuse_map.bin.enc ];then
		echo "/userdata/efuse_map.bin.enc is not exist"
		exit 1
	fi
	echo "set ${provision_mode} mode"
	provision_tool --prov-set-mode ${provision_mode}
	provision_tool --get-lifecycle
	echo "prov-efusemap"
	provision_tool --prov-efusemap /userdata/efuse_map.bin.enc
	rm /userdata/efuse_map.bin.enc
	sync
	if [[ x"${provision_mode}" == x"debug" ]];then
		echo "keep-autosense-reset"
		provision_tool --keep-autosense-reset
	fi
}

if [[ x"$1" == x"release" ]];then
	provision_mode="release"
fi

provision_step=$2
if [[ x"${provision_step}" != x"burn_efuse" ]];then
	echo "invalid provision step"
	exit 1
fi

if [[ x"${provision_mode}" == x"release" ]];then
	echo 1 > /sys/kernel/debug/pd_notify/gpio_notify
else
	echo 0 > /sys/kernel/debug/pd_notify/gpio_notify
fi

if [[ x"${provision_step}" == x"burn_efuse" ]];then
	burn_efuse
else
	echo "invalid provision step"
fi

if [[ x"${provision_mode}" == x"release" ]];then
	echo 0 > /sys/kernel/debug/pd_notify/gpio_notify
fi

reboot
