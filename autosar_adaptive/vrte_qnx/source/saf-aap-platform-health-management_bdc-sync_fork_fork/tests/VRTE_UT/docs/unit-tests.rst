###############
Unit Tests (UT)
###############

.. toctree::
    :maxdepth: 1

    unit-test-results.rst

************
Common UTs
************

- The Common component consists of utility classes - FixedSizeVector, LockedVector, Observer, Observable,
  PhmSignalHandler and TimeSortingBuffer. 
- The unit tests cover the testing of these utilities, hence there are no separate components tests for
  these utilities.

FixedSizeVector
===============

.. doxygenpage:: FixedSizeVectorUnitTest
    :project: Platform_Health_Management

LockedVector
============

.. doxygenpage:: LockedVectorUnitTest
    :project: Platform_Health_Management

Observer
========

.. doxygenpage:: ObserverUnitTest
    :project: Platform_Health_Management

PhmSignalHandler
================

.. doxygenpage:: PhmSignalHandlerUnitTest
    :project: Platform_Health_Management


TimeSortingBuffer
=================

.. doxygenpage:: TimeSortingBufferUnitTest
    :project: Platform_Health_Management

**********
Daemon UTs
**********

PhmDaemon
=========

.. doxygenpage:: PhmDaemonUnitTest
    :project: Platform_Health_Management

PhmDaemonCmdLineParser
======================

.. doxygenpage:: PhmDaemonCmdLineParserUnitTest
    :project: Platform_Health_Management

rb-phmd (main)
==============

.. doxygenpage:: rb-phmdUnitTest
    :project: Platform_Health_Management

SwClusterHandler
================

.. doxygenpage:: SwClusterHandlerUnitTest
    :project: Platform_Health_Management

Version Information - Deamon
============================

.. doxygenpage:: VersionInfo_PhmdUnitTest
    :project: Platform_Health_Management

***********
Factory UTs
***********

FlatCfgFactory
==============

.. doxygenpage:: FlatCfgFactoryUnitTest
    :project: Platform_Health_Management

MachineConfigFactory
====================

.. doxygenpage:: MachineConfigFactoryUnitTest
    :project: Platform_Health_Management

*************************
Recovery Notification UTs
*************************

Notification
============

.. doxygenpage:: NotificationUnitTest
    :project: Platform_Health_Management

RecoveryProxyWrapper
====================

.. doxygenpage:: RecoveryProxyWrapperUnitTest
    :project: Platform_Health_Management

RecoveryAction
==============

.. doxygenpage:: RecoveryActionUnitTest
    :project: Platform_Health_Management

RecoveryActionImpl
==================

.. doxygenpage:: RecoveryActionImplUnitTest
    :project: Platform_Health_Management

Version Information - Recovery notification library
===================================================

.. doxygenpage:: VersionInfo_LibrbPhmRecoveryNotificationUnitTest
    :project: Platform_Health_Management

*************************
Interface Application UTs
*************************

CheckpointObserver
==================

.. doxygenpage:: CheckpointObserverUnitTest
    :project: Platform_Health_Management

SupervisedEntityIfDaemon
========================

.. doxygenpage:: SupervisedEntityIfDaemonUnitTest
    :project: Platform_Health_Management

IfAppl_DataStructures
=====================

.. doxygenpage:: IfAppl_DataStructuresUnitTest
    :project: Platform_Health_Management

*******************************
Interface Execution Manager UTs
*******************************

ProcessState
============

.. doxygenpage:: ProcessStateUnitTest
    :project: Platform_Health_Management

ProcessStateReader
==================

.. doxygenpage:: ProcessStateReaderUnitTest
    :project: Platform_Health_Management

******************************
Interprocess communication UTs
******************************

IpcBase
=======

.. doxygenpage:: IpcBaseUnitTest
    :project: Platform_Health_Management

IpcServer
=========

.. doxygenpage:: IpcServerUnitTest
    :project: Platform_Health_Management

IpcClient
=========

.. doxygenpage:: IpcClientUnitTest
    :project: Platform_Health_Management

***********
Logging UTs
***********

PhmLogger
=========

.. doxygenpage:: PhmLoggerUnitTest
    :project: Platform_Health_Management

***************
Supervision UTs
***************

| Class ISupervision is abstract class, therefore indirectly tested with unit test Local.
| Class ICheckpointSupervision is abstract class, therefore indirectly tested with unit test Alive, Deadline.

Alive_UT
========

.. doxygenpage:: AliveUnitTest
    :project: Platform_Health_Management

Deadline_UT
===========

.. doxygenpage:: DeadlineUnitTest
    :project: Platform_Health_Management

Logical_UT
==========

.. doxygenpage:: LogicalUnitTest
    :project: Platform_Health_Management

Local_UT
========

.. doxygenpage:: LocalUnitTest
    :project: Platform_Health_Management

Global_UT
=========

.. doxygenpage:: GlobalUnitTest
    :project: Platform_Health_Management

ProcessStateTracker_UT
======================

.. doxygenpage:: ProcessStateTrackerUnitTest
    :project: Platform_Health_Management

.. doxygennamespace:: tests::unittests::processstatetracker_ut
    :project: Platform_Health_Management
    :content-only:

**********
Timers UTs
**********

CycleTimer
==========

.. doxygenpage:: CycleTimerUnitTest
    :project: Platform_Health_Management

CycleTimeValidator
==================

.. doxygenpage:: CycleTimeValidatorUnitTest
    :project: Platform_Health_Management

OsClockInterface
================

Note that the unit tests of the OsClockInterface only verify the default
invocation of free POSIX system clock functions such as clock_nanosleep().
These test cases are only existing to:

#. provide test coverage for the default implementation of the virtual function calls.
#. invoke the interface as it would be performed from productive embedded code.

.. doxygenpage:: OsClockInterfaceUnitTest
    :project: Platform_Health_Management

OsClock
=======

.. doxygenpage:: OsClockUnitTest
    :project: Platform_Health_Management

TimeConversion
==============

.. doxygenpage:: TimeConversionUnitTest
    :project: Platform_Health_Management


***************
PHM Library UTs
***************

SupervisedEntity
================

.. doxygenpage:: SupervisedEntityUnitTest
    :project: Platform_Health_Management

SupervisedEntityImpl
====================

.. doxygenpage:: SupervisedEntityImplUnitTest
    :project: Platform_Health_Management

SupervisedEntityImplWrapper
===========================

.. doxygenpage:: SupervisedEntityImplWrapperUnitTest
    :project: Platform_Health_Management

Version Information - PHM Library
=================================

.. doxygenpage:: VersionInfo_LibrbPhmUnitTest
    :project: Platform_Health_Management

************
Watchdog UTs
************

WatchdogImpl
============

.. doxygenpage:: WatchdogImplUnitTest
    :project: Platform_Health_Management

DeviceIf
========

.. doxygenpage:: DeviceIfUnitTest
    :project: Platform_Health_Management
