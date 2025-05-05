cmake_minimum_required(VERSION 3.16)
set(COMPONENT Security_UT)
set(GTEST googletest_baremetal/)
set(BUILD_TYPE $ENV{WAVE3_BUILD_TYPE})
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/ut/* -DSEC_UT_LOG")
add_definitions(-DGOOGLE_TEST)
add_definitions(-D__QNX__)
set(SECM_SRC_FILES  ${CMAKE_CURRENT_SOURCE_DIR}/../../src/ut_SecMlog.cpp    #must be the first one
        ${CMAKE_CURRENT_SOURCE_DIR}/../../src/ut_life_cycle.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../src/ut_einc_client.cpp
        #${CMAKE_CURRENT_SOURCE_DIR}/../../src/ut_sec_manager.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../src/ut_key_inject.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../src/qnx/ut_secure_access.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../src/qnx/ut_secure_update.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../src/ut_persist_handle.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../src/qnx/ut_crypto_handle.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../src/qnx/ut_CalDgstImpl_ArmCE.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../src/qnx/ut_CalDgstImpl_openssl.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../src/ut_get_signature_key_type.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock/ara/log/logger.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock/ara/core/abort.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock/ara/per/key_value_storage.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock/com/bosch/wave3/einc/eincinterface_proxy.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock/openssl/openssl_mock.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock/horizon/src/hb_lifecycle.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock/horizon/src/hb_autosense.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock/horizon/src/hb_efuse.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock/horizon/src/kcapi.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock/horizon/src/crc32.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock/horizon/src/hb_st_key_manager.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock/horizon/src/hb_crypto.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock/horizon/src/hsm_crypto_interface.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock/horizon/src/sha256.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock/c++/fstream
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/src/SecManagerService/life_cycle_handle.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/src/SecManagerService/sec_einc_client.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/src/SecManagerService/secure_access_handle.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/src/SecManagerService/key_inject_handle.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/src/SecManagerService/get_signature_key_type_handle.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/src/SecManagerService/persist_handle.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/src/SecManagerService/CalDgstClient.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/src/log/SecMLog.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/src/SecManagerService/securestorage_handle.cpp
        # ${CMAKE_CURRENT_SOURCE_DIR}/../../../service_zeekr/SecManagerService.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/src/SecManagerService/qnx/CalDgstImpl_Openssl.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/src/SecManagerService/qnx/CalDgstImpl_ArmCE.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/src/SecManagerService/qnx/crypto_handle.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/src/SecManagerService/qnx/rsa_signature_verify_handle.cpp
        # ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/src/gp_client/gp_client.cpp
        # ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/src/SecManagerService/key_provision.cpp
)

add_executable(${COMPONENT} ${SECM_SRC_FILES})

target_compile_definitions(${COMPONENT} PRIVATE HOST_UT SUPPORT_CHIP_J6E)

target_link_libraries(${COMPONENT}
                      gtest
                      gmock
                      gtest_main
                      pthread
)

include_directories(
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock/c++
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock/SecManagerComService
        ${CMAKE_CURRENT_SOURCE_DIR}/../../
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/inc/SecManagerService
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/inc/log
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/inc/virtual
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mock/horizon/inc
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../service_zeekr
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/inc/SecManagerService/qnx
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../interfaces/inc
        )
install(TARGETS ${COMPONENT}
        RUNTIME DESTINATION ${UT_DIR}/Security_UT/)

install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        DESTINATION ${UT_DIR}/
        FILES_MATCHING
        PATTERN "*.csmes"
       )
