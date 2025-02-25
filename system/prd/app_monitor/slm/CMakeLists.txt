cmake_minimum_required (VERSION 3.14)

get_filename_component(PRD_DIR ${CMAKE_CURRENT_SOURCE_DIR}/.. ABSOLUTE)
set(CONTEXT_DIR ${PRD_DIR}/context)
set(COMMON_DIR ${PRD_DIR}/common)
set(EXM_DIR ${PRD_DIR}/slm)
include(${PRD_DIR}/base.cmake)

project (exm CXX C)

include(${CONTEXT_DIR}/default_options.cmake)

include(${CONTEXT_DIR}/fdbus.cmake)

if ("${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
  message (SEND_ERROR "In-source builds are not allowed.")
endif ()

message(STATUS "CMAKE_TOOLCHAIN_FILE = ${CMAKE_TOOLCHAIN_FILE}" )

# if(${CMAKE_SYSTEM_NAME} MATCHES "QNX")
#     set (TARGET "QNX")
#     message (STATUS "Setting default to TARGET: ${TARGET}")
# else ()
#     message(FATAL_ERROR "Incompatible target system: ${CMAKE_SYSTEM_NAME}")
# endif()    

if (NOT DEFINED CMAKE_EXPORT_COMPILE_COMMANDS)
    set (CMAKE_EXPORT_COMPILE_COMMANDS 1)
    message (STATUS "Setting default to CMAKE_EXPORT_COMPILE_COMMANDS: ${CMAKE_EXPORT_COMPILE_COMMANDS}")
endif()

if (NOT DEFINED EXM_BUILD_SCOPE)
    set (EXM_BUILD_SCOPE "daemon")
    message (STATUS "Setting default exm build scope: ${EXM_BUILD_SCOPE}")
endif()

if (NOT LCM_URL)
    set(LCM_URL "com.bosch.cm.lcm")
endif()
add_definitions(-DLCM_URL="${LCM_URL}")
message(STATUS "Setting fdbus lcm url: ${LCM_URL}")

message(STATUS "call prd cmake config files" )
message(STATUS "CMAKE_SOURCE_DIR: ${CMAKE_SOURCE_DIR}" )
message(STATUS "PROJECT_BINARY_DIR: ${PROJECT_BINARY_DIR}" )

if(${EXM_BUILD_SCOPE} STREQUAL "daemon")
    if (USE_PARSER_FORMAT STREQUAL "XML")
        add_subdirectory(../xml_parser xml_parser)
    elseif (USE_PARSER_FORMAT STREQUAL "FLATBUFFERS")
        add_subdirectory(../flatbuffers_parser flatbuffers_parser)
    else ()
        message(FATAL_ERROR "Invalid format used, USE_PARSER_FORMAT: ${USE_PARSER_FORMAT}")
    endif()

    add_subdirectory (tools)
    add_subdirectory(../generic_log generic_log)
    add_subdirectory(../node_adjuster node_adjuster)
    add_subdirectory(../pid_get_helper pid_get_helper)
    
    add_subdirectory (src)
endif()


# not needed any more, used only for compilation pass for all projects
if(${EXM_BUILD_SCOPE} STREQUAL "executionclient")
    add_subdirectory(../ fake_lmk_target)
endif()
