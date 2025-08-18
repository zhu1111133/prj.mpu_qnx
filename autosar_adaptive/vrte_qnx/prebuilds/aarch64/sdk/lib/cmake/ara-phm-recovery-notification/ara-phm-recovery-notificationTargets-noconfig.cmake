#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "xaap::phm-recovery" for configuration ""
set_property(TARGET xaap::phm-recovery APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(xaap::phm-recovery PROPERTIES
  IMPORTED_LINK_DEPENDENT_LIBRARIES_NOCONFIG "COM::com-communication-manager;vrte::flatcfg;xaap::log"
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/librb-phm-recovery-notification.so"
  IMPORTED_SONAME_NOCONFIG "librb-phm-recovery-notification.so"
  )

list(APPEND _cmake_import_check_targets xaap::phm-recovery )
list(APPEND _cmake_import_check_files_for_xaap::phm-recovery "${_IMPORT_PREFIX}/lib/librb-phm-recovery-notification.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
