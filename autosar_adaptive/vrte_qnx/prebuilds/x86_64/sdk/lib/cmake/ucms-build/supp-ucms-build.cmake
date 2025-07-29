## ============================================================================
## Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
##
## The reproduction, distribution and utilization of this document as well as
## the communication of its contents to others without explicit authorization
## is prohibited. Offenders will be held liable for the payment of damages.
##
## All rights reserved in the event of the grant of a patent,
## utility model or design.
## ============================================================================

################################################################################
## The UCMS build package supplementary CMake module: Start
################################################################################
message(STATUS)
message(STATUS "Loading 'supp-ucms-build.cmake' file...")
message(STATUS)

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
## Define a string variable in cache
################################################################################
macro(ucms_cache_string _variable _type _default)
  if(NOT DEFINED ${_variable})
    set(${_variable} "${_default}" CACHE ${_type} "" FORCE)
    message(STATUS "Set new CACHE variable [${_variable}:${_type} == ${${_variable}}]")
  else(NOT DEFINED ${_variable})
    set(${_variable} "${${_variable}}" CACHE ${_type} "" FORCE)
    message(STATUS "Set old CACHE variable [${_variable}:${_type} == ${${_variable}}]")
  endif(NOT DEFINED ${_variable})
endmacro()

################################################################################
## Define build target
################################################################################
macro(ucm_def_build_target _target _component)
  add_custom_target(build_${_target})
  add_custom_target(install_${_target}
    COMMAND "${CMAKE_COMMAND}"
            --install .
            --component=${_component}
    COMMENT "Install UCMS ${_target} / ${_component}"
    DEPENDS build_${_target}
  )
endmacro()

################################################################################
## Build modifying flags
################################################################################
# Ref: https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-Infrastructure/architecture_vrte_dev_infra/rst/08_crosscutting_concepts/fc_conan_packages.html
option(VRTE_SW  "Build [SW Package]"                 ON )
option(VRTE_UT  "Build [Unit Tests]"                 ON )
option(VRTE_CT  "Build [Component Tests package]"    ON )
option(VRTE_BT  "Build [Binary Tests package]"       ON )

if("x${CMAKE_BUILD_TYPE}" MATCHES "xDebug" OR "x${CMAKE_BUILD_TYPE}" MATCHES "xRelWithDebInfo")
  option(UCMS_STRIP_SW                "String SW binaries"                                OFF )
  option(UCMS_STRIP_UT                "String UT binaries"                                OFF )
  option(UCMS_STRIP_CT                "String CT binaries"                                OFF )
  option(UCMS_STRIP_BT                "String BT binaries"                                OFF )
else("x${CMAKE_BUILD_TYPE}" MATCHES "xDebug" OR "x${CMAKE_BUILD_TYPE}" MATCHES "xRelWithDebInfo")
  option(UCMS_STRIP_SW                "String SW binaries"                                ON )
  option(UCMS_STRIP_UT                "String UT binaries"                                ON )
  option(UCMS_STRIP_CT                "String CT binaries"                                ON )
  option(UCMS_STRIP_BT                "String BT binaries"                                ON )
endif("x${CMAKE_BUILD_TYPE}" MATCHES "xDebug" OR "x${CMAKE_BUILD_TYPE}" MATCHES "xRelWithDebInfo")
option(UCMS_PEDANTIC_CPP            "Add -pedantic to CC flags"                         ON )
option(UCMS_CTC_COVERAGE            "Use CTC for code coverage"                         OFF )
option(UCMS_GNU_COVERAGE            "Use GCOV for code coverate"                        OFF )
option(UCMS_CHECK_HEADERS           "Check sanity of the header files"                  OFF )
option(UCMS_GTEST_SOURCES           "Enable Google Test for production sources"         OFF )
option(UCMS_GTEST_TESTING           "Enable Google Test framework for UT,CT,BT"         OFF )
option(UCMS_SYSLOG_ENABLE           "Enable use of OS system logger"                    ON  )
option(UCMS_ENABLE_DOXYGEN          "Enable doxygen generation"                         OFF )
option(UCMS_BUILD_EXAMPLES          "Build the examples under tests/"                   OFF )
option(UCMS_MEMCHECK_FUNCTIONS      "Build with memory checking"                        OFF )
option(UCMS_INSTRUMENT_FUNCTIONS    "Instrumented build for tests/"                     OFF )

