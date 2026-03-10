# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************
cmake_minimum_required(VERSION 3.13)
set(EXE_APP_NAME "emmcdvtestapp")
set(PROJECT_NAME ${EXE_APP_NAME})
project(${PROJECT_NAME} LANGUAGES CXX)

#find_package(per-lib REQUIRED)
#find_package(exm-executionclient-lib REQUIRED)

add_executable(${PROJECT_NAME} 
    #${CMAKE_CURRENT_SOURCE_DIR}/dvtest_app.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/emmctestapp.cpp     # DVTEST App
    ${CMAKE_CURRENT_SOURCE_DIR}/inc/emmctestapp.hpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

list(APPEND HEADER_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/pdm/inc
)

# add_library(acl INTERFACE)
# target_link_libraries(acl
#     INTERFACE
#     $ENV{DEPLOY_ROOTFS_DEV_DIR}/usr/lib/aarch64-linux-gnu/libacl.so.1
# )

# target_link_libraries(${PROJECT_NAME} PRIVATE
#     ara::per
#     ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
#     $<$<PLATFORM_ID:Linux>:rt> 
#      $<$<PLATFORM_ID:Linux>:pthread>
#   #$ENV{DEPLOY_ROOTFS_DEV_DIR}/usr/lib/aarch64-linux-gnu/libacl.so.1
# )


install(TARGETS ${PROJECT_NAME} 
    DESTINATION /${INSTALL_PATH}/opt/app/emmcdvtestapp/bin
    COMPONENT ${PROJECT_NAME}  
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
)

#vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/emmcdvtestapp/bin)
