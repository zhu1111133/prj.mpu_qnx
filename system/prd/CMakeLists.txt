project(prd C CXX)

cmake_minimum_required(VERSION 3.14)

function(print_variable)
    message(STATUS "${ARGV0}=${${ARGV0}}")
endfunction()
function(print_env)
    message(STATUS "${ARGV0}=$ENV{${ARGV0}}")
endfunction()

set(WAVE3_VARIANT $ENV{WAVE3_TARGET_VARIANT})
print_variable(WAVE3_VARIANT)
# set(DEBUG_VARS 1)
if (DEBUG_VARS)
    set(CMAKE_VERBOSE_MAKEFILE ON)
    
    get_cmake_property(_variableNames VARIABLES)
    
    foreach (_variableName ${_variableNames})
        message(STATUS "${_variableName}=${${_variableName}}")
    endforeach ()
endif()

# get all prebuild/ related directories which have so many same name *.hpp with prd module
get_directory_property(VRTE_DEFAULT_INCLUDE_DIRECTORIES INCLUDE_DIRECTORIES)
print_variable(VRTE_DEFAULT_INCLUDE_DIRECTORIES)
# remove them all as we may not need
set_directory_properties(PROPERTIES INCLUDE_DIRECTORIES "")

include(${CMAKE_CURRENT_SOURCE_DIR}/w3_options.cmake)

if(DEFINED ENV{ROOT_CUSTOMER_PATH})
  message(STATUS "ROOT_CUSTOMER_PATH=$ENV{ROOT_CUSTOMER_PATH}")
  include($ENV{ROOT_CUSTOMER_PATH}/macros.cmake)
else()
  message(FATAL_ERROR "Environment variable ROOT_CUSTOMER_PATH doesn't exist!")
endif()

if ("${TARGET}" STREQUAL "QNX")
# specify where fdbus is located
set(FDBUS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../prebuild/fdbus/jetour_qnx/)
    message(STATUS "FDBUS_DIR=${FDBUS_DIR}")
    add_definitions("-D__QNX__")
    set(VRTE_FDBUS_INCLUDE_DIRS
        ${FDBUS_DIR}/include/
        ${FDBUS_DIR}/include/fdbus/)

    set(VRTE_FDBUS_LINK_DIRS
        ${FDBUS_DIR}/release/lib
        ${CMAKE_CURRENT_SOURCE_DIR}/../../autosar_adaptive/vrte_qnx/prebuilds/aarch64/sdk/lib/)

    set(HOST_TOOL_BIN_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../autosar_adaptive/vrte_qnx/prebuilds/aarch64/sdk/bin/)
else()
    message(STATUS "target system: ${TARGET}")
    add_definitions("-D__LINUX__")
    # specify where fdbus is located
    set(FDBUS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../prebuild/fdbus/jetour/)
    message(STATUS "FDBUS_DIR=${FDBUS_DIR}")
    set(VRTE_FDBUS_INCLUDE_DIRS
        ${FDBUS_DIR}/include/
        ${FDBUS_DIR}/include/fdbus/)
    
    set(VRTE_FDBUS_LINK_DIRS
        ${FDBUS_DIR}/linux_aarch64/release/lib
        ${CMAKE_CURRENT_SOURCE_DIR}/../../autosar_adaptive/vrte_linux/prebuilds/aarch64/sdk/lib/)

    set(HOST_TOOL_BIN_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../autosar_adaptive/vrte_linux/prebuilds/aarch64/sdk/bin/)
endif()


# enable compiling warnings
# refer to https://inside-docupedia.bosch.com/confluence/display/wave3/Lesson+learns+about+performance+optimization+in+QNX+environment
set(BUILD_WITH_WARNINGS ON)
set(BUILD_WARNINGS_AS_ERRORS ON)
string(APPEND CMAKE_CXX_FLAGS " -Wno-effc++")
string(APPEND CMAKE_C_FLAGS " -Wno-effc++")


get_filename_component(LOCAL_ARXML_DIR ${CMAKE_CURRENT_SOURCE_DIR}/arxml ABSOLUTE)
get_filename_component(COM_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../com ABSOLUTE)
get_filename_component(DRIVEOS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../driveos ABSOLUTE)

