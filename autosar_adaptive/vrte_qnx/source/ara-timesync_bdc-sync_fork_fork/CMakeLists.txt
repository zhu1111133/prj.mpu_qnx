# =================================================================================
#  C O P Y R I G H T
# ---------------------------------------------------------------------------------
# Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =================================================================================
cmake_minimum_required(VERSION 3.13)

# Unfortunately, even if our implementation is pure C++ - CMake fails the build with a
# "Unable to determine linker language for ctchota" unless 'C' is also specified as a
# language in our project here.
project(ara-timesync
        LANGUAGES CXX C
        VERSION 6.0.3
    )

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(PREFIX "${PROJECT_NAME}")
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# Global includes
include(GNUInstallDirs)
include(cmake/FindCcache.cmake)

# Set binary names and install paths
set(LIB_NAME rb-tsync)
set(PTP_LIB_NAME rb-tsync-ptp)
set(UTILITY_LIB_NAME rb-tsync-utility)
set(DAEMON_NAME rb-tsyncd)
set(DEMO_NAME tsync-demo)
set(PTP_DEMO_NAME tsync-ptp-demo)
set(E2E_TEST_APP_NAME tsync-e2e_test)
set(DSL_INSTALL_DIR "studioartifacts/dsls")

if(NOT EXISTS "${CMAKE_BINARY_DIR}/conanbuildinfo.cmake")
   message(STATUS "conanbuildinfo.cmake not found in build folder, continue with regular build")
else()
    message(STATUS "Using conanbuildinfo.cmake")
    # Allow to use any other compiler that defined in settings
    set(CONAN_DISABLE_CHECK_COMPILER TRUE)

    include(${CMAKE_BINARY_DIR}/conanbuildinfo.cmake)
    conan_basic_setup()
endif()


####################################### CMake Build Opts - BEGIN #######################################

option(WITH_TSYNC_LIB               "Enables the compilation of the ara-tsync library"              OFF)
option(WITH_TSYNC_LIB_TESTS         "Enables the build of the ara-tsync library tests"              OFF)
option(WITH_TSYNC_PTP_LIB           "Enables the compilation of the tsync-ptp-lib"                  OFF)
option(WITH_TSYNC_PTP_LIB_TESTS     "Enables the build of the tsync-ptp-lib tests"                  OFF)
option(WITH_TSYNC_DAEMON            "Enables the compilation of the ara-tsync daemon"               OFF)
option(WITH_TSYNC_DAEMON_TESTS      "Enables the build of the tsync-daemon tests"                   OFF)

option(WITH_TSYNC_PTP_DEMO          "Enables the compilation of the ara-tsync-ptp demo"             OFF)
option(WITH_E2E_TEST_APP            "Enables the compilation of the tsync e2e test application"     OFF)
option(WITH_TSYNC_ABI_CHECK         "Enables performing ABI checks on the ara-tsync libraries."     OFF)
option(TREAT_WARNINGS_AS_ERRORS     "Treat warnings as errors"                                      OFF)

# CMake Test options
option(WITH_TSYNC_UT                "Enables the compilation of unit-tests"                         ON)
option(WITH_TSYNC_UT_CTC_ANNOTATION "Support annotations in code coverage report"                   ON)
option(WITH_TSYNC_QT                "Enables the compilation of qualification-tests"                ON)
option(DO_COVERAGE                  "Enable build with ctc tooling"                                 OFF)

######################################## CMake Build Opts - END ########################################

if(TREAT_WARNINGS_AS_ERRORS)
   set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror")
endif()

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pedantic -Wnon-virtual-dtor -Wconversion -Wvariadic-macros -Wuseless-cast")

######################################## Package dependencies ########################################

find_package(Threads REQUIRED)
find_package(core-types REQUIRED)
include(${PROJECT_SOURCE_DIR}/cmake/cfgs_generator.cmake)

if(WITH_TSYNC_PTP_LIB)
    # required for BTs
    set(WITH_TSYNC_DAEMON "ON")
endif()

if (WITH_TSYNC_DAEMON)
    set(WITH_TSYNC_LIB "ON")
    find_package(exm-executionclient-lib REQUIRED)
    find_program(FLATC NAMES flatc REQUIRED)
    find_package(flatbuffers REQUIRED)
    find_package(flatcfg-lib REQUIRED)
endif()

# TSync PTP Demo Application
if(WITH_TSYNC_PTP_DEMO)
    set(WITH_TSYNC_PTP_LIB "ON")
    set(WITH_TSYNC_LIB "ON")
    set(WITH_TSYNC_QT "OFF")
    set(WITH_TSYNC_UT "OFF")
    find_package(exm-executionclient-lib REQUIRED)
	add_subdirectory(ptp-lib-demo)
endif()

# TSync E2E Test Application
if(WITH_E2E_TEST_APP)
    set(WITH_TSYNC_LIB "ON")
	add_subdirectory(e2e-test)
endif()

######################## UT WORKAROUND P1 ###########################
# Quick workaround to deploy UT dependent libraries to Cloudia image.
# Specifically do NOT use Conan exported CMake variables here, as it
# breaks the Native Linux Builds.
if(WITH_TSYNC_UT)
    set(UT_LIBPATH "${CMAKE_SOURCE_DIR}/ut_libs")
    file(MAKE_DIRECTORY ${UT_LIBPATH})

    if(WITH_TSYNC_DAEMON OR WITH_TSYNC_LIB)
        find_library(UT_CORELIB core-types REQUIRED)
        find_library(UT_JSONLIB rb-json-parser REQUIRED)
        find_library(UT_EXMLIB rb-ara-exec REQUIRED)
        find_library(UT_FLATCFG flatcfg REQUIRED)
        file(COPY ${UT_CORELIB} ${UT_JSONLIB} ${UT_EXMLIB} ${UT_FLATCFG}
            DESTINATION ${UT_LIBPATH})
   endif()
