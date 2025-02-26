echo "Performing clean build for Standalone Release"

set ADD_BUILD_CMAKE_GENOPTIONS=-DAR_VERSION=R1810 -DCONFIG_TYPE=MANUAL

call .\test_framework\perform_clean_build_for_SCA.bat