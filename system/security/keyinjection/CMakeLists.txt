cmake_minimum_required(VERSION 3.13)
set(EXE_APP_NAME "keyinjection")
project(${EXE_APP_NAME} LANGUAGES CXX)
set(PROJ_ROOT ${CMAKE_CURRENT_LIST_DIR})
set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")
set(J6B_SDK_PATH ${ROOT_PROJECT_PATH}/chipcode/j6b_sdk)
set(SOFTWARE_COMPONENT_NAME ${CURDIR})

set_target_properties(${SOFTWARE_COMPONENT_NAME} PROPERTIES POSITION_INDEPENDENT_CODE on)

add_library(secure_storage SHARED IMPORTED)

set_target_properties(secure_storage PROPERTIES
    IMPORTED_LOCATION ${J6B_SDK_PATH}/install/aarch64le/lib/libsecure_storage.so
    INTERFACE_INCLUDE_DIRECTORIES ${J6B_SDK_PATH}/hbre/secure_storage/include/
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

add_executable(${EXE_APP_NAME}
               ${CMAKE_CURRENT_SOURCE_DIR}/src/security_app_rpmb_keyinjection.cpp
               )

set(DRIVE_UPDATE_LIB_DIRS ${ROOT_PROJECT_PATH}/prebuild/lib/${CUR_PREBUILD_LIB_DIR}/libHBre/) #confirm this
set(DRIVE_UPDATE_DEV_LIB_DIRS ${ROOT_PROJECT_PATH}/prebuild/lib/${CUR_PREBUILD_LIB_DIR}/libHBre/) #confirm this

target_link_directories(${EXE_APP_NAME} PUBLIC ${DRIVE_UPDATE_LIB_DIRS})
target_include_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/hbrootfs/include/)
target_include_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/)
target_include_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/)

 #target_link_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/install/aarch64le/lib)
 #target_include_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/secure_storage/include/)

if(QNX)
    target_include_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/install/usr/include)
endif(QNX)

target_include_directories(${EXE_APP_NAME} 
        PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_link_libraries(${EXE_APP_NAME} PRIVATE 
        secure_storage
        )



















######################################################################

#set(EXE_APP_NAME "keyinjection")
#set(CMAKE_CXX_STANDARD 17)
#project(${EXE_APP_NAME} LANGUAGES CXX)
#file(GLOB COMPONENT_SRC_LIST ./src/*.cpp ./inc/*.hpp ./inc/*.h) 
#set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")
#if(POLICY CMP0079)
#  cmake_policy(SET CMP0079 NEW)
#endif()
#option(ENABLE_QNX "Enable QNX" ON)

#if(ENABLE_QNX)
#    set(CUR_PREBUILD_LIB_DIR "qnx_aarch64")
 #   set(J6B_SDK_NAME "j6b_sdk")
  #  set(QNX TRUE)
 #   set(ENABLE_RECOVERY "ON")
 #   add_definitions(-DQNX_AARCH64)
#endif(ENABLE_QNX)
#set(TARGET_ARCHITECTURE "aarch64")

#set(J6B_SDK_PATH ${ROOT_PROJECT_PATH}/chipcode/j6b_sdk)

#add_executable(${EXE_APP_NAME}
 #              ${CMAKE_CURRENT_SOURCE_DIR}/src/security_app_rpmb_keyinjection.cpp
  #             )

# target_link_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/install/aarch64le/lib)
 #target_include_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/secure_storage/include/)
 #target_include_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/secure_storage/src/libsecure_storage/secure_storage_api/)

 #if(QNX)
  #      target_include_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/install/usr/include)
 #endif(QNX)

#target_include_directories(${EXE_APP_NAME} 
 #       PUBLIC 
 #       ${CMAKE_CURRENT_SOURCE_DIR}/inc
#)

#target_link_libraries(${EXE_APP_NAME} PUBLIC 
 #       ${J6B_SDK_PATH}/install/aarch64le/lib/libhb_shutdown.so
  #      )
