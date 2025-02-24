#!/bin/sh
board_name=$(cat /sys/class/boardinfo/board_name)
echo "spi cicd test..."
rm -rf ./spi_test.log
touch ./spi_test.log
# use cpu for data move
/app/testcase/S16_Peripheral/S16E03_SPI/bin/spidev_tc -D /dev/spidev1.0  -s 1000000  -S 16  -I 100 -l >> ./spi_test.log
# use pdma for data move
/app/testcase/S16_Peripheral/S16E03_SPI/bin/spidev_tc -D /dev/spidev1.0  -s 1000000  -S 100  -I 100 -l  >> ./spi_test.log
#mode0 test
/app/testcase/S16_Peripheral/S16E03_SPI/bin/spidev_tc -D /dev/spidev1.0  -s 1000000  -S 1000  -I 100 -l  >> ./spi_test.log
#mode1 test
/app/testcase/S16_Peripheral/S16E03_SPI/bin/spidev_tc -D /dev/spidev1.0  -H -s 1000000  -S 1000  -I 100 -l  >> ./spi_test.log
#mode2 test
/app/testcase/S16_Peripheral/S16E03_SPI/bin/spidev_tc -D /dev/spidev1.0  -O -s 1000000  -S 1000  -I 100 -l  >> ./spi_test.log
#mode3 test
/app/testcase/S16_Peripheral/S16E03_SPI/bin/spidev_tc -D /dev/spidev1.0  -H -O -s 1000000  -S 1000  -I 100 -l  >> ./spi_test.log
#20M rate test
/app/testcase/S16_Peripheral/S16E03_SPI/bin/spidev_tc -D /dev/spidev1.0  -s 20000000  -S 1000  -I 100 -l  >> ./spi_test.log
#50M rate test
/app/testcase/S16_Peripheral/S16E03_SPI/bin/spidev_tc -D /dev/spidev1.0  -s 50000000  -S 1000  -I 100 -l  >> ./spi_test.log
#presure test
/app/testcase/S16_Peripheral/S16E03_SPI/bin/spidev_tc -D /dev/spidev1.0  -s 50000000  -S 1000  -I 10000 -l  >> ./spi_test.log

if [[ $board_name == *EVM* ]]; then
/app/testcase/S16_Peripheral/S16E03_SPI/bin/spi_imu_test -t 10000 -p 100 -i 2 >> ./spi_test.log
else
    echo "board not support imu crc."  >> ./spi_test.log
fi
#check error with spidev_tc compare function
err1=$(grep -o "error" ./spi_test.log | wc -l)
err2=$(grep -o "failed" ./spi_test.log | wc -l)
if [ $err1 -gt 0 ] || [ $err2 -gt 0 ]; then
    echo "spi test failed! err1:$err1 err2:$err2"
    exit 1
fi
echo "spi test succeed!"
exit 0


