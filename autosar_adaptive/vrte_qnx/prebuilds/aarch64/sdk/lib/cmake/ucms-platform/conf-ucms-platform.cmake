## ============================================================================
## Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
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

if(NOT DEFINED UCMS_LIB_CFGPARSER_BUFF)
  set(UCMS_LIB_CFGPARSER_BUFF 65536)
endif(NOT DEFINED UCMS_LIB_CFGPARSER_BUFF)

if(NOT DEFINED UCMS_LIB_MNFPARSER_BUFF)
  set(UCMS_LIB_MNFPARSER_BUFF 65536)
endif(NOT DEFINED UCMS_LIB_MNFPARSER_BUFF)

option(UCMS_TLSF_ALLOCATOR   "Enable the PMR allocator"     ON )
option(UCMS_TLSF_NEWDELETE   "Enable new/delete overload"   ON )
option(UCMS_PMR_CONTAINERS   "Enable PMR aware containers"  ON )
option(UCMS_MEMCHECK_RCHECK  "Enable memory checking via librcheck"    OFF )

option(UCMS_THREAD_EXM       "Use EXM thread"  ON )
if (NOT DEFINED UCMS_THREAD_POSIX)
  cmake_dependent_option(UCMS_THREAD_POSIX "" ON "NOT UCMS_THREAD_EXM" OFF)
endif (NOT DEFINED UCMS_THREAD_POSIX)

################################################################################
## Print information about the build options
################################################################################
function(ucms_print_config)
  message(STATUS)
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS ">>>>           ucm-lib Feature set                          ")
  message(STATUS ">>>> -------------------------------------------------------")
  message(STATUS ">>>> UCMS_LIB_CFGPARSER_BUFF    : ${UCMS_LIB_CFGPARSER_BUFF}")
  message(STATUS ">>>> UCMS_LIB_MNFPARSER_BUFF    : ${UCMS_LIB_MNFPARSER_BUFF}")
  message(STATUS ">>>> UCMS_TLSF_ALLOCATOR        : ${UCMS_TLSF_ALLOCATOR}    ")
  message(STATUS ">>>> UCMS_PMR_CONTAINERS        : ${UCMS_PMR_CONTAINERS}    ")
  message(STATUS ">>>> UCMS_TLSF_NEWDELETE        : ${UCMS_TLSF_NEWDELETE}    ")
  message(STATUS ">>>> UCMS_MEMCHECK_RCHECK       : ${UCMS_MEMCHECK_RCHECK}   ")
  message(STATUS ">>>> UCMS_THREAD_EXM            : ${UCMS_THREAD_EXM}        ")
  message(STATUS ">>>> UCMS_THREAD_POSIX          : ${UCMS_THREAD_POSIX}      ")
  message(STATUS)
endfunction(ucms_print_config)

