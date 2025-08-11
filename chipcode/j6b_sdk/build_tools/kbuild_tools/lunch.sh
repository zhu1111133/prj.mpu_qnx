#!/bin/bash

# cd ${HR_TOP_DIR}/device/horizon

function lunch()
{
	local chip_list=`ls ${HR_TOP_DIR}/device/horizon/`
	for chip in ${chip_list}
	do
		tmp_config=""
		tmp_config=$(cat ${HR_TOP_DIR}/device/horizon/${chip}/defconfig/list_defconfig)

		for config in ${tmp_config}
		do
			echo "        ${INDEX} ---> ${config}"

			DEFCONFIG_ARRAY+=(${chip}/${config})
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
			Config=${DEFCONFIG_ARRAY[$(($answer))]}
			export BoardConfig=${Config#*/}
			export CHIP_DIR=${Config%/*}
			export REL_CHIP=${BoardConfig%%_*}
			echo "export BoardConfig=${BoardConfig}" > ${HR_TOP_DIR}/out/.env
			echo "export CHIP_DIR=${CHIP_DIR}" >> ${HR_TOP_DIR}/out/.env
			echo "export REL_CHIP=${REL_CHIP}" >> ${HR_TOP_DIR}/out/.env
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

mkdir -p ${HR_TOP_DIR}/out/
lunch
