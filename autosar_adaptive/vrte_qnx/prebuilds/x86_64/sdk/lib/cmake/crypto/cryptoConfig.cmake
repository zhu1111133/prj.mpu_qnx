# Exported variables are:
# CRYPTO_FOUND           	True when CRYPTO was found
# CRYPTO_INCLUDE_DIRS    	Include directories of CRYPTO and its dependencies
# CRYPTO_LIBRARY_DIRS    	Library directories of CRYPTO and its dependencies
# CRYPTO_LIBRARIES       	All required libraries of CRYPTO and its dependencies
# CRYPTO_VERSION         	CRYPTO version

# set version of the offered libs
set(crypto_VERSION 1.0.0)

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

# find the crypto library
find_library(crypto_LIBRARY NAMES crypto_api PATHS ${crypto_LIBRARY_DIR})

# find dependencies
find_package(core-types CONFIG REQUIRED)
find_package(log-framework-if CONFIG REQUIRED)
find_package(exm-executionclient-lib CONFIG REQUIRED)

# build list of all libraries
set(crypto_LIBRARIES
  ${core-types_LIBRARIES}
  ${log-framework-if_LIBRARIES}
  ${exm-executionclient-lib_LIBRARIES}
  ${crypto_LIBRARY}
)

if(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
  list(APPEND crypto_LIBRARIES rt)
endif()

if(${CMAKE_SYSTEM_NAME} MATCHES "QNX")
  list(APPEND crypto_LIBRARIES socket c)
endif()

# build path of all include directories
set(crypto_INCLUDE_DIRS
  ${crypto_INCLUDE_DIR}
  ${core-types_INCLUDE_DIRS}
  ${log-framework-if_INCLUDE_DIRS}
  ${exm-executionclient-lib_INCLUDE_DIRS}
)

# build path of all library directories
set(crypto_LIBRARY_DIRS
  ${crypto_LIBRARY_DIR}
  ${core-types_LIBRARY_DIRS}
  ${log-framework-if_LIBRARY_DIRS}
  ${exm-executionclient-lib_LIBRARY_DIRS}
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

# set the CRYPTO_INCLUDE_DIR CRYPTO_LIBRARY variables as advanced
mark_as_advanced(CRYPTO_INCLUDE_DIR CRYPTO_LIBRARY)
