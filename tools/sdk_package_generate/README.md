# How to build
To generate SDK package run build for debug and release.<br>
Build is executed from terminal (not in DevContainer as not completely set up).<br>
1. Run debug build:<br>
cd chipcode/j6e_sdk_qnx/<br>
source build_tools/Compiler/qnx800/qnxsdp-env.sh<br>
make lunch<br>
source envsetup.sh<br>
bdall<br>
2. Run release build:<br>
No release build available<br>
# Generate and upload Conan packages
To generate and upload Conan packages use Conan installation in MPU DevContainer
1. Set new version number in conanfile_sdk.py (shall match version used for upload of packages)
2. Execute: `./make_sdk_package.sh`
3. Upload packages: `conan upload -r mpc4-conan-temp-local --all J6ESDK/4.3.0@horizon/release`

