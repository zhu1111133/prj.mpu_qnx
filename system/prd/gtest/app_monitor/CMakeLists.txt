cmake_minimum_required(VERSION 3.14)
project(prd_gtest C CXX)

# must set as /system/prd/app_monitor, not /system/prd
get_filename_component(PRD_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../app_monitor ABSOLUTE)
set(PRD_GTEST_CMAKE_DIR ${PRD_DIR}/prd_gtest/cmake/)

get_filename_component(SYSTEM_PRD_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../.. ABSOLUTE)
set(VRTE_DIR ${SYSTEM_PRD_DIR}/../../)
set(W3_MOCKS_DIR ${SYSTEM_PRD_DIR}/gtest/mocks)
message(STATUS "CMAKE_CURRENT_BINARY_DIR:${CMAKE_CURRENT_BINARY_DIR}")

set(TEST_CONFIGURATION_FILES_DIR ${CMAKE_CURRENT_BINARY_DIR}/prd_config/)
add_definitions(-DTEST_CONFIGURATION_FILES_DIR="${TEST_CONFIGURATION_FILES_DIR}")

set(WAVE3_SOURCE_DIR ${VRTE_DIR})


# if(DEFINED ENV{ROOT_CUSTOMER_PATH})
#   message(STATUS "ROOT_CUSTOMER_PATH=$ENV{ROOT_CUSTOMER_PATH}")
#   include($ENV{ROOT_CUSTOMER_PATH}/macros.cmake)
# else()
#   message(FATAL_ERROR "Environment variable ROOT_CUSTOMER_PATH doesn't exist!")
# endif()


# WARNING: this directory has gtest gmock libraries which impact the ones compiled by Coco Framework
# as a result, must keep it in tail
# if ("${TARGET}" STREQUAL "QNX")
# specify where fdbus is located
    message(STATUS "target system: ${TARGET}")
    # specify where fdbus is located
    set(FDBUS_DIR ${WAVE3_SOURCE_DIR}/prebuild/fdbus/ppj_fvg4/)
    message(STATUS "FDBUS_DIR=${FDBUS_DIR}")
    set(VRTE_FDBUS_INCLUDE_DIRS
        ${FDBUS_DIR}/include/
        ${FDBUS_DIR}/include/fdbus/)
    
    set(VRTE_FDBUS_LINK_DIRS
        ${FDBUS_DIR}/linux_x86_64/release/lib
        ${FDBUS_DIR}/autosar_adaptive/vrte_linux/prebuilds/aarch64/sdk/lib/)

    set(HOST_TOOL_BIN_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../../../autosar_adaptive/vrte_linux/prebuilds/aarch64/sdk/bin/)


include(${SYSTEM_PRD_DIR}/w3_options.cmake)
set(HOST_FLATBUFFERS_DIR ${W3_MOCKS_DIR}/)
set(FDBUS_VERSION "VRTE_FDBUS_HOST")

# set(USE_LOG_ARALOG_CHANNEL      OFF                  CACHE BOOL "use ara log to log")

# gtest run in host side
set(TARGET_ARCH host)
set(FLATBUFFERS_GENERATED_HEAD_FILES_DIR ${CMAKE_CURRENT_BINARY_DIR})

set(W3_GTEST ${VRTE_DIR}/unittest/common/googletest_baremetal/)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} \
    --cs-exclude-file-abs-wildcard=*/prd/gtest/* \
    --cs-exclude-file-abs-wildcard=*/prd/app_monitor/prd_gtest/* \
    --cs-exclude-file-abs-wildcard=*/prd/app_monitor/generic_log/* \
    --cs-exclude-file-abs-wildcard=*/vrte/prebuild/qnx_x86_64/include/fdbus/* \
    --cs-exclude-file-abs-wildcard=*/vrte/unitest/build/_build_linux_x86_/app_monitor/*")

#     --cs-exclude-file-abs-wildcard=*/prd/app_monitor/*
#     --cs-include-file-abs-wildcard=*/prd/app_monitor/pid_get_helper/get_pid/get_process_id.cpp")

set(UT_NAME "prd_UT")

include(${PRD_GTEST_CMAKE_DIR}/common_ut_code.cmake)
include(${PRD_GTEST_CMAKE_DIR}/gtest_helper.cmake)

make_ut(
    NAME 
        ${UT_NAME}
    INSTALL_DIR
        ${UT_DIR}/prd/
    SRC
        ${ALL_COMMON_CODE}
    INCLUDES
        ${FLATBUFFERS_GENERATED_HEAD_FILES_DIR}
        ${FLATBUFFERS_GENERATED_HEAD_FILES_DIR}/flatbuffers_parser 
        ${HOST_FLATBUFFERS_DIR}
        ${W3_MOCKS_DIR}
        ${W3_GTEST}/gtest/googlemock/include/
        ${W3_GTEST}/gtest/googletest/include/
        ${W3_GTEST}/ext/include/
        ${PROJECT_SOURCE_DIR}/src
        ${PROJECT_SOURCE_DIR}/include
        ${VRTE_FDBUS_INCLUDE_DIRS})

target_link_directories(${UT_NAME} PRIVATE ${VRTE_FDBUS_LINK_DIRS})

generate_flatbuffers_header_target(
    TOOL_DIR
        ${HOST_TOOL_BIN_DIR}
    OUTPUT_DIR
        ${FLATBUFFERS_GENERATED_HEAD_FILES_DIR}
    SRC
        ${PRD_DIR}/flatbuffers_parser/src/prd_flatcfg.fbs)

# depend on flatbuffers generated header file
add_dependencies(${UT_NAME} prd_flatcfg)
# install app info configuration files
add_dependencies(${UT_NAME} TARGET_PRD_CONFIG_FILES)

install(FILES ${CMAKE_CURRENT_BINARY_DIR}/${UT_NAME}.csmes
    DESTINATION ${UT_DIR}/prd/)
