#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "crypto::crypto_api" for configuration ""
set_property(TARGET crypto::crypto_api APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(crypto::crypto_api PROPERTIES
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/libcrypto_api.so"
  IMPORTED_SONAME_NOCONFIG "libcrypto_api.so"
  )

list(APPEND _IMPORT_CHECK_TARGETS crypto::crypto_api )
list(APPEND _IMPORT_CHECK_FILES_FOR_crypto::crypto_api "${_IMPORT_PREFIX}/lib/libcrypto_api.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
