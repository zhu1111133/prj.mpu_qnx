#----------------------------------------------------------------
# Generated CMake target import file for configuration "RelWithDebInfo".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "CycloneDDS-CXX::ddscxx" for configuration "RelWithDebInfo"
set_property(TARGET CycloneDDS-CXX::ddscxx APPEND PROPERTY IMPORTED_CONFIGURATIONS RELWITHDEBINFO)
set_target_properties(CycloneDDS-CXX::ddscxx PROPERTIES
  IMPORTED_LOCATION_RELWITHDEBINFO "${_IMPORT_PREFIX}/lib/libddscxx.so.0.10.4"
  IMPORTED_SONAME_RELWITHDEBINFO "libddscxx.so.0.10.4"
  )

list(APPEND _cmake_import_check_targets CycloneDDS-CXX::ddscxx )
list(APPEND _cmake_import_check_files_for_CycloneDDS-CXX::ddscxx "${_IMPORT_PREFIX}/lib/libddscxx.so.0.10.4" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
