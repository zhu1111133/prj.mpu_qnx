#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "ara::core" for configuration ""
set_property(TARGET ara::core APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(ara::core PROPERTIES
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/libcore-types.so.5.1.4"
  IMPORTED_SONAME_NOCONFIG "libcore-types.so.5"
  )

list(APPEND _cmake_import_check_targets ara::core )
list(APPEND _cmake_import_check_files_for_ara::core "${_IMPORT_PREFIX}/lib/libcore-types.so.5.1.4" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
