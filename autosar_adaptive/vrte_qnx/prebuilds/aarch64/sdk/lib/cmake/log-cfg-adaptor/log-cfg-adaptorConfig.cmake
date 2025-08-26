#============================================================================================
# C O P Y R I G H T
#--------------------------------------------------------------------------------------------
# (c) [2021-2025] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# This file is property of Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. Any
# unauthorized copy, use or distribution is an offensive act against international law and
# may be prosecuted under federal law. Its content is company confidential.
#============================================================================================
#
# Connecting Applications to log-cfg-adaptor library config
#
# Targets:
# xaap::log-cfg                   Adaptor module for flatcfg, providing C wrapper APIs used in DLT Daemon
#
# Exported variables are:
# LOG_CFG_ADAPTOR_DSL_DIR         DSL directory of log-cfg-adaptor library
# LOG_CFG_ADAPTOR_DSLS            All DSL files of log-cfg-adaptor library
#
# DEPRECATED Variables:
# LOG_CFG_ADAPTOR_FOUND           True when log-cfg-adaptor library was found
# LOG_CFG_ADAPTOR_INCLUDE_DIRS    Include directories of log-cfg-adaptor library and its dependencies
# LOG_CFG_ADAPTOR_LIBRARY_DIRS    Library directories of log-cfg-adaptor library and its dependencies
# LOG_CFG_ADAPTOR_LIBRARIES       All required libraries of log-cfg-adaptor library and its dependencies
# LOG_CFG_ADAPTOR_VERSION         log-cfg-adaptor library version
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET LOG_CFG_ADAPTOR_EXPORTS OR LOG_CFG_ADAPTOR_LINKER_EXPORTS                              !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !


####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was log-cfg-adaptorConfig.cmake.in                            ########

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

include(CMakeFindDependencyMacro)
find_dependency(core-types REQUIRED)
find_dependency(flatcfg-lib REQUIRED)

# log-cfg-adaptor targets
include("${CMAKE_CURRENT_LIST_DIR}/log-cfg-adaptorTargets.cmake")

check_required_components(log-cfg-adaptor)


# DSL variables for vrte_fs
get_filename_component(log-cfg-adaptor_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
get_filename_component(log-cfg-adaptor_DSL_DIR "${log-cfg-adaptor_CONFIG_DIR}/../../../studioartifacts/dsls" ABSOLUTE)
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

# DEPRECATED Variables
set(LOG_CFG_ADAPTOR_VERSION 4.2.1)
get_filename_component(log-cfg-adaptor_LIBRARY_DIRS "${log-cfg-adaptor_CONFIG_DIR}/../../" ABSOLUTE)

set(log-cfg-adaptor_LIBRARIES xaap::log-cfg)
get_target_property(log-cfg-adaptor_INCLUDE_DIRS xaap::log-cfg INTERFACE_INCLUDE_DIRECTORIES)

# handle the QUIETLY and REQUIRED arguments and set LOG_CFG_ADAPTOR_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(log-cfg-adaptor DEFAULT_MSG log-cfg-adaptor_INCLUDE_DIRS)

# old style support for exported variables
set(LOG_CFG_ADAPTOR_FOUND ${log-cfg-adaptor_FOUND})
set(LOG_CFG_ADAPTOR_INCLUDE_DIR ${log-cfg-adaptor_INCLUDE_DIRS})
set(LOG_CFG_ADAPTOR_INCLUDE_DIRS ${log-cfg-adaptor_INCLUDE_DIRS})
set(LOG_CFG_ADAPTOR_LIBRARY_DIRS ${log-cfg-adaptor_LIBRARY_DIRS})
set(LOG_CFG_ADAPTOR_LIBRARIES ${log-cfg-adaptor_LIBRARIES})
set(LOG_CFG_ADAPTOR_VERSION ${log-cfg-adaptor_VERSION})

# set the LOG_CFG_ADAPTOR_INCLUDE_DIR LOG_CFG_ADAPTOR_LIBRARY variables as advanced
mark_as_advanced(LOG_CFG_ADAPTOR_INCLUDE_DIR)
