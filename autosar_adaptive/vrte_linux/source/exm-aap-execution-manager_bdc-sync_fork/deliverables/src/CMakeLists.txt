# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================
# Setting compiler flags.

# Defect 404312: re-enable when aralog removes its dependency to libstdc++
# set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -nostdinc++ -Wl,-Map,exmd.map -Werror")

set(EM_CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wl,-Map,exmd.map -Werror")
set(EM_CMAKE_CXX_FLAGS_NO_WERROR "${CMAKE_CXX_FLAGS} -Wl,-Map,exmd.map")

if("${OPT_LEVEL}" STREQUAL "OPT_LEVEL_COVERAGE")
    set(EM_CMAKE_CXX_FLAGS "${EM_CMAKE_CXX_FLAGS} -ftest-coverage -fprofile-arcs")
    set(EM_CMAKE_CXX_FLAGS_NO_WERROR "${EM_CMAKE_CXX_FLAGS_NO_WERROR} -ftest-coverage -fprofile-arcs")
    message(STATUS "Instrumenting code for coverage")
endif()

# default
if(${TARGET} STREQUAL "QNX")
    set(CMAKE_CXX_FLAGS "${EM_CMAKE_CXX_FLAGS}")
elseif(${TARGET} STREQUAL "Linux")
    # Removing -Werror as in previous releases. Otherwise each warning treated as error
    set(CMAKE_CXX_FLAGS "${EM_CMAKE_CXX_FLAGS} -Wno-error=address")
endif()

# Defect 404312: re-enable when aralog removes its dependency to libstdc++
set(ExM_LINKER_FLAGS "-lc -lm")

# Setting linker flags.
# Please note that CMake have different set of flags for different types of targets:
# see: https://cmake.org/cmake/help/v3.14/search.html?q=LINKER_FLAGS
# We will set executables flags:
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${ExM_LINKER_FLAGS}")

# http://tldp.org/HOWTO/Program-Library-HOWTO/shared-libraries.html
# Shared libraries are created by linker so we setting them here:
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} ${ExM_LINKER_FLAGS}")

# https://cmake.org/cmake/help/v3.0/manual/cmake-buildsystem.7.html#binary-library-types
# In most use cases the Dynamically Loaded (DL) Libraries are shared libs so we will specify those flags to be on safe side.
# However according to: http://tldp.org/HOWTO/Program-Library-HOWTO/dl-libraries.html
# they can also be "standard object files", i.e. static libraries AFAIK.
# If in the future there will be some problems with creating libraries the following line should be revisited.
set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} ${ExM_LINKER_FLAGS}")

# Static libraries are not created by the linker, so we can't have linker flags here.
# http://tldp.org/HOWTO/Program-Library-HOWTO/static-libraries.html
# CMAKE_STATIC_LINKER_FLAGS will not be set

# For Linux build, the pthread needs to be additionally appended to the CMAKE_CXX_FLAGS
if("${TARGET}" STREQUAL "QNX")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}  -pthread")
endif()

message(STATUS "building exmd compiler settings:" ${CMAKE_CXX_FLAGS})

if(NOT ${EXM_BUILD_SCOPE} STREQUAL "processstateclient")
    # These subdirectories are used by almost all the exm build scope(ALL/daemon/executionclient/stateclient).
    # Exm build scope processstateclient doesn't use these subdirectories.
    add_subdirectory(log)
    add_subdirectory(utils)
    add_subdirectory(function_group_accessor)
endif()

