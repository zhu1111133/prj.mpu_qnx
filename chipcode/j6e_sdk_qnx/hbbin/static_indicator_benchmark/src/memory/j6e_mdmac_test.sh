#!/bin/sh
result=1
modprobe hobot_mdmac

if [ -f /app/testcase/S17_SOC_System/S17E03_DMA/mdma/bin/hobot_mdma_case ];then
    insmod /app/testcase/S17_SOC_System/S17E03_DMA/bin/hobot_mdma_j6_test.ko
    /app/testcase/S17_SOC_System/S17E03_DMA/mdma/bin/hobot_mdma_case -d 0 -c 0 -s 16777216
    result=$?
    if [ $? -ne 0 ]; then
        echo "Dma0 Chan0 test failed !!!"
        exit 1
    fi
    /app/testcase/S17_SOC_System/S17E03_DMA/mdma/bin/hobot_mdma_case -d 0 -c 1 -s 16777216
    result=$?
    if [ $? -ne 0 ]; then
        echo "Dma0 Chan1 test failed !!!"
        exit 1
    fi
    /app/testcase/S17_SOC_System/S17E03_DMA/mdma/bin/hobot_mdma_case -d 1 -c 0 -s 16777216
    result=$?
    if [ $? -ne 0 ]; then
        echo "Dma1 Chan0 test failed !!!"
        exit 1
    fi
    /app/testcase/S17_SOC_System/S17E03_DMA/mdma/bin/hobot_mdma_case -d 1 -c 1 -s 16777216
    result=$?
    if [ $? -ne 0 ]; then
        echo "Dma1 Chan1 test failed !!!"
        exit 1
    fi
else
    insmod ./dma/hobot_mdma_j6_test.ko
    ./dma/hobot_mdma_case -d 0 -c 0 -s 16777216
    result=$?
    if [ $? -ne 0 ]; then
        echo "Dma0 Chan0 test failed !!!"
        exit 1
    fi

    ./dma/hobot_mdma_case -d 0 -c 1 -s 16777216
    result=$?
    if [ $? -ne 0 ]; then
        echo "Dma0 Chan1 test failed !!!"
        exit 1
    fi

    ./dma/hobot_mdma_case -d 1 -c 0 -s 16777216
    result=$?
    if [ $? -ne 0 ]; then
        echo "Dma1 Chan0 test failed !!!"
        exit 1
    fi

    ./dma/hobot_mdma_case -d 1 -c 1 -s 16777216
    result=$?
    if [ $? -ne 0 ]; then
        echo "Dma1 Chan1 test failed !!!"
        exit 1
    fi
fi

rmmod hobot_mdma_j6_test
rmmod hobot_mdmac

exit 0

