#!/bin/bash -e
pkg_name=otaclient
pkg_version=1.0.0
cur_build_folder="$(pwd)/build/_build_qnx_aarch64/src/"
build_folder=$(pwd)/build/_build_qnx_aarch64/src/
coverage_exclusions="${pkg_name}_coverage_total.info '/usr/include/*' '/usr/lib/*' '**/gmock/*' '**/mock/*' '**/gtest/*' '**/test/*' '**/examples/*'"
gcov_executable=$(pwd)/../../driveos/qnx_sdp71/host/linux/x86_64/usr/bin/aarch64-unknown-nto-qnx7.1.0-gcov


pushd ${build_folder} > /dev/null
echo $(pwd)

gcovr -x -r ${cur_build_folder} --gcov-executable=${gcov_executable} -o ${pkg_name}_coverage.xml

# 1. create baseline coverage data file
lcov --capture --initial --directory ${build_folder} --gcov-tool=${gcov_executable} --output-file ${pkg_name}_coverage_base.info

# 2. create test coverage data file
lcov -c -d ${build_folder} --gcov-tool=${gcov_executable} --output-file ${pkg_name}_coverage_temp.info

# 3. combine baseline and test coverage data
lcov --gcov-tool=${gcov_executable} --add-tracefile ${pkg_name}_coverage_base.info --add-tracefile ${pkg_name}_coverage_temp.info --output-file ${pkg_name}_coverage_total.info

# 4. combine baseline and test coverage data
lcov --gcov-tool=${gcov_executable} --remove ${coverage_exclusions} -o ${pkg_name}_coverage.info

genhtml ${pkg_name}_coverage.info --output-directory $(pwd)/build/covhtml

popd > /dev/null


