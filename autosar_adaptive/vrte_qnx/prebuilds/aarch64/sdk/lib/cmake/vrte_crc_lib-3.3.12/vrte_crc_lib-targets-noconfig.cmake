#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "vrte::crc" for configuration ""
set_property(TARGET vrte::crc APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(vrte::crc PROPERTIES
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/libvrte_crc_lib.so.3.3.12"
  IMPORTED_SONAME_NOCONFIG "libvrte_crc_lib.so.3"
  )

list(APPEND _cmake_import_check_targets vrte::crc )
list(APPEND _cmake_import_check_files_for_vrte::crc "${_IMPORT_PREFIX}/lib/libvrte_crc_lib.so.3.3.12" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
