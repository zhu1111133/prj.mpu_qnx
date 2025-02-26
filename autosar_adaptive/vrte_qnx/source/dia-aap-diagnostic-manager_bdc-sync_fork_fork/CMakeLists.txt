# @copyright 2017-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

cmake_minimum_required (VERSION 3.13)

# Determine MajorMinorPatch semantic version from git - used for PROJECT_VERSION
set(PROJECT_VERSION "0.1.0")
if(DEFINED ENV{GITVERSION_DOTNET_HOME})
   execute_process(
      COMMAND
         $ENV{GITVERSION_DOTNET_HOME}/dotnet-gitversion
         /config $ENV{GITVERSION_DOTNET_HOME}/GitVersion.yml
         /showvariable MajorMinorPatch
      WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
      OUTPUT_VARIABLE SemVer
      ERROR_VARIABLE GitVersionError
      RESULT_VARIABLE GitVersionExitCode
   )

   if(GitVersionExitCode)
      message(WARNING
         "Could not determine semantic versioning via GitVersion tool: "
         "${GitVersionError}"
      )
   else()
      string(STRIP "${SemVer}" PROJECT_VERSION)
   endif()
endif()

# Determine SemVer semantic version from git - used for rb-dm VersionInfo
if(DEFINED ENV{GITVERSION_DOTNET_HOME})
   execute_process(
      COMMAND
         $ENV{GITVERSION_DOTNET_HOME}/dotnet-gitversion
         /config $ENV{GITVERSION_DOTNET_HOME}/GitVersion.yml
         /showvariable SemVer
      WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
      OUTPUT_VARIABLE SemVer
      ERROR_VARIABLE GitVersionError
      RESULT_VARIABLE GitVersionExitCode
   )

   if(GitVersionExitCode)
      message(WARNING
         "Could not determine semantic versioning via GitVersion tool: "
         "${GitVersionError}"
      )
   else()
      string(STRIP "${SemVer}" SEMANTIC_VERSION)
   endif()
endif()

# Define CMake project
project (RB_DIAGNOSTIC_MANAGER
         LANGUAGES CXX
         VERSION ${PROJECT_VERSION} )

message(STATUS "Project name: ${PROJECT_NAME}")
message(STATUS "CMake for VRTE Diagnostic Manager Version ${PROJECT_VERSION}.")
message(STATUS "******************************************************************")
message(STATUS "CMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}")
message(STATUS "CMAKE_SOURCE_DIR=${CMAKE_SOURCE_DIR}")
message(STATUS "PROJECT_SOURCE_DIR=${PROJECT_SOURCE_DIR}")
message(STATUS "RB_DIAGNOSTIC_MANAGER_SOURCE_DIR=${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}")
message(STATUS "RB_DIAGNOSTIC_MANAGER_BINARY_DIR=${RB_DIAGNOSTIC_MANAGER_BINARY_DIR}")
message(STATUS "")

# used in cmake file of lib rb-diag to determine, if build is in context of project using this cmake file
set(RB_DIAGNOSTIC_MANAGER_FULL_BUILD TRUE)

# Add our modules to the path and include common project setup
list(APPEND CMAKE_MODULE_PATH "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/cmake")
include(CommonProjectSetup)

set (CUSTOM_UNITTEST_EXEC_POSTFIX                   "_BinUt" CACHE STRING "Postfix added to UnitTest executable")

