project(parser_tools C CXX)

cmake_minimum_required(VERSION 3.14)

function(print_variable)
    message(STATUS "${ARGV0}=${${ARGV0}}")
endfunction()
function(print_env)
    message(STATUS "${ARGV0}=$ENV{${ARGV0}}")
endfunction()

set(CMAKE_VERBOSE_MAKEFILE ON)

get_filename_component(PRD_DIR ${CMAKE_CURRENT_SOURCE_DIR}/.. ABSOLUTE)
set(CONTEXT_DIR ${PRD_DIR}/context)
set(COMMON_DIR ${PRD_DIR}/common)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++14 -Wall")
# set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++14 -Wall -Wno-pessimizing-move")

option(USE_MONITOR_ONLY "used to filter out the only monitored services" OFF)

if (USE_MONITOR_ONLY)
    add_definitions("-DMONITOR_ONLY_ENABLED=1")   
endif()

# provide PRD::LOG
add_subdirectory(log)

# set arch by self as we are not in build_central.cfg context
set(TARGET_ARCH x86_64)
add_subdirectory(../xml_parser xml_parser)
add_subdirectory(../flatbuffers_parser flatbuffers_parser)

print_variable(OEM_CONFIGURATION_PRD_DIR)

add_subdirectory(libs)
get_filename_component(LIBS_PATH ${CMAKE_CURRENT_SOURCE_DIR}/libs ABSOLUTE)

add_subdirectory(executables)
