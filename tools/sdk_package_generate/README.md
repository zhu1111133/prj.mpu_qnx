# How to build
To generate SDK package run build as documented [here](../../README.md) .<br>
No release build available<br>
# Generate and upload Conan packages
1. Set new version number in conanfile_sdk.py (shall match version used for upload of packages)
2. Execute: 
    - for Conan1: `./tools/sdk_package_generate/conan1/make_sdk_package.sh`
    - for Conan2: `./tools/sdk_package_generate/conan2/make_sdk_package.sh`
3. Upload packages: 
    - for Conan1: 
        - `source /opt/python/conan1/bin/activate`
        - If remote is missing: `conan remote add mpc4-develop https://artifactory-02.boschdevcloud.com/artifactory/api/conan/mpc4-conan-development-local`
        - `conan upload -r mpc4-develop --all <package reference>`
        - `deactivate`
    - for Conan2: `conan upload -r mpc4-develop <package reference>`

