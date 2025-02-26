#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# CMake package configuration for stm-project
#
# STM SDK requires following definitions
#
# Exported variables are:
# STM_PROJECT_FOUND          True when stm-project was found
# STM_PROJECT_INCLUDE_DIR    Include directory of stm-project
# STM_PROJECT_LIB_DIR        Library directory of stm-poject where plugins are installed
# STM_GENERIC_INCLUDE_DIR    Include directories of stm-generic and its dependencies
# STM_GENERIC_LIBRARY_DIRS   Library directories of stm-generic and its dependencies
# STM_GENERIC_TOOLS_DIR      Tools directory of stm-generic (e.g. Python scripts)
#
# Initialize the package

####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was stm-projectConfig.cmake.in                            ########

get_filename_component(PACKAGE_PREFIX_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../" ABSOLUTE)

macro(set_and_check _var _file)
  set(${_var} "${_file}")
  if(NOT EXISTS "${_file}")
    message(FATAL_ERROR "File or directory ${_file} referenced by variable ${_var} does not exist !")
  endif()
endmacro()

####################################################################################

# Provide the paths to our DSLs
set_and_check(${CMAKE_FIND_PACKAGE_NAME}_DSL_DIR "${PACKAGE_PREFIX_DIR}/studioartifacts/dsls")

# Public variable for users to generate our configuration
set(${CMAKE_FIND_PACKAGE_NAME}_DSLS
    "${${CMAKE_FIND_PACKAGE_NAME}_DSL_DIR}/STM.ecucfgdsl"
)

# config path
get_filename_component(STM_PROJECT_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)

# include directory
get_filename_component(STM_PROJECT_INCLUDE_DIR  "${STM_PROJECT_CONFIG_DIR}/../../../src/stm-project/include" ABSOLUTE)

# library directory where default plugins are located
get_filename_component(STM_PROJECT_LIB_DIR  "${STM_PROJECT_CONFIG_DIR}/../../../stm-project/lib" ABSOLUTE)

# extras directory
get_filename_component(STM_PROJECT_EXTRAS_DIR  "${STM_PROJECT_CONFIG_DIR}/../../../src/stm-project/extras" ABSOLUTE)

# stm-generic include directory path
get_filename_component(STM_GENERIC_INCLUDE_DIR  "${STM_PROJECT_CONFIG_DIR}/../../../src/stm-project/stm-generic/include" ABSOLUTE)

# stm-generic lib directory path
get_filename_component(STM_GENERIC_LIBRARY_DIRS "${STM_PROJECT_CONFIG_DIR}/../../../src/stm-project/stm-generic/lib" ABSOLUTE)

# build tools directory path
get_filename_component(STM_GENERIC_TOOLS_DIR "${STM_PROJECT_CONFIG_DIR}/../../../src/stm-project/scripts" ABSOLUTE)
