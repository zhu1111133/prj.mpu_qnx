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
set(CONAN_DISABLE_CHECK_COMPILER true)
#==============================================================================
# Project description
project(stm-project
    VERSION 9.0.0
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
        ${CONAN_STM-GENERIC-LIB_ROOT}
        ${CONAN_STM-PROJECT-IF_ROOT}
        ${CONAN_COM-COMMUNICATION-MANAGER_ROOT}
        ${CONAN_PER-LIB_ROOT}
        ${CONAN_EXM-STATECLIENT-LIB_ROOT}
        ${CONAN_COM-SOMEIP_ROOT}
        ${CONAN_SECOC-LIB_ROOT}
        ${CONAN_VRTE_CRC_LIB_ROOT}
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
        ${CONAN_SAFE-JSON-PARSER-LIB_ROOT}
        ${CONAN_CORE-TYPES_ROOT}
        ${CONAN_FLATBUFFERS-LIB_ROOT}
        ${CONAN_CMAKE_FIND_ROOT_PATH})
    set(CMAKE_FIND_ROOT_PATH
        ${CONAN_CMAKE_FIND_ROOT_PATH}
        ${CMAKE_FIND_ROOT_PATH})
endmacro()

if("${CMAKE_SYSTEM_NAME}" STREQUAL "Linux")
    update_cmake_find_root_paths()
endif()

# Extend CMAKE_MODULE_PATH by local cmake/ subdirectory.
set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/cmake/")

include(externalLibraries)
include(CMakePackageConfigHelpers)
include(vrteb_fs_cli)

# Extend CMAKE_MODULE_PATH by stm-generic package to be able to include cmake
# files exported by stm-generic.
set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${STM_GENERIC_CMAKE_DIR}")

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

#==============================================================================
# Custom targets

# Target containing all STM plugins (module type libraries)
add_custom_target(stm-plugins)

# The stm-daemon-packages includes the rb-stmd, its plugins and everything that
# is to be installed into the stm-project package.
add_custom_target(stm-daemon)
add_dependencies(stm-daemon stm-plugins)

add_custom_target(stm-ut)
add_custom_target(stm-ct)

#==============================================================================
# Changes for PinTeam build pipeline
if(DEFINED PINTEAM_LINUX)
    # The location of the COM package needs to be adjusted when compiling with the PiNTeam Linux environment.
    #   Otherwise COM cmake can be found, but not the cmake VrteFsProcessorCliConfig referenced by it.
    list(APPEND CMAKE_MODULE_PATH "$ENV{SDK_PATH}/opt/vrte/lib/cmake/vrteb_fs")
    list(APPEND CMAKE_MODULE_PATH "$ENV{SDK_PATH}/opt/vrte/lib/cmake")

    # the MISC_ROOT_DIR has to point to a different locaction
    set(MISC_ROOT_DIR $ENV{SDK_PATH}/usr/bin)

    ## add -O3 in order to handle undefined references when static variables are declared and defined in hpp files.
    add_definitions(-DPINTEAM_LINUX)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3")
    set(STM_LINK_DIAG_LIBS 0) # do not link diag libs
endif()

#==============================================================================
# Checks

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

message(STATUS "VRTE State Manager Project")
message(STATUS ">>>> -----------------------------------------")
message(STATUS ">>>> PROJECT: ${PROJECT_NAME}")
message(STATUS ">>>> VERSION: ${PROJECT_VERSION}")
message(STATUS ">>>> -----")
message(STATUS ">>>> ARA_VERSION:        ${ARA_VERSION}")
message(STATUS ">>>> CMAKE_C_COMPILER:   ${CMAKE_C_COMPILER}")
message(STATUS ">>>> CMAKE_CXX_COMPILER: ${CMAKE_CXX_COMPILER}")
message(STATUS ">>>> CMAKE_AR:           ${CMAKE_AR}")
message(STATUS ">>>> CMAKE_RANLIB:       ${CMAKE_RANLIB}")
message(STATUS ">>>> CMAKE_LINKER:       ${CMAKE_LINKER}")
message(STATUS ">>>> CMAKE_CXX_FLAGS     ${CMAKE_CXX_FLAGS}")
message(STATUS ">>>> -----")
message(STATUS ">>>> ENV{QNX_HOST}       $ENV{QNX_HOST}")
message(STATUS ">>>> ENV{QNX_TARGET}     $ENV{QNX_TARGET}")
message(STATUS ">>>> BUILD_STATIC_LIBS   ${BUILD_STATIC_LIBS}")

#==============================================================================
# DSL

add_subdirectory(studioartifacts/dsls)

#==============================================================================
# Events

