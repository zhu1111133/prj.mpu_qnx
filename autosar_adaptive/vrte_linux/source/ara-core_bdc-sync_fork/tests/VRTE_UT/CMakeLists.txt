# **************************************************************************************************
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2021-2022. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of
# its contents to others without explicit authorization is prohibited. Offenders will be held liable
# for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# **************************************************************************************************

# To avoid logger being included into unit test build, for logger unit testing add definition in utest cmake of logger
remove_definitions(-DENABLE_LOGGER)

# Specifying directory to manually executed xml test results
set(UT_RESULT_DIR "${CMAKE_SOURCE_DIR}/_test_reports/_ut_reports")

if (DO_COVERAGE)
    message(STATUS "Coverage instrumentation is enabled. [DO_COVERAGE: ${DO_COVERAGE}]")
    find_package(CtcHotaLibrary REQUIRED)
else()
    message(STATUS "Coverage instrumentation is disabled. [DO_COVERAGE: ${DO_COVERAGE}]")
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
add_subdirectory(Optional_UT)
add_subdirectory(Promise_UT)
add_subdirectory(Result_UT)
add_subdirectory(Span_UT)
add_subdirectory(SteadyClock_UT)
add_subdirectory(StringView_UT)
add_subdirectory(String_UT)
add_subdirectory(Utility_UT)
add_subdirectory(Variant_UT)

# sanity checks which are not unit tests
add_subdirectory(NoExceptions_UT)
add_subdirectory(SCA_False_Positives_UT)

if (DO_COVERAGE)
    get_target_property(CTC_TARGETS ctc-coverage INTERFACE_INCLUDE_DIRECTORIES)

    if(NOT CTC_TARGETS)
        message(FATAL_ERROR "CTC_TARGETS is empty")
    endif()
    message(STATUS "CTC_TARGETS: ${CTC_TARGETS}")

    # Instrument the UT executables to get codecoverage metrics
    include(vrteb_instrument_ctc)
    vrteb_instrument_ctc(
        TARGETS ${CTC_TARGETS}
        SYM "_allInOne"
        VERBOSE FALSE # verbose TRUE will 
        )

    if(TARGET ctchota)
        install(TARGETS ctchota
                DESTINATION tests/UT_lib
                OPTIONAL
        )
    endif()

    install(FILES ../../_build/ALL.sym DESTINATION tests/unit/coverage OPTIONAL)
endif()
