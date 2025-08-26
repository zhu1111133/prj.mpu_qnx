#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "ara::per" for configuration ""
set_property(TARGET ara::per APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(ara::per PROPERTIES
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/librb-per.so.6.6.19"
  IMPORTED_SONAME_NOCONFIG "librb-per.so.6"
  )

list(APPEND _cmake_import_check_targets ara::per )
list(APPEND _cmake_import_check_files_for_ara::per "${_IMPORT_PREFIX}/lib/librb-per.so.6.6.19" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
