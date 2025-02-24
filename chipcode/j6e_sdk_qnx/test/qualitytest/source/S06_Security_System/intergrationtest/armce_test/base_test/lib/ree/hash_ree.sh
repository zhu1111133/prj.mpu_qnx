#!/bin/sh

algo=$1
data_file=$2
pwd=`dirname $0`
ret=0

echo "$algo pt $data_file digest"
em=$(kcapi -x 3 -c $algo -p `cat $pwd/../../data/$data_file`)
if [ $? != 0 ]; then
	echo "$algo pt $data_file hash digest failed with status: $?"
	return 2
fi

echo "digest msg: $em"

echo "$algo pt $data_file digest 2"
em=$(kcapi -x 3 -c $algo -p `cat $pwd/../../data/$data_file`)
if [ $? != 0 ]; then
        echo "$algo pt $data_file hash digest failed with status: $?"
        return 2
fi

echo "digest msg2: $em"

return  0
