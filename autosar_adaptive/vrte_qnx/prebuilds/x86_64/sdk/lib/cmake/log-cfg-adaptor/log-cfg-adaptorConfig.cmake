#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================
#
# template date 2021/05/28 16:37
#
# Connecting Applications to log-cfg-adaptor library config
#
# Exported variables are:
# LOG_CFG_ADAPTOR_FOUND           True when log-cfg-adaptor library was found
# LOG_CFG_ADAPTOR_INCLUDE_DIRS    Include directories of log-cfg-adaptor library and its dependencies
# LOG_CFG_ADAPTOR_LIBRARY_DIRS    Library directories of log-cfg-adaptor library and its dependencies
# LOG_CFG_ADAPTOR_LIBRARIES       All required libraries of log-cfg-adaptor library and its dependencies
# LOG_CFG_ADAPTOR_VERSION         log-cfg-adaptor library version
# LOG_CFG_ADAPTOR_DSL_DIR         DSL directory of log-cfg-adaptor library
# LOG_CFG_ADAPTOR_DSLS            All DSL files of log-cfg-adaptor library
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET LOG_CFG_ADAPTOR_EXPORTS OR LOG_CFG_ADAPTOR_LINKER_EXPORTS                              !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !

# set version of the offered libs
set(LOG_CFG_ADAPTOR_VERSION 4.1.15)

# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")

get_filename_component(log-cfg-adaptor_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
get_filename_component(log-cfg-adaptor_INCLUDE_DIR  "${log-cfg-adaptor_CONFIG_DIR}/../../../include" ABSOLUTE)
get_filename_component(log-cfg-adaptor_LIBRARY_DIRS "${log-cfg-adaptor_CONFIG_DIR}/../../" ABSOLUTE)
get_filename_component(log-cfg-adaptor_DSL_DIR "${log-cfg-adaptor_CONFIG_DIR}/../../../studioartifacts/dsls" ABSOLUTE)

find_package(flatcfg-lib REQUIRED)

set(log-cfg-adaptor_INCLUDE_DIRS ${log-cfg-adaptor_INCLUDE_DIR})
find_library(log-cfg-adaptor_LIB NAMES rb-cfg-adaptor PATHS ${log-cfg-adaptor_LIBRARY_DIRS} REQUIRED)
set(log-cfg-adaptor_LIBRARIES ${log-cfg-adaptor_LIB} ${flatcfg-lib_LIBRARIES} ${core-types_LIBRARIES})


# handle the QUIETLY and REQUIRED arguments and set LOG_CFG_ADAPTOR_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(log-cfg-adaptor DEFAULT_MSG log-cfg-adaptor_INCLUDE_DIR)

# old style support for exported variables
set(LOG_CFG_ADAPTOR_FOUND ${log-cfg-adaptor_FOUND})
set(LOG_CFG_ADAPTOR_INCLUDE_DIR ${log-cfg-adaptor_INCLUDE_DIR})
set(LOG_CFG_ADAPTOR_INCLUDE_DIRS ${log-cfg-adaptor_INCLUDE_DIRS})
set(LOG_CFG_ADAPTOR_LIBRARY_DIRS ${log-cfg-adaptor_LIBRARY_DIRS})
set(LOG_CFG_ADAPTOR_LIBRARIES ${log-cfg-adaptor_LIBRARIES})
set(LOG_CFG_ADAPTOR_VERSION ${log-cfg-adaptor_VERSION})

# DSL variables for vrte_fs
set(LOG_CFG_ADAPTOR_DSL_DIR ${log-cfg-adaptor_DSL_DIR})
set(LOG_CFG_ADAPTOR_MACHINE_DSL
    "${log-cfg-adaptor_DSL_DIR}/LOG_MACHINE.ecucfgdsl"
)
set(LOG_CFG_ADAPTOR_SWCL_DSL
    "${log-cfg-adaptor_DSL_DIR}/LOG_SWCL.ecucfgdsl"
)

set(log-cfg-adaptor_DSLS 
    "${LOG_CFG_ADAPTOR_MACHINE_DSL}"
    "${LOG_CFG_ADAPTOR_SWCL_DSL}"
)

# set the LOG_CFG_ADAPTOR_INCLUDE_DIR LOG_CFG_ADAPTOR_LIBRARY variables as advanced
mark_as_advanced(LOG_CFG_ADAPTOR_INCLUDE_DIR)
