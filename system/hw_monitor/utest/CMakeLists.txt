cmake_minimum_required(VERSION 3.0.0)
project(hwmonitor_UT VERSION 1.0.0)

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-access-control -g")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage")

#set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake" ${CMAKE_MODULE_PATH})

set(QNX_INTERFACE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../qnx_interfaces)

#find_package(GTest REQUIRED)
#include_directories("./include")

add_definitions(-DUNITTEST -DQNX_VERSION)

set(GTEST ${CMAKE_SOURCE_DIR}/googletest_baremetal/)

message(STATUS "PROJECT_NAME:${PROJECT_NAME}")
message(STATUS "CMAKE_SOURCE_DIR:${CMAKE_SOURCE_DIR}")
message(STATUS "CMAKE_CURRENT_SOURCE_DIR:${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "GTEST_PATH:${GTEST_PATH}")
message(STATUS "GTEST:${GTEST}")
message(STATUS "QNX_INTERFACE_PATH:${QNX_INTERFACE_PATH}")
message(STATUS "TARGET is: ${TARGET}")

include_directories(
    ${GTEST}/gtest/googletest/include
    ${GTEST}/gtest/googlemock/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../common
    ${CMAKE_CURRENT_SOURCE_DIR}/../hwmonitor/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/../utils/inc
	${CMAKE_CURRENT_SOURCE_DIR}/../communication/diag/inc
    ${QNX_INTERFACE_PATH}/qnx_ipc/inc
    ${QNX_INTERFACE_PATH}/qnx_thread/inc
    ${QNX_INTERFACE_PATH}/system_interface/inc
    ${QNX_INTERFACE_PATH}/dos_interfaces/inc
    ${QNX_INTERFACE_PATH}/qnx_ipc/mock
    ${QNX_INTERFACE_PATH}/qnx_thread/mock
    ${QNX_INTERFACE_PATH}/system_interface/mock
    ${QNX_INTERFACE_PATH}/dos_interfaces/mock
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/vrte/
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/vrte_crc_lib/
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/gen/phm/
	${CMAKE_CURRENT_SOURCE_DIR}/mock/gen/diag/
)

aux_source_directory(../common COMMON_SRC)
#aux_source_directory(../hwmonitor/src HWMONITOR_SRC)
aux_source_directory(../communication/diag/src DIAG_CLIENT)

aux_source_directory(./ UT_MAIN_SRC)
aux_source_directory(./mock/ UT_MOCK_SRC)
aux_source_directory(./mock/vrte/ara UT_ARA_SRC)
aux_source_directory(./mock/vrte/ara/core UT_ARA_CORE_SRC)
aux_source_directory(./mock/vrte/ara/log UT_ARA_LOG_SRC)
aux_source_directory(./mock/vrte_crc_lib/ UT_VRTE_CRC_SRC)

set (HWMONITOR_SRC 
    ${CMAKE_CURRENT_SOURCE_DIR}/../hwmonitor/src/Qnx/CpuMonitor.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/../hwmonitor/src/HwmManager.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/../hwmonitor/src/Qnx/MemoryMonitor.cpp
)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/mock/*")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/qnx_interfaces/*")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/utest/*")

add_executable(${PROJECT_NAME}
    ${COMMON_SRC}
    ${HWMONITOR_SRC}
    ${UT_MAIN_SRC}
    ${UT_MOCK_SRC}
    ${UT_ARA_SRC}
    ${UT_ARA_CORE_SRC}
    ${UT_ARA_LOG_SRC}
    ${UT_VRTE_CRC_SRC}
	${DIAG_CLIENT}
)

target_link_directories(${PROJECT_NAME}
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/lib)

target_link_libraries(${PROJECT_NAME}
    gtest
    gtest_main
    gmock
    gmock_main
    pthread
#	hwmonitordiag-proxy
)

install(TARGETS ${PROJECT_NAME}
	RUNTIME DESTINATION ${UT_DIR}/hwmonitor/)

install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
	DESTINATION ${UT_DIR}/
        FILES_MATCHING
        PATTERN "CMakeFiles" EXCLUDE
        PATTERN "*.csmes"
    )