option (VERBOSE_OUTPUT                              "Setting the built output to be verbose"                             ON)
option (BUILD_UT_CREATE_SCRIPT_PER_CLASS            "BUILD_UT_CREATE_SCRIPT_PER_CLASS [default: OFF]"                    ON)
option (USE_FLAT_LIB_INSTALL                        "Install shared objects under /lib instead of /lib/<projectname>/"   ON)
option (SDK_INSTALL                                 "Install headers as well as the binaries"                           OFF)
option (BUILD_DIA_COREPLUGIN_COMMAND                "BUILD_DIA_COREPLUGIN_COMMAND [default: OFF]"                       OFF)
option (BUILD_DIA_COREADAPTER_TRACE                 "BUILD_DIA_COREADAPTER_TRACE [default: OFF]"                        OFF)
option (BUILD_DIA_COREPLUGIN_UPDOWNLOAD             "BUILD_DIA_COREPLUGIN_UPDOWNLOAD [default: OFF]"                    OFF)
option (BUILD_DIA_COREPLUGIN_DYNAMIC_LOADER         "BUILD_DIA_COREPLUGIN_DYNAMIC_LOADER [default: ON]"                 OFF)
option (BUILD_DIA_PLUGIN_PERSISTENCE                "BUILD_DIA_PLUGIN_PERSISTENCE [default: ON"                          ON)
option (BUILD_DIA_COREPLUGIN_ROE                    "BUILD_DIA_COREPLUGIN_ROE [default: ON]"                             ON)
option (BUILD_DIA_COREPLUGIN_SRVHDL_INTERNAL        "BUILD_DIA_COREPLUGIN_SRVHDL_INTERNAL [default: OFF]"               OFF)
option (BUILD_DIA_COREADAPTER_APP_STATE_MANAGEMENT  "BUILD_DIA_COREADAPTER_APP_STATE_MANAGEMENT [default: OFF]"         OFF)
option (DO_STRIP                                    "DO_STRIP [default: OFF]"                                           OFF)
option (ENABLE_VERBOSE_TRACES                       "ENABLE_VERBOSE_TRACES [default: OFF]"                              OFF)
option(DEMSERVICES_HANDLER_SUPPORTED                "Support for DEM services 0x19, 0x14, 0x85 as ISO services [default: OFF]"       OFF)

if(ENABLE_VERBOSE_TRACES)
   add_compile_definitions(DIA_ENABLE_DBG_TRACE)
endif()

option (BUILD_SHARED_LIBS "Build using shared libraries" ON)

set(VRTE_SMC_FILE "smc-4.8.0-x86-linux64")
find_program(SMC_TOOL_BIN NAMES ${VRTE_SMC_FILE} PATHS $ENV{SMC_GENERATOR_PATH} ${CONAN_SMC-GENERATOR_ROOT} NO_DEFAULT_PATH REQUIRED)

find_package(per-lib CONFIG REQUIRED)
if(PER_LIB_FOUND)
   message(STATUS "per-lib found")
else()
   message(FATAL_ERROR "per-lib not found")
endif()

enable_testing()

find_package (Python3 3.6 COMPONENTS Interpreter REQUIRED)
if(Python3_FOUND)
   message(STATUS "Python3 found, Python3_EXECUTABLE=${Python3_EXECUTABLE}")
else()
   message(FATAL_ERROR "Python3 not found")
endif()

message(STATUS "Build rb-diag")
add_subdirectory(libs/rb-diag)

message(STATUS "Build DIA Plugins")

set(RB_DIAGNOSTIC_MANAGER_LIB_DEM_BASE         dia_coreplugin_dem_base        CACHE INTERNAL "")
set(RB_DIAGNOSTIC_MANAGER_LIB_DEM_SRVHDL       dia_coreplugin_dem_srvhdl      CACHE INTERNAL "")
set(RB_DIAGNOSTIC_MANAGER_LIB_DOIP             dia_coreplugin_doip            CACHE INTERNAL "")
set(RB_DIAGNOSTIC_MANAGER_LIB_ECURESET         dia_coreplugin_ecureset        CACHE INTERNAL "")
set(RB_DIAGNOSTIC_MANAGER_LIB_ENGINE           dia_coreplugin_engine          CACHE INTERNAL "")
set(RB_DIAGNOSTIC_MANAGER_LIB_PROPS            dia_coreplugin_props           CACHE INTERNAL "")
set(RB_DIAGNOSTIC_MANAGER_LIB_ROE              dia_coreplugin_roe             CACHE INTERNAL "")
set(RB_DIAGNOSTIC_MANAGER_LIB_PERSISTENCE      dia_plugin_persistence         CACHE INTERNAL "")
set(RB_DIAGNOSTIC_MANAGER_LIB_ROUTINES         dia_coreplugin_routines        CACHE INTERNAL "")
set(RB_DIAGNOSTIC_MANAGER_LIB_SECURITY         dia_coreplugin_security        CACHE INTERNAL "")
set(RB_DIAGNOSTIC_MANAGER_LIB_UDD              dia_coreplugin_udd             CACHE INTERNAL "")
set(RB_DIAGNOSTIC_MANAGER_LIB_UPDOWNLOAD       dia_coreplugin_updownload      CACHE INTERNAL "")
set(RB_DIAGNOSTIC_MANAGER_LIB_UKERNEL          dia_ukernel                    CACHE INTERNAL "")
set(DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_EXTENDED_UDSSERVICES_PLUGIN rb-dm-extended-udsservices-vrte CACHE INTERNAL "")


