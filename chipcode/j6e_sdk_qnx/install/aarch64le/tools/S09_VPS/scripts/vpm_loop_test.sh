#!/bin/sh

begin_time=$(date +"%Y_%m_%d_%H_%M_%S")
echo "--------------------------------------------------------------Test start in $begin_time"
#logcat -v time > jamy_logcat_$begin_time.txt &
#tail -F /userdata/log/kernel/message > jamy_kernel_$begin_time.txt &

if test "$1" == "cpe0"; then

for i in `seq 1 $2`

do
	echo "---------------------cpe0 all test start-----------------------------------------"
	working_time=$(date +"%Y_%m_%d_%H_%M_%S")
	echo "--------------------------------------------------------------$working_time ==> loop $i start in $2"
	/app/testcase/S09_VPS/testsuite/fpga_bitfile0_self_test_before_commit_code.sh
	echo "--------------------------------------------------------------$working_time ==> loop $i end in $2"
done

elif test "$1" == "cpe1"; then

for i in `seq 1 $2`

do
	echo "---------------------cpe1 all test start-----------------------------------------"
	working_time=$(date +"%Y_%m_%d_%H_%M_%S")
	echo "--------------------------------------------------------------$working_time ==> loop $i start in $2"
	/app/testcase/S09_VPS/testsuite/fpga_bitfile1_self_test_before_commit_code.sh
	echo "--------------------------------------------------------------$working_time ==> loop $i end in $2"
done
else

for i in `seq 1 $2`

do
	working_time=$(date +"%Y_%m_%d_%H_%M_%S")
	echo "--------------------------------------------------------------$working_time ==> $1 loop $i start in $2"
	 ./scripts/j6x_vio_test_case.sh $1 &
	sleep 2
	killall vpm_gtest
	sleep 1
	echo "--------------------------------------------------------------$working_time ==> $1 loop $i end in $2"

done

fi

NAME="tail -F /userdata/log/kernel/message"
echo "Kill ===> $NAME"
ID=`ps | grep "$NAME" | grep -v "grep" | awk '{print $1}'`
echo $ID
echo "---------------"
for id in $ID
do
kill -9 $id
echo "killed $id"
done
echo "---------------"

NAME="logcat -v time"
echo "Kill ===> $NAME"
ID=`ps | grep "$NAME" | grep -v "grep" | awk '{print $1}'`
echo $ID
echo "---------------"
for id in $ID
do
kill -9 $id
echo "killed $id"
done
echo "---------------"