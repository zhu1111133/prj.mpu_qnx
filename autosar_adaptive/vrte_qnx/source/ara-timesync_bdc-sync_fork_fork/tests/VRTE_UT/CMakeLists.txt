#=================================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------------------
# Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=================================================================================================
if(DO_COVERAGE)
    message(STATUS "Coverage instrumentation is enabled. [DO_COVERAGE: ${DO_COVERAGE}]")
    find_package(Coverage REQUIRED)
else()
    message(STATUS "Coverage instrumentation is disabled. [DO_COVERAGE: ${DO_COVERAGE}]")
endif()

# All pipelines implicitly build and test all sub-modules i.e lib, daemon and ptp-lib due to the
# existing interdependencies. However, the doc job is only enabled for the daemon pipeline where
# this is done explicitly with intent.
if(WITH_TSYNC_LIB_TESTS)
    add_subdirectory(Lib_SynchronizedTimeBaseConsumer_UT)
    add_subdirectory(Lib_SynchronizedTimeBaseProvider_UT)
    add_subdirectory(Lib_TsyncNamedSemaphore_UT)
    add_subdirectory(Lib_Timestamp_Existence_UT)
    add_subdirectory(Lib_SynchronizedTimeBaseStatus_UT)
    add_subdirectory(Lib_TsyncErrorDomain_UT)
    add_subdirectory(Lib_SharedMemTimeBaseWriter_UT)
    add_subdirectory(Lib_SharedMemTimeBaseReader_UT)
    add_subdirectory(Lib_TsyncIdMappingsHandler_UT)
    add_subdirectory(Lib_TsyncReadWriteLock_UT)
endif(WITH_TSYNC_LIB_TESTS)

if(WITH_TSYNC_DAEMON_TESTS)
    add_subdirectory(Daemon_HouseKeeping_UT)
    add_subdirectory(Daemon_Worker_UT)
    add_subdirectory(Daemon_ArgParser_UT)
    add_subdirectory(Daemon_ConfigParser_UT)
    add_subdirectory(Daemon_TimeBaseConfiguration_UT)
endif(WITH_TSYNC_DAEMON_TESTS)

if(WITH_TSYNC_PTP_LIB_TESTS)
    add_subdirectory(tsync-ptp-lib_UT)
endif(WITH_TSYNC_PTP_LIB_TESTS)

if(DO_COVERAGE)
    install(FILES ../../_build/ALL.sym DESTINATION tests/unit/coverage OPTIONAL)
endif()
