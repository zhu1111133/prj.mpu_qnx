cmake_minimum_required(VERSION 3.13)

set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")
set(J6B_SDK_PATH ${ROOT_PROJECT_PATH}/chipcode/j6b_sdk)

# Common include directories (shared by all test targets)
set(FCH_INC_DIRS
    ../inc
    ${J6B_SDK_PATH}/out/debug-qnx-64/hbrootfs/include/
    ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/
    ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/
    ${J6B_SDK_PATH}/hbre/secure_storage/include/
    ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_crypto/include
    ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_engine/include
    ${J6B_SDK_PATH}/external/optee_client/public
    ${J6B_SDK_PATH}/hbre/libhb_crypto/include
)

set(_FCH_TEST_LIB_DIR "${J6B_SDK_PATH}/install/aarch64le/lib")

# .so files in install/aarch64le/lib are symlinks to real .so.1 ELF binaries.
set(FCH_LINK_LIBS
    hsm_crypto
    teec
    secure_storage
    alog
    hb_crypto
    crypto
)

# -----------------------------------------------------------------------
# Target 1: fch_cert_test — certificate verification test (binary DER input)
# -----------------------------------------------------------------------
add_executable(fch_cert_test
    ../src/fch_cert_verify.cpp
)

target_compile_definitions(fch_cert_test PRIVATE
    TEST_FCH_CERT_VERIFY
)

target_include_directories(fch_cert_test PRIVATE ${FCH_INC_DIRS})
target_link_directories(fch_cert_test PUBLIC ${_FCH_TEST_LIB_DIR})
target_link_libraries(fch_cert_test PRIVATE ${FCH_LINK_LIBS})

install(TARGETS fch_cert_test RUNTIME DESTINATION bin EXCLUDE_FROM_ALL)
install(TARGETS fch_cert_test DESTINATION /${INSTALL_PATH}/opt/app/secmanager/bin)
message(STATUS "FCH test executable configured: fch_cert_test")

# -----------------------------------------------------------------------
# Target 2: fch_api_test — prints NONCE, IV, and ECDH keypair
# -----------------------------------------------------------------------
add_executable(fch_api_test
    fch_api_test.cpp
    ../src/fch_nonce_iv.cpp
    ../src/fch_ecdh_keygen.cpp
    ../src/fch_uid.cpp
    ../src/fch_sensor_ecdh_pubkey.cpp
    ../src/fch_ssk.cpp
)

# Enable diagnostic key printing in the library functions
target_compile_definitions(fch_api_test PRIVATE
    BUILD_FCH_TEST
)

target_include_directories(fch_api_test PRIVATE ${FCH_INC_DIRS})
target_link_directories(fch_api_test PUBLIC ${_FCH_TEST_LIB_DIR})
target_link_libraries(fch_api_test PRIVATE ${FCH_LINK_LIBS})

install(TARGETS fch_api_test RUNTIME DESTINATION bin EXCLUDE_FROM_ALL)
# Install fch_api_test to /opt (same pattern as keyinject_app -> /opt/app/secmanager/bin)
install(TARGETS fch_api_test DESTINATION /${INSTALL_PATH}/opt/app/secmanager/bin)
message(STATUS "FCH test executable configured: fch_api_test")
