cmake_minimum_required(VERSION 3.13.0)
project(lcm_gtest C CXX)

get_filename_component(STM_PROJECT_DIR ../../ ABSOLUTE)
get_filename_component(PROJECT_ROOT ${STM_PROJECT_DIR}/../../../ ABSOLUTE)

set(TARGET_ARCH "x86_64"                   CACHE STRING "target arch")
set(ECU "J6E"                           CACHE STRING "Platform definition")
include(${STM_PROJECT_DIR}/prj.cmake) 
include(${STM_PROJECT_DIR}/fdbus_path.cmake) 
# gtest platform code path
get_filename_component(STM_GTEST_DIR ${STM_CORE_DIR}/tests/gtest ABSOLUTE)
set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${STM_GTEST_DIR}/cmake")


include(gtest_helper)

message(STATUS "CMAKE_CURRENT_BINARY_DIR:${CMAKE_CURRENT_BINARY_DIR}")

# filter out directories which won't be UT
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} \
    --cs-exclude-file-abs-wildcard=*/lcm/platform/tests/gtest/* \
    --cs-exclude-file-abs-wildcard=*/lcm/platform/fake_libraries/* \
    --cs-exclude-file-abs-wildcard=*/vrte/unitest/build/_build_linux_x86_/lcm/_gen/*")

set(UT_NAME "LCM_UT")

include(common_ut_code)

# append include directories if needed
# ara::core
# list(APPEND ALL_COMMON_CODE ${STM_GTEST_DIR}/src/esm/EcuModeMgrTest.cpp)
set(SPECIFIC_INCLUDES "")

make_ut(
    NAME
        ${UT_NAME}
    INSTALL_DIR
        ${UT_DIR}/stm/
    SRC
        ${ALL_COMMON_CODE}
    INCLUDES
        ${SPECIFIC_INCLUDES}
    LINKS
        ${VRTE_FDBUS_LINK_DIRS}
    LIBRARIES
        STM::MSG_LOOP
        STM::IPC
        # STM::MCU_PROXY
        STM::UTILITIES
        STM::IPC_UT
        STM::MSG_LOOP_UT
        # STM::ESM
        # STM::POWER_MGR
        # STM::LAUNCHER
        )

install(
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/${UT_NAME}.csmes
    DESTINATION
        ${UT_DIR}/stm/)
