#!/bin/bash

# source {QNX_SDP710}/qnxsdp-env.sh
make clean
./configure --cc=aarch64-unknown-nto-qnx8.0.0-gcc --disable-http --disable-shm
make -j16
make install DESTDIR=$(pwd)../../../../install/aarch64le/
make clean
