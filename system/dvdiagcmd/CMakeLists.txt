# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.12)
set(CMAKE_BUILD_TYPE Debug)

set(PROJECT_NAME "Exe_DvDiagService")

set(IMPF "DV")
set(CUSTOMER_NAME "$ENV{RB_CUSTOMER_NAME}")
set(EXE_TEST_NAME "Exe_DvDiagClient")
set(SOFTWARE_COMPONENT_NAME DvDiagService)
message(STATUS "CMAKE_CURRENT_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS   "TARGET is: ${TARGET}")
message(WARNING  "CUSTOMER_NAME: ${CUSTOMER_NAME}")

if(DEFINED ENV{ROOT_CUSTOMER_PATH})

  message(STATUS "ROOT_CUSTOMER_PATH=$ENV{ROOT_CUSTOMER_PATH}")

  include($ENV{ROOT_CUSTOMER_PATH}/macros.cmake)

else()

  message(FATAL_ERROR "Environment variable ROOT_CUSTOMER_PATH doesn't exist!")

endif()
# if(${WAVE3_BUILD_TYPE} STREQUAL "dev")
# set(NV_PLATFORM_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../driveos/standard/drive-qnx)
# else()
# set(NV_PLATFORM_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../driveos/safety/drive-qnx-safety)
# endif()

# set(NV_SDP_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../driveos/qnx_sdp71)

ADD_DEFINITIONS(-DNVMEDIA_QNX -DFOR_DV -D_FILE_OFFSET_BITS=64 -D_QNX_SOURCE -D_POSIX_C_SOURCE=200112L -DWIN_INTERFACE_CUSTOM)

REMOVE_DEFINITIONS(-DNV_IS_SAFETY)

#needed to navigate more easily from software component cmake file to needed arxml files
set(EXECUTABLE_ROOT ${CMAKE_CURRENT_LIST_DIR})

set(J6E_VARIANT_SELF_DEF "J6E")
ADD_DEFINITIONS(-DETH_ENABLE)
# set(MIZAR_LIB "${CMAKE_CURRENT_SOURCE_DIR}/../security/Mizar_SDK/libmizaru.so")

# specify project name & supported language)
project(${PROJECT_NAME} LANGUAGES CXX)

# Define the "executable-part" of the application (everything that is in the Executables folder).

### ARA::COM
find_package(com-communication-manager CONFIG REQUIRED)

### ARA::LOG
find_package(log-framework-if CONFIG REQUIRED)

### ARA::EXEC
find_package(exm-executionclient-lib CONFIG REQUIRED)

### ARA::PER
find_package(per-lib CONFIG REQUIRED)
if ("${TARGET}" STREQUAL "Linux")
set(ARXML_FILES
    # ###################### #
    # Executable Specific    #
    # ###################### #
    ${CMAKE_CURRENT_SOURCE_DIR}/../../customers/${CUSTOMER_NAME}/vrte_cfg/j6e_single_machine/executable/dv_service/Exe_DvDiagService_ExecutionManifest.arxml

    # ###################### #
    # Component Specific     #
    # ###################### #
    ${CMAKE_CURRENT_SOURCE_DIR}/../../customers/${CUSTOMER_NAME}/vrte_cfg/j6e_single_machine/executable/dv_service/DvDiagService_Component.arxml

    # ###################### #
    # Workaarround for       #
    # duplicate target name  #
    # Error.                 #
    # remove once fixed!!    #
    # ###################### #

    # Executables are required since 21-08
    #${CMAKE_CURRENT_SOURCE_DIR}/Executables/arxml/ProcessDesigns_DvDiagService.arxml
    ${CMAKE_CURRENT_SOURCE_DIR}/../../com//vrte/interfaces/DvDiagCmd.arxml
)
elseif("${TARGET}" STREQUAL "QNX")
ADD_DEFINITIONS(-DQNX_SYS)
set(ARXML_FILES
    # ###################### #
    # Executable Specific    #
    # ###################### #
    ${CMAKE_CURRENT_SOURCE_DIR}/../../customers/${CUSTOMER_NAME}/vrte_cfg/j6e_single_machine/executable/dv_service/Exe_DvDiagService_ExecutionManifest.arxml

    # ###################### #
    # Component Specific     #
    # ###################### #
    ${CMAKE_CURRENT_SOURCE_DIR}/../../customers/${CUSTOMER_NAME}/vrte_cfg/j6e_single_machine/executable/dv_service/DvDiagService_Component.arxml

    # ###################### #
    # Workaarround for       #
    # duplicate target name  #
    # Error.                 #
    # remove once fixed!!    #
    # ###################### #

    # Executables are required since 21-08
    #${CMAKE_CURRENT_SOURCE_DIR}/Executables/arxml/ProcessDesigns_DvDiagService.arxml
    ${CMAKE_CURRENT_SOURCE_DIR}/../../com/vrte_r2408/interfaces/DvDiagCmd.arxml
)
else()
set(ARXML_FILES
    # ###################### #
    # Executable Specific    #
    # ###################### #
    ${CMAKE_CURRENT_SOURCE_DIR}/../../customers/${CUSTOMER_NAME}/vrte_cfg/j6e_single_machine/executable/dv_service/Exe_DvDiagService_ExecutionManifest.arxml

    # ###################### #
    # Component Specific     #
    # ###################### #
    ${CMAKE_CURRENT_SOURCE_DIR}/../../customers/${CUSTOMER_NAME}/vrte_cfg/j6e_single_machine/executable/dv_service/DvDiagService_Component.arxml

    # ###################### #
    # Workaarround for       #
    # duplicate target name  #
    # Error.                 #
    # remove once fixed!!    #
    # ###################### #

    # Executables are required since 21-08
    #${CMAKE_CURRENT_SOURCE_DIR}/Executables/arxml/ProcessDesigns_DvDiagService.arxml
    ${CMAKE_CURRENT_SOURCE_DIR}/../../com/vrte_r2408/interfaces/DvDiagCmd.arxml
)
endif()

message("IMPF:${IMPF}")
### generate C++ src files from ARXML files
include(vrteb_fs_cli)

# trigger generation of skeletons via vrteb module

vrteb_generate_comapi(
    SERVICE
        com.bosch.wave3.dvdiag.dvdiagcmd

    OUTDIR ${PROJECT_BINARY_DIR}/gen/dvdiagcmd
    PROXY_LIB ${SOFTWARE_COMPONENT_NAME}_proxy_lib
    SKELETON_LIB ${SOFTWARE_COMPONENT_NAME}_skeleton_lib
    ARXML ${ARXML_FILES}
)

message("PROJECT_BINARY_DIR is:${PROJECT_BINARY_DIR}")
# if(${WAVE3_VARIANT} STREQUAL "WAVE3.3_S")
    # ADD_DEFINITIONS(-DWAVE3_3S)
# endif()

list(APPEND DV_EXECUTABLE_SRC Component/DvDiagService/src/DvDiagService.cpp )
list(APPEND DV_EXECUTABLE_SRC Executables/src/${PROJECT_NAME}.cpp )
list(APPEND DV_EXECUTABLE_SRC Component/DvDiagService/src/EthernetUtils.cpp )
if ("${TARGET}" STREQUAL "Linux")
list(APPEND DV_EXECUTABLE_SRC Component/DvDiagService/src/LoadUtils.cpp )
else()
list(APPEND DV_EXECUTABLE_SRC Component/DvDiagService/src/LoadUtils.cpp )
endif()
message("PROJ_ROOT is :${PROJ_ROOT}")

# if(${IMPF} STREQUAL "DV")
    # list(APPEND DV_EXECUTABLE_SRC Component/DvDiagService/src/DisplayClient.cpp )
    # list(APPEND DV_EXECUTABLE_SRC Component/DvDiagService/src/CameraClientImpl.cpp )
# endif()

if(${IMPF} STREQUAL "EMC")
    list(APPEND DV_EXECUTABLE_SRC Component/DvDiagService/src/DisplayClientForEmc.cpp )
    list(APPEND DV_EXECUTABLE_SRC Component/DvDiagService/src/CameraClientImplForEmc.cpp )
    ADD_DEFINITIONS(-DFOR_EMC)
endif()

message("DV_EXECUTABLE_SRC: ${DV_EXECUTABLE_SRC}")

add_executable(${PROJECT_NAME} ${DV_EXECUTABLE_SRC})

target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/Component/DvDiagService/inc
        # ${NV_PLATFORM_DIR}/include
        # ${CMAKE_CURRENT_SOURCE_DIR}/Openwfd
        # ${CMAKE_CURRENT_SOURCE_DIR}/NvsiplCamera
        # ${CMAKE_CURRENT_SOURCE_DIR}/../security/Security_Manager/component/mizar_client/inc
        # ${NV_PLATFORM_DIR}/include
        # ${NV_PLATFORM_DIR}/include/nvmedia_6x
        # ${CMAKE_CURRENT_SOURCE_DIR}/MatrixMul
   )

