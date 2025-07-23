############
Test Results
############

*************
Code Coverage
*************

`Code Coverage Reports <../../../_codecoverage_reports/index.html>`_

***************************
Code Coverage Justification
***************************

======== ================================== ========================================================================
 Sl No.    File Description                      Rationale
======== ================================== ========================================================================
   1     source/bosch/vrte/saf/logging/     Due to known issue: In case a file was covered in more than one test 
         Logging_ISafetyLogger.cpp          case the order of instrumentation affects the appeared coverage in the
                                            report. Separate execution of the test case (LogToConsole) shows that 
                                            the actual coverage of the file is 100%
======== ================================== ========================================================================

*****
Files
*****

.. test-file:: Alive_UT_report.xml
    :file: _test_reports/_ut_reports/Alive_UT_report.xml
    :id: UT_SUPERVISION_ALIVE
    :auto_suites:
    :auto_cases:

.. test-file:: CheckpointObserver_UT_report.xml
    :file: _test_reports/_ut_reports/CheckpointObserver_UT_report.xml
    :id: UT_IFAPPL_CHECKPOINTOBSERVER
    :auto_suites:
    :auto_cases:

.. test-file:: CycleTimer_UT_report.xml
    :file: _test_reports/_ut_reports/CycleTimer_UT_report.xml
    :id: UT_TIMERS_CYCLETIMER
    :auto_suites:
    :auto_cases:

.. test-file:: CycleTimeValidator_UT_report.xml
    :file: _test_reports/_ut_reports/CycleTimeValidator_UT_report.xml
    :id: UT_TIMERS_CYCLETIMEVALIDATOR
    :auto_suites:
    :auto_cases:

.. test-file:: Deadline_UT_report.xml
    :file: _test_reports/_ut_reports/Deadline_UT_report.xml
    :id: UT_SUPERVISION_DEADLINE
    :auto_suites:
    :auto_cases:

.. test-file:: DeviceIf_UT_report.xml
    :file: _test_reports/_ut_reports/DeviceIf_UT_report.xml
    :id: UT_WATCHDOG_DEVICEIF
    :auto_suites:
    :auto_cases:

.. test-file:: FixedSizeVector_UT_report.xml
    :file: _test_reports/_ut_reports/FixedSizeVector_UT_report.xml
    :id: UT_FACTORY_FIXEDSIZEVECTOR
    :auto_suites:
    :auto_cases:

.. test-file:: FlatCfgFactory_UT_report.xml
    :file: _test_reports/_ut_reports/FlatCfgFactory_UT_report.xml
    :id: UT_FACTORY_FLATCFGFACTORY
    :auto_suites:
    :auto_cases:

.. test-file:: Global_UT_report.xml
    :file: _test_reports/_ut_reports/Global_UT_report.xml
    :id: UT_SUPERVISION_GLOBAL
    :auto_suites:
    :auto_cases:

.. test-file:: Local_UT_report.xml
    :file: _test_reports/_ut_reports/Local_UT_report.xml
    :id: UT_SUPERVISION_LOCAL
    :auto_suites:
    :auto_cases:

.. test-file:: LockedVector_UT_report.xml
    :file: _test_reports/_ut_reports/LockedVector_UT_report.xml
    :id: UT_SUPERVISION_LOCKEDVECTOR
    :auto_suites:
    :auto_cases:

.. test-file:: LogDisabled_UT_report.xml
    :file: _test_reports/_ut_reports/LogDisabled_UT_report.xml
    :id: UT_LOGGING_DISABLED
    :auto_suites:
    :auto_cases:

.. test-file:: Logical_UT_report.xml
    :file: _test_reports/_ut_reports/Logical_UT_report.xml
    :id: UT_SUPERVISION_LOGICAL
    :auto_suites:
    :auto_cases:

.. test-file:: LogToConsole_UT_report.xml
    :file: _test_reports/_ut_reports/LogToConsole_UT_report.xml
    :id: UT_LOGGING_CONSOLE
    :auto_suites:
    :auto_cases:

