cmake_minimum_required(VERSION 3.12)

set(EXE_APP_NAME "VARIANT_SERVICE_UT")
set(PROJECT_NAME ${EXE_APP_NAME})
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fprofile-arcs -ftest-coverage")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage -D_WAVE33_P_ -DUNIT_TEST")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-access-control")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/ut/*")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/libfs/src/*")
project(${PROJECT_NAME} LANGUAGES CXX)
message(STATUS "---------------build ${PROJ_ROOT}")
add_definitions("-D__VARIANT_SERVICE_UT__")

add_executable(${PROJECT_NAME}
    variantIncHandlerUT.cpp
    PersistencyServerUT.cpp
    CalibrationServerUT.cpp
    ComVariantServerUT.cpp
    HeadUnitUT.cpp
    libfsUT.cpp
   ../msgHandler/variantIncHandler.cpp
   ../server/persist/PersistencyServer.cpp
   ../server/calibration/CalibrationServer.cpp
    ../server/ara_com/ComVariantServer.cpp
   ../hu/HeadUnit.cpp
   ../libfs/src/libfs.cpp
   ../libfs/src/FileOperation.cpp
   ../libfs/src/crc32.c
    mock/ara/log/logger.cpp
    mock/ara/per/file_storage.cpp
    mock/com/bosch/wave3/einc/eincinterface_proxy.cpp
    mock/com/bosch/wave3/sysinfo/sysinfointerface_proxy.cpp
    mock/ara/per/key_value_storage.cpp
    mock/runtime.cpp
    mock/ara/core/abort.cpp
    mock/common_if.cpp
    # mock/common_if.c  # deleted , because not complited with cpp, change name to cpp
    mock/json/json.cpp
)

include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/mock
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/hu
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/com/bosch/wave3/calibration
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/com
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/utils
    ${CMAKE_CURRENT_SOURCE_DIR}/mock/msgHandler
    ${CMAKE_CURRENT_SOURCE_DIR}/../server/ara_com
    ${CMAKE_CURRENT_SOURCE_DIR}/../server/calibration
    ${CMAKE_CURRENT_SOURCE_DIR}/../server/persist
    ${CMAKE_CURRENT_SOURCE_DIR}/../../com/CEL/Component/_inc
    ${CMAKE_CURRENT_SOURCE_DIR}/../libfs/src
)

message(STATUS "Included directories: ${CMAKE_INCLUDE_DIRECTORIES}")

target_link_libraries(${PROJECT_NAME}
    gtest
    gtest_main
    #using in x86_64
    pthread
    gmock
    gmock_main
    #regex
)

install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION ${UT_DIR}/variant-service/)
    install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/
    DESTINATION ${UT_DIR}/variant-service/
        FILES_MATCHING
        PATTERN "*.csmes"
    )