# Provide the software components as a static library. These also build the proxy skeletons.
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        ${com-communication-manager_LIBRARIES}
        ${log-framework-if_LIBRARIES}
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
        #${SOFTWARE_COMPONENT_NAME}_proxy_lib
        ${SOFTWARE_COMPONENT_NAME}_skeleton_lib
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${com-communication-manager_INCLUDE_DIRS}
        ${log-framework-if_INCLUDE_DIRS}
        ${CMAKE_CURRENT_SOURCE_DIR}/../com/CEL/Component/_inc
        ${CMAKE_BINARY_DIR}/gen/dvdiagcmd
)

add_executable(dvdiag_client
    DvTestClient/DvTestClient.cpp
    DvTestClient/Exe_DvTestClient.cpp)


target_link_libraries(dvdiag_client 
    PRIVATE
        ${com-communication-manager_LIBRARIES}
        ${log-framework-if_LIBRARIES}
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
        ${SOFTWARE_COMPONENT_NAME}_proxy_lib
)


if(${J6E_VARIANT_SELF_DEF} STREQUAL "J6E")
vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/dvServer/bin)
vrteb_strip_debug(TARGET_NAME dvdiag_client INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/dvServer/bin)
# vrteb_strip_debug(TARGET_NAME openwfd_nvsci INSTALL_STRIPPED_DIR /${WAVE3.3_PRIMARY_PATH}/opt/app/dvServer/bin)
# vrteb_strip_debug(TARGET_NAME nvsipl_camera INSTALL_STRIPPED_DIR /${WAVE3.3_PRIMARY_PATH}/opt/app/dvServer/bin)
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/Openwfd/display.sh DESTINATION /${WAVE3.3_PRIMARY_PATH}/opt/app/dvServer/bin/dv_file)
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/Openwfd/i2cmastercmd DESTINATION /${WAVE3.3_PRIMARY_PATH}/opt/app/dvServer/bin)
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/Openwfd/PORT_A_96712-96717_OX08b40_0X03C10_SSC.sh DESTINATION /${WAVE3.3_SECONDARY_PATH}/opt/app/dvServer/bin/dv_file)
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/Openwfd/PORT_B_96712-96717_0X03C10_SSC.sh DESTINATION /${WAVE3.3_SECONDARY_PATH}/opt/app/dvServer/bin/dv_file)
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/Openwfd/PORT_C_96712-96717_0X03C10_SSC.sh DESTINATION /${WAVE3.3_SECONDARY_PATH}/opt/app/dvServer/bin/dv_file)
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/MatrixMul/libmatrixMul.so DESTINATION /${WAVE3.3_PRIMARY_PATH}/opt/app/lib)
ADD_DEFINITIONS(-DWAVE33_P)
elseif(${J6E_VARIANT_SELF_DEF} STREQUAL "WAVE3.3_S")
vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${WAVE3.3_SECONDARY_PATH}/opt/app/dvServer/bin)
vrteb_strip_debug(TARGET_NAME dvdiag_client INSTALL_STRIPPED_DIR /${WAVE3.3_SECONDARY_PATH}/opt/app/dvServer/bin)
# vrteb_strip_debug(TARGET_NAME openwfd_nvsci INSTALL_STRIPPED_DIR /${WAVE3.3_SECONDARY_PATH}/opt/app/dvServer/bin)
# vrteb_strip_debug(TARGET_NAME nvsipl_camera INSTALL_STRIPPED_DIR /${WAVE3.3_SECONDARY_PATH}/opt/app/dvServer/bin)
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/Openwfd/display.sh DESTINATION /${WAVE3.3_SECONDARY_PATH}/opt/app/dvServer/bin/dv_file)
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/Openwfd/i2cmastercmd DESTINATION /${WAVE3.3_SECONDARY_PATH}/opt/app/dvServer/bin)
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/Openwfd/PORT_A_96712-96717_OX08b40_0X03C10_SSC.sh DESTINATION /${WAVE3.3_SECONDARY_PATH}/opt/app/dvServer/bin/dv_file)
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/Openwfd/PORT_B_96712-96717_0X03C10_SSC.sh DESTINATION /${WAVE3.3_SECONDARY_PATH}/opt/app/dvServer/bin/dv_file)
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/Openwfd/PORT_C_96712-96717_0X03C10_SSC.sh DESTINATION /${WAVE3.3_SECONDARY_PATH}/opt/app/dvServer/bin/dv_file)
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/MatrixMul/libmatrixMul.so DESTINATION /${WAVE3.3_SECONDARY_PATH}/opt/app/lib)
ADD_DEFINITIONS(-DWAVE33_S)
else()
vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/dvServer/bin)
vrteb_strip_debug(TARGET_NAME dvdiag_client INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/dvServer/bin)
ADD_DEFINITIONS(-DWAVE33_P)
endif()


# install the target
install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION /opt/app/dvServer/bin PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install(TARGETS dvdiag_client RUNTIME DESTINATION /opt/app/dvServer/bin PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
# install(TARGETS openwfd_nvsci RUNTIME DESTINATION /opt/app/dvServer/bin PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
# install(TARGETS nvsipl_camera RUNTIME DESTINATION /opt/app/dvServer/bin PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/Openwfd/display.sh DESTINATION /opt/app/dvServer/bin/dv_file PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/Openwfd/i2cmastercmd DESTINATION /opt/app/dvServer/bin PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/Openwfd/PORT_A_96712-96717_OX08b40_0X03C10_SSC.sh DESTINATION /opt/app/dvServer/bin/dv_file PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/Openwfd/PORT_B_96712-96717_0X03C10_SSC.sh DESTINATION /opt/app/dvServer/bin/dv_file PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/Openwfd/PORT_C_96712-96717_0X03C10_SSC.sh DESTINATION /opt/app/dvServer/bin/dv_file PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/MatrixMul/libmatrixMul.so DESTINATION /opt/app/lib PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
#add_subdirectory(tests tests)
