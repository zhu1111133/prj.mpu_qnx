# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.12)

set(EXE_APP_NAME "Exe_DVR_App")
set(PROJECT_NAME ${EXE_APP_NAME})
project(${PROJECT_NAME} LANGUAGES CXX)

set(HB_IPCFHAL_JSON_CONFIG ${CMAKE_CURRENT_SOURCE_DIR}/EvM_ipcfhal_config.json)

###### Find needed packages ######
# ARA::EXEC
find_package(exm-executionclient-lib CONFIG REQUIRED)

# ARA::LOG
#find_package(ara-core REQUIRED)
#find_package(ara-log REQUIRED)

include(vrteb_fs_cli)

# Main application
add_executable(${PROJECT_NAME} 
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Exe_DVR_App.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/dvr_manager.cpp
)

target_include_directories(${PROJECT_NAME}
    PUBLIC
    $ENV{HR_TOP_DIR}/hbre/libipc/libipcfhal/include/
    $ENV{HR_TOP_DIR}/external/liblog/include/
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

TARGET_LINK_DIRECTORIES(
        ${PROJECT_NAME}
        PUBLIC
        $ENV{OUTPUT_HBROOTFS_DIR}/usr/lib
        $ENV{SRC_INSTALL_DIR}/lib
        $ENV{QNX_TARGET}/aarch64le/lib
        $ENV{QNX_TARGET}/aarch64le/usr/lib
    )

target_link_libraries(${PROJECT_NAME}
    PUBLIC
    )

target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)

set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

# Strip debug symbols and install
vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/dvr/bin)

# Installation rules
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION /${INSTALL_PATH}/opt/app/dvr/bin
)

# Install configuration files
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}
#     DESTINATION /${INSTALL_PATH}/opt/app/dvr/etc)

