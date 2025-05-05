
cmake_minimum_required(VERSION 3.10.0)

set(LIB_NAME "rtsp")
set(TEST_NAME "${LIB_NAME}_test")
project(${TEST_NAME})
add_executable(${TEST_NAME})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fprofile-arcs -ftest-coverage")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage  -DUNIT_TEST")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-access-control")
# set(GTEST ${CMAKE_SOURCE_DIR}/../../unittest/common/googletest_baremetal/)

file(GLOB CHECK_FILES
    ./src/*.cpp
    ../net/*.cpp
    ../media/*.cpp
    ../utils/*.cpp
    ../UsageEnvironment/*.cpp
)

target_sources(
    ${TEST_NAME}
    PRIVATE ${CHECK_FILES}
)

include_directories(
    ${GTEST}/gtest/googletest/include
    ${GTEST}/gtest/googlemock/include
    ${GTEST}/ext/include
    ./mock
    ../media/include
    ../net/include
    ../utils/include
    ../UsageEnvironment/include
)

# find_library(GTEST_LIB gtest $ENV{OUTPUT_BUILD_DIR}/boschadpter/packages/vrte/vrte-dev/opt/vrte/lib/)

target_link_libraries(${TEST_NAME}
    # ${GTEST_LIB}
    pthread
    gtest
    gtest_main
)