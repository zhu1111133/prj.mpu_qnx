# Targets:
# xaap::crypto            Crypto library which supports public-key and symmetric-key cryptography
#
# Exported variables are:
# CRYPTO_DSLS             DSL file of CRYPTO
#
# DEPRECATED Variables:
# CRYPTO_FOUND           	True when CRYPTO was found
# CRYPTO_INCLUDE_DIRS    	Include directories of CRYPTO and its dependencies
# CRYPTO_LIBRARY_DIRS    	Library directories of CRYPTO and its dependencies
# CRYPTO_LIBRARIES       	All required libraries of CRYPTO and its dependencies
# CRYPTO_VERSION         	CRYPTO version


####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was cryptoConfig.cmake.in                            ########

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
find_dependency(log-framework-if)

# Crypto targets
include("${CMAKE_CURRENT_LIST_DIR}/cryptoTargets.cmake")

check_required_components(crypto)

# DEPRECATED variables
# set version of the offered libs
set(crypto_VERSION "9.6.5")

set(crypto_LIBRARIES xaap::crypto)
get_target_property(crypto_INCLUDE_DIRS xaap::crypto INTERFACE_INCLUDE_DIRECTORIES)

# build the current directory path
get_filename_component(crypto_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(crypto_INCLUDE_DIR  "${crypto_CONFIG_DIR}/../../../include" ABSOLUTE)
# build lib directory path
get_filename_component(crypto_LIBRARY_DIR "${crypto_CONFIG_DIR}/../../" ABSOLUTE)
# build dsl directory path
get_filename_component(crypto_DSL_DIR  "${crypto_CONFIG_DIR}/../../../studioartifacts/dsls" ABSOLUTE)

# dsl file path
set(crypto_DSLS "${crypto_DSL_DIR}/CRYPTO.ecucfgdsl")

# build path of all library directories
set(crypto_LIBRARY_DIRS
  ${crypto_LIBRARY_DIR}
  ${core-types_LIBRARY_DIRS}
)

# handle the QUIETLY and REQUIRED arguments and set crypto_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(crypto DEFAULT_MSG crypto_LIBRARIES crypto_INCLUDE_DIR)

# support of old style export variables
set(CRYPTO_FOUND ${crypto_FOUND})
set(CRYPTO_CONFIG_DIR ${crypto_CONFIG_DIR})
set(CRYPTO_INCLUDE_DIR ${crypto_INCLUDE_DIR})
set(CRYPTO_INCLUDE_DIRS ${crypto_INCLUDE_DIRS})
set(CRYPTO_LIBRARY_DIRS ${crypto_LIBRARY_DIRS})
set(CRYPTO_LIBRARIES ${crypto_LIBRARIES})
set(CRYPTO_VERSION ${crypto_VERSION})
set(CRYPTO_DSL_DIR ${crypto_DSL_DIR})
set(CRYPTO_DSLS ${crypto_DSLS})

# set the CRYPTO_INCLUDE_DIR variables as advanced
mark_as_advanced(CRYPTO_INCLUDE_DIR)