.. test-file:: LogToDlt_UT_report.xml
    :file: _test_reports/_ut_reports/LogToDlt_UT_report.xml
    :id: UT_LOGGING_DLT
    :auto_suites:
    :auto_cases:

.. test-file:: MachineConfigFactory_UT_report.xml
    :file: _test_reports/_ut_reports/MachineConfigFactory_UT_report.xml
    :id: UT_FACTORY_MACHINECONFIGFACTORY
    :auto_suites:
    :auto_cases:

.. test-file:: Notification_UT_report.xml
    :file: _test_reports/_ut_reports/Notification_UT_report.xml
    :id: UT_RECOVERY_NOTIFICATION
    :auto_suites:
    :auto_cases:

.. test-file:: Observer_UT_report.xml
    :file: _test_reports/_ut_reports/Observer_UT_report.xml
    :id: UT_COMMON_OBSERVER
    :auto_suites:
    :auto_cases:

.. test-file:: OsClock_UT_report.xml
    :file: _test_reports/_ut_reports/OsClock_UT_report.xml
    :id: UT_TIMERS_OSCLOCK
    :auto_suites:
    :auto_cases:

.. test-file:: OsClockInterface_UT_report.xml
    :file: _test_reports/_ut_reports/OsClockInterface_UT_report.xml
    :id: UT_TIMERS_OSCLOCKINTERFACE
    :auto_suites:
    :auto_cases:

.. test-file:: PhmDaemon_UT_report.xml
    :file: _test_reports/_ut_reports/PhmDaemon_UT_report.xml
    :id: UT_DAEMON_PHMDAEMON
    :auto_suites:
    :auto_cases:

.. test-file:: PhmDaemonCmdLineParser_UT_report.xml
    :file: _test_reports/_ut_reports/PhmDaemonCmdLineParser_UT_report.xml
    :id: UT_DAEMON_PHMDAEMONCMDLINEPARSER
    :auto_suites:
    :auto_cases:

.. test-file:: PhmEcuCfgTranslator_UT_report.xml
    :file: _test_reports/_ut_reports/PhmEcuCfgTranslator_UT_report.xml
    :id: UT_FACTORY_PHMECUCFGTRANSLATOR
    :auto_suites:
    :auto_cases:

.. test-file:: PhmLogger_UT_report.xml
    :file: _test_reports/_ut_reports/PhmLogger_UT_report.xml
    :id: UT_LOGGING_PHMLOGGER
    :auto_suites:
    :auto_cases:

.. test-file:: ProcessState_UT_report.xml
    :file: _test_reports/_ut_reports/ProcessState_UT_report.xml
    :id: UT_IFEXM_PROCESSSTATE
    :auto_suites:
    :auto_cases:

.. test-file:: ProcessStateReader_UT_report.xml
    :file: _test_reports/_ut_reports/ProcessStateReader_UT_report.xml
    :id: UT_IFEXM_PROCESSSTATEREADER
    :auto_suites:
    :auto_cases:

.. test-file:: PhmSignalHandler_UT_report.xml
    :file: _test_reports/_ut_reports/PhmSignalHandler_UT_report.xml
    :id: UT_PHMSIGNALHANDLER
    :auto_suites:
    :auto_cases:

.. test-file:: rb-phmd_UT_report.xml
    :file: _test_reports/_ut_reports/rb-phmd_UT_report.xml
    :id: UT_DAEMON_RBPHMD
    :auto_suites:
    :auto_cases:


.. test-file:: RecoveryAction_UT_report.xml
    :file: _test_reports/_ut_reports/RecoveryAction_UT_report.xml
    :id: UT_RECOVERYNOTIFICATION_RECOVERYACTION
    :auto_suites:
    :auto_cases:

.. test-file:: RecoveryActionImpl_UT_report.xml
    :file: _test_reports/_ut_reports/RecoveryActionImpl_UT_report.xml
    :id: UT_RECOVERYNOTIFICATION_RECOVERYACTIONIMPL
    :auto_suites:
    :auto_cases:

