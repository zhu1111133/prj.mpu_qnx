# **************************************************************************************************
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of
# its contents to others without explicit authorization is prohibited. Offenders will be held liable
# for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# **************************************************************************************************

if(DO_COVERAGE)
    message(STATUS "Coverage instrumentation is enabled. [DO_COVERAGE: ${DO_COVERAGE}]")
    find_package(CtcHotaLibrary REQUIRED)
else()
    message(STATUS "Coverage instrumentation is disabled. [DO_COVERAGE: ${DO_COVERAGE}]")
endif()

add_subdirectory(LogCfgAdaptor_UT)
add_subdirectory(LogCfgAdaptorError_UT)
add_subdirectory(LogCfgAdaptorFlatCfg_UT)
list(APPEND
    ALL_UT
        LogCfgAdaptor_UT
        LogCfgAdaptor_Ext_UT
        LogCfgAdaptorParameterized_UT
        LogCfgAdaptorError_UT
        LogCfgAdaptorError_Ext_UT
        LogCfgAdaptorFlatCfg_UT
        )

if(DO_COVERAGE)
    include(vrteb_instrument_ctc)
    vrteb_instrument_ctc(
        TARGETS ${ALL_UT}
        SYM "_allInOne"
        VERBOSE False
        )

    if(TARGET ctchota)
        install(TARGETS ctchota
                DESTINATION tests/UT_lib
                OPTIONAL
        )
    endif()

    install(FILES ../../../_build/ALL.sym DESTINATION tests/unit/coverage OPTIONAL)
endif()

# Add the UTs as dependency to the build target
add_dependencies(build_UT ${ALL_UT})
