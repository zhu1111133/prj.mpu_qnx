#!/bin/bash

# ====================================================================================
#                           INTRODUCTION
# ====================================================================================
# This script only supports one test bin one time!
#
# arg1 is saved for killall,
# arg2-3 is forwarded to gpu_test_helper.sh, where killall is applied
# arg4-5 is forwarded to gpu_test_helper.sh, where test will run without being killed
# ====================================================================================

script_dir="NA"
random_wait_time=1
test_helper_script_name=gpu_test_helper.sh

function prepare_envirment()
{
	# 1. obtaion and enter shell script dir
	script_dir="$(cd "$(dirname "$0")" && pwd)"
	cd $script_dir
	# 2. generate random wait time
	random_wait_time=$((num % 10 + 1))
	# 3. get test bin name
	test_bin_name=$1
}

function run_case()
{
	echo "sleep time $i(s) = $random_wait_time"

	./$test_helper_script_name $2 $3 > /dev/null &

	sleep $random_wait_time

	killall $1 && {
		echo "killall $1"
	}

	./$test_helper_script_name $4 $5 || {
		echo "gpu exit test failed"
		exit 1
	}
}

main()
{
	# 1. prepare_envirment
	prepare_envirment $*

	# 2. run case
	run_case $*

}

main $*