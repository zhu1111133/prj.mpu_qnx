cmake_minimum_required(VERSION 3.0.0)
set(BUILD_secmanager_client "enable")
set(SOFTWARE_COMPONENT_NAME "SecManagerComService")
set(INSTALL_PATH ".")
############################### Proxy / Skeleton Generation ###########################

set(ARXML_FILES 
${RB_CFG_PATH}/interfaces/einc_interface.arxml
${RB_CFG_PATH}/j6e_single_machine/executable/sec_manager/SecManager_component.arxml
)

if("${CUSTOMER_VARIANT}" STREQUAL "zeekr_qnx")
    list(APPEND ARXML_FILES  ${RB_CFG_PATH}/j6e_single_machine/specific_interfaces/SecManager_interface.arxml)
else()
    list(APPEND ARXML_FILES  ${RB_CFG_PATH}/j6e_single_machine/interfaces/SecManager_interface.arxml)
endif()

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

link_directories($ENV{HR_TOP_DIR}/install/aarch64le/lib/ $ENV{HR_TOP_DIR}/build_tools/Compiler/qnx800/target/qnx/aarch64le/usr/lib/)


add_executable(${PROJECT_NAME} exe/Exe_SecManager.cpp
                               component/src/SecManagerService/SecManagerService.cpp
                               component/src/SecManagerService/life_cycle_handle.cpp
                               component/src/SecManagerService/key_inject_handle.cpp
                               component/src/SecManagerService/crypto_handle.cpp
                               component/src/SecManagerService/secure_access_handle.cpp
                               component/src/SecManagerService/CalDgstClient.cpp
                            #    component/src/SecManagerService/CalDgstImpl_Openssl.cpp
                               component/src/SecManagerService/get_signature_key_type_handle.cpp
                               component/src/SecManagerService/rsa_signature_verify_handle.cpp
                               component/src/SecManagerService/sec_einc_client.cpp
                               component/src/SecManagerService/persist_handle.cpp
                               common/src/SecMLog.cpp
                               component/src/SecManagerService/securestorage_handle.cpp
                               component/src/SecManagerService/CalDgstImpl_ArmCE.cpp
                               )

target_compile_options(${PROJECT_NAME} PUBLIC -Wall -Wextra -Wno-interference-size)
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
if("${CUSTOMER_VARIANT}" STREQUAL "zeekr_qnx")
    target_compile_definitions(${PROJECT_NAME} PRIVATE ZEEKR_EXTEND)
endif()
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
    armce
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
        $ENV{HR_TOP_DIR}/hbre/liblifecycle/include/
        $ENV{HR_TOP_DIR}/hbre/libautosense/include/
        $ENV{HR_TOP_DIR}/hbre/libefuse/include
        $ENV{HR_TOP_DIR}/hbre/libhb_crypto/include
        $ENV{HR_TOP_DIR}/hbre/openssl-engine/hsm_crypto/include
        $ENV{HR_TOP_DIR}/hbre/secure_storage/include
        $ENV{HR_TOP_DIR}/install/usr/include/
        # $ENV{HR_TOP_DIR}/build_tools/Compiler/qnx800/target/qnx/usr/include/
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
    hsm_crypto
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
    if(${BUILD_secmanager_client} STREQUAL "enable")
        vrteb_strip_debug(TARGET_NAME secmanager_client INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/secm/bin)
    endif()