include(eventNameGenerator)
generate_event_names(
    STM_TYPE
        PROJECT
    PARSER_DIRECTORY
        ${STM_GENERIC_TOOLS_DIR}
    EVENT_CONFIG_FILES
        ${STM_GENERIC_INCLUDE_DIR}/bosch/vrte/stm/eh.events
        ${STM_GENERIC_INCLUDE_DIR}/bosch/vrte/stm/osm/osm.events
        ${STM_GENERIC_INCLUDE_DIR}/bosch/vrte/stm/fgm/fgm.events
        ${STM_GENERIC_INCLUDE_DIR}/bosch/vrte/stm/nm/nm.events
        ${STM_GENERIC_INCLUDE_DIR}/bosch/vrte/stm/sm/sm.events
        ${STM_GENERIC_INCLUDE_DIR}/bosch/vrte/stm/cm/cm.events
        ${STM_GENERIC_INCLUDE_DIR}/bosch/vrte/stm/sh/sh.events
        ${CMAKE_CURRENT_SOURCE_DIR}/include/bosch/vrte/stm/osm/osm.events
        ${CMAKE_CURRENT_SOURCE_DIR}/include/bosch/vrte/stm/fgm/fgm.events
        ${CMAKE_CURRENT_SOURCE_DIR}/include/bosch/vrte/stm/cm/cm.events
        ${CMAKE_CURRENT_SOURCE_DIR}/include/bosch/vrte/stm/eh/eh.events
        ${CMAKE_CURRENT_SOURCE_DIR}/include/bosch/vrte/stm/sm/sm.events
        ${CMAKE_CURRENT_SOURCE_DIR}/extras/plugins/external_interfaces/ecureset_request/ecureset_request.events
    OUTPUT_DIR
        ${EVENT_GENERATION_DIR}
)

add_library(stm-events INTERFACE)
add_dependencies(stm-events event_name_generator)
target_include_directories(stm-events INTERFACE ${EVENT_GENERATION_DIR})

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
    OTHER_TOOL_OPTIONS --ftlpath ${ARA_PHM_FTL_INSTALL_DIR})

#==============================================================================
# stm-project library

set(STM_AAP_STATE_MANAGER_PROJECT_PUBLIC_HEADER
    # Common
    include/bosch/vrte/stm/sota.hpp
    # CM
    include/bosch/vrte/stm/cm/componentgroup.hpp
    include/bosch/vrte/stm/cm/componentmanagerpluginversion.hpp
    include/bosch/vrte/stm/cm/componentmanagerproject.hpp
    # ECUCFG
    include/bosch/vrte/stm/ecucfg/configmanagerproject.hpp
    # EH
    include/bosch/vrte/stm/eh/eventhandlerproject.hpp
    include/bosch/vrte/stm/eh/externalinterfacefactory.hpp
    # FGM
    include/bosch/vrte/stm/fgm/functiongroupconfigureproject.hpp
    include/bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp
    include/bosch/vrte/stm/fgm/functiongroupproject.hpp
    # NM
    include/bosch/vrte/stm/nm/networkmanagerproject.hpp
    # OSM
    include/bosch/vrte/stm/osm/operationalstatemanagerproject.hpp
    # persistency
    include/bosch/vrte/stm/persistency/persistencyhandler.hpp
    # SM
    include/bosch/vrte/stm/sm/startupmanagerproject.hpp
    # SH
    include/bosch/vrte/stm/sh/supervisionhandlerproject.hpp)

add_library(stm-project STATIC
    ${STM_AAP_STATE_MANAGER_PROJECT_PUBLIC_HEADER}
    # CM
    src/bosch/vrte/stm/cm/componentgroup.cpp
    src/bosch/vrte/stm/cm/componentmanagerproject.cpp
    # EH
    src/bosch/vrte/stm/eh/eventhandlerproject.cpp
    src/bosch/vrte/stm/eh/externalinterfacefactory.cpp
    # ECUCFG
    src/bosch/vrte/stm/ecucfg/configmanagerproject.cpp
    # FGM
    src/bosch/vrte/stm/fgm/functiongroupmanagerproject.cpp
    src/bosch/vrte/stm/fgm/functiongroupproject.cpp
    # NM
    src/bosch/vrte/stm/nm/networkmanagerproject.cpp
    # OSM
    src/bosch/vrte/stm/osm/operationalstatemanagerproject.cpp
    # persistency
    src/bosch/vrte/stm/persistency/persistencyhandler.cpp
    # SM
    src/bosch/vrte/stm/sm/startupmanagerproject.cpp
    # SH
    src/bosch/vrte/stm/sh/supervisionhandlerproject.cpp)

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
    $<$<BOOL:${STM_LINK_DIAG_LIBS}>:rb-sm-plugin-if-fg-machinefg>
    $<$<BOOL:${STM_LINK_DIAG_LIBS}>:rb-sm-plugin-if-ecureset-request>
    $<$<BOOL:${STM_LINK_DIAG_LIBS}>:rb-sm-plugin-if-diagconversation>
    $<$<BOOL:${STM_LINK_DIAG_LIBS}>:rb-sm-plugin-if-diagmonitor>
    $<$<BOOL:${STM_LINK_DIAG_LIBS}>:rb-sm-plugin-if-update-request>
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
add_subdirectory(tests)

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
