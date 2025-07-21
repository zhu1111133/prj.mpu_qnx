#----------------------------------------------------------------
# Generated CMake target import file for configuration "DEBUG".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "dia-diagnostic-manager::rb-diag" for configuration "DEBUG"
set_property(TARGET dia-diagnostic-manager::rb-diag APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
set_target_properties(dia-diagnostic-manager::rb-diag PROPERTIES
  IMPORTED_LINK_DEPENDENT_LIBRARIES_DEBUG "xaap::exec"
  IMPORTED_LOCATION_DEBUG "${_IMPORT_PREFIX}/lib/librb-diag.so"
  IMPORTED_SONAME_DEBUG "librb-diag.so"
  )

list(APPEND _cmake_import_check_targets dia-diagnostic-manager::rb-diag )
list(APPEND _cmake_import_check_files_for_dia-diagnostic-manager::rb-diag "${_IMPORT_PREFIX}/lib/librb-diag.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
