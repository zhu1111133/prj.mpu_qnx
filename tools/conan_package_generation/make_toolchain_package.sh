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

SCRIPT_PATH=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" >/dev/null && pwd -P)

remote_name="rbadas-shared-conan-dev-local"
echo "Try adding remote for *upload* (proceed if failed intended)"
if !(conan remote list | grep -q ${remote_name}) ; then
    echo "Adding remote"
    conan remote add ${remote_name} https://artifactory-02.boschdevcloud.com/artifactory/api/conan/rbadas-shared-conan-dev-local
    conan user -r ${remote_name} -p ${CONAN_PASSWORD} ${CONAN_LOGIN_USERNAME}@bosch.com
fi

export LATEST_GIT_TAG=$(git describe --tags --abbrev=0)

pushd ${SCRIPT_PATH}

package_folder="package_toolchain"
rm -rf ${package_folder}
conan install conanfile_toolchain.py -pr ./conan_profiles/build.profile
conan package    -pf ${package_folder} conanfile_toolchain.py
conan export-pkg -pf ${package_folder} conanfile_toolchain.py "horizon/release" --force

echo "Package J6EToolChain created"
conan search J6EToolChain
echo "Upload via: conan upload -r ${remote_name} --all <your package, see above>"

popd