#!/bin/bash

LOGDIR=/log
HOBOTLOG=/usr/bin/hobot-log

function output_err()
{
	echo "ERR: $1"
	return 1
}

function output_info()
{
	echo "INFO: $1"
	return 0
}

function printk()
{
	local printk_level=$(cat /proc/sys/kernel/printk | awk '{print $1}')
	echo 9 > /proc/sys/kernel/printk && cat /proc/sys/kernel/printk | grep ^9 && echo $printk_level > /proc/sys/kernel/printk
	return $?
}

function alog_driver()
{
	zcat /proc/config.gz | grep CONFIG_BOOTLOADER_LOG=y || return 1
	ls /dev/log_main
	return $?
}

function log_progress()
{
	sleep 2
	env | grep LOGLEVEL=5 && env | grep TZ=CST-08:00 && \
	systemctl show-environment | grep LOGLEVEL=5 && systemctl show-environment | grep TZ=CST-08:00 && \
	ps -ef | grep log && \
	pgrep -ax logcat && \
	pgrep -ax syslogd && \
	pgrep -ax klogd && \
	ps -ef | grep hrut_remoteproc_log | grep bl31 && \
	ps -ef | grep hrut_remoteproc_log | grep bpu && \
	ps -ef | grep hrut_remoteproc_log | grep dsp && \
	ps -ef | grep hrut_remoteproc_log | grep mcu && \
	pgrep -ax hobot-log || return $?

	cat /proc/cmdline | grep -q dm-verity && {
		ps -ef | grep -v grep | grep hsm_log || output_err "hsm_log nonexist" || return 1
	}
	return 0
}

function usr_log()
{
	zcat /proc/config.gz | grep CONFIG_ANDROID_LOGGER=y || return 1
	file=$LOGDIR/usr/message
	if [ ! -f $file ]; then for i in $(seq 16); do if [ -f $file ]; then break; fi; dmesg | hblogger; done; fi
	hblogger -i  && \
	hblogger -m "test hblog tag" -tl verbose && \
	hblogger -m "test hblog tag" -tl debug && \
	hblogger -m "test hblog tag" -tl info && \
	hblogger -m "test hblog tag" -tl warn && \
	hblogger -m "test hblog tag" -tl err && \
	hblogger -m "test hblog tag" -tl fatal && \
	hblogger -m "test hblog" -l verbose && \
	hblogger -m "test hblog" -l debug && \
	hblogger -m "test hblog" -l info && \
	hblogger -m "test hblog" -l warn && \
	hblogger -m "test hblog" -l err && \
	hblogger -m "test hblog" -l fatal && \
	cat $file | grep "V/hblogger" | grep "test hblog tag" && \
	cat $file | grep "D/hblogger" | grep "test hblog tag" && \
	cat $file | grep "I/hblogger" | grep "test hblog tag" && \
	cat $file | grep "W/hblogger" | grep "test hblog tag" && \
	cat $file | grep "E/hblogger" | grep "test hblog tag" && \
	cat $file | grep "F/hblogger" | grep "test hblog tag" && \
	cat $file | grep "V/ " | grep "test hblog" && \
	cat $file | grep "D/ " | grep "test hblog" && \
	cat $file | grep "I/ " | grep "test hblog" && \
	cat $file | grep "W/ " | grep "test hblog" && \
	cat $file | grep "E/ " | grep "test hblog" && \
	cat $file | grep "F/ " | grep "test hblog" && \
	cat $file | grep -qE "^[0-9]{2}-[0-9]{2} [0-9]{2}:[0-9]{2}:[0-9]{2}.[0-9]{3}"
	return $?
}

function kernel_log()
{
	echo "test kernel" > /dev/kmsg && \
	echo "<4>test kernel" > /dev/kmsg && \
	echo "<6>test kernel" > /dev/kmsg && \
	ls $LOGDIR/kernel/message && \
	cat $LOGDIR/kernel/message | grep "test kernel" | grep -e info -e warn
	return $?
}

