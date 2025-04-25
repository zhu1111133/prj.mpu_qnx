cmake_minimum_required(VERSION 3.0.0)
set(PROJECT_NAME "hbmdecrypt")
if (CMAKE_SYSTEM_NAME STREQUAL "QNX")
  message("building for qnx")
  set(LIBHBMD_INSTALL_ARM $ENV{DEPLOY_ASW_DIR}/../asw_hbmdecrypt/bsw_arm64)
  file(COPY  $ENV{HR_TOP_DIR}/build_tools/Compiler/qnx800/target/qnx/usr/include/openssl/ DESTINATION /${LIBHBMD_INSTALL_ARM}/include/openssl)
  file(COPY  $ENV{HR_TOP_DIR}/build_tools/Compiler/qnx800/target/qnx/aarch64le/usr/lib/libcrypto.so DESTINATION /${LIBHBMD_INSTALL_ARM}/lib/openssl)
  file(COPY  $ENV{HR_TOP_DIR}/build_tools/Compiler/qnx800/target/qnx/aarch64le/usr/lib/libcrypto.so.3 DESTINATION /${LIBHBMD_INSTALL_ARM}/lib/openssl)
  link_directories(${LIBHBMD_INSTALL_ARM}/lib/openssl)
  set (PLATFORM_SPECIFIC_include_directories
      ${LIBHBMD_INSTALL_ARM}/include/
      )
else()
  message("building for linux")
  link_directories($ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/lib/aarch64-linux-gnu/)
  set (PLATFORM_SPECIFIC_include_directories
      $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/
      $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/
  )
endif()

set(SOURCES
    src/aes_gcm_decrypt.cpp
)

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
        ${PLATFORM_SPECIFIC_include_directories}
)

    #install the binary
if (CMAKE_SYSTEM_NAME STREQUAL "QNX")
    #set(LIBHBMD_INSTALL_ARM $ENV{DEPLOY_ASW_DIR}/../asw_hbmdecrypt/bsw_arm64)
    file(COPY inc/aes_gcm_decrypt.hpp DESTINATION /${LIBHBMD_INSTALL_ARM}/include/)
    file(COPY sameple/hbmdecrypt_sample.cpp DESTINATION /${LIBHBMD_INSTALL_ARM}/sample/)
    #file(COPY  $ENV{HR_TOP_DIR}/build_tools/Compiler/qnx800/target/qnx/usr/include/openssl/ DESTINATION /${LIBHBMD_INSTALL_ARM}/include/openssl)
    #file(COPY  $ENV{HR_TOP_DIR}/build_tools/Compiler/qnx800/target/qnx/aarch64le/usr/lib/libcrypto.so DESTINATION /${LIBHBMD_INSTALL_ARM}/lib/openssl)
    #file(COPY  $ENV{HR_TOP_DIR}/build_tools/Compiler/qnx800/target/qnx/aarch64le/usr/lib/libcrypto.so.3 DESTINATION /${LIBHBMD_INSTALL_ARM}/lib/openssl)
    vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR  /${INSTALL_PATH}/../../../../../target/deploy/asw_hbmdecrypt/bsw_arm64/lib)
    vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/lib)
else()
    set(LIBHBMD_INSTALL_ARM $ENV{DEPLOY_ASW_DIR}/../asw_hbmdecrypt/bsw_arm64)
    file(COPY inc/aes_gcm_decrypt.hpp DESTINATION /${LIBHBMD_INSTALL_ARM}/include/)
    file(COPY sameple/hbmdecrypt_sample.cpp DESTINATION /${LIBHBMD_INSTALL_ARM}/sample/)
    file(COPY  $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/openssl/ DESTINATION /${LIBHBMD_INSTALL_ARM}/include/openssl)
    file(COPY  $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/openssl/ DESTINATION /${LIBHBMD_INSTALL_ARM}/include/openssl)
    file(COPY  $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/lib/aarch64-linux-gnu/libcrypto.so DESTINATION /${LIBHBMD_INSTALL_ARM}/lib/openssl)
    file(COPY  $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/lib/aarch64-linux-gnu/libcrypto.so.3 DESTINATION /${LIBHBMD_INSTALL_ARM}/lib/openssl)
    vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR  /${INSTALL_PATH}/../../../../../target/deploy/asw_hbmdecrypt/bsw_arm64/lib)
    vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/lib)
endif()
    #add_subdirectory(sameple hbmdecrypt_testsample)
