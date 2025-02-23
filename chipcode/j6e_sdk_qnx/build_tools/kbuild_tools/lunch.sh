#!/bin/bash

# cd ${HR_TOP_DIR}/device/horizon

function export_chip()
{
	export REL_CHIP=${BoardConfig%%_*}
	if [ $REL_CHIP = "j6p" ] || [ $REL_CHIP = "j6e" ] || [ $REL_CHIP = "j6m" ];then
		export CHIP_DIR=j6
	else
		export CHIP_DIR=${REL_CHIP}
	fi
}

function lunch()
{
	local chip_list=`ls ${HR_TOP_DIR}/device/horizon/`
	for chip in ${chip_list}
	do
		tmp_config=""
		echo -e "\033[32m$(echo $chip | tr '[a-z]' '[A-Z]')\033[0m"
		tmp_config=$(cat ${HR_TOP_DIR}/device/horizon/${chip}/defconfig/list_defconfig)

		DEFCONFIG_ARRAY+=(${tmp_config})
		for config in ${tmp_config}
		do
			echo "        ${INDEX} ---> ${config}"
			INDEX=$(($INDEX+1))
		done

	done

	echo
	echo -n "Which would you like?  "
	read answer

	if (echo -n $answer | grep -q -e "^[0-9][0-9]*$")
	then
		if [ $answer -le ${#DEFCONFIG_ARRAY[@]} -a $answer -gt 0 ]
		then
			export BoardConfig=${DEFCONFIG_ARRAY[$(($answer))]}
			export_chip
			return
		fi
	fi

	echo
	echo "Invalid lunch combo: $answer"
	exit
}

DEFCONFIG_ARRAY=""
selection=
INDEX=1

echo

lunch
