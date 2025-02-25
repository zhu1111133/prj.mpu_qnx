#!/bin/sh

set -x

GCC_TOOLCHAIN_PATH="../../deb/aarch64-linux-hb-gcc_12.2.0_amd64.deb"
if [ $# -ne 0 ]; then
    GCC_TOOLCHAIN_PATH=$1
fi

if ls ${GCC_TOOLCHAIN_PATH} 1> /dev/null 2>&1; then
    dpkg -x ${GCC_TOOLCHAIN_PATH} .
else
    echo "No matching ${GCC_TOOLCHAIN_PATH} files found"
fi


cp bosch_gcc12_conan_pkg_profile ~/.conan/profiles/

rm -rf build 
mkdir build
cd build

conan install .. bsw/dev -pr bosch_gcc12_conan_pkg_profile

# conan build ..  --> cmake

conan package ..

conan export-pkg .. bsw/dev -pr bosch_gcc12_conan_pkg_profile -f

conan upload cross_compiler_aarch64_gcc12/0.0.1@bsw/dev --all --force -r j6e-dev
# conan upload cross_compiler_aarch64_gcc12/0.0.1@bsw/dev --all --force -r conan-test
