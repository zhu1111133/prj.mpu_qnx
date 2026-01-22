cmake_minimum_required(VERSION 3.13)
set(EXE_LIB_NAME "keyinjection")
project(${EXE_LIB_NAME} LANGUAGES CXX)
set(PROJ_ROOT ${CMAKE_CURRENT_LIST_DIR})
set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")
set(J6B_SDK_PATH ${ROOT_PROJECT_PATH}/chipcode/j6b_sdk)


add_library(${EXE_LIB_NAME} STATIC)
set_target_properties(${EXE_LIB_NAME} PROPERTIES POSITION_INDEPENDENT_CODE on)

file(GLOB COMPONENT_SRC_LIST ./src/*.cpp ./inc/*.hpp)
 
target_sources(${EXE_LIB_NAME}
        PRIVATE
        ${COMPONENT_SRC_LIST}
        )

if(POLICY CMP0079)
  cmake_policy(SET CMP0079 NEW)
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(ENABLE_BUILD_APP "Enable build App" ON)
option(ENABLE_QNX "Enable QNX" ON)
option(ENABLE_HR_LIB "ENABLE ENABLE_HR_LIB" ON)
set(TARGET_PLATFORMS_OS "qnx_aarch64")
set(TARGET_ARCHITECTURE "aarch64")

if(ENABLE_QNX)
    set(CUR_PREBUILD_LIB_DIR "qnx_aarch64")
    set(J6B_SDK_NAME "j6b_sdk")
    set(QNX TRUE)
    set(ENABLE_RECOVERY "ON")
    add_definitions(-DQNX_AARCH64)
endif(ENABLE_QNX)

#add_executable(${EXE_LIB_NAME}
  #             ${CMAKE_CURRENT_SOURCE_DIR}/src/security_app_rpmb_keyinjection.cpp
     #          )

set(DRIVE_UPDATE_LIB_DIRS ${ROOT_PROJECT_PATH}/prebuild/lib/${CUR_PREBUILD_LIB_DIR}/libHBre/) #confirm this
set(DRIVE_UPDATE_DEV_LIB_DIRS ${ROOT_PROJECT_PATH}/prebuild/lib/${CUR_PREBUILD_LIB_DIR}/libHBre/) #confirm this

target_link_directories(${EXE_LIB_NAME} PUBLIC ${DRIVE_UPDATE_LIB_DIRS})
target_link_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/install/aarch64le/lib)
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/hbrootfs/include/)
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/)
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/)

target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/secure_storage/include/)

target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/install/usr/include)

target_include_directories(${EXE_LIB_NAME} 
        PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

set(_SECURE_STORAGE_HINT_DIRS
        ${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/target/deploy/rootfs/lib
        ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs/lib
        ${J6B_SDK_PATH}/install/aarch64le/lib
)

find_library(SECURE_STORAGE_LIB
        NAMES secure_storage libsecure_storage.so libsecure_storage.so.1
        HINTS ${_SECURE_STORAGE_HINT_DIRS}
)

if(NOT SECURE_STORAGE_LIB)
        message(FATAL_ERROR "secure_storage library not found, checked in above mentioned paths: ${_SECURE_STORAGE_HINT_DIRS}")
endif()

target_link_directories(${EXE_LIB_NAME} PUBLIC ${_SECURE_STORAGE_HINT_DIRS})
target_link_libraries(${EXE_LIB_NAME} PUBLIC ${SECURE_STORAGE_LIB})











