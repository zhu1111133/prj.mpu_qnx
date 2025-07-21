# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# init @ variables before doing anything else


# get dependencies
find_dependency(core-types)

# we cannot modify an existing IMPORT target
if(NOT TARGET vrte::json)

    # import targets
    include("${CMAKE_CURRENT_LIST_DIR}/safe-json-parser-lib-targets.cmake")

    # link dependency libraries to target
    # replace with IMPORTED_LINK_DEPENDENT_LIBRARIES_<CONFIG> when dependencies provide targets
    target_link_libraries(vrte::json INTERFACE
        ara::core
    )

endif()

# compatibility variables
# this will be removed in a future major release

set(SAFE_JSON_PARSER_LIB_FOUND TRUE)

set(SAFE_JSON_PARSER_LIB_INCLUDE_DIRS)
set(deps "vrte::json;ara::core")
foreach(dep IN LISTS deps)
    get_target_property(dep_include_dirs ${dep} INTERFACE_INCLUDE_DIRECTORIES)
    list(APPEND SAFE_JSON_PARSER_LIB_INCLUDE_DIRS "${dep_include_dirs}")
endforeach()
unset(dep)
unset(deps)
unset(dep_include_dirs)

set(SAFE_JSON_PARSER_LIB_LIBRARIES)
set(lib_deps "vrte::json;ara::core")
foreach(dep IN LISTS lib_deps)
    get_target_property(dep_lib ${dep} LOCATION)
    list(APPEND SAFE_JSON_PARSER_LIB_LIBRARIES "${dep_lib}")
endforeach()
unset(dep)
unset(lib_deps)
unset(dep_lib)

get_target_property(SAFE_JSON_PARSER_LIB_LIBRARY vrte::json LOCATION)
get_filename_component(SAFE_JSON_PARSER_LIB_LIBRARY_DIRS "${SAFE_JSON_PARSER_LIB_LIBRARY}" DIRECTORY)
set(SAFE_JSON_PARSER_LIB_CONFIG_DIR  "${CMAKE_CURRENT_LIST_DIR}")
set(SAFE_JSON_PARSER_LIB_VERSION      ${safe-json-parser-lib_VERSION})
