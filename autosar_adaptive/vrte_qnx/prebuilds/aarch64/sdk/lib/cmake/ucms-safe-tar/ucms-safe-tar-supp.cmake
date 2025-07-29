## ============================================================================
## Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
##
## The reproduction, distribution and utilization of this document as well as
## the communication of its contents to others without explicit authorization
## is prohibited. Offenders will be held liable for the payment of damages.
##
## All rights reserved in the event of the grant of a patent,
## utility model or design.
## ============================================================================

get_filename_component(_current_cmake_file ${CMAKE_CURRENT_LIST_FILE} NAME)
message(STATUS)
message(STATUS "Loading ${_current_cmake_file} file...")

################################################################################
## Find and detect the UCMS packages
################################################################################
find_package(ucms-build CONFIG REQUIRED)

################################################################################
## Find and detect the Doxygen
################################################################################
if(NOT DEFINED DOXYGEN_FOUND)
  find_package(Doxygen COMPONENTS dot OPTIONAL_COMPONENTS mscgen dia)
endif(NOT DEFINED DOXYGEN_FOUND)
if(NOT ${DOXYGEN_FOUND})
  find_package(Doxygen COMPONENTS dot OPTIONAL_COMPONENTS mscgen dia)
endif(NOT ${DOXYGEN_FOUND})

################################################################################
## Find and detect the core-types library
################################################################################
if(NOT DEFINED core-types_FOUND)
  find_package(core-types REQUIRED)
  message(STATUS "-- core-types_FOUND              : ${core-types_FOUND}")
  message(STATUS "-- core-types_CONFIG_DIR         : ${core-types_CONFIG_DIR}")
  message(STATUS "-- core-types_INCLUDE_DIRS       : ${core-types_INCLUDE_DIRS}")
  message(STATUS "-- core-types_LIBRARY_DIRS       : ${core-types_LIBRARY_DIRS}")
  message(STATUS "-- core-types_LIBRARIES          : ${core-types_LIBRARIES}")
endif(NOT DEFINED core-types_FOUND)

################################################################################
## An interface library for the ucms-safe-tar
################################################################################
if(NOT TARGET UCMS::ucms-safe-tar-supp)
  add_library(UCMS::ucms-safe-tar-supp INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::ucms-safe-tar-supp
    INTERFACE ${core-types_LIBRARIES}
    INTERFACE UCMS::mkflags-library
  )

  # target_compile_options(UCMS::ucms-safe-tar-supp
  # )

  target_compile_definitions(UCMS::ucms-safe-tar-supp
    INTERFACE $<$<BOOL:${UCMS_SAFE_TAR_EUID_ROOT}>:UCMS_SAFE_TAR_EUID_ROOT=1>
  )

  target_include_directories(UCMS::ucms-safe-tar-supp
    INTERFACE ${core-types_INCLUDE_DIRS}
  )

  # target_include_directories(UCMS::ucms-safe-tar-supp SYSTEM
  # )
endif(NOT TARGET UCMS::ucms-safe-tar-supp)

################################################################################
## An interface library for UT scripts
################################################################################
if(NOT TARGET UCMS::ucms-safe-tar-ut-supp)
  add_library(UCMS::ucms-safe-tar-ut-supp INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::ucms-safe-tar-ut-supp
    INTERFACE ${core-types_LIBRARIES}
    INTERFACE UCMS::mkflags-library
  )
  
  target_compile_definitions(UCMS::ucms-safe-tar-ut-supp
    INTERFACE $<$<BOOL:${UCMS_SAFE_TAR_EUID_ROOT}>:UCMS_SAFE_TAR_EUID_ROOT=1>
  )

  target_include_directories(UCMS::ucms-safe-tar-ut-supp
    INTERFACE ${core-types_INCLUDE_DIRS}
  )

endif(NOT TARGET UCMS::ucms-safe-tar-ut-supp)

message(STATUS "Loading ${_current_cmake_file} file...: Done")
message(STATUS)