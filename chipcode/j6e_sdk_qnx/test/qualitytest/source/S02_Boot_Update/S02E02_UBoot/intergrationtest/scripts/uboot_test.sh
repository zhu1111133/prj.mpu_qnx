#!/bin/bash 
set -x

test_dir=/app/testcase/S02_Boot_Update/S02E02_UBoot/testsuit/
handle_error() {
    echo "Error occurred. Exit testing."
    exit 1
}

trap 'handle_error' ERR

uboot_test_all () {
	cat /etc/version
	if [ $? -ne 0 ];then
		exit 1
	fi
	sleep 1

	cat /log/uboot/archive/* | grep "Starting kernel"
	if [ $? -ne 0 ];then
		exit 1
	fi
	sleep 1
}
while getopts ":i:" opt; do
  case $opt in
    i)
      test_mode=$OPTARG
      ;;
    \?)
      echo "Invalid option: -$OPTARG" >&2
      ;;
  esac
done

case $test_mode in 
	"all")
		echo "uboot test mode [$test_mode]"
		uboot_test_all
		;;
	*)
		echo "uboot test mode [none]"
		echo "no test to be run, exit"
		exit 0
        ;;
esac
