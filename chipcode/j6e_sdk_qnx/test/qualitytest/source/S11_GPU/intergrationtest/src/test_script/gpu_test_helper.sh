#!/bin/bash

# ==================================================================
#                           INTRODUCTION
# ==================================================================
# Each time this script is invoked,
# it generates a file with an unique name,
# and a copy of subsequent test logs is saved to the file.
# After the test is complete, this script checks the file for
# "keywords" to determine if the case ran successfully.
# exit 0, if case success
# exit 1, if case failed
#
# This script runs the specified test case, including:
# 1. arm test:
#    a. egl      (wayland   , gbm)
#    b. gles     (wayland   , gbm)
#    c. opencl   (gbm)
#    d. vulkan   (none)
# 2. cts test:
#    a. gles     (wayland)
#    b. vulkan   (nullws)
#    c. opencl   (gbm)
# 3. special test:
#    a. hardware_count_dump
# ==================================================================

# cts test version prefix
cts_version_prefix=r50_

# test type
arm_gbm_test=winsys_gbm
arm_wayland_test=winsys_wayland
vk_nullws=vk_nullws
vk_headless=vk_headless
vk_wayland=vk_wayland
gles_wayland=gles_wayland
gles_wayland_cts=${gles_wayland}_cts
gles_wayland_sub_cts=${gles_wayland}_sub_cts
opencl_cts=opencl_cts
hwc_dump=hwc_dump

# cts test bin path prefix
cts_test_path_prefix_gles=${cts_version_prefix}openglcts_
cts_test_path_opencl=${cts_version_prefix}openclcts
cts_test_path_prefix_vulkan=${cts_version_prefix}vulkancts_

# test bin name
arm_test_egl=mali_egl_integration_tests
arm_test_gles=mali_gles_integration_suite
arm_test_opencl=mali_cl_unit
cl_simple_example=mali_cl_simple_example
cts_test_gles=glcts
cts_sub_test_gles=cts-runner
cts_test_vulkan=deqp-vk
cts_test_opencl=opencl_conformance_tests.sh
ddk_hwcount_dump_test=gpu_performance_dump.sh

# test path
arm_test_path=/app/testcase/S11_GPU/bin/arm_test
cts_test_path=/cicdtest/gpu_test
ddk_hwcount_dump_test_path=${cts_test_path}/gpu_performance_dump

# arm_test dma buffer helper ko name
arm_test_dma_exporter_ko_name=dma-buf-test-exporter

# log name
log_name=NA

