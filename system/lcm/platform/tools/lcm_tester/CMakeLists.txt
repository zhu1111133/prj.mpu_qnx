cmake_minimum_required(VERSION 3.13.0)

get_filename_component(LCM_TESTER_TOOL_DIR ./ ABSOLUTE)
set(LOCAL_ARXML_DIR ${LCM_TESTER_TOOL_DIR}/arxml)

set(LCM_TESTER_TOOL_GEN_DIR ${CMAKE_CURRENT_BINARY_DIR}/_gen)

# easy to print
add_subdirectory(${STM_CORE_DIR}/fake_libraries/pretty_log pretty_log)

add_subdirectory(arxml)
add_subdirectory(libraries)
add_subdirectory(executables)
