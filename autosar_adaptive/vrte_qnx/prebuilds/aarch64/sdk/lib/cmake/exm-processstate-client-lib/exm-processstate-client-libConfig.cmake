# Connecting Applications to ProcessDataBaseClient and ProcessStateClient library
#
# Targets:
# xaap::exec-processstate                     Execution Management ProcessDatabaseClient and ProcessStateClient lib
#
# DEPRECATED variables are:
# EXM_PROCESSSTATE_CLIENT_LIB_FOUND           True when ProcessDataBaseClient and ProcessStateClient library was found
# EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIRS    Include directories of ProcessDataBaseClient and ProcessStateClient and their dependencies
# EXM_PROCESSSTATE_CLIENT_LIB_LIBRARY_DIRS    Library directories of ProcessDataBaseClient and ProcessStateClient and their dependencies
# EXM_PROCESSSTATE_CLIENT_LIB_LIBRARIES       All required libraries of ProcessDataBaseClient and ProcessStateClient and their dependencies
# EXM_PROCESSSTATE_CLIENT_LIB_VERSION         ProcessDataBaseClient and ProcessStateClient library version
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET RB-EXM_EXPORTS OR RB-EXM_LINKER_EXPORTS        !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !


####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was exm-processstate-client-libConfig.cmake.in                            ########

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
find_dependency(pipc_sa REQUIRED)

# exm-processstate-client-lib targets
include("${CMAKE_CURRENT_LIST_DIR}/exm-processstate-client-libTargets.cmake")

check_required_components(exm-processstate-client-lib)

###########################################################
################ DEPRECATED Variables #####################
# build the current directory path
get_filename_component(EXM_PROCESSSTATE_CLIENT_LIB_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIR  "${EXM_PROCESSSTATE_CLIENT_LIB_CONFIG_DIR}/../../../include" ABSOLUTE)
# build lib directory path
get_filename_component(EXM_PROCESSSTATE_CLIENT_LIB_LIBRARY_DIRS "${EXM_PROCESSSTATE_CLIENT_LIB_CONFIG_DIR}/../../" ABSOLUTE)

set(EXM_PROCESSSTATE_CLIENT_LIB_LIBRARIES xaap::exec-processstate)

###########################################################
################ include path #############################
get_target_property(EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIRS xaap::exec-processstate INTERFACE_INCLUDE_DIRECTORIES)

############################################################################################
# handle the QUIETLY and REQUIRED arguments and set EXM_AAP_EXECUTION_MANAGER_COMMON_STATECLIENT_LIB_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(EXM_PROCESSSTATE_CLIENT_LIB DEFAULT_MSG EXM_PROCESSSTATE_CLIENT_LIB_LIBRARIES EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIR)
# set the EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIR variables as advanced
mark_as_advanced(EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIR)
