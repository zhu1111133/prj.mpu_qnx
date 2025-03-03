#!/bin/bash -e
pkg_name=einc
pkg_version=1.0.0
gtest_src_folder="$(pwd)/../build/_build_qnx_aarch64/gtest/CMakeFiles/einc_gtest.dir"
gtest_build_folder=$(pwd)/../build/_build_qnx_aarch64/gtest/CMakeFiles/einc_gtest.dir/build
coverage_exclusions="${pkg_name}_coverage_total.info '/usr/include/*' '/usr/lib/*' '**/gmock/*' '**/mock/*' '**/gtest/*' '**/test/*' '**/examples/*'"
gcov_executable=$(pwd)/../../../driveos/qnx_sdp71/host/linux/x86_64/usr/bin/aarch64-unknown-nto-qnx7.1.0-gcov

mkdir -p ${gtest_build_folder}
pushd ${gtest_build_folder} > /dev/null
echo "Current directory: "$(pwd)

gcovr -x -r ${gtest_build_folder} --gcov-executable=${gcov_executable} -o ${pkg_name}_cov.xml

lcov --gcov-tool=${gcov_executable} --rc lcov_branch_coverage=1 -q -c -d ${gtest_src_folder} -o ${pkg_name}_cov_all.info  
lcov --gcov-tool=${gcov_executable} --rc lcov_branch_coverage=1 --extract ${pkg_name}_cov_all.info '*/einc_server/src/*.cpp' -o ${pkg_name}_cov.info
#lcov --gcov-tool=${gcov_executable} --rc lcov_branch_coverage=1 --remove ${pkg_name}_cov_all.info '*/qnx_sdp71/*' '*/vrte/*' -o ${pkg_name}_cov.info

genhtml ${pkg_name}_cov.info --output-directory ${gtest_build_folder}/covhtml

popd > /dev/null


