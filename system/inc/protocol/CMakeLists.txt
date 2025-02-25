cmake_minimum_required(VERSION 3.0.0)

project(inc VERSION 0.0.1 LANGUAGES CXX)

# import ara::log
find_package(log-framework-if CONFIG REQUIRED)
list(APPEND AP_INC_LIST ${LOG_FRAMEWORK_IF_INCLUDE_DIRS})
link_directories(${LOG_FRAMEWORK_IF_LIBRARY_DIRS})
list(APPEND AP_LIB_LIST ${LOG_FRAMEWORK_IF_LIBRARIES})
message(STATUS "LOG_FRAMEWORK_IF_INCLUDE_DIRS=${LOG_FRAMEWORK_IF_INCLUDE_DIRS}")

# import ara::core
find_package(log-framework-core CONFIG REQUIRED)
list(APPEND AP_INC_LIST ${CORE_TYPES_INCLUDE_DIRS})
link_directories(${CORE_TYPES_LIBRARY_DIRS})
list(APPEND AP_LIB_LIST ${CORE_TYPES_LIBRARIES})
message(STATUS "CORE_TYPES_INCLUDE_DIRS=${CORE_TYPES_INCLUDE_DIRS}")

# import vrte_crc_lib
find_package(vrte_crc_lib CONFIG REQUIRED)
list(APPEND AP_INC_LIST ${VRTE_CRC_LIB_INCLUDE_DIRS})
link_directories(${VRTE_CRC_LIB_LIBRARY_DIRS})
list(APPEND AP_LIB_LIST ${VRTE_CRC_LIB_LIBRARIES})
message(STATUS "VRTE_CRC_LIB_INCLUDE_DIRS=${VRTE_CRC_LIB_INCLUDE_DIRS}")

set(INC_SO_CODE_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR})
file(GLOB_RECURSE INC_SO_SOURCES "src/*.cpp")
add_library(inc OBJECT SHARED ${INC_SO_SOURCES}
                                 ${INC_SO_CODE_ROOT_PATH}/e2e/E2E_P04.cpp
                                 )

target_include_directories(${PROJECT_NAME}
                            PRIVATE
                            ${AP_INC_LIST}
                            ${VRTE_CRC_LIB_INCLUDE_DIRS}/vrte_crc_lib
                            ${INC_SO_CODE_ROOT_PATH}/e2e
                            ${INC_SO_CODE_ROOT_PATH}/3rdparty
                            ${INC_SO_CODE_ROOT_PATH}/include
)

if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
    message(STATUS "Configuring for QNX")
    list(APPEND AP_LIB_LIST socket)
else()
    message(STATUS "${CMAKE_SYSTEM_NAME} , On Linux systems, explicit linking to the socket library is not required.")
endif()

target_link_libraries(${PROJECT_NAME} PUBLIC ${AP_LIB_LIST})

if (DEFINED RB_ADCC_INSTALL_PATH)
install(TARGETS inc LIBRARY DESTINATION /${RB_ADCC_INSTALL_PATH}/opt/app/lib)
else()
install(TARGETS inc LIBRARY DESTINATION /opt/app/lib)
endif()

if (DEFINED ENV{RB_CUSTOMER_NAME})
# install file to ASW_PATH
set(ASW_OUT_PATH $ENV{DEPLOY_ASW_DIR}/bsw_arm64)
file(COPY include/config/inc_config.h DESTINATION ${ASW_OUT_PATH}/include/inc_include/config)
file(COPY include/error/error_code.h DESTINATION ${ASW_OUT_PATH}/include/inc_include/error)
file(COPY include/inc_protocol/inc_protocol.h DESTINATION ${ASW_OUT_PATH}/include/inc_include/inc_protocol)
file(COPY include/inc_protocol/inc_receiver.h DESTINATION ${ASW_OUT_PATH}/include/inc_include/inc_protocol)
file(COPY include/inc_protocol/inc_logger.h   DESTINATION ${ASW_OUT_PATH}/include/inc_include/inc_protocol)
install(TARGETS inc LIBRARY DESTINATION ${INSTALL_PATH}/../../../../../target/deploy/asw/bsw_arm64/lib)
endif()
add_subdirectory(example)