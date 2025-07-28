## ============================================================================
## Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
##
## The reproduction, distribution and utilization of this document as well as
## the communication of its contents to others without explicit authorization
## is prohibited. Offenders will be held liable for the payment of damages.
##
## All rights reserved in the event of the grant of a patent,
## utility model or design.
## ============================================================================

message(STATUS)
message(STATUS "Loading 'supp-ucms-platform-if.cmake' file...")
message(STATUS)

################################################################################
## Find doxygen
################################################################################
if(NOT DEFINED ucms-build_FOUND)
  find_package(ucms-build CONFIG REQUIRED)
endif(NOT DEFINED ucms-build_FOUND)


################################################################################
## An interface library that drags the whole dependency chain
################################################################################
if(NOT TARGET UCM::ucms-platform-if-supp)
  add_library(UCM::ucms-platform-if-supp INTERFACE IMPORTED GLOBAL)
  # This shall be aligned to .hadl file TransferData size minus 4k for COM headers
  target_compile_definitions(UCM::ucms-platform-if-supp INTERFACE UCMS_TRANSFER_SIZE_MAX=2097152)

  # target_link_libraries(UCM::ucms-platform-if-supp
  # )

  # target_compile_options(UCM::ucms-platform-if-supp
  # )

  # target_compile_definitions(UCM::ucms-platform-if-supp
  # )

  # target_include_directories(UCM::ucms-platform-if-supp
  # )

  # target_include_directories(UCM::ucms-platform-if-supp SYSTEM
  # )
endif(NOT TARGET UCM::ucms-platform-if-supp)

message(STATUS)
message(STATUS "Loading 'supp-ucms-platform-if.cmake' file...: Done")
message(STATUS)