set(DIA_DIAGNOSTIC_MANAGER_LIB_ARACOM_SERVICE_INTERFACES rb-dm-service-interfaces-vrte    CACHE INTERNAL "")

set(DIA_DIAGNOSTIC_MANAGER_TARGET_CMAKE_DIR "lib/cmake/${REPONAME}")

include_directories( ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/inc
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/common
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dcm
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_dem_base
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_dem_srvhdl
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_ecureset
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_engine
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_props
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_roe
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_routines
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_security
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_plugin_persistence
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_udd
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_ukernel
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_dcm
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_dcm/dia_vrteplugin_dcm_proxy_wrappers
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_dcm/dia_vrteplugin_dcm_proxy_wrappers/gen
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_dcm/dia_vrteplugin_dcm_srvhandlers
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_dem
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_extended_udsservices
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/src
)

add_subdirectory(libs/dia_vrte_aracom_service_interfaces)

# add uCore sources
add_subdirectory(libs/core/src)

# add the next two lines to solve an SCA warning that different versions of EventRecordData
# (EventRecordData_v0 and EventRecordData_v1) are conflicting, because Astree seems to find a
# way, where FeatureToggle::FEATURE_DEM_EVENT_RECORD_DATA_V1 is true for some include paths
# and false for other include paths. With these two compile_definitions, Astree will not find
# an include path where this feature toggle is false anymore, i.e. the conflict is gone.
target_compile_definitions (dia_coreplugin_engine PUBLIC DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1=1)
target_compile_definitions (dia_coreplugin_dem_base PUBLIC DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1=1)

# add uCore UTs to ut target
if(NOT TARGET ut)
   add_custom_target(ut)
endif()
add_dependencies(ut dia_ucore_uts)

add_subdirectory(libs/dia_vrteplugin_dcm)
add_subdirectory(libs/dia_vrte_rbdiag_diagnosticservices)
add_subdirectory(libs/dia_vrteplugin_dem)
add_subdirectory(libs/dia_vrte_flatcfg)
add_subdirectory(libs/dia_vrteplugin_rbdiag_udsservices)
add_subdirectory(libs/dia_vrteplugin_rbdiag_eventmanagement)
add_subdirectory(libs/dia_vrteplugin_extended_udsservices)

# The subdirectory src contains the CMakeLists.txt which builds the
# rb-dm executable including the main function.
add_subdirectory(src)

