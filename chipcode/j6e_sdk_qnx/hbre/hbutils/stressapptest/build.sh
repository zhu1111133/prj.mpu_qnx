#!/bin/bash
./configure --host=aarch64 --build=aarch64-unknown-nto-qnx8.0.0 CC=aarch64-unknown-nto-qnx8.0.0-gcc CPP="aarch64-unknown-nto-qnx8.0.0-cpp -E" CXX=aarch64-unknown-nto-qnx8.0.0-g++ LIBS='-lsocket' --prefix=$(pwd)/../../../install/aarch64le/
make -j12
make install
make clean
