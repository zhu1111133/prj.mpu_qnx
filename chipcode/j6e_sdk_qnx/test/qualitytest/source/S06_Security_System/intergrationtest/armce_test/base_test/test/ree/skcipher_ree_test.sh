#!/bin/bash
pwd=`dirname $0`
run_cipher_test()
{
	algo=$1
	key_file=$2
	iv_file=$3
	data_file=$4

	. $pwd/../../lib/ree/skcipher_ree.sh $algo $key_file $iv_file $data_file
	if [ $? != 0 ]; then
		return $?
	fi
}

main()
{
	# Read line from configure file, then call secure key test respectively
	sed 's/|/ /' $pwd/../../conf/ree/cipher_ree_conf.txt | while read algo key_file iv_file data_file
	do
		# skip the parameter lack line
		if [ -z "$algo" -o -z "$key_file" -o -z "$data_file" ];then 
			echo "$algo $key_file $data_file"
			echo "lack of param, skip the line"
			continue
		fi

		# skip the comment line
		first_char=${algo:0:1}
		if [ ${first_char} = '#' ];then
			continue
		fi

		# call secure key test script
		echo "-------------------------------------------"
		echo "start skcipher test: $algo key $key_file, iv $iv_file, pt $data_file"
		echo "-------------------------------------------"
		run_cipher_test $algo $key_file $iv_file $data_file
		if [ $? != 0 ]; then
			echo "skcipher test fail"
			exit $?
		fi
		echo "*******************************************"
		echo "skcipher test success: $algo key $key_file, iv $iv_file, pt $data_file"
		echo "*******************************************"
		echo ""
		echo ""
	done
}

main
