# Connecting Applications to exm-aap-execution-manager config
#
# Targets:
# xaap::exec                              Library based on the AUTOSAR Execution Client API
# xaap::exec-thclt                        Library for the Thread Client
#
# Exported variables are:
# EXM_EXECUTIONCLIENT_LIB_DSLS_DIR        Directory of the dsl file
# EXM_EXECUTIONCLIENT_LIB_EXM_DSLS        Path to the dsl file
#
# DEPRECATED variables are:
# EXM_EXECUTIONCLIENT_LIB_FOUND           True when exm-aap-execution-manager was found
# EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS    Include directories of exm-aap-execution-manager and its dependencies
# EXM_EXECUTIONCLIENT_LIB_LIBRARY_DIRS    Library directories of exm-aap-execution-manager and its dependencies
# EXM_EXECUTIONCLIENT_LIB_LIBRARIES       All required libraries of exm-aap-execution-manager and its dependencies
# EXM_EXECUTIONCLIENT_LIB_VERSION         exm-aap-execution-manager version

#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET RB-EXM_EXPORTS OR RB-EXM_LINKER_EXPORTS        !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !


####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was exm-executionclient-libConfig.cmake.in                            ########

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
find_dependency(safe-json-parser-lib REQUIRED)

# exm-executionclient-lib targets
include("${CMAKE_CURRENT_LIST_DIR}/exm-executionclient-libTargets.cmake")

check_required_components(exm-executionclient-lib)

###########################################################
################ Exported Variables #######################

# build the current directory path
get_filename_component(EXM_EXECUTIONCLIENT_LIB_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIR  "${EXM_EXECUTIONCLIENT_LIB_CONFIG_DIR}/../../../include" ABSOLUTE)
# build dsl directory path
get_filename_component(EXM_EXECUTIONCLIENT_LIB_DSLS_DIR "${EXM_EXECUTIONCLIENT_LIB_CONFIG_DIR}/../../../studioartifacts/dsls" ABSOLUTE) 
# build dsl file path
get_filename_component(EXM_EXECUTIONCLIENT_LIB_EXM_DSLS "${EXM_EXECUTIONCLIENT_LIB_DSLS_DIR}/EXM.ecucfgdsl" ABSOLUTE) 

###########################################################
################ dsl path #################################
set(        EXM_EXECUTIONCLIENT_LIB_DSLS_DIR "${EXM_EXECUTIONCLIENT_LIB_DSLS_DIR}")
set(        EXM_EXECUTIONCLIENT_LIB_EXM_DSLS "${EXM_EXECUTIONCLIENT_LIB_EXM_DSLS}")

###########################################################
################ DEPRECATED Variables #####################
# build lib directory path
get_filename_component(EXM_EXECUTIONCLIENT_LIB_LIBRARY_DIRS "${EXM_EXECUTIONCLIENT_LIB_CONFIG_DIR}/../../" ABSOLUTE)

set(EXM_EXECUTIONCLIENT_LIB_LIBRARIES
    xaap::exec
    xaap::exec-thclt)

###########################################################
################ include path #############################
get_target_property(exm_executionclient_INCLUDE_DIRS xaap::exec INTERFACE_INCLUDE_DIRECTORIES)
get_target_property(exm_threadclient_INCLUDE_DIRS xaap::exec-thclt INTERFACE_INCLUDE_DIRECTORIES)
set(EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS 
    "${exm_executionclient_INCLUDE_DIRS}"
    "${exm_threadclient_INCLUDE_DIRS}"
)

############################################################################################
# handle the QUIETLY and REQUIRED arguments and set EXM_EXECUTIONCLIENT_LIB_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(EXM_EXECUTIONCLIENT_LIB DEFAULT_MSG EXM_EXECUTIONCLIENT_LIB_LIBRARIES EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIR EXM_EXECUTIONCLIENT_LIB_DSLS_DIR EXM_EXECUTIONCLIENT_LIB_EXM_DSLS)
# set the EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIR variables as advanced
mark_as_advanced(EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIR EXM_EXECUTIONCLIENT_LIB_DSLS_DIR EXM_EXECUTIONCLIENT_LIB_EXM_DSLS)
