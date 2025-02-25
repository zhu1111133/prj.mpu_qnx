#!/bin/sh

set -x
current_dir=$(dirname "$0")
j6e_output_path="/home/zme2szh/workspace/rb-jetour-adcc-maindev/chipcode/j6e_sdk/out/release-gcc_12.2-64/target/deploy"
rm -rf sdk ubuntu_sdk bin build etc lib include share

SDK_PATH="../../deb/hbrootfs-sdk*.deb"
if [ $# -ne 0 ]; then
    SDK_PATH=$1
fi

mkdir sdk
if ls ${SDK_PATH} 1> /dev/null 2>&1; then
    dpkg-deb -x ${SDK_PATH} ./sdk/
    
    if [ -d "sdk/usr/hobot" ]; then
        cp -r sdk/usr/hobot/* .
    fi

    if [ -d "sdk/usr/include" ]; then
        cp -r sdk/usr/include ./include/
    fi

    if [ -d "sdk/usr/lib/aarch64-linux-gnu/" ]; then
        cp -r sdk/usr/lib/aarch64-linux-gnu/*.so* ./lib/
    fi
else
    echo "No matching .deb files found."
    exit 1
fi

UBUNTU_SDK_PATH="../../deb/rootfs-sdk*.deb"
if [ $# -ne 0 ]; then
    UBUNTU_SDK_PATH=$2
fi

if [ ! -d "sdk" ]; then
    mkdir "sdk"
fi

if ls ${UBUNTU_SDK_PATH} 1> /dev/null 2>&1; then
    dpkg-deb -x ${UBUNTU_SDK_PATH} ./ubuntu_sdk/
    
    if [ -d "ubuntu_sdk/usr/lib/aarch64-linux-gnu/" ]; then
        cp -r ubuntu_sdk/usr/lib/aarch64-linux-gnu/libcjson.so* ./lib/
    fi
else
    echo "No matching .deb files found."
    exit 1
fi

cd include

mkdir vio
cp hb_vio_*.h vio/
cp hb_vpm_*.h vio/

mkdir libmm
cp hb_media*.h libmm/

mkdir isp

cp *isp.h isp/

cd ..
#cd ${j6e_output_path}
#rsync -av  --copy-unsafe-links  rootfs-dev/usr/lib/* ./lib/ 
#rsync -av  --copy-unsafe-links  rootfs-dev/usr/include/* ./include/
#rsync -av  --copy-unsafe-links  rootfs-dev/usr/hobot/lib/* ./lib/
#rsync -av  --copy-unsafe-links  rootfs-dev/usr/hobot/include/* ./include/
#rsync -av  --copy-unsafe-links  basesystem/usr/lib/* ./lib/
#rsync -av  --copy-unsafe-links  basesystem/usr/include/* ./include/
cd ${current_dir}

mkdir build
cd build

# need to replace own conan-profile
#cp ./bsw_profile ~/.conan/profiles

conan install .. bsw/dev -pr bsw_profile_hr_20240730

conan package ..

conan export-pkg .. bsw/dev -pr bsw_profile_hr_20240730 -f
conan upload  hr_j6dvb_system/2024.07.30.bsw_release_0.1@bsw/dev  --all --force   -r j6e-dev
