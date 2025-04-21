cmake_minimum_required(VERSION 3.0.0)
set(BUILD_secmanager_client "enable")
set(SOFTWARE_COMPONENT_NAME "SecManagerComService")
set(INSTALL_PATH ".")
############################### Proxy / Skeleton Generation ###########################

set(ARXML_FILES 
${ROOT_PROJECT_PATH}/com/vrte/interfaces/SecManager_interface.arxml
${ROOT_PROJECT_PATH}/com/vrte/interfaces/einc_interface.arxml
${RB_CFG_PATH}/j6e_single_machine/executable/sec_manager/SecManager_component.arxml
)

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

link_directories($ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/hobot/lib/aarch64-linux-gnu/ $ENV{OUTPUT_HBROOTFS_DIR}/usr/lib/ $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/lib/aarch64-linux-gnu/)

add_executable(${PROJECT_NAME} exe/Exe_SecManager.cpp
                               component/src/SecManagerService/SecManagerService.cpp
                               component/src/SecManagerService/life_cycle_handle.cpp
                               component/src/SecManagerService/key_inject_handle.cpp
                               component/src/SecManagerService/crypto_handle.cpp
                               component/src/SecManagerService/secure_access_handle.cpp
                               component/src/SecManagerService/CalDgstClient.cpp
                               component/src/SecManagerService/CalDgstImpl_ArmCE.cpp
                               component/src/SecManagerService/get_signature_key_type_handle.cpp
                               component/src/SecManagerService/rsa_signature_verify_handle.cpp
                               component/src/SecManagerService/sec_einc_client.cpp
                               component/src/SecManagerService/persist_handle.cpp
                               component/src/SecManagerService/securestorage_handle.cpp
                               common/src/SecMLog.cpp)

target_compile_options(${PROJECT_NAME} PUBLIC -Wall -Wextra -Werror -Wno-interference-size)
message(STATUS "COMPILE_OPTIONS_DEFAULT=${COMPILE_OPTIONS_DEFAULT}")
target_compile_definitions(${PROJECT_NAME} PRIVATE ${COMPILE_DEFINITIONS})
message(STATUS "COMPILE_OPTIONS_DEFAULT=${COMPILE_OPTIONS_DEFAULT}")
target_compile_options(${PROJECT_NAME} PRIVATE ${COMPILE_OPTIONS_DEFAULT})

if(${BUILD_secmanager_client} STREQUAL "enable")
add_executable(secmanager_client
    SecManagerClient/Exe_SecManagerClient.cpp
    SecManagerClient/SecManagerClient.cpp)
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
    hsm_engine
    hsm_crypto
    hb_crypto
    secure_storage
    alog
    crypto
    ssl
    teec
    kcapi
    efuse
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
        ${ROOT_PROJECT_PATH}/autosar_adaptive/vrte_linux/prebuilds/aarch64/sdk/include/ar_21_11
        $ENV{DEPLOY_ROOTFS_DEV_DIR}/usr/hobot/include/
        $ENV{DEPLOY_ROOTFS_DEV_DIR}/usr/hobot/include/aarch64-linux-gnu/
        $ENV{OUTPUT_HBROOTFS_DIR}/include/
        $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/
        $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/common/inc
        ${CMAKE_CURRENT_SOURCE_DIR}/component/inc/SecManagerService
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
    hsm_engine
    hsm_crypto
    hb_crypto
    secure_storage
    alog
    crypto
    ssl
    teec
    PRIVATE
    ${PROXY_SECM_LIB}
    ${com-communication-manager_LIBRARIES}
)

target_include_directories(secmanager_client
    PUBLIC
        ${com-aap-communication-manager_INCLUDE_DIRS}
        ${ROOT_PROJECT_PATH}/autosar_adaptive/vrte_linux/prebuilds/aarch64/sdk/include/ar_21_11
        $ENV{OUTPUT_HBROOTFS_DIR}/include/
        $ENV{DEPLOY_ROOTFS_DEV_DIR}/usr/hobot/include/
        $ENV{DEPLOY_ROOTFS_DEV_DIR}/usr/hobot/include/aarch64-linux-gnu/
        $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/
        $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/
    PRIVATE
        #${Boost_INCLUDE_DIRS}
        ${CMAKE_CURRENT_SOURCE_DIR}/common/inc
        ${CMAKE_CURRENT_SOURCE_DIR}/component/inc
        ${CMAKE_CURRENT_SOURCE_DIR}/component/inc/SecManagerService
        ${CMAKE_CURRENT_SOURCE_DIR}/SecManagerClient
        ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
)
endif()

#install the binary
    vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/secm/bin)
    vrteb_strip_debug(TARGET_NAME secmanager_client INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/secm/bin)