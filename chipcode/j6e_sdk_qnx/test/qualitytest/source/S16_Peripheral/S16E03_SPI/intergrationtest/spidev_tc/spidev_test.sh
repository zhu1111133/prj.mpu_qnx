#!/bin/sh

while true
do
  /app/testcase/S16_Peripheral/S16E03_SPI/bin/spidev_tc -D /dev/spidev0.0 -v -s 100000 -m 3 -e 32 -t 1 -l >> /tmp/spidev_test.log
  sleep 0.5
done