function mcu_log()
{
	ps -ef | grep hrut_remoteproc_log | grep mcu && \
	ls /log/mcu/message
	return $?
}

function vdsp_log()
{
	ps -ef | grep hrut_remoteproc_log | grep dsp && \
	ls /log/dsp0/message
	return $?
}

function bl31_log()
{
	zcat /proc/config.gz | grep CONFIG_BL31_LOG=y || return 1
	ps -ef | grep hrut_remoteproc_log | grep bl31 && \
	ls /log/bl31/message
	return $?
}

function bpu_log()
{
	ps -ef | grep hrut_remoteproc_log | grep bpu && \
	ls /log/bpu/message
	return $?
}

function uboot_log()
{
	zcat /proc/config.gz | grep CONFIG_BOOTLOADER_LOG=y || return 1
	ls -t $LOGDIR/uboot/archive/ | head -n 1 | grep -E "J*_Uboot-[0-9]{4}-[0-9]{4}_[0-9]{2}_[0-9]{2}_[0-9]{2}_[0-9]{2}_[0-9]{2}.*.Log"
	return $?
}

function hsm_log()
{
	cat /proc/cmdline | grep -q dm-verity && {
		ls -t $LOGDIR/hsm/archive/ | head -n 1 | grep -E "J*_Hsm-[0-9]{4}-[0-9]{4}_[0-9]{2}_[0-9]{2}_[0-9]{2}_[0-9]{2}_[0-9]{2}.*.Log" || return 1
	}
	return 0
}

function log_save_new_file()
{
	if [ -z "$(cat $LOGDIR/kernel/message | grep 'syslogd started')" ]; then
		output_info "kernel message information not enough"
		return 0
	fi
	if [ -z "$(cat $LOGDIR/usr/message | grep 'beginning')" ]; then
		output_info "usr message information not enough"
		return 0
	fi

	cat $LOGDIR/kernel/message | head -n 1 | grep "syslogd started" && \
	cat $LOGDIR/usr/message | head -n 1 | grep beginning
	return $?
}

function reset_count()
{
	file=$LOGDIR/reset_count.txt
	cat $file | tail -n 1
	if [ $(cat $file | wc -l) -ne 1 ]; then return 1; fi
	data=$(cat $file | grep -E "^[0-9]+$"); if [ -z "$data" ]; then return 1; fi
	if [ $data -gt 9999 ]; then return 1; fi; return 0
}

function reset_reson()
{
	file=$LOGDIR/reset_reason.txt && \
	cat $file | tail -n 2 && \
	grep "$(cat /etc/version)" $file > /dev/null && \
	grep -E "^[0-9]{4}-[0-9]{2}-[0-9]{2}-[0-9]{2}-[0-9]{2}-[0-9]{2}" $file > /dev/null
	return $?
}

function alog_pr_debug()
{
	DYNDBG_LOG_CTRL="module hblogger +pCfsc;module log +p" hblogger_dyndbg -m hblogger_dyndbg | grep hblogger_dyndbg
	return $?
}

# subfunction
function create_log_perf_data()
{
	# 65M /tmp/log_perf_data
	if [ ! -f /tmp/log_perf_data ]; then
		rm /tmp/log_perf_data* 2> /dev/null;
		for i in $(seq 1024); do echo AAAAAAAABBBBBBBBCCCCCCCCDDDDDDDDEEEEEEEEFFFFFFFFGGGGGGGGHHHHHHHHIIIIIIIIJJJJJJJJKKKKKKKKLLLLLLLLMMMMMMMMNNNNNNNNOOOOOOOOPPPPPPPP >> /tmp/log_perf_data_1; done;
		for i in $(seq 512); do cat /tmp/log_perf_data_1 >> /tmp/log_perf_data; done; rm /tmp/log_perf_data_1;
	fi
}

