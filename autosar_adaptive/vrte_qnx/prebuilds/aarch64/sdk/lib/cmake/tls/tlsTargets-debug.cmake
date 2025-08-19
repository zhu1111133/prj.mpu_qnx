#----------------------------------------------------------------
# Generated CMake target import file for configuration "Debug".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "xaap::sec-tls" for configuration "Debug"
set_property(TARGET xaap::sec-tls APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
set_target_properties(xaap::sec-tls PROPERTIES
  IMPORTED_LINK_DEPENDENT_LIBRARIES_DEBUG "xaap::log;xaap::wolfssl"
  IMPORTED_LOCATION_DEBUG "${_IMPORT_PREFIX}/lib/librb-tls.so"
  IMPORTED_SONAME_DEBUG "librb-tls.so"
  )

list(APPEND _cmake_import_check_targets xaap::sec-tls )
list(APPEND _cmake_import_check_files_for_xaap::sec-tls "${_IMPORT_PREFIX}/lib/librb-tls.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
