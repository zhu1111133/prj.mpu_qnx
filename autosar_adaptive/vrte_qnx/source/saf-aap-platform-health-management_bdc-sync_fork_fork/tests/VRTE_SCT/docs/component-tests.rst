#####################
Component Tests (SCT)
#####################

.. toctree::
    :maxdepth: 1

    component-test-results.rst


******
Daemon
******

.. doxygenpage:: DaemonCompTest
    :project: Platform_Health_Management

*******
Logging
*******

.. doxygenpage:: LoggingCompTest
    :project: Platform_Health_Management

*******
Factory
*******

.. doxygenpage:: FactoryCompTest
    :project: Platform_Health_Management

*********************
Interface Application
*********************

.. doxygenpage:: IfApplCompTest
    :project: Platform_Health_Management

*************
Interface EXM
*************

.. doxygenpage:: InterfaceEXMCompTest
    :project: Platform_Health_Management

***
Ipc
***

.. doxygenpage:: IpcCompTest
    :project: Platform_Health_Management

***********
Supervision
***********

.. doxygenpage:: SupervisionCompTest
    :project: Platform_Health_Management

******
Common
******

- The Common component consists of utility classes - FixedSizeVector, LockedVector, Observer, Observable,
  PhmSignalHandler and TimeSortingBuffer. 
- The unit tests cover the testing of these utilities, hence there are no separate components tests for
  these utilities.

***********
PHM Library
***********

.. doxygenpage:: PhmLibCompTest
   :project: Platform_Health_Management

*****************************
Recovery Notification Library
*****************************

.. doxygenpage:: RecoveryNotificationCompTest
   :project: Platform_Health_Management

********
Recovery
********

.. doxygenpage:: RecoveryCompTest
    :project: Platform_Health_Management

*****
Timer
*****

The timer component would be identical to OsClock_UT and TimeConversion_UT unit tests. Hence the unit test will be 
reused as component test. Since the unit test is already automated in the pipeline it will use UT naming conventions (OsClock_UT, TimeConversion_UT).

.. doxygenpage:: TimerCompTest
    :project: Platform_Health_Management

.. doxygennamespace:: tests::unittests::osclock_ut
    :project: Platform_Health_Management
    :content-only:

:need:`TS_UT_TIME-CONVERSION`

.. toctree::
    :maxdepth: 1

    ../timer/README.md

********
Watchdog
********

Refer to :need:`TS_CT_TS_UT_WATCHDOG-WATCHDOGIMPL` (combined unit and component test)
