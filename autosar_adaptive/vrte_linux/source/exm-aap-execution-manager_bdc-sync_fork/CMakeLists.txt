# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2016 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

cmake_minimum_required(VERSION 3.0)

project(exm CXX C)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

# set(CMAKE_VERBOSE_MAKEFILE ON)

# Set ExM version
set(EXM_AAP_EXECUTION_MANAGER_MAJOR_VERSION 19)
set(EXM_AAP_EXECUTION_MANAGER_MINOR_VERSION 07)
set(EXM_AAP_EXECUTION_MANAGER_VERSION ${EXM_AAP_EXECUTION_MANAGER_MAJOR_VERSION}.${EXM_AAP_EXECUTION_MANAGER_MINOR_VERSION})

# setting UCM trigger flag
option(UCM_TRIGGER "ucm trigger to reload exm configuration (set by default to ON); EXM_noteData.ecucfg " OFF)

if(UCM_TRIGGER)
    message(STATUS "UCM_TRIGGER: " ${UCM_TRIGGER})
    add_compile_definitions(__UCM_TRIGGER__=${UCM_TRIGGER})
endif()

# Replace VRTEB standard compiler options (-Wconversion, -Wpedantic)
# TODO: Comply to VRTEB compiler options -> WI: 452509 [ExM] Introduction for VRTEB build - fix -Wconversion, -Wpedantic warnings
string(REPLACE "-Wconversion " "" CUSTOM_CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
set(CMAKE_CXX_FLAGS ${CUSTOM_CMAKE_CXX_FLAGS} CACHE STRING "" FORCE)
string(REPLACE "-Wpedantic " "" CUSTOM_CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
set(CMAKE_CXX_FLAGS ${CUSTOM_CMAKE_CXX_FLAGS} CACHE STRING "" FORCE)

if("${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
    message(SEND_ERROR "In-source builds are not allowed.")
endif()

message(STATUS "CMAKE_TOOLCHAIN_FILE = ${CMAKE_TOOLCHAIN_FILE}")

# if (NOT DEFINED TESTING)
# set (TESTING 0)
# message (STATUS "Setting default to TESTING: ${TESTING}")
# endif()
if(NOT DEFINED COVERAGE)
    set(COVERAGE 0)
    message(STATUS "Setting default to COVERAGE: ${COVERAGE}")
endif()

if(${CMAKE_SYSTEM_NAME} MATCHES "QNX")
    set(TARGET "QNX")
    message(STATUS "Setting default to TARGET: ${TARGET}")
elseif(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
    set(TARGET "Linux")
    message(STATUS "Setting default to TARGET: ${TARGET}")
endif()

if(NOT DEFINED CMAKE_EXPORT_COMPILE_COMMANDS)
    set(CMAKE_EXPORT_COMPILE_COMMANDS 1)
    message(STATUS "Setting default to CMAKE_EXPORT_COMPILE_COMMANDS: ${CMAKE_EXPORT_COMPILE_COMMANDS}")
endif()

if(NOT DEFINED OPT_LEVEL)
    set(OPT_LEVEL "")
    message(STATUS "Setting default to opt_level: ${OPT_LEVEL}")
endif()

if(NOT "${DEBUG_LEVEL}" STREQUAL "")
    message(STATUS "setting DEBUG_LEVEL to " ${DEBUG_LEVEL})
    add_definitions(-DDEBUG_LEVEL=${DEBUG_LEVEL} -D_DEBUG)
endif()

if(NOT DEFINED EXM_BUILD_SCOPE)
    set(EXM_BUILD_SCOPE "ALL")
    message(STATUS "Setting default exm build scope: ${EXM_BUILD_SCOPE}")
endif()

if(NOT DEFINED LOGGER_TYPE)
    set(LOGGER_TYPE "ARALOG")
    message(STATUS "Setting default logger: ${LOGGER_TYPE}")
endif()

if(NOT DEFINED CONFIG_TYPE)
    set(CONFIG_TYPE "FLATBUFFER")
    message(STATUS "Setting default config type: ${CONFIG_TYPE}")
endif()

# for Infrastructure compatibility, the "ARA_VERSION" was introduced, with values lile:
# ar-XX-XX : e.g. ar-19-11, ar-20-11, ar-21-11, etc.
# The EXM repository uses internally other flag "AR_VERSION", which reflects the AUTOSAR version
# also in name of directories, files and paths.
# RXXXX : e.g. R1810, R1911, R2011, R2111, etc.
if(NOT DEFINED ARA_VERSION)
    set(ARA_VERSION "ar-21-11")
endif()

if(${ARA_VERSION} STREQUAL "ar-21-11")
    set(AR_VERSION "R2111")
elseif(${ARA_VERSION} STREQUAL "ar-20-11")
    set(AR_VERSION "R2011")
elseif(${ARA_VERSION} STREQUAL "ar-19-11")
    set(AR_VERSION "R1911")
endif()

message(STATUS "setting default ARA_VERSION version: ${ARA_VERSION}")
message(STATUS "setting default AR_VERSION version: ${AR_VERSION}")

# ###########################################################
# Select CONFIG variant
# ###########################################################
if(${CONFIG_TYPE} STREQUAL "MANUAL")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_MANUAL=1")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_ECUCFG=0")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_FLATBUFFER=0")
elseif(${CONFIG_TYPE} STREQUAL "ECUCFG")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_MANUAL=0")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_ECUCFG=1")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_FLATBUFFER=0")
elseif(${CONFIG_TYPE} STREQUAL "FLATBUFFER")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_MANUAL=0")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_ECUCFG=0")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DEXM_CONFIG_TYPE_FLATBUFFER=1")
endif()

message(STATUS "call exm cmake config files")
message(STATUS "CMAKE_SOURCE_DIR: ${CMAKE_SOURCE_DIR}")
message(STATUS "PROJECT_BINARY_DIR: ${PROJECT_BINARY_DIR}")

# Custom targets for building stateclient and execution client using conan recipes (conanfile-exm-stateclient.py, conanfile-exm-executionclient.py)
if(${EXM_BUILD_SCOPE} STREQUAL "stateclient" OR ${EXM_BUILD_SCOPE} STREQUAL "ALL")
    add_custom_target(exm_state_client)
    add_dependencies(exm_state_client ExMConfig_Legacy state_client state_client_shared ara_exec_state_client ara_exec_state_client_shared)
endif()

if(${EXM_BUILD_SCOPE} STREQUAL "executionclient" OR ${EXM_BUILD_SCOPE} STREQUAL "ALL")
    add_custom_target(exm_execution_client)
    add_dependencies(exm_execution_client ara_exec_execution_client ara_exec_execution_client_shared exclt log thclt utils)
endif()

if(${EXM_BUILD_SCOPE} STREQUAL "ALL" OR ${EXM_BUILD_SCOPE} STREQUAL "stateclient")
    # process the cmake find_package template files
    configure_file(${CMAKE_SOURCE_DIR}/cmake/exm-stateclient-libConfig.cmake.in ${PROJECT_BINARY_DIR}/find_package/exm-stateclient-libConfig.cmake @ONLY)
    configure_file(${CMAKE_SOURCE_DIR}/cmake/exm-stateclient-libConfigVersion.cmake.in ${PROJECT_BINARY_DIR}/find_package/exm-stateclient-libConfigVersion.cmake @ONLY)

    # install the cmake find_package template files
    install(FILES ${PROJECT_BINARY_DIR}/find_package/exm-stateclient-libConfig.cmake DESTINATION lib/cmake/exm-stateclient-lib COMPONENT dev)
    install(FILES ${PROJECT_BINARY_DIR}/find_package/exm-stateclient-libConfigVersion.cmake DESTINATION lib/cmake/exm-stateclient-lib COMPONENT dev)
    install(FILES ${PROJECT_BINARY_DIR}/find_package/exm-stateclient-libConfig.cmake DESTINATION lib/cmake/exm-stateclient-lib COMPONENT exm_state_client)
    install(FILES ${PROJECT_BINARY_DIR}/find_package/exm-stateclient-libConfigVersion.cmake DESTINATION lib/cmake/exm-stateclient-lib COMPONENT exm_state_client)
endif()

if(${EXM_BUILD_SCOPE} STREQUAL "ALL" OR ${EXM_BUILD_SCOPE} STREQUAL "executionclient")
    # process the cmake find_package template files
    configure_file(${CMAKE_SOURCE_DIR}/cmake/exm-executionclient-libConfig.cmake.in ${PROJECT_BINARY_DIR}/find_package/exm-executionclient-libConfig.cmake @ONLY)
    configure_file(${CMAKE_SOURCE_DIR}/cmake/exm-executionclient-libConfigVersion.cmake.in ${PROJECT_BINARY_DIR}/find_package/exm-executionclient-libConfigVersion.cmake @ONLY)

    # install the cmake find_package template files
    install(FILES ${PROJECT_BINARY_DIR}/find_package/exm-executionclient-libConfig.cmake DESTINATION lib/cmake/exm-executionclient-lib COMPONENT dev)
    install(FILES ${PROJECT_BINARY_DIR}/find_package/exm-executionclient-libConfigVersion.cmake DESTINATION lib/cmake/exm-executionclient-lib COMPONENT dev)
    install(FILES ${PROJECT_BINARY_DIR}/find_package/exm-executionclient-libConfig.cmake DESTINATION lib/cmake/exm-executionclient-lib COMPONENT exm_execution_client)
    install(FILES ${PROJECT_BINARY_DIR}/find_package/exm-executionclient-libConfigVersion.cmake DESTINATION lib/cmake/exm-executionclient-lib COMPONENT exm_execution_client)
endif()

if(${EXM_BUILD_SCOPE} STREQUAL "ALL" OR ${EXM_BUILD_SCOPE} STREQUAL "processstateclient")
    # process the cmake find_package template files
    configure_file(${CMAKE_SOURCE_DIR}/cmake/exm-processstate-client-libConfig.cmake.in ${PROJECT_BINARY_DIR}/find_package/exm-processstate-client-libConfig.cmake @ONLY)
    configure_file(${CMAKE_SOURCE_DIR}/cmake/exm-processstate-client-libConfigVersion.cmake.in ${PROJECT_BINARY_DIR}/find_package/exm-processstate-client-libConfigVersion.cmake @ONLY)

    # install the cmake find_package template files
    install(FILES ${PROJECT_BINARY_DIR}/find_package/exm-processstate-client-libConfig.cmake DESTINATION lib/cmake/exm-processstate-client-lib COMPONENT dev)
    install(FILES ${PROJECT_BINARY_DIR}/find_package/exm-processstate-client-libConfigVersion.cmake DESTINATION lib/cmake/exm-processstate-client-lib COMPONENT dev)
    install(FILES ${PROJECT_BINARY_DIR}/find_package/exm-processstate-client-libConfig.cmake DESTINATION lib/cmake/exm-processstate-client-lib COMPONENT exm_processstate_client)
    install(FILES ${PROJECT_BINARY_DIR}/find_package/exm-processstate-client-libConfigVersion.cmake DESTINATION lib/cmake/exm-processstate-client-lib COMPONENT exm_processstate_client)
endif()

# ###########################################################
# ####          COMPILER OPTIONS                        #####
# ###########################################################

# Removing -DARA_NO_EXCEPTIONS, -Wshadow - testing core-types warnings presence.
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wold-style-cast -Wuseless-cast -Wextra -fexceptions -fno-rtti")

if("${TARGET}" STREQUAL "QNX")
    # Defect 404312: remove -stdlib=libstdc++ when aralog removes its dependency to libstdc++
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -D_QNX_SOURCE")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
endif()

# If the OPT_LEVEL variable is not set, then we just skip the compiler settings.
# We rely on the caller to set them (e.g. VRTEB).
# if(NOT "${OPT_LEVEL}" STREQUAL "")
# if OPT_LEVEL is not empty then check it
# if("${OPT_LEVEL}" STREQUAL "OPT_LEVEL_RELEASE")
# set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Os -s")
# message (STATUS "Setting optimisation to release (-Os)")
# elseif("${OPT_LEVEL}" STREQUAL "OPT_LEVEL_DEBUG")
# set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Og -g")
# message (STATUS "Setting optimisation to debugging (-Og)")
# elseif("${OPT_LEVEL}" STREQUAL "OPT_LEVEL_COVERAGE")
# set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -g")
# message (STATUS "Setting optimisation to none (-O0)")
# else()
# message (FATAL_ERROR "error: Unrecognised OPT_LEVEL \"${OPT_LEVEL}\"")
# endif()
# endif()
if("${EM_APPL}" STREQUAL "") # not built via stream but directly via console
    set(EM_APPL ${CMAKE_SOURCE_DIR})
endif()

message(STATUS "using exm_appl dir: " ${EM_APPL})

# ###########################################################
# ####          FIND PACKAGES                           #####
# ###########################################################
if(${EXM_BUILD_SCOPE} STREQUAL "ALL" OR ${EXM_BUILD_SCOPE} STREQUAL "daemon" OR ${EXM_BUILD_SCOPE} STREQUAL "stateclient")
    if(${CONFIG_TYPE} STREQUAL "ECUCFG")
        set(ENABLE_LOGGER TRUE)
    endif()

    if(${LOGGER_TYPE} STREQUAL "ARALOG")
        find_package(log-framework-if CONFIG REQUIRED)

        if(log-framework-if_FOUND)
            message(STATUS "log-framework-if was found")
        else()
            message(FATAL_ERROR "log-framework-if was not found!")
        endif()
    endif()
endif()

# core-types
find_package(core-types REQUIRED)

if((${AR_VERSION} STREQUAL "R1911") OR(${AR_VERSION} STREQUAL "R2011") OR(${AR_VERSION} STREQUAL "R2111") AND NOT ${EXM_BUILD_SCOPE} STREQUAL "processstateclient")
    # safe-json-parser-lib
    find_package(safe-json-parser-lib CONFIG REQUIRED)

    if(SAFE_JSON_PARSER_LIB_FOUND)
        message(STATUS "safe-json-parser-lib was found")
    else()
        message(FATAL_ERROR "safe-json-parser-lib was not found!")
    endif()
endif()

# The UCM Triger feature is needed for the EXM daemon
if(${EXM_BUILD_SCOPE} STREQUAL "ALL" OR ${EXM_BUILD_SCOPE} STREQUAL "daemon")
    if(UCM_TRIGGER)
        # adding UCM API if project needs the reloading feature
        find_package(ucms-ipc CONFIG REQUIRED)
        message(STATUS "ucm-ipc was found")
    else()
        message(STATUS "skipping ucm-ipc")
    endif()
endif()

# We define these variables in order to not generate more warnings
if(NOT DEFINED BUILD_UT)
    set(BUILD_UT FALSE)
endif()

if(NOT DEFINED BUILD_CT)
    set(BUILD_CT FALSE)
endif()

if(NOT DEFINED OLD_QTs)
    set(OLD_QTs FALSE)
endif()

if(NOT DEFINED QTs20)
    set(QTs20 FALSE)
endif()

# # Printing variables
message(STATUS "CONFIG_TYPE: " ${CONFIG_TYPE})
message(STATUS "ARA_VERSION: " ${ARA_VERSION})
message(STATUS "EXM_BUILD_SCOPE: " ${EXM_BUILD_SCOPE})
message(STATUS "COVERAGE: " ${COVERAGE})
message(STATUS "OPT_LEVEL: " ${OPT_LEVEL})
message(STATUS "LOGGER_TYPE: " ${LOGGER_TYPE})
message(STATUS "CMAKE_EXPORT_COMPILE_COMMANDS: " ${CMAKE_EXPORT_COMPILE_COMMANDS})

# ###########################################################
# ####          EXECUTION MANAGER COMPONENTS            #####
# ###########################################################
add_subdirectory(deliverables)

# ###########################################################
# ####             TESTS                                #####
# ###########################################################

# Touch the var COVERAGE to get rid of unused variable warnings (COVERAGE is only used if TESTING is set)
set(touchedVars ${COVERAGE})

if(${BUILD_UT} MATCHES "TRUE" OR ${BUILD_CT} MATCHES "TRUE" OR ${OLD_QTs} MATCHES "TRUE")
    # ############################# UT WORKAROUND PT1 ##############################
    # Quick workaround to deploy UT dependent libraries to Cloudia image.
    # Specifically do NOT use Conan exported CMake variables here, as it
    # breaks the Native Linux Builds.
    set(UT_LIBPATH "${CMAKE_SOURCE_DIR}/_ut_libs")
    file(MAKE_DIRECTORY ${UT_LIBPATH})

    # # >>>>>>>>>>>>>>>>>>>>>>>>> QT 2.0: these logic is moved to config_loader CMakeLists.txt
    # Copying ECUCFG node structure files from the conan cache
    # set(ECUCFG_LOCAL_NODE_STRUCTURE_PATH "${CMAKE_SOURCE_DIR}/_ut_libs/efucfg")
    # file(MAKE_DIRECTORY ${ECUCFG_LOCAL_NODE_STRUCTURE_PATH})
    # set(ECUCFG_CONAN_NODE_STRUCTURE_PATH ${CONAN_ECUCFG-CONFIGURATION_ROOT}/etc/config/ar-20-11/)

    # # NOTE since we are generaing the Ecucfg files and Header files during compilation using the vrte_fs call,
    # #   this part will not work anymore using conan, since conan detects, that identical files are trying to be deployed
    # file(COPY ${ECUCFG_CONAN_NODE_STRUCTURE_PATH} DESTINATION ${ECUCFG_LOCAL_NODE_STRUCTURE_PATH})
    # # <<<<<<<<<<<<<<<<<<<<<<<<<<< QT 2.0 <<<<<<<<<<<<<<<<<<<<
    find_library(UT_CORELIB core-types)
    find_library(UT_JSONLIB rb-json-parser)
    find_library(UT_LOGCORELIB rb-aralog-core)
    find_library(UT_LOGCOREIFLIB rb-aralog-if)
    find_library(UT_RBARAEXECLIB rb-ara-exec)

    # R2111 variant expect flatcfg lib as addtional dependency. which is not required for 20-11
    if(${AR_VERSION} STREQUAL "R2111")
        find_library(UT_RBFLATCFGLIB flatcfg)
        file(COPY ${UT_RBFLATCFGLIB}
            DESTINATION ${UT_LIBPATH}
        )
    endif()

    file(COPY ${UT_CORELIB} ${UT_JSONLIB} ${UT_EXMLIB} ${UT_LOGCORELIB} ${UT_LOGCOREIFLIB} ${UT_RBARAEXECLIB} ${UT_RBSTATECLIENTLIB} ${UT_RBARASTATECLIENT} ${CONAN_LIB_DIRS_GOOGLETEST-VRTE}
        DESTINATION ${UT_LIBPATH}
    )

    # See src/CMakeLists for PT2
endif()

# ############################ UT WORKAROUND ENDS ##############################
if(${BUILD_UT} MATCHES "TRUE" OR ${BUILD_CT} MATCHES "TRUE" OR ${OLD_QTs} MATCHES "TRUE" OR ${QTs20} MATCHES "TRUE")
    add_subdirectory(tests)
endif()

# #########################################################
# DSL Package
# #########################################################
if(${EXM_BUILD_SCOPE} STREQUAL "ALL" OR ${EXM_BUILD_SCOPE} STREQUAL "executionclient")
    add_subdirectory(studioartifacts)
endif()
