#!/bin/bash

#echo "-------------------------"
#echo "calib name is : $1";
#echo "calib file is : $2";
#echo "calib func is : $3";

function get_calib_version
{
	version_num=`grep $1 $2  | awk -F '_v0.' '{print $NF}' | awk -F '"' '{print $1}'`
	#echo "get calib version"
	#echo $version
	#return $version
	version=lib_$1.so.$version_num
	echo $version
	#return $version
}

function get_calib_version_major()
{
	version_major_num=`grep $1 $2  | awk -F '_v' '{print $NF}' | awk -F '.' '{print $2}'`
	#echo "get calib version major"
	#echo $version_major
	version_major=lib_$1.so.$version_major_num
	echo $version_major
	#return $version_major
}

# get verion
if [ $3 -eq 0 ];then
	get_calib_version $1 $2
else
	get_calib_version_major $1 $2
fi

