# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2017. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------

cmake_minimum_required(VERSION 2.8.1)
project(sec-aap-iam-common)
set(APP_NAME "demo")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")


file(GLOB_RECURSE application_FILES RELATIVE
       ${PROJECT_SOURCE_DIR} *.cpp)
       
       
# Adds the library called

add_executable(${APP_NAME} ${application_FILES})

target_include_directories(${APP_NAME} PRIVATE  
${IAM_LIB_DIR}/grantrequest/include
${IAM_LIB_DIR}/grantstore/include
${IAM_LIB_DIR}/iam/include
${IAM_LIB_DIR}/grant/include
${IAM_LIB_DIR}/config/include
${IAM_LIB_DIR}/util/logging/include
${IAM_LIB_DIR}/common/
${IAM_CONFIG_DIR}/)

target_link_libraries(${APP_NAME} iam ${flatcfg-lib_LIBRARIES} )

install(TARGETS demo
    RUNTIME  DESTINATION bin
    COMPONENT bin
)

#install(TARGETS demo DESTINATION share/test/CT/bin/)
