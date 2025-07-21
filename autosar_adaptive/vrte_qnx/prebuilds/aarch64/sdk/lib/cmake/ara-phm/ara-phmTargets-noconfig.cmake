#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "xaap::phm" for configuration ""
set_property(TARGET xaap::phm APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(xaap::phm PROPERTIES
  IMPORTED_LINK_DEPENDENT_LIBRARIES_NOCONFIG "vrte::flatcfg;xaap::log"
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/librb-phm.so"
  IMPORTED_SONAME_NOCONFIG "librb-phm.so"
  )

list(APPEND _cmake_import_check_targets xaap::phm )
list(APPEND _cmake_import_check_files_for_xaap::phm "${_IMPORT_PREFIX}/lib/librb-phm.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
