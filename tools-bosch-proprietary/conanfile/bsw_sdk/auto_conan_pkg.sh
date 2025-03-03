#!/bin/sh

set -ex

rm -rf sdk ubuntu_sdk bin build etc lib include share
rm -rf libfs
rm -rf build
bsw_sdk_path="/home/zme2szh/workspace/rb-jetour-adcc-maindev/chipcode/j6e_sdk/out/release-gcc_11.4-64/target/deploy/asw/"
bsw_sdk_path="/home/zme2szh/workspace/platform-adcc-cn-team-operation/bsw_conan_generated/artifactory_images/conan_bsw_sdk"
cp -rf  ${bsw_sdk_path}/* . 
#cp -rf  ${bsw_sdk_path}/include/* 

mkdir -p build
cd build


conan install .. bsw/dev  -pr bsw_sdk_profile

conan package ..

conan export-pkg .. bsw/dev  -pr bsw_sdk_profile  -f

conan export-pkg .. bsw/dev  -pr bsw_sdk_profile_linux_relwithdebinfo   -f

conan upload  bsw_sdk/2.0.0@bsw/dev --all --force  -r j6e-dev
# conan upload  j6dvb_system/2024.06.30.intl@rd/test --all --force -r conan远程源
