cmake_minimum_required(VERSION 3.12)

set(EXE_APP_NAME "keyinjection")
project(${EXE_APP_NAME} LANGUAGES CXX)
set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")
message(STATUS "Root directory:  ${ROOT_PROJECT_PATH}")


set(TARGET_PLATFORMS_OS "qnx_aarch64")
message(STATUS "Target Platform OS:  ${TARGET_PLATFORMS_OS}")
set(DRIVE_UPDATE_LIB_DIRS ${ROOT_PROJECT_PATH}/prebuild/lib/${TARGET_PLATFORMS_OS}/libHBre/)
message(STATUS "Drive Update:  ${DRIVE_UPDATE_LIB_DIRS}")
set(DRIVE_UPDATE_DEV_LIB_DIRS ${ROOT_PROJECT_PATH}/prebuild/lib/${TARGET_PLATFORMS_OS}/libHBre/)
message(STATUS "Drive dev Update:  ${DRIVE_UPDATE_DEV_LIB_DIRS}")

set(J6B_SDK_PATH ${ROOT_PROJECT_PATH}/chipcode/j6b_sdk)

add_executable(${EXE_APP_NAME}
               ${CMAKE_CURRENT_SOURCE_DIR}/src/security_app_rpmb_keyinjection.cpp
               )

 target_link_directories(${EXE_APP_NAME} PUBLIC ${DRIVE_UPDATE_LIB_DIRS})
 target_include_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/secure_storage/include/)
 target_include_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/hbrootfs/include/)
 target_include_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/)
 target_include_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/)
 if(QNX)
     target_include_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/install/usr/include)
 endif(QNX)

target_include_directories(${EXE_APP_NAME} 
        PUBLIC
         $ENV{OUTPUT_HBROOTFS_DIR}/include/
         ${J6B_SDK_PATH}/hbre/secure_storage/include/
    PRIVATE 
        ${CMAKE_CURRENT_SOURCE_DIR}/inc
)
message(STATUS "Ouput folder:  ${OUTPUT_HBROOTFS_DIR}")

target_link_libraries(${EXE_APP_NAME} PUBLIC ${DRIVE_UPDATE_LIB_DIRS}libsecure_storage.so)
