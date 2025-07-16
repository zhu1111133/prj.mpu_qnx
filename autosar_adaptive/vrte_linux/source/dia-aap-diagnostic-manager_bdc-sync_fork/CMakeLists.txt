# @copyright 2017-2023 Robert Bosch GmbH. All rights reserved.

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
         LANGUAGES CXX C
         VERSION ${PROJECT_VERSION} )

message(STATUS "Project name: ${PROJECT_NAME}")
message(STATUS "CMake for VRTE Diagnostic Manager Version ${PROJECT_VERSION}.")
message(STATUS "******************************************************************")
message(STATUS "CMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}")
message(STATUS "CMAKE_SOURCE_DIR=${CMAKE_SOURCE_DIR}")
message(STATUS "PROJECT_SOURCE_DIR=${PROJECT_SOURCE_DIR}")
message(STATUS "RB_DIAGNOSTIC_MANAGER_SOURCE_DIR=${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}")
message(STATUS "RB_DIAGNOSTIC_MANAGER_BIN_DIR=${RB_DIAGNOSTIC_MANAGER_BINARY_DIR}")
message(STATUS "")

set(REPONAME "dia-diagnostic-manager")

# Set the variable where to find the FTLs for subdirectory builds
set(${REPONAME}_FTL_DIR
      "${CMAKE_CURRENT_SOURCE_DIR}/etc/ftls"
   CACHE INTERNAL "Code generation template files for ${REPONAME}"
)

# Add our modules to the path
list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_EXTENSION OFF)

# Generator expression to check for compilers that support -Werror
set(COMPILER_SUPPORTS_WERROR $<OR:$<CXX_COMPILER_ID:QCC>,$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>,$<CXX_COMPILER_ID:GNU>>)

# Allow usage of deprecated APIs with a warning instead of error.
# This is to have a transition period if some API that we depend on gets deprecated.
add_compile_options(
   "$<${COMPILER_SUPPORTS_WERROR}:-Wno-error=deprecated-declarations>"
)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/gen)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_INSTALL_LIBDIR ${REPONAME}/lib)
set(CMAKE_INSTALL_BINDIR ${REPONAME}/bin)

set(CUSTOM_CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin CACHE FILEPATH "Path were runtime will be stored")
set(CUSTOM_CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib CACHE FILEPATH "Path were all libraries will be stored")

# Export compile commands to help other tools (e.g. Intellisense, SCA)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set (BUILD_COVERAGE                                 "none" CACHE STRING "Which coverage instrumentation to use (none, ctc or gcov) [default: none]")
set_property (CACHE BUILD_COVERAGE PROPERTY STRINGS "none" "ctc" "gcov")
set (CUSTOM_UNITTEST_EXEC_POSTFIX                   "_BinUt" CACHE STRING "Postfix added to UnitTest executable")

option (BUILD_TESTING                               "BUILD_TESTING [default: OFF]"                                      OFF)
option (VERBOSE_OUTPUT                              "Setting the built output to be verbose"                             ON)
option (BUILD_UT_CREATE_SCRIPT_PER_CLASS            "BUILD_UT_CREATE_SCRIPT_PER_CLASS [default: OFF]"                    ON)
option (USE_FLAT_LIB_INSTALL                        "Install shared objects under /lib instead of /lib/<projectname>/"   ON)
option (SDK_INSTALL                                 "Install headers as well as the binaries"                           OFF)
option (BUILD_DIA_COREPLUGIN_COMMAND                "BUILD_DIA_COREPLUGIN_COMMAND [default: OFF]"                       OFF)
option (BUILD_DIA_COREADAPTER_TRACE                 "BUILD_DIA_COREADAPTER_TRACE [default: OFF]"                        OFF)
option (BUILD_DIA_COREPLUGIN_UPDOWNLOAD             "BUILD_DIA_COREPLUGIN_UPDOWNLOAD [default: OFF]"                    OFF)
option (BUILD_DIA_COREPLUGIN_DYNAMIC_LOADER         "BUILD_DIA_COREPLUGIN_DYNAMIC_LOADER [default: ON]"                 OFF)
option (BUILD_DIA_COREPLUGIN_ROE                    "BUILD_DIA_COREPLUGIN_ROE [default: ON]"                             ON)
option (BUILD_DIA_COREADAPTER_APP_STATE_MANAGEMENT  "BUILD_DIA_COREADAPTER_APP_STATE_MANAGEMENT [default: OFF]"         OFF)
option (DO_STRIP                                    "DO_STRIP [default: OFF]"                                           OFF)
option (do_TestApps                                 "do_TestApps [default: ON]"                                          ON)
option (ENABLE_VERBOSE_TRACES                       "ENABLE_VERBOSE_TRACES [default: OFF]"                              OFF)

