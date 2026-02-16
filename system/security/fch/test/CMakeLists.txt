cmake_minimum_required(VERSION 3.13)

set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")
set(J6B_SDK_PATH ${ROOT_PROJECT_PATH}/chipcode/j6b_sdk)

# Build test executable
add_executable(fch_test
    ../src/fch_cert_verify.cpp
)

# Enable test mode
target_compile_definitions(fch_test PRIVATE 
    TEST_FCH_CERT_VERIFY
    USE_HSM_VERIFICATION
)

# Include directories
target_include_directories(fch_test PRIVATE
    ../inc
    ${J6B_SDK_PATH}/out/debug-qnx-64/hbrootfs/include/
    ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/
    ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/
    ${J6B_SDK_PATH}/hbre/secure_storage/include/
    ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_crypto/include
    ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_engine/include
    ${J6B_SDK_PATH}/external/optee_client/public
)

# Link directories
target_link_directories(fch_test PUBLIC ${J6B_SDK_PATH}/install/aarch64le/lib)

# Link libraries
target_link_libraries(fch_test PRIVATE
    hsm_crypto
    teec
    secure_storage
    alog
    crypto
)

# Install executable
install(
    TARGETS fch_test
    RUNTIME DESTINATION bin
)

message(STATUS "FCH test executable configured: fch_test")
