#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2019-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

# To avoid logger being included into unit test build, for logger unit testing
# add definition in utest cmake of logger
remove_definitions(-DENABLE_LOGGER)

if(ARA_TEST_CTC_COVERAGE)
  message(
    STATUS "Coverage instrumentation is enabled. [ARA_TEST_CTC_COVERAGE: ${ARA_TEST_CTC_COVERAGE}]")
  find_package(Coverage REQUIRED)
else()
  message(
    STATUS "Coverage instrumentation is disabled. [ARA_TEST_CTC_COVERAGE: ${ARA_TEST_CTC_COVERAGE}]"
  )
endif()

add_subdirectory(Abort_UT)
add_subdirectory(Array_UT)
add_subdirectory(Byte_UT)
add_subdirectory(CoreErrorDomain_UT)
add_subdirectory(ErrorCode_UT)
add_subdirectory(ErrorDomain_UT)
add_subdirectory(Exception_UT)
add_subdirectory(FutureErrorDomain_UT)
add_subdirectory(Future_UT)
add_subdirectory(InitDeinit_UT)
add_subdirectory(InstanceSpecifier_UT)
add_subdirectory(Map_UT)
add_subdirectory(Mutex_UT)
add_subdirectory(Optional_UT)
add_subdirectory(PMR_UT)
add_subdirectory(Promise_UT)
add_subdirectory(Result_UT)
add_subdirectory(Span_UT)
add_subdirectory(SteadyClock_UT)
add_subdirectory(StringView_UT)
add_subdirectory(String_UT)
add_subdirectory(Utility_UT)
add_subdirectory(Variant_UT)
add_subdirectory(Vector_UT)

# sanity checks which are not unit tests
add_subdirectory(NoExceptions_UT)
add_subdirectory(SCA_False_Positives_UT)

if(ARA_TEST_CTC_COVERAGE)
  install(
    FILES ../../_build/ALL.sym
    DESTINATION tests/unit/coverage
    OPTIONAL)
endif()
