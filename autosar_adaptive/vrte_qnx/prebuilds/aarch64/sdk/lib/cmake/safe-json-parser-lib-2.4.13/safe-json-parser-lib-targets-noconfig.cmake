#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "vrte::json" for configuration ""
set_property(TARGET vrte::json APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(vrte::json PROPERTIES
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/librb-json-parser.so.2.4.13"
  IMPORTED_SONAME_NOCONFIG "librb-json-parser.so.2"
  )

list(APPEND _cmake_import_check_targets vrte::json )
list(APPEND _cmake_import_check_files_for_vrte::json "${_IMPORT_PREFIX}/lib/librb-json-parser.so.2.4.13" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