set(ARA_VERSION "ar-21-11" CACHE STRING "ARA_VERSION to be used (ar-21-11) [default: ar-21-11]")
set_property(CACHE ARA_VERSION PROPERTY STRINGS "ar-21-11")

if(${BUILD_COVERAGE} STREQUAL "ctc" OR ${BUILD_COVERAGE} STREQUAL "gcov")
    #if used do_build_qnx.bat -u -i gcov or do_build_qnx.bat -u -i ctc
    message(STATUS "BUILD_COVERAGE ${BUILD_COVERAGE}")
    add_definitions(-DDIA_C_CTC_OPTION)
    add_compile_options(
      "$<${COMPILER_SUPPORTS_WERROR}:-Wno-error=unknown-pragmas>"
    )
elseif(${BUILD_COVERAGE} STREQUAL "none")
    #if used do_build_qnx.bat -u for example where we dont give -i <gcov/ctc>
    message(STATUS "The code coverage options are disabled")
else()
    #if something went wrong in the batch file since default value is "none""
    message(FATAL_ERROR "The code coverage flags must be gcov, ctc or none")
endif()

set(DIA_BUILD_DCM_DEM_TEST_APPS OFF)
if(do_TestApps)
  set(DIA_BUILD_DCM_DEM_TEST_APPS ON)
endif()
message(STATUS "do_TestApps ${do_TestApps}")
message(STATUS "DIA_BUILD_DCM_DEM_TEST_APPS ${DIA_BUILD_DCM_DEM_TEST_APPS}")

if(ENABLE_VERBOSE_TRACES)
   add_compile_definitions(DIA_ENABLE_DBG_TRACE)
endif()

# variant support for ARA version
if(${ARA_VERSION} STREQUAL "ar-21-11")
   add_compile_definitions(AR_21_11=1)
else()
   message(FATAL_ERROR "unsupported ARA_VERSION ${ARA_VERSION}")
endif()

set(CMAKE_C_USE_RESPONSE_FILE_FOR_OBJECTS 0)
set(CMAKE_CXX_USE_RESPONSE_FILE_FOR_OBJECTS 0)
set(DIA_VRTE_CONFIG_FILE_FORMAT "json")

# set build type to debug if no other build type was given
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
   message(STATUS "Setting build type to DEBUG as none was specified.")
   set(CMAKE_BUILD_TYPE DEBUG CACHE STRING "Choose the type of build." FORCE)
endif()

find_package(core-types CONFIG REQUIRED)
if(core-types_FOUND)
   message(STATUS "ara-core found")
   message(STATUS "core-types_INCLUDE_DIRS=${core-types_INCLUDE_DIRS}")
   message(STATUS "core-types_LIBRARIES=${core-types_LIBRARIES}")
   message(STATUS "core-types_VERSION=${core-types_VERSION}")
endif()

find_package(log-framework-if CONFIG REQUIRED)
if(LOG_FRAMEWORK_IF_FOUND)
   message(STATUS "log-framework-if found")
   message(STATUS "LOG_FRAMEWORK_IF_INCLUDE_DIRS=${LOG_FRAMEWORK_IF_INCLUDE_DIRS}")
   message(STATUS "LOG_FRAMEWORK_IF_LIBRARY_DIRS=${LOG_FRAMEWORK_IF_LIBRARY_DIRS}")
   message(STATUS "LOG_FRAMEWORK_IF_LIBRARIES=${LOG_FRAMEWORK_IF_LIBRARIES}")
else()
   message(FATAL_ERROR "log-framework-if not found")
endif()

find_package(exm-executionclient-lib CONFIG REQUIRED)
if(EXM_EXECUTIONCLIENT_LIB_FOUND)
   # ara::log is an implicit dependency of exm
   list(APPEND EXM_EXECUTIONCLIENT_LIB_LIBRARIES ${LOG_FRAMEWORK_IF_LIBRARIES})
   message(STATUS "exm-executionclient-lib found")
   message(STATUS "EXM_EXECUTIONCLIENT_LIB_LIBRARY_DIRS=${EXM_EXECUTIONCLIENT_LIB_LIBRARY_DIRS}")
   message(STATUS "EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS=${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS}")
   message(STATUS "EXM_EXECUTIONCLIENT_LIB_LIBRARIES=${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}")
else()
   message(FATAL_ERROR "exm-executionclient-lib not found")
endif()

find_package(per-lib CONFIG REQUIRED)
if(PER_LIB_FOUND)
   message(STATUS "per-lib found")
