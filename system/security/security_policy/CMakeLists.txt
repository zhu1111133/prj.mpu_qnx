cmake_minimum_required(VERSION 3.12)
project(secpol_activation)

set(QNX_INSTALL_PATH "$ENV{HR_TOP_DIR}/install/etc/init.d")

# Resolve build variant from environment
set(BUILD_VARIANT "$ENV{RB_BUILD_TYPE}")
message(STATUS "Security policy - build variant: ${BUILD_VARIANT}")

if(BUILD_VARIANT STREQUAL "debug")
    set(SECPOL_SRC "${CMAKE_CURRENT_SOURCE_DIR}/enable_secpol_dev.sh")
    message(STATUS "Using dev secpol script")
else()
    set(SECPOL_SRC "${CMAKE_CURRENT_SOURCE_DIR}/enable_secpol_release.sh")
    message(STATUS "Using release secpol script (default)")
endif()

if(EXISTS "${SECPOL_SRC}")
    add_custom_target(
        copy_enable_secpol ALL
        COMMAND ${CMAKE_COMMAND} -E copy ${SECPOL_SRC} ${QNX_INSTALL_PATH}/enable_secpol.sh
        COMMENT "Copying ${SECPOL_SRC} as enable_secpol.sh to ${QNX_INSTALL_PATH}"
    )
else()
    message(WARNING "secpol script not found at ${SECPOL_SRC}, skipping")
endif()
