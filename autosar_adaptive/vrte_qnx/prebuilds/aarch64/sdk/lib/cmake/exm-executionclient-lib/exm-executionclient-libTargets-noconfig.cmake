#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "xaap::exec" for configuration ""
set_property(TARGET xaap::exec APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(xaap::exec PROPERTIES
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/librb-ara-exec.so"
  IMPORTED_SONAME_NOCONFIG "librb-ara-exec.so"
  )

list(APPEND _cmake_import_check_targets xaap::exec )
list(APPEND _cmake_import_check_files_for_xaap::exec "${_IMPORT_PREFIX}/lib/librb-ara-exec.so" )

# Import target "xaap::exec-thclt" for configuration ""
set_property(TARGET xaap::exec-thclt APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(xaap::exec-thclt PROPERTIES
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/librb-thclt.so"
  IMPORTED_SONAME_NOCONFIG "librb-thclt.so"
  )

list(APPEND _cmake_import_check_targets xaap::exec-thclt )
list(APPEND _cmake_import_check_files_for_xaap::exec-thclt "${_IMPORT_PREFIX}/lib/librb-thclt.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
