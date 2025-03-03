#!/bin/sh
board_name=$(cat /sys/class/boardinfo/board_name)

if [[ $board_name == *Matrix* ]]; then
    /app/sample/S83_Sample/S83E01_SensorAccess/imu_sample/bin/imu_sample /dev/spidev0.0 asm330
    if [ $? -eq 0 ]; then
        echo "imu asm330 test success."
        exit 0
    else
        echo "imu asm330 test failed."
        exit 1
    fi
elif [[ $board_name == *EVM* ]]; then
    if [ -d "/sys/class/gpio/gpio498" ]; then
        echo "imu power is already opened."
    else
        echo 498 > /sys/class/gpio/export
        echo out > /sys/class/gpio/gpio498/direction
        echo 1 > /sys/class/gpio/gpio498/value
        sleep 0.1
        i2cset -y -f 3 0x76 0x7 0xbf
        sleep 0.1
        echo "imu power open success."
    fi
    /app/sample/S83_Sample/S83E01_SensorAccess/imu_sample/bin/imu_sample /dev/spidev0.0 iam20685
    if [ $? -eq 0 ]; then
        echo "imu iam20685 test success"
        exit 0
    else
        echo "imu iam20685 test failed."
        exit 1
    fi
else
    echo "Unknown board name"
    exit 1
fi



