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

if(NOT GTest_FOUND)
    find_package(GTest MODULE REQUIRED)
endif()
include(GoogleTest)

add_library(
    viper_imager_omnivision_ox08d10_test_data
    "${CMAKE_CURRENT_SOURCE_DIR}/src/data/test_data_v1_0_7_short.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/data/test_data_v1_0_7_long.cpp" # long depends on short, so has to be after
    "${CMAKE_CURRENT_SOURCE_DIR}/src/data/test_data_v1_0_8_long.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/data/test_data_v1_0_8_short.cpp" # short depends on long, so has to be after
)
target_link_libraries(viper_imager_omnivision_ox08d10_test_data PUBLIC viper_imager_omnivision_ox08d10_lib)

target_include_directories(viper_imager_omnivision_ox08d10_test_data PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/inc")

# test target
set(sources_init_setting_tests
    # ox08d_r1b_r3840x2160_30fps_hdr4_pwl12_mipi1700_25mhz_embdon_mirroron_ispoff_v1_0_modified_aecpadding
    "${CMAKE_CURRENT_SOURCE_DIR}/src/init_settings/ox08d_r1b_r3840x2160_30fps_hdr4_pwl12_mipi1700_25mhz_embdon_mirroron_ispoff_v1_0_modified_aecpadding/init_setting_test_no_delay.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/init_settings/ox08d_r1b_r3840x2160_30fps_hdr4_pwl12_mipi1700_25mhz_embdon_mirroron_ispoff_v1_0_modified_aecpadding/init_setting_test_no_delay.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/init_settings/ox08d_r1b_r3840x2160_30fps_hdr4_pwl12_mipi1700_25mhz_embdon_mirroron_ispoff_v1_0_modified_aecpadding/init_setting_test_with_delay.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/init_settings/ox08d_r1b_r3840x2160_30fps_hdr4_pwl12_mipi1700_25mhz_embdon_mirroron_ispoff_v1_0_modified_aecpadding/init_setting_test_with_delay.cpp"
    # ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff
    "${CMAKE_CURRENT_SOURCE_DIR}/src/init_settings/ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff/imager_state_test.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/init_settings/ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff/init_setting_test_no_delay.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/init_settings/ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff/init_setting_test_no_delay.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/init_settings/ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff/init_setting_test_with_delay.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/init_settings/ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff/init_setting_test_with_delay.cpp"
)
set(sources ${sources_init_setting_tests} "${CMAKE_CURRENT_LIST_DIR}/src/exposure_control_omnivision_ox08d10_test.cpp"
            "${CMAKE_CURRENT_LIST_DIR}/src/imager_omnivision_ox08d10_test.cpp"
)

add_executable(${PROJECT_NAME}_test ${sources})

target_link_libraries(
    ${PROJECT_NAME}_test PRIVATE GTest::gtest_main viper_imager_omnivision_ox08d10_test_data
                                 viper_imager_omnivision_ox08d10_lib
)

target_include_directories(
    ${PROJECT_NAME}_test PRIVATE "${CMAKE_CURRENT_LIST_DIR}/inc"
                                 "${CMAKE_CURRENT_LIST_DIR}/../src" # access private headers
)

gtest_add_tests(TARGET ${PROJECT_NAME}_test)
