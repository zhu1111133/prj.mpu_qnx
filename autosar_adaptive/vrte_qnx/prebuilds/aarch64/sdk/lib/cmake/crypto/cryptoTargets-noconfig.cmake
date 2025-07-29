#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "xaap::crypto" for configuration ""
set_property(TARGET xaap::crypto APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(xaap::crypto PROPERTIES
  IMPORTED_LINK_DEPENDENT_LIBRARIES_NOCONFIG "xaap::log"
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/libcrypto_api.so"
  IMPORTED_SONAME_NOCONFIG "libcrypto_api.so"
  )

list(APPEND _cmake_import_check_targets xaap::crypto )
list(APPEND _cmake_import_check_files_for_xaap::crypto "${_IMPORT_PREFIX}/lib/libcrypto_api.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
