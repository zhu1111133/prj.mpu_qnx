cmake_minimum_required(VERSION 3.12)

set(EXE_APP_NAME "TestTimeSync_UT")
set(PROJECT_NAME ${EXE_APP_NAME})
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fprofile-arcs -ftest-coverage")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage -D_WAVE33_P_ -DUNIT_TEST")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-access-control")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/tests/*")
project(${PROJECT_NAME} LANGUAGES CXX)
message(STATUS "---------------build ${PROJ_ROOT}")
add_definitions("-D__TIME_SYNC_UT__")

set(CURRENT_DIR ${CMAKE_CURRENT_SOURCE_DIR})

get_filename_component(PROJ_ROOT ${CURRENT_DIR} DIRECTORY)
message(STATUS PROJ_ROOT=${PROJ_ROOT})

add_executable(${PROJECT_NAME}
    EincClientImplUT.cpp
    HrTimeMakerUT.cpp
    TimesyncHandlerUT.cpp
    ${PROJ_ROOT}/src/app/Timesync/Components/EincClientComm/src/EincClientImpl.cpp
    ${PROJ_ROOT}/src/app/Timesync/Components/HrTimesyncHalInterface/src/HrTimeMaker.cpp
    ${PROJ_ROOT}/src/app/Timesync/Executable/src/TimesyncHandler.cpp
    mock/ara/log/logger.cpp
    mock/runtime.cpp
    mock/com/bosch/wave3/einc/eincinterface_proxy.cpp
    mock/ara/core/abort.cpp
)


include_directories(
    include
    ${PROJ_ROOT}/src/app/Timesync/Components/EincClientComm/inc/
    ${PROJ_ROOT}/src/app/Timesync/Components/HrTimesyncHalInterface/inc/
    ${PROJ_ROOT}/src/app/Timesync/Components/TimeInterface/inc/
    ${PROJ_ROOT}/src/app/Timesync/Executable/inc/
    mock
    mock/nvapi
    mock/ara
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    gtest
    gtest_main
    gmock
    #using in x86_64
    pthread
    ${PROJ_ROOT}/tests/fake/libhbtimesynchal.a
    #regex
)

install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION ${UT_DIR}/timesync/)
    install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/
    DESTINATION ${UT_DIR}/timesync/
        FILES_MATCHING
        PATTERN "*.csmes"
    )