function alog_speed()
{
	# Ignore test case
	return 0
	create_log_perf_data

	rm $LOGDIR/usr/message.* $LOGDIR/usr/archive/* 2> /dev/null;
	cat /tmp/log_perf_data | busybox time hblogger 2> /tmp/alog_perf_time;
	time=$(awk '/real/{printf "%0.2f\n" ,$3}' /tmp/alog_perf_time);
	size=$(du $LOGDIR/usr | tail -n 1 | awk '{print $1}');
	echo $size $time | awk '{printf "speed: %0.2f MB/s\n", $1/$2/1024}' > /tmp/alog_perf_speed && cat /tmp/alog_perf_speed
	return $?
}

function syslog_speed()
{
	# Ignore test case
	return 0
	create_log_perf_data

	rm $LOGDIR/kernel/message.* $LOGDIR/kernel/archive/* 2> /dev/null;
	cat /tmp/log_perf_data | busybox time logger 2> /tmp/syslog_perf_time;
	time=$(awk '/real/{printf "%0.2f\n" ,$3}' /tmp/syslog_perf_time);
	size=$(du $LOGDIR/kernel | tail -n 1 | awk '{print $1}');
	echo $size $time | awk '{printf "speed: %0.2f MB/s\n", $1/$2/1024}' > /tmp/syslog_perf_speed && cat /tmp/syslog_perf_speed
	return $?
}

# subfunction
function kill_hobot_log_wait_done
{
	local k=0
	busybox killall hobot-log
	busybox killall hobot-log-start
	for k in $(seq 120); do if [ -z "$(pgrep -ax sleep | grep "sleep 600")" ]; then sleep 1; else break; fi; done
	sleep 2
	echo "kill_hobot_log_wait_done"
}

function kill_restart()
{
	busybox killall hrut_remoteproc_log && \
	busybox killall logcat && \
	busybox killall klogd && \
	busybox killall syslogd && sleep 3
	log_progress || return 1
	kill_hobot_log_wait_done
	log_progress
	return $?
}

function transfer_log()
{
	local log_size=$(cat $HOBOTLOG | grep ^ROTATESIZE= | head -n 1 | awk -F '=' '{print $2*1024}')
	if [ -z "$log_size" ]; then output_err "log_size is null"; return 1; fi

	if [ -z "$(ls $LOGDIR/kernel/archive 2> /dev/null)" ]; then output_info "kernel archive is empty"; return 0; fi
	# check whether the file exists
	ls $LOGDIR/kernel/archive | head -n 1 | grep -E "J*_Kernel-[0-9]{4}-[0-9]{4}_[0-9]{2}_[0-9]{2}_[0-9]{2}_[0-9]{2}_[0-9]{2}.*.Log" || output_err "$LOGDIR/kernel/archive no file found" || return 1
	# check whether the file size is larger than the log size
	ls -lS $LOGDIR/kernel/archive | grep -vw ^total | head -n 1 | grep -E "J*_Kernel-[0-9]{4}-[0-9]{4}_[0-9]{2}_[0-9]{2}_[0-9]{2}_[0-9]{2}_[0-9]{2}.*.Log" \
				| awk '{if($5 < '"$log_size"') {print; exit 1}}' || output_err "kernel max log_size is less than $log_size" || return 1

	if [ -z "$(ls $LOGDIR/usr/archive 2> /dev/null)" ]; then output_info "usr archive is empty"; return 0; fi
	# check whether the file exists
	ls $LOGDIR/usr/archive | head -n 1 | grep -E "J*_Usr-[0-9]{4}-[0-9]{4}_[0-9]{2}_[0-9]{2}_[0-9]{2}_[0-9]{2}_[0-9]{2}.*.Log" || output_err "$LOGDIR/usr/archive no file found" || return 1
	# check whether the file size is larger than the log size
	ls -lS $LOGDIR/usr/archive | grep -vw ^total | head -n 1 | grep -E "J*_Usr-[0-9]{4}-[0-9]{4}_[0-9]{2}_[0-9]{2}_[0-9]{2}_[0-9]{2}_[0-9]{2}.*.Log" \
				| awk '{if($5 < '"$log_size"') {print; exit 1}}' || output_err "user max log_size is less than $log_size" || return 1
	return 0
}

# subfunction
function backup_hobot_log
{
	if [ ! -f /tmp/hobot-log.back ]; then cp $HOBOTLOG /tmp/hobot-log.back; fi
}

# subfunction
function recover_hobot_log
{
	cp /tmp/hobot-log.back $HOBOTLOG && kill_hobot_log_wait_done
}

# subfunction
function outnumber()
{
	local usr_log_cnt=$(cat $HOBOTLOG | grep ^ROTATEGENS_USR= | head -n 1 | tr -d "ROTATEGENS_USR=")
	if [ -z "$usr_log_cnt" ]; then output_err "usr_log_cnt is inexistence"; return 1; fi

	#exit
	if [ $(ls $LOGDIR/usr/archive/ | wc -l) -ge $usr_log_cnt ]; then return 0; fi

	# generate message.1
	if [ ! -f "$LOGDIR/usr/message.1" ]; then
		create_log_perf_data
		cat /tmp/log_perf_data | hblogger
	fi

	for i in $(seq $(($usr_log_cnt + 10))); do
		# break
		if [ $(find $LOGDIR/usr/ -type f | wc -l) -gt $usr_log_cnt ]; then break; fi
		# create
		ls $LOGDIR/usr/message.$i &> /dev/null || cp $LOGDIR/usr/message.1 $LOGDIR/usr/message.$i
		if [ "$((i % 10))" == "0" ]; then sleep 1; fi
	done

	# transfer
	ls $LOGDIR/usr/message.* &> /dev/null && kill_hobot_log_wait_done

	return 0
}

function outnumber_remove()
{
	outnumber || return 1
	echo "latest file is $(ls -1t $LOGDIR/usr/archive/ | head -n 1)"

	local oldest_file=$(ls -1tr $LOGDIR/usr/archive/ | head -n 1)
	oldest_file=$(ls $LOGDIR/usr/archive/$oldest_file)
	cp $oldest_file $LOGDIR/usr/message.1; sync
	kill_hobot_log_wait_done
	if [ -f $oldest_file ]; then
		output_err "$oldest_file not deleted"
		return 1
	fi
	echo "latest file is $(ls -1t $LOGDIR/usr/archive/ | head -n 1)"

	return 0
}

function timesync_abnormal_outnumber_remove()
{
	outnumber || return 1
	echo "latest file is $(ls -1t $LOGDIR/usr/archive/ | head -n 1)"

	# simulate timesync failed
	local year=$(date +%Y)
	date -s "2000-$(date "+%m-%d %H:%M:%S")"

	# test twice or more
	local oldest_file
	for i in $(seq 2); do
		oldest_file=$(ls -1tr $LOGDIR/usr/archive/ | head -n 1)
		oldest_file=$(ls $LOGDIR/usr/archive/$oldest_file)
		cp $oldest_file $LOGDIR/usr/message.1; sync
		kill_hobot_log_wait_done
		if [ -f $oldest_file ]; then
			output_err "$oldest_file not deleted"
			date -s "$year-$(date "+%m-%d %H:%M:%S")"
			return 1
		fi
		echo "latest file is $(ls -1t $LOGDIR/usr/archive/ | head -n 1)"
	done

	# recover
	date -s "$year-$(date "+%m-%d %H:%M:%S")"
	return 0
}

function coredump_log()
{
	coredump_dir=$LOGDIR/coredump;
	backup_hobot_log
	sed -i "s/CORE_DUMP_LOG_DIR_SIZE=.*/CORE_DUMP_LOG_DIR_SIZE=102400 #KB/" $HOBOTLOG;
	mv $coredump_dir/ $coredump_dir.1/
	mkdir -p $coredump_dir/
	# each generates 10.6MB
	for i in $(seq 10); do coredump_create; done;
	kill_hobot_log_wait_done
	recover_hobot_log
	if [ $(du -s ${coredump_dir} | awk '{print $1}') -gt 102400 ]; then return 1; fi; return 0
}