.. test-file:: RecoveryProxyWrapper_UT_report.xml
    :file: _test_reports/_ut_reports/RecoveryProxyWrapper_UT_report.xml
    :id: UT_RECOVERYNOTIFICATION_RECOVERYPROXYWRAPPER
    :auto_suites:
    :auto_cases:

.. test-file:: RingBufferHelper_UT_report.xml
    :file: _test_reports/_ut_reports/RingBufferHelper_UT_report.xml
    :id: UT_IFAPPL_RINGBUFFERHELPER
    :auto_suites:
    :auto_cases:

.. test-file:: SharedMemory_UT_report.xml
    :file: _test_reports/_ut_reports/SharedMemory_UT_report.xml
    :id: UT_IPC_SHAREDMEMORY
    :auto_suites:
    :auto_cases:

.. test-file:: SupervisedEntity_UT_report.xml
    :file: _test_reports/_ut_reports/SupervisedEntity_UT_report.xml
    :id: UT_PHMLIB_SUPERVISEDENTITY
    :auto_suites:
    :auto_cases:

.. test-file:: SupervisedEntityIf_UT_report.xml
    :file: _test_reports/_ut_reports/SupervisedEntityIf_UT_report.xml
    :id: UT_IFAPPL_SUPERVISEDENTITYIF
    :auto_suites:
    :auto_cases:

.. test-file:: SupervisedEntityIfAppl_UT_report.xml
    :file: _test_reports/_ut_reports/SupervisedEntityIfAppl_UT_report.xml
    :id: UT_IFAPPL_SUPERVISEDENTITYIFAPPL
    :auto_suites:
    :auto_cases:

.. test-file:: SupervisedEntityIfDaemon_UT_report.xml
    :file: _test_reports/_ut_reports/SupervisedEntityIfDaemon_UT_report.xml
    :id: UT_IFAPPL_SUPERVISEDENTITYIFDAEMON
    :auto_suites:
    :auto_cases:

.. test-file:: SupervisedEntityImpl_UT_report.xml
    :file: _test_reports/_ut_reports/SupervisedEntityImpl_UT_report.xml
    :id: UT_PHMLIB_SUPERVISEDENTITYIMPL
    :auto_suites:
    :auto_cases:

.. test-file:: SupervisedEntityImplWrapper_UT_report.xml
    :file: _test_reports/_ut_reports/SupervisedEntityImplWrapper_UT_report.xml
    :id: UT_PHMLIB_SUPERVISEDENTITYIMPLWRAPPER
    :auto_suites:
    :auto_cases:

.. test-file:: TimeConversion_UT_report.xml
    :file: _test_reports/_ut_reports/TimeConversion_UT_report.xml
    :id: UT_TIMERS_TIMECONVERSION
    :auto_suites:
    :auto_cases:


.. test-file:: TimeSortingBuffer_UT_report.xml
    :file: _test_reports/_ut_reports/TimeSortingBuffer_UT_report.xml
    :id: UT_COMMON_TIMESORTINGBUFFER
    :auto_suites:
    :auto_cases:

.. test-file:: VersionInfo_LibrbPhm_UT_report.xml
    :file: _test_reports/_ut_reports/VersionInfo_LibrbPhm_UT_report.xml
    :id: UT_PHMLIB_VERSIONINFO
    :auto_suites:
    :auto_cases:

.. test-file:: VersionInfo_LibrbPhmRecoveryNotification_UT_report.xml
    :file: _test_reports/_ut_reports/VersionInfo_LibrbPhmRecoveryNotification_UT_report.xml
    :id: UT_RECOVERYNOTIFICATION_VERSIONINFO
    :auto_suites:
    :auto_cases:

.. test-file:: VersionInfo_RbPhmd_UT_report.xml
    :file: _test_reports/_ut_reports/VersionInfo_RbPhmd_UT_report.xml
    :id: UT_DAEMON_VERSIONINFO
    :auto_suites:
    :auto_cases:

.. test-file:: WatchdogImpl_UT_report.xml
    :file: _test_reports/_ut_reports/WatchdogImpl_UT_report.xml
    :id: UT_WATCHDOG_WATCHDOGIMPL
    :auto_suites:
    :auto_cases:
