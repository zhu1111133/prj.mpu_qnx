# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# init @ variables before doing anything else


# get dependencies
include(CMakeFindDependencyMacro)
find_dependency(core-types)
find_dependency(flatbuffers-lib)

# we cannot modify an existing IMPORT target
if(NOT TARGET vrte::flatcfg)

    # import targets
    include("${CMAKE_CURRENT_LIST_DIR}/flatcfg-lib-targets.cmake")

endif()

# compatibility variables
# this will be removed in a future major release

set(FLATCFG-LIB_FOUND TRUE)
get_target_property(flatcfg-lib_INCLUDE_DIR vrte::flatcfg INTERFACE_INCLUDE_DIRECTORIES)
get_target_property(flatcfg-lib_LIBRARY vrte::flatcfg LOCATION)
get_filename_component(flatcfg-lib_LIBRARY_DIRS "${flatcfg-lib_LIBRARY}" DIRECTORY)

set(flatcfg-lib_INCLUDE_DIRS "${flatcfg-lib_INCLUDE_DIR}")
set(deps "ara::core;vrte::flatbuffers")
foreach(dep IN LISTS deps)
    get_target_property(dep_include_dirs ${dep} INTERFACE_INCLUDE_DIRECTORIES)
    list(APPEND flatcfg-lib_INCLUDE_DIRS "${dep_include_dirs}")
endforeach()
unset(dep)
unset(deps)
unset(dep_include_dirs)

set(flatcfg-lib_LIBRARIES "${flatcfg-lib_LIBRARY}")
set(lib_deps "ara::core")
foreach(dep IN LISTS lib_deps)
    get_target_property(dep_lib ${dep} LOCATION)
    list(APPEND flatcfg-lib_LIBRARIES "${dep_lib}")
endforeach()
unset(dep)
unset(lib_deps)
unset(dep_lib)

set(flatcfg-lib_CONFIG_DIR  "${flatcfg-lib_DIR}")

# mock variables
# these will be replaced with a target in a future major release

get_filename_component(flatcfg-lib_MOCK_INCLUDE_DIRS "${flatcfg-lib_CONFIG_DIR}/../../../share/include/mocks" ABSOLUTE)
