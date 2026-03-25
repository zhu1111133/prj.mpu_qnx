#!/bin/ksh

if cat "/sys/class/boardinfo/soc_name" | grep -q "J6E" || cat "/sys/class/boardinfo/soc_name" | grep -q "J6M"; then
	if cat "/proc/cmdline" | grep -q "secureboot=1" && [ "$(provision_tool --get-lifecycle | awk '{print $2}')" -eq "3" ]; then
		rm /userdata/data/tee/*
	fi
elif cat "/sys/class/boardinfo/soc_name" | grep -q "J6P" || cat "/sys/class/boardinfo/soc_name" | grep -q "J6H"; then
	if cat "/proc/cmdline" | grep -q "secureboot=1" && [ "$(provision_tool --get-lifecycle | awk '{print $2}')" -eq "2" ]; then
		rm /userdata/data/tee/*
	fi
elif cat "/sys/class/boardinfo/soc_name" | grep -q "J6B";then
	if cat "/sys/class/boardinfo/cmdline" | grep -vq "secureboot=1";then
		touch /userdata/tmp/hobot_optee_reefs_reinit_finished
		exit 0
	fi

	if [ ! -f "/userdata/lifecycle" ];then
		provision_tool --get-lifecycle > /userdata/lifecycle
		sync
		touch /userdata/tmp/hobot_optee_reefs_reinit_finished
		exit 0
	fi
	last_lifecycle=`cat /userdata/lifecycle`
	cur_lifecycle=`provision_tool --get-lifecycle`
	if [ x"$last_lifecycle" != x"$cur_lifecycle" ];then
		rm /userdata/data/tee/*
		sync
		for i in $(seq 0 9); do [ -S /userdata/tmp/storage_socket ] && break; sleep 1; done; [ -S /userdata/tmp/storage_socket ] && \
		provision_tool --get-lifecycle > /userdata/lifecycle &
		sync
	fi

	touch /userdata/tmp/hobot_optee_reefs_reinit_finished
fi