endif()

# SEE src/CMakeLists.txt for Part 2
###################### UT WORKAROUND ENDS ###########################

######################################################################
# Add special targets to only build/install certain parts.
# These can be called with: _build> cmake --build . --target <target>

add_custom_target(build_library)
add_custom_target(install_library
        COMMAND "${CMAKE_COMMAND}"
                --install .
                --component=library
        COMMENT "Install Library"
        DEPENDS build_library
    )

add_custom_target(build_daemon)
add_custom_target(install_daemon
        COMMAND "${CMAKE_COMMAND}"
                --install .
                --component=daemon
        COMMENT "Install Daemon"
        DEPENDS build_daemon
    )

if(WITH_TSYNC_QT)
    add_custom_target(build_BT)
    add_custom_target(install_BT
            COMMAND "${CMAKE_COMMAND}"
                    --install .
                    --component=BT
            COMMENT "Install BT"
            DEPENDS build_BT
        )
endif()

if(WITH_TSYNC_UT)
    add_custom_target(build_UT)
    add_custom_target(install_UT
            COMMAND "${CMAKE_COMMAND}"
                    --install .
                    --component=UT
            COMMENT "Install UT"
            DEPENDS build_UT
        )
endif()

######################################################################

add_subdirectory(model)
add_subdirectory(src/bosch/vrte)
add_subdirectory(src/ara/tsync)
add_subdirectory(src/ecucfgdsl)

if(WITH_TSYNC_LIB_TESTS OR WITH_TSYNC_PTP_LIB_TESTS OR WITH_TSYNC_DAEMON_TESTS)
   add_subdirectory(tests)
endif()

if(WITH_TSYNC_PTP_LIB)
    configure_file(${CMAKE_SOURCE_DIR}/cmake/tsync-ptp-libConfig.cmake.in ${PROJECT_BINARY_DIR}/find_package/tsync-ptp-libConfig.cmake @ONLY)
    configure_file(${CMAKE_SOURCE_DIR}/cmake/tsync-ptp-libConfigVersion.cmake.in ${PROJECT_BINARY_DIR}/find_package/tsync-ptp-libConfigVersion.cmake @ONLY)

    install(FILES ${PROJECT_BINARY_DIR}/find_package/tsync-ptp-libConfig.cmake DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/cmake/tsync-ptp-lib COMPONENT library)
    install(FILES ${PROJECT_BINARY_DIR}/find_package/tsync-ptp-libConfigVersion.cmake DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/cmake/tsync-ptp-lib COMPONENT library)
endif()


if(WITH_TSYNC_LIB)
    configure_file(${CMAKE_SOURCE_DIR}/cmake/tsync-libConfig.cmake.in ${PROJECT_BINARY_DIR}/find_package/tsync-libConfig.cmake @ONLY)
    configure_file(${CMAKE_SOURCE_DIR}/cmake/tsync-libConfigVersion.cmake.in ${PROJECT_BINARY_DIR}/find_package/tsync-libConfigVersion.cmake @ONLY)

    install(FILES ${PROJECT_BINARY_DIR}/find_package/tsync-libConfig.cmake DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/cmake/tsync-lib COMPONENT library)
    install(FILES ${PROJECT_BINARY_DIR}/find_package/tsync-libConfigVersion.cmake DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/cmake/tsync-lib COMPONENT library)
endif()

# CMake Configuration Option Values - Console Prints
message(STATUS "******************************************")
message(STATUS "* ${PROJECT_NAME} build options:")
message(STATUS "* Install location:")
message(STATUS "* CMAKE_INSTALL_PREFIX          = ${CMAKE_INSTALL_PREFIX}")
message(STATUS "* WITH_TSYNC_LIB                = ${WITH_TSYNC_LIB}" )
message(STATUS "* WITH_TSYNC_LIB_TESTS          = ${WITH_TSYNC_LIB_TESTS}" )
message(STATUS "* WITH_TSYNC_PTP_LIB            = ${WITH_TSYNC_PTP_LIB}" )
message(STATUS "* WITH_TSYNC_PTP_LIB_TESTS      = ${WITH_TSYNC_PTP_LIB_TESTS}" )
message(STATUS "* WITH_TSYNC_DAEMON             = ${WITH_TSYNC_DAEMON}" )
message(STATUS "* WITH_TSYNC_DAEMON_TESTS       = ${WITH_TSYNC_DAEMON_TESTS}" )
message(STATUS "* WITH_TSYNC_PTP_DEMO           = ${WITH_TSYNC_PTP_DEMO}" )
message(STATUS "* WITH_E2E_TEST_APP             = ${WITH_E2E_TEST_APP}" )
message(STATUS "* WITH_TSYNC_UT                 = ${WITH_TSYNC_UT}" )
message(STATUS "* WITH_TSYNC_UT_CTC_ANNOTATION  = ${WITH_TSYNC_UT_CTC_ANNOTATION}" )
message(STATUS "* WITH_TSYNC_QT                 = ${WITH_TSYNC_QT}" )
message(STATUS "* WITH_TSYNC_ABI_CHECK          = ${WITH_TSYNC_ABI_CHECK}" )
message(STATUS "* TREAT_WARNINGS_AS_ERRORS      = ${TREAT_WARNINGS_AS_ERRORS}" )
message(STATUS "* flatc path                    = ${FLATC}") 
message(STATUS "******************************************")