# Components commonly required as dependencies by daemon, stateclient and ALL scopes
if(${EXM_BUILD_SCOPE} STREQUAL "ALL" OR ${EXM_BUILD_SCOPE} STREQUAL "daemon" OR ${EXM_BUILD_SCOPE} STREQUAL "stateclient")
    # Select logger
    if(${LOGGER_TYPE} STREQUAL "ARALOG")
        add_subdirectory(log_aralog)
    elseif(${LOGGER_TYPE} STREQUAL "PRINTF")
        add_subdirectory(log_printf)
    elseif(${LOGGER_TYPE} STREQUAL "SLOGGER")
        add_subdirectory(log_slog)
    elseif(${LOGGER_TYPE} STREQUAL "LOG_STD_OUT_STREAM")
        add_subdirectory(log_cout)
    else()
        message(FATAL_ERROR "error: logger '${LOGGER_TYPE}' not supported")
    endif()

    # Select Config type
    if(${CONFIG_TYPE} STREQUAL "ECUCFG" OR ${CONFIG_TYPE} STREQUAL "FLATBUFFER")
        add_subdirectory(config_loader)
        add_subdirectory(exm_config_ecucfg)
    elseif(${CONFIG_TYPE} STREQUAL "MANUAL")
        add_subdirectory(exm_config_manual)

    # do nothing
    else()
        message(FATAL_ERROR "error: config type '${CONFIG_TYPE}' not supported")
    endif()

    # this removes the dependency of stateclient-lib to the ucms-ipc
    if(NOT ${EXM_BUILD_SCOPE} STREQUAL "stateclient")
        add_subdirectory(main)
        add_subdirectory(execution_manager_full)
    endif()

    add_subdirectory(execution_manager_base)
    add_subdirectory(function_group_controller)
    add_subdirectory(function_group_manager)
    add_subdirectory(app_worker)
    add_subdirectory(manifest_front_end)
    add_subdirectory(machine_state_manager)
    add_subdirectory(rep)
    add_subdirectory(prd_base)
    add_subdirectory(fds)
    add_subdirectory(app_launcher)
    add_subdirectory(legacy_exm_config_empty)

    add_subdirectory(function_group_client)
    add_subdirectory(function_group_channel)

    add_subdirectory(ldr)
    add_subdirectory(process_state_notifier)
    add_subdirectory(p-ipc)

    # Select PRD OS variant
    if("${TARGET}" STREQUAL "QNX")
        add_subdirectory(prd_qnx)
    elseif("${TARGET}" STREQUAL "Linux")
        add_subdirectory(prd_linux)
    else()
        message(FATAL_ERROR "Incompatible build system")
    endif()
endif()

# Components commonly required as dependencies by ALL, daemon and executionclient scopes
if(${EXM_BUILD_SCOPE} STREQUAL "ALL" OR ${EXM_BUILD_SCOPE} STREQUAL "daemon" OR ${EXM_BUILD_SCOPE} STREQUAL "executionclient" OR ${EXM_BUILD_SCOPE} STREQUAL "stateclient")
    add_subdirectory(exclt)
endif()

# Components commonly required as dependencies by ALL and stateclient scopes
if(${EXM_BUILD_SCOPE} STREQUAL "ALL" OR ${EXM_BUILD_SCOPE} STREQUAL "stateclient" OR ${EXM_BUILD_SCOPE} STREQUAL "daemon")
    add_subdirectory(state_client)

    if((${AR_VERSION} STREQUAL "R1911") OR(${AR_VERSION} STREQUAL "R2011") OR(${AR_VERSION} STREQUAL "R2111"))
        add_subdirectory(ara_exec_state_client)
    endif()
endif()

# Components commonly required as dependencies by ALL and executionclient scopes
if(${EXM_BUILD_SCOPE} STREQUAL "ALL" OR ${EXM_BUILD_SCOPE} STREQUAL "executionclient" OR ${EXM_BUILD_SCOPE} STREQUAL "daemon")
    # Select AR variant
    if(${AR_VERSION} STREQUAL "R1810")
        add_subdirectory(ara_exec_r1810)
    elseif(${AR_VERSION} STREQUAL "R1911" OR ${AR_VERSION} STREQUAL "R2011" OR ${AR_VERSION} STREQUAL "R2111")
        add_subdirectory(ara_exec_execution_client)
        add_subdirectory(thclt)
    else()
        message(FATAL_ERROR "error: AR version '${AR_VERSION}' not supported")
    endif()
endif()

if(${EXM_BUILD_SCOPE} STREQUAL "processstateclient")
    add_subdirectory(process_state_client)
    add_subdirectory(p-ipc)
endif()

if(${BUILD_UT} MATCHES "TRUE" OR ${QTs20} MATCHES "TRUE" OR ${EXM_BUILD_SCOPE} STREQUAL "ALL")
    add_subdirectory(process_state_client)
endif()

message(STATUS "Selected Logger type : ${LOGGER_TYPE}")
message(STATUS "Selected AR version  : ${AR_VERSION}")
message(STATUS "Selected config type : ${CONFIG_TYPE}")
message(STATUS "ExM build scope selected: ${EXM_BUILD_SCOPE}")
message(STATUS "UCM API for reloading EXM configuration: ${UCM_TRIGGER}")
