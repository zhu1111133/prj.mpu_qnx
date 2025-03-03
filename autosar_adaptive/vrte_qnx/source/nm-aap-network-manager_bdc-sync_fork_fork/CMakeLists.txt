cmake_minimum_required(VERSION 3.20)
cmake_policy(SET CMP0048 NEW) #allows to set version number for project (if handled as subproject)
set(UDPNM_PROJECT_VERSION 0.1.0)
project(rb-nm VERSION ${UDPNM_PROJECT_VERSION})

# ###########################################################
# ####          CONFIGURABLE BUILD OPTIONS              #####
# ###########################################################
option(coverage "Build tests with code coverage" OFF)
option(build_binary_tests "Toggle building VRTE NM binary tests" OFF)
option(build_unit_tests "Toggle building VRTE NM unit tests" OFF)
option(build_component_tests "Toggle building VRTE NM component tests" OFF)

# This custom target can be used if you only want to build the VRTE_UT or VRTE_CT.
if(build_unit_tests)
    add_custom_target(ut)
endif(build_unit_tests)
if(build_component_tests)
    add_custom_target(ct)
endif(build_component_tests)
if(build_binary_tests)
    add_custom_target(bt)
endif(build_binary_tests)

# Variant for ARA version
set(ARA_HEADER "ar_21_11")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Message for coverage option.
if(coverage)
    message(STATUS "The code coverage is ctc")
else()
    message(STATUS "The code coverage options are disabled")
endif()

# ###########################################################
# ####          FUNCTIONS, MACROS, HELPERS              #####
# ###########################################################
list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_LIST_DIR}/cmake)
include(cmake/VrteFsCliApi.cmake)

# ###########################################################
# ####          COMPILER OPTIONS                        #####
# ###########################################################
if(use-sanitizer)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address")
    set(CMAKE_LINKER_FLAGS "${CMAKE_LINKER_FLAGS} -fsanitize=address")
endif(use-sanitizer)

# ###########################################################
# ####          FIND PACKAGES                           #####
# ###########################################################
include(cmake/FindPackageAdapters.cmake)

# ###########################################################
# ####                  SOURCE & TEST                   #####
# ###########################################################
# TEST_TYPE and TEST_NAME are defined in test_framework
message( STATUS "Selected test type is: ${TEST_TYPE}" )
message( STATUS "Selected test name is: ${TEST_NAME}" )

# set configuration files
set( RB_NM_CONFIG_FILE ${CMAKE_CURRENT_SOURCE_DIR}/config/${ARA_HEADER} )
set( ARXML_INSTALL_DIR "share/arxml" CACHE INTERNAL "" )
message( STATUS "RB_NM_CONFIG_FILE: " ${RB_NM_CONFIG_FILE} )
install (FILES ${RB_NM_CONFIG_FILE}/nm-aap-network-manager-network_state.arxml DESTINATION ${ARXML_INSTALL_DIR} COMPONENT lib.dev PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install (FILES ${RB_NM_CONFIG_FILE}/nm-aap-network-manager-network_state.hadl DESTINATION ${ARXML_INSTALL_DIR} COMPONENT lib.dev PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install (FILES ${RB_NM_CONFIG_FILE}/nm_config.arxml DESTINATION ${ARXML_INSTALL_DIR} COMPONENT lib.dev PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
# Path to NM EcuCfgDsl file
set(NM_DSL_DIR "${CMAKE_SOURCE_DIR}/studioartifacts/dsls/${ARA_HEADER}")
# Where to install DSL files in the conan package
set(DSL_INSTALL_DIR "studioartifacts/dsls")
# Install the DSL files to studioartifacts
install(
    FILES "${NM_DSL_DIR}/NM.ecucfgdsl"
    DESTINATION "${DSL_INSTALL_DIR}"
    COMPONENT lib.dev
)

# CMake config files
include(CMakePackageConfigHelpers)
set(NM_NETWORK_MANAGER_TARGET_CMAKE_DIR "lib/cmake/nm-network-manager")
configure_package_config_file(
   "${CMAKE_CURRENT_SOURCE_DIR}/cmake/nm-network-managerConfig.cmake.in"
   "${PROJECT_BINARY_DIR}/find_package/nm-network-managerConfig.cmake"
   INSTALL_DESTINATION "${NM_NETWORK_MANAGER_TARGET_CMAKE_DIR}"
   PATH_VARS
      ARXML_INSTALL_DIR
      DSL_INSTALL_DIR
)

# install the cmake find_package template files
install(
   FILES
      "${PROJECT_BINARY_DIR}/find_package/nm-network-managerConfig.cmake"
   DESTINATION "${NM_NETWORK_MANAGER_TARGET_CMAKE_DIR}"
   COMPONENT lib.dev
)

if (build_generated_code)
    # set generated code path
    set (GENERATED_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/_build/_gen")

    # generate com codes
    if(EXISTS ${RB_NM_CONFIG_FILE})
        message( STATUS ${RB_NM_CONFIG_FILE} )
        if (${CMAKE_SYSTEM_NAME} MATCHES "QNX")
            execute_process (COMMAND ${VRTE_FS_PROCESSOR_CLI_EXE} -b ${RB_NM_CONFIG_FILE} -fp **.arxml comapi -ftl ${COM_FTL_DIR} -o ${GENERATED_SOURCE_DIR})
        elseif(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
            execute_process (COMMAND ${VRTE_FS_PROCESSOR_CLI_EXE} -b ${RB_NM_CONFIG_FILE} -fp **.arxml comapi -ftl ${COM_FTL_DIR} -o ${GENERATED_SOURCE_DIR} RESULT_VARIABLE git_result)
        endif()
    else()
        message( FATAL_ERROR "Proxy and skeletons not generated!" )
    endif()

    # generate flatcfg header files
    generate_vrte_flatcfg_config_header()

    include_directories (_build/_gen/)

    add_subdirectory(source)
endif(build_generated_code)

# Add for BT Text Macro SEND_SIGTERM_TO_NM()
if (${CMAKE_SYSTEM_NAME} MATCHES "QNX")
    add_compile_definitions(NM_SYSTEM_NAME="QNX")
else()
    add_compile_definitions(NM_SYSTEM_NAME="Linux")
endif()


add_subdirectory(tests)

add_subdirectory(test_framework)
