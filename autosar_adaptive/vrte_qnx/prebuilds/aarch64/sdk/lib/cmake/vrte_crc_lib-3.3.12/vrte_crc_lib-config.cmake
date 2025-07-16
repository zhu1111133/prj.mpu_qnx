# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# init @ variables before doing anything else


# get dependencies
find_dependency(core-types)

# we cannot modify an existing IMPORT target
if(NOT TARGET vrte::crc)

    # import targets
    include("${CMAKE_CURRENT_LIST_DIR}/vrte_crc_lib-targets.cmake")

    # link dependency libraries to target
    # replace with IMPORTED_LINK_DEPENDENT_LIBRARIES_<CONFIG> when dependencies provide targets
    target_link_libraries(vrte::crc INTERFACE
        ara::core
    )

endif()

# compatibility variables
# this will be removed in a future major release

set(VRTE_CRC_LIB_FOUND TRUE)

set(VRTE_CRC_LIB_INCLUDE_DIRS)
set(deps "vrte::crc;ara::core")
foreach(dep IN LISTS deps)
    get_target_property(dep_include_dirs ${dep} INTERFACE_INCLUDE_DIRECTORIES)
    list(APPEND VRTE_CRC_LIB_INCLUDE_DIRS "${dep_include_dirs}")
endforeach()
unset(dep)
unset(deps)
unset(dep_include_dirs)

set(VRTE_CRC_LIB_LIBRARIES)
set(lib_deps "vrte::crc;ara::core")
foreach(dep IN LISTS lib_deps)
    get_target_property(dep_lib ${dep} LOCATION)
    list(APPEND VRTE_CRC_LIB_LIBRARIES "${dep_lib}")
endforeach()
unset(dep)
unset(lib_deps)
unset(dep_lib)

get_target_property(VRTE_CRC_LIB_LIBRARY vrte::crc LOCATION)
get_filename_component(VRTE_CRC_LIB_LIBRARY_DIRS "${VRTE_CRC_LIB_LIBRARY}" DIRECTORY)
set(VRTE_CRC_LIB_CONFIG_DIR  "${CMAKE_CURRENT_LIST_DIR}")
set(VRTE_CRC_LIB_VERSION      ${vrte_crc_lib_VERSION})
