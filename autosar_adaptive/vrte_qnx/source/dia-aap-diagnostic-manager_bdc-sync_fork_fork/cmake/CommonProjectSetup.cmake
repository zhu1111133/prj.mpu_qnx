# @copyright 2023-2024 ETAS GmbH. All rights reserved.

set(REPONAME "dia-diagnostic-manager")
# Set the variable where to find the FTLs for subdirectory builds
set(${REPONAME}_FTL_DIR
      "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/etc/ftls"
   CACHE INTERNAL "Code generation template files for ${REPONAME}"
)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${RB_DIAGNOSTIC_MANAGER_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${RB_DIAGNOSTIC_MANAGER_BINARY_DIR}/bin)

set(CMAKE_INSTALL_LIBDIR ${REPONAME}/lib)
set(CMAKE_INSTALL_BINDIR ${REPONAME}/bin)

set(ARA_VERSION "ar-21-11" CACHE STRING "ARA_VERSION to be used (ar-21-11) [default: ar-21-11]")
set_property(CACHE ARA_VERSION PROPERTY STRINGS "ar-21-11")
# variant support for ARA version
if(${ARA_VERSION} STREQUAL "ar-21-11")
   add_compile_definitions(AR_21_11=1)
else()
   message(FATAL_ERROR "unsupported ARA_VERSION ${ARA_VERSION}")
endif()

set(DIA_DIAGNOSTIC_MANAGER_GENERIC_INTERFACES_ARXMLS
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/arxml/${ARA_VERSION}/dia-diagnostic-manager-rb-dm_dcm.arxml"
    CACHE INTERNAL ""
)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_C_USE_RESPONSE_FILE_FOR_OBJECTS 0)
set(CMAKE_CXX_USE_RESPONSE_FILE_FOR_OBJECTS 0)

# set build type to debug if no other build type was given
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
   message(STATUS "Setting build type to DEBUG as none was specified.")
   set(CMAKE_BUILD_TYPE DEBUG CACHE STRING "Choose the type of build." FORCE)
endif()

# Generator expression to check for compilers that support -Werror
set(COMPILER_SUPPORTS_WERROR $<OR:$<CXX_COMPILER_ID:QCC>,$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>,$<CXX_COMPILER_ID:GNU>>)

# Allow usage of deprecated APIs with a warning instead of error.
# This is to have a transition period if some API that we depend on gets deprecated.
add_compile_options(
   "$<${COMPILER_SUPPORTS_WERROR}:-Wno-error=deprecated-declarations>"
)

# Export compile commands to help other tools (e.g. Intellisense, SCA)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set (BUILD_COVERAGE                                 "none" CACHE STRING "Which coverage instrumentation to use (none, ctc or gcov) [default: none]")
set_property (CACHE BUILD_COVERAGE PROPERTY STRINGS "none" "ctc" "gcov")
if(${BUILD_COVERAGE} STREQUAL "ctc")
    message(STATUS "BUILD_COVERAGE ${BUILD_COVERAGE}")
elseif(${BUILD_COVERAGE} STREQUAL "gcov")
    message(STATUS "BUILD_COVERAGE ${BUILD_COVERAGE}")
    add_definitions(-D__CTC__)
    add_compile_options("$<${COMPILER_SUPPORTS_WERROR}:-Wno-error=unknown-pragmas>")
elseif(${BUILD_COVERAGE} STREQUAL "none")
    message(STATUS "The code coverage options are disabled")
else()
    #if something went wrong in the batch file since default value is "none""
    message(FATAL_ERROR "The code coverage flags must be gcov, ctc or none")
endif()

set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Os")
message (STATUS "Setting optimisation (-Os)")

set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror=return-type")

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

set(CMAKE_THREAD_PREFER_PTHREAD TRUE)
set(THREADS_PREFER_PTHREAD_FLAG TRUE)

find_package(Threads REQUIRED)
if(Threads_FOUND)
   message(STATUS "Threads Found")
else()
   message(FATAL_ERROR "Threads not found")
endif()

# ctchotalib for codecoverage.
if(${BUILD_COVERAGE} STREQUAL "ctc")
   find_package(Coverage REQUIRED)
endif()

function(coverage_ctc_instrument_target target_name)
   if (BUILD_COVERAGE STREQUAL "ctc")
      coverage_instrument_targets (
         TARGETS ${target_name}
      )
   endif ()
endfunction(coverage_ctc_instrument_target)

# Unit tests
include(VrteUt)
