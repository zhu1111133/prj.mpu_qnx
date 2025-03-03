cmake_minimum_required(VERSION 3.12)

set(EXE_APP_NAME "TestLogServer_UT")
set(PROJECT_NAME ${EXE_APP_NAME})
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fprofile-arcs -ftest-coverage")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage -D_WAVE33_P_ -DUNIT_TEST")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-access-control")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/tests/*")
project(${PROJECT_NAME} LANGUAGES CXX)
message(STATUS "---------------build ${PROJ_ROOT}")
add_definitions("-D__LOG_SERVER_UT__")

set(CURRENT_DIR ${CMAKE_CURRENT_SOURCE_DIR})

get_filename_component(PROJ_ROOT ${CURRENT_DIR} DIRECTORY)
message(STATUS PROJ_ROOT=${PROJ_ROOT})

add_executable(${PROJECT_NAME}
    LogServerLCMUT.cpp
    LogServerMCUUT.cpp
    ShadowLogServerUT.cpp
    LogManagementServerUT.cpp
    utilsUT.cpp
    ${PROJ_ROOT}/src/app/LogServer/Components/LCMLogServer/src/LogServerLCM.cpp
    ${PROJ_ROOT}/src/app/LogServer/Components/LogManagementServer/src/LogManagementServer.cpp
    ${PROJ_ROOT}/src/app/LogServer/Components/MCULogServer/src/LogServerMCU.cpp
    ${PROJ_ROOT}/src/app/LogServer/Components/ShadowLogServer/src/ShadowLogServer.cpp
    ${PROJ_ROOT}/src/utils/compress/ziparchive.cpp
    ${PROJ_ROOT}/src/utils/filewriter/filesystem.cpp
    ${PROJ_ROOT}/src/utils/filewriter/FileWriter.cpp
    ${PROJ_ROOT}/src/utils/filewriter/LogFileHelper.cpp
    mock/ara/log/logger.cpp
    mock/nvapi/NvFsiCom.cpp
    mock/runtime.cpp
    mock/com/bosch/wave3/einc/eincinterface_proxy.cpp
    mock/ara/core/abort.cpp
    mock/pipe/mock_pipe.cpp
    mock/Process.cpp
    
)


include_directories(
    include
    # ${MOCK_PATH}
    ${PROJ_ROOT}/src/app/LogServer/Components/LCMLogServer/inc/
    ${PROJ_ROOT}/src/app/LogServer/Components/LogManagementServer/inc/
    ${PROJ_ROOT}/src/app/LogServer/Components/MCULogServer/inc/
    ${PROJ_ROOT}/src/app/LogServer/Components/ShadowLogServer/inc/
    ${PROJ_ROOT}/src/utils/filewriter/
    ${PROJ_ROOT}/src/utils/compress/
    ${PROJ_ROOT}/src/utils/timer/
    ${PROJ_ROOT}/src/utils/type/
    ${PROJ_ROOT}/prebuild/include/
    mock
    mock/nvapi
    mock/ara
    mock/pipe
    ${CMAKE_CURRENT_SOURCE_DIR}/../../com/CEL/Component/_inc
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    gtest
    gtest_main
    gmock
    gmock_main
    #using in x86_64
    pthread
    ${PROJ_ROOT}/prebuild/lib/linux_x86_64/libminiz.a
    #regex
)

install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION ${UT_DIR}/log_server/)
    install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/
    DESTINATION ${UT_DIR}/log_server/
        FILES_MATCHING
        PATTERN "*.csmes"
    )
