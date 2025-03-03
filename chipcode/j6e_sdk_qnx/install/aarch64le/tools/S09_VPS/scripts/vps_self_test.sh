#!/bin/bash
sh_file=
start_idnex=
end_index=
sh_folder="/app/testcase/S09_VPS/testsuite/scripts"

function search_end_index {
	temp=$(${sh_folder}/${sh_file} --list)
	number=$(echo $temp | awk -F'[][]' '{print $(NF-1)}')
	echo $number
}

function search_index {
	temp=$(${sh_folder}/${sh_file} --list)
	temp=${temp%%"$1"*}
	number=$(echo $temp | awk -F'[][]' '{print $(NF-1)}')
	echo $number
}

if [[ -z "$1" ]]; then
	echo "Usage: vps_self_test.sh ***.sh start_index end_index"
	echo "eg: vps_self_test.sh j6x_isp_test_case.sh 1 20"
else
	sh_file=$1
	start_index=$2
	end_index=$3
fi

if [[ -z "$2" || -z "$3" ]]; then
	start_index=1
	end_index=$(search_end_index)
fi
echo $start_index $end_index

for i in $(seq $((start_index)) $((end_index))); do
	${sh_folder}/${sh_file} --run $i
	ret=$?
	if [[ $ret -ne 0 ]];then echo "ERROR!!! sh_file: $sh_file: case index: $i ret=$ret" ;exit 1;fi
done
