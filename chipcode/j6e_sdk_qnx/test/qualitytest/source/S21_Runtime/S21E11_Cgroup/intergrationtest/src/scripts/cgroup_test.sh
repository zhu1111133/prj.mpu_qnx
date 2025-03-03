#!/bin/sh
shell_path=$(
    cd "$(dirname "$0")" || exit 1
    pwd
)

run_ret=
cpu_rate=20
cpu_core=$(($(grep -c processor /proc/cpuinfo) - 1))
test_num=1
ti=0

while [ $ti -lt ${test_num} ]; do
    if [ "$1" = "code" ]; then
        # test cpu/cpuset
        echo "test $1 cpu/cpuset"
        "${shell_path}"/../bin/hbcgrouptest -c $cpu_rate -C $cpu_core &
        run_ret=$?
        if [ $run_ret -ne 0 ]; then
            echo "failed to test $1 cpu/cpuset"
            exit 1
        fi

        echo "verify $1 cpu/cpuset"
        "${shell_path}"/cgroup_verify.sh cpu $cpu_rate $cpu_core
        run_ret=$?
        if [ $run_ret -ne 0 ]; then
            echo "failed to verify $1 cpu/cpuset"
            exit 1
        fi

    elif [ "$1" = "script" ]; then
        # test cpu/cpuset
        echo "test $1 cpu/cpuset"
        "${shell_path}"/hb_cgroup.sh -c 20 -C 3
        run_ret=$?
        if [ $run_ret -ne 0 ]; then
            echo "failed to test $1 cpu/cpuset"
            exit 1
        fi

        echo "verify $1 cpu/cpuset"
        "${shell_path}"/cgroup_verify.sh cpu
        run_ret=$?
        if [ $run_ret -ne 0 ]; then
            echo "failed to verify $1 cpu/cpuset"
            exit 1
        fi

    else
        echo "invaild args"
    fi

    ti=$((ti + 1))
done
