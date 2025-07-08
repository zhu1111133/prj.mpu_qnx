# How to build
To generate SDK package run build for debug and release.<br>
Build is executed from terminal (not in DevContainer as not completely set up).<br>
1. Run debug build:<br>
./build.sh -P jetour_qnx<br>
2. Run release build:<br>
./build.sh -P jetour_qnx -t release<br>
# Generate and upload Conan packages
To generate and upload Conan packages use Conan installation in MPU DevContainer
1. Set new version number in conanfile_sdk.py (shall match version used for upload of packages)
2. Execute: `./make_sdk_package.sh`
3. Upload packages: `conan upload -r mpc4-conan-temp-local --all J6ESDK/12.3.0@horizon/release`