function change_log_cnt_and_size()
{
	# the number increases, the size increases
	backup_hobot_log
	local new_usr_log_cnt=$(cat $HOBOTLOG | grep ^ROTATEGENS_USR= | head -n 1 | awk -F 'ROTATEGENS_USR=' '{print $2+5}')
	local new_log_size=$(cat $HOBOTLOG | grep ^ROTATESIZE= | head -n 1 | awk -F '=' '{print $2+512}')
	local new_log_size_byte=$(cat $HOBOTLOG | grep ^ROTATESIZE= | head -n 1 | awk -F '=' '{print ($2+512)*1024}')
	sed -i "s/^ROTATEGENS_USR=.*/ROTATEGENS_USR=$new_usr_log_cnt/" $HOBOTLOG;
	sed -i "s/^ROTATESIZE=.*/ROTATESIZE=$new_log_size/" $HOBOTLOG;
	cat $HOBOTLOG | grep ^ROTATEGENS_USR=
	cat $HOBOTLOG | grep ^ROTATESIZE=
	kill_hobot_log_wait_done && busybox killall logcat && sleep 2 && pgrep -ax logcat

	outnumber; if [ $? -ne 0 ]; then recover_hobot_log; return 1; fi
	ls -lS $LOGDIR/usr/archive | grep -vw ^total | head -n 6
	ls -lt $LOGDIR/usr/archive | grep -vw ^total | wc -l
	ls -lS $LOGDIR/usr/archive | grep -vw ^total | head -n 1 | awk '{if($5 < '"$new_log_size_byte"') {print; exit 1}}' || output_err "size err" || return 1
	ls -lt $LOGDIR/usr/archive | grep -vw ^total | wc -l | awk '{if($1 < '"$new_usr_log_cnt"') {print; exit 1}}' || output_err "count err" || return 1
	recover_hobot_log
	busybox killall logcat && sleep 2 && pgrep -ax logcat
}

