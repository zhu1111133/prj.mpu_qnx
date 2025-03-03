#!/bin/sh

#echo 4 4 1 6 >/proc/sys/kernel/printk
#export LOGLEVEL=14

COMMON_DIR=/app/bin/vdsp/
OUTPUT_DIR_PREFIX=/userdata/vdsp/

if [ "$1" = "VdspIpcTest" ];then #S05E01
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspIpcTest.*
elif [ "$1" = "VdspEthTest" ];then #S05E02
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspEthTest.*
elif [ "$1" = "VdspiicTest" ];then
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspiicTest.*
elif [ "$1" = "VdspAudioTest" ];then
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspAudioTest.*
elif [ "$1" = "VdspBpuTest" ];then
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspBpuTest.*
elif [ "$1" = "VdspPeriTest" ];then
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspPeriTest.*
elif [ "$1" = "VdspStlTest" ];then
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspStlTest.*
elif [ "$1" = "VdspMboxTest" ];then
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspMboxTest.*
elif [ "$1" = "VdspHwspinlockTest" ];then
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspHwspinlockTest.*
elif [ "$1" = "VdspDevcontrolTest" ];then #S05E03
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspDevcontrolTest.*
elif [ "$1" = "VdspMemoryManageTest" ];then
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspMemoryManageTest.*
elif [ "$1" = "VdspXosTest" ];then #S05E04
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspXosTest.*
elif [ "$1" = "VdspIdmaTest" ];then
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspIdmaTest.*
elif [ "$1" = "VdspTimerTest" ];then
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspTimerTest.*
elif [ "$1" = "VdspWdtTest" ];then
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspWdtTest.*
elif [ "$1" = "VdspCacheTest" ];then
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspCacheTest.*
elif [ "$1" = "VdspAcoreDrvTest" ];then #S05E05
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspAcoreDrvTest.*
elif [ "$1" = "VdspAcoreLibTest" ];then #S05E06
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspAcoreLibTest.*
elif [ "$1" = "VdspAcoreStlLibTest" ];then
echo "Run $1"
${COMMON_DIR}hbvdspTest  --gtest_filter=VdspAcoreStlLibTest.*
else
echo "Run All"
${COMMON_DIR}hbvdspTest  --gtest_filter=*

fi

RunRet=$?

exit ${RunRet}

