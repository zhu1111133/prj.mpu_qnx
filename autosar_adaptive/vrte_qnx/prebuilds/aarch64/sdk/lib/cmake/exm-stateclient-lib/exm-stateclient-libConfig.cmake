# Connecting Applications to exm-aap-execution-manager config
#
# Targets:
# xaap::exec-stateclient              Library based on the AUTOSAR Execution Client API
#
# DEPRECATED variables are:
# EXM_STATECLIENT_LIB_FOUND           True when exm-aap-execution-manager was found
# EXM_STATECLIENT_LIB_INCLUDE_DIRS    Include directories of exm-aap-execution-manager and its dependencies
# EXM_STATECLIENT_LIB_LIBRARY_DIRS    Library directories of exm-aap-execution-manager and its dependencies
# EXM_STATECLIENT_LIB_LIBRARIES       All required libraries of exm-aap-execution-manager and its dependencies
# EXM_STATECLIENT_LIB_VERSION         exm-aap-execution-manager version
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET RB-EXM_EXPORTS OR RB-EXM_LINKER_EXPORTS        !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !


####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was exm-stateclient-libConfig.cmake.in                            ########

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

###########################################################
########### Add Secondary level dependencies ##############
include(CMakeFindDependencyMacro)
find_dependency(core-types REQUIRED)
find_dependency(safe-json-parser-lib REQUIRED) # xaap::exec-thclt also needs to be exported.

# exm-stateclient-lib targets
include("${CMAKE_CURRENT_LIST_DIR}/exm-stateclient-libTargets.cmake")

check_required_components(exm-stateclient-lib)

###########################################################
################ DEPRECATED Variables #####################
# build the current directory path
get_filename_component(EXM_STATECLIENT_LIB_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(EXM_STATECLIENT_LIB_INCLUDE_DIR  "${EXM_STATECLIENT_LIB_CONFIG_DIR}/../../../include" ABSOLUTE)
# build lib directory path
get_filename_component(EXM_STATECLIENT_LIB_LIBRARY_DIRS "${EXM_STATECLIENT_LIB_CONFIG_DIR}/../../" ABSOLUTE)

set(EXM_STATECLIENT_LIB_LIBRARIES xaap::exec-stateclient)

###########################################################
################ include path #############################
get_target_property(EXM_STATECLIENT_LIB_INCLUDE_DIRS xaap::exec-stateclient INTERFACE_INCLUDE_DIRECTORIES)

############################################################################################
# handle the QUIETLY and REQUIRED arguments and set EXM_AAP_EXECUTION_MANAGER_COMMON_STATECLIENT_LIB_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(EXM_STATECLIENT_LIB DEFAULT_MSG EXM_STATECLIENT_LIB_LIBRARIES EXM_STATECLIENT_LIB_INCLUDE_DIR)
# set the EXM_STATECLIENT_LIB_INCLUDE_DIR EXM_STATECLIENT_LIB_LIBRARY variables as advanced
mark_as_advanced(EXM_STATECLIENT_LIB_INCLUDE_DIR EXM_STATECLIENT_LIB_LIBRARY)