function over_space_warn()
{
	backup_hobot_log
	sed -i "s/^ROTATEGENS_USR=.*/ROTATEGENS_USR=5000/" $HOBOTLOG;
	cat $HOBOTLOG | grep ^ROTATEGENS_USR=
	kill_hobot_log_wait_done
	dmesg | grep "part size is less then all log size" || return 1
	recover_hobot_log
	return 0
}

function rm_logdir_restart()
{
	# setprop syslog.start 0
	systemctl set-environment hobotlog_ready=0
	# rm $LOGDIR/* -rf
	kill_hobot_log_wait_done
	ls $LOGDIR/reset_count.txt || output_err "no reset_count.txt" || return 1
	ls $LOGDIR/reset_reason.txt || output_err "no reset_reason.txt" || return 1
	ls $LOGDIR/uboot/archive/J*_Uboot* || output_err "no uboot log file" || return 1
	ls $LOGDIR/kernel/message || output_err "no kernel message" || return 1
	ls $LOGDIR/usr/message || output_err "no usr message" || return 1
	ls $LOGDIR/mcu/message || output_err "no mcu message" || return 1
	ls $LOGDIR/dsp0/message || output_err "no dsp0 message" || return 1
	ls $LOGDIR/bl31/message || output_err "no bl31 message" || return 1
	ls $LOGDIR/bpu/message || output_err "no bpu message" || return 1

	return $ret
}

