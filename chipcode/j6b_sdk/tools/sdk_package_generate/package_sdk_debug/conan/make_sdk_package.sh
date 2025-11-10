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

export CONAN_SCRIPT_PATH=$SCRIPT_PATH

remote_name="mpc4-conan-development-local"
echo "Try adding remote for *upload* (proceed if failed intended)"
if !(conan remote list | grep -q ${remote_name}) ; then
    echo "Adding remote"
    conan remote add ${remote_name} https://artifactory-02.boschdevcloud.com/artifactory/api/conan/mpc4-conan-development-local
    conan user -r ${remote_name} -p ${CONAN_PASSWORD} ${CONAN_LOGIN_USERNAME}@bosch.com
fi

export LATEST_GIT_TAG=$(git describe --tags --abbrev=0)

pushd ${SCRIPT_PATH}

conanfile="conanfile_sdk.py"

# Debug package
package_folder="package_sdk_debug"
rm -rf ${package_folder}
conan install ${conanfile} -pr:h ${SCRIPT_PATH}/conan_profiles/host_armv8_qnx.profile -pr:b ${SCRIPT_PATH}/conan_profiles/build.profile -s:h build_type=Debug
conan package    -pf ${package_folder} ${conanfile}
conan export-pkg -pf ${package_folder} ${conanfile} "horizon/release" --force

# Release package
# package_folder="package_sdk_release"
# rm -rf ${package_folder}
# conan install ${conanfile} -pr:h ${SCRIPT_PATH}/conan_profiles/host_armv8_qnx.profile -pr:b ${SCRIPT_PATH}/conan_profiles/build.profile -s:h build_type=Release
# conan package    -pf ${package_folder} ${conanfile}
# conan export-pkg -pf ${package_folder} ${conanfile} "horizon/release" --force

echo "Package J6ESDK created"
conan search J6ESDK
echo "Upload via: conan upload -r ${remote_name} --all <your package, see above>"

popd
