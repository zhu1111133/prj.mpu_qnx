#!/bin/bash

#set -e
export LD_LIBRARY_PATH=$(pwd)/inc/lib64/

img_pgk()
{
	echo "make non-secure images"
	mkdir -p output/non-secure/
	./hpack -f xml/$1 -i xml/$2 -c xml/j6b_cmd_info.xml -a 0 -s 0 -p 0 -k 0 -n
	sync
	cp -rf images/out/* output/non-secure/
	rm -rf images/out/*

	echo "***************efusekey config xml $1 $2 **************************"
	#mkdir -p output/secure/efusekey/oscca_lc_less_hip/
	mkdir -p output/secure/efusekey/fips_lc_less_hip/
	#mkdir -p output/secure/efusekey/oscca_lc_more_hip/
	mkdir -p output/secure/efusekey/fips_lc_more_hip/

	#echo "make secure images oscca sm4 lifecycle =< HIP"
	#./hpack -f xml/$1 -i xml/$2 -a 2 -s 1 -p 0 -k 0 -n
	#sync
	#python3 ./sign.py images/j6p/out
	#./hpack -c xml/j6p_cmd_info.xml -a 2 -s 1 -p 0 -k 0 -n
	#cp -rf images/out/* output/secure/efusekey/oscca_lc_less_hip/
	#rm -rf images/out/*

	#echo "make secure images oscca sm4 lifecycle > HIP"
	#./hpack -f xml/$1 -i xml/$2 -a 2 -s 1 -p 1 -k 0 -n
	#sync
	#python3 ./sign.py images/j6p/out
	#./hpack -c xml/j6p_cmd_info.xml -a 2 -s 1 -p 1 -k 0 -n
	#cp -rf images/out/* output/secure/efusekey/oscca_lc_more_hip/
	#rm -rf images/out/*

	echo "make secure images fips lifecycle =< HIP"
	./hpack -f xml/$1 -i xml/$2 -a 0 -s 1 -p 0 -k 0 -n
	sync
	python3 ./sign.py images/out
	./hpack -c xml/j6b_cmd_info.xml -a 0 -s 1 -p 0 -k 0 -n
	cp -rf images/out/* output/secure/efusekey/fips_lc_less_hip/
	rm -rf images/out/*

	echo "make secure images fips lifecycle > HIP"
	./hpack -f xml/$1 -i xml/$2 -a 1 -s 1 -p 1 -k 0 -n
	sync
	python3 ./sign.py images/out
	./hpack -c xml/j6b_cmd_info.xml -a 1 -s 1 -p 1 -k 0 -n
	cp -rf images/out/* output/secure/efusekey/fips_lc_more_hip/
	rm -rf images/out/*

	echo "************** testkey config xml $1 $2 **********************"
	mkdir -p output/secure/testkey/oscca_lc_less_hip/
	#mkdir -p output/secure/testkey/fips_lc_less_hip/
	#mkdir -p output/secure/testkey/oscca_lc_more_hip/
	#mkdir -p output/secure/testkey/fips_lc_more_hip/

	echo "make secure images oscca sm4 lifecycle =< HIP"
	./hpack -f xml/$1 -i xml/$2 -a 0 -s 1 -p 0 -k 1
	sync
	python3 ./sign.py images/out
	./hpack -c xml/j6b_cmd_info.xml -a 0 -s 1 -p 0 -k 1
	cp -rf images/out/* output/secure/testkey/oscca_lc_less_hip/
	rm -rf images/out/*

	#echo "make secure images oscca sm4 lifecycle > HIP"
	#./hpack -f xml/$1 -i xml/$2 -a 2 -s 1 -p 1 -k 1 -n
	#sync
	#python3 ./sign.py images/j6p/out
	#./hpack -c xml/j6p_cmd_info.xml -a 2 -s 1 -p 1 -k 1 -n
	#cp -rf images/out/* output/secure/testkey/oscca_lc_more_hip/
	#rm -rf images/out/*

	#echo "make secure images fips lifecycle =< HIP"
	#./hpack  -f xml/$1 -i xml/$2 -a 0 -s 1 -p 0 -k 1 -n
	#sync
	#python3 ./sign.py images/j6p/out
	#./hpack -c xml/j6p_cmd_info.xml -a 0 -s 1 -p 0 -k 1 -n
	#cp -rf images/out/* output/secure/testkey/fips_lc_less_hip/
	#rm -rf images/out/*

	#echo "make secure images fips lifecycle > HIP"
	#./hpack  -f xml/$1 -i xml/$2 -a 1 -s 1 -p 1 -k 1 -n
	#sync
	#python3 ./sign.py images/j6p/out
	#./hpack -c xml/j6p_cmd_info.xml -a 1 -s 1 -p 1 -k 1 -n
	#cp -rf images/out/* output/secure/testkey/fips_lc_more_hip/
	#rm -rf images/out/*
}

mk_pgk_all()
{
	mkdir -p images/out/
	img_pgk j6b_file_info.xml j6b_image_layout.xml
}

mk_pgk_all
