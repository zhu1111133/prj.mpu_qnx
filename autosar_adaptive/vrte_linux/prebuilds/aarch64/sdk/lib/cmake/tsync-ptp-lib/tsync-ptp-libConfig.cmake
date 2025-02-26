#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================
#
# template date 2021/05/28 16:37
#
# Connecting Applications to tsync-ptp-lib config
#
# Exported variables are:
# TSYNC_PTP_LIB_FOUND           True when tsync-ptp-lib was found
# TSYNC_PTP_LIB_INCLUDE_DIRS    Include directories of tsync-ptp-lib and its dependencies
# TSYNC_PTP_LIB_LIBRARY_DIRS    Library directories of tsync-ptp-lib and its dependencies
# TSYNC_PTP_LIB_LIBRARIES       All required libraries of tsync-ptp-lib and its dependencies
# TSYNC_PTP_LIB_VERSION         tsync-ptp-lib version
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET TSYNC_PTP_LIB_EXPORTS OR TSYNC_PTP_LIB_LINKER_EXPORTS                              !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !

# set version of the offered libs
set(TSYNC_PTP_LIB_VERSION 1.0.0)

# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")

get_filename_component(TSYNC_PTP_LIB_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
get_filename_component(TSYNC_PTP_LIB_INCLUDE_DIR  "${TSYNC_PTP_LIB_CONFIG_DIR}/../../../include" ABSOLUTE)
get_filename_component(TSYNC_PTP_LIB_LIBRARY_DIRS "${TSYNC_PTP_LIB_CONFIG_DIR}/../../" ABSOLUTE)


set(TSYNC_PTP_LIB_INCLUDE_DIRS ${TSYNC_PTP_LIB_INCLUDE_DIR})
find_library(TSYNC_PTP_LIB_LIB NAMES rb-tsync-ptp PATHS ${TSYNC_PTP_LIB_LIBRARY_DIRS} REQUIRED)
set(TSYNC_PTP_LIB_LIBRARIES ${TSYNC_PTP_LIB_LIB})

# handle the QUIETLY and REQUIRED arguments and set TSYNC_PTP_LIB_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(TSYNC_PTP_LIB DEFAULT_MSG TSYNC_PTP_LIB_INCLUDE_DIR)
# set the TSYNC_PTP_LIB_INCLUDE_DIR TSYNC_PTP_LIB_LIBRARY variables as advanced
mark_as_advanced(TSYNC_PTP_LIB_INCLUDE_DIR)
