cmake_minimum_required(VERSION 3.22)

set(EXE_APP_NAME "keyinjection")
project(${PROJECT_NAME})

add_executable(${EXE_APP_NAME}
               ${CMAKE_CURRENT_SOURCE_DIR}/src/security_app_rpmb_keyinjection.cpp)

target_include_directories(${EXE_APP_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_link_libraries(${EXE_APP_NAME} 
    PUBLIC 
    libsecure_storage
)

set_target_properties(${EXE_APP_NAME} PROPERTIES LINK_FLAGS "-Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/${EXE_APP_NAME}.map")
