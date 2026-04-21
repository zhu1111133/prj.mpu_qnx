#!/bin/sh

# For Heavy CPU Ratio.
while true; do dd if=/dev/zero of=bigfile bs=1024000 count=10240; done & # bs=1M, total 10G
on -p 1 /app/stress.qnx -c 6 # 6CPU
while true; do /app/hackbench.qnx > /dev/null; done & #此处hackbench只能占满约5%cpu
