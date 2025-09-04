#!/bin/bash

gpio_debug -g 461 0 0 > /dev/null 2>&1
gpio_debug -g 510 0 0 > /dev/null 2>&1
gpio_debug -g 503 0 0 > /dev/null 2>&1
gpio_debug -g 484 0 0 > /dev/null 2>&1

sleep 0.1

gpio_debug -g 461 0 1 > /dev/null 2>&1
gpio_debug -g 510 0 1 > /dev/null 2>&1
gpio_debug -g 503 0 1 > /dev/null 2>&1
gpio_debug -g 484 0 1 > /dev/null 2>&1

sleep 0.1

result=0

DES1_SENSOR_SIOD_GPIO_ID=0
DES1_SENSOR_SIOA_GPIO_ID=1
DES1_LOCK_GPIO_ID=2
DES1_ERRB_GPIO_ID=3
DES1_SENSOR_SIOB_GPIO_ID=4
DES1_SENSOR_SIOC_GPIO_ID=5

DES2_SENSOR_SIOD_GPIO_ID=6
DES2_SENSOR_SIOA_GPIO_ID=7
DES2_LOCK_GPIO_ID=8
DES2_ERRB_GPIO_ID=9
DES2_SENSOR_SIOB_GPIO_ID=10
DES2_SENSOR_SIOC_GPIO_ID=11

DES0_SENSOR_SIOA_GPIO_ID=12
DES0_LOCK_GPIO_ID=13
DES0_ERRB_GPIO_ID=14
DES0_SENSOR_SIOB_GPIO_ID=15
DES0_SENSOR_SIOC_GPIO_ID=16

SER2_LOCK_GPIO_ID=17
SER2_ERRB_GPIO_ID=18

#######DES_1###########
i2ctransfer -f -y 1 w3@0x27 0x00  0x05  0x00 > /dev/null 2>&1 #disable errb and lock pin
i2ctransfer -f -y 1 w3@0x27 0x00  0x01  0xE0 > /dev/null 2>&1 #Disable I2C_1

#MFP2-GPIO451
pd_val=-1
pu_val=-1

i2ctransfer -f -y 1 w3@0x27 0x03  0x06  0x90 > /dev/null 2>&1 #set high
pu_val=$(gpio_debug -g 451 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 1 w3@0x27 0x03  0x06  0x00 > /dev/null 2>&1 #set low
pd_val=$(gpio_debug -g 451 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES1_SENSOR_SIOD_GPIO_ID))
    result=$((result + tmp))
fi

#MFP3-GPIO448
pd_val=-1
pu_val=-1

i2ctransfer -f -y 1 w3@0x27 0x03  0x09  0x90 > /dev/null 2>&1 #set high
pu_val=$(gpio_debug -g 448 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 1 w3@0x27 0x03  0x09  0x00 > /dev/null 2>&1 #set low
pd_val=$(gpio_debug -g 448 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES1_SENSOR_SIOA_GPIO_ID))
    result=$((result + tmp))
fi

#MFP4-GPIO441
pd_val=-1
pu_val=-1

i2ctransfer -f -y 1 w3@0x27 0x03  0x0C  0x90 > /dev/null 2>&1 #set high
pu_val=$(gpio_debug -g 441 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 1 w3@0x27 0x03  0x0C  0x00 > /dev/null 2>&1 #set low
pd_val=$(gpio_debug -g 441 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES1_LOCK_GPIO_ID))
    result=$((result + tmp))
fi

#MFP5-GPIO498
pd_val=-1
pu_val=-1

i2ctransfer -f -y 1 w3@0x27 0x03  0x10  0x90 > /dev/null 2>&1 #set high
pu_val=$(gpio_debug -g 498 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 1 w3@0x27 0x03  0x10  0x00 > /dev/null 2>&1 #set low
pd_val=$(gpio_debug -g 498 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES1_ERRB_GPIO_ID))
    result=$((result + tmp))
fi

#MFP7-GPIO449
pd_val=-1
pu_val=-1

i2ctransfer -f -y 1 w3@0x27 0x03  0x16  0x90 > /dev/null 2>&1 #set high
pu_val=$(gpio_debug -g 449 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 1 w3@0x27 0x03  0x16  0x00 > /dev/null 2>&1 #set low
pd_val=$(gpio_debug -g 449 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES1_SENSOR_SIOB_GPIO_ID))
    result=$((result + tmp))
fi

#MFP8-GPIO450
pd_val=-1
pu_val=-1

i2ctransfer -f -y 1 w3@0x27 0x03  0x19  0x90 > /dev/null 2>&1 #set high
pu_val=$(gpio_debug -g 450 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 1 w3@0x27 0x03  0x19  0x00 > /dev/null 2>&1 #set low
pd_val=$(gpio_debug -g 450 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES1_SENSOR_SIOC_GPIO_ID))
    result=$((result + tmp))
