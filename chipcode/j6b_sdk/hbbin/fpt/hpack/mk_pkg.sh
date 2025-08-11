#!/bin/bash

#set -e
export LD_LIBRARY_PATH=$(pwd)/inc/lib64/

img_pgk()
{
	echo "make non-secure images"
	mkdir -p output/non-secure/
	./hpack -f xml/j6b/$1 -i xml/j6b/$2 -a 0 -s 0 -p 0 -k 0
	sync
	cp -rf images/j6b/out/* output/non-secure/
	rm -rf images/j6b/out/*

	echo "***************efusekey config xml $1 $2 **************************"
	mkdir -p output/secure/efusekey/oscca/
	mkdir -p output/secure/efusekey/fips/

	echo "make secure images oscca sm4"
	./hpack -f xml/j6b/$1 -i xml/j6b/$2 -a 2 -s 1 -p 0 -k 0
	sync
	cp -rf images/j6b/out/* output/secure/efusekey/oscca/
	rm -rf images/j6b/out/*

	echo "make secure images fips"
	./hpack -f xml/j6b/$1 -i xml/j6b/$2 -a 0 -s 1 -p 0 -k 0
	sync
	cp -rf images/j6b/out/* output/secure/efusekey/fips/
	rm -rf images/j6b/out/*

	echo "************** testkey config xml $1 $2 **********************"
	mkdir -p output/secure/testkey/oscca/
	mkdir -p output/secure/testkey/fips/

	echo "make secure images oscca sm4"
	./hpack -f xml/j6b/$1 -i xml/j6b/$2 -a 2 -s 1 -p 0 -k 1
	sync
	cp -rf images/j6b/out/* output/secure/testkey/oscca/
	rm -rf images/j6b/out/*

	echo "make secure images fips"
	./hpack  -f xml/j6b/$1 -i xml/j6b/$2 -a 0 -s 1 -p 0 -k 1
	sync
	cp -rf images/j6b/out/* output/secure/testkey/fips/
	rm -rf images/j6b/out/*
}

move_files()
{
	echo "move_files begin"
	mkdir -p ../fips/$1
	cp -rf ./output/non-secure/ivt.pkg ../fips/ivt_nose.pkg
	cp -rf ./output/non-secure/ivt.pkg ../oscca/ivt_nose.pkg
	cp -rf ./output/non-secure/xspicp_a.pkg ../fips/$1/xspicp_nose_a.pkg
	cp -rf ./output/non-secure/xspicp_a.pkg ../oscca/$1/xspicp_nose_a.pkg
	cp -rf ./output/non-secure/xspicp_b.pkg ../fips/$1/xspicp_nose_b.pkg
	cp -rf ./output/non-secure/xspicp_b.pkg ../oscca/$1/xspicp_nose_b.pkg

	cp -rf ./output/secure/efusekey/fips/ivt.pkg ../fips/ivt_se.pkg
	cp -rf ./output/secure/efusekey/fips/xspicp_a.pkg ../fips/$1/xspicp_se_a.pkg
	cp -rf ./output/secure/efusekey/fips/xspicp_b.pkg ../fips/$1/xspicp_se_b.pkg

	cp -rf ./output/secure/testkey/oscca/ivt.pkg ../oscca/ivt_se.pkg
	cp -rf ./output/secure/testkey/oscca/xspicp_a.pkg ../oscca/$1/xspicp_se_a.pkg
	cp -rf ./output/secure/testkey/oscca/xspicp_b.pkg ../oscca/$1/xspicp_se_b.pkg
	echo "move_files ending"
}

mk_pgk_all()
{
	mkdir -p images/j6b/out/
	img_pgk j6b_file_info.xml j6b_image_layout_$1.xml
	rm -rf images/

	move_files $1
}

if [ $# -ne 1 ]; then
	echo "please enter flash type, for example:"
	echo "./mk_pkg_all gd25"
	exit
fi

mk_pgk_all $1
