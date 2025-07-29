#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "vrte::flatcfg" for configuration ""
set_property(TARGET vrte::flatcfg APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(vrte::flatcfg PROPERTIES
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/libflatcfg.so.5.4.12"
  IMPORTED_SONAME_NOCONFIG "libflatcfg.so.5"
  )

list(APPEND _cmake_import_check_targets vrte::flatcfg )
list(APPEND _cmake_import_check_files_for_vrte::flatcfg "${_IMPORT_PREFIX}/lib/libflatcfg.so.5.4.12" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
