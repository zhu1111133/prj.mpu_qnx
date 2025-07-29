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

# Connecting Applications to the ara-timesync tsync-ptp-lib CMake config
#
# Exported variables are:
# tsync-ptp-lib_FOUND           True when tsync-ptp-lib was found
# tsync-ptp-lib_INCLUDE_DIRS    Include directories of tsync-ptp-lib and its dependencies
# tsync-ptp-lib_LIBRARY_DIRS    Library directories of tsync-ptp-lib and its dependencies
# tsync-ptp-lib_LIBRARIES       All required libraries of tsync-ptp-lib and its dependencies
# tsync-ptp-lib_VERSION         tsync-ptp-lib version
#
# NOTE: DO NOT SET TSYNC_PTP_LIB_EXPORTS OR TSYNC_PTP_LIB_LINKER_EXPORTS BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT!

# set version of the offered libs
set(tsync-ptp-lib_VERSION 6.0.3)

########################## dependencies ##########################
find_package(core-types CONFIG)

# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")

get_filename_component(tsync-ptp-lib_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
get_filename_component(tsync-ptp-lib_INCLUDE_DIR  "${tsync-ptp-lib_CONFIG_DIR}/../../../include" ABSOLUTE)
get_filename_component(tsync-ptp-lib_LIBRARY_DIRS "${tsync-ptp-lib_CONFIG_DIR}/../../" ABSOLUTE)

find_library(tsync-ptp-lib_LIBRARY NAMES rb-tsync-ptp PATHS ${tsync-ptp-lib_LIBRARY_DIRS} REQUIRED)

# build list of all libraries
set(tsync-ptp-lib_LIBRARIES
    ${core-types_LIBRARIES}
    ${tsync-ptp-lib_LIBRARY}
)

# build path of all include directories
set(tsync-ptp-lib_INCLUDE_DIRS
    ${core-types_INCLUDE_DIRS}
    ${tsync-ptp-lib_INCLUDE_DIR}
)

# handle the QUIETLY and REQUIRED arguments and set tsync-ptp-lib_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(tsync-ptp-lib DEFAULT_MSG tsync-ptp-lib_INCLUDE_DIR)

# old style support for exported variables
set(TSYNC_PTP_LIB_FOUND        ${tsync-ptp-lib_FOUND})
set(TSYNC_PTP_LIB_INCLUDE_DIR  ${tsync-ptp-lib_INCLUDE_DIR})
set(TSYNC_PTP_LIB_INCLUDE_DIRS ${tsync-ptp-lib_INCLUDE_DIR})
set(TSYNC_PTP_LIB_LIBRARY_DIRS ${tsync-ptp-lib_LIBRARY_DIRS})
set(TSYNC_PTP_LIB_LIBRARIES    ${tsync-ptp-lib_LIBRARIES})
set(TSYNC_PTP_LIB_VERSION      ${tsync-ptp-lib_VERSION})

# set the tsync-ptp-lib_INCLUDE_DIR, TSYNC_PTP_LIB_INCLUDE_DIR and tsync-ptp-lib_LIBRARY variables as advanced
mark_as_advanced(tsync-ptp-lib_INCLUDE_DIR TSYNC_PTP_LIB_INCLUDE_DIR tsync-ptp-lib_LIBRARY)
