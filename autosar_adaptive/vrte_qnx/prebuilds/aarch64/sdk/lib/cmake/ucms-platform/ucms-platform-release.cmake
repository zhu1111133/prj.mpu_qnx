#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "UCMS::ucms-platform-gen" for configuration "Release"
set_property(TARGET UCMS::ucms-platform-gen APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(UCMS::ucms-platform-gen PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "CXX"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libucms-aragen.a"
  )

list(APPEND _cmake_import_check_targets UCMS::ucms-platform-gen )
list(APPEND _cmake_import_check_files_for_UCMS::ucms-platform-gen "${_IMPORT_PREFIX}/lib/libucms-aragen.a" )

# Import target "UCMS::ucms-platform-lib" for configuration "Release"
set_property(TARGET UCMS::ucms-platform-lib APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(UCMS::ucms-platform-lib PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "CXX"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libucms-core.a"
  )

list(APPEND _cmake_import_check_targets UCMS::ucms-platform-lib )
list(APPEND _cmake_import_check_files_for_UCMS::ucms-platform-lib "${_IMPORT_PREFIX}/lib/libucms-core.a" )

# Import target "UCMS::ucms-platform-app" for configuration "Release"
set_property(TARGET UCMS::ucms-platform-app APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(UCMS::ucms-platform-app PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "CXX"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libucms-posix.a"
  )

list(APPEND _cmake_import_check_targets UCMS::ucms-platform-app )
list(APPEND _cmake_import_check_files_for_UCMS::ucms-platform-app "${_IMPORT_PREFIX}/lib/libucms-posix.a" )

# Import target "UCMS::ucms-platform-ara" for configuration "Release"
set_property(TARGET UCMS::ucms-platform-ara APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(UCMS::ucms-platform-ara PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "CXX"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libucms-ara.a"
  )

list(APPEND _cmake_import_check_targets UCMS::ucms-platform-ara )
list(APPEND _cmake_import_check_files_for_UCMS::ucms-platform-ara "${_IMPORT_PREFIX}/lib/libucms-ara.a" )

# Import target "UCMS::ucms-platform-rte" for configuration "Release"
set_property(TARGET UCMS::ucms-platform-rte APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(UCMS::ucms-platform-rte PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "CXX"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libucms-processing.a"
  )

list(APPEND _cmake_import_check_targets UCMS::ucms-platform-rte )
list(APPEND _cmake_import_check_files_for_UCMS::ucms-platform-rte "${_IMPORT_PREFIX}/lib/libucms-processing.a" )

# Import target "UCMS::ucm-pkgmanager" for configuration "Release"
set_property(TARGET UCMS::ucm-pkgmanager APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(UCMS::ucm-pkgmanager PROPERTIES
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/ucm-pkgmanager/bin/ara-pkgmanagerd"
  )

list(APPEND _cmake_import_check_targets UCMS::ucm-pkgmanager )
list(APPEND _cmake_import_check_files_for_UCMS::ucm-pkgmanager "${_IMPORT_PREFIX}/ucm-pkgmanager/bin/ara-pkgmanagerd" )

# Import target "UCMS::ucms-bt-helpers-lib" for configuration "Release"
set_property(TARGET UCMS::ucms-bt-helpers-lib APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(UCMS::ucms-bt-helpers-lib PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "CXX"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libucms-bt-helpers-lib.a"
  )

list(APPEND _cmake_import_check_targets UCMS::ucms-bt-helpers-lib )
list(APPEND _cmake_import_check_files_for_UCMS::ucms-bt-helpers-lib "${_IMPORT_PREFIX}/lib/libucms-bt-helpers-lib.a" )

# Import target "UCMS::ucms-nomocks-utlib-collection" for configuration "Release"
set_property(TARGET UCMS::ucms-nomocks-utlib-collection APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(UCMS::ucms-nomocks-utlib-collection PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "CXX"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libucms-nomocks-utlib-collection.a"
  )

list(APPEND _cmake_import_check_targets UCMS::ucms-nomocks-utlib-collection )
list(APPEND _cmake_import_check_files_for_UCMS::ucms-nomocks-utlib-collection "${_IMPORT_PREFIX}/lib/libucms-nomocks-utlib-collection.a" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
