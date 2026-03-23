cmake_minimum_required(VERSION 3.10)

if (CMAKE_TOOLCHAIN_FILE)
    message(STATUS "Using CMAKE_TOOLCHAIN_FILE: " ${CMAKE_TOOLCHAIN_FILE})
else ()
    if ("${CROSS_COMPILE}" STREQUAL "")
        set(CMAKE_SYSTEM_NAME Linux)
        set(CMAKE_SYSTEM_VERSION 1)
    else ()
        set(CMAKE_C_COMPILER   $ENV{CROSS_COMPILE}gcc)
        set(CMAKE_CXX_COMPILER $ENV{CROSS_COMPILE}g++)
        set(CMAKE_SYSTEM_PROCESSOR arm64)
    endif ()
endif ()

# set the project name
if ("${HB_PKG_LIBHBPOWERCTL_VERSION}" STREQUAL "")
    set(POWERCTL_VERSION_STRING "0.1.1")
else ()
    set(POWERCTL_VERSION_STRING ${HB_PKG_LIBHBPOWERCTL_VERSION})
endif ()
message(STATUS "Package Version: " ${POWERCTL_VERSION_STRING})
string(REPLACE "." ";" VERSION_LIST ${POWERCTL_VERSION_STRING})
list(GET VERSION_LIST 0 POWERCTL_VERSION_MAJOR)
list(GET VERSION_LIST 1 POWERCTL_VERSION_MINOR)
list(GET VERSION_LIST 2 POWERCTL_VERSION_PATCH)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(
    -ggdb
    )

project(powerctl VERSION ${POWERCTL_VERSION_STRING})

set(CMAKE_BUILD_WITH_INSTALL_RPATH on)

# add the powerctl library
add_subdirectory(lib)
add_subdirectory(hb_powman)
add_subdirectory(test)
