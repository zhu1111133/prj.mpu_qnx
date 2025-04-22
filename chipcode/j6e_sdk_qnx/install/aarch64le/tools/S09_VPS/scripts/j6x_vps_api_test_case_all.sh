#!/bin/bash

RED='\033[1;31m'
GREEN='\033[0;32m'
RESET='\033[0m'
first_arg=$1 #获取第一个参数

if [ -z "$first_arg" ]; then
    echo -e "\n${GREEN}*******************api_test_hb_vpm********************${RESET}";
    /app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh j6_api_test_hb_vpm

    echo -e "\n${GREEN}***************api_test_service_hb_vpm****************${RESET}";
    /app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh j6_api_test_service_hb_vpm
fi

if [ -z "$first_arg" ] || [ "$first_arg" == "p" ]; then
    echo -e "\n${GREEN}******************vps_api_param_test******************${RESET}";
    script_path="/app/testcase/S09_VPS/testsuite/scripts/j6x_vps_api_param_test_case.sh"
    case_list=$("$script_path" --list)

    IFS=$'\n' read -d '' -r -a case_names <<< "$(echo "$case_list" | tail -n +2 | cut -d']' -f2-)"

    for test_case in "${case_names[@]}"; do
        test_case=$(echo "$test_case" | sed 's/^[[:space:]]*//')
        "$script_path" "$test_case"
        echo
        echo
    done

else
    echo -e "${RED}script exec failed!!! unsupported fist_arg: $first_arg ${RESET}";
fi
