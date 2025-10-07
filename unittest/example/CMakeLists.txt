cmake_minimum_required(VERSION 3.24)
message(STATUS "Variant: " ${VARIANT})
project(mpc4_mpu LANGUAGES C CXX)

# Enable Verbose when building with Cmake
# set(CMAKE_VERBOSE_MAKEFILE TRUE)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Set CMAKE_BUILD_TYPE explicitly in case of not using CMake preset build option
if (NOT DEFINED ${CMAKE_BUILD_TYPE})
    if (BUILD_TYPE STREQUAL "release")
        set(CMAKE_BUILD_TYPE "Release")
    else()
        set(CMAKE_BUILD_TYPE "Debug")
    endif()
endif()

# Set output folder for generated binaries
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Include conan toolchain file to fetch dependencies paths and settings 
# in case of not using the CMake preset build option (adapt location based on conanfile.py generators location)
include("${CMAKE_BINARY_DIR}/../conan_install/conan_toolchain.cmake")

if( ${ENABLE_UNITTEST} )
    find_package(GTestGeneric REQUIRED)

    setup_gtest_generic(
        VARIANT_NAME ${VARIANT}
        COCO_INSTRUMENTATION_ENABLED ${COCO_INSTRUMENTATION_ENABLED}
    )

    enable_testing()

    add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/variants)

endif()