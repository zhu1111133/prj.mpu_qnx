# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.12)

################################################################################
## Separate platform
################################################################################
message("RB_TARGET_VARIANT  is ${RB_TARGET_VARIANT} ")
if(DEFINED RB_TARGET_VARIANT)
    set(PLATFORM_VAR "ORIN")
    message("platform is ORIN")
else()
    message("CUSTOMER_VARIANT:${CUSTOMER_VARIANT}")
    if("${CUSTOMER_VARIANT}" MATCHES "zeekr_qnx")
        set(PLATFORM_VAR "J6M")
        message("platform is J6M")
    else()
        set(PLATFORM_VAR "J6E")
        message("platform is J6E")
    endif()
endif()
################################################################################
# Set the VariantServer
set(VariantServer "Exe_VariantServer")
set(PROJECT_NAME ${VariantServer})
set(VariantClient "Exe_VariantClient")
set(SOFTWARE_COMPONENT_NAME "variant")


if(${PLATFORM_VAR} STREQUAL "J6E")
    set(INSTALL_PREFIX_VAR ${INSTALL_PATH})
    set(ARXML_INTERFACE_ROOT_PATH ${RB_CFG_PATH}/j6e_single_machine/interfaces)
    set(ARXML_EXECUTABLE_ROOT_PATH ${RB_CFG_PATH}/j6e_single_machine/executable/)
    if(("${CMAKE_SYSTEM_NAME}" MATCHES "Linux"))
        set(JSONCPP_LIB ${CMAKE_CURRENT_LIST_DIR}/3rd/lib/aarch64_linux_j6e/libjsoncpp.a)
    else()
        set(JSONCPP_LIB ${CMAKE_CURRENT_LIST_DIR}/3rd/lib/aarch64_qnx_j6e/libjsoncpp.a)
    endif()
elseif(${PLATFORM_VAR} STREQUAL "J6M")
    set(INSTALL_PREFIX_VAR ${INSTALL_PATH})
    set(ARXML_INTERFACE_ROOT_PATH ${RB_CFG_PATH}/j6e_single_machine/interfaces)
    set(ARXML_EXECUTABLE_ROOT_PATH ${RB_CFG_PATH}/j6e_single_machine/executable/)
    if(("${CMAKE_SYSTEM_NAME}" MATCHES "Linux"))
        set(JSONCPP_LIB ${CMAKE_CURRENT_LIST_DIR}/3rd/lib/aarch64_linux_j6e/libjsoncpp.a)
    else()
        set(JSONCPP_LIB ${CMAKE_CURRENT_LIST_DIR}/3rd/lib/aarch64_qnx_j6e/libjsoncpp.a)
    endif()
else()
    set(INSTALL_PREFIX_VAR ${RB_ADCC_INSTALL_PATH})
    set(ARXML_INTERFACE_ROOT_PATH ${RB_CFG_PATH}/e0x_eea5.x_machine/interfaces)
    set(ARXML_EXECUTABLE_ROOT_PATH ${RB_CFG_PATH}/e0x_eea5.x_machine/executable/)
    if(("${CMAKE_SYSTEM_NAME}" MATCHES "Linux"))
        # set(JSONCPP_LIB ${CMAKE_CURRENT_LIST_DIR}/3rd/lib/aarch64_linux_orin/libjsoncpp.a)
    else()
        set(JSONCPP_LIB ${CMAKE_CURRENT_LIST_DIR}/3rd/lib/aarch64_qnx_orin/libjsoncpp.a)
    endif()
endif()

message("joe: ARXML_INTERFACE_ROOT_PATH is ${ARXML_INTERFACE_ROOT_PATH}")
message("joe: ARXML_EXECUTABLE_ROOT_PATH is ${ARXML_EXECUTABLE_ROOT_PATH}")
message("joe: ROOT_PROJECT_PATH is ${ROOT_PROJECT_PATH}")

# Change the name of the project and the executable name (project name = executable name)
project(${PROJECT_NAME} LANGUAGES CXX)

set(CALIBRATION_SOURCE
    ${CMAKE_CURRENT_LIST_DIR}/server/calibration/CalibrationServer.cpp
)

set(PERSISTENCY_SOURCE
    ${CMAKE_CURRENT_LIST_DIR}/server/persist/PersistencyServer.cpp
)

set(HEAD_UNIT_SOURCE
    ${CMAKE_CURRENT_LIST_DIR}/hu/HeadUnit.cpp
)

set(COM_SOURCE
    ${CMAKE_CURRENT_LIST_DIR}/server/ara_com/ComVariantServer.cpp
)

