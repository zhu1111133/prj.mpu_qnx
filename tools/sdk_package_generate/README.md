# How to build
To generate SDK package run build as documented [here](../../README.md) .<br>
No release build available<br>
# Generate and upload Conan packages
1. Set new version number in conanfile_sdk.py (shall match version used for upload of packages)
2. Execute: `./tools/sdk_package_generate/make_sdk_package.sh`
3. Upload packages: `conan upload -r mpc4-develop --all j6bsdk/0.5.0.3@horizon/release`

