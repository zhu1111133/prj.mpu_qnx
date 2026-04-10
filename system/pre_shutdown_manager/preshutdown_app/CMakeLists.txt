cmake_minimum_required(VERSION 3.22)

set(EXE_APP_NAME "preshutdown_app")
set(PROJECT_NAME ${EXE_APP_NAME})
project(${PROJECT_NAME} LANGUAGES CXX)
set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")
set(J6B_SDK_PATH ${ROOT_PROJECT_PATH}/chipcode/j6b_sdk)

include_directories(inc)

add_executable(${PROJECT_NAME} src/preshutdown_app.cpp)

target_link_libraries(${PROJECT_NAME} preshutdown_config)

install(TARGETS ${EXE_APP_NAME} 
    DESTINATION /${INSTALL_PATH}/opt/app/${EXE_APP_NAME}/bin
    COMPONENT ${EXE_APP_NAME}  
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
)