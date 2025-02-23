#!/bin/bash

input=$1

source ~/qnx800/qnxsdp-env.sh
export JLEVEL=8

function make_cp(){
    make
    cp -v ./hardware/minsys-qnx/images/ifs-hobot-j6e.bin /tftpboot/ifs-hobot-j6e.bin
}

function make_clean(){
    make clean
}

function make_compile(){
    compiledb -n make
}


if [ "$input" = "m" ]
then
	make_cp
else
    echo "./zmk.sh [m|c|j]  make|make clean|compiledb "
fi

if [ "$input" = "c" ]
then
	make_clean
fi

if [ "$input" = "j" ]
then
	make_compile
fi



