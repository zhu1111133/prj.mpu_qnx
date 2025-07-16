###############
Unit Tests (UT)
###############

.. toctree::
    :maxdepth: 1

    unit-test-results.rst

************
Common UTs
************

FixedSizeVector
===============

.. doxygennamespace:: tests::unittests::fixedsizevector_ut
    :project: Platform_Health_Management
    :content-only:

LockedVector
=============

.. doxygennamespace:: tests::unittests::lockedvector_ut
    :project: Platform_Health_Management
    :content-only:

Observer
=========

.. doxygennamespace:: tests::unittests::observer_ut
    :project: Platform_Health_Management
    :content-only:

TimeSortingBuffer
=================

.. doxygennamespace:: tests::unittests::timesortingbuffer_ut
    :project: Platform_Health_Management
    :content-only:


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

PhmSignalHandler
====================

.. doxygenpage:: PhmSignalHandlerUnitTest
    :project: Platform_Health_Management

***********
Factory UTs
***********

FlatCfgFactory
==============

.. doxygenpage:: FlatCfgFactoryUnitTest
    :project: Platform_Health_Management

PhmEcuCfgTranslator
===================

.. doxygenpage:: PhmEcuCfgTranslatorUnitTest
    :project: Platform_Health_Management

MachineConfigFactory
======================

.. doxygennamespace:: tests::unittests::machineconfigfactory_ut
    :project: Platform_Health_Management
    :content-only:

*************************
Recovery Notification UTs
*************************

Notification
===============================

.. doxygenpage:: NotificationUnitTest
    :project: Platform_Health_Management

RecoveryProxyWrapper
===============================

.. doxygenpage:: RecoveryProxyWrapperUnitTest
    :project: Platform_Health_Management

.. doxygennamespace:: tests::unittests::recoveryproxywrapper_ut
    :project: Platform_Health_Management
    :content-only:

RecoveryAction
===============================

.. doxygenpage:: RecoveryActionUnitTest
    :project: Platform_Health_Management

RecoveryActionImpl
===============================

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

RingBufferHelper
================

.. doxygenpage:: RingBufferHelperUnitTest
    :project: Platform_Health_Management

SupervisedEntityIf
==================

.. doxygenpage:: SupervisedEntityIfUnitTest
    :project: Platform_Health_Management


SupervisedEntityIfAppl
======================

.. doxygenpage:: SupervisedEntityIfApplUnitTest
    :project: Platform_Health_Management

SupervisedEntityIfDaemon
========================

.. doxygenpage:: SupervisedEntityIfDaemonUnitTest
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

*******************************
Inter process communication UTs
*******************************

SharedMemory
============

.. doxygenpage:: SharedMemoryUnitTest
    :project: Platform_Health_Management


***********
Logging UTs
***********

LogDisabled
===========

.. doxygenpage:: LogDisabledUnitTest
    :project: Platform_Health_Management

LogToConsole
============

.. doxygenpage:: LogToConsoleUnitTest
    :project: Platform_Health_Management

LogToDlt
=========

.. doxygenpage:: LogToDltUnitTest
    :project: Platform_Health_Management

PhmLogger
=========

.. doxygenpage:: PhmLoggerUnitTest
    :project: Platform_Health_Management

.. doxygennamespace:: tests::unittests::phmlogger_ut
    :project: Platform_Health_Management
    :content-only:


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

1. provide test coverage for the default implementation of the
virtual function calls.
2. invoke the interface as it would be performed from productive embedded code.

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

************
Watchdog UTs
************

WatchdogImpl
============

.. doxygenpage:: WatchdogImplUnitTest
    :project: Platform_Health_Management

.. doxygennamespace:: tests::unittests::watchdog_ut
    :project: Platform_Health_Management
    :content-only:

DeviceIf
========

.. doxygennamespace:: tests::unittests::deviceif_ut
    :project: Platform_Health_Management
    :content-only:

