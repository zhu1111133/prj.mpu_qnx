# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# init @ variables before doing anything else


# no dependencies

# we cannot modify an existing IMPORT target
if(NOT TARGET vrte::json)

    # import targets
    include("${CMAKE_CURRENT_LIST_DIR}/safe-json-parser-lib-targets.cmake")

endif()

# compatibility variables
# this will be removed in a future major release

set(SAFE_JSON_PARSER_LIB_FOUND TRUE)
get_target_property(SAFE_JSON_PARSER_LIB_INCLUDE_DIRS vrte::json INTERFACE_INCLUDE_DIRECTORIES)
get_target_property(SAFE_JSON_PARSER_LIB_LIBRARY vrte::json LOCATION)
get_filename_component(SAFE_JSON_PARSER_LIB_LIBRARY_DIRS "${SAFE_JSON_PARSER_LIB_LIBRARY}" DIRECTORY)

set(SAFE_JSON_PARSER_LIB_CONFIG_DIR  "${CMAKE_CURRENT_LIST_DIR}")
set(SAFE_JSON_PARSER_LIB_INCLUDE_DIR "${SAFE_JSON_PARSER_LIB_INCLUDE_DIRS}")
set(SAFE_JSON_PARSER_LIB_LIBRARIES   "${SAFE_JSON_PARSER_LIB_LIBRARY}")
set(SAFE_JSON_PARSER_LIB_VERSION      ${safe-json-parser-lib_VERSION})