# Plugin loading mechanism:
# These plugins are loaded on startup without auto discovery.
target_link_libraries(${RB_DIAGNOSTIC_MANAGER_RB_DM} PRIVATE
    -Wl,--no-as-needed
    ${RB_DIAGNOSTIC_MANAGER_LIB_DEM_BASE}
    ${RB_DIAGNOSTIC_MANAGER_LIB_DOIP}
    ${RB_DIAGNOSTIC_MANAGER_LIB_ENGINE}
    ${RB_DIAGNOSTIC_MANAGER_LIB_DEM_SRVHDL}
    ${RB_DIAGNOSTIC_MANAGER_LIB_ECURESET}
    ${RB_DIAGNOSTIC_MANAGER_LIB_PROPS}
    ${RB_DIAGNOSTIC_MANAGER_LIB_ROE}
    ${RB_DIAGNOSTIC_MANAGER_LIB_ROUTINES}
    ${RB_DIAGNOSTIC_MANAGER_LIB_SECURITY}
    ${RB_DIAGNOSTIC_MANAGER_LIB_UDD}
    ${RB_DIAGNOSTIC_MANAGER_LIB_PERSISTENCE}
    ${RB_DIAGNOSTIC_MANAGER_LIB_UKERNEL}
    ${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_EXTENDED_UDSSERVICES_PLUGIN}
    rb-dm-dcm-vrte
    rb-dm-dem-vrte
    rb-dm-flatcfg
    rb-dm-rbdiag-udsservices-vrte
    rb-dm-rbdiag-eventmanagement-vrte
    -Wl,--as-needed
)

# add target specific compile options / defines
include (TargetCompileDefinitions.cmake)

set(DIA_DIAGNOSTIC_MANAGER_DAEMON_MANIFEST_ARXMLS
   ${DIA_DIAGNOSTIC_MANAGER_GENERIC_INTERFACES_ARXMLS}
   "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/arxml/${ARA_VERSION}/dia-diagnostic-manager-dia_vrteplugin_dcm.arxml"
   "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/arxml/${ARA_VERSION}/dia-diagnostic-manager-dia_vrteplugin_dem.arxml"
   "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/arxml/${ARA_VERSION}/dia-diagnostic-manager-dia_vrteplugin_rbdiag_eventmanagement.arxml"
   "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/arxml/${ARA_VERSION}/dia-diagnostic-manager-dia_vrteplugin_rbdiag_udsservices.arxml"
   "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/arxml/${ARA_VERSION}/dia-diagnostic-manager-rb_dm-executable.arxml"
   "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/arxml/${ARA_VERSION}/dia-diagnostic-manager-dia_vrteplugin_extended_udsservices.arxml"
   "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/arxml/${ARA_VERSION}/dia-diagnostic-manager-dia_vrteplugin_extended_udsservices_interfaces.arxml"
   CACHE INTERNAL ""
)

