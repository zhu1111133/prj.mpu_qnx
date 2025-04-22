#!/bin/bash

PORT_NUM=0
PORT_SYSNUM=0
DESERIAL_NUM=0
MIPI_HOST_NUM=0

echo "====== sensor dev ======"
for dev in /dev/port*
do
        if [ "/dev/port" == "$dev" ]; then
                echo "the dev is not the desired port"
        else
                echo "$dev is existing"
                let PORT_NUM++
        fi
done

echo "====== sensor dev node = $PORT_NUM ======"
if [ $PORT_NUM -eq 24 ]; then
        echo "sensor dev num is correct!"
else
        echo "sensor dev num is wrong!"
        exit 1
fi

echo "====== sensor sys node ======"
for dev in /sys/class/misc/port*
do
        if [ "/sys/class/misc/port" == "$dev" ]; then
                echo "the sysdev is not the desired port"
        else
                echo "$dev is existing"
                let PORT_SYSNUM++
        fi
done

echo "====== sensor sys node = $PORT_SYSNUM ======"
if [ $PORT_SYSNUM -eq 24 ]; then
        echo "sensor sysdev num is correct!"
else
        echo "sensor sysdev num is wrong!"
        exit 1
fi

echo "====== deserial dev ======"
for dev in /dev/deserial*
do
        if [ "/dev/deserial" == "$dev" ]; then
                echo "the dev is not the desired port"
        else
                echo "$dev is existing"
                let DESERIAL_NUM++
        fi
done

echo "====== deserial dev node = $DESERIAL_NUM ======"
if [ $DESERIAL_NUM -eq 6 ]; then
        echo "deserial dev num is correct!"
else
        echo "deserial dev num is wrong!"
        exit 1
fi

echo "====== mipi host dev ======"
for dev in /dev/mipi_host*
do
        if [ "/dev/mipi_host" == "$dev" ]; then
                echo "the dev is not the desired port"
        else
                echo "$dev is existing"
                let MIPI_HOST_NUM++
        fi
done

echo "====== mipi host dev node = $MIPI_HOST_NUM ======"
if [ $MIPI_HOST_NUM -eq 3 ]; then
        echo "mipi host dev num is correct!"
else
        echo "mipi host dev num is wrong!"
        exit 1
fi

