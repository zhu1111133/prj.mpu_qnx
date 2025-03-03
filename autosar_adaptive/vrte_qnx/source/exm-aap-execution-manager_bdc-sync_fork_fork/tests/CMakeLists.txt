

#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

# ###########################################################
# Select AR variant
# ###########################################################
if(${AR_VERSION} STREQUAL "R2111")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_AR_VERSION_R2111=1")
else()
    message(FATAL_ERROR "error: AR version '${AR_VERSION}' not supported")
endif()

# ###########################################################
# Select CONFIG variant
# ###########################################################
if(${CONFIG_TYPE} STREQUAL "MANUAL")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_MANUAL=1")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_FLATBUFFER=0")
elseif(${CONFIG_TYPE} STREQUAL "FLATBUFFER")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_MANUAL=0")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_FLATBUFFER=1")
endif()

# ###########################################################
# Select LOGGER variant
# ###########################################################
if(${LOGGER_TYPE} STREQUAL "PRINTF")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_PRINTF=1")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_ARALOG=0")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_SLOGGER=0")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_LOG_STD_OUT_STREAM=0")
elseif(${LOGGER_TYPE} STREQUAL "ARALOG")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_PRINTF=0")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_ARALOG=1")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_SLOGGER=0")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_LOG_STD_OUT_STREAM=0")
elseif(${LOGGER_TYPE} STREQUAL "SLOGGER")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_PRINTF=0")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_ARALOG=0")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_SLOGGER=1")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_LOG_STD_OUT_STREAM=0")
elseif(${LOGGER_TYPE} STREQUAL "LOG_STD_OUT_STREAM")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_PRINTF=0")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_ARALOG=0")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_SLOGGER=0")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_LOG_STD_OUT_STREAM=1")
endif()

# Find log-ecucfg-adaptor to get LOG ecucfgdsl location path
find_package(log-cfg-adaptor REQUIRED)

include(test-helper.cmake)

# Add subdirectory common, which enables usage of the com_test_common library with new mocks etc.
add_subdirectory(common)
add_subdirectory(test_support)

if(${BUILD_CT} MATCHES "TRUE")
    add_subdirectory(VRTE_CT)
endif()

if(${BUILD_BT} MATCHES "TRUE")
    add_subdirectory(VRTE_BT)
endif()

if(${BUILD_UT} MATCHES "TRUE")
    add_subdirectory(VRTE_UT)
endif()
