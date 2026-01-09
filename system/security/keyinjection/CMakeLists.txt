cmake_minimum_required(VERSION 3.12)

set(EXE_APP_NAME "keyinjection")
project(${EXE_APP_NAME} LANGUAGES CXX)
set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")

set(J6B_SDK_PATH ${ROOT_PROJECT_PATH}/chipcode/j6b_sdk)

add_executable(${EXE_APP_NAME}
               ${CMAKE_CURRENT_SOURCE_DIR}/src/security_app_rpmb_keyinjection.cpp)

target_include_directories(${EXE_APP_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_include_directories(${EXE_APP_NAME} PRIVATE ${J6B_SDK_PATH}/hbre/secure_storage/inc)
target_link_libraries(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/libsecure_storage.so)

set_target_properties(${EXE_APP_NAME} PROPERTIES LINK_FLAGS "-Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/${EXE_APP_NAME}.map")
