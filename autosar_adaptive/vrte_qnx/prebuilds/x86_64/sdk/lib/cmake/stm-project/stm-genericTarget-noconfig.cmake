#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "stm-generic" for configuration ""
set_property(TARGET stm-generic APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(stm-generic PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_NOCONFIG "CXX"
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/src/stm-project/stm-generic/lib/libstm-generic.a"
  )

list(APPEND _cmake_import_check_targets stm-generic )
list(APPEND _cmake_import_check_files_for_stm-generic "${_IMPORT_PREFIX}/src/stm-project/stm-generic/lib/libstm-generic.a" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
