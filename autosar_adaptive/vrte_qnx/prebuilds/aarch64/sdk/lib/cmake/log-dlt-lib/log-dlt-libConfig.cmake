# Connecting Applications to DLT library cmake config
#
# Targets:
# xaap::log-dlt                 DLT User Library from COVESA DLT, meant for use by non-AUTOSAR components
#
# DEPRECATED Variables:
# LOG_DLT_LIB_FOUND           	True when LOG_DLT_LIB was found
# LOG_DLT_LIB_INCLUDE_DIRS    	Include directories of LOG_DLT_LIB and its dependencies
# LOG_DLT_LIB_LIBRARY_DIRS    	Library directories of LOG_DLT_LIB and its dependencies
# LOG_DLT_LIB_LIBRARIES       	All required libraries of LOG_DLT_LIB and its dependencies
# LOG_DLT_LIB_VERSION         	LOG_DLT_LIB version
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET LOG_DLT_LIB_EXPORTS OR LOG_DLT_LIB_LINKER_EXPORTS        							      !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !


####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was log-dlt-libConfig.cmake.in                            ########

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

# log-dlt-lib targets
include("${CMAKE_CURRENT_LIST_DIR}/log-dlt-libTargets.cmake")

check_required_components(log-dlt-lib)

# DEPRECATED LOG_DLT_LIB variables
# set version of the offered libs
set(log-dlt-lib_VERSION 5.0.34)

# build the current directory path
get_filename_component(log-dlt-lib_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
get_filename_component(log-dlt-lib_INCLUDE_DIR  "${log-dlt-lib_CONFIG_DIR}/../../../include" ABSOLUTE)
get_filename_component(log-dlt-lib_LIBRARY_DIRS "${log-dlt-lib_CONFIG_DIR}/../../" ABSOLUTE)
  
# build list of all libraries
set(log-dlt-lib_LIBRARIES xaap::log-dlt)
 
# build path of all include directories
get_target_property(log-dlt-lib_INCLUDE_DIRS xaap::log-dlt INTERFACE_INCLUDE_DIRECTORIES)
 
# handle the QUIETLY and REQUIRED arguments and set log-dlt-lib_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(log-dlt-lib DEFAULT_MSG log-dlt-lib_LIBRARIES log-dlt-lib_INCLUDE_DIR)

# support of old style export variables
set(LOG_DLT_LIB_FOUND ${log-dlt-lib_FOUND})
set(LOG_DLT_LIB_CONFIG_DIR ${log-dlt-lib_CONFIG_DIR})
set(LOG_DLT_LIB_INCLUDE_DIR ${log-dlt-lib_INCLUDE_DIR})
set(LOG_DLT_LIB_INCLUDE_DIRS ${log-dlt-lib_INCLUDE_DIRS})
set(LOG_DLT_LIB_LIBRARY_DIRS ${log-dlt-lib_LIBRARY_DIRS})
set(LOG_DLT_LIB_LIBRARIES ${log-dlt-lib_LIBRARIES})
set(LOG_DLT_LIB_VERSION ${log-dlt-lib_VERSION})

# set the LOG_DLT_LIB_INCLUDE_DIR LOG_DLT_LIB_LIBRARY variables as advanced
mark_as_advanced(LOG_DLT_LIB_INCLUDE_DIR LOG_DLT_LIB_LIBRARY)

