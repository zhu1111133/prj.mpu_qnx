cmake_minimum_required(VERSION 3.13)
message(STATUS CMAKE_VERSION ${CMAKE_VERSION})
set(COM-SOMEIP_PROJECT_VERSION 0.1.0)
set(COM_USE_CUSTOM_DSL ON)
project(com-someip VERSION ${COM-SOMEIP_PROJECT_VERSION})

message(STATUS "Project name: ${PROJECT_NAME}")
message(STATUS "CMake for dsomeip Version ${PROJECT_VERSION}.")
message(STATUS "******************************************************************")
message(STATUS "CMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}")
message(STATUS "CMAKE_SOURCE_DIR=${CMAKE_SOURCE_DIR}")
message(STATUS "PROJECT_SOURCE_DIR=${PROJECT_SOURCE_DIR}")
message(STATUS "DSOMEIP_SOURCE_DIR=${DSOMEIP_SOURCE_DIR}")
message(STATUS "DSOMEIP_BINARY_DIR=${DSOMEIP_BINARY_DIR}")
message(STATUS "CMAKE_BINARY_DIR=${CMAKE_BINARY_DIR}")
message(STATUS "")

include(cmake/PipelineInterfaceAzure.cmake)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "CMake policy for generating compile_commands.json")

include(CTest)
option(build_unit_tests "Toggle building VRTE dsomeip unit tests" OFF)
option(build_qualification_tests "Toggle building VRTE dsomeip qualification tests" OFF)
option(build_TC8_tests "Toggle building VRTE dsomeip TC8 tests" OFF)
option(coverage "Build tests with code coverage" OFF)

add_compile_options(-Wall -Wextra -Werror)

message(WARNING "build_qualification_tests: ${build_qualification_tests}")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

set(CUSTOM_CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin CACHE FILEPATH "Path were runtime will be stored")
set(CUSTOM_CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib CACHE FILEPATH "Path were all libraries will be stored")

# Add modules to the path
list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")

# BUILD OPTIONS
set(do_Coverage "none" CACHE STRING "Which coverage instrumentation to use (none, ctc or gcov) [default: none]")
set_property(CACHE do_Coverage PROPERTY STRINGS "none" "ctc" "gcov")

message("do_Coverage: ${do_Coverage}")
if(${do_Coverage} STREQUAL "ctc" OR ${do_Coverage} STREQUAL "gcov")
    message(STATUS "do_Coverage ${do_Coverage}")
elseif(${do_Coverage} STREQUAL "none")
    message(STATUS "The code coverage options are disabled")
else()
    message(FATAL_ERROR "The code coverage flags must be gcov, ctc or none")
endif()

#Set the QNX flags at this level so that both Carma and tests are compiled for the same target.
if(CMAKE_SYSTEM_NAME MATCHES QNX)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -D_QNX_")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -D_QNX_")
endif(CMAKE_SYSTEM_NAME MATCHES QNX)

add_compile_options(-Wall)

if(LOG_OFF)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DLOG_OFF")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -DLOG_OFF")
endif(LOG_OFF)

# Deactivate warnings when building tests
if (com-someip-internal_tests)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -w")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -w")
    # Activate unit tests build
    set(unit_tests "ON")
endif (com-someip-internal_tests)

if(${do_Coverage} STREQUAL "gcov")
    include(${CMAKE_SOURCE_DIR}/gcov-util/CodeCoverage.cmake)
endif(${do_Coverage} STREQUAL "gcov")

find_package(log-cfg-adaptor REQUIRED)
find_package(core-types REQUIRED)
IF(CORE_TYPES_FOUND)
    include_directories(${CORE_TYPES_INCLUDE_DIRS})
    #Link with ${CORE_TYPES_LIBRARY_DIRS}
ELSE(CORE_TYPES_FOUND)
    MESSAGE(FATAL_ERROR "core-types not found!")
ENDIF(CORE_TYPES_FOUND)

find_package(log-framework-if REQUIRED)
IF(LOG_FRAMEWORK_IF_FOUND) 
    include_directories(${LOG_FRAMEWORK_IF_INCLUDE_DIRS})
    #Link with ${LOG_FRAMEWORK_IF_LIBRARY_DIRS}
ELSE(LOG_FRAMEWORK_IF_FOUND) 
    MESSAGE(FATAL_ERROR "log-framework-if not found!")
ENDIF(LOG_FRAMEWORK_IF_FOUND)

add_subdirectory(libsomeip_sd)
add_subdirectory(libsomeip)

if(build_qualification_tests OR build_TC8_tests)
######################### INCLUDE COM AS SUBDIRECTORY ##########################

set(ARA_VERSION "ar-21-11")
set(only_dsomeip_tests ON)
set(COM_BUILD_IN_SOMEIP TRUE)
add_subdirectory(extern/com-aap-communication-manager EXCLUDE_FROM_ALL)
install(
    TARGETS arapipcd 
    DESTINATION rb-com/bin 
    COMPONENT lib.runtime
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install(
        TARGETS someip_domain_gateway
        DESTINATION rb-com/bin
        COMPONENT lib.runtime
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    )
# Install the gateway com client flatbuffer
install(
    FILES ${CMAKE_BINARY_DIR}/extern/com-aap-communication-manager/source/secoc/_gen/flatcfg/com_sipgateway/comclient_com_sipgateway__SWCL_1_flatcfg.bin
    DESTINATION rb-com/bin/flatcfg
    COMPONENT lib.runtime
)
install(
        FILES "${CMAKE_BINARY_DIR}/lib/libcom-communication-manager.so"
        "${CMAKE_BINARY_DIR}/lib/libpipc.so"
        DESTINATION lib/
        COMPONENT lib.dev
    )

if(CMAKE_SYSTEM_NAME MATCHES QNX)
add_subdirectory(allochook)
endif(CMAKE_SYSTEM_NAME MATCHES QNX)
######################### INCLUDE COM AS SUBDIRECTORY ##########################
endif(build_qualification_tests OR build_TC8_tests)

message(WARNING "build_unit_tests: ${build_unit_tests}")
if(build_unit_tests)
    if(CMAKE_SYSTEM_NAME MATCHES QNX)
    add_subdirectory(allochook_ut)
    endif(CMAKE_SYSTEM_NAME MATCHES QNX)
endif(build_unit_tests)

if(build_unit_tests)
include(VrteUt)
endif(build_unit_tests)

if(build_unit_tests OR build_qualification_tests OR build_TC8_tests)
add_subdirectory(tests)
endif(build_unit_tests OR build_qualification_tests OR build_TC8_tests)

configure_file(cmake/com-someipConfig.cmake.in
    "${CMAKE_BINARY_DIR}/com-someipConfig.cmake"
    @ONLY)
configure_file(cmake/com-someipConfigVersion.cmake.in
    "${CMAKE_BINARY_DIR}/com-someipConfigVersion.cmake"
    @ONLY)
configure_file(cmake/com-someipCMakeConfig.cmake.in
    "${CMAKE_BINARY_DIR}/com-someipCMakeConfig.cmake"
    @ONLY)
install(FILES "${CMAKE_BINARY_DIR}/com-someipCMakeConfig.cmake"
    "${CMAKE_BINARY_DIR}/com-someipConfig.cmake"
    "${CMAKE_BINARY_DIR}/com-someipConfigVersion.cmake"
    DESTINATION "lib/cmake/com-someip"
        COMPONENT dev)


if (com-someip-internal_tests)
    # Set variable for internal build of com-integrationtest
    #set(internal_com-int-build "ON")
    #add_subdirectory(....)
endif(com-someip-internal_tests)
