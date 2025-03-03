# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# init @ variables before doing anything else


# no dependencies

# we cannot modify an existing IMPORT target
if(NOT TARGET vrte::crc)

    # import targets
    include("${CMAKE_CURRENT_LIST_DIR}/vrte_crc_lib-targets.cmake")

endif()

# compatibility variables
# this will be removed in a future major release

set(VRTE_CRC_LIB_FOUND TRUE)
get_target_property(VRTE_CRC_LIB_INCLUDE_DIRS vrte::crc INTERFACE_INCLUDE_DIRECTORIES)
get_target_property(VRTE_CRC_LIB_LIBRARY vrte::crc LOCATION)
get_filename_component(VRTE_CRC_LIB_LIBRARY_DIRS "${VRTE_CRC_LIB_LIBRARY}" DIRECTORY)

set(VRTE_CRC_LIB_CONFIG_DIR  "${CMAKE_CURRENT_LIST_DIR}")
set(VRTE_CRC_LIB_INCLUDE_DIR "${VRTE_CRC_LIB_INCLUDE_DIRS}")
set(VRTE_CRC_LIB_LIBRARIES   "${VRTE_CRC_LIB_LIBRARY}")
set(VRTE_CRC_LIB_VERSION      ${vrte_crc_lib_VERSION})
