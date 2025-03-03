

cmake_minimum_required(VERSION 2.8.1)
project(sec-aap-iam-common)

set(APP_NAME "iam_UT")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")


file(GLOB_RECURSE application_FILES RELATIVE
       ${CMAKE_CURRENT_SOURCE_DIR} *.cpp 
       ${IAM_LIB_DIR}/iam/src/iam.cpp 
       ${IAM_UT_TEST_DIR}/common_stubs/IamFlatcfgReader_stub.cpp
       ${IAM_UT_TEST_DIR}/common_stubs/grantRequestPIPC_stub.cpp
       ${IAM_UT_TEST_DIR}/common_stubs/grantRequestSomeIP_stub.cpp
       ${IAM_UT_TEST_DIR}/common_stubs/grantCOMPIPC_stub.cpp
       ${IAM_UT_TEST_DIR}/common_stubs/grantRequestSomeIP_stub.cpp   
       ${IAM_UT_TEST_DIR}/common_stubs/grantCOMSomeIP_stub.cpp  
       ${IAM_UT_TEST_DIR}/common_stubs/grantParserPIPC_stub.cpp   
       ${IAM_UT_TEST_DIR}/common_stubs/grantParserSomeIP_stub.cpp     
)
       

add_executable(${APP_NAME} ${application_FILES})


target_link_libraries(${APP_NAME} PRIVATE GTest::gmock_main)

target_include_directories(${APP_NAME} PRIVATE  
${IAM_LIB_DIR}/iam/include
${IAM_LIB_DIR}/grant/include
${IAM_LIB_DIR}/grantstore/include
${IAM_LIB_DIR}/grantrequest/include
${IAM_LIB_DIR}/config/include
${IAM_LIB_DIR}/common
${IAM_UT_TEST_DIR}/common_include
${IAM_UT_TEST_DIR}/common_mocks
)

install(TARGETS ${APP_NAME} DESTINATION share/test/UT/bin/)

