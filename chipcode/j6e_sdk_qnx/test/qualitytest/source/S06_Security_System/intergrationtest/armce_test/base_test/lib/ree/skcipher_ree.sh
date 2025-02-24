#!/bin/sh

algo=$1
key_file=$2
iv_file=$3
data_file=$4
pwd=`dirname $0`
ret=0


echo "$algo key $key_file encryption"
key=`cat $pwd/../../data/$key_file`
plain_data=`cat $pwd/../../data/$data_file`
iv=`cat $pwd/../../data/$iv_file`

em=$(kcapi -x 1 -e -c $algo -k $key -i $iv -p $plain_data)
if [ $? != 0 ]; then
	echo "$algo key $key_file, iv $iv, pt $data_file encryption failed with status: $?"
	return 2
fi
#echo "encrypted msg: $em"

em=$(kcapi -x 1 -c $algo -k $key -i $iv -q $em)
if [ $? != 0 ]; then
	echo "$algo key $key_file, iv $iv, pt $data_file decryption failed with status: $?"
	return 2
fi
#echo "plain msg: $plain_data" 
#echo "decrypted msg: $em"

if [ $plain_data = $em ];then
	echo "test success"
	return 0
else
	echo "test error"
	return 2
fi
