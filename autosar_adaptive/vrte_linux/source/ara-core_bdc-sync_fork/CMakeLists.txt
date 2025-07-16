#==============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
#/ @copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#==============================================================================

cmake_minimum_required(VERSION 3.4)

# Variant handling
if (EXISTS ${CMAKE_SOURCE_DIR}/variant-options.cmake)
  include(${CMAKE_SOURCE_DIR}/variant-options.cmake)
endif()

set(PROJECT_VERSION 1.0.0)
project(core-types
    VERSION ${PROJECT_VERSION})

option(USE_CCACHE       "Use ccache for accelerated rebuilds?" OFF)
option(ARA_ENABLE_TESTS "Enable the UnitTest Framework [default: ON]" ON)
option(DO_COVERAGE      "Do code coverage with ctc [default: OFF]" OFF)
option(TREAT_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)
option(BUILD_EXAMPLES    "Build ara::core examples" ON)

if(TREAT_WARNINGS_AS_ERRORS)
   set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Werror")
   set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror")
endif()

# cmake CACHE variables do not override values already set on the CLI
set(ARA_VERSION          "ar-20-11" CACHE STRING "Target AUTOSAR Spec Version (ar-20-11, platform..)")

message( STATUS )
message( STATUS "-------------------------------------------------------------------------------" )
message( STATUS "CMAKE_SYSTEM_NAME: " ${CMAKE_SYSTEM_NAME})
message( STATUS "" )
message( STATUS "ARA_ENABLE_TESTS         = ${ARA_ENABLE_TESTS}" )
message( STATUS "ARA_VERSION              = ${ARA_VERSION}" )
message( STATUS "DO_COVERAGE              = ${DO_COVERAGE}" )
message( STATUS "USE_CCACHE               = ${USE_CCACHE}" )
message( STATUS "TREAT_WARNINGS_AS_ERRORS = ${TREAT_WARNINGS_AS_ERRORS}" )
message( STATUS "BUILD_EXAMPLES           = ${BUILD_EXAMPLES}" )
message( STATUS "-------------------------------------------------------------------------------" )
message( STATUS )

# NO in-source build
if(" ${CMAKE_SOURCE_DIR}" STREQUAL " ${CMAKE_BINARY_DIR}")
    message(FATAL_ERROR "In-source builds are not allowed")
endif()

set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

if(USE_CCACHE)
    include(cmake/FindCcache.cmake)
endif()

find_package(Threads REQUIRED)

file(GLOB HEADERS_CORE_PUBLIC    ${PROJECT_SOURCE_DIR}/include/*/*/*.h*)
file(GLOB HEADERS_CORE_INTERNAL  ${PROJECT_SOURCE_DIR}/include/*/*/internal/*.h*)

################################ UT WORKAROUND PT1 ################################
# Quick workaround to deploy UT dependent libraries to Cloudia image.
# Specifically do NOT use Conan exported CMake variables here, as it
# breaks the Native Linux Builds.

set(UT_LIBPATH "${CMAKE_SOURCE_DIR}/ut_libs")
file(MAKE_DIRECTORY ${UT_LIBPATH})

####### See tests/VRTE_UT/<ar-version>/InitDeinit_UT/CMakeLists.txt for Pt2 #######
############################## UT WORKAROUND ENDS #################################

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

if(ARA_ENABLE_TESTS)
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
    add_custom_target(build_SCT)
    add_custom_target(install_SCT
            COMMAND "${CMAKE_COMMAND}"
                    --install .
                    --component=SCT
            COMMENT "Install SCT"
            DEPENDS build_SCT
        )
# UTs
    add_custom_target(build_UT)
    add_custom_target(install_UT
            COMMAND "${CMAKE_COMMAND}"
                    --install .
                    --component=UT
            COMMENT "Install UT"
            DEPENDS build_UT
        )
endif()

# Add core-types shared library
add_subdirectory(src/ara/core)

# Check whether examples needs to be built
if (BUILD_EXAMPLES)
    add_subdirectory(example)
endif ()

if (ARA_ENABLE_TESTS)
    add_subdirectory(tests)
endif ()

install(DIRECTORY ${CMAKE_SOURCE_DIR}/include/ara
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
        COMPONENT library
    )

# process the cmake find_package template files
configure_file(${CMAKE_SOURCE_DIR}/cmake/core-typesConfig.cmake.in ${PROJECT_BINARY_DIR}/find_package/core-typesConfig.cmake @ONLY)
configure_file(${CMAKE_SOURCE_DIR}/cmake/core-typesConfigVersion.cmake.in ${PROJECT_BINARY_DIR}/find_package/core-typesConfigVersion.cmake @ONLY)

# install the cmake find_package template files
install(FILES ${PROJECT_BINARY_DIR}/find_package/core-typesConfig.cmake DESTINATION lib/cmake/core-types COMPONENT library)
install(FILES ${PROJECT_BINARY_DIR}/find_package/core-typesConfigVersion.cmake DESTINATION lib/cmake/core-types COMPONENT library)
