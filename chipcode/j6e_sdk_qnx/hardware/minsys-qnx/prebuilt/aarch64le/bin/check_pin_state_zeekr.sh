#!/bin/bash

gpio_debug -g 461 0 0 > /dev/null 2>&1
gpio_debug -g 503 0 0 > /dev/null 2>&1
gpio_debug -g 483 0 0 > /dev/null 2>&1
sleep 0.1

gpio_debug -g 461 0 1 > /dev/null 2>&1
gpio_debug -g 503 0 1 > /dev/null 2>&1
gpio_debug -g 483 0 1 > /dev/null 2>&1

sleep 0.1

result=0

DES2_SENSOR_SIOD_GPIO_ID=0
DES2_SENSOR_SIOA_GPIO_ID=1
DES2_LOCK_GPIO_ID=2
DES2_ERRB_GPIO_ID=3
DES2_SENSOR_SIOB_GPIO_ID=4
DES2_SENSOR_SIOC_GPIO_ID=5

DES0_SENSOR_SIOA_GPIO_ID=6
DES0_LOCK_GPIO_ID=7
DES0_ERRB_GPIO_ID=8
DES0_SENSOR_SIOB_GPIO_ID=9
DES0_SENSOR_SIOC_GPIO_ID=10

SER1_LOCK_GPIO_ID=11
SER1_ERRB_GPIO_ID=12

#######DES_2############
i2ctransfer -f -y 2 w3@0x29 0x00  0x05  0x00 > /dev/null 2>&1 #disable errb and lock pin
i2ctransfer -f -y 2 w3@0x29 0x00  0x01  0xE0 > /dev/null 2>&1 #Disable I2C_1
#MFP7-GPIO455
pd_val=-1
pu_val=-1

i2ctransfer -f -y 2 w3@0x29 0x03  0x16  0x90 > /dev/null 2>&1 #set high
pu_val=$(gpio_debug -g 455 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 2 w3@0x29 0x03  0x16  0x00 > /dev/null 2>&1 #set low
pd_val=$(gpio_debug -g 455 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES2_SENSOR_SIOD_GPIO_ID))
    result=$((result + tmp))
fi

#MFP8-GPIO452
pd_val=-1
pu_val=-1

i2ctransfer -f -y 2 w3@0x29 0x03  0x19  0x90 > /dev/null 2>&1 #set high
pu_val=$(gpio_debug -g 452 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 2 w3@0x29 0x03  0x19  0x00 > /dev/null 2>&1 #set low
pd_val=$(gpio_debug -g 452 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES2_SENSOR_SIOA_GPIO_ID))
    result=$((result + tmp))
fi

#MFP1-GPIO477
pd_val=-1
pu_val=-1

i2ctransfer -f -y 2 w3@0x29 0x03  0x03  0x90 > /dev/null 2>&1 #set high
pu_val=$(gpio_debug -g 477 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 2 w3@0x29 0x03  0x03  0x00 > /dev/null 2>&1 #set low
pd_val=$(gpio_debug -g 477 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES2_LOCK_GPIO_ID))
    result=$((result + tmp))
fi

#MFP3-GPIO475
pd_val=-1
pu_val=-1

i2ctransfer -f -y 2 w3@0x29 0x03  0x09  0x90 > /dev/null 2>&1 #set high
pu_val=$(gpio_debug -g 475 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 2 w3@0x29 0x03  0x09  0x00 > /dev/null 2>&1 #set low
pd_val=$(gpio_debug -g 475 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES2_ERRB_GPIO_ID))
    result=$((result + tmp))
fi

#MFP9-GPIO453
pd_val=-1
pu_val=-1

i2ctransfer -f -y 2 w3@0x29 0x03  0x1C  0x90 > /dev/null 2>&1 #set high
pu_val=$(gpio_debug -g 453 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 2 w3@0x29 0x03  0x1C  0x00 > /dev/null 2>&1 #set low
pd_val=$(gpio_debug -g 453 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES2_SENSOR_SIOB_GPIO_ID))
    result=$((result + tmp))
fi

#MFP10-GPIO454
pd_val=-1
pu_val=-1

i2ctransfer -f -y 2 w3@0x29 0x03  0x20  0x90 > /dev/null 2>&1 #set high
pu_val=$(gpio_debug -g 454 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 2 w3@0x29 0x03  0x20  0x00 > /dev/null 2>&1 #set low
pd_val=$(gpio_debug -g 454 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES2_SENSOR_SIOC_GPIO_ID))
    result=$((result + tmp))