# Test apps
add_subdirectory(${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/apps)

# create a target named "devbt" which combines the targets "bt" and "install/strip"
# target "bt" builds the test apps
# -> use case for BT development
add_custom_target(devinstall
   COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target install/strip
   JOB_SERVER_AWARE TRUE
)
if(NOT TARGET bt)
    add_custom_target(bt)
endif()
if(NOT TARGET devbt)
    add_custom_target(devbt)
endif()
add_dependencies(devbt bt devinstall)

# Unit tests
# must be added at the end that UT files are at the end in compile_commands.json
# -> SCA filtering works as expected
add_subdirectory(${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT)

# Component tests
include(VrteCt)
add_subdirectory(${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_CT)

add_custom_target (Generate_BT_Spec ALL
   COMMAND ${Python3_EXECUTABLE} tests/VRTE_BT/script_convert_py_to_rst/dia_convert_to_rst.py
   WORKING_DIRECTORY ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}
   COMMENT "Generating rst files ..."
)

# copy the arxml file to share/arxml/base
set(ARXML_INSTALL_DIR "share/arxml/base/${REPONAME}" CACHE INTERNAL "")
install(
   DIRECTORY arxml/${ARA_VERSION}/
   DESTINATION "${ARXML_INSTALL_DIR}"
   COMPONENT lib.dev
   FILES_MATCHING
      PATTERN "*.arxml"
)

# copy the DEXT update script to share/dextUpdateScript
set(DEXT_UPDATE_SCRIPT_INSTALL_DIR "share/dextUpdateScript" CACHE INTERNAL "")
install(
   DIRECTORY tools/dextUpdateScript/
   DESTINATION "${DEXT_UPDATE_SCRIPT_INSTALL_DIR}"
   COMPONENT lib.dev
)

# Install CommunicationDeployment generator to share/arxml/src/generator/dia
set(${REPONAME}_COMMUNICATION_DEPLOYMENT_GENERATOR
      "${CMAKE_CURRENT_SOURCE_DIR}/src/generator/dia/CommunicationDeployment.java"
   CACHE INTERNAL "CommunicationDeployment generator for ${REPONAME}"
)
set(COMMUNICATION_DEPLOYMENT_GENERATOR_INSTALL_DIR "share/arxml/src/generator/dia")
install(
   FILES
      ${${REPONAME}_COMMUNICATION_DEPLOYMENT_GENERATOR}
   DESTINATION "${COMMUNICATION_DEPLOYMENT_GENERATOR_INSTALL_DIR}"
   COMPONENT lib.dev
)

# Set the variable where to find the DSLs for subdirectory builds
set(${REPONAME}_DSLS
      "${CMAKE_CURRENT_SOURCE_DIR}/etc/${ARA_VERSION}/ARADIAGD.ecucfgdsl"
      "${CMAKE_CURRENT_SOURCE_DIR}/etc/${ARA_VERSION}/LIBARADIAG.ecucfgdsl"
   CACHE INTERNAL "EcucfgDsl files for ${REPONAME}"
)
# Where to install DSL files
set(DSL_INSTALL_DIR "studioartifacts/dsls")
# Install the DSL files to studioartifacts
install(
   FILES
      ${${REPONAME}_DSLS}
   DESTINATION "${DSL_INSTALL_DIR}"
   COMPONENT lib.dev
)

# Where to install FTL files
set(FTL_INSTALL_DIR "studioartifacts/ftls")
# Install the FTL files to studioartifacts
install(
   DIRECTORY ${${REPONAME}_FTL_DIR}/
   DESTINATION "${FTL_INSTALL_DIR}"
   COMPONENT lib.dev
   FILES_MATCHING
      PATTERN "*.ftl"
)

# CMake config files
include(CMakePackageConfigHelpers)

set(dia-diagnostic-manager_DIR "${PROJECT_BINARY_DIR}/find_package/" CACHE INTERNAL "dia-diagnostic-manager package path")
set(DIA_DIAGNOSTIC_MANAGER_SOURCE_BUILD TRUE CACHE INTERNAL "dia-diagnostic-manager build status repo")

configure_package_config_file(
   "${CMAKE_CURRENT_SOURCE_DIR}/cmake/dia-diagnostic-managerConfig.cmake.in"
   "${PROJECT_BINARY_DIR}/find_package/${REPONAME}Config.cmake"
   INSTALL_DESTINATION "${DIA_DIAGNOSTIC_MANAGER_TARGET_CMAKE_DIR}"
   PATH_VARS
      ARXML_INSTALL_DIR
      DSL_INSTALL_DIR
      FTL_INSTALL_DIR
      COMMUNICATION_DEPLOYMENT_GENERATOR_INSTALL_DIR
)

write_basic_package_version_file(
   "${PROJECT_BINARY_DIR}/find_package/${REPONAME}ConfigVersion.cmake"
   COMPATIBILITY AnyNewerVersion
)

install(
   EXPORT dia-diagnostic-managerTargets
   NAMESPACE dia-diagnostic-manager::
   DESTINATION "${DIA_DIAGNOSTIC_MANAGER_TARGET_CMAKE_DIR}"
   COMPONENT lib.dev
)

# install the cmake find_package template files
install(
   FILES
      "${PROJECT_BINARY_DIR}/find_package/${REPONAME}Config.cmake"
      "${PROJECT_BINARY_DIR}/find_package/${REPONAME}ConfigVersion.cmake"
      "${CMAKE_CURRENT_SOURCE_DIR}/cmake/VrteDiaTypedApi.cmake"
   DESTINATION "${DIA_DIAGNOSTIC_MANAGER_TARGET_CMAKE_DIR}"
   COMPONENT lib.dev
)

# install the example application to share/example
set(EXAMPLE_INSTALL_DIR "share/example" CACHE INTERNAL "")
install(
   DIRECTORY example/
   DESTINATION "${EXAMPLE_INSTALL_DIR}"
   COMPONENT lib.dev
)