fi

#######DES_2############
i2ctransfer -f -y 2 w3@0x27 0x00  0x05  0x00 > /dev/null 2>&1 #disable errb and lock pin
i2ctransfer -f -y 2 w3@0x27 0x00  0x01  0xE0 > /dev/null 2>&1 #Disable I2C_1
#MFP2-GPIO455
pd_val=-1
pu_val=-1

i2ctransfer -f -y 2 w3@0x27 0x03  0x06  0x90 > /dev/null 2>&1 #set high
pu_val=$(gpio_debug -g 455 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 2 w3@0x27 0x03  0x06  0x00 > /dev/null 2>&1 #set low
pd_val=$(gpio_debug -g 455 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES2_SENSOR_SIOD_GPIO_ID))
    result=$((result + tmp))
fi

#MFP3-GPIO452
pd_val=-1
pu_val=-1

i2ctransfer -f -y 2 w3@0x27 0x03  0x09  0x90 > /dev/null 2>&1 #set high
pu_val=$(gpio_debug -g 452 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 2 w3@0x27 0x03  0x09  0x00 > /dev/null 2>&1 #set low
pd_val=$(gpio_debug -g 452 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES2_SENSOR_SIOA_GPIO_ID))
    result=$((result + tmp))
fi

#MFP4-GPIO477
pd_val=-1
pu_val=-1

i2ctransfer -f -y 2 w3@0x27 0x03  0x0C  0x90 > /dev/null 2>&1 #set high
pu_val=$(gpio_debug -g 477 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 2 w3@0x27 0x03  0x0C  0x00 > /dev/null 2>&1 #set low
pd_val=$(gpio_debug -g 477 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES2_LOCK_GPIO_ID))
    result=$((result + tmp))
fi

#MFP5-GPIO475
pd_val=-1
pu_val=-1

i2ctransfer -f -y 2 w3@0x27 0x03  0x10  0x90 > /dev/null 2>&1 #set high
pu_val=$(gpio_debug -g 475 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 2 w3@0x27 0x03  0x10  0x00 > /dev/null 2>&1 #set low
pd_val=$(gpio_debug -g 475 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES2_ERRB_GPIO_ID))
    result=$((result + tmp))
fi

#MFP7-GPIO453
pd_val=-1
pu_val=-1

i2ctransfer -f -y 2 w3@0x27 0x03  0x16  0x90 > /dev/null 2>&1 #set high
pu_val=$(gpio_debug -g 453 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 2 w3@0x27 0x03  0x16  0x00 > /dev/null 2>&1 #set low
pd_val=$(gpio_debug -g 453 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << DES2_SENSOR_SIOB_GPIO_ID))
    result=$((result + tmp))
fi

#MFP8-GPIO454
pd_val=-1
pu_val=-1

i2ctransfer -f -y 2 w3@0x27 0x03  0x19  0x90 > /dev/null 2>&1 #set high
pu_val=$(gpio_debug -g 454 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 2 w3@0x27 0x03  0x19  0x00 > /dev/null 2>&1 #set low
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
i2ctransfer -f -y 3 w3@0x40 0x00  0x05  0x00 > /dev/null 2>&1 #disable errb and lock pin
#MFP8-GPIO485
i2ctransfer -f -y 3 w3@0x40 0x02  0xD6  0x10 > /dev/null 2>&1 #set high
sleep 0.1
pu_val=$(gpio_debug -g 485 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 3 w3@0x40 0x02  0xD6  0x00 > /dev/null 2>&1 #set low
sleep 0.1
pd_val=$(gpio_debug -g 485 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << SER2_LOCK_GPIO_ID))
    result=$((result + tmp))
fi

#MFP3-GPIO486
i2ctransfer -f -y 3 w3@0x40 0x02  0xC7  0x90 > /dev/null 2>&1 #set high
sleep 0.1
pu_val=$(gpio_debug -g 486 | sed -En 's/.*Value=([0-9]+).*/\1/p')

i2ctransfer -f -y 3 w3@0x40 0x02  0xC7  0x00 > /dev/null 2>&1 #set low
sleep 0.1
pd_val=$(gpio_debug -g 486 | sed -En 's/.*Value=([0-9]+).*/\1/p')

if [ "$pd_val" -eq 0 ] && [ "$pu_val" -eq 1 ]; then
    tmp=$((1 << SER2_ERRB_GPIO_ID))
    result=$((result + tmp))
fi

gpio_debug -g 461 0 0 > /dev/null 2>&1
gpio_debug -g 510 0 0 > /dev/null 2>&1
gpio_debug -g 503 0 0 > /dev/null 2>&1
gpio_debug -g 484 0 0 > /dev/null 2>&1

echo "$result"