cmake_dependent_option(UCMS_GTEST_TESTING "" OFF
  "NOT UCMS_GTEST_TESTING;NOT VRTE_UT;NOT VRTE_CT;NOT VRTE_BT" ON)

cmake_dependent_option(UCMS_GTEST_SOURCES "" OFF
  "NOT UCMS_GTEST_SOURCES;NOT UCMS_GTEST_TESTING;NOT VRTE_UT;NOT VRTE_CT;NOT VRTE_BT" ON)

cmake_dependent_option(UCMS_ENABLE_SOURCES "" OFF
    "NOT VRTE_SW;NOT VRTE_BT" ON)

cmake_dependent_option(UCMS_ENABLE_MOCKLIB "" OFF
    "NOT VRTE_SW;NOT VRTE_UT" ON)

cmake_dependent_option(UCMS_ENABLE_TESTING "" OFF
    "NOT VRTE_SW;NOT VRTE_CT;NOT VRTE_BT;NOT VRTE_UT" ON)

cmake_dependent_option(UCMS_ENABLE_TESTING_UT "" ON
    "UCMS_ENABLE_TESTING;VRTE_UT" OFF)

cmake_dependent_option(UCMS_ENABLE_TESTING_CT "" ON
    "UCMS_ENABLE_TESTING;VRTE_CT" OFF)

cmake_dependent_option(UCMS_ENABLE_TESTING_BT "" ON
    "UCMS_ENABLE_TESTING;VRTE_BT" OFF)

string(REGEX REPLACE "ar-([0-9][0-9])-[0-9][0-9]" "\\1" _ara_major ${ARA_VERSION})
string(REGEX REPLACE "ar-[0-9][0-9]-([0-9][0-9])" "\\1" _ara_minor ${ARA_VERSION})

ucms_cache_string(UCMS_CPPTYPES         STRING  "STDLIBC" )
ucms_cache_string(UCMS_MODULES_NUMBER   STRING  "8")
ucms_cache_string(UCMS_API_ARA_VERSION  STRING  "${_ara_major}${_ara_minor}")
ucms_cache_string(UCMS_STM_ARA_VERSION  STRING  "${_ara_major}${_ara_minor}")
ucms_cache_string(UCMS_PROJECT_VARIANT  STRING  "Plaform")
ucms_cache_string(VRTE_PROJECT_VARIANT  STRING  "Plaform")

# set(UCMS_MODULES_NUMBER 8
  # CACHE STRING "Number of modules UCMS supports for static linking")

if(NOT DEFINED UCMS_DEBUG_LEVEL)
  set(UCMS_DEBUG_LEVEL 2)
endif(NOT DEFINED UCMS_DEBUG_LEVEL)

################################################################################
## Extract Git SHA
################################################################################
IF(EXISTS ${CMAKE_SOURCE_DIR}/.git)
  FIND_PACKAGE(Git)
  IF(GIT_FOUND)
    EXECUTE_PROCESS(
      COMMAND ${GIT_EXECUTABLE} rev-parse HEAD
      WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
      OUTPUT_VARIABLE "GIT_COMMIT_HASH"
      ERROR_QUIET
      OUTPUT_STRIP_TRAILING_WHITESPACE)
    MESSAGE( STATUS "Git version: ${GIT_COMMIT_HASH}" )
  ELSE(GIT_FOUND)
    SET(GIT_COMMIT_HASH 0)
    MESSAGE( FATAL_ERROR "Git version not found, GIT_COMMIT_HASH set to 0" )
  ENDIF(GIT_FOUND)
ENDIF(EXISTS ${CMAKE_SOURCE_DIR}/.git)

################################################################################
## Find 3rd party packages and libraries
################################################################################
if(NOT DEFINED Doxygen_FOUND)
  find_package(Doxygen)
endif(NOT DEFINED Doxygen_FOUND)

if(NOT DEFINED Python_FOUND)
  find_package(Python COMPONENTS Interpreter)
endif(NOT DEFINED Python_FOUND)