prepare_envirment()
{
	# enter gpu cicd test directory
	cd ${cts_test_path}
	# mkdir test log dir
	test_log_path=$cts_test_path/test_log
	mkdir -p $test_log_path
	# get unique time
	time_now=$(date "+%Y-%m-%d-%H:%M:%S.%N")
	# Prevent log file size too big(1000M)
	log_dir_size=$(du $test_log_path -sh | grep -oE '^[0-9]+')
	echo $log_dir_size
	if [ $log_dir_size -gt 1000 ];then
		echo "log file size is too big(>1000M), delet them!"
		rm -rf $test_log_path/*
	fi

	# modprobe gpu test helper ko
	lsmod | grep $arm_test_dma_exporter_ko_name || {
		modprobe $arm_test_dma_exporter_ko_name
	}

	# prepare weston
	pgrep -l weston-desktop- || {
		killall seatd > /dev/null 2>&1 &
		killall weston > /dev/null 2>&1 &
		mount -o rw,remount /usr/hobot
		source /app/sample/S83_Sample/S83E04_Module/display_sample/script/server_env.sh
		seatd &
		sleep 2
		dpkg -l | grep libinput10 || {
			apt install -y libinput10
			dpkg -l | grep libinput10 || {
				sleep 2
				apt install -y libinput10
			}
			dpkg -l | grep libinput10 || {
				sleep 2
				apt install -y libinput10
			}
		}
		dpkg -l | grep libpixman-1-0 || {
			apt install -y libpixman-1-0
			dpkg -l | grep libpixman-1-0 || {
				sleep 2
				apt install -y libpixman-1-0
			}
			dpkg -l | grep libpixman-1-0 || {
				sleep 2
				apt install -y libpixman-1-0
			}
		}
		dpkg -l | grep libcairo2 || {
			apt install -y libcairo2
			dpkg -l | grep libcairo2 || {
				sleep 2
				apt install -y libcairo2
			}
			dpkg -l | grep libcairo2 || {
				sleep 2
				apt install -y libcairo2
			}
		}
		weston -c /app/sample/S83_Sample/S83E04_Module/display_sample/cfg/weston_hdmi0.ini --continue-without-input > /dev/null &
		sleep 2
	}
	source /app/sample/S83_Sample/S83E04_Module/display_sample/script/client_env.sh 1
}

judge_arm_test_pass()
{
	if [ ! -f "$test_log_path/$log_name" ];then
		echo $test_log_path/$log_name
		echo "log file is inexistence!"
		exit 1
	fi
	grep -E -r '[1-9]+[0-9]*\s+tests failed|\s0    tests passed|All 0 tests passed' $test_log_path/$log_name && {
		echo "case failed"
		rm $test_log_path/$log_name
		exit 1
	}
}

judge_cts_test_pass()
{
	if [ ! -f "$test_log_path/$log_name" ];then
		echo "log file is inexistence!"
		exit 1
	fi
	grep -E -r 'Failed:\s*0/[1-9]+[0-9]*\s*\(0.0%\)' $test_log_path/$log_name || {
		echo "case failed"
		rm $test_log_path/$log_name
		exit 1
	}
}

judge_opencl_cts_test_pass()
{
	if [ ! -f "$test_log_path/$log_name" ];then
		echo "log file is inexistence!"
		exit 1
	fi

	grep -r "opencl cts test failed!!!" $test_log_path/$log_name && {
		echo "case failed"
		rm $test_log_path/$log_name
		exit 1
	}

	grep -r "test_start" $test_log_path/$log_name || {
		echo "case failed"
		rm $test_log_path/$log_name
		exit 1
	}
}

do_hwc_dump_test()
{
	hwc_dump_test_retry_num=20

	for i in $(seq $hwc_dump_test_retry_num)
	do
		/app/sample/S83_Sample/S83E04_Module/gpu_sample/gles/camera_calibration_4v_with_stitch/camera_calibration_4v_with_stitch \
			--win_width=896 --win_height=896 --benchmark=10 &
		./$ddk_hwcount_dump_test -r 13  | tee $test_log_path/$log_name

		grep -ni "gpu_hwc_id" $test_log_path/$log_name || {
			echo "Try get gpu hwc info failed, try again? Retry num: ${i}"
			rm $test_log_path/$log_name
			sleep 2
			continue
		}

		echo "GPU hardware count info perfetto dump suceess"
		rm $test_log_path/$log_name
		exit 0
	done

	exit 1
}

run_case()
{
	case_name=$1
	log_name=${case_name}-${time_now}.txt
	shift
	echo "$case_name $* $log_name"
	case $case_name in
		# arm egl test
		"${arm_gbm_test}_${arm_test_egl}")
			cd $arm_test_path/${arm_gbm_test}
			./$arm_test_egl $* | tee $test_log_path/$log_name
			judge_arm_test_pass
			;;
		"${arm_wayland_test}_${arm_test_egl}")
			cd $arm_test_path/${arm_wayland_test}
			./$arm_test_egl $* | tee $test_log_path/$log_name
			judge_arm_test_pass
			;;
		# arm gles test
		"${arm_gbm_test}_${arm_test_gles}")
			cd $arm_test_path/${arm_gbm_test}
			./$arm_test_gles $* | tee $test_log_path/$log_name
			judge_arm_test_pass
			;;
		"${arm_wayland_test}_${arm_test_gles}")
			cd $arm_test_path/${arm_wayland_test}
			./$arm_test_gles $* | tee $test_log_path/$log_name
			judge_arm_test_pass
			;;
		# arm opencl test
		"${arm_gbm_test}_${arm_test_opencl}")
			cd $arm_test_path/${arm_gbm_test}
			./$arm_test_opencl $* | tee $test_log_path/$log_name
			judge_arm_test_pass
			;;
		# cts wayland gles test cts
		"${gles_wayland_cts}")
			cd ${cts_test_path_prefix_gles}${gles_wayland}
			./$cts_sub_test_gles $* | tee $test_log_path/$log_name
			judge_cts_test_pass
			;;
		# cts wayland gles test glcts cts
		"${gles_wayland_sub_cts}")
			cd ${cts_test_path_prefix_gles}${gles_wayland}
			./$cts_test_gles $* | tee $test_log_path/$log_name
			judge_cts_test_pass
			;;
		# cts nullws vulkan test
		"${vk_nullws}")
			cd ${cts_test_path_prefix_vulkan}${vk_nullws}/vulkancts/modules/vulkan
			./$cts_test_vulkan $* | tee $test_log_path/$log_name
			judge_cts_test_pass
			;;
		# cts opencl test
		"${opencl_cts}")
			cd ${cts_test_path_opencl}
			./$cts_test_opencl $* | tee $test_log_path/$log_name
			judge_opencl_cts_test_pass
			;;
		"${hwc_dump}")
			cd $ddk_hwcount_dump_test_path
			do_hwc_dump_test
			;;
		*)
			echo "Unknow test: $case_name, exiting..."
			exit 1
		;;
	esac
	rm -f $test_log_path/$log_name
	echo `pwd`
}

main()
{
	# 1. prepare_envirment
	prepare_envirment

	# 2. run case
	run_case $*

}

main $*