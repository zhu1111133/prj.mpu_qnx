cmake_minimum_required(VERSION 3.22)

set(EXE_APP_NAME "keyinjection")
set(PROJECT_NAME ${EXE_APP_NAME})
project(${PROJECT_NAME})

include_directories(inc)

add_executable(${EXE_APP_NAME}/src/security_app_rpmb_keyinjection.cpp)

target_link_libraries(${PROJECT_NAME} 
    PUBLIC 
    libsecure_storage
)

set_target_properties(${EXE_APP_NAME} PROPERTIES LINK_FLAGS "-Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/${EXE_APP_NAME}.map")
