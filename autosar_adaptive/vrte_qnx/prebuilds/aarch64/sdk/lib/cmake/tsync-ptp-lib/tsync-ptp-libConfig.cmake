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
# Targets:
# xaap::tsync-ptp               xAAP TSYNC Adaptor Library, bridging the AUTOSAR Adaptive middleware and lower-layer ptp-daemon.
#
# DEPRECATED Variables:
# tsync-ptp-lib_FOUND           True when tsync-ptp-lib was found
# tsync-ptp-lib_INCLUDE_DIRS    Include directories of tsync-ptp-lib and its dependencies
# tsync-ptp-lib_LIBRARY_DIRS    Library directories of tsync-ptp-lib and its dependencies
# tsync-ptp-lib_LIBRARIES       All required libraries of tsync-ptp-lib and its dependencies
# tsync-ptp-lib_VERSION         tsync-ptp-lib version
#
# NOTE: DO NOT SET TSYNC_PTP_LIB_EXPORTS OR TSYNC_PTP_LIB_LINKER_EXPORTS BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT!


####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was tsync-ptp-libConfig.cmake.in                            ########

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

# tsync-ptp-lib targets
include("${CMAKE_CURRENT_LIST_DIR}/tsync-ptp-libTargets.cmake")

check_required_components(tsync-ptp-lib)

# DEPRECATED tsync-ptp-lib variables
set(tsync-ptp-lib_LIBRARIES xaap::tsync-ptp)
get_target_property(tsync-ptp-lib_INCLUDE_DIRS xaap::tsync-ptp INTERFACE_INCLUDE_DIRECTORIES)

# set version of the offered libs
set(tsync-ptp-lib_VERSION 6.2.4)

# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")

get_filename_component(tsync-ptp-lib_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
get_filename_component(tsync-ptp-lib_INCLUDE_DIR  "${tsync-ptp-lib_CONFIG_DIR}/../../../include" ABSOLUTE)
get_filename_component(tsync-ptp-lib_LIBRARY_DIRS "${tsync-ptp-lib_CONFIG_DIR}/../../" ABSOLUTE)

# handle the QUIETLY and REQUIRED arguments and set tsync-ptp-lib_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(tsync-ptp-lib DEFAULT_MSG tsync-ptp-lib_INCLUDE_DIR)

# old style support for exported variables
set(TSYNC_PTP_LIB_FOUND        ${tsync-ptp-lib_FOUND})
set(TSYNC_PTP_LIB_INCLUDE_DIR  ${tsync-ptp-lib_INCLUDE_DIR})
set(TSYNC_PTP_LIB_INCLUDE_DIRS ${tsync-ptp-lib_INCLUDE_DIRS})
set(TSYNC_PTP_LIB_LIBRARY_DIRS ${tsync-ptp-lib_LIBRARY_DIRS})
set(TSYNC_PTP_LIB_LIBRARIES    ${tsync-ptp-lib_LIBRARIES})
set(TSYNC_PTP_LIB_VERSION      ${tsync-ptp-lib_VERSION})

# set the tsync-ptp-lib_INCLUDE_DIR, TSYNC_PTP_LIB_INCLUDE_DIR and tsync-ptp-lib_LIBRARY variables as advanced
mark_as_advanced(tsync-ptp-lib_INCLUDE_DIR TSYNC_PTP_LIB_INCLUDE_DIR tsync-ptp-lib_LIBRARY)
