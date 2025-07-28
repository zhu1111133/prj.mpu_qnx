#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "xaap::log-core" for configuration ""
set_property(TARGET xaap::log-core APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(xaap::log-core PROPERTIES
  IMPORTED_LINK_DEPENDENT_LIBRARIES_NOCONFIG "xaap::exec-thclt;vrte::flatcfg"
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/librb-aralog-core.so"
  IMPORTED_SONAME_NOCONFIG "librb-aralog-core.so"
  )

list(APPEND _cmake_import_check_targets xaap::log-core )
list(APPEND _cmake_import_check_files_for_xaap::log-core "${_IMPORT_PREFIX}/lib/librb-aralog-core.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
