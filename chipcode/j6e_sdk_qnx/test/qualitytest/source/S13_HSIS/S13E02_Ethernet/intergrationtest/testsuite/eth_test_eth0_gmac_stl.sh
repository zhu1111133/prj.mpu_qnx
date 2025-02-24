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

# 注入ecc
stl_service_tool -F 1 -m 453 -f 7 -c 95 -s 1
sleep 0.5
ping 192.168.0.55 -c 1
sleep 1
ecc=$(dmesg | grep "moduleid:453, eventid:4" | wc -l)

if [ $ecc -ge 2 ] ; then
  echo "test gmac ecc inject success"
  ecc_result=0
else
  echo "test gmac ecc inject failed"
  ecc_result=1
fi

sleep 0.5
dmesg -C
sleep 0.5


# 注入dpp
stl_service_tool -F 1 -m 453 -f 7 -c 96 -s 2
sleep 0.5
ping 192.168.0.55 -c 1
sleep 1
dpp=$(dmesg | grep "moduleid:453, eventid:1" | wc -l)

if [ $dpp -ge 2 ] ; then
  echo "test gmac dpp inject success"
  dpp_result=0
else
  echo "test gmac dpp inject failed"
  dpp_result=1
fi

sleep 0.5
dmesg -C
sleep 0.5

# 注入FSM dpp
stl_service_tool -F 1 -m 453 -f 7 -c 96 -s 3
sleep 0.5
ping 192.168.0.55 -c 1
sleep 1
dpp=$(dmesg | grep "moduleid:453, eventid:1" | wc -l)

if [ $dpp -ge 2 ] ; then
  echo "test gmac fsm dpp inject success"
  fsm_dpp_result=0
else
  echo "test gmac fsm dpp inject failed"
  fsm_dpp_result=1
fi

sleep 0.5
dmesg -C
sleep 0.5


# 注入FSM timeout
stl_service_tool -F 1 -m 453 -f 7 -c 96 -s 4
sleep 0.5
ping 192.168.0.55 -c 1
sleep 1
dpp=$(dmesg | grep "moduleid:453, eventid:10" | wc -l)

if [ $dpp -ge 2 ] ; then
  echo "test gmac fsm timeout inject success"
  fsm_timeout_result=0
else
  echo "test gmac fsm timeout inject failed"
  fsm_timeout_result=1
fi

sleep 0.5
dmesg -C
sleep 0.5


# 注入interface timeout
stl_service_tool -F 1 -m 453 -f 7 -c 96 -s 5
sleep 0.5
ping 192.168.0.55 -c 1
sleep 1
dpp=$(dmesg | grep "moduleid:453, eventid:10" | wc -l)

if [ $dpp -ge 2 ] ; then
  echo "test gmac interface timeout inject success"
  interface_timeout_result=0
else
  echo "test gmac interface timeout inject failed"
  interface_timeout_result=1
fi

sleep 0.5
dmesg -C
sleep 0.5

#总结
if [ $ecc_result -eq 0 ] && [ $dpp_result -eq 0 ] && [ $fsm_dpp_result -eq 0 ] && [ $fsm_timeout_result -eq 0 ] && [ $interface_timeout_result -eq 0 ]; then
  echo "test eth0 gmac stl success!"
  exit 0
else
	echo "test eth0 gmac stl failed!"
  exit 1
fi



