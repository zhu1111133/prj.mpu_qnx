

cmake_minimum_required(VERSION 2.8.1)
project(sec-aap-iam-common)

set(APP_NAME "IamLogger_UT")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")


file(GLOB_RECURSE application_FILES RELATIVE
       ${CMAKE_CURRENT_SOURCE_DIR} *.cpp
       ${IAM_UT_TEST_DIR}/common_stubs/Logger_stub.cpp
       ${IAM_UT_TEST_DIR}/common_stubs/LogStream_stub.cpp)
       
       
# Adds the library called

add_executable(${APP_NAME} ${application_FILES})

target_link_libraries(${APP_NAME} PRIVATE GTest::gmock_main)

target_include_directories(${APP_NAME} PRIVATE
${IAM_LIB_DIR}/util/logging/include
${CMAKE_CURRENT_SOURCE_DIR}/ara/iam/config/include
${CMAKE_CURRENT_SOURCE_DIR}/ara/log/
${CMAKE_CURRENT_SOURCE_DIR}/bosch/vrte/log/
${CMAKE_CURRENT_SOURCE_DIR}/ara/core/
${IAM_LIB_DIR}/util/logging/include
${IAM_CONFIG_DIR}/
${IAM_UT_TEST_DIR}/common_include
${IAM_UT_TEST_DIR}/common_mocks
)

install(TARGETS ${APP_NAME} DESTINATION share/test/UT/bin/)
