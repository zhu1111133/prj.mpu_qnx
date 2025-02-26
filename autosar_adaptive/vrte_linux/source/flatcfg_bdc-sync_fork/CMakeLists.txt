# @copyright 2021 Robert Bosch GmbH. All rights reserved.

cmake_minimum_required(VERSION 3.15)
project(flatcfg-lib VERSION 4.0.3)

include(GNUInstallDirs)

# CMAKE OPTIONS
list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
set(CMAKE_VERBOSE_MAKEFILE OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Disable VRTEB command logger
set (SkipCommandLogger ON)

# BUILD OPTIONS
option(ARA_ENABLE_TESTS "Enable the UnitTest Framework [default: ON]" ON)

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


# ara-core
find_package(core-types REQUIRED)

# Add special targets to only build/install certain parts.
# These can be called with:
# _build> cmake --build . --target <target>

# flatcfg library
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

# Create demo (temp only to check if it works)
# new demo
# add_subdirectory(examples/generator)

# Testing
if (ARA_ENABLE_TESTS)
    add_subdirectory(tests)
endif ()

# process the cmake find_package template files
configure_file(${CMAKE_SOURCE_DIR}/cmake/${PROJECT_NAME}Config.cmake.in ${PROJECT_BINARY_DIR}/find_package/${PROJECT_NAME}Config.cmake @ONLY)
# install the cmake find_package template files
install(
    FILES ${PROJECT_BINARY_DIR}/find_package/${PROJECT_NAME}Config.cmake 
    DESTINATION lib/cmake/${PROJECT_NAME} 
    )

# Generate and install the ConfigVersion.cmake file
include(CMakePackageConfigHelpers)
write_basic_package_version_file("${PROJECT_NAME}ConfigVersion.cmake"
                                 VERSION ${PROJECT_VERSION}
                                 COMPATIBILITY SameMajorVersion)
install(FILES ${PROJECT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake 
        DESTINATION lib/cmake/${PROJECT_NAME} 
        COMPONENT library)

# Install all provided mocks
install(
    FILES ${CMAKE_SOURCE_DIR}/tests/common/external_mock/mock_flatcfg.h
    DESTINATION share/include/mocks
    COMPONENT library
    )

# Install the demo
install(
    DIRECTORY ${CMAKE_SOURCE_DIR}/examples/flatcfg_demo
    DESTINATION share/demo
    COMPONENT library
    PATTERN "_*" EXCLUDE
    )
