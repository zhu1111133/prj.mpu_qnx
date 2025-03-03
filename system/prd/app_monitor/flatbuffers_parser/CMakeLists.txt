include(${CONTEXT_DIR}/flatbuffers.cmake)

add_library(flatbuffers_parser STATIC 
    src/FlatbuffersParser.cpp
    src/FlatbuffersParserHelper.cpp)

target_link_libraries(flatbuffers_parser PUBLIC PRD::LOG)

target_link_libraries(flatbuffers_parser PUBLIC PRD::FLATBUFFERS)

target_include_directories(flatbuffers_parser PUBLIC 
    ./include
    ${COMMON_DIR}
    ${CMAKE_CURRENT_BINARY_DIR})

if (NOT HOST_TOOL_BIN_DIR)
    message(FATAL_ERROR "HOST_TOOL_BIN_DIR is not set, flatc NOT found")
else ()
    message(STATUS "CMAKE_CURRENT_SOURCE_DIR: ${CMAKE_CURRENT_SOURCE_DIR}")
    message(STATUS "HOST_TOOL_BIN_DIR: ${HOST_TOOL_BIN_DIR}")
    message(STATUS "CMAKE_CURRENT_BINARY_DIR: ${CMAKE_CURRENT_BINARY_DIR}")
endif()

generate_flatbuffers_header_target(
    TOOL_DIR
    ${HOST_TOOL_BIN_DIR}
    OUTPUT_DIR
    ${CMAKE_CURRENT_BINARY_DIR}
    SRC
    ${CMAKE_CURRENT_SOURCE_DIR}/src/prd_flatcfg.fbs)

# prd_flatcfg target name is auto-generated
add_dependencies(flatbuffers_parser prd_flatcfg)

add_library(PRD::FLATBUFFERS_PARSER ALIAS flatbuffers_parser)