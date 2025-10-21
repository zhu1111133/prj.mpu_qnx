#!/bin/bash

source /opt/python/sofa-cli/bin/activate

# Project directory
PRJ_DIR=$(git rev-parse --show-toplevel)

# Set number of concurrent processes used when building a project
export CMAKE_BUILD_PARALLEL_LEVEL=4

variants=("variant_a" "variant_b")
profiles=("ut_gcc_variant_a_Release" "ut_gcc_variant_b_Release")

# Cleanup build folder
for variant in "${variants[@]}"; do
  if [ -d "$PRJ_DIR/build/$variant" ]; then
    rm -rf $PRJ_DIR/build/$variant $PRJ_DIR/build/conan_install $PRJ_DIR/build/test_output/
  fi
done

# Check current conan version and adapt conan call correctly
if [[ $(conan --version | grep -oP 'Conan version \K\d+') != 1 ]]; then
    # Conan 1 install command
    for profile in "${profiles[@]}"; do

      # Extract variant from profile name
      if [[ $profile == *"variant_a"* ]]; then
        variant="variant_a"
      elif [[ $profile == *"variant_b"* ]]; then
        variant="variant_b"
      fi
      
      conan install $PRJ_DIR/unittest/example -if $PRJ_DIR/build/$variant/conan_install -b missing -pr $PRJ_DIR/tools/conan/profiles/$profile
    done
else
    for profile in "${profiles[@]}"; do
      conan install $PRJ_DIR/unittest/example -b missing -pr $PRJ_DIR/tools/conan/profiles/$profile
    done
fi

status=$?
  if [ $status -ne 0 ]; then
      echo "Conan install failed, exiting."
      exit $status
  fi

cd $PRJ_DIR/unittest/example

for variant in "${variants[@]}"; do
    echo "Begin unittest with sofa-cli for: $variant"
    sofa-cli unittest preset $variant

done