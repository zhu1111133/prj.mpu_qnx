#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

############################################################
# Select AR variant
############################################################
if (${AR_VERSION} STREQUAL "R1810")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_AR_VERSION_R1810=1")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_AR_VERSION_R1911=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_AR_VERSION_R2011=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_AR_VERSION_R2111=0")
elseif (${AR_VERSION} STREQUAL "R1911")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_AR_VERSION_R1911=1")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_AR_VERSION_R1810=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_AR_VERSION_R2011=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_AR_VERSION_R2111=0")
elseif (${AR_VERSION} STREQUAL "R2011")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_AR_VERSION_R1911=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_AR_VERSION_R1810=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_AR_VERSION_R2011=1")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_AR_VERSION_R2111=0")
elseif (${AR_VERSION} STREQUAL "R2111")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_AR_VERSION_R1911=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_AR_VERSION_R1810=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_AR_VERSION_R2011=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_AR_VERSION_R2111=1")
else()
    message (FATAL_ERROR "error: AR version '${AR_VERSION}' not supported")
endif()

############################################################
# Select CONFIG variant
############################################################
if (${CONFIG_TYPE} STREQUAL "MANUAL")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_MANUAL=1")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_ECUCFG=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_FLATBUFFER=0")
elseif(${CONFIG_TYPE} STREQUAL "ECUCFG")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_MANUAL=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_ECUCFG=1")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_FLATBUFFER=0")
elseif(${CONFIG_TYPE} STREQUAL "FLATBUFFER")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_MANUAL=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_ECUCFG=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_FLATBUFFER=1")    
endif()

############################################################
# Select LOGGER variant
############################################################
if (${LOGGER_TYPE} STREQUAL "PRINTF")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_PRINTF=1")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_ARALOG=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_SLOGGER=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_LOG_STD_OUT_STREAM=0")
elseif (${LOGGER_TYPE} STREQUAL "ARALOG")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_PRINTF=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_ARALOG=1")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_SLOGGER=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_LOG_STD_OUT_STREAM=0")
elseif (${LOGGER_TYPE} STREQUAL "SLOGGER")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_PRINTF=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_ARALOG=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_SLOGGER=1")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_LOG_STD_OUT_STREAM=0")
elseif (${LOGGER_TYPE} STREQUAL "LOG_STD_OUT_STREAM")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_PRINTF=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_ARALOG=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_SLOGGER=0")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_LOGGER_TYPE_LOG_STD_OUT_STREAM=1")
endif()


# Find log-ecucfg-adaptor to get LOG ecucfgdsl location path
find_package(log-cfg-adaptor REQUIRED)
if(LOG_CFG_ADAPTOR_FOUND)
   message(STATUS "log-cfg-adaptor found")
else()
   message(FATAL_ERROR "log-cfg-adaptor not found")
endif()


include(test-helper.cmake)

# Workaround: Don't warn about unused parameters. This should not happen but is also not that important in the test code.
# TODO: Clean up later...
add_compile_options(-Wno-unused-parameter)

# Add subdirectory common, which enables usage of the com_test_common library with new mocks etc.
add_subdirectory(common)
add_subdirectory(test_support)
if(${BUILD_CT} MATCHES "TRUE")
    add_subdirectory(CT)
endif()

if(${OLD_QTs}  MATCHES "TRUE" OR ${QTs20}  MATCHES "TRUE" )
    add_subdirectory(VRTE_QT)
endif()

if(${BUILD_UT}  MATCHES "TRUE")
    add_subdirectory(VRTE_UT)
endif()

