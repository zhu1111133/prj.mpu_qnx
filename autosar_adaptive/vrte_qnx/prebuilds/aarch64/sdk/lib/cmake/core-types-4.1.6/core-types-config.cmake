#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2020-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

# init @ variables before doing anything else


include(CMakeFindDependencyMacro)

# find dependencies we linked against
find_dependency(Threads)

# we cannot modify an existing IMPORT target
if(NOT TARGET ara::core)

    # import targets
    include("${CMAKE_CURRENT_LIST_DIR}/core-types-targets.cmake")

endif()


# compatibility variables
# this will be removed in a future major release

set(CORE-TYPES_FOUND TRUE)
set(CORE_TYPES_FOUND TRUE)
get_target_property(CORE_TYPES_INCLUDE_DIRS ara::core INTERFACE_INCLUDE_DIRECTORIES)
set(CORE_TYPES_INCLUDE_DIR "${CORE_TYPES_INCLUDE_DIRS}")
get_target_property(CORE_TYPES_LIBRARIES ara::core LOCATION)
get_filename_component(CORE_TYPES_LIBRARY_DIRS "${CORE_TYPES_LIBRARIES}" DIRECTORY)
set(CORE_TYPES_VERSION ${core-types_VERSION})

set(core-types_CONFIG_DIR   "${CMAKE_CURRENT_LIST_DIR}")
set(core-types_INCLUDE_DIR  "${CORE_TYPES_INCLUDE_DIR}")
set(core-types_INCLUDE_DIRS "${CORE_TYPES_INCLUDE_DIRS}")
set(core-types_LIB          "${CORE_TYPES_LIBRARIES}")
set(core-types_LIBRARIES    "${CORE_TYPES_LIBRARIES}")
set(core-types_LIBRARY_DIRS "${CORE_TYPES_LIBRARY_DIRS}")

# not set because no one uses it (and not sure what to set it to):
# FIND_PACKAGE_MESSAGE_DETAILS_core-types
