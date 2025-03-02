#!/bin/bash

PWM_LOCATION=/sys/devices/platform/soc
PWM0=370f0000.lpwm0
PWM1=370f1000.lpwm1
PWM2=370f2000.lpwm2

echo "enable lpwm $1 channel $2"

if [ $1 -eq 0 ]; then
    echo $2 > $PWM_LOCATION/$PWM0/pwm/pwmchip0/export
    echo $3 > $PWM_LOCATION/$PWM0/pwm/pwmchip0/pwm$2/period
    echo $4 > $PWM_LOCATION/$PWM0/pwm/pwmchip0/pwm$2/duty_cycle
    while [ true ]; do
        echo 1 > $PWM_LOCATION/$PWM0/pwm/pwmchip0/pwm$2/enable
        sleep $5
        echo 0 > $PWM_LOCATION/$PWM0/pwm/pwmchip0/pwm$2/enable
    done
else
    echo $2 > $PWM_LOCATION/$PWM1/pwm/pwmchip4/pwm$2/export
    echo $3 > $PWM_LOCATION/$PWM1/pwm/pwmchip4/pwm$2/period
    echo $4 > $PWM_LOCATION/$PWM1/pwm/pwmchip4/pwm$2/duty_cycle
    while [ true ]; do
        echo 1 > $PWM_LOCATION/$PWM1/pwm/pwmchip4/pwm$2/enable
        sleep $5
        echo 0 > $PWM_LOCATION/$PWM1/pwm/pwmchip4/pwm$2/enable
    done
fi
