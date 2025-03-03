#!/bin/bash
cd /app/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/testsuit/chassis_test
nohup /app/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/bin/hbcanhaltest chassis > ../chassis.log &
cd /app/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/testsuit/pnc_test
nohup /app/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/bin/hbcanhaltest pnc > ../pnc.log &
cd /app/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/testsuit/radar_test
nohup /app/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/bin/hbcanhaltest radar > ../radar.log &
cd ..
echo "testing..."
time=600
if [ "$#" -gt 0 ]; then
  time=$1
fi
echo "run time:$time seconds"
sleep $time
echo "test end"
#echo "chassis log:"
#cat ./chassis.log
#echo "pnc log:"
#cat ./pnc.log
#echo "radar log:"
#cat ./radar.log
echo "test done, analysis..."

killall  hbcanhaltest
if [ ! -f ./chassis.log ]; then
    echo "No file ./chassis.log"
    exit 1
fi
count=$(grep "ERROR" "./chassis.log" | grep -v "Exceed max delay" | wc -l)
if [ $count -gt 0 ]; then
    echo "canhal chassis test failed.ERROR count:$count"
    exit 1
fi
count=$(grep -o "canframe" ./chassis.log | wc -l)
if [ $count -lt 10 ]; then
    echo "canhal chassis test failed.canframe count:$count"
    exit 1
fi

if [ ! -f ./pnc.log ]; then
    echo "No file ./pnc.log"
    exit 1
fi
count=$(grep "ERROR" "./pnc.log" | grep -v "Exceed max delay" | wc -l)
if [ $count -gt 0 ]; then
    echo "canhal pnc test failed.ERROR count:$count"
    exit 1
fi
count=$(grep -o "canframe" ./pnc.log | wc -l)
if [ $count -lt 10 ]; then
    echo "canhal pnc test failed.canframe count:$count"
    exit 1
fi

if [ ! -f ./radar.log ]; then
    echo "No file ./radar.log"
    exit 1
fi
count=$(grep "ERROR" "./radar.log" | grep -v "Exceed max delay" | wc -l)
if [ $count -gt 0 ]; then
    echo "canhal radar test failed.ERROR count:$count"
    exit 1
fi
count=$(grep -o "canframe" ./radar.log | wc -l)
if [ $count -lt 10 ]; then
    echo "canhal radar test failed.canframe count:$count"
    exit 1
fi
echo "canhal test succeed"
exit 0
