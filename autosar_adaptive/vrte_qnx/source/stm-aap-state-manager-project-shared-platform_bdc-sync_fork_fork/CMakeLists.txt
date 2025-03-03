    #==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

cmake_minimum_required(VERSION 3.13.0)

#==============================================================================
# Project description
project(stm-project
    VERSION 13.3.2
    DESCRIPTION "VRTE STM Project")

#==============================================================================
# Includes
# list(APPEND CMAKE_MODULE_PATH ${CMAKE_BINARY_DIR})
# list(APPEND CMAKE_PREFIX_PATH ${CMAKE_BINARY_DIR})
if("${CMAKE_SYSTEM_NAME}" STREQUAL "Linux")
    set(CONAN_LIBCXX "libstdc++11")
endif()

message(${CMAKE_BINARY_DIR}/../conanbuildinfo.cmake)
include(${CMAKE_BINARY_DIR}/../conanbuildinfo.cmake)
conan_basic_setup()

macro(update_cmake_find_root_paths)
    set(CONAN_CMAKE_FIND_ROOT_PATH
        ${CONAN_GOOGLETEST-VRTE_ROOT}
        ${CONAN_MACHINEMANIFEST_ROOT}
        ${CONAN_DIA-DIAGNOSTIC-MANAGER_ROOT}
        ${CONAN_PHM-LIB_ROOT}
        ${CONAN_PHM-RECOVERY-LIB_ROOT}
        ${CONAN_STM-PROJECT-IF_ROOT}
        ${CONAN_COM-COMMUNICATION-MANAGER_ROOT}
        ${CONAN_PER-LIB_ROOT}
        ${CONAN_EXM-STATECLIENT-LIB_ROOT}
        ${CONAN_COM-SOMEIP_ROOT}
        ${CONAN_SECOC-LIB_ROOT}
        ${CONAN_LOG-FRAMEWORK-IF_ROOT}
        ${CONAN_CRYPTO-UDSSHM_ROOT}
        ${CONAN_FLATBUFFERS_ROOT}
        ${CONAN_LOG-FRAMEWORK-CORE_ROOT}
        ${CONAN_WOLFSSL_ROOT}
        ${CONAN_UCM-IPC_ROOT}
        ${CONAN_LOG-DLT-LIB_ROOT}
        ${CONAN_LOG-ECUCFG-ADAPTOR_ROOT}
        ${CONAN_EXM-EXECUTIONCLIENT-LIB_ROOT}
        ${CONAN_UCM-BUILD_ROOT}
        ${CONAN_FLATCFG-LIB_ROOT}
        ${CONAN_CORE-TYPES_ROOT}
        ${CONAN_FLATBUFFERS-LIB_ROOT}
        ${CONAN_NM-NETWORK-MANAGER_ROOT}
        ${CONAN_CMAKE_FIND_ROOT_PATH})
    set(CMAKE_FIND_ROOT_PATH
        ${CONAN_CMAKE_FIND_ROOT_PATH}
        ${CMAKE_FIND_ROOT_PATH})
endmacro()

update_cmake_find_root_paths()

# Use ccache to speed up recompilation
# If ccache is not found, install: 'sudo apt install ccache'
find_program(CCACHE ccache)
if (CCACHE)
    message(STATUS "Found ccache")
    set(CMAKE_C_COMPILER_LAUNCHER ${CCACHE})
    set(CMAKE_CXX_COMPILER_LAUNCHER ${CCACHE})
endif()

# Extend CMAKE_MODULE_PATH by local cmake/ subdirectory.
set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/cmake/")

include(externalLibraries)
include(CMakePackageConfigHelpers)
include(vrteb_fs_cli)

#==============================================================================
# Options
option(CTC_COVERAGE           "Enable ctc code coverage analysis in unit tests."    OFF)
option(GENERATE_MAPFILE       "Enable map file generation"                           ON)
option(BUILD_STATIC_LIBS      "Build plugins as static libs"                        OFF)

#==============================================================================
# Global Variables
set(CMAKE_SKIP_INSTALL_ALL_DEPENDENCY true)

