#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "xaap::tsync-ptp" for configuration ""
set_property(TARGET xaap::tsync-ptp APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(xaap::tsync-ptp PROPERTIES
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/librb-tsync-ptp.so.6.2.4"
  IMPORTED_SONAME_NOCONFIG "librb-tsync-ptp.so.6"
  )

list(APPEND _cmake_import_check_targets xaap::tsync-ptp )
list(APPEND _cmake_import_check_files_for_xaap::tsync-ptp "${_IMPORT_PREFIX}/lib/librb-tsync-ptp.so.6.2.4" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