fi

#######DES_0############
i2ctransfer -f -y 0 w3@0x27 0x00  0x05  0x00 > /dev/null 2>&1 #disable errb and lock pin
i2ctransfer -f -y 0 w3@0x27 0x00  0x01  0xE0 > /dev/null 2>&1 #Disable I2C_1

#MFP3-GPIO445
pd_val=-1
pu_val=-1

i2ctransfer -f -y 0 w3@0x27 0x03  0x09  0x90 > /dev/null 2>&1 #set high
sleep 0.1
pu_val=$(gpio_debug -g 445 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 0 w3@0x27 0x03  0x09  0x00 > /dev/null 2>&1 #set low
sleep 0.1
pd_val=$(gpio_debug -g 445 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES0_SENSOR_SIOA_GPIO_ID))
    result=$((result + tmp))
fi

#MFP4-GPIO463
pd_val=-1
pu_val=-1

i2ctransfer -f -y 0 w3@0x27 0x03  0x0C  0x90 > /dev/null 2>&1 #set high
sleep 0.1
pu_val=$(gpio_debug -g 463 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 0 w3@0x27 0x03  0x0C  0x00 > /dev/null 2>&1 #set low
sleep 0.1
pd_val=$(gpio_debug -g 463 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES0_LOCK_GPIO_ID))
    result=$((result + tmp))
fi

#MFP5-GPIO462
pd_val=-1
pu_val=-1

i2ctransfer -f -y 0 w3@0x27 0x03  0x10  0x90 > /dev/null 2>&1 #set high
sleep 0.1
pu_val=$(gpio_debug -g 462 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 0 w3@0x27 0x03  0x10  0x00 > /dev/null 2>&1 #set low
sleep 0.1
pd_val=$(gpio_debug -g 462 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES0_ERRB_GPIO_ID))
    result=$((result + tmp))
fi

#MFP7-GPIO446
pd_val=-1
pu_val=-1

i2ctransfer -f -y 0 w3@0x27 0x03  0x16  0x90 > /dev/null 2>&1 #set high
sleep 0.1
pu_val=$(gpio_debug -g 446 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 0 w3@0x27 0x03  0x16  0x00 > /dev/null 2>&1 #set low
sleep 0.1
pd_val=$(gpio_debug -g 446 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES0_SENSOR_SIOB_GPIO_ID))
    result=$((result + tmp))
fi

#MFP8-GPIO447
pd_val=-1
pu_val=-1

i2ctransfer -f -y 0 w3@0x27 0x03  0x19  0x90 > /dev/null 2>&1 #set high
sleep 0.1
pu_val=$(gpio_debug -g 447 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 0 w3@0x27 0x03  0x19  0x00 > /dev/null 2>&1 #set low
sleep 0.1
pd_val=$(gpio_debug -g 447 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES0_SENSOR_SIOC_GPIO_ID))
    result=$((result + tmp))
fi


#########BYPASS##########
i2ctransfer -f -y 4 w3@0x42 0x00  0x05  0x00 > /dev/null 2>&1 #disable errb and lock pin

#MFP3-GPIO492
i2ctransfer -f -y 4 w3@0x42 0x02  0xC7  0x10 > /dev/null 2>&1 #set high
sleep 0.1
pu_val=$(gpio_debug -g 492 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 4 w3@0x42 0x02  0xC7  0x00 > /dev/null 2>&1 #set low
sleep 0.1
pd_val=$(gpio_debug -g 492 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << SER1_LOCK_GPIO_ID))
    result=$((result + tmp))
fi

#MFP8-GPIO482
i2ctransfer -f -y 4 w3@0x42 0x02  0xD6  0x90 > /dev/null 2>&1 #set high
sleep 0.1
pu_val=$(gpio_debug -g 482 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 4 w3@0x42 0x02  0xD6  0x00 > /dev/null 2>&1 #set low
sleep 0.1
pd_val=$(gpio_debug -g 482 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << SER1_ERRB_GPIO_ID))
    result=$((result + tmp))
fi

gpio_debug -g 461 0 0 > /dev/null 2>&1
gpio_debug -g 503 0 0 > /dev/null 2>&1
gpio_debug -g 483 0 0 > /dev/null 2>&1

echo "$result"
