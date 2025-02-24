#!/bin/bash

# 执行stress命令
/app/testcase/S17_SOC_System/S17E02_CPU/stress --cpu 50 --timeout 7200s

# 检查stress的退出状态
if [ $? -eq 0 ]; then
  echo "stress success"
  exit 0
else
  echo "stress failed"
  exit 1
fi
