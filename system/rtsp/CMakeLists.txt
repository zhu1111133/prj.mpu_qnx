# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

message(STATUS "########################################################################")
message(STATUS "#          This project for rtsp                                      # ")
message(STATUS "########################################################################")

cmake_minimum_required(VERSION 3.0)
project(rtsp)

if(DEFINED ENV{QNX_TARGET} AND NOT "$ENV{QNX_TARGET}" STREQUAL "")
    message(STATUS "Environment variable QNX_TARGET is set to: $ENV{QNX_TARGET}")
    link_libraries(socket)
else()
    message(WARNING "Environment variable QNX_TARGET is not set or is empty.")
    link_libraries(pthread)
endif()

# 添加源文件
file(GLOB SOURCES
    net/*.cpp
    media/*.cpp
    utils/*.cpp
    UsageEnvironment/*.cpp
)

# 添加包含目录
include_directories(
    media/include
    net/include
    utils/include
    UsageEnvironment/include
)

add_compile_options(-g)


SET(CMAKE_BUILD_TYPE "Debug")
SET(CMAKE_CXX_FLAGS_DEBUG "$ENV{CXXFLAGS} -O0 -Wall -g2 -ggdb")
SET(CMAKE_CXX_FLAGS_RELEASE "$ENV{CXXFLAGS} -O3 -Wall")

add_library(rtsp SHARED ${SOURCES})

add_executable(rtsp_server_demo tools/rtsp_server_demo.cpp)

target_link_libraries(rtsp_server_demo rtsp)

add_executable(rtsp_client_demo tools/rtsp_client_demo.cpp)

target_link_libraries(rtsp_client_demo rtsp)

#install header file
set(LIBRTSP_INSTALL_ARM $ENV{DEPLOY_ASW_DIR}/bsw_arm64)
#install so 
set(LIBRTSP_PATH $ENV{OUTPUT_HBROOTFS_DIR}/../build/boschadpter/packages/rtsp/)

# get file list
file(GLOB NET_FILES net/include/*)
file(GLOB USAGEENVIRONMENT_FILES UsageEnvironment/include/*)
file(GLOB MEDIA_FILES media/include/*)
file(GLOB UTILS_FILES utils/include/*)
file(GLOB RTSP_LIB  ${LIBRTSP_PATH}/librtsp.so)

# copy file
file(COPY ${NET_FILES} DESTINATION ${LIBRTSP_INSTALL_ARM}/include/rtsp_include)
file(COPY ${USAGEENVIRONMENT_FILES} DESTINATION ${LIBRTSP_INSTALL_ARM}/include/rtsp_include)
file(COPY ${MEDIA_FILES} DESTINATION ${LIBRTSP_INSTALL_ARM}/include/rtsp_include)
file(COPY ${UTILS_FILES} DESTINATION ${LIBRTSP_INSTALL_ARM}/include/rtsp_include)
file(COPY ${RTSP_LIB} DESTINATION /${LIBRTSP_INSTALL_ARM}/lib)

