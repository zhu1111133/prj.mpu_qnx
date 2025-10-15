#=============================================================================
#  C O P Y R I G H T
#-----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
#=============================================================================

cmake_minimum_required(VERSION 3.15)

# define version duplicate to conan as library should be usable with CMake only too
set(VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_CMAKE_MAJOR "0")
set(VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_CMAKE_MINOR "9")
set(VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_CMAKE_PATCH "2")
set(VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_CMAKE
    "${VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_CMAKE_MAJOR}.${VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_CMAKE_MINOR}.${VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_CMAKE_PATCH}"
)

project(viper_imager_omnivision_ox08d10 LANGUAGES CXX)

# check version information
if(NOT DEFINED VIPER_IMAGER_OMNIVISION_OX08D10_VERSION) # set by conan
    set(VIPER_IMAGER_OMNIVISION_OX08D10_VERSION ${VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_CMAKE})
else()
    if(NOT
       VIPER_IMAGER_OMNIVISION_OX08D10_VERSION
       VERSION_EQUAL
       VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_CMAKE
    )
        message(
            FATAL_ERROR
                "library version mismatch between conan (${VIPER_IMAGER_OMNIVISION_OX08D10_VERSION}) and CMake (${VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_CMAKE})"
        )
    endif()
endif()
set(VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MAJOR ${VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_CMAKE_MAJOR})
set(VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MINOR ${VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_CMAKE_MINOR})
set(VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_PATCH ${VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_CMAKE_PATCH})
message(STATUS "VIPER_IMAGER_OMNIVISION_OX08D10_VERSION " ${VIPER_IMAGER_OMNIVISION_OX08D10_VERSION})
message(STATUS "VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MAJOR " ${VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MAJOR})
message(STATUS "VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MINOR " ${VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MINOR})
message(STATUS "VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_PATCH " ${VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_PATCH})
# configure version header
if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/version.hpp.in")
    configure_file(
        ${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/version.hpp.in
        ${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/version.hpp @ONLY
    )
endif()
if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/version.h.in")
    configure_file(
        ${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/version.h.in
        ${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/version.h @ONLY
    )
endif()

if(NOT EXISTS "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/version.hpp")
    message(FATAL_ERROR "viper_imager_omnivision_ox08d10 version header generation failed")
endif()

################################################################################
# code files

set(sources_init_settings
    "${CMAKE_CURRENT_LIST_DIR}/src/init_settings/ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff/imager_state.cpp"
)

set(sources
    "${sources_init_settings}"
    "${CMAKE_CURRENT_LIST_DIR}/src/exposure_control_omnivision_ox08d10.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/src/exposure_control_omnivision_ox08d10_wrapper.c"
    "${CMAKE_CURRENT_LIST_DIR}/src/exposure_control_omnivision_ox08d10_wrapper.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/src/imager_omnivision_ox08d10.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/src/embedded_data_maps/imager_omnivision_ox08d10_r1b_embedded_data_map_v0.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/src/embedded_data_maps/imager_omnivision_ox08d10_r1d_embedded_data_map_v01.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/src/embedded_data_maps/imager_omnivision_ox08d10_r1d_embedded_data_map_v02.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/src/embedded_data_maps/imager_omnivision_ox08d10_r1d_embedded_data_map_v03.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/src/embedded_data_maps/imager_omnivision_ox08d10_r1d_embedded_data_map_v04.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/src/imager_omnivision_ox08d10_register_map.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/src/version.cpp"
)

set(public_headers_init_settings
    "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/init_settings/imager_omnivision_ox08d10_init_setting_types.h"
    "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/init_settings/ox08d_r1b_r3840x2160_30fps_hdr4_pwl12_mipi1700_25mhz_embdon_mirroron_ispoff_v1_0_modified_aecpadding/init_setting.h"
    "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/init_settings/ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff/imager_state.hpp"
    "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/init_settings/ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff/init_setting_internal.h"
    "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/init_settings/ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff/init_setting.h"
)

set(public_headers_embedded_data_maps
    "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/embedded_data_maps/imager_omnivision_ox08d10_r1b_embedded_data_map_v0.hpp"
    "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/embedded_data_maps/imager_omnivision_ox08d10_r1d_embedded_data_map_v01.hpp"
    "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/embedded_data_maps/imager_omnivision_ox08d10_r1d_embedded_data_map_v02.hpp"
    "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/embedded_data_maps/imager_omnivision_ox08d10_r1d_embedded_data_map_v03.hpp"
    "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/embedded_data_maps/imager_omnivision_ox08d10_r1d_embedded_data_map_v04.hpp"
)

set(public_headers
    ${public_headers_init_settings}
    ${public_headers_embedded_data_maps}
    "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/exposure_control_omnivision_ox08d10.hpp"
    "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/exposure_control_omnivision_ox08d10_wrapper.h"
    "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/imager_omnivision_ox08d10.hpp"
    "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/imager_omnivision_ox08d10_embedded_data_map.hpp"
    "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/imager_omnivision_ox08d10_register_map.hpp"
    "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/version.h"
    "${CMAKE_CURRENT_LIST_DIR}/inc/viper_imager_omnivision_ox08d10/version.hpp"
)

################################################################################
# targets

add_library(viper_imager_omnivision_ox08d10_lib ${sources}) # static or shared via BUILD_SHARED_LIBS
# add alias with namespace to support rb_export_as_package_component
add_library(
    viper_imager_omnivision_ox08d10::viper_imager_omnivision_ox08d10_lib ALIAS viper_imager_omnivision_ox08d10_lib
)
set_target_properties(
    viper_imager_omnivision_ox08d10_lib PROPERTIES rb_export_as_package_component
                                                   viper_imager_omnivision_ox08d10::viper_imager_omnivision_ox08d10_lib
)

target_include_directories(
    viper_imager_omnivision_ox08d10_lib
    PUBLIC "${CMAKE_CURRENT_LIST_DIR}/inc"
    PRIVATE "${CMAKE_CURRENT_LIST_DIR}/src"
)

if(NOT TARGET viper_imager_common::viper_imager_common_lib)
    find_package(viper_imager_common REQUIRED)
endif()

target_link_libraries(viper_imager_omnivision_ox08d10_lib PUBLIC viper_imager_common::viper_imager_common_lib)

set_target_properties(
    viper_imager_omnivision_ox08d10_lib
    PROPERTIES VERSION ${VIPER_IMAGER_OMNIVISION_OX08D10_VERSION}
               SOVERSION ${VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_CMAKE_MAJOR}
               POSITION_INDEPENDENT_CODE 1
)

# configure installation
include(GNUInstallDirs)
install(TARGETS viper_imager_omnivision_ox08d10_lib LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
# install public headers in a loop to preserve nested directory structure
foreach(public_header ${public_headers})
    file(
        RELATIVE_PATH
        public_header_rel_path
        "${CMAKE_CURRENT_LIST_DIR}/inc"
        "${public_header}"
    )
    get_filename_component(public_header_rel_dir "${public_header_rel_path}" DIRECTORY)
    install(FILES "${public_header}" DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/${public_header_rel_dir}")
endforeach()

################################################################################
# tests

# DISABLE_UTF is set by OneParking framework for when gtest is not available for the current build profile
if(NOT DEFINED DISABLE_UTF)
    enable_testing()
    add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/test/unit_test")
endif()

# examples how to use lib
if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/examples")
    add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/examples")
endif()
