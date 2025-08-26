#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "xaap::exec-stateclient" for configuration ""
set_property(TARGET xaap::exec-stateclient APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(xaap::exec-stateclient PROPERTIES
  IMPORTED_LINK_DEPENDENT_LIBRARIES_NOCONFIG "xaap::exec-stateclient-thclt"
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/librb-ara-exec-state-client.so"
  IMPORTED_SONAME_NOCONFIG "librb-ara-exec-state-client.so"
  )

list(APPEND _cmake_import_check_targets xaap::exec-stateclient )
list(APPEND _cmake_import_check_files_for_xaap::exec-stateclient "${_IMPORT_PREFIX}/lib/librb-ara-exec-state-client.so" )

# Import target "xaap::exec-stateclient-thclt" for configuration ""
set_property(TARGET xaap::exec-stateclient-thclt APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(xaap::exec-stateclient-thclt PROPERTIES
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/librb-thclt.so"
  IMPORTED_SONAME_NOCONFIG "librb-thclt.so"
  )

list(APPEND _cmake_import_check_targets xaap::exec-stateclient-thclt )
list(APPEND _cmake_import_check_files_for_xaap::exec-stateclient-thclt "${_IMPORT_PREFIX}/lib/librb-thclt.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
