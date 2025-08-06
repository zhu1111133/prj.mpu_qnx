#!/bin/bash

# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ==============================================================================

# check if we are sourced or executed
if [[ ${BASH_SOURCE[0]} != $0 ]]; then
    # sourced
    SCRIPT_PATH=$(dirname $(realpath $BASH_SOURCE))
else
    # executed
    SCRIPT_PATH=$(dirname $(realpath $0))
fi

build_for_camsys=false


usage() { echo "Usage: $0 [-cam : Build for Camsys] " 1>&2; exit 1; }

showHelp() {
# `cat << EOF` This means that cat should stop reading when EOF is detected
cat << EOF
Usage: ./build.sh [-hrc]
-h, -help,          --help                  Display help
-k, -cam            --cam                   Build for Camsys
EOF
}

options=$(getopt -l "help,cam" -o "hk" -a -- "$@")

eval set -- "$options"

while true
do
case "$1" in
-h|--help)
    showHelp
    exit 0
    ;;
-k|--cam)
    build_for_camsys=true
    ;;
--)
    shift
    break;;
esac
shift
done

remote_name="rbadas-shared-conan-dev-local"
echo "Try adding remote for *upload* (proceed if failed intended)"
if !(conan remote list | grep -q ${remote_name}) ; then
    echo "Adding remote"
    conan remote add ${remote_name} https://artifactory-02.boschdevcloud.com/artifactory/api/conan/rbadas-shared-conan-dev-local
    conan user -r ${remote_name} -p ${CONAN_PASSWORD} ${CONAN_LOGIN_USERNAME}@bosch.com
fi

export BUILD_FOR_CAM=$build_for_camsys

conanfile="conanfile_sdk.py"

if [ "$build_for_camsys" = true ] ; then
    git_tag=$(git describe --tags --abbrev=0) 
    export LATEST_GIT_TAG="${git_tag}_noCamSys"
    conanfile="conanfile_sdk_camsys.py"
else
    export LATEST_GIT_TAG=$(git describe --tags --abbrev=0)
fi

pushd ${SCRIPT_PATH}

# Workaround for libcjson.so.1: Create libcjson.so as symlink to libcjson.so.1
# Workaround for libjsoncpp.so.1.9.5: Create libcjson.so as symlink to libjsoncpp.so
# Workaround for libgdcbin.so.1: Create libcjson.so as symlink to libgdcbin.so
# Workaround for libidu.so.1: Create libcjson.so as symlink to libidu.so
pushd ../../chipcode/j6e_sdk/out/debug-gcc_12.2-64/target/deploy/basesystem/lib
rm -f libidu.so
ln -s libidu.so.1 libidu.so
popd

pushd ../../chipcode/j6e_sdk/out/debug-gcc_12.2-64/target/deploy/rootfs/usr/lib/aarch64-linux-gnu
rm -f libcjson.so libjsoncpp.so libgdcbin.so
ln -s libcjson.so.1 libcjson.so
ln -s libjsoncpp.so.1.9.5 libjsoncpp.so
ln -s libgdcbin.so.1 libgdcbin.so
popd

pushd ../../chipcode/j6e_sdk/out/release-gcc_12.2-64/target/deploy/basesystem/lib
rm -f libidu.so
ln -s libidu.so.1 libidu.so
popd

pushd ../../chipcode/j6e_sdk/out/release-gcc_12.2-64/target/deploy/rootfs/usr/lib/aarch64-linux-gnu
rm -f libcjson.so libjsoncpp.so libgdcbin.so
ln -s libcjson.so.1 libcjson.so
ln -s libjsoncpp.so.1.9.5 libjsoncpp.so
ln -s libgdcbin.so.1 libgdcbin.so
popd

# Debug package
package_folder="package_sdk_debug"
rm -rf ${package_folder}
conan install ${conanfile} -pr:h ./conan_profiles/host_armv8_debug.profile -pr:b ./conan_profiles/build.profile
conan package    -pf ${package_folder} ${conanfile}
conan export-pkg -pf ${package_folder} ${conanfile} "horizon/release" --force

# Release package
package_folder="package_sdk_release"
rm -rf ${package_folder}
conan install ${conanfile} -pr:h ./conan_profiles/host_armv8_release.profile -pr:b ./conan_profiles/build.profile
conan package    -pf ${package_folder} ${conanfile}
conan export-pkg -pf ${package_folder} ${conanfile} "horizon/release" --force

echo "Package J6ESDK created"
conan search J6ESDK
echo "Upload via: conan upload -r ${remote_name} --all <your package, see above>"

popd
