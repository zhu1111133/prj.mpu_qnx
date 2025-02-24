#!/bin/bash
insmod /app/testcase/S17_SOC_System/S17E02_CPU/script/hb_a78_sbist.ko


# step1
cat /sys/cpu-sbist/case_start | grep 0

if [ $? -eq 0 ]; then
    echo "cat /sys/cpu-sbist/case_start success"
else
    echo "cat /sys/cpu-sbist/case_start failed"
    exit 1
fi

cat /sys/cpu-sbist/case_end | grep 126

if [ $? -eq 0 ]; then
    echo "cat /sys/cpu-sbist/case_end success"
else
    echo "cat /sys/cpu-sbist/case_end failed"
    exit 1
fi

# step2
echo 1 > /sys/cpu-sbist/case_start
cat /sys/cpu-sbist/case_start | grep 1

if [ $? -eq 0 ]; then
    echo "cat /sys/cpu-sbist/case_start success"
else
    echo "cat /sys/cpu-sbist/case_start failed"
    exit 1
fi

echo 125 > /sys/cpu-sbist/case_end
cat /sys/cpu-sbist/case_end | grep 125

if [ $? -eq 0 ]; then
    echo "cat /sys/cpu-sbist/case_end success"
else
    echo "cat /sys/cpu-sbist/case_end failed"
    exit 1
fi

# step3
echo 0 > /sys/cpu-sbist/case_start
cat /sys/cpu-sbist/case_start | grep 0

if [ $? -eq 0 ]; then
    echo "cat /sys/cpu-sbist/case_start success"
else
    echo "cat /sys/cpu-sbist/case_start failed"
    exit 1
fi

echo 126 > /sys/cpu-sbist/case_end
cat /sys/cpu-sbist/case_end | grep 126

if [ $? -eq 0 ]; then
    echo "cat /sys/cpu-sbist/case_end success"
else
    echo "cat /sys/cpu-sbist/case_end failed"
    exit 1
fi

# step4
echo 100 > /sys/cpu-sbist/case_interval
cat /sys/cpu-sbist/case_interval | grep 100

if [ $? -eq 0 ]; then
    echo "cat /sys/cpu-sbist/case_interval success"
else
    echo "cat /sys/cpu-sbist/case_interval failed"
    exit 1
fi

# step4
echo 100 > /sys/cpu-sbist/case_interval
cat /sys/cpu-sbist/case_interval | grep 100

if [ $? -eq 0 ]; then
    echo "cat /sys/cpu-sbist/case_interval success"
else
    echo "cat /sys/cpu-sbist/case_interval failed"
    exit 1
fi

# step5
cat /sys/cpu-sbist/disabled | grep 0

if [ $? -eq 0 ]; then
    echo "cat /sys/cpu-sbist/disabled success"
else
    echo "cat /sys/cpu-sbist/disabled failed"
    exit 1
fi

# step7
echo 1 > /sys/cpu-sbist/fault_injection

sleep 1

cat /log/bl31/message | grep "EL3 Core0 stl onl test failed"
if [ $? -eq 0 ]; then
    echo "echo 1 > /sys/cpu-sbist/fault_injection success"
else
    echo "Core0 echo 1 > /sys/cpu-sbist/fault_injection failed"
    exit 1
fi

cat /log/bl31/message | grep "EL3 Core1 stl onl test failed"
if [ $? -eq 0 ]; then
    echo "echo 1 > /sys/cpu-sbist/fault_injection success"
else
    echo "Core1 echo 1 > /sys/cpu-sbist/fault_injection failed"
    exit 1
fi

cat /log/bl31/message | grep "EL3 Core2 stl onl test failed"
if [ $? -eq 0 ]; then
    echo "echo 1 > /sys/cpu-sbist/fault_injection success"
else
    echo "Core2 echo 1 > /sys/cpu-sbist/fault_injection failed"
    exit 1
fi

cat /log/bl31/message | grep "EL3 Core3 stl onl test failed"
if [ $? -eq 0 ]; then
    echo "echo 1 > /sys/cpu-sbist/fault_injection success"
else
    echo "Core3 echo 1 > /sys/cpu-sbist/fault_injection failed"
    exit 1
fi

cat /log/bl31/message | grep "EL3 Core4 stl onl test failed"
if [ $? -eq 0 ]; then
    echo "echo 1 > /sys/cpu-sbist/fault_injection success"
else
    echo "Core4 echo 1 > /sys/cpu-sbist/fault_injection failed"
    exit 1
fi

cat /log/bl31/message | grep "EL3 Core5 stl onl test failed"
if [ $? -eq 0 ]; then
    echo "echo 1 > /sys/cpu-sbist/fault_injection success"
else
    echo "Core5 echo 1 > /sys/cpu-sbist/fault_injection failed"
    exit 1
fi


# step8
echo 0 > /sys/cpu-sbist/fault_injection
truncate -s 0 /log/bl31/message
sleep 1

cat /log/bl31/message | grep "EL3 Core0 stl onl test failed"
if [ $? -eq 1 ]; then
    echo "echo 1 > /sys/cpu-sbist/fault_injection success"
else
    echo "Core0 echo 1 > /sys/cpu-sbist/fault_injection failed"
    exit 1
fi

cat /log/bl31/message | grep "EL3 Core1 stl onl test failed"
if [ $? -eq 1 ]; then
    echo "echo 1 > /sys/cpu-sbist/fault_injection success"
else
    echo "Core1 echo 1 > /sys/cpu-sbist/fault_injection failed"
    exit 1
fi

cat /log/bl31/message | grep "EL3 Core2 stl onl test failed"
if [ $? -eq 1 ]; then
    echo "echo 1 > /sys/cpu-sbist/fault_injection success"
else
    echo "Core2 echo 1 > /sys/cpu-sbist/fault_injection failed"
    exit 1
fi

cat /log/bl31/message | grep "EL3 Core3 stl onl test failed"
if [ $? -eq 1 ]; then
    echo "echo 1 > /sys/cpu-sbist/fault_injection success"
else
    echo "Core3 echo 1 > /sys/cpu-sbist/fault_injection failed"
    exit 1
fi

cat /log/bl31/message | grep "EL3 Core4 stl onl test failed"
if [ $? -eq 1 ]; then
    echo "echo 1 > /sys/cpu-sbist/fault_injection success"
else
    echo "Core4 echo 1 > /sys/cpu-sbist/fault_injection failed"
    exit 1
fi

cat /log/bl31/message | grep "EL3 Core5 stl onl test failed"
if [ $? -eq 1 ]; then
    echo "echo 1 > /sys/cpu-sbist/fault_injection success"
else
    echo "Core5 echo 1 > /sys/cpu-sbist/fault_injection failed"
    exit 1
fi

exit 0