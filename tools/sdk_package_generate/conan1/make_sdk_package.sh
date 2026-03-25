#!/bin/bash

# check if we are sourced or executed
if [[ ${BASH_SOURCE[0]} != $0 ]]; then
    # sourced
    SCRIPT_PATH=$(dirname $(realpath $BASH_SOURCE))
else
    # executed
    SCRIPT_PATH=$(dirname $(realpath $0))
fi

remote_name="mpc4-develop"
echo "Try adding remote for *upload* (proceed if failed intended)"
if !(conan remote list | grep -q ${remote_name}) ; then
    echo "Adding remote"
    conan remote add ${remote_name} https://artifactory-02.boschdevcloud.com/artifactory/api/conan/mpc4-conan-development-local
    conan user -r ${remote_name} ${USER}@bosch.com
fi

pushd ${SCRIPT_PATH}

#enter Conan 1 virtual env
source /opt/python/conan1/bin/activate

# Debug package
# package_folder="package_sdk_debug"
# rm -rf ${package_folder}
# conan install conanfile_sdk.py -pr:h ./conan_profiles/host_armv8_debug.profile -pr:b ./conan_profiles/build.profile
# conan package    -pf ${package_folder} conanfile_sdk.py
# conan export-pkg -pf ${package_folder} conanfile_sdk.py "horizon/release" --force

# Release package
package_folder="package_sdk_release"
rm -rf ${package_folder}
conan install conanfile_sdk.py -pr:h ../conan_profiles/host_armv8_release.profile -pr:b ../conan_profiles/build.profile
conan package    -pf ${package_folder} conanfile_sdk.py
conan export-pkg -pf ${package_folder} conanfile_sdk.py "horizon/release" --force

echo "Package j6bsdk created"
conan search j6bsdk
echo "Upload via: conan upload -r ${remote_name} --all <your package, see above>"

#leave conan1 env
deactivate

popd
