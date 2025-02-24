#!/bin/sh

loop_num=5
verify_type=$1
core_num=$(grep -c processor /proc/cpuinfo)


if [ $verify_type = "cpu" ]; then
	# sleep 1
	i=1
	set_cpu=$2
	set_core=$3
	cpu_rec=""
	cpu_sum=0
	cpu_avg=0
	cpuset_rec=""
	irix_cpu_lower=$((set_cpu - 5))
	irix_cpu_upper=$((set_cpu + 5))
	solaris_cpu_lower=0
	solaris_cpu_upper=$((set_cpu / core_num + 5))
	cpu_ret=1
	cpuset_ret=1
	test_pid=$(top -b -n 1 |grep "hbcgrou" |grep -v grep |grep -E '\bR\b|\bD\b' |awk '{print $1}')
	while [ $i -le ${loop_num} ]; do
		# since qemu/j6 EVM's top may display comm line incompletely, so grep "hbcgrou"
		# state_out=$(top -b -n 1 |grep "hbcgrou" |grep -v grep |grep "\bR\b")
		top -b -n 1 |grep "hbcgrou" |grep -v grep |grep "\bR\b" > /dev/null 2>&1
		ret=$?
		# make sure test app is running
		# if [ x"$state_out" != x"" ]; then
		if [ "$ret" -eq 0 ]; then
			cpu_usage_col=$(top -b -n 1 |grep "%CPU" |awk 'NR==1{for(i=1;i<=NF;i++)if($i~/%CPU/){print i}}')
			# echo "cpu_usage_col: $cpu_usage_col"
			cpu_usage=$(top -b -n 1 |grep "hbcgrou" |grep -v grep | awk -vcol="$cpu_usage_col" '$col > 0 {print $col}')
			# remove %
			cpu_usage=${cpu_usage%\%}
			cpu_usage=$(echo "$cpu_usage" | awk -F'.' '{print $1}')
			cpu_usage=$((cpu_usage))
			cpu_sum=$((cpu_sum + cpu_usage))
			# cpu_sum=$(echo "$cpu_sum + $cpu_usage" | bc)
			# echo "cpu_usage: $cpu_usage"
			cpu_core=$(cat /proc/${test_pid}/task/${test_pid}/status |grep Cpus_allowed_list |awk '{print $2}')
			# echo "cpu: $cpu_usage"
			# echo "cpu_sum: $cpu_sum"
			# echo "core: $cpu_core"

			if [ "$cpuset_ret" = "0" ] || [ "$cpu_core" = "$set_core" ]; then
				cpuset_ret=0
			fi
			cpu_rec="$cpu_rec $cpu_usage"
			cpuset_rec="$cpuset_rec $cpu_core"
		fi
		i=$((i + 1))
	done

	# kill cgroup_test process if exist
	if [ x"$test_pid" != x"" ]; then
		kill -9 ${test_pid}
	fi

	cpu_avg=$((cpu_sum / loop_num))
	# echo "cpu_avg: $cpu_avg"
	echo "cpu_avg: ${cpu_avg}, solaris_low: ${solaris_cpu_lower}, solaris_high: ${solaris_cpu_upper}, irix_low: ${irix_cpu_lower}, irix_high: ${irix_cpu_upper}"
	cpu_ret=$(echo ${cpu_avg} ${solaris_cpu_lower} ${solaris_cpu_upper} ${irix_cpu_lower} ${irix_cpu_upper} 0 1 | awk '{if(($2<=$1 && $1<=$3) || ($4<=$1 && $1<=$5)) {printf"%d\n",$6} else {printf"%d\n",$7}}')

	if [ "$cpu_ret" = "0" ] && [ "$cpuset_ret" = "0" ]; then
		exit 0
	else
		if [ x"$cpu_ret" != x"0" ]; then
			echo "Failed to verify cpu"
			echo "cpu record: $cpu_rec"
			echo "cpu sum: $cpu_sum"
			echo "cpu average: $cpu_avg"
		fi
		if [ x"$cpuset_ret" != x"0" ]; then
			echo "Failed to verify cpuset"
			echo "cpuset record: $cpuset_rec"
		fi
		exit 1
	fi
else
	echo "verify_type is null"
fi
