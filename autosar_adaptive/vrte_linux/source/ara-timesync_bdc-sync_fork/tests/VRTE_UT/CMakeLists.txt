#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

if(DO_COVERAGE)
    message(STATUS "Coverage instrumentation is enabled. [DO_COVERAGE: ${DO_COVERAGE}]")
    find_package(CtcHotaLibrary REQUIRED)
else()
    message(STATUS "Coverage instrumentation is disabled. [DO_COVERAGE: ${DO_COVERAGE}]")
endif()

# Separating UT builds based on the active component(s) being built is currently not possible.
# The documentation pipeline stage expects report files from all components that would not be
# generated without testing.

# WITH_TSYNC_LIB
add_subdirectory(Lib_SynchronizedTimeBaseConsumer_UT)
add_subdirectory(Lib_TsyncNamedSemaphore_UT)
add_subdirectory(Lib_Timestamp_Existence_UT)
add_subdirectory(Lib_SynchronizedTimeBaseProvider_UT)
add_subdirectory(Lib_SynchronizedTimeBaseStatus_UT)
add_subdirectory(Lib_TsyncErrorDomain_UT)
add_subdirectory(Lib_SharedMemTimeBaseWriter_UT)
add_subdirectory(Lib_SharedMemTimeBaseReader_UT)
add_subdirectory(Lib_TsyncIdMappingsHandler_UT)
add_subdirectory(Lib_TsyncReadWriteLock_UT)

# WITH_TSYNC_DAEMON
add_subdirectory(Daemon_Worker_UT)
add_subdirectory(Daemon_ArgParser_UT)
add_subdirectory(Daemon_ConfigParser_UT)
add_subdirectory(Daemon_JsonStore_UT)
add_subdirectory(Daemon_TimeBaseConfiguration_UT)

if(DO_COVERAGE)
    get_target_property(CTC_TARGETS ctc-coverage INTERFACE_INCLUDE_DIRECTORIES)

    if(NOT CTC_TARGETS)
        message(FATAL "CTC_TARGETS is empty")
    endif()
    message(STATUS "CTC_TARGETS: ${CTC_TARGETS}")

    # Instrument the UT executables to get codecoverage metrics
    include(vrteb_instrument_ctc)
    vrteb_instrument_ctc(
        TARGETS ${CTC_TARGETS}
        SYM "_allInOne"
        VERBOSE False
    )

    if(TARGET ctchota)
    install(TARGETS ctchota
            DESTINATION tests/UT_lib
            OPTIONAL
    )

    install(FILES ../../_build/ALL.sym DESTINATION tests/unit/coverage OPTIONAL)
endif()

endif()
