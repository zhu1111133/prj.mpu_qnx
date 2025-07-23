# Exported variables are:
# CRYPTO_PROVIDER_SDK_FOUND           	True when CRYPTO was found
# CRYPTO_PROVIDER_SDK_INCLUDE_DIRS    	Include directories of CRYPTO and its dependencies
#X CRYPTO_PROVIDER_SDK_LIBRARY_DIRS    	Library directories of CRYPTO and its dependencies
#X CRYPTO_PROVIDER_SDK_LIBRARIES       	All required libraries of CRYPTO and its dependencies
# CRYPTO_PROVIDER_SDK_VERSION         	CRYPTO version

# set version of the offered libs
set(crypto-provider-sdk_VERSION 1.0.0)

# build the current directory path
get_filename_component(crypto-provider-sdk_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(crypto-provider-sdk_INCLUDE_DIR  "${crypto-provider-sdk_CONFIG_DIR}/../../../include" ABSOLUTE)
# build lib directory path
get_filename_component(crypto-provider-sdk_LIBRARY_DIR "${crypto-provider-sdk_CONFIG_DIR}/../../" ABSOLUTE)

# build path of all include directories
set(crypto-provider-sdk_INCLUDE_DIRS
  ${crypto-provider-sdk_INCLUDE_DIR}
  # ${CORE_TYPES_INCLUDE_DIRS}
  )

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
mark_as_advanced(CRYPTO_PROVIDER_SDK_INCLUDE_DIR CRYPTO_PROVIDER_SDK_LIBRARY)
