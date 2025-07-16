#!/bin/bash

# download Toolchain
# https://developer.arm.com/-/media/Files/downloads/gnu-a/9.2-2019.12/binrel/gcc-arm-9.2-2019.12-x86_64-aarch64-none-linux-gnu.tar.xz?revision=61c3be5d-5175-4db6-9030-b565aae9f766&hash=CB9A16FCC54DC7D64F8BBE8D740E38A8BF2C8665
make clean
./configure --cc=aarch64-none-linux-gnu-gcc --disable-http --disable-shm --build-static
make -j8
