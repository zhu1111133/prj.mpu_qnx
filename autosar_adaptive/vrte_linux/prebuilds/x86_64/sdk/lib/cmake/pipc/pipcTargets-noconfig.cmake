#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "pipc::pipc" for configuration ""
set_property(TARGET pipc::pipc APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(pipc::pipc PROPERTIES
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/libpipc.so"
  IMPORTED_SONAME_NOCONFIG "libpipc.so"
  )

list(APPEND _IMPORT_CHECK_TARGETS pipc::pipc )
list(APPEND _IMPORT_CHECK_FILES_FOR_pipc::pipc "${_IMPORT_PREFIX}/lib/libpipc.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