if(NOT TARGET Threads::Threads)
  set(CMAKE_THREAD_PREFER_PTHREAD TRUE)
  set(THREADS_PREFER_PTHREAD_FLAG TRUE)
  set(THREADS_PTHREAD_ARG "2"
    CACHE STRING "Forcibly set by CMakeLists.txt." FORCE)
  find_package(Threads REQUIRED)
endif(NOT TARGET Threads::Threads)

if(${UCMS_GTEST_TESTING})
  include(CTest)
  enable_testing()
endif(${UCMS_GTEST_TESTING})

if(${UCMS_GTEST_SOURCES})
  find_package(GTest REQUIRED)
endif(${UCMS_GTEST_SOURCES})

if(${UCMS_GNU_COVERAGE})
  find_program(GCOV_PATH gcov )
  find_program(LCOV_PATH NAMES lcov lcov.bat lcov.exe lcov.perl)
  find_program(FASTCOV_PATH NAMES fastcov fastcov.py )
  find_program(GENHTML_PATH NAMES genhtml genhtml.perl genhtml.bat )
  find_program(GCOVR_PATH gcovr)
  find_program(CPPFILT_PATH NAMES c++filt)
endif(${UCMS_GNU_COVERAGE})


################################################################################
## Print information about the project build
################################################################################
function(ucms_print_buildinfo)
  message(STATUS)
  message(STATUS)
  message(STATUS)
  message(STATUS)
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS ">>>>              Feature set                               ")
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS ">>>> PROJECT                      : ${PROJECT_NAME}")
  message(STATUS ">>>> PROJECT_VERSION              : ${PROJECT_VERSION}")
  message(STATUS ">>>> ARA_VERSION                  : ${ARA_VERSION}")
  message(STATUS ">>>> UCMS_CPPTYPES                : ${UCMS_CPPTYPES}")
  message(STATUS ">>>> UCMS_DEBUG_LEVEL             : ${UCMS_DEBUG_LEVEL}")
  message(STATUS ">>>> UCMS_API_ARA_VERSION         : ${UCMS_API_ARA_VERSION}")
  message(STATUS ">>>> UCMS_STM_ARA_VERSION         : ${UCMS_STM_ARA_VERSION}")
  message(STATUS ">>>> UCMS_MODULES_NUMBER          : ${UCMS_MODULES_NUMBER}")
  message(STATUS ">>>> VRTE_PROJECT_VARIANT         : ${VRTE_PROJECT_VARIANT}")
  message(STATUS ">>>> UCMS_PROJECT_VARIANT         : ${UCMS_PROJECT_VARIANT}")
  message(STATUS ">>>> UCMS_SYSLOG_ENABLE           : ${UCMS_SYSLOG_ENABLE}")
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS)
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS ">>>>              CMake environment                         ")
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS ">>>> CMAKE_BUILD_TYPE             : ${CMAKE_BUILD_TYPE}")
  message(STATUS ">>>> CMAKE_SYSTEM_NAME            : ${CMAKE_SYSTEM_NAME}")
  message(STATUS ">>>> CMAKE_SYSTEM_VERSION         : ${CMAKE_SYSTEM_VERSION}")
  message(STATUS ">>>> CMAKE_SYSTEM_PROCESSOR       : ${CMAKE_SYSTEM_PROCESSOR}")
  message(STATUS ">>>> CMAKE_C_COMPILER_TARGET      : ${CMAKE_C_COMPILER_TARGET}")
  message(STATUS ">>>> CMAKE_CXX_COMPILER_TARGET    : ${CMAKE_CXX_COMPILER_TARGET}")
  message(STATUS ">>>> CMAKE_C_COMPILER             : ${CMAKE_C_COMPILER}")
  message(STATUS ">>>> CMAKE_CXX_COMPILER           : ${CMAKE_CXX_COMPILER}")
  message(STATUS ">>>> CMAKE_AR                     : ${CMAKE_AR}")
  message(STATUS ">>>> CMAKE_RANLIB                 : ${CMAKE_RANLIB}")
  message(STATUS ">>>> CMAKE_LINKER                 : ${CMAKE_LINKER}")
  message(STATUS ">>>> CMAKE_TOOLCHAIN_FILE         : ${CMAKE_TOOLCHAIN_FILE}")
  message(STATUS ">>>> CMAKE_INSTALL_PREFIX         : ${CMAKE_INSTALL_PREFIX}")
  message(STATUS ">>>> CMAKE_INSTALL_BINDIR         : ${CMAKE_INSTALL_BINDIR}")
  message(STATUS ">>>> CMAKE_INSTALL_LIBDIR         : ${CMAKE_INSTALL_LIBDIR}")
  message(STATUS ">>>> CMAKE_INSTALL_INCLUDEDIR     : ${CMAKE_INSTALL_INCLUDEDIR}")
  message(STATUS ">>>> CMAKE_INSTALL_CMAKEDIR       : ${CMAKE_INSTALL_CMAKEDIR}")
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS)
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS ">>>>              Packaging                                 ")
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS ">>>> VRTE_SW                      : ${VRTE_SW}")
  message(STATUS ">>>> VRTE_UT                      : ${VRTE_UT}")
  message(STATUS ">>>> VRTE_CT                      : ${VRTE_CT}")
  message(STATUS ">>>> VRTE_BT                      : ${VRTE_BT}")
  message(STATUS ">>>> UCMS_STRIP_SW                : ${UCMS_STRIP_SW}")
  message(STATUS ">>>> UCMS_STRIP_UT                : ${UCMS_STRIP_UT}")
  message(STATUS ">>>> UCMS_STRIP_CT                : ${UCMS_STRIP_CT}")
  message(STATUS ">>>> UCMS_STRIP_BT                : ${UCMS_STRIP_BT}")
  message(STATUS ">>>> UCMS_GNU_COVERAGE            : ${UCMS_GNU_COVERAGE}")
  message(STATUS ">>>> UCMS_CTC_COVERAGE            : ${UCMS_CTC_COVERAGE}")
  message(STATUS ">>>> UCMS_GTEST_SOURCES           : ${UCMS_GTEST_SOURCES}")
  message(STATUS ">>>> UCMS_GTEST_TESTING           : ${UCMS_GTEST_TESTING}")
  message(STATUS ">>>> UCMS_MEMCHECK_FUNCTIONS      : ${UCMS_MEMCHECK_FUNCTIONS}")
  message(STATUS ">>>> UCMS_INSTRUMENT_FUNCTIONS    : ${UCMS_INSTRUMENT_FUNCTIONS}")
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS)
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS ">>>>              Enable directories                        ")
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS ">>>> UCMS_CHECK_HEADERS           : ${UCMS_CHECK_HEADERS}")
  message(STATUS ">>>> UCMS_ENABLE_SOURCES          : ${UCMS_ENABLE_SOURCES}")
  message(STATUS ">>>> UCMS_ENABLE_DOXYGEN          : ${UCMS_ENABLE_DOXYGEN}")
  message(STATUS ">>>> UCMS_ENABLE_TESTING          : ${UCMS_ENABLE_TESTING}")
  message(STATUS ">>>> UCMS_ENABLE_MOCKLIB          : ${UCMS_ENABLE_MOCKLIB}")
  message(STATUS ">>>> UCMS_BUILD_EXAMPLES          : ${UCMS_BUILD_EXAMPLES}")
  message(STATUS ">>>> UCMS_ENABLE_TESTING_UT       : ${UCMS_ENABLE_TESTING_UT}")
  message(STATUS ">>>> UCMS_ENABLE_TESTING_CT       : ${UCMS_ENABLE_TESTING_CT}")
  message(STATUS ">>>> UCMS_ENABLE_TESTING_BT       : ${UCMS_ENABLE_TESTING_BT}")
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS)
  get_property(_target_names_
    DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY BUILDSYSTEM_TARGETS)
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS ">>>>              Build targets                             ")
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS ">>>> Possible make targets:       : ${_target_names_}")
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS)
  message(STATUS)
  message(STATUS)
  message(STATUS)
endfunction(ucms_print_buildinfo)

################################################################################
## Include the CMake interface libraries
################################################################################
include("${CMAKE_CURRENT_LIST_DIR}/ucms-ccflags.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/ucms-testing.cmake")

################################################################################
## The UCMS build package supplementary CMake module: End
################################################################################
message(STATUS)
message(STATUS "Loading 'supp-ucms-build.cmake'...: Done")
message(STATUS)