else()
   message(FATAL_ERROR "per-lib not found")
endif()

if(${DIA_VRTE_CONFIG_FILE_FORMAT} MATCHES "json")
   set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -D__DIA_CONFIG_FILE_JSON__")
   message(STATUS "DIA_VRTE_CONFIG_FILE_FORMAT=${CMAKE_CXX_FLAGS}")
endif()

enable_testing()

find_package(GTest 1.11 REQUIRED)
if(GTEST_FOUND)
   message(STATUS "GTEST_INCLUDE_DIRS=${GTEST_INCLUDE_DIRS}")
   message(STATUS "GTEST_LIBRARIES=${GTEST_LIBRARIES}")
   message(STATUS "GTEST_MAIN_LIBRARIES=${GTEST_MAIN_LIBRARIES}")
   message(STATUS "GTEST_BOTH_LIBRARIES=${GTEST_BOTH_LIBRARIES}")

   set(GMOCK_LIBRARIES GTest::gmock)
   message(STATUS "GMOCK_LIBRARIES=${GMOCK_LIBRARIES}")
else()
   message(FATAL_ERROR "gtest libraries not found")
endif()

find_package(com-communication-manager CONFIG REQUIRED)
if(com-communication-manager_FOUND)
   message(STATUS "com-communication-manager was found")
else()
   message(FATAL_ERROR "com-communication-manager was not found!")
endif()
message(STATUS "com-communication-manager_INCLUDE_DIRS: ${com-communication-manager_INCLUDE_DIRS}")
message(STATUS "com-communication-manager_LIBRARIES: ${com-communication-manager_LIBRARIES}")
message(STATUS "com-communication-manager_DIR: ${com-communication-manager_DIR}")

set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Os")
message (STATUS "Setting optimisation (-Os)")

set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror=return-type")

find_package (Python3 3.6 COMPONENTS Interpreter REQUIRED)
if(Python3_FOUND)
   message(STATUS "Python3 found, Python3_EXECUTABLE=${Python3_EXECUTABLE}")
else()
   message(FATAL_ERROR "Python3 not found")
endif()

set(CMAKE_THREAD_PREFER_PTHREAD TRUE)
set(THREADS_PREFER_PTHREAD_FLAG TRUE)

find_package(Threads REQUIRED)
if(Threads_FOUND)
   message(STATUS "Threads Found")
else()
   message(FATAL_ERROR "Threads not found")
endif()

set(DIA_DIAGNOSTIC_MANAGER_GENERIC_INTERFACES_ARXMLS
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/arxml/${ARA_VERSION}/dia-diagnostic-manager-rb-dm_dcm.arxml"
    CACHE INTERNAL ""
)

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
set(RB_DIAGNOSTIC_MANAGER_LIB_ROUTINES         dia_coreplugin_routines        CACHE INTERNAL "")
set(RB_DIAGNOSTIC_MANAGER_LIB_SECURITY         dia_coreplugin_security        CACHE INTERNAL "")
set(RB_DIAGNOSTIC_MANAGER_LIB_SRVHDL_INTERNAL  dia_coreplugin_srvhdl_internal CACHE INTERNAL "")
set(RB_DIAGNOSTIC_MANAGER_LIB_UDD              dia_coreplugin_udd             CACHE INTERNAL "")
set(RB_DIAGNOSTIC_MANAGER_LIB_UPDOWNLOAD       dia_coreplugin_updownload      CACHE INTERNAL "")
set(RB_DIAGNOSTIC_MANAGER_LIB_UKERNEL          dia_ukernel                    CACHE INTERNAL "")


set(DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DCM                  rb-dm-dcm-vrte                   CACHE INTERNAL "")
set(DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DEM                  rb-dm-dem-vrte                   CACHE INTERNAL "")
set(DIA_DIAGNOSTIC_MANAGER_LIB_ARACOM_SERVICE_INTERFACES rb-dm-service-interfaces-vrte    CACHE INTERNAL "")

set(DIA_DIAGNOSTIC_MANAGER_TARGET_CMAKE_DIR "lib/cmake/${REPONAME}")

include_directories( ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/inc
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/common
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dcm
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_dem_base
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_dem_srvhdl
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_doip
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_ecureset
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_engine
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_props
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_roe
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_routines
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_security
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_srvhdl_internal
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_coreplugin_udd
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/core/src/dia_ukernel
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_dcm
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_dcm/dia_vrteplugin_dcm_proxy_wrappers
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_dcm/dia_vrteplugin_dcm_proxy_wrappers/gen
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_dcm/dia_vrteplugin_dcm_srvhandlers
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrteplugin_dem
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/dia_vrte_dmconfig
                     ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/src
)

