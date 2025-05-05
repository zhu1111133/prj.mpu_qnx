cmake_minimum_required(VERSION 3.0.0)

project(INC_SO_UT)

# UT
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-access-control -g")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage")

# filter
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/3rdparty/nlohmann/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/example/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/ut/*")

message(STATUS "PROJECT_NAME:${PROJECT_NAME}")
message(STATUS "CMAKE_SOURCE_DIR:${CMAKE_SOURCE_DIR}")
message(STATUS "CMAKE_CURRENT_SOURCE_DIR:${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "GTEST_PATH:${GTEST_PATH}")

add_definitions(-D INC_UT)

set(INC_SO_UNIT_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/logger/inc_so_ut_long_file_name_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/e2e/E2E_P04_UT.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/monitor/inc_monitor_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/inc_protocol/inc_router_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/inc_protocol/inc_protocol_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/inc_protocol/inc_receiver_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/heartbeat/inc_heartbeat_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/frame/inc_frame_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/transceiver/udp_transceiver_test.cpp
)

set(INC_MOCK_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/qnx_include/NvEpl.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/qnx_include/sys/neutrino.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/vrte_include/vrte_crc_lib/Crc.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/vrte_include/ara/core/abort.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/vrte_include/ara/log/logger.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/gen/com/bosch/wave3/einc/eincinterface_skeleton.cpp)

set(INC_E2E_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/../e2e/E2E_P04.cpp
)

file(GLOB_RECURSE INC_SO_SOURCES "../src/*.cpp")

message(STATUS  "INC_SO_SOURCES : ${INC_SO_E_SOURCES}")

add_executable(${PROJECT_NAME}
               ${INC_SO_UNIT_SOURCES}
               ${INC_SO_SOURCES}
               ${INC_E2E_SOURCES}
               ${INC_MOCK_SOURCES})

target_include_directories(
    ${PROJECT_NAME}
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
    ${CMAKE_CURRENT_SOURCE_DIR}/../e2e
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/vrte_include
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/vrte_include/vrte_crc_lib
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/gen
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/qnx_include
    ${CMAKE_CURRENT_SOURCE_DIR}/../3rdparty
    ${CMAKE_CURRENT_SOURCE_DIR}/../e2e
)

target_link_libraries(${PROJECT_NAME}
                        gtest
                        gtest_main
                        gmock
                        gmock_main
                        pthread
                        rt)

install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION ${UT_DIR}/inc_protocol/)

install(FILES ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.csmes
        DESTINATION ${UT_DIR}/inc_protocol/)