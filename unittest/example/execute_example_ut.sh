#!/bin/bash

source /opt/python/sofa-cli/bin/activate

# Project directory
PRJ_DIR=$(git rev-parse --show-toplevel)

# Set number of concurrent processes used when building a project
export CMAKE_BUILD_PARALLEL_LEVEL=4

variants=("variant_a" "variant_b" "system_test")
profiles=("ut_gcc_variant_a_Release" "ut_gcc_variant_b_Release" "ut_gcc_variant_a_Release")

# Cleanup build folder
for variant in "${variants[@]}"; do
  if [ -d "$PRJ_DIR/build/$variant" ]; then
    rm -rf $PRJ_DIR/build/$variant  $PRJ_DIR/build/conan_install  $PRJ_DIR/build/test_output/
  fi
done

for profile in "${profiles[@]}"; do
    conan install $PRJ_DIR -if $PRJ_DIR/build/conan_install -b missing -pr $PRJ_DIR/tools/conan/profiles/$profile -c tools.cmake.cmaketoolchain:user_toolchain="['$PRJ_DIR/unittest/example/gcc-linux-x86_64-toolchain-example.cmake']"
done

status=$?
  if [ $status -ne 0 ]; then
      echo "Conan install failed, exiting."
      exit $status
  fi

for variant in "${variants[@]}"; do
    echo "Begin unittest with sofa-cli for: $variant"
    sofa-cli unittest full $variant
done