set(DAEMON_BINARY_NAME rb-stm)
set(MISC_ROOT_DIR ${CMAKE_SOURCE_DIR}/_misc)
set(STM_LINK_DIAG_LIBS 1)
set(STM_LINK_UPDATE_LIBS 1)
set(EVENT_GENERATION_DIR "${PROJECT_BINARY_DIR}/_gen/events")

# Set install directory for plugin shared libraries.
set(PLUGIN_INSTALL_DIR "stm-project/lib")

#to generate compile_comands.json needed in SCA analysis
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Set output directory for SMC generated state machine code.
# set(SMC_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/src-gen/plugins")
#
# Until SMC can be run on our build servers we checkin the generated sources and thus
# use a local out path.
set(SMC_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/extras/plugins/src-gen")

if(BUILD_STATIC_LIBS)
    add_definitions(-DSTM_USES_STATIC_LINKING)
    set(STM_PLUGIN_LIBRARY_TYPE STATIC)  # library type for plugins
    set(STM_DEFAULT_LIBRARY_TYPE STATIC) # library type for others (these are linked at compile time. Either static or dynamic)
else()
    set(STM_PLUGIN_LIBRARY_TYPE MODULE)
    set(STM_DEFAULT_LIBRARY_TYPE SHARED)
endif()

# Do not allow in-source builds.
if("${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
    message(FATAL_ERROR "In-source builds are not allowed.")
endif()

# We need to have a toolchain file with QCC set and environment variables QNX_TARGET and QNX_HOST set.
# This is due to the fact that aracom does only allow a small set of compilers.
# Also the qcc compiler requires the two environment variables to be set.
if(NOT CMAKE_TOOLCHAIN_FILE)
    message(FATAL_ERROR "{PROJECT_NAME} cannot be built without a toolchain file and some env variables."
                        "Example:\n"
                        "\texport RB_VRTE_dependencies=\"../_dep_QNX_x86_64\"\n"
                        "\texport QNX_TARGET=\"/home/$USER/qnx700_7.0-platform-20201123/host/linux/x86_64\"\n"
                        "\texport QNX_TARGET=\"/home/$USER/qnx700_7.0-platform-20201123/target/qnx7\"\n"
                        "\tcmake .. -DCMAKE_TOOLCHAIN_FILE=../cmake/defaultToolchain.cmake")
endif()

if("${CM_ACTIVATED}" STREQUAL "true")
    add_definitions(-DCM_ACTIVATED)
endif()

if("${STM_SAFE_MEMORY_ALLOCATOR}" STREQUAL "true")
    add_definitions(-DSTM_SAFE_MEMORY_ALLOCATOR)
endif()

message(STATUS "VRTE State Manager Project")
message(STATUS ">>>> -----------------------------------------")
message(STATUS ">>>> PROJECT:                           ${PROJECT_NAME}")
message(STATUS ">>>> VERSION:                           ${PROJECT_VERSION}")
message(STATUS ">>>> -----")
message(STATUS ">>>> ARA_VERSION:                       ${ARA_VERSION}")
message(STATUS ">>>> CM_ACTIVATED:                      ${CM_ACTIVATED}")
message(STATUS ">>>> STM_SAFE_MEMORY_ALLOCATOR:         ${STM_SAFE_MEMORY_ALLOCATOR}")
message(STATUS ">>>> STM_PRODUCTION_BUILD:              ${STM_PRODUCTION_BUILD}")
message(STATUS ">>>> CMAKE_C_COMPILER:                  ${CMAKE_C_COMPILER}")
message(STATUS ">>>> CMAKE_CXX_COMPILER:                ${CMAKE_CXX_COMPILER}")
message(STATUS ">>>> CMAKE_AR:                          ${CMAKE_AR}")
message(STATUS ">>>> CMAKE_RANLIB:                      ${CMAKE_RANLIB}")
message(STATUS ">>>> CMAKE_LINKER:                      ${CMAKE_LINKER}")
message(STATUS ">>>> CMAKE_CXX_FLAGS                    ${CMAKE_CXX_FLAGS}")
message(STATUS ">>>> -----")
message(STATUS ">>>> ENV{QNX_HOST}                      $ENV{QNX_HOST}")
message(STATUS ">>>> ENV{QNX_TARGET}                    $ENV{QNX_TARGET}")
message(STATUS ">>>> BUILD_STATIC_LIBS                  ${BUILD_STATIC_LIBS}")

#==============================================================================
# DSL

add_subdirectory(studioartifacts/dsls)

#==============================================================================
# Events

set(CM_EVENTS)
if(CM_ACTIVATED)
    if("${STM_PRODUCTION_BUILD}" STREQUAL "false")
        list(APPEND CM_EVENTS ${CMAKE_CURRENT_SOURCE_DIR}/libs/cm/include/bosch/vrte/stm/cm/cm.events)
        list(APPEND CM_EVENTS ${CMAKE_CURRENT_SOURCE_DIR}/libs/eh/include/bosch/vrte/stm/eh/eh_cm.events)
    else()
        list(APPEND CM_EVENTS ${CMAKE_CURRENT_SOURCE_DIR}/stm-generic/include/bosch/vrte/stm/cm/cm.events)
        list(APPEND CM_EVENTS ${CMAKE_CURRENT_SOURCE_DIR}/stm-generic/include/bosch/vrte/stm/eh/eh_cm.events)
    endif()
    list(APPEND CM_EVENTS ${CMAKE_CURRENT_SOURCE_DIR}/include/bosch/vrte/stm/cm/cm.events)
endif()

set(STM_GENERIC_LIB_EVENTS)
if("${STM_PRODUCTION_BUILD}" STREQUAL "false")
    list(APPEND STM_GENERIC_LIB_EVENTS ${CMAKE_CURRENT_SOURCE_DIR}/libs/common/include/bosch/vrte/stm/common.events)
    list(APPEND STM_GENERIC_LIB_EVENTS ${CMAKE_CURRENT_SOURCE_DIR}/libs/eh/include/bosch/vrte/stm/eh/eh.events)
    list(APPEND STM_GENERIC_LIB_EVENTS ${CMAKE_CURRENT_SOURCE_DIR}/libs/fgm/include/bosch/vrte/stm/fgm/fgm.events)
    list(APPEND STM_GENERIC_LIB_EVENTS ${CMAKE_CURRENT_SOURCE_DIR}/libs/smm/include/bosch/vrte/stm/smm/smm.events)
    list(APPEND STM_GENERIC_LIB_EVENTS ${CMAKE_CURRENT_SOURCE_DIR}/libs/sh/include/bosch/vrte/stm/sh/sh.events)
else()
    list(APPEND STM_GENERIC_LIB_EVENTS ${CMAKE_CURRENT_SOURCE_DIR}/stm-generic/include/bosch/vrte/stm/common.events)
    list(APPEND STM_GENERIC_LIB_EVENTS ${CMAKE_CURRENT_SOURCE_DIR}/stm-generic/include/bosch/vrte/stm/eh/eh.events)
    list(APPEND STM_GENERIC_LIB_EVENTS ${CMAKE_CURRENT_SOURCE_DIR}/stm-generic/include/bosch/vrte/stm/fgm/fgm.events)
    list(APPEND STM_GENERIC_LIB_EVENTS ${CMAKE_CURRENT_SOURCE_DIR}/stm-generic/include/bosch/vrte/stm/smm/smm.events)
    list(APPEND STM_GENERIC_LIB_EVENTS ${CMAKE_CURRENT_SOURCE_DIR}/stm-generic/include/bosch/vrte/stm/sh/sh.events)
endif()

include(eventNameGenerator)
generate_event_names(
    STM_TYPE
        PROJECT
    PARSER_DIRECTORY
        ${CMAKE_CURRENT_SOURCE_DIR}/scripts
    EVENT_CONFIG_FILES
        ${STM_GENERIC_LIB_EVENTS}
        ${CMAKE_CURRENT_SOURCE_DIR}/include/bosch/vrte/stm/fgm/fgm.events
        ${CMAKE_CURRENT_SOURCE_DIR}/include/bosch/vrte/stm/eh/eh.events
        ${CMAKE_CURRENT_SOURCE_DIR}/include/bosch/vrte/stm/smm/smm.events
        ${CMAKE_CURRENT_SOURCE_DIR}/extras/plugins/external_interfaces/ecureset_request/ecureset_request.events
        ${CM_EVENTS}
    OUTPUT_DIR
        ${EVENT_GENERATION_DIR}
)

add_library(stm-events INTERFACE)
add_dependencies(stm-events event_name_generator)
target_include_directories(stm-events INTERFACE ${EVENT_GENERATION_DIR})

#==============================================================================
# Custom targets

# Target containing all STM plugins (module type libraries)
add_custom_target(stm-plugins)

# The stm-daemon-packages includes the rb-stmd, its plugins and everything that
# is to be installed into the stm-project package.
add_custom_target(stm-daemon)
add_dependencies(stm-daemon stm-plugins)

if("${STM_PRODUCTION_BUILD}" STREQUAL "false")
    if(NOT DEFINED BUILD_UT)
        set(BUILD_UT "FALSE")
    else()
        set(BUILD_UT "TRUE")
        add_custom_target(stm-ut)
    endif()

    if(NOT DEFINED BUILD_CT)
        set(BUILD_CT "FALSE")
    else()
        set(BUILD_CT "TRUE")
        add_custom_target(stm-ct)
    endif()

    if(NOT DEFINED BUILD_BT)
        set(BUILD_BT "FALSE")
    else()
        set(BUILD_BT "TRUE")
        add_custom_target(stm-bt-binaries)
    endif()

endif()

#==============================================================================
# stm-generic

# Using custom build stm-generic library in development and prebuilt library in production
# Not build tests from production
if("${STM_PRODUCTION_BUILD}" STREQUAL "false")
    add_subdirectory(libs)
else()
    add_library(stm-generic INTERFACE)
    target_include_directories(stm-generic INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/stm-generic/include)
    target_link_libraries(stm-generic INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/stm-generic/lib/libstm-generic.a)
endif()

#==============================================================================
# Tests

# Not build tests from deployed conan package
if("${STM_PRODUCTION_BUILD}" STREQUAL "false")
    add_subdirectory(tests)
endif()

#==============================================================================
# PHM supervised_entity library

# Find and set paths for all external ARXML files
# generate the phm headers from the arxml file which defines a supervised entry

file(GLOB_RECURSE ARXML_FILES "${CONAN_MACHINEMANIFEST_ROOT}/share/arxml_integration/*.arxml")

vrteb_generate_phm(
    OUTDIR             ${CMAKE_CURRENT_BINARY_DIR}/_gen
    PHM_LIB            phm_supervised_entity_lib
    ARXML              ${ARXML_FILES}
    MANUAL_DEP         ON
    VERBOSE            ON
    OTHER_TOOL_OPTIONS --ftlpath ${ARA_PHM_FTL_INSTALL_DIR}
    TOOL_OPTIONS       -d
)

#==============================================================================
# stm-project library

set(CM_INCLUDE_FILES)
if(CM_ACTIVATED)
    list(APPEND CM_INCLUDE_FILES include/bosch/vrte/stm/cm/componentgroup.hpp)
    list(APPEND CM_INCLUDE_FILES include/bosch/vrte/stm/cm/componentmanagerpluginversion.hpp)
    list(APPEND CM_INCLUDE_FILES include/bosch/vrte/stm/cm/componentmanagerproject.hpp)
endif()

set(STM_AAP_STATE_MANAGER_PROJECT_PUBLIC_HEADER
    # CM
    ${CM_INCLUDE_FILES}
    # ECUCFG
    include/bosch/vrte/stm/ecucfg/configmanagerproject.hpp
    # EH
    include/bosch/vrte/stm/eh/eventhandlerproject.hpp
    include/bosch/vrte/stm/eh/externalinterfacefactory.hpp
    # FGM
    include/bosch/vrte/stm/fgm/functiongroupconfigureproject.hpp
    include/bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp
    include/bosch/vrte/stm/fgm/functiongroupproject.hpp
    # persistency
    include/bosch/vrte/stm/persistency/persistencyhandler.hpp
    # SH
    include/bosch/vrte/stm/sh/supervisionhandlerproject.hpp
    # heap
    include/bosch/vrte/stm/heap/tracer.hpp
    # SMM
    include/bosch/vrte/stm/smm/sotastrategies.hpp
    include/bosch/vrte/stm/smm/statemachine.hpp
    include/bosch/vrte/stm/smm/transitiontable.hpp
    include/bosch/vrte/stm/smm/statemachinemanagerproject.hpp)

set(CM_SRC_FILES)
if(CM_ACTIVATED)
    list(APPEND CM_SRC_FILES src/bosch/vrte/stm/cm/componentgroup.cpp)
    list(APPEND CM_SRC_FILES src/bosch/vrte/stm/cm/componentmanagerproject.cpp)
endif()

add_library(stm-project STATIC
    ${STM_AAP_STATE_MANAGER_PROJECT_PUBLIC_HEADER}
    # CM
    ${CM_SRC_FILES}
    # EH
    src/bosch/vrte/stm/eh/eventhandlerproject.cpp
    src/bosch/vrte/stm/eh/externalinterfacefactory.cpp
    # ECUCFG
    src/bosch/vrte/stm/ecucfg/configmanagerproject.cpp
    # FGM
    src/bosch/vrte/stm/fgm/functiongroupmanagerproject.cpp
    src/bosch/vrte/stm/fgm/functiongroupproject.cpp
    # persistency
    src/bosch/vrte/stm/persistency/persistencyhandler.cpp
    # SH
    src/bosch/vrte/stm/sh/supervisionhandlerproject.cpp
    # heap
    src/bosch/vrte/stm/heap/tracer.cpp
    # SMM
    src/bosch/vrte/stm/smm/sotastrategies.cpp
    src/bosch/vrte/stm/smm/statemachine.cpp
    src/bosch/vrte/stm/smm/transitiontable.cpp
    src/bosch/vrte/stm/smm/statemachinemanagerproject.cpp)

# Add state machine plugins and external interfaces.
target_include_directories(stm-project PUBLIC
    ${PROJECT_BINARY_DIR}/_gen#/
    ${ARA_PHM_INCLUDE_DIRS}
    ${ARA_PHM_RECOVERY_NOTIFICATION_INCLUDE_DIRS}
    include
    $<TARGET_PROPERTY:stm-generic,INTERFACE_INCLUDE_DIRECTORIES>)
target_compile_definitions(stm-project PUBLIC $<TARGET_PROPERTY:stm-generic,INTERFACE_COMPILE_DEFINITIONS>)
target_link_libraries(stm-project PUBLIC
    -pthread
    stm-events
    stm_cfg_flatcfg_headers
    phm_supervised_entity_lib
    araper
    $<$<PLATFORM_ID:Linux>:${CMAKE_DL_LIBS}>    ## linux library needed
    $<$<PLATFORM_ID:Linux>:rt>                  ## linux library needed
)

#==============================================================================
# stm-daemon executable

find_package(Git)
if(GIT_FOUND)
    execute_process(
        COMMAND ${GIT_EXECUTABLE} describe --long --all
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
        OUTPUT_VARIABLE GIT_HASH
        ERROR_QUIET
        OUTPUT_STRIP_TRAILING_WHITESPACE)
else()
    set(GIT_HASH "UNTRACKED_RELEASE")
endif()
message(STATUS "GIT hash: ${GIT_HASH}")

# Create binary rb-stm.
add_executable(${DAEMON_BINARY_NAME} src/main.cpp)
target_compile_definitions(${DAEMON_BINARY_NAME} PRIVATE _GIT_HASH_="${GIT_HASH}")
if(BUILD_STATIC_LIBS)
    target_include_directories(${DAEMON_BINARY_NAME} PRIVATE extras)
else()
    # Force the linker to make all of the symbols in the executable available for dynamic linking
    set_target_properties(${DAEMON_BINARY_NAME} PROPERTIES ENABLE_EXPORTS ON)
endif()
add_dependencies(stm-daemon ${DAEMON_BINARY_NAME})

# Linking stm-generic
# There are two important things to consider, when linking stm-generic:
#
# 1. Since we are using global variables for Logging, we cannot link
# stm-generic to the plugins. Otherwise those global variables, that
# have to be unique would be copied. This is why we decided to link
# to rb-stm instead and use "-export-dynamic" so that the symbols
# will be available in the plugins as well.
#
# 2. Plugins need symbols from stm-generic (e.g. CComponentPluginBase).
# Therefore, we need to use "-export-dynamic" as well, when linking
# stm-generic. With this flag the symbols will be available to the plugins.
# For the same reason, we add "--whole-archive" to the linker flags, so that
# rb-stm will not strip unused symbols from stm-generic. These symbols
# Could still be required in the plugins.
#
# We build three external interface plugins as SHARED library instead of MODULE and link it with rb-stm executable
# The remaining external interface plugins do not link themselves against ara::com and hence do not have all the symbols.
# These symbols are resolved through the main executable. This is done in order to mitigate multiple copies of ara::com
# symbols which gets loaded when the plugins are loaded. If the plugins don't have their own symbols, then those symbols
# are also not destroyed when the plugin is unloaded. Otherwise, while unloading the plugins, some of references are
# invalidated which are still in use by the main process. This leads to segfault.
target_link_libraries(${DAEMON_BINARY_NAME} PUBLIC
    stm-project
    -Wl,--no-as-needed
    ${PER_LIB_LIBRARIES}
    # Disabled due to ecureset not being implemented with state machine approach. Details in feature #63946.
    # $<$<BOOL:${STM_LINK_DIAG_LIBS}>:rb-sm-plugin-if-ecureset-request>
    $<$<BOOL:${STM_LINK_DIAG_LIBS}>:rb-sm-plugin-if-diagmonitor>
    $<$<BOOL:${STM_LINK_UPDATE_LIBS}>:rb-sm-plugin-if-update-allowed>
    $<$<BOOL:${STM_LINK_UPDATE_LIBS}>:rb-sm-plugin-if-update-request>
    -Wl,--as-needed
    log-framework-if
    execution-manager
    com-communication-manager
    core-types
    phm
    $<$<PLATFORM_ID:Linux>:rt>                  ## linux library needed
    -Wl,--export-dynamic -Wl,--whole-archive stm-generic -Wl,--no-whole-archive
)

if(GENERATE_MAPFILE)
    set_source_files_properties(main.cpp PROPERTIES OBJECT_OUTPUTS "${DAEMON_BINARY_NAME}.map")
    set_target_properties(${DAEMON_BINARY_NAME} PROPERTIES LINK_FLAGS "-Wl,-Map=${DAEMON_BINARY_NAME}.map")
endif()

install(TARGETS ${DAEMON_BINARY_NAME} RUNTIME DESTINATION stm-project/bin OPTIONAL)

#==============================================================================
add_subdirectory(extras)

#==============================================================================
# Install sources

# # Install code, CMakeLists.txt, and scripts.
install(
    DIRECTORY   src include cmake extras
    DESTINATION src/stm-project)

install(
    FILES       CMakeLists.txt
                LICENSE
    DESTINATION src/stm-project)

install(
    FILES       studioartifacts/dsls/CMakeLists.txt
    DESTINATION src/stm-project/studioartifacts/dsls)

install(
    FILES       ${CMAKE_SOURCE_DIR}/scripts/eventparser.py
                ${CMAKE_SOURCE_DIR}/scripts/smc_postprocess_remove_unused_struct.py
    DESTINATION src/stm-project/scripts)

# # Install exported targets (SDK)
install(EXPORT stm-generic-exportTarget
    DESTINATION lib/cmake/${PROJECT_NAME}
    FILE stm-genericTarget.cmake)

#==============================================================================
# CMake config

configure_package_config_file(
    cmake/stm-projectConfig.cmake.in
    "${PROJECT_BINARY_DIR}/find_package/stm-projectConfig.cmake"

    INSTALL_DESTINATION     stm-project/lib/cmake
    PATH_VARS               DSL_INSTALL_DIR

    NO_CHECK_REQUIRED_COMPONENTS_MACRO
)

write_basic_package_version_file(
   "${PROJECT_BINARY_DIR}/find_package/stm-projectConfigVersion.cmake"
   COMPATIBILITY AnyNewerVersion
)

# install the package configuration files
install(FILES
        "${PROJECT_BINARY_DIR}/find_package/stm-projectConfig.cmake"
        "${PROJECT_BINARY_DIR}/find_package/stm-projectConfigVersion.cmake"
        DESTINATION "lib/cmake/stm-project"
        COMPONENT dev)
