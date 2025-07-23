# Connecting Applications to log-framework-if CMake config
#
# Targets:
# xaap::log                                 LOG Interface-Library implementation for the xAAP AUTOSAR Adaptive Platform
# xaap::log-mock                            LOG Mock Interface-Library implementation for the xAAP AUTOSAR Adaptive Platform
#
# DEPRECATED Variables:
# LOG_FRAMEWORK_IF_FOUND                    True, since ara-log config was found
# LOG_FRAMEWORK_IF_INCLUDE_DIRS             Include directories of ara-log and its dependencies
# LOG_FRAMEWORK_IF_LIBRARY_DIRS             Library directories of ara-log and its dependencies
# LOG_FRAMEWORK_IF_LIBRARIES                All required libraries of ara-log and its dependencies
# LOG_FRAMEWORK_IF_MOCK_INCLUDE_DIRS        All required mocks of ara-log
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET LOG_FRAMEWORK_IF_EXPORTS OR LOG_FRAMEWORK_IF_LINKER_EXPORTS                          !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !


####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was log-framework-ifConfig.cmake.in                            ########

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
find_dependency(log-framework-core)
find_dependency(flatcfg-lib) # Link dependency vrte::flatcfg

# log-framework-if targets
include("${CMAKE_CURRENT_LIST_DIR}/log-framework-ifTargets.cmake")

check_required_components(log-framework-if)

# DEPRECATED Variables
# set version of the offered libs
set(log-framework-if_VERSION )

set(log-framework-if_LIBRARIES xaap::log)
get_target_property(log-framework-if_INCLUDE_DIRS xaap::log INTERFACE_INCLUDE_DIRECTORIES)

get_target_property(log-framework-if_MOCK_INCLUDE_DIRS xaap::log-mock INTERFACE_INCLUDE_DIRECTORIES)

# build the current directory path
get_filename_component(log-framework-if_CONFIG_DIR           "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(log-framework-if_INCLUDE_DIR          "${log-framework-if_CONFIG_DIR}/../../../include/" ABSOLUTE)
# build lib directory path
get_filename_component(log-framework-if_LIBRARY_DIRS         "${log-framework-if_CONFIG_DIR}/../../" ABSOLUTE)

# handle the QUIETLY and REQUIRED arguments and set log-framework-if_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(log-framework-if DEFAULT_MSG log-framework-if_LIBRARIES log-framework-if_INCLUDE_DIR)

# support of old style exported variables
set(LOG_FRAMEWORK_IF_FOUND  ${log-framework-if_FOUND})
set(LOG_FRAMEWORK_IF_CONFIG_DIR   ${log-framework-if_CONFIG_DIR})
set(LOG_FRAMEWORK_IF_INCLUDE_DIR ${log-framework-if_INCLUDE_DIR})
set(LOG_FRAMEWORK_IF_INCLUDE_DIRS ${log-framework-if_INCLUDE_DIRS})
set(LOG_FRAMEWORK_IF_LIBRARY_DIRS ${log-framework-if_LIBRARY_DIRS})
set(LOG_FRAMEWORK_IF_LIBRARIES ${log-framework-if_LIBRARIES})
set(LOG_FRAMEWORK_IF_MOCK_INCLUDE_DIRS ${log-framework-if_MOCK_INCLUDE_DIRS})
set(LOG_FRAMEWORK_IF_VERSION ${log-framework-if_VERSION})

# set the LOG_FRAMEWORK_IF_INCLUDE_DIR variables as advanced
mark_as_advanced(LOG_FRAMEWORK_IF_INCLUDE_DIR)
