#!/bin/bash

#清空内核打印
dmesg -C

#确保eth0 up
ifconfig eth0 192.168.0.66 netmask 255.255.255.0
sleep 0.5

# 检查logcat服务是否开启
if ps aux | grep -w "logcat$" | grep -v "\-"; then
    echo "Logcat service is enabled"
else
    echo "The logcat service is being started"
    logcat &
    #wait for logcat up
    sleep 2
fi

# 检查stl_service服务是否开启
if ps aux | grep -q "[s]tl_service"; then
    echo "stl_service service is enabled"
else
    echo "stl_service is not started and is being started..."
    stl_service &
fi


#wait for service up
sleep 5


# 注入fsm parity
stl_service_tool -F 1 -m 460 -f 7 -c 111 -s 1
sleep 0.5
ecc=$(dmesg | grep "moduleid:460, eventid:1" | wc -l)

if [ $ecc -ge 2 ] ; then
  echo "test xpcs fsm parity inject success"
  fsm_parity_result=0
else
  echo "test xpcs fsm parity inject failed"
  fsm_parity_result=1
fi

sleep 0.5
dmesg -C
sleep 0.5


# 注入fsm timeout
stl_service_tool -F 1 -m 460 -f 7 -c 111 -s 2
sleep 0.5

dpp=$(dmesg | grep "moduleid:460, eventid:10" | wc -l)

if [ $dpp -ge 2 ] ; then
  echo "test xpcs fsm timeout inject success"
  fsm_timeout_result=0
else
  echo "test xpcs fsm timeout inject failed"
  fsm_timeout_result=1
fi

sleep 0.5
dmesg -C
sleep 0.5

# 注入interface timeout
stl_service_tool -F 1 -m 460 -f 7 -c 111 -s 3
sleep 0.5

dpp=$(dmesg | grep "moduleid:460, eventid:10" | wc -l)

if [ $dpp -ge 2 ] ; then
  echo "test xpcs interface timeout inject success"
  interface_timeout_result=0
else
  echo "test xpcs interface timeout inject failed"
  interface_timeout_result=1
fi

sleep 0.5
dmesg -C
sleep 0.5


# 注入DPP
stl_service_tool -F 1 -m 460 -f 7 -c 111 -s 4
sleep 0.5

dpp=$(dmesg | grep "moduleid:460, eventid:1" | wc -l)

if [ $dpp -ge 2 ] ; then
  echo "test xpcs dpp inject success"
  dpp_result=0
else
  echo "test xpcs dpp inject failed"
  dpp_result=1
fi

sleep 0.5
dmesg -C
sleep 0.5


# 注入CSR
stl_service_tool -F 1 -m 460 -f 7 -c 111 -s 5
sleep 0.5

dpp=$(dmesg | grep "moduleid:460, eventid:9" | wc -l)

if [ $dpp -ge 2 ] ; then
  echo "test xpcs CSR inject success"
  csr_result=0
else
  echo "test xpcs CSR inject failed"
  csr_result=1
fi

sleep 0.5
dmesg -C
sleep 0.5

#总结
if [ $fsm_parity_result -eq 0 ] && [ $fsm_timeout_result -eq 0 ] && [ $interface_timeout_result -eq 0 ] && [ $dpp_result -eq 0 ] && [ $csr_result -eq 0 ]; then
  echo "test eth0 xpcs stl success!"
  exit 0
else
	echo "test eth0 xpcs stl failed!"
  exit 1
fi



