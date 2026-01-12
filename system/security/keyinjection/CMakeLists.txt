cmake_minimum_required(VERSION 3.12)

set(EXE_APP_NAME "keyinjection")
project(${EXE_APP_NAME} LANGUAGES CXX)
set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")

set(J6B_SDK_PATH ${ROOT_PROJECT_PATH}/chipcode/j6b_sdk)

add_executable(${EXE_APP_NAME}
               ${CMAKE_CURRENT_SOURCE_DIR}/src/security_app_rpmb_keyinjection.cpp)

TARGET_LINK_DIRECTORIES(
        ${EXE_APP_NAME}
        PUBLIC
        $ENV{OUTPUT_HBROOTFS_DIR}/usr/lib
        $ENV{SRC_INSTALL_DIR}/lib
        $ENV{QNX_TARGET}/aarch64le/lib
        $ENV{QNX_TARGET}/aarch64le/usr/lib
    )

target_include_directories(${EXE_APP_NAME} 
        PUBLIC
        $ENV{OUTPUT_HBROOTFS_DIR}/include/
    PRIVATE 
        ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_link_libraries(${EXE_APP_NAME} 
        PUBLIC 
        teec
        hsm_engine
        hsm_crypto
        hb_crypto
        crypto
        secure_storage
        )
