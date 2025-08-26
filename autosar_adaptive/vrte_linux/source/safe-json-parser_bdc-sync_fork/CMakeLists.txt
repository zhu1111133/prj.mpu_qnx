# @copyright 2020 Robert Bosch GmbH. All rights reserved.

cmake_minimum_required(VERSION 3.15)
project(safe-json-parser-lib VERSION 0.1.0)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

# CMAKE OPTIONS
list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
set(CMAKE_VERBOSE_MAKEFILE OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Disable VRTEB command logger
set (SkipCommandLogger ON)

# BUILD OPTIONS
option(ENABLE_DEBUGGING "Enable Debugging flags in vrteb [default: OFF]" OFF)
option(ARA_ENABLE_TESTS "Enable the UnitTest Framework [default: ON]" ON)

option(OS_LINUX "Linux target operating system" OFF)
option(OS_QNX "QNX target operating system" ON)

#Options controlled via Conan
# Disable the next line if there is a value from conan
option(ENABLE_COVERAGE "Enable coverage instrumentation [default: ON]" ON)

find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM)
    set_property(GLOBAL PROPERTY RULE_LAUNCH_COMPILE "${CCACHE_PROGRAM}")
endif()

# NO in-source build
if(" ${CMAKE_SOURCE_DIR}" STREQUAL " ${CMAKE_BINARY_DIR}")
    message(FATAL_ERROR "In-source builds are not allowed")
endif()

# Debugging
if (ENABLE_DEBUGGING)
    include(vrteb_modify_flags)
    vrteb_add_cxx_flags(GLOBAL FLAGS "-g3" "-ggdb" "-O0")
    vrteb_delete_cxx_flags(GLOBAL FLAGS "-O1")
endif()


# Add special targets to only build/install certain parts.
# These can be called with:
# _build> cmake --build . --target <target>

# safe-json-parser library
add_custom_target(build_library)

add_custom_target(install_library
    COMMAND "${CMAKE_COMMAND}" 
            --install .
            --component=library
    COMMENT "Install library"
    DEPENDS build_library
    )

if (ARA_ENABLE_TESTS)

    # BTs
    add_custom_target(build_BT)

    add_custom_target(install_BT
        COMMAND "${CMAKE_COMMAND}" 
                --install .
                --component=BT
        COMMENT "Install BT"
        DEPENDS build_BT
        )

    # SCTs
    # No SCT in this project for now
    # add_custom_target(build_SCT)
    #
    # add_custom_target(install_SCT
    #     COMMAND "${CMAKE_COMMAND}" 
    #             --install .
    #             --component=SCT
    #     COMMENT "Install SCT"
    #     DEPENDS build_SCT
    #     )

    # UTs
    add_custom_target(build_UT)

    add_custom_target(install_UT
        COMMAND "${CMAKE_COMMAND}" 
                --install .
                --component=UT
        COMMENT "Install UT"
        DEPENDS build_UT
        )
endif ()

add_subdirectory(include)
add_subdirectory(source)

# Testing
if (ARA_ENABLE_TESTS)
    add_subdirectory(tests)
endif ()

# process the cmake find_package template files
configure_file(${CMAKE_SOURCE_DIR}/cmake/${PROJECT_NAME}Config.cmake.in ${PROJECT_BINARY_DIR}/find_package/${PROJECT_NAME}Config.cmake @ONLY)
configure_file(${CMAKE_SOURCE_DIR}/cmake/${PROJECT_NAME}ConfigVersion.cmake.in ${PROJECT_BINARY_DIR}/find_package/${PROJECT_NAME}ConfigVersion.cmake @ONLY)
# install the cmake find_package template files
install(
    FILES ${PROJECT_BINARY_DIR}/find_package/${PROJECT_NAME}Config.cmake 
    DESTINATION lib/cmake/${PROJECT_NAME} 
    COMPONENT library
    )

install(
    FILES ${PROJECT_BINARY_DIR}/find_package/${PROJECT_NAME}ConfigVersion.cmake 
    DESTINATION lib/cmake/${PROJECT_NAME} 
    COMPONENT library
    )
