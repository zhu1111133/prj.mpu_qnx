#!/bin/sh

#echo 4 4 1 6 >/proc/sys/kernel/printk
#export LOGLEVEL=14

COMMON_DIR=/app/testcase/S05_VDSP/api_test/bin/
OUTPUT_DIR_PREFIX=/userdata/vdsp/

if [ "$1" = "VdspIpcApiTest" ];then #S05E01
echo "Run $1"
${COMMON_DIR}hbvdspApiTest  --gtest_filter=VdspIpcApiTest.*
elif [ "$1" = "VdspMemoryManageApiTest" ];then
echo "Run $1"
${COMMON_DIR}hbvdspApiTest  --gtest_filter=VdspMemoryManageApiTest.*
elif [ "$1" = "VdspAcoreLibApiTest" ];then #S05E06
echo "Run $1"
${COMMON_DIR}hbvdspApiTest  --gtest_filter=VdspAcoreLibApiTest.*
else
echo "Run All"
${COMMON_DIR}hbvdspApiTest  --gtest_filter=*
fi

RunRet=$?

exit ${RunRet}

