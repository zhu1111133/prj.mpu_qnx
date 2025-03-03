cmake_minimum_required(VERSION 3.0.0)
project(einc_UT VERSION 1.0.0)

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-access-control -g")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/gtest/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*.h")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/e2e/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/einc_tcp_transceiver.cpp")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/einc_test_hook.cpp")

add_definitions(-D_UT_)

message(STATUS "PROJECT_NAME:${PROJECT_NAME}")
message(STATUS "CMAKE_SOURCE_DIR:${CMAKE_SOURCE_DIR}")
message(STATUS "CMAKE_CURRENT_SOURCE_DIR:${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "GTEST_PATH:${GTEST_PATH}")

set(EINC_UNIT_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/test_transceiver.cpp    
    ${CMAKE_CURRENT_SOURCE_DIR}/src/test_downlink_data.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/test_init.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/test_heartbeat.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/test_uplink_data.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/test_safety_monitor.cpp)

set(EINC_SERVER_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/../einc_server/src/einc_data_handler.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../einc_server/src/einc_frame.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../einc_server/src/einc_skeleton_impl.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../einc_server/src/einc_udp_transceiver.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../einc_server/src/einc_task.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../einc_server/src/einc_monitor.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../einc_server/src/einc_frame.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../einc_server/src/einc_heartbeat.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../common/src/einc_config.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../common/src/einc_log.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../e2e/E2E_P04.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../e2e/E2E_P07.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../einc_safety/src/einc_safety_handler.cpp)

set(EINC_STUB_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/qnx_include/NvEpl.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/qnx_include/sys/neutrino.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/vrte_include/vrte_crc_lib/Crc.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/vrte_include/ara/core/abort.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/vrte_include/ara/log/logger.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/gen/com/bosch/wave3/einc/eincinterface_skeleton.cpp)

    
add_executable(${PROJECT_NAME}
                ${EINC_UNIT_SOURCES}
                ${EINC_SERVER_SOURCES}
                ${EINC_STUB_SOURCES})

target_include_directories(${PROJECT_NAME}
                           PUBLIC
                           ${CMAKE_SOURCE_DIR}/googletest_baremetal/gtest/googlemock/include
                           PRIVATE
                           ${CMAKE_CURRENT_SOURCE_DIR}/mock/vrte_include
                           ${CMAKE_CURRENT_SOURCE_DIR}/mock/vrte_include/vrte_crc_lib
                           ${CMAKE_CURRENT_SOURCE_DIR}/mock/gen
                           ${CMAKE_CURRENT_SOURCE_DIR}/mock/qnx_include
                           ${CMAKE_CURRENT_SOURCE_DIR}/inc
                           ${CMAKE_CURRENT_SOURCE_DIR}/../einc_server/inc
                           ${CMAKE_CURRENT_SOURCE_DIR}/../common/inc
                           ${CMAKE_CURRENT_SOURCE_DIR}/../e2e
                           ${CMAKE_CURRENT_SOURCE_DIR}/../einc_safety/inc)

target_link_directories(${PROJECT_NAME}
                        PRIVATE
                        ${CMAKE_CURRENT_SOURCE_DIR}
                        ${CMAKE_CURRENT_SOURCE_DIR}/lib)

target_link_libraries(${PROJECT_NAME}
                        gtest 
                        gtest_main
                        gmock 
                        gmock_main
                        pthread
                        rt)

install(TARGETS ${PROJECT_NAME}
	RUNTIME DESTINATION ${UT_DIR}/einc/)

# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/config/einc_basic_config_ut.json
#         DESTINATION ${UT_DIR}/einc/)

install(FILES ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.csmes
        DESTINATION ${UT_DIR}/einc/)

# install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
# 	DESTINATION ${UT_DIR}/einc/
#         FILES_MATCHING
#         PATTERN "*.csmes")



