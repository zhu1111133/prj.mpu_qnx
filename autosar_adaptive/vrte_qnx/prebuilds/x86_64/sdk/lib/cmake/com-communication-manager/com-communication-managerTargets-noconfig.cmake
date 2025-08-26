#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "COM::com-communication-manager" for configuration ""
set_property(TARGET COM::com-communication-manager APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(COM::com-communication-manager PROPERTIES
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/libcom-communication-manager.so"
  IMPORTED_SONAME_NOCONFIG "libcom-communication-manager.so"
  )

list(APPEND _cmake_import_check_targets COM::com-communication-manager )
list(APPEND _cmake_import_check_files_for_COM::com-communication-manager "${_IMPORT_PREFIX}/lib/libcom-communication-manager.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
