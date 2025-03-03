echo "Performing clean build for Standalone Release"

export ADD_BUILD_CMAKE_GENOPTIONS="-DAR_VERSION=R1810 -DCONFIG_TYPE=MANUAL"

./test_framework/perform_clean_build_for_SCA.sh