add_subdirectory(libs/dia_vrte_aracom_service_interfaces)

# add uCore sources
add_subdirectory(libs/core/src)

if (BUILD_TESTING)
   # add uCore UTs to ut target

   if(NOT TARGET ut)
      add_custom_target(ut)
   endif()

   add_dependencies(ut dia_ukernel_UT)
   add_dependencies(ut dia_coreplugin_dem_base_UT)
   add_dependencies(ut dia_coreplugin_dem_srvhdl_UT)
   add_dependencies(ut dia_coreplugin_doip_UT)
   add_dependencies(ut dia_coreplugin_ecureset_UT)
   add_dependencies(ut dia_coreplugin_engine_UT)
   add_dependencies(ut dia_coreplugin_props_UT)
   add_dependencies(ut dia_coreplugin_roe_UT)
   add_dependencies(ut dia_coreplugin_routines_UT)
   add_dependencies(ut dia_coreplugin_security_UT)
   add_dependencies(ut dia_coreplugin_srvhdl_internal_UT)
   add_dependencies(ut dia_coreplugin_udd_UT)
endif()


add_subdirectory(libs/dia_vrteplugin_dcm)
add_subdirectory(libs/dia_vrteplugin_dem)
add_subdirectory(libs/dia_vrte_dmconfig)
add_subdirectory(libs/dia_vrte_flatcfg)
add_subdirectory(libs/dia_vrteplugin_rbdiag_udsservices)
add_subdirectory(libs/dia_vrteplugin_rbdiag_eventmanagement)

# The subdirectory src contains the CMakeLists.txt which builds the
# rb-dm executable including the main function.
add_subdirectory(src)

# Plugin loading mechanism:
# These plugins are loaded on startup without auto discovery.
target_link_libraries(${RB_DIAGNOSTIC_MANAGER_RB_DM}
    -Wl,--no-as-needed
    #${RB_DIAGNOSTIC_MANAGER_LIB_DEM_BASE}
    ${RB_DIAGNOSTIC_MANAGER_LIB_DEM_BASE}
    ${RB_DIAGNOSTIC_MANAGER_LIB_DOIP}
    ${RB_DIAGNOSTIC_MANAGER_LIB_ENGINE}
    ${RB_DIAGNOSTIC_MANAGER_LIB_DEM_SRVHDL}
    ${RB_DIAGNOSTIC_MANAGER_LIB_ECURESET}
    ${RB_DIAGNOSTIC_MANAGER_LIB_PROPS}
    ${RB_DIAGNOSTIC_MANAGER_LIB_ROE}
    ${RB_DIAGNOSTIC_MANAGER_LIB_ROUTINES}
    ${RB_DIAGNOSTIC_MANAGER_LIB_SECURITY}
    ${RB_DIAGNOSTIC_MANAGER_LIB_SRVHDL_INTERNAL}
    ${RB_DIAGNOSTIC_MANAGER_LIB_UDD}
    #${RB_DIAGNOSTIC_MANAGER_LIB_UPDOWNLOAD}
    ${RB_DIAGNOSTIC_MANAGER_LIB_UKERNEL}
    ${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DCM}
    ${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DEM}
    ${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DMCONFIG}
    ${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_FLATCFG}
    ${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_RBDIAG_UDSSERVICES}
    ${DIA_DIAGNOSTIC_MANAGER_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT}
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
   CACHE INTERNAL ""
)


# Test apps
if(${DIA_BUILD_DCM_DEM_TEST_APPS})
   add_subdirectory(${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/rbdiag_udsservices_test_app)
   add_subdirectory(${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/rbdiag_service_validation_test_app)
   add_subdirectory(${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/rbdiag_eventmanagement_test_app)
   add_subdirectory(${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/tester_present_event_test_app)
endif()

# Unit tests
include(VrteUt)
add_subdirectory(${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT)

# Component tests
include(VrteCt)
add_subdirectory(${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_CT)

add_custom_target (Generate_BT_Spec ALL
   COMMAND ${Python3_EXECUTABLE} tests/VRTE_BT/script_convert_py_to_rst/dia_convert_to_rst.py
   WORKING_DIRECTORY ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}
   COMMENT "Generating rst files ..."
)

# copy the arxml file to share/arxml
set(ARXML_INSTALL_DIR "share/arxml" CACHE INTERNAL "")
install(
   DIRECTORY arxml/${ARA_VERSION}/
   DESTINATION "${ARXML_INSTALL_DIR}"
   COMPONENT lib.dev
   FILES_MATCHING
      PATTERN "*.arxml"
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
