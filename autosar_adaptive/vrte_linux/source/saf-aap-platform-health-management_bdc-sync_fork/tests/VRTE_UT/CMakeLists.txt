# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

if(UT_COVERAGE)
    find_package(CtcHotaLibrary)

    # Instrument the executable to get code coverage details.
    include(vrteb_instrument_ctc)
endif()

# Include directory with mock header files
include_directories(BEFORE mocks)
include_directories(BEFORE mocks/${ARA_HEADER})
include_directories(${PROJECT_SOURCE_DIR}/source)
include_directories(${PROJECT_SOURCE_DIR}/include)

# Unit test for software component: phmlib
add_subdirectory(SupervisedEntity)
add_subdirectory(SupervisedEntityImpl)
add_subdirectory(SupervisedEntityImplWrapper)
add_subdirectory(VersionInfo_LibrbPhm)

# Unit test for software component: recoverynotification
add_subdirectory(RecoveryAction)
add_subdirectory(RecoveryActionImpl)
add_subdirectory(VersionInfo_LibrbPhmRecoveryNotification)


# Unit tests software component: daemon
add_subdirectory(PhmDaemon)
add_subdirectory(PhmDaemonCmdLineParser)
add_subdirectory(rb-phmd)
add_subdirectory(SwClusterHandler)
add_subdirectory(VersionInfo_RbPhmd)
add_subdirectory(PhmSignalHandler)

# Unit tests software component: factory
add_subdirectory(FlatCfgFactory)
add_subdirectory(PhmEcuCfgTranslator)
add_subdirectory(MachineConfigFactory)

# Unit tests software component: ifappl
add_subdirectory(CheckpointObserver)
add_subdirectory(RingBufferHelper)
add_subdirectory(SupervisedEntityIf)
add_subdirectory(SupervisedEntityIfAppl)
add_subdirectory(SupervisedEntityIfDaemon)

# Unit tests software component: ifexm
add_subdirectory(ProcessState)
add_subdirectory(ProcessStateReader)

# Unit tests software component: ipc
add_subdirectory(SharedMemory)

# Unit tests software component: logging
add_subdirectory(LogDisabled)
add_subdirectory(LogToConsole)
add_subdirectory(LogToDlt)
add_subdirectory(PhmLogger)

# Unit test for software component: recovery
add_subdirectory(Notification)
add_subdirectory(RecoveryProxyWrapper)

# Unit tests software component: supervision
add_subdirectory(Alive)
add_subdirectory(Deadline)
add_subdirectory(Logical)
add_subdirectory(Global)
add_subdirectory(Local)

# Unit tests software component: timers
add_subdirectory(CycleTimer)
add_subdirectory(CycleTimeValidator)
add_subdirectory(OsClockInterface)
add_subdirectory(OsClock)
add_subdirectory(TimeConversion)

# Unit tests software component: common
add_subdirectory(FixedSizeVector)
add_subdirectory(LockedVector)
add_subdirectory(Observer)
add_subdirectory(TimeSortingBuffer)

# Unit tests for software component: watchdog
add_subdirectory(WatchdogImpl)
add_subdirectory(DeviceIf)

if(UT_COVERAGE)
    get_target_property(CTC_TARGETS ut-coverage INTERFACE_INCLUDE_DIRECTORIES)
    message(STATUS "CTC_TARGETS: ${CTC_TARGETS}")

    if(NOT CTC_TARGETS)
        message(FATAL "CTC_TARGETS is empty")
    endif()

    # Instrument the executable to get codecoverage details.
    vrteb_instrument_ctc(
        TARGETS "${CTC_TARGETS}"
        SYM "_allInOne"
        VERBOSE False
        LANG "BOTH"
    )
endif()

# !WORKAROUND!
# ctchota library is currently not fetched as a prebuild conan package (which should be the case).
# The library is required to collect code coverage information while running the unit tests.
# Ideally it shall be available for all variants but this is not the case.
# Install is required as from the build job only the _bin folder is forwarded to the unit test job.
# Alternatively the unit test could be build in the unit test job.
install(FILES ../../_build/lib/libctchota.so DESTINATION tests/phm/unit/lib OPTIONAL)
install(FILES ../../_build/ALL.sym DESTINATION tests/phm/unit/coverage OPTIONAL)
