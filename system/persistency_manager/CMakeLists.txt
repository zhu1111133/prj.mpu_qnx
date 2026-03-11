cmake_minimum_required(VERSION 3.13)
set(EXE_APP_NAME "persistency_manager")
set(PROJECT_NAME ${EXE_APP_NAME})
project(${PROJECT_NAME} LANGUAGES CXX)

find_package(per-lib REQUIRED)
find_package(exm-executionclient-lib REQUIRED)

add_executable(${PROJECT_NAME}
    ${CMAKE_CURRENT_SOURCE_DIR}/src/persistency.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
)

add_library(acl INTERFACE)
target_link_libraries(acl
    INTERFACE
    $ENV{DEPLOY_ROOTFS_DEV_DIR}/usr/lib/aarch64-linux-gnu/libacl.so.1
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    ara::per
    ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
    $<$<PLATFORM_ID:Linux>:rt> 
     $<$<PLATFORM_ID:Linux>:pthread>
  #$ENV{DEPLOY_ROOTFS_DEV_DIR}/usr/lib/aarch64-linux-gnu/libacl.so.1
)


install(TARGETS ${PROJECT_NAME} 
    DESTINATION /${INSTALL_PATH}/opt/app/persistency_manager/bin
    COMPONENT ${PROJECT_NAME}  
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
)