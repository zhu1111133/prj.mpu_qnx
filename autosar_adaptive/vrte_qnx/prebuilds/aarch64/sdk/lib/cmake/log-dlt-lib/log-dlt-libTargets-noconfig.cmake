#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "xaap::log-dlt" for configuration ""
set_property(TARGET xaap::log-dlt APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(xaap::log-dlt PROPERTIES
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/librb-dlt.so.5.0.34"
  IMPORTED_SONAME_NOCONFIG "librb-dlt.so.5"
  )

list(APPEND _cmake_import_check_targets xaap::log-dlt )
list(APPEND _cmake_import_check_files_for_xaap::log-dlt "${_IMPORT_PREFIX}/lib/librb-dlt.so.5.0.34" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
