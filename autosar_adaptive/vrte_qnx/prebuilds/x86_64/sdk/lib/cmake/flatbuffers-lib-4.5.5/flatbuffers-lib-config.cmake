# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# init @ variables before doing anything else


# no dependencies

# we cannot modify an existing IMPORT target
if(NOT TARGET vrte::flatbuffers)

    # import targets
    include("${CMAKE_CURRENT_LIST_DIR}/flatbuffers-lib-targets.cmake")

endif()

# compatibility variables; will be removed in a future major release
get_target_property(FLATBUFFERS-LIB_INCLUDE_DIR vrte::flatbuffers INTERFACE_INCLUDE_DIRECTORIES)
