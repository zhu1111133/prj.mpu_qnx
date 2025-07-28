# Targets:
# xaap::sec-tls       TLS library to setup a TLS secure communication over an existing network connection
#
# DEPRECATED Variables:
# TLS_FOUND           True when TLS was found
# TLS_INCLUDE_DIRS    Include directories of tls and its dependencies
# TLS_VERSION         TLS version
# TLS_LIBRARY_DIRS    Library directories of TLS
# TLS_LIBRARIES       All required libraries of TLS and its dependencies


####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was tlsConfig.cmake.in                            ########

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
find_dependency(crypto REQUIRED)
find_dependency(log-framework-if REQUIRED)
find_dependency(wolfssl REQUIRED)

# tls targets
include("${CMAKE_CURRENT_LIST_DIR}/tlsTargets.cmake")

check_required_components(tls)

# DEPRECATED tls variables
# set version of the offered libs
set(TLS_VERSION "1.4.1")

# build the current directory path
get_filename_component(TLS_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(TLS_INCLUDE_DIR  "${TLS_DIR}/../../../include" ABSOLUTE)
# build lib directory path
get_filename_component(TLS_LIBRARY_DIRS "${TLS_DIR}/../../" ABSOLUTE)

###########################################################
################ build list of all libraries ##############
set(TLS_LIBRARIES xaap::sec-tls)
    
###########################################################
################ include path #############################
get_target_property(TLS_INCLUDE_DIRS xaap::sec-tls INTERFACE_INCLUDE_DIRECTORIES)

# handle the QUIETLY and REQUIRED arguments and set TLS_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(TLS DEFAULT_MSG TLS_LIBRARIES TLS_INCLUDE_DIR)
