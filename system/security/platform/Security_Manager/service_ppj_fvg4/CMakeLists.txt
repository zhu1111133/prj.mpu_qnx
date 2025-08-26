cmake_minimum_required(VERSION 3.0.0)
set(BUILD_secmanager_client "disable")
set(SOFTWARE_COMPONENT_NAME "SecManagerComService")
set(INSTALL_PATH ".")
############################### Proxy / Skeleton Generation ###########################

if (CMAKE_SYSTEM_NAME STREQUAL "Linux")
    message(STATUS "Building for Linux")
    set(platform "linux")
    link_directories($ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/hobot/lib/aarch64-linux-gnu/ $ENV{OUTPUT_HBROOTFS_DIR}/usr/lib/ $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/lib/aarch64-linux-gnu/)
    set(PLATFORM_SPECIFIC_LIBS hsm_engine kcapi)
    set (   PLATFORM_SPECIFIC_include_directories
            $ENV{DEPLOY_ROOTFS_DEV_DIR}/usr/hobot/include/
            $ENV{DEPLOY_ROOTFS_DEV_DIR}/usr/hobot/include/aarch64-linux-gnu/
            $ENV{OUTPUT_HBROOTFS_DIR}/include/
            $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/
            $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/
    )
else()
    message(STATUS "Building for QNX")
    set(platform "qnx")
    file(COPY  $ENV{HR_TOP_DIR}/build_tools/Compiler/qnx800/target/qnx/aarch64le/usr/lib/libz.so DESTINATION $ENV{HR_TOP_DIR}/install/aarch64le/lib/)
    file(COPY  $ENV{HR_TOP_DIR}/build_tools/Compiler/qnx800/target/qnx/aarch64le/usr/lib/libz.so.2 DESTINATION $ENV{HR_TOP_DIR}/install/aarch64le/lib/)
    link_directories($ENV{HR_TOP_DIR}/install/aarch64le/lib/)
    set(PLATFORM_SPECIFIC_LIBS armce)
    set (   PLATFORM_SPECIFIC_include_directories
            $ENV{HR_TOP_DIR}/hbre/liblifecycle/include/
            $ENV{HR_TOP_DIR}/hbre/libautosense/include/
            $ENV{HR_TOP_DIR}/hbre/libefuse/include
            $ENV{HR_TOP_DIR}/hbre/libhb_crypto/include
            $ENV{HR_TOP_DIR}/hbre/openssl-engine/hsm_crypto/include
            $ENV{HR_TOP_DIR}/hbre/secure_storage/include
            $ENV{HR_TOP_DIR}/install/usr/include/
            $ENV{HR_TOP_DIR}/external/optee_client/public
        )
endif()
message("${RB_CFG_PATH} is: "${RB_CFG_PATH})
set(ARXML_FILES 
${RB_CFG_PATH}/interfaces/einc_interface.arxml
${RB_CFG_PATH}/j6b_single_machine/executable/sec_manager/SecManager_component.arxml
)

list(APPEND ARXML_FILES  $ENV{HR_TOP_DIR}/../../com/vrte_r2408/interfaces/SecManager_interface.arxml)

#generate C++ src files from ARXML files
include(vrteb_fs_cli)
set(PROXY_EINC_LIB einc_proxy_lib)
vrteb_generate_comapi(
	SERVICE com.bosch.wave3.einc.eincinterface
	OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
	PROXY_LIB ${PROXY_EINC_LIB}
	ARXML ${ARXML_FILES}
)
set(SKELETON_LIB ${SOFTWARE_COMPONENT_NAME}_skeleton_lib)
set(PROXY_SECM_LIB ${SOFTWARE_COMPONENT_NAME}_proxy_lib)
vrteb_generate_comapi(
    SERVICE com.bosch.wave3.sec_manager.secmanagerinterface
	OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
	PROXY_LIB ${PROXY_SECM_LIB}
	SKELETON_LIB ${SKELETON_LIB}
	ARXML ${ARXML_FILES}
)

set(EXE_APP_NAME "Exe_SecManager")
set(PROJECT_NAME ${EXE_APP_NAME})

set(Secmanager_Client "SecManagerClient/secmanager_client")

project(${PROJECT_NAME} VERSION 1.0.0)

set(SECM_SRC_FILES ${SECURITY_SERVICE_ROOT_DIR}/interfaces/src/Exe_SecManager.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/SecManagerService.cpp
    ${SECURITY_SERVICE_ROOT_DIR}/interfaces/src/SecManagerService/life_cycle_handle.cpp
    ${SECURITY_SERVICE_ROOT_DIR}/interfaces/src/SecManagerService/key_inject_handle.cpp
    ${SECURITY_SERVICE_ROOT_DIR}/interfaces/src/SecManagerService/secure_access_handle.cpp
    ${SECURITY_SERVICE_ROOT_DIR}/interfaces/src/SecManagerService/CalDgstClient.cpp
    ${SECURITY_SERVICE_ROOT_DIR}/interfaces/src/SecManagerService/get_signature_key_type_handle.cpp
    ${SECURITY_SERVICE_ROOT_DIR}/interfaces/src/SecManagerService/sec_einc_client.cpp
    ${SECURITY_SERVICE_ROOT_DIR}/interfaces/src/SecManagerService/persist_handle.cpp
    ${SECURITY_SERVICE_ROOT_DIR}/interfaces/src/log/SecMLog.cpp
    ${SECURITY_SERVICE_ROOT_DIR}/interfaces/src/SecManagerService/${platform}/CalDgstImpl_ArmCE.cpp
    ${SECURITY_SERVICE_ROOT_DIR}/interfaces/src/SecManagerService/${platform}/crypto_handle.cpp
    ${SECURITY_SERVICE_ROOT_DIR}/interfaces/src/SecManagerService/${platform}/rsa_signature_verify_handle.cpp
    ${SECURITY_SERVICE_ROOT_DIR}/interfaces/src/SecManagerService/securestorage_handle.cpp
)

