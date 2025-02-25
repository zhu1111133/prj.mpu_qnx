cmake_minimum_required(VERSION 3.0.0)

set(PROJECT_NAME "hbmdecrypt")

set(SOURCES
    src/aes_gcm_decrypt.cpp
)

link_directories($ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/lib/aarch64-linux-gnu/)

add_library(${PROJECT_NAME} SHARED ${SOURCES})
target_compile_options(${PROJECT_NAME} PUBLIC -Wall -Wextra -Werror -Wno-interference-size  -Wno-conversion)
target_link_libraries(${PROJECT_NAME}
    PUBLIC
    crypto
    PRIVATE
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        inc
        $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/
        $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/
)

    #install the binary
    set(LIBHBMD_INSTALL_ARM $ENV{DEPLOY_ASW_DIR}/../asw_hbmdecrypt/bsw_arm64)
    file(COPY inc/aes_gcm_decrypt.hpp DESTINATION /${LIBHBMD_INSTALL_ARM}/include/)
    file(COPY sameple/hbmdecrypt_sample.cpp DESTINATION /${LIBHBMD_INSTALL_ARM}/sample/)
    file(COPY  $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/openssl/ DESTINATION /${LIBHBMD_INSTALL_ARM}/include/openssl)
    file(COPY  $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/openssl/ DESTINATION /${LIBHBMD_INSTALL_ARM}/include/openssl)
    file(COPY  $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/lib/aarch64-linux-gnu/libcrypto.so DESTINATION /${LIBHBMD_INSTALL_ARM}/lib/openssl)
    file(COPY  $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/lib/aarch64-linux-gnu/libcrypto.so.3 DESTINATION /${LIBHBMD_INSTALL_ARM}/lib/openssl)
    vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR  /${INSTALL_PATH}/../../../../../target/deploy/asw_hbmdecrypt/bsw_arm64/lib)
    vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/lib)

    # add_subdirectory(sameple hbmdecrypt_testsample)
