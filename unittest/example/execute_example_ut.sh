#!/bin/bash

# Project directory
PRJ_DIR="$(dirname "$(realpath "$0")")"

# Cleanup build folder
if [ -d "$PRJ_DIR/build" ]; then
  rm -rf $PRJ_DIR/build
fi

profiles=("ut_gcc_variant_a_Release", "ut_gcc_variant_b_Release")

for profile in "${variants[@]}"; do
    conan install $PRJ_DIR -if $PRJ_DIR/build -b missing -pr $PRJ_DIR/tools/conan/profiles/$profile -c tools.cmake.cmaketoolchain:user_toolchain="['$PRJ_DIR/unittest/example/gcc-linux-x86_64-toolchain-example.cmake']"
done

status=$?
  if [ $status -ne 0 ]; then
      echo "Conan install failed, exiting."
      exit $status
  fi

variants=("variant_a" "variant_b")

for variant in "${variants[@]}"; do
    echo "Begin unittest with sofa-cli for variant: $variant"
    sofa-cli unittest full $variant
done