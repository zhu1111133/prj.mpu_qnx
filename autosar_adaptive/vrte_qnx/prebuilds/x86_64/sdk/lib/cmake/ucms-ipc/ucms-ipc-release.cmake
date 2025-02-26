#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "UCMS::ucms-ipc" for configuration "Release"
set_property(TARGET UCMS::ucms-ipc APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(UCMS::ucms-ipc PROPERTIES
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libara-ucms-ipc.so"
  IMPORTED_SONAME_RELEASE "libara-ucms-ipc.so"
  )

list(APPEND _cmake_import_check_targets UCMS::ucms-ipc )
list(APPEND _cmake_import_check_files_for_UCMS::ucms-ipc "${_IMPORT_PREFIX}/lib/libara-ucms-ipc.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