add_executable(${PROJECT_NAME} ${SECM_SRC_FILES})

target_compile_options(${PROJECT_NAME} PUBLIC -Wall -Wextra -Wno-interference-size)
message(STATUS "COMPILE_OPTIONS_DEFAULT=${COMPILE_OPTIONS_DEFAULT}")
target_compile_definitions(${PROJECT_NAME} PRIVATE ${COMPILE_DEFINITIONS})
message(STATUS "COMPILE_OPTIONS_DEFAULT=${COMPILE_OPTIONS_DEFAULT}")
target_compile_options(${PROJECT_NAME} PRIVATE ${COMPILE_OPTIONS_DEFAULT})

if(${BUILD_secmanager_client} STREQUAL "enable")
add_executable(secmanager_client
    ${SECURITY_SERVICE_ROOT_DIR}/SecManagerClient/Exe_SecManagerClient.cpp
    ${SECURITY_SERVICE_ROOT_DIR}/SecManagerClient/SecManagerClient.cpp
    ${SECURITY_SERVICE_ROOT_DIR}/SecManagerClient/SecMLog.cpp
    ${SECURITY_SERVICE_ROOT_DIR}/interfaces/src/gp_client/gp_client.cpp
    ${SECURITY_SERVICE_ROOT_DIR}/interfaces/src/SecManagerService/sec_einc_client.cpp
    ${SECURITY_SERVICE_ROOT_DIR}/interfaces/src/SecManagerService/key_provision.cpp)
endif()

target_compile_definitions(${PROJECT_NAME} PRIVATE SUPPORT_CHIP_J6E)

### ARA::COM
find_package(com-communication-manager CONFIG REQUIRED)

### ARA::LOG
find_package(log-framework-if CONFIG REQUIRED)

### ARA::EXEC
find_package(exm-executionclient-lib CONFIG REQUIRED)

### ARA::PER
find_package(per-lib CONFIG REQUIRED)

target_link_libraries(${PROJECT_NAME}
    PUBLIC
    ${OTHER_LIBS}
    ${LOG_LIBRARIES}
    autosense
    lifecycle
    z
    hsm_crypto
    hb_crypto
    secure_storage
    alog
    crypto
    ssl
    teec
    efuse
    ${PLATFORM_SPECIFIC_LIBS}
    PRIVATE
    ${PROXY_EINC_LIB}
    ${SKELETON_LIB}
    ${PER_LIB_LIBRARIES}
    ${com-communication-manager_LIBRARIES}
)

# Include the proxy-skeleton directory which has been generated in the SWC-Cmake-List. They are needed
# for the included files in the src-file

target_include_directories(${PROJECT_NAME} 
    PUBLIC
        ${com-aap-communication-manager_INCLUDE_DIRS}
        ${ROOT_PROJECT_PATH}/autosar_adaptive/vrte_${platform}/prebuilds/aarch64/sdk/include/ar_21_11
        ${PLATFORM_SPECIFIC_include_directories}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${SECURITY_SERVICE_ROOT_DIR}/interfaces/inc/log
        ${SECURITY_SERVICE_ROOT_DIR}/interfaces/inc/SecManagerService
        ${SECURITY_SERVICE_ROOT_DIR}/interfaces/inc/SecManagerService/${platform}
        ${SECURITY_SERVICE_ROOT_DIR}/interfaces/inc/virtual
        ${SECURITY_SERVICE_ROOT_DIR}/interfaces/inc/
        ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
)


if(${BUILD_secmanager_client} STREQUAL "enable")
target_link_libraries(secmanager_client
    PUBLIC
    ${OTHER_LIBS}
    ${LOG_LIBRARIES}
    autosense
    lifecycle
    z
    hsm_crypto
    secure_storage
    alog
    crypto
    ssl
    teec
    PRIVATE
    ${PROXY_EINC_LIB}
    ${PROXY_SECM_LIB}
    ${com-communication-manager_LIBRARIES}
)
message("OUTPUT_HBROOTFS_DIR is: "$ENV{OUTPUT_HBROOTFS_DIR})
target_include_directories(secmanager_client
    PUBLIC
        ${com-aap-communication-manager_INCLUDE_DIRS}
        ${ROOT_PROJECT_PATH}/autosar_adaptive/vrte_${platform}/prebuilds/aarch64/sdk/include/ar_21_11
        ${PLATFORM_SPECIFIC_include_directories}
        $ENV{HR_TOP_DIR}/hbre/liblifecycle/include/
        $ENV{HR_TOP_DIR}/external/optee_client/public
    PRIVATE
        #${Boost_INCLUDE_DIRS}
        ${SECURITY_SERVICE_ROOT_DIR}/interfaces/inc/log
        ${SECURITY_SERVICE_ROOT_DIR}/interfaces/inc/SecManagerService
        ${SECURITY_SERVICE_ROOT_DIR}/interfaces/inc/
        ${SECURITY_SERVICE_ROOT_DIR}/interfaces/inc/virtual
        ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
)
endif()

#install the binary
vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/secm/bin)
if(${BUILD_secmanager_client} STREQUAL "enable")
    vrteb_strip_debug(TARGET_NAME secmanager_client INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/secm/bin)
endif()
