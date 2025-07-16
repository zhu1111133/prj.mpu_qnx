#=================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------
# Copyright (c) 2020-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=================================================================================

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
add_subdirectory(MachineConfigFactory)

# Unit tests software component: ifappl
add_subdirectory(IfAppl_DataStructures)
add_subdirectory(CheckpointObserver)
add_subdirectory(SupervisedEntityIfDaemon)

# Unit tests software component: ifexm
add_subdirectory(ProcessState)
add_subdirectory(ProcessStateReader)

# Unit tests software component: ipc
add_subdirectory(IpcBase)
add_subdirectory(IpcServer)
add_subdirectory(IpcClient)

# Unit tests software component: logging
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
add_subdirectory(ProcessStateTracker)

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

# !WORKAROUND!
# The library is required to collect code coverage information while running the unit tests.
# Ideally it shall be available for all variants but this is not the case.
# Install is required as from the build job only the _bin folder is forwarded to the unit test job.
# Alternatively the unit test could be build in the unit test job.
install(FILES ../../_build/ALL.sym DESTINATION tests/phm/unit/coverage OPTIONAL)
