# @file ucm-vpkgmanager-supp.cmake
# @copyright 2025 DENSO Corporation. All rights reserved.

################################################################################
## CMake minimum version
################################################################################

message(STATUS "Loading ${PROJECT_NAME}-supp.cmake file...")

################################################################################
## Define a string variable in cache
################################################################################
macro(ucm_cache_string _variable _type _default)
  if(NOT DEFINED ${_variable})
    set(${_variable} "${_default}" CACHE ${_type} "" FORCE)
    message(STATUS "Set new CACHE variable [${_variable}:${_type} == ${${_variable}}]")
  else(NOT DEFINED ${_variable})
    set(${_variable} "${${_variable}}" CACHE ${_type} "" FORCE)
    message(STATUS "Set old CACHE variable [${_variable}:${_type} == ${${_variable}}]")
  endif(NOT DEFINED ${_variable})
endmacro()

################################################################################
## Include standard CMake modules
################################################################################
include(GNUInstallDirs)
include(FindPythonInterp)
include(CheckSymbolExists)
include(CMakePrintHelpers)
include(CheckCXXSymbolExists)
include(CheckCSourceCompiles)
include(CMakeDependentOption)
include(CheckCXXSourceCompiles)
include(CMakePackageConfigHelpers)
include(FindPackageHandleStandardArgs)

################################################################################
## Build modifying flags
################################################################################
option(DO_COVERAGE              "Perform Code Coverage"  ON)
ucm_cache_string(ARA_VERSION    STRING  "ar-21-11")
set(AUTOSAR_VERSION "2111" CACHE STRING "")

find_package(Git)
if(GIT_FOUND)
    execute_process(
        COMMAND ${GIT_EXECUTABLE} rev-parse HEAD
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
        OUTPUT_VARIABLE GIT_HASH
        ERROR_QUIET
        OUTPUT_STRIP_TRAILING_WHITESPACE)
else()
    set(GIT_HASH "UNTRACKED_RELEASE")
endif()
message(STATUS "GIT hash: ${GIT_HASH}")

################################################################################
## Find packages from other Function clusters
################################################################################
find_package(ucms-platform-if CONFIG REQUIRED) # nothing to print
find_package(core-types CONFIG REQUIRED) # Version printed
find_package(log-framework-if CONFIG REQUIRED) # Version printed
message(STATUS "LOG_FRAMEWORK_IF_FOUND found!")
message(STATUS "LOG_FRAMEWORK_IF_INCLUDE_DIRS: $LOG_FRAMEWORK_IF_INCLUDE_DIRS}")
message(STATUS "LOG_FRAMEWORK_IF_LIBRARY_DIRS: ${LOG_FRAMEWORK_IF_LIBRARY_DIRS}")
message(STATUS "LOG_FRAMEWORK_IF_LIBRARIES: ${LOG_FRAMEWORK_IF_LIBRARIES}")

find_package(log-dlt-lib CONFIG REQUIRED) # Version printed
message(STATUS "LOG_DLT_LIB found!")
message(STATUS "LOG_DLT_LIB_VERSION       : ${LOG_DLT_LIB_VERSION}")
message(STATUS "LOG_DLT_LIB_LIBRARIES     : ${LOG_DLT_LIB_LIBRARIES}")
message(STATUS "LOG_DLT_LIB_INCLUDE_DIRS  : ${LOG_DLT_LIB_INCLUDE_DIRS}")
message(STATUS "LOG_DLT_LIB_LIBRARY_DIRS  : ${LOG_DLT_LIB_LIBRARY_DIRS}")

find_package(com-communication-manager CONFIG REQUIRED) # version not yet available
message(STATUS "com-communication-manager_INCLUDE_DIRS: ${com-communication-manager_INCLUDE_DIRS}")
message(STATUS "COM_COMMUNICATION_MANAGER_TEMPLATES_DIR: ${com-communication-manager_TEMPLATES_DIR}")

find_package(exm-executionclient-lib CONFIG REQUIRED) # version not yet available
message(STATUS "EXM_EXECUTIONCLIENT_LIB found!")
message(STATUS "EXM_EXECUTIONCLIENT_LIB_VERSION       : ${EXM_EXECUTIONCLIENT_LIB_VERSION}")
message(STATUS "EXM_EXECUTIONCLIENT_LIB_LIBRARIES     : ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}")
message(STATUS "EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS  : ${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS}")
message(STATUS "EXM_EXECUTIONCLIENT_LIB_LIBRARY_DIRS  : ${EXM_EXECUTIONCLIENT_LIB_LIBRARY_DIRS}")

find_package(crypto CONFIG REQUIRED) # Version printed
find_package(vrte_crc_lib CONFIG REQUIRED) # version not yet available

find_package(safe-json-parser-lib CONFIG REQUIRED) # version not yet available
message(STATUS "SAFE_JSON_PARSER_LIB_INCLUDE_DIRS: ${SAFE_JSON_PARSER_LIB_INCLUDE_DIRS}")
message(STATUS "SAFE_JSON_PARSER_LIB_LIBRARY_DIRS: ${SAFE_JSON_PARSER_LIB_LIBRARY_DIRS}")
message(STATUS "SAFE_JSON_PARSER_LIB_LIBRARIES: ${SAFE_JSON_PARSER_LIB_LIBRARIES}")

find_package(per-lib CONFIG REQUIRED) # version not yet available
message(STATUS "PER_LIB_LIBRARIES: ${PER_LIB_LIBRARIES}")
message(STATUS "PER_LIB_DSLS: ${per-lib_DSLS}")
message(STATUS "PER_LIB_INCLUDE_DIRS: ${PER_LIB_INCLUDE_DIRS}")

find_package(flatcfg-lib REQUIRED) # version not yet available

find_package(ucms-safe-tar REQUIRED) # Version printed

find_package(idsm)
if(idsm_FOUND MATCHES 1)
  message(STATUS "${IDSM_INCLUDE_DIRS}")
  message(STATUS "${IDSM_LIBRARIES}")
elseif(NOT idsm_FOUND MATCHES 1)
  message("External library IdsM not found. IdsM will not be included in UCMM")
endif()

include("${CMAKE_CURRENT_LIST_DIR}/ucm-vpkgmanager-flags.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/VrteFsCliApi.cmake")

message(STATUS "Loading ${PROJECT_NAME}-supp.cmake file...Done.")