set(MSG_SOURCE
    ${CMAKE_CURRENT_LIST_DIR}/msgHandler/variantIncHandler.cpp
)


FILE(GLOB_RECURSE MSG_SRC
    msgHandler/*.cpp
)

FILE(GLOB_RECURSE LIBFS_SRC
    libfs/src/*.cpp
    libfs/src/*.c
)

add_library(MSG_LIB STATIC ${MSG_SRC})
add_library(fileStorage SHARED ${LIBFS_SRC})
add_executable(test_fileStorage libfs/test/sample.cpp)
target_include_directories(test_fileStorage
PRIVATE
    libfs/src)
target_link_libraries(test_fileStorage fileStorage)

# Define the "executable-part" of the application (everything that is in the Executables folder).
add_executable(${PROJECT_NAME}
    server/${VariantServer}.cpp
    ${HEAD_UNIT_SOURCE}
    ${COM_SOURCE}
    ${CALIBRATION_SOURCE}
    ${PERSISTENCY_SOURCE}
    #${MSG_SOURCE}
)
add_executable(${VariantClient} client/${VariantClient}.cpp)

### ARA::COM
find_package(com-communication-manager CONFIG REQUIRED)

### ARA::LOG
find_package(log-framework-if CONFIG REQUIRED)

### ARA::EXEC
find_package(exm-executionclient-lib CONFIG REQUIRED)

### ARA::PER
find_package(per-lib CONFIG REQUIRED)

set(ARXML_FILES
    ${ARXML_EXECUTABLE_ROOT_PATH}/variant_service/variant_component.arxml
    ${ARXML_INTERFACE_ROOT_PATH}/system_info_interface.arxml
    ${ARXML_INTERFACE_ROOT_PATH}/calibration_data_interface.arxml
    ${ARXML_INTERFACE_ROOT_PATH}/einc_interface.arxml
    ${ARXML_INTERFACE_ROOT_PATH}/persistency_interface.arxml
    # ${PROJ_ROOT}/../com/deployments/w3.3_m_instances/Svi_Calibration_ServiceInstanceManifest.arxml
    # ${PROJ_ROOT}/../com/deployments/w3.3_s_instances/Svi_Calibration_ServiceInstanceManifest.arxml
)

### generate C++ src files from ARXML files
include(vrteb_fs_cli)

# trigger generation of skeletons via vrteb module
vrteb_generate_comapi(
    VERBOSE
    SERVICE
        com.bosch.wave3.sysinfo.sysinfointerface
        com.bosch.wave3.calibration.calibrationinterface
        com.bosch.wave3.einc.eincinterface
        com.bosch.wave3.persistency.persistencyinterface

    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    PROXY_LIB ${SOFTWARE_COMPONENT_NAME}_proxy_lib
    SKELETON_LIB ${SOFTWARE_COMPONENT_NAME}_skeleton_lib
    ARXML ${ARXML_FILES}
)

include_directories(
    # ${PROJ_ROOT}/prebuild/qnx_aarch64/vrte/sdk/opt/vrte/include/ar_21_11
    ${PROJ_ROOT}/../../../../../autosar_adaptive/vrte_linux/prebuilds/aarch64/sdk/include/ar_21_11
)

target_link_libraries(MSG_LIB
    PRIVATE
        ${com-communication-manager_LIBRARIES}
        ${log-framework-if_LIBRARIES}
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
        ${PER_LIB_LIBRARIES}
        ${SOFTWARE_COMPONENT_NAME}_proxy_lib
        ${SOFTWARE_COMPONENT_NAME}_skeleton_lib
)
target_include_directories(MSG_LIB
    PRIVATE
        ${com-communication-manager_INCLUDE_DIRS}
        ${log-framework-if_INCLUDE_DIRS}
        ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
        ${PROJ_ROOT}/../com/CEL/Component/_inc
        ${PROJ_ROOT}/../einc/common/inc
)


target_link_libraries(${PROJECT_NAME}
    PRIVATE
        MSG_LIB
        ${JSONCPP_LIB}
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
    ${PROJ_ROOT}/../../driveos/standard/drive-qnx/include/
)


# Include the proxy-skeleton directory which has been generated in the SWC-Cmake-List. They are needed
# for the included files in the src-file
target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${com-communication-manager_INCLUDE_DIRS}
        ${log-framework-if_INCLUDE_DIRS}
        ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
        # ${PROJ_ROOT}/../com/CEL/Component/_inc
        ${PROJ_ROOT}/../einc/common/inc
        ${CMAKE_CURRENT_LIST_DIR}/logger
        ${CMAKE_CURRENT_LIST_DIR}/hu
        ${CMAKE_CURRENT_LIST_DIR}/utils
        ${CMAKE_CURRENT_LIST_DIR}/server/ara_com
        ${CMAKE_CURRENT_LIST_DIR}/server/calibration
        ${CMAKE_CURRENT_LIST_DIR}/server/persist
        ${CMAKE_CURRENT_LIST_DIR}/msgHandler
        ${CMAKE_CURRENT_LIST_DIR}/3rd/jsoncpp/include
)

target_link_libraries(${VariantClient}
    PRIVATE
        ${com-communication-manager_LIBRARIES}
        ${log-framework-if_LIBRARIES}
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
        ${SOFTWARE_COMPONENT_NAME}_proxy_lib
)

target_include_directories(${VariantClient}
    PRIVATE
        ${com-communication-manager_INCLUDE_DIRS}
        ${log-framework-if_INCLUDE_DIRS}
        ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
        ${PROJ_ROOT}/../com/CEL/Component/_inc
)
# add_subdirectory(3rd/jsoncpp)
#install the binary
if(${PLATFORM_VAR} STREQUAL "J6E")
    set(LIBFS_INSTALL_ARM $ENV{DEPLOY_ASW_DIR}/bsw_arm64)
    file(COPY libfs/src/libfs.h DESTINATION /${LIBFS_INSTALL_ARM}/include/fs_include)
    file(COPY libfs/test/sample.cpp DESTINATION /${LIBFS_INSTALL_ARM}/sample/fs_sample)
    vrteb_strip_debug(TARGET_NAME fileStorage      INSTALL_STRIPPED_DIR /${INSTALL_PATH}/../../../../../target/deploy/asw/bsw_arm64/lib)
    vrteb_strip_debug(TARGET_NAME fileStorage      INSTALL_STRIPPED_DIR /${INSTALL_PATH}/../../../../../target/deploy/opt/app/lib)


    #provide x86 version of libfs for AS debug
    set(LIBFS_INSTALL_X86 $ENV{DEPLOY_ASW_DIR}/bsw_x86)
    file(COPY libfs/src/libfs.h DESTINATION /${LIBFS_INSTALL_X86}/include/fs_include)
    file(COPY libfs/test/sample.cpp DESTINATION /${LIBFS_INSTALL_X86}/sample/fs_sample)
    file(COPY libfs/x86/libfileStorage.so DESTINATION /${LIBFS_INSTALL_X86}/lib)

    vrteb_strip_debug(TARGET_NAME fileStorage INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/lib)

elseif(${PLATFORM_VAR} STREQUAL "J6M")
    set(LIBFS_INSTALL_ARM $ENV{DEPLOY_ASW_DIR}/bsw_arm64)
    file(COPY libfs/src/libfs.h DESTINATION /${LIBFS_INSTALL_ARM}/include/fs_include)
    file(COPY libfs/test/sample.cpp DESTINATION /${LIBFS_INSTALL_ARM}/sample/fs_sample)
    vrteb_strip_debug(TARGET_NAME fileStorage      INSTALL_STRIPPED_DIR /${INSTALL_PATH}/../../../../../target/deploy/asw/bsw_arm64/lib)
    vrteb_strip_debug(TARGET_NAME fileStorage      INSTALL_STRIPPED_DIR /${INSTALL_PATH}/../../../../../target/deploy/opt/app/lib)


    #provide x86 version of libfs for AS debug
    set(LIBFS_INSTALL_X86 $ENV{DEPLOY_ASW_DIR}/bsw_x86)
    file(COPY libfs/src/libfs.h DESTINATION /${LIBFS_INSTALL_X86}/include/fs_include)
    file(COPY libfs/test/sample.cpp DESTINATION /${LIBFS_INSTALL_X86}/sample/fs_sample)
    file(COPY libfs/x86/libfileStorage.so DESTINATION /${LIBFS_INSTALL_X86}/lib)

    vrteb_strip_debug(TARGET_NAME fileStorage INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/lib)
endif()

vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PREFIX_VAR}/opt/app/variantServer/bin)
vrteb_strip_debug(TARGET_NAME ${VariantClient} INSTALL_STRIPPED_DIR /${INSTALL_PREFIX_VAR}/opt/app/variantServer/bin)

if(("${CMAKE_SYSTEM_NAME}" MATCHES "Linux"))
    add_subdirectory(client/xcalib)
endif()
