# @copyright 2023-2024 ETAS GmbH. All rights reserved.

cmake_minimum_required (VERSION 3.13)

project (diagnostic-example-apps
    LANGUAGES CXX
    VERSION 0.1.0
)

# Include the external dependencies through conan
if(EXISTS ${CMAKE_BINARY_DIR}/../conanbuildinfo.cmake)
    message(STATUS "conanbuildinfo file found")

    # Not set yet, set to avoid warning when including the cmake file
    cmake_policy(SET CMP0011 NEW)
    cmake_policy(SET CMP0054 NEW)
    include(${CMAKE_BINARY_DIR}/../conanbuildinfo.cmake)
    set(CMAKE_FIND_ROOT_PATH ${CONAN_CMAKE_MODULE_PATH} ${CMAKE_FIND_ROOT_PATH})
    if(DEFINED CONAN_INCLUDE_DIRS)
        include_directories("${CONAN_INCLUDE_DIRS}")
    endif(DEFINED CONAN_INCLUDE_DIRS)
endif()

add_subdirectory(AuthenticationApp)
add_subdirectory(LogTransferApp)
add_subdirectory(SensorApp)
