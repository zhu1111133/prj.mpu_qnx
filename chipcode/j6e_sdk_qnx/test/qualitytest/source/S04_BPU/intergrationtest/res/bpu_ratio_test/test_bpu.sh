#! /bin/bash

export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:./bpu_lib
#export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:./app_lib

./bpu_os_test -c 1 -e 0 -t 0 -l 1000000 -o 0 -d ./640x400_nv12.yuv -y "640,400" -m ./fcos.hbm -n 1 -j 0 -h 1 -r 50 -g 50




