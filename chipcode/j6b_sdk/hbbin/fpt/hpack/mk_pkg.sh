#!/bin/bash

#set -e
export LD_LIBRARY_PATH=$(pwd)/inc/lib64/

img_pgk()
{
	KEY_PATH=${PART_CRYPT_KEY_PATH}/hpack/keys/
	echo "make non-secure images"
	mkdir -p output/non-secure/
	./hpack -f xml/j6b/$1 -i xml/j6b/$2 -a 0 -s 0 -p 0 -k 0 -n
	sync
	cp -rf images/j6b/out/* output/non-secure/
	rm -rf images/j6b/out/*

	echo "***************efusekey config xml $1 $2 **************************"
	mkdir -p output/secure/efusekey/fips/

	echo "make secure images fips"
	./hpack -f xml/j6b/$1 -i xml/j6b/$2 -a 0 -s 1 -p 0 -k 0 -n
	sync
	cp -rf images/j6b/out/* output/secure/efusekey/fips/
	rm -rf images/j6b/out/*

	echo "make secure images zerokey"
	mv $KEY_PATH/efusekey/efuse_hck.key $KEY_PATH/efusekey/efuse_hck.key.old
	dd if=/dev/zero of=$KEY_PATH/efusekey/efuse_hck.key bs=1 count=16 2>&1
	./hpack -f xml/j6b/$1 -i xml/j6b/$2 -a 0 -s 1 -p 0 -k 0 -n
	sync
	cp images/j6b/out/ivt.pkg output/secure/efusekey/fips/ivt_L0.pkg
	cp images/j6b/out/ivf.pkg output/secure/efusekey/fips/ivf_L0.pkg
	cp images/j6b/out/hscp_a.pkg output/secure/efusekey/fips/hscp_a_L0.pkg
	rm -rf images/j6p/out/*
	mv $KEY_PATH/efusekey/efuse_hck.key.old $KEY_PATH/efusekey/efuse_hck.key
}

move_files()
{
	echo "move_files begin"
	mkdir -p ../fips/$1
	cp -rf ./output/non-secure/ivt.pkg ../fips/ivt_nose.pkg
	cp -rf ./output/non-secure/ivf.pkg ../fips/ivf_nose.pkg
	cp -rf ./output/non-secure/hscp_a.pkg ../fips/$1/hscp_nose_a.pkg

	cp -rf ./output/secure/efusekey/fips/ivt.pkg ../fips/ivt_se.pkg
	cp -rf ./output/secure/efusekey/fips/ivf.pkg ../fips/ivf_se.pkg
	cp -rf ./output/secure/efusekey/fips/hscp_a.pkg ../fips/$1/hscp_se_a.pkg

	cp -rf ./output/secure/efusekey/fips/ivt_L0.pkg ../fips/ivt_se_L0.pkg
	cp -rf ./output/secure/efusekey/fips/ivf_L0.pkg ../fips/ivf_se_L0.pkg
	cp -rf ./output/secure/efusekey/fips/hscp_a_L0.pkg ../fips/$1/hscp_se_a_L0.pkg
	echo "move_files ending"
}

mk_pgk_all()
{
	mkdir -p images/j6b/out/
	img_pgk j6b_file_info.xml j6b_image_layout_$1.xml
	rm -rf images/

	move_files $1
	rm -rf output
}

if [ $# -ne 1 ]; then
	echo "please enter flash type, for example:"
	echo "./mk_pkg_all gd25"
	exit
fi

mk_pgk_all $1
