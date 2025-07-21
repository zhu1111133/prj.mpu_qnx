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

include(CMakeDependentOption)

################################################################################
## Package specific configuration
################################################################################

option(UCMS_SAFE_TAR_EUID_ROOT  "EUID==root required"  ON )

if(NOT DEFINED UCMS_SAFE_TAR_LIB_ALLOCATOR_SIZE)
  set(UCMS_SAFE_TAR_LIB_ALLOCATOR_SIZE 65536  CACHE STRING "Allocator size for UCMS-SAFE-TAR")
endif(NOT DEFINED UCMS_SAFE_TAR_LIB_ALLOCATOR_SIZE)

################################################################################
## Print information about the build options
################################################################################
function(ucms_safe_tar_config)
  message(STATUS)
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS ">>>>           ucms-safe-tar Feature set                    ")
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS ">>>> UCMS_SAFE_TAR_LIB_ALLOCATOR_SIZE    : ${UCMS_SAFE_TAR_LIB_ALLOCATOR_SIZE}")
  message(STATUS)
endfunction(ucms_safe_tar_config)
