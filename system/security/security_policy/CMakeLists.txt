cmake_minimum_required(VERSION 3.12)
project(secpolgen_activation)

set(QNX_INSTALL_PATH "$ENV{HR_TOP_DIR}/install/etc/init.d")

# Resolve build variant from environment
set(BUILD_VARIANT "$ENV{RB_BUILD_TYPE}")
message(STATUS "Security policy - build variant: ${BUILD_VARIANT}")

if(BUILD_VARIANT STREQUAL "debug")
    set(SECPOL_SRC "${CMAKE_CURRENT_SOURCE_DIR}/enable_secpolgen_dev.sh")
    message(STATUS "Using dev secpol script")
else()
    set(SECPOL_SRC "${CMAKE_CURRENT_SOURCE_DIR}/enable_secpolgen_release.sh")
    message(STATUS "Using release secpol script (default)")
endif()

if(EXISTS "${SECPOL_SRC}")
    add_custom_target(
        copy_enable_secpolgen ALL
        COMMAND ${CMAKE_COMMAND} -E copy ${SECPOL_SRC} ${QNX_INSTALL_PATH}/enable_secpolgen.sh
        COMMENT "Copying ${SECPOL_SRC} as enable_secpolgen.sh to ${QNX_INSTALL_PATH}"
    )
else()
    message(WARNING "secpol script not found at ${SECPOL_SRC}, skipping")
endif()
