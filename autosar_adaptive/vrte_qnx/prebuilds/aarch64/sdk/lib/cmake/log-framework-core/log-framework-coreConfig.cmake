# Connecting Applications to log-framework-core CMake config
#
# Targets:
# xaap::log-core                              Core functionality of the logging framework (AUTOSAR independent)
#
# DEPRECATED Variables:
# LOG_FRAMEWORK_CORE_FOUND                    True, since ara-log config was found
# LOG_FRAMEWORK_CORE_INCLUDE_DIRS             Include directories of ara-log and its dependencies
# LOG_FRAMEWORK_CORE_LIBRARY_DIRS             Library directories of ara-log and its dependencies
# LOG_FRAMEWORK_CORE_LIBRARIES                All required libraries of ara-log and its dependencies
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET LOG_FRAMEWORK_CORE_EXPORTS OR LOG_FRAMEWORK_CORE_LINKER_EXPORTS                    !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !


####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was log-framework-coreConfig.cmake.in                            ########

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
find_dependency(core-types)
find_dependency(exm-executionclient-lib) # Link dependency xaap::exec-thclt
find_dependency(flatcfg-lib) # Link dependency vrte::flatcfg

# log-framework-core targets
include("${CMAKE_CURRENT_LIST_DIR}/log-framework-coreTargets.cmake")

check_required_components(log-framework-core)

# DEPRECATED Variables
# set version of the offered libs
set(log-framework-core_VERSION )

set(log-framework-core_LIBRARIES xaap::log-core)
get_target_property(log-framework-core_INCLUDE_DIRS xaap::log-core INTERFACE_INCLUDE_DIRECTORIES)

# build the current directory path
get_filename_component(log-framework-core_CONFIG_DIR           "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(log-framework-core_INCLUDE_DIR          "${log-framework-core_CONFIG_DIR}/../../../include" ABSOLUTE)
# build lib directory path
get_filename_component(log-framework-core_LIBRARY_DIRS         "${log-framework-core_CONFIG_DIR}/../../" ABSOLUTE)

# handle the QUIETLY and REQUIRED arguments and set log-framework-core_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(log-framework-core DEFAULT_MSG log-framework-core_LIBRARIES log-framework-core_INCLUDE_DIR)

# support of old style exported variables
set(LOG_FRAMEWORK_CORE_FOUND  ${log-framework-core_FOUND})
set(LOG_FRAMEWORK_CORE_CONFIG_DIR   ${log-framework-core_CONFIG_DIR})
set(LOG_FRAMEWORK_CORE_INCLUDE_DIR ${log-framework-core_INCLUDE_DIR})
set(LOG_FRAMEWORK_CORE_INCLUDE_DIRS ${log-framework-core_INCLUDE_DIRS})
set(LOG_FRAMEWORK_CORE_LIBRARY_DIRS ${log-framework-core_LIBRARY_DIRS})
set(LOG_FRAMEWORK_CORE_LIBRARIES ${log-framework-core_LIBRARIES})
set(LOG_FRAMEWORK_CORE_VERSION ${log-framework-core_VERSION})

# set the LOG_FRAMEWORK_CORE_INCLUDE_DIR variables as advanced
mark_as_advanced(LOG_FRAMEWORK_CORE_INCLUDE_DIR)
