# Targets:
# xaap::crypto-provider                 Crypto provider sdk for third party libraries
#
# DEPRECATED Variables:
# CRYPTO_PROVIDER_SDK_FOUND           	True when CRYPTO was found
# CRYPTO_PROVIDER_SDK_INCLUDE_DIRS    	Include directories of CRYPTO and its dependencies
#X CRYPTO_PROVIDER_SDK_LIBRARY_DIRS    	Library directories of CRYPTO and its dependencies
#X CRYPTO_PROVIDER_SDK_LIBRARIES       	All required libraries of CRYPTO and its dependencies
# CRYPTO_PROVIDER_SDK_VERSION         	CRYPTO version


####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was crypto-provider-sdkConfig.cmake.in                            ########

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

# Crypto targets
include("${CMAKE_CURRENT_LIST_DIR}/crypto-provider-sdkTargets.cmake")

check_required_components(crypto-provider-sdk)

# DEPRECATED variables
# set version of the offered libs
set(crypto-provider-sdk_VERSION "9.6.5")

# build the current directory path
get_filename_component(crypto-provider-sdk_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build lib directory path
get_filename_component(crypto-provider-sdk_LIBRARY_DIR "${crypto-provider-sdk_CONFIG_DIR}/../../" ABSOLUTE)

get_target_property(crypto-provider-sdk_INCLUDE_DIR xaap::crypto-provider INTERFACE_INCLUDE_DIRECTORIES)
get_target_property(crypto-provider-sdk_INCLUDE_DIRS xaap::crypto-provider INTERFACE_INCLUDE_DIRECTORIES)

# handle the QUIETLY and REQUIRED arguments and set crypto-provider-sdk_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(crypto-provider-sdk DEFAULT_MSG crypto-provider-sdk_INCLUDE_DIR)

# support of old style export variables
set(CRYPTO_PROVIDER_SDK_FOUND ${crypto-provider-sdk_FOUND})
set(CRYPTO_PROVIDER_SDK_CONFIG_DIR ${crypto-provider-sdk_CONFIG_DIR})
set(CRYPTO_PROVIDER_SDK_INCLUDE_DIR ${crypto-provider-sdk_INCLUDE_DIR})
set(CRYPTO_PROVIDER_SDK_INCLUDE_DIRS ${crypto-provider-sdk_INCLUDE_DIRS})
# set(CRYPTO_PROVIDER_SDK_LIBRARY_DIRS ${crypto_LIBRARY_DIRS})
# set(CRYPTO_PROVIDER_SDK_LIBRARIES ${crypto_LIBRARIES})
set(CRYPTO_PROVIDER_SDK_VERSION ${crypto-provider-sdk_VERSION})

# set the CRYPTO_INCLUDE_DIR CRYPTO_LIBRARY variables as advanced
mark_as_advanced(CRYPTO_PROVIDER_SDK_INCLUDE_DIR)
