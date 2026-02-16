# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.12)

project(SecurityFirewall_Cfg)

# Get customer variant from environment variable
set(CUSTOMER_VARIANT "$ENV{RB_CUSTOMER_NAME}")
if(NOT DEFINED CUSTOMER_VARIANT OR CUSTOMER_VARIANT STREQUAL "")
    set(CUSTOMER_VARIANT "ppj_fvg4")  # Default to ppj_fvg4
endif()

#setting QNX install path for firewall activation file
set(QNX_INSTALL_PATH "$ENV{HR_TOP_DIR}/install/etc/init.d")
set(FIREWALL_ACTIVATION_FILE "${CMAKE_CURRENT_SOURCE_DIR}/firewall.sh")

message(STATUS "Security firewall config for QNX - Customer: ${CUSTOMER_VARIANT}")

# Determine which firewall configuration to use based on customer
if(CUSTOMER_VARIANT STREQUAL "ppj_fvg4")
    # ppj_fvg4 uses platform firewall configuration
    message(STATUS "Using platform firewall configuration for ${CUSTOMER_VARIANT}")
    add_subdirectory(platform)
elseif(CUSTOMER_VARIANT STREQUAL "cpj_nissan")
    # Check if customer-specific firewall exists
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/customer/cpj_nissan/CMakeLists.txt")
        message(STATUS "Using customer-specific firewall configuration for ${CUSTOMER_VARIANT}")
        add_subdirectory(customer/cpj_nissan)
    else()
        message(STATUS "Customer firewall not found for ${CUSTOMER_VARIANT}, using platform firewall")
        add_subdirectory(platform)
    endif()
elseif(CUSTOMER_VARIANT STREQUAL "cpj_msil")
    # Check if customer-specific firewall exists
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/customer/cpj_msil/CMakeLists.txt")
        message(STATUS "Using customer-specific firewall configuration for ${CUSTOMER_VARIANT}")
        add_subdirectory(customer/cpj_msil)
    else()
        message(STATUS "Customer firewall not found for ${CUSTOMER_VARIANT}, using platform firewall")
        add_subdirectory(platform)
    endif()
elseif(CUSTOMER_VARIANT STREQUAL "cpj_isuzu")
    # Check if customer-specific firewall exists
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/customer/cpj_isuzu/CMakeLists.txt")
        message(STATUS "Using customer-specific firewall configuration for ${CUSTOMER_VARIANT}")
        add_subdirectory(customer/cpj_isuzu)
    else()
        message(STATUS "Customer firewall not found for ${CUSTOMER_VARIANT}, using platform firewall")
        add_subdirectory(platform)
    endif()
elseif(CUSTOMER_VARIANT STREQUAL "cpj_byd")
    # Check if customer-specific firewall exists
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/customer/cpj_byd/CMakeLists.txt")
        message(STATUS "Using customer-specific firewall configuration for ${CUSTOMER_VARIANT}")
        add_subdirectory(customer/cpj_byd)
    else()
        message(STATUS "Customer firewall not found for ${CUSTOMER_VARIANT}, using platform firewall")
        add_subdirectory(platform)
    endif()
elseif(CUSTOMER_VARIANT STREQUAL "cpj_ghac")
    # Check if customer-specific firewall exists
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/customer/cpj_ghac/CMakeLists.txt")
        message(STATUS "Using customer-specific firewall configuration for ${CUSTOMER_VARIANT}")
        add_subdirectory(customer/cpj_ghac)
    else()
        message(STATUS "Customer firewall not found for ${CUSTOMER_VARIANT}, using platform firewall")
        add_subdirectory(platform)
    endif()
elseif(CUSTOMER_VARIANT STREQUAL "cpj_gwm")
    # Check if customer-specific firewall exists
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/customer/cpj_gwm/CMakeLists.txt")
        message(STATUS "Using customer-specific firewall configuration for ${CUSTOMER_VARIANT}")
        add_subdirectory(customer/cpj_gwm)
    else()
        message(STATUS "Customer firewall not found for ${CUSTOMER_VARIANT}, using platform firewall")
        add_subdirectory(platform)
    endif()
elseif(CUSTOMER_VARIANT STREQUAL "cpj_jetour")
    # Check if customer-specific firewall exists
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/customer/cpj_jetour/CMakeLists.txt")
        message(STATUS "Using customer-specific firewall configuration for ${CUSTOMER_VARIANT}")
        add_subdirectory(customer/cpj_jetour)
    else()
        message(STATUS "Customer firewall not found for ${CUSTOMER_VARIANT}, using platform firewall")
        add_subdirectory(platform)
    endif()
elseif(CUSTOMER_VARIANT STREQUAL "cpj_chery")
    # Check if customer-specific firewall exists
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/customer/cpj_chery/CMakeLists.txt")
        message(STATUS "Using customer-specific firewall configuration for ${CUSTOMER_VARIANT}")
        add_subdirectory(customer/cpj_chery)
    else()
        message(STATUS "Customer firewall not found for ${CUSTOMER_VARIANT}, using platform firewall")
        add_subdirectory(platform)
    endif()    
else()
    # Generic customer handling
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/customer/${CUSTOMER_VARIANT}/CMakeLists.txt")
        message(STATUS "Using customer-specific firewall configuration for ${CUSTOMER_VARIANT}")
        add_subdirectory(customer/${CUSTOMER_VARIANT})
    else()
        message(STATUS "Customer firewall not found for ${CUSTOMER_VARIANT}, using platform firewall")
        add_subdirectory(platform)
    endif()
endif()

add_custom_target(
    copy_firewall_activation_shell ALL
    COMMAND ${CMAKE_COMMAND} -E copy ${FIREWALL_ACTIVATION_FILE} ${QNX_INSTALL_PATH}/firewall.sh
    COMMENT "Copying firewall.sh to ${QNX_INSTALL_PATH}/firewall.sh"
)
