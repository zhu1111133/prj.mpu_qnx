#!/bin/bash

echo 1 >  /sys/class/net/eth0/threaded
sleep 1
ps aux | grep napi/eth0 > eth_test_napi.log
sleep 1
# Check whether the file exists
if [ ! -f "eth_test_napi.log" ]; then
  echo "file eth_test_napi.log not exists"
  exit 1
fi

# Use the grep command to find if the file contains napi/eth0
if grep -q "napi/eth0" eth_test_napi.log; then
  exit 0
else
  exit 1
fi
