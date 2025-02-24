#!/bin/bash
pwd=`dirname $0`
run_hash_test()
{
    sed 's/|/ /' $pwd/../../conf/ree/hash_ree_conf.txt | while read hash_name data_file
    do
       # skip blank line 
       if [ -z "$hash_name" -o -z "$data_file" ];then 
           echo "lack of param name $hash_name, data $data_file"
           continue
       fi

       # skip the comment line
       first_char=${hash_name:0:1}
       if [ ${first_char} = '#' ];then
           echo "first_char ${first_char} comment line, skip the line"
           continue
       fi

		# call hash test script
		echo "-------------------------------------------"
		echo "start hash test: $algo pt $data_file"
		echo "-------------------------------------------"
		. $pwd/../../lib/ree/hash_ree.sh $hash_name $data_file
		if [ $? != 0 ]; then
			echo "*******************************************"
			echo "hash test failed: $algo pt $data_file"
			echo "*******************************************"
			echo ""
			echo ""
			return $?
		fi
		echo "*******************************************"
		echo "hash test success: $algo pt $data_file"
		echo "*******************************************"
		echo ""
		echo ""

	done
}

main()
{
	# call hash test script
	run_hash_test
	if [ $? != 0 ]; then
		exit $?
	fi
}

main