function pstore_log()
{
	zcat /proc/config.gz | grep CONFIG_PSTORE=y || return 1
	zcat /proc/config.gz | grep CONFIG_SCHED_LOGGER=y || return 1
	ls $LOGDIR/pstore/J*_Pstore* 2> /dev/null && return 0
	ls /sys/fs/pstore/sched-ramoops-0 || return 0
	backup_hobot_log
	sed -i '/local BOOTREASON/aBOOTREASON=$BOOTREASON-test' $HOBOTLOG
	# setprop syslog.start 0
	systemctl set-environment hobotlog_ready=0
	kill_hobot_log_wait_done
	recover_hobot_log
	ls $LOGDIR/pstore/J*_Pstore* || return 1
	return 0
}

function usage()
{
	#usage=$(cat log_test.sh | grep "function " | awk '{print $2}' | tr -s '()' ', ');echo $usage
	echo "Usage: log_test.sh <test_type>"
	echo "  Available test types: printk, alog_driver, log_progress, usr_log, kernel_log, mcu_log, vdsp_log, bl31_log, bpu_log, uboot_log, log_save_new_file, reset_count, reset_reson, alog_pr_debug, alog_speed, syslog_speed, kill_restart, transfer_log, outnumber_remove, timesync_abnormal_outnumber_remove, coredump_log, change_log_cnt_and_size, over_space_warn, rm_logdir_restart, pstore_log, hsm_log"
}

function main()
{
	if [ -z "$1" ]; then
		echo "No test type parameter provided!"
		usage
		exit 1
	fi

	echo "log test $1 ..."

	case "$1" in
	printk)
		printk
		;;
	alog_driver)
		alog_driver
		;;
	log_progress)
		log_progress
		;;
	usr_log)
		usr_log
		;;
	kernel_log)
		kernel_log
		;;
	mcu_log)
		mcu_log
		;;
	vdsp_log)
		vdsp_log
		;;
	bl31_log)
		bl31_log
		;;
	bpu_log)
		bpu_log
		;;
	uboot_log)
		uboot_log
		;;
	hsm_log)
		hsm_log
		;;
	log_save_new_file)
		log_save_new_file
		;;
	reset_count)
		reset_count
		;;
	reset_reson)
		reset_reson
		;;
	alog_pr_debug)
		alog_pr_debug
		;;
	alog_speed)
		alog_speed
		;;
	syslog_speed)
		syslog_speed
		;;
	kill_restart)
		kill_restart
		;;
	transfer_log)
		transfer_log
		;;
	outnumber_remove)
		outnumber_remove
		;;
	timesync_abnormal_outnumber_remove)
		systemctl stop systemd-timesyncd.service
		timesync_abnormal_outnumber_remove
		systemctl start systemd-timesyncd.service
		;;
	coredump_log)
		coredump_log
		;;
	change_log_cnt_and_size)
		change_log_cnt_and_size
		;;
	over_space_warn)
		over_space_warn
		;;
	rm_logdir_restart)
		rm_logdir_restart
		;;
	pstore_log)
		pstore_log
		;;
	*)
		echo "Invalid test type parameter!"
		usage
		exit 1
		;;
	esac

	ret=$?
	if [ $ret -eq 0 ]; then
		echo "log test $1 success"
	else
		echo "log test $1 failed"
	fi
	return $ret
}

if [ "$1" == "all" ]; then
	#set -e
	main printk
	main alog_driver
	main log_progress
	main usr_log
	main kernel_log
	main mcu_log
	main vdsp_log
	main bl31_log
	main bpu_log
	main uboot_log
	main hsm_log
	main log_save_new_file
	main reset_count
	main reset_reson
	main alog_pr_debug
	main alog_speed
	main syslog_speed
	main kill_restart
	main transfer_log
	main outnumber_remove
	main timesync_abnormal_outnumber_remove
	main coredump_log
	main change_log_cnt_and_size
	main over_space_warn
	main rm_logdir_restart
	main pstore_log
	exit 0
fi

main "$1"
