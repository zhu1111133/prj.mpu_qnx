#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "xaap::exec-processstate" for configuration ""
set_property(TARGET xaap::exec-processstate APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(xaap::exec-processstate PROPERTIES
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/libxaap-processstate-client.so"
  IMPORTED_SONAME_NOCONFIG "libxaap-processstate-client.so"
  )

list(APPEND _cmake_import_check_targets xaap::exec-processstate )
list(APPEND _cmake_import_check_files_for_xaap::exec-processstate "${_IMPORT_PREFIX}/lib/libxaap-processstate-client.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
