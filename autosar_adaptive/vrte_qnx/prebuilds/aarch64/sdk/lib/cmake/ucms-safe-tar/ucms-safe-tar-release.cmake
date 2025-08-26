#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "UCM::ucms-safe-tar" for configuration "Release"
set_property(TARGET UCM::ucms-safe-tar APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(UCM::ucms-safe-tar PROPERTIES
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libara-ucms-safe-tar.so"
  IMPORTED_SONAME_RELEASE "libara-ucms-safe-tar.so"
  )

list(APPEND _cmake_import_check_targets UCM::ucms-safe-tar )
list(APPEND _cmake_import_check_files_for_UCM::ucms-safe-tar "${_IMPORT_PREFIX}/lib/libara-ucms-safe-tar.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
