#!/bin/bash

DES_OPINS="424 426 428"
POC_OPINS="423 425 427"
# output 1
OUT_PINS="$DES_OPINS $POC_OPINS "
for PIN in $OUT_PINS; do
    PIN_GPIO=/sys/class/gpio/gpio${PIN}
    if [ ! -d ${PIN_GPIO} ]; then
            echo ${PIN} >/sys/class/gpio/export
    fi
    echo out >${PIN_GPIO}/direction
    echo 1 > ${PIN_GPIO}/value
done

