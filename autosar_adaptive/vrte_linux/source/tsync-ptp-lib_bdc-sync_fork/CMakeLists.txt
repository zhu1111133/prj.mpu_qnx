#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

cmake_minimum_required(VERSION 3.4)

# set Project Name and version
project(tsync-ptp-lib
        LANGUAGES CXX C
        VERSION 1.0.0)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

# Has to be called AFTER the project macro, to be able to read the compiler variable
include(cmake/FindCcache.cmake)

# verbose Make
set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(LIB_NAME rb-tsync-ptp)
set(PTP_DEMO_NAME rb-tsync-ptp-demo)

# Repo Build Options
option(TSYNC_ENABLE_TESTS                 "Enable the Test Framework [default: ON]" ON)
option(TSYNC_ENABLE_PTP_DEMO              "Build the ptp demo application [default: ON]" OFF)
option(DO_COVERAGE                        "Do code coverage with ctc [default: OFF]" OFF)
option(TREAT_WARNINGS_AS_ERRORS           "Treat warnings as errors" ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pedantic -Wall -Wextra -Wnon-virtual-dtor -Wvariadic-macros  -Wuseless-cast")

if(TREAT_WARNINGS_AS_ERRORS)
   set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror")
endif()

find_package(Threads REQUIRED)

############################# UT WORKAROUND PT 1 ##############################
# Quick workaround to deploy UT dependent libraries to Cloudia image.
# Specifically do NOT use Conan exported CMake variables here, as it
# breaks the Native Linux Builds.
if(TSYNC_ENABLE_TESTS)
    set(UT_LIBPATH "${CMAKE_SOURCE_DIR}/ut_libs")
    file(MAKE_DIRECTORY ${UT_LIBPATH})
endif()

# See src/CMakeLists.txt for Part 2 of the workaround
############################# UT WORKAROUND ENDS ##############################

# Add special targets to only build/install certain parts.
# These can be called with:
# _build> cmake --build . --target <target>
add_custom_target(build_library)
add_custom_target(install_library
        COMMAND "${CMAKE_COMMAND}"
                --install .
                --component=library
        COMMENT "Install Library"
        DEPENDS build_library
    )

if(TSYNC_ENABLE_TESTS)
# UTs
    add_custom_target(build_UT)
    add_custom_target(install_UT
            COMMAND "${CMAKE_COMMAND}"
                    --install .
                    --component=UT
            COMMENT "Install UT"
            DEPENDS build_UT
    )
    add_custom_target(build_BT)
    add_custom_target(install_BT
            COMMAND "${CMAKE_COMMAND}"
                    --install .
                    --component=BT
            COMMENT "Install BT"
            DEPENDS build_BT
    )
endif()

add_subdirectory(src)

# TESTING switch
if (TSYNC_ENABLE_TESTS)
    add_subdirectory(tests)
endif ()

# demo switches
if (TSYNC_ENABLE_PTP_DEMO)
    add_subdirectory(ptp-demo)
endif ()

install(DIRECTORY include/
        DESTINATION include
        COMPONENT library
        PATTERN "bosch/vrte/tsync/internal" EXCLUDE
    )

# process the cmake find_package template files
configure_file(${CMAKE_SOURCE_DIR}/cmake/${PROJECT_NAME}Config.cmake.in ${PROJECT_BINARY_DIR}/find_package/${PROJECT_NAME}Config.cmake @ONLY)
configure_file(${CMAKE_SOURCE_DIR}/cmake/${PROJECT_NAME}ConfigVersion.cmake.in ${PROJECT_BINARY_DIR}/find_package/${PROJECT_NAME}ConfigVersion.cmake @ONLY)

# install the cmake find_package template files
install(FILES ${PROJECT_BINARY_DIR}/find_package/${PROJECT_NAME}Config.cmake DESTINATION lib/cmake/${PROJECT_NAME} COMPONENT library)
install(FILES ${PROJECT_BINARY_DIR}/find_package/${PROJECT_NAME}ConfigVersion.cmake DESTINATION lib/cmake/${PROJECT_NAME} COMPONENT library)

message(STATUS)
message(STATUS "-------------------------------------------------------------------------------")
message(STATUS "Project Name = ${PROJECT_NAME}, build for Version = ${PROJECT_VERSION}")
message(STATUS "TSYNC_ENABLE_TESTS = ${TSYNC_ENABLE_TESTS}")
message(STATUS "TSYNC_ENABLE_PTP_DEMO = ${TSYNC_ENABLE_PTP_DEMO}")
message(STATUS "DO_COVERAGE = ${DO_COVERAGE}")
message(STATUS "TREAT_WARNINGS_AS_ERRORS = ${TREAT_WARNINGS_AS_ERRORS}" )
message(STATUS "-------------------------------------------------------------------------------")
message(STATUS)
