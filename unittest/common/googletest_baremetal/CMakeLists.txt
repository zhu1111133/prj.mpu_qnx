#=============================================================================
#  C O P Y R I G H T
#-----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
#=============================================================================
# Author(s): 	Nguyen Oanh Tuan (RBVH/EDA15)
# ----------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.17)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}")

project(googletest_baremetal)
set(GOOGLETEST_VERSION 1.11.0)

# By default, we would like to disable pthreads
option(gtest_disable_pthreads "Disable pthreads as default" ON)

# Build GTB libs
set(GTEST_DIR ${PROJECT_SOURCE_DIR}/)

set(EXTENSION_HEADERS "${PROJECT_SOURCE_DIR}/ext/include")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/gtest/*")
add_library(gtest STATIC ${GTEST_DIR}/gtest/googletest/src/gtest-all.cc ${PROJECT_SOURCE_DIR}/ext/gtb_string.c)
add_library(gmock STATIC ${GTEST_DIR}/gtest/googlemock/src/gmock-all.cc ${PROJECT_SOURCE_DIR}/ext/gtb_string.c)
add_library(gtest_main STATIC ${GTEST_DIR}/gtest/googletest/src/gtest_main.cc ${PROJECT_SOURCE_DIR}/ext/gtb_string.c)
add_library(gmock_main STATIC ${GTEST_DIR}/gtest/googlemock/src/gmock_main.cc ${PROJECT_SOURCE_DIR}/ext/gtb_string.c)

target_include_directories(
    gtest
    PRIVATE $<BUILD_INTERFACE:${GTEST_DIR}/gtest/googletest>
    PUBLIC $<BUILD_INTERFACE:${EXTENSION_HEADERS}>
    PUBLIC $<BUILD_INTERFACE:${GTEST_DIR}/gtest/googletest/include>)

target_include_directories(
    gmock
    PRIVATE $<BUILD_INTERFACE:${GTEST_DIR}/gtest/googlemock>
    PUBLIC $<BUILD_INTERFACE:${EXTENSION_HEADERS}>
    PUBLIC $<BUILD_INTERFACE:${GTEST_DIR}/gtest/googlemock/include>)

if(GTEST_DEFINES)
    if(TARGET gtest)
        target_compile_definitions(gtest PUBLIC ${GTEST_DEFINES})
    endif()
    if(TARGET gmock)
        target_compile_definitions(gmock PUBLIC ${GTEST_DEFINES})
    endif()
endif()

target_link_libraries(gmock gtest)
target_link_libraries(gtest_main gtest)
target_link_libraries(gmock_main gmock)

# Install GTB

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
set(generated_dir
    "${CMAKE_CURRENT_BINARY_DIR}/generated"
    CACHE INTERNAL "")

function(install_project)
    install(DIRECTORY "${project_dir}/include/" DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")

    install(TARGETS ${target_name} ${target_name}_main
            EXPORT GTestTargets
            RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
            ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
            LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
            PUBLIC_HEADER DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
            PRIVATE_HEADER DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
            INCLUDES
            DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
            "${CMAKE_INSTALL_INCLUDEDIR}/ext/")

endfunction()

# googlemock
set(targets_export_name
    GMockTargets
    CACHE INTERNAL "")
set(project_dir ${GTEST_DIR}/gtest/googlemock)
set(target_name gmock)
set(cmake_package_name GMock)
install_project()

# googletest
set(targets_export_name
    GTestTargets
    CACHE INTERNAL "")
set(project_dir ${GTEST_DIR}/gtest/googletest)
set(target_name gtest)
set(cmake_package_name GTest)
install_project()

# common
set(cmake_files_install_dir "${CMAKE_INSTALL_LIBDIR}/cmake/${cmake_package_name}")
set(version_file "${generated_dir}/${cmake_package_name}ConfigVersion.cmake")
set(config_file "${generated_dir}/${cmake_package_name}Config.cmake")

write_basic_package_version_file(
    ${version_file}
    VERSION ${GOOGLETEST_VERSION}
    COMPATIBILITY AnyNewerVersion)

install(EXPORT ${targets_export_name}
        NAMESPACE GTest::
        DESTINATION ${cmake_files_install_dir})

configure_package_config_file("${GTEST_DIR}/gtest/googletest/cmake/Config.cmake.in" "${config_file}"
                              INSTALL_DESTINATION ${cmake_files_install_dir})

install(FILES ${version_file} ${config_file} DESTINATION ${cmake_files_install_dir})

install(DIRECTORY "${PROJECT_SOURCE_DIR}/ext/include/" DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/ext")

install(FILES "${GTEST_DIR}/gtest/googletest/src/gtest-internal-inl.h" DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/src")
