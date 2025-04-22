#!/bin/bash
case_direction="/app/testcase/S09_VPS/testsuite/scripts"
string=$(${case_direction}/j6x_isp_test_case.sh --list)
start_case="1v_cpe0_tp_mode0_slot00_4k"
end_case="4v_cpe0_ddr_mode0_slot04050607_4k_dummy"

function search_index {
	temp=${string%%"$1"*}
	number=$(echo $temp | awk -F'[][]' '{print $(NF-1)}')
	echo $number
}

start=$(search_index $start_case)
end=$(search_index $end_case)
echo $start
echo $end
ret=0

for i in $(seq $((start)) $((end))); do
	echo =====================$i vapi==========================
	dmesg -C
        ${case_direction}/j6x_isp_test_case.sh --run $i -api=0
	ret=$?
	if [[ $ret -ne 0 ]];then echo "ERROR!!! case index: $i, vapi, ret=$ret" ;exit 1;fi

	# echo =====================$i hbn ==========================
	# dmesg -C
    # ${case_direction}/j6x_isp_test_case.sh --run $i -api=1
	# ret=$?
    # if [[ $ret -ne 0 ]];then echo "ERROR!!! case index: $i, vapi, ret=$ret" ;exit 1;fi
done

