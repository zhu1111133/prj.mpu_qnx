# =================================================================================
#  C O P Y R I G H T
# ---------------------------------------------------------------------------------
# Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =================================================================================

# Connecting Applications to ara-timesync tsync-lib CMake config
#
# Exported variables are:
# tsync-lib_FOUND            True when the ara-tsync library is found via CMake
# tsync-lib_INCLUDE_DIRS     Include directories of the ara-tsync library and its dependencies
# tsync-lib_LIBRARY_DIRS     Library directories of the ara-tsync library and its dependencies
# tsync-lib_LIBRARIES        All required libraries of ara-tsync library and its dependencies
# tsync-lib_VERSION          The ara-tsync library version
# tsync-lib_DSLS             DSL directory of Adaptive TimeSynchronization
#
# NOTE: DO NOT SET TSYNC_EXPORTS OR TSYNC_LINKER_EXPORTS BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT

# set version of the offered libs
set(tsync-lib_VERSION )

########################## dependencies ##########################
find_package(core-types CONFIG)
find_package(tsync-ptp-lib CONFIG)


# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")

# build the current directory path
get_filename_component(tsync-lib_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(tsync-lib_INCLUDE_DIR  "${tsync-lib_CONFIG_DIR}/../../../include" ABSOLUTE)
# build lib directory path
get_filename_component(tsync-lib_LIBRARY_DIRS "${tsync-lib_CONFIG_DIR}/../../" ABSOLUTE)
get_filename_component(tsync-lib_DSL_DIR "${tsync-lib_CONFIG_DIR}/../../../studioartifacts/dsls" ABSOLUTE)

# find the librb-tsync.so library, usage of find_library to ensure the library is really existing in the file system
# (get_filename_component only generates a path without testing for existance)
# the name of the library has to be given without lib and file extension (e.g. libstdc++.so becomes stdc++)
find_library(tsync-lib_LIBRARY NAMES rb-tsync PATHS ${tsync-lib_LIBRARY_DIRS})

# build list of all libraries
set(tsync-lib_LIBRARIES
    ${core-types_LIBRARIES}
    ${tsync-ptp-lib_LIBRARIES}
    ${tsync-lib_LIBRARY}
)

# build path of all include directories
set(tsync-lib_INCLUDE_DIRS
    ${core-types_INCLUDE_DIRS}
    ${tsync-ptp-lib_INCLUDE_DIRS}
    ${tsync-lib_INCLUDE_DIR}
)

# handle the QUIETLY and REQUIRED arguments and set tsync-lib_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(tsync-lib DEFAULT_MSG tsync-lib_LIBRARIES tsync-lib_INCLUDE_DIR)

# support of old style exported variables
set(TSYNC_LIB_FOUND        ${tsync-lib_FOUND})
set(TSYNC_LIB_CONFIG_DIR   ${tsync-lib_CONFIG_DIR})
set(TSYNC_LIB_INCLUDE_DIR  ${tsync-lib_INCLUDE_DIR})
set(TSYNC_LIB_INCLUDE_DIRS ${tsync-lib_INCLUDE_DIRS})
set(TSYNC_LIB_LIBRARY_DIRS ${tsync-lib_LIBRARY_DIRS})
set(TSYNC_LIB_LIBRARIES    ${tsync-lib_LIBRARIES})
set(TSYNC_LIB_VERSION      ${tsync-lib_VERSION})

# DSL variables for vrte_fs
set(TSYNC_DSL_DIR ${tsync-lib_DSL_DIR})
set(TSYNC_MACHINE_DSL
    "${tsync-lib_DSL_DIR}/TSYNC_MACHINE.ecucfgdsl"
)

# Export CMake config variables for DSL deployment
set(tsync-lib_DSLS ${TSYNC_MACHINE_DSL})

# set the tsync-lib_INCLUDE_DIR, TSYNC_LIB_INCLUDE_DIR and tsync-lib_LIBRARY variables as advanced
mark_as_advanced(tsync-lib_INCLUDE_DIR TSYNC_LIB_INCLUDE_DIR tsync-lib_LIBRARY)
