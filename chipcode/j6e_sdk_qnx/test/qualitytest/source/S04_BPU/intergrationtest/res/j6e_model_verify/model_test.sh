#!/bin/sh

filelist=`ls $dir`

for file in $filelist
do
	if [ -d $file ];then
		cd $file
		if [ -f "run.sh" ];then
			echo "Test $file on BPU"
			cd golden 
			if [ ! -f "orign.md5" ];then
				md5sum *.bin > orign.md5
			fi
			cd ../
			./run.sh
			cd output
			md5sum -c ../golden/orign.md5
			if [ $? -gt 0 ]; then
				echo "BPU Module[$file] test Fail!!"
				exit 1
			fi
			echo "BPU Module[$file] test PASS!!"
			cd ../
		fi
		cd ../
	fi
done

exit 0
