cmake_minimum_required(VERSION 3.24)
message(STATUS "Variant: " ${VARIANT})
project(mpc4_mpu LANGUAGES C CXX)

# Enable Verbose when building with Cmake
# set(CMAKE_VERBOSE_MAKEFILE TRUE)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Set output folder for generated binaries
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(${CMAKE_BINARY_DIR}/../conan_install/conan_paths.cmake)

if( ${ENABLE_UNITTEST} )
    set(SCRIPTS_ROOT_DIR ${CMAKE_CURRENT_LIST_DIR}/unittest/example/configs/gtest CACHE INTERNAL "Scripts folder Gtest")

    find_package(GTest REQUIRED)

    enable_testing()

    add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/unittest/example/variants)

endif()