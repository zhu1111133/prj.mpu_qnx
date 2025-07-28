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
# Targets:
# xaap::tsync                AUTOSAR Adaptive Platform Time Synchronization - Library
#
# Exported variables are:
# tsync-lib_DSLS             DSL directory of Adaptive TimeSynchronization
#
# DEPRECATED Variables:
# tsync-lib_FOUND            True when the ara-tsync library is found via CMake
# tsync-lib_INCLUDE_DIRS     Include directories of the ara-tsync library and its dependencies
# tsync-lib_LIBRARY_DIRS     Library directories of the ara-tsync library and its dependencies
# tsync-lib_LIBRARIES        All required libraries of ara-tsync library and its dependencies
# tsync-lib_VERSION          The ara-tsync library version
#
# NOTE: DO NOT SET TSYNC_EXPORTS OR TSYNC_LINKER_EXPORTS BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT


####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was tsync-libConfig.cmake.in                            ########

get_filename_component(PACKAGE_PREFIX_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../" ABSOLUTE)

macro(set_and_check _var _file)
  set(${_var} "${_file}")
  if(NOT EXISTS "${_file}")
    message(FATAL_ERROR "File or directory ${_file} referenced by variable ${_var} does not exist !")
  endif()
endmacro()

macro(check_required_components _NAME)
  foreach(comp ${${_NAME}_FIND_COMPONENTS})
    if(NOT ${_NAME}_${comp}_FOUND)
      if(${_NAME}_FIND_REQUIRED_${comp})
        set(${_NAME}_FOUND FALSE)
      endif()
    endif()
  endforeach()
endmacro()

####################################################################################

########################## dependencies ##########################
include(CMakeFindDependencyMacro)
find_dependency(core-types REQUIRED)

# tsync-lib targets
include("${CMAKE_CURRENT_LIST_DIR}/tsync-libTargets.cmake")

check_required_components(tsync-lib)

# DEPRECATED tsync-lib variables
set(tsync-lib_LIBRARIES xaap::tsync)
get_target_property(tsync-lib_INCLUDE_DIRS xaap::tsync INTERFACE_INCLUDE_DIRECTORIES)

# set version of the offered libs
set(tsync-lib_VERSION 6.2.4)

# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")

get_filename_component(tsync-lib_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
get_filename_component(tsync-lib_INCLUDE_DIR  "${tsync-lib_CONFIG_DIR}/../../../include" ABSOLUTE)
get_filename_component(tsync-lib_LIBRARY_DIRS "${tsync-lib_CONFIG_DIR}/../../" ABSOLUTE)
get_filename_component(tsync-lib_DSL_DIR "${tsync-lib_CONFIG_DIR}/../../../studioartifacts/dsls" ABSOLUTE)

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
