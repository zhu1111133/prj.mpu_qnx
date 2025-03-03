# Script for setting up env vars from vrte locations and building

source /home/$USER/.depdl/qnx-sdk-7.1.0-platform-20210215-v1/qnxsdp-env.sh

mkdir -p build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=../cmake/QNX_x86_64_7_1.cmake
make