message(STATUS "wdg - WAVE3_BUILD_TYPE: ${WAVE3_BUILD_TYPE}")
# fix *** error: token "++" is not valid in preprocessor expressions *** which is incurred by nv headers
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DNV_IS_SAFETY")
if(DEFINED WAVE3_BUILD_TYPE)
    if(${WAVE3_BUILD_TYPE} STREQUAL "dev")
        # add_definitions(-DDRIVEOS_STANDARD)
        set(NV_FSI_COM_INC_DIR ${DRIVEOS_DIR}/standard/drive-qnx/auto-safety/ccplex_sf/Fsi-ccplex-com/inc)
        set(NV_FSI_COM_LIB_DIR ${DRIVEOS_DIR}/standard/drive-qnx/nvidia-bsp/aarch64le/usr/lib)

        set(NV_GPIO_INC_DIR ${DRIVEOS_DIR}/standard/drive-qnx/include)
        set(NV_LIB_DIR ${DRIVEOS_DIR}/standard/drive-qnx/nvidia-bsp/aarch64le/usr/lib)
    else()
        set(NV_FSI_COM_INC_DIR ${DRIVEOS_DIR}/safety/drive-qnx-safety/auto-safety/ccplex_sf/Fsi-ccplex-com/inc)
        set(NV_FSI_COM_LIB_DIR ${DRIVEOS_DIR}/safety/drive-qnx-safety/nvidia-bsp/aarch64le/usr/lib)

        set(NV_GPIO_INC_DIR ${DRIVEOS_DIR}/safety/drive-qnx-safety/include)
        set(NV_LIB_DIR ${DRIVEOS_DIR}/safety/drive-qnx-safety/nvidia-bsp/aarch64le/usr/lib)
    endif()
else()
endif()

add_subdirectory(app_monitor/slm)

# set(INSTALL_DIR_PREFIX out/opt/app/app_monitor)
# install(TARGETS ${PRD_EXE_NAME}
#     DESTINATION ${INSTALL_DIR_PREFIX}/bin/ 
#     COMPONENT ${PRD_EXE_NAME} 
#     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

set(INSTALL_DIR_PREFIX /${INSTALL_PATH}/opt/app/app_monitor)
install(TARGETS ${PRD_EXE_NAME} 
    DESTINATION ${INSTALL_DIR_PREFIX}/bin/
    COMPONENT ${PRD_EXE_NAME} 
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

# ptpd-avb group
# file(MAKE_DIRECTORY ${INSTALL_DIR_PREFIX}/etc/prd/app_monitor)
# install(FILES prd_config/prd_flatbuffers/normal/prd_PTPD-AVB_flatcfg.bin DESTINATION ${INSTALL_DIR_PREFIX}/etc/prd/app_monitor/)

# swupdate group
if ("${TARGET}" STREQUAL "QNX")
install(FILES prd_config/prd_flatbuffers/normal/qnx/prd_Exe_LiteApp_flatcfg.bin DESTINATION ${INSTALL_DIR_PREFIX}/etc/prd/updateguard/)
install(FILES prd_config/prd_flatbuffers/normal/qnx/prd_FlashAdapter_flatcfg.bin DESTINATION ${INSTALL_DIR_PREFIX}/etc/prd/updateguard/)
install(FILES prd_config/prd_flatbuffers/normal/qnx/prd_PkgManager_flatcfg.bin DESTINATION ${INSTALL_DIR_PREFIX}/etc/prd/updateguard/)
install(FILES prd_config/prd_flatbuffers/normal/qnx/prd_VpkgManager_flatcfg.bin DESTINATION ${INSTALL_DIR_PREFIX}/etc/prd/updateguard/)
else()
install(FILES prd_config/prd_flatbuffers/normal/linux/prd_Exe_LiteApp_flatcfg.bin DESTINATION ${INSTALL_DIR_PREFIX}/etc/prd/updateguard/)
install(FILES prd_config/prd_flatbuffers/normal/linux/prd_FlashAdapter_flatcfg.bin DESTINATION ${INSTALL_DIR_PREFIX}/etc/prd/updateguard/)
install(FILES prd_config/prd_flatbuffers/normal/linux/prd_PkgManager_flatcfg.bin DESTINATION ${INSTALL_DIR_PREFIX}/etc/prd/updateguard/)
install(FILES prd_config/prd_flatbuffers/normal/linux/prd_VpkgManager_flatcfg.bin DESTINATION ${INSTALL_DIR_PREFIX}/etc/prd/updateguard/)
endif()


