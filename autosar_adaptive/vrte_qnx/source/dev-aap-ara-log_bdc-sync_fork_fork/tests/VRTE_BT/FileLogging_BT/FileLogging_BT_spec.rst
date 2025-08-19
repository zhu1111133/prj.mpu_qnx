File-Logging Binary-Tests 
=========================

.. table:: FileLogging Tests for Multiple Sinks And Contexts (Equivalence Class Partitions)

   +------+------------------------------------+-----------------+------------------------+
   | S.No.| Test Name                          | Context Defined | Target Sinks           |
   +======+====================================+=================+========================+
   | 1    | FileLoggingAllWithCtx_BT           | Yes             | Console, Network, File |
   +------+------------------------------------+-----------------+------------------------+
   | 2    | FileLoggingAllNoCtx_BT             | No              | Console, Network, File |
   +------+------------------------------------+-----------------+------------------------+
   | 3    | FileLoggingConsoleFileWithCtx_BT   | Yes             | Console, File          |
   +------+------------------------------------+-----------------+------------------------+
   | 4    | FileLoggingConsoleFileNoCtx_BT     | No              | Console, File          |
   +------+------------------------------------+-----------------+------------------------+
   | 5    | FileLoggingRemoteFileWithCtx_BT    | Yes             | Network, File          |
   +------+------------------------------------+-----------------+------------------------+
   | 6    | FileLoggingRemoteFileNoCtx_BT      | No              | Network, File          |
   +------+------------------------------------+-----------------+------------------------+
   | 7    | FileLoggingFileOnlyWithCtx_BT      | Yes             | File                   |
   +------+------------------------------------+-----------------+------------------------+
   | 8    | FileLoggingFileOnlyNoCtx_BT        | No              | File                   |
   +------+------------------------------------+-----------------+------------------------+
   | 9    | FileLoggingAllWithDiffLogLevels_BT | Yes             | Console(DEBUG),        |
   |      |                                    |                 | Network(INFO),         | 
   |      |                                    |                 | File(ERROR)            |
   +------+------------------------------------+-----------------+------------------------+


Test Specifications
-------------------

.. test_spec:: VRTE_BT.FileLogging_BT.test_file_logging
    :id: TS_BT_FILELOGGINGALLWITHCTX
    :status: accepted
    :tests: PUB_ARA_LOG_LOGGING, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, SWS_AUTOSAR_LOGANDTRACE_EXT_183621,
            TPS_MANI_02384, TPS_MANI_02386, TPS_MANI_02387
    :satisfied_by: BT_TESTFILE_FILELOGGING
    :tags: test_interface, test_req_based, test_equi_class, no_test_boundary, no_test_fault_inj

.. _filelogging_common_test_env:

Test Environment
----------------
    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together with
      :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - Test configuration flatbuffers binary files such as :need:`CFG_LOG_DAEMON`, :need:`CFG_LOG_PROCESS`, and :need:`CFG_LOG_MACHINE` are also copied.
    - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log files
      are copied back to the host machine and generated into the HTML documentation.
    - In file_logging_test.py, the setup_test_app() method copies config files for a test app to the target and stores the path.
    - In file_logging_test.py, setup_dltd() method setups up a DLT system by cleaning up old resources, setting permissions, copying
      config files to the target and stores the paths.

Test Design
-----------
    - Test Application with multiple contexts defined where each context logs messages to all three sinks (console, remote, file).
    - The application is configured to log messages to all sinks with DltContext element defined.
    - A loghook library is linked to record the updated size of each message when messages are logged to file sink.
    - This updates size will be used for comparison with flushed size.
    - The console logs are verified using regex, remote logs are verified using the ``pytatoo.DltReader`` class and the file logs are verified using the pytest framework.

Test Preparation
----------------
    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the ara::log::CreateLogger() and LogStream APIs.

Test Steps
----------
       1. The log messages `Pattern 1`, `Pattern 2` are logged to console, remote, file sinks.
       2. The size of the file is `120 bytes`.

Test Cases
----------
    **Test Case: FileLogging_WriteLogsToAllSinks_WithDltContext**

    Verifies:
        - logs are written to all sinks with context element defined

    When DltContext element is defined, the log messages are streamed to all sinks successfully

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/FileLogging_BT/                   reported.
              test_file_logging.py::test_file_logging_all_with_ctx"
    ========= ===================================================================== ============================================================

Justification for unused test strategies
----------------------------------------
    1. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    2. The test does not introduce any faults as we are simply calling CreateLogger() and writing logs to file. Hence, fault injection test strategy is not used.



.. test_spec:: VRTE_BT.FileLogging_BT.test_file_logging
    :id: TS_BT_FILELOGGINGALLNOCTX
    :status: accepted
    :tests: SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_ARA_LOG_LOGGING, SWS_AUTOSAR_LOGANDTRACE_EXT_183621,
            TPS_MANI_02384, TPS_MANI_02386, TPS_MANI_02387
    :satisfied_by: BT_TESTFILE_FILELOGGING
    :tags: test_interface, test_req_based, test_equi_class, no_test_boundary, no_test_fault_inj

Test Environment
----------------
    The Test environment is explained in more detail :ref:`here <filelogging_common_test_env>`.

Test Design
-----------
    - Test Application without any context defined in ARXML logs messages to all three sinks (console, remote, file).
    - The application is configured to log messages to all sinks without DltContext element defined.
    - A loghook library is linked to record the updated size of each message when messages are logged to file sink.
    - This updates size will be used for comparison with flushed size.
    - The console logs are verified using regex, remote logs are verified using `pytatoo.DltReader` and the file logs are verified using the pytest framework.

Test Preparation
----------------
    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the ara::log::CreateLogger() and LogStream APIs.

Test Steps
----------
    - The log messages `Pattern 1`, `Pattern 2` are logged to console, remote, file sinks.
    - The size of the file is `120 bytes`.

Test Cases
----------
    **Test Case: FileLogging_WriteLogsToAllSinks_WithoutDltContext**

    Verifies:
        - logs are written to all sinks without context element defined

    When no DltContext element is defined, the log messages are streamed to all sinks successfully

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/FileLogging_BT/                   reported.
              test_file_logging.py::test_file_logging_all_no_ctx"
    ========= ===================================================================== ============================================================

Justification for unused test strategies
----------------------------------------
    1. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    2. The test does not introduce any faults as we are simply calling CreateLogger() and LogStream APIs to validate different file-logging permutations. Hence, fault injection test strategy is not used.



.. test_spec:: VRTE_BT.FileLogging_BT.test_file_logging
    :id: TS_BT_FILELOGGINGCONSOLEFILEWITHCTX
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_183621, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_ARA_LOG_LOGGING,
            TPS_MANI_02386, TPS_MANI_02387
    :satisfied_by: BT_TESTFILE_FILELOGGING
    :tags: test_interface, test_req_based, test_equi_class, no_test_boundary, no_test_fault_inj

Test Environment
----------------
    The Test environment is explained in more detail :ref:`here <filelogging_common_test_env>`.

Test Design
-----------
    - Test Application with multiple contexts defined where each context logs messages to console and file sinks.
    - The application is configured to log messages to all sinks with DltContext element defined.
    - A loghook library is linked to record the updated size of each message when messages are logged to file sink. This updates size will be used for comparison with flushed size.
    - The console logs are verified using regex, and the file logs are verified using the pytest framework.
    - `pytatoo.DltReader` is used to check that log messages should not appear remotely.

Test Preparation
----------------
    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the logging interface provided by ara::log::CreateLogger() together with file-logging.

Test Steps
----------
    - The log messages `Pattern 1`, `Pattern 2` are logged to console and file sinks.
    - The log messages should not be logged to remote sink.
    - The size of the file is `120 bytes`.

Test Cases
----------
    **Test Case: FileLogging_WriteLogsToConsoleAndFileSinks_WithDltContext**

    Verifies:
        - logs are written to console and file sinks with context element defined

    When DltContext element is defined, the log messages are streamed to console and file sinks successfully

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/FileLogging_BT/                   reported.
              test_file_logging.py::test_file_logging_console_file_with_ctx"
    ========= ===================================================================== ============================================================

Justification for unused test strategies
----------------------------------------
    1. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    2. The test does not introduce any faults as we are simply calling CreateLogger() & LogStream APIs for logging to all output sinks. Hence, fault injection test strategy is not used.



.. test_spec:: VRTE_BT.FileLogging_BT.test_file_logging
    :id: TS_BT_FILELOGGINGCONSOLEFILENOCTX
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_183621, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_ARA_LOG_LOGGING, TPS_MANI_02386, TPS_MANI_02387
    :satisfied_by: BT_TESTFILE_FILELOGGING
    :tags: test_interface, test_req_based, test_equi_class, no_test_boundary, no_test_fault_inj

Test Environment
----------------
    The Test environment is explained in more detail :ref:`here <filelogging_common_test_env>`.

Test Design
-----------
    - Test Application without any context defined in ARXML logs messages to console and file sinks.
    - The application is configured to log messages to all sinks without DltContext element defined.
    - A loghook library is linked to record the updated size of each message when messages are logged to file sink. This updates size will be used for comparison with flushed size.
    - The console logs are verified using regex, and the file logs are verified using the pytest framework.
    - `pytatoo.DltReader` is used to check that log messages should not appear remotely.

Test Preparation
-----------------
    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the logging interface provided by ara::log::CreateLogger() and LogStream APIs.

Test Steps
----------
    - The log messages `Pattern 1`, `Pattern 2` are logged to console and file sinks.
    - The log messages should not be logged to remote sink.
    - The size of the file is `120 bytes`.

Test Cases
----------
    **Test Case: FileLogging_WriteLogsToConsoleAndFileSinks_WithoutDltContext**

    Verifies:
        - logs are written to console and file sinks without context element defined

    When no DltContext element is defined, the log messages are streamed to console and file sinks successfully

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/FileLogging_BT/                   reported.
              test_file_logging.py::test_file_logging_console_file_no_ctx"
    ========= ===================================================================== ============================================================

Justification for unused test strategies
----------------------------------------
    1. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    2. The test does not introduce any faults as we are simply calling CreateLogger() and LogStream APIs to validate different file-logging permutations. Hence, fault injection test strategy is not used.



.. test_spec:: VRTE_BT.FileLogging_BT.test_file_logging
    :id: TS_BT_FILELOGGINGREMOTEFILEWITHCTX
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_183621, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_ARA_LOG_LOGGING, TPS_MANI_02384, TPS_MANI_02386
    :satisfied_by: BT_TESTFILE_FILELOGGING
    :tags: test_interface, test_req_based, test_equi_class, no_test_boundary, no_test_fault_inj

Test Environment
----------------
    The Test environment is explained in more detail :ref:`here <filelogging_common_test_env>`.

Test Design
-----------
    - Test Application with multiple contexts defined where each context logs messages to remote and file sinks.
    - The application is configured to log messages to all sinks with DltContext element defined.
    - A loghook library is linked to record the updated size of each message when messages are logged to file sink. This updates size will be used for comparison with flushed size.
    - The remote logs are verified using `pytatoo.DltReader` and the file logs are verified using the pytest framework. `regex` is used to verify that logs are not streamed to console.

Test Preparation
----------------
    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the logging APIs (ara::log::CreateLogger() and LogStream APIs)

Test Steps
----------
    - The log messages `Pattern 1`, `Pattern 2` are logged to remote and file sinks.
    - The log messages should not be logged to console sink.
    - The size of the file is `120 bytes`.

Test Cases
----------
    **Test Case: FileLogging_WriteLogsToRemoteAndFileSinks_WithDltContext**

    Verifies:
        - logs are written to remote and file sinks with context element defined

    When DltContext element is defined, the log messages are streamed to remote and file sinks successfully

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/FileLogging_BT/                   reported.
              test_file_logging.py::test_file_logging_remote_file_with_ctx"
    ========= ===================================================================== ============================================================

Justification for unused test strategies
----------------------------------------
    1. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    2. The test does not introduce any faults as we are simply calling CreateLogger() and LogStream APIs to validate different file-logging permutations. Hence, fault injection test strategy is not used.



.. test_spec:: VRTE_BT.FileLogging_BT.test_file_logging
    :id: TS_BT_FILELOGGINGREMOTEFILENOCTX
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_183621, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_ARA_LOG_LOGGING, TPS_MANI_02384, TPS_MANI_02386
    :satisfied_by: BT_TESTFILE_FILELOGGING
    :tags: test_interface, test_req_based, test_equi_class, no_test_boundary, no_test_fault_inj

Test Environment
----------------
    The Test environment is explained in more detail :ref:`here <filelogging_common_test_env>`.

Test Design
-----------
    - Test Application without any context defined in ARXML logs messages to remote and file sinks.
    - The application is configured to log messages to all sinks without DltContext element defined.
    - A loghook library is linked to record the updated size of each message when messages are
      logged to file sink. This updates size will be used for comparison with flushed size.
    - The remote logs are verified using `pytatoo.DltReader` and the file logs are verified using
      the pytest framework. `regex` is used to verify that logs are not streamed to console.

Test Preparation
----------------
    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the logging APIs.

Test Steps
----------
    - The log messages `Pattern 1`, `Pattern 2` are logged to remote and file sinks.
    - The log messages should not be logged to console sink.
    - The size of the file is `120 bytes`.


Test Cases
----------
    **Test Case: FileLogging_WriteLogsToRemoteAndFileSinks_WithoutDltContext**

    Verifies:
        - logs are written to remote and file sinks without context element defined

    When no DltContext element is defined, the log messages are streamed to remote and file sinks successfully

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/FileLogging_BT/                   reported.
              test_file_logging.py::test_file_logging_remote_file_no_ctx"
    ========= ===================================================================== ============================================================

Justification for unused test strategies
----------------------------------------
    1. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    2. The test does not introduce any faults as we are simply calling CreateLogger() and LogStream APIs to validate different file-logging permutations. Hence, fault injection test strategy is not used.



.. test_spec:: VRTE_BT.FileLogging_BT.test_file_logging
    :id: TS_BT_FILELOGGINGFILEONLYWITHCTX
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_183621, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_ARA_LOG_LOGGING, TPS_MANI_02386
    :satisfied_by: BT_TESTFILE_FILELOGGING
    :tags: test_interface, test_req_based, test_equi_class, no_test_boundary, no_test_fault_inj

Test Environment
----------------
    The Test environment is explained in more detail :ref:`here <filelogging_common_test_env>`.

Test Design
-----------
    - Test Application with multiple contexts defined where each context logs messages to file sink only.
    - The application is configured to log messages to all sinks with DltContext element defined.
    - A loghook library is linked to record the updated size of each message when messages are
      logged to file sink. This updates size will be used for comparison with flushed size.
    - The file logs are verified using the pytest framework and loghook library. `regex` is used to
      verify that logs are not streamed to console. `pytatoo.DltReader` is used to check that log
      messages should not appear remotely.

Test Preparation
----------------
    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the ara::log::CreateLogger() and LogStream APIs.

Test Steps
----------
    - The log messages `Pattern 1`, `Pattern 2` are logged to file sink.
    - The log messages should not be logged to console or remote sinks.
    - The size of the file is `120 bytes`.


Test Cases
----------
    **Test Case: FileLogging_WriteLogsToFileSink_WithDltContext**

    Verifies:
        - logs are written to file sink only with context element defined

    When DltContext element is defined, the log messages are streamed to file sink successfully

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/FileLogging_BT/                   reported.
              test_file_logging.py::test_file_logging_file_only_with_ctx"
    ========= ===================================================================== ============================================================

Justification for unused test strategies
----------------------------------------
    1. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    2. The test does not introduce any faults as we are simply calling CreateLogger() and LogStream APIs to validate different file-logging permutations. Hence, fault injection test strategy is not used.



.. test_spec:: VRTE_BT.FileLogging_BT.test_file_logging
    :id: TS_BT_FILELOGGINGFILEONLYNOCTX
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_183621,  SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_ARA_LOG_LOGGING, TPS_MANI_02386
    :satisfied_by: BT_TESTFILE_FILELOGGING
    :tags: test_interface, test_req_based, test_equi_class, no_test_boundary, no_test_fault_inj

Test Environment
----------------
    The Test environment is explained in more detail :ref:`here <filelogging_common_test_env>`.

Test Design
-----------
    - Test Application without any context defined in ARXML logs messages to file sink only.
    - The application is configured to log messages to all sinks without DltContext element defined.
    - A loghook library is linked to record the updated size of each message when messages are
      logged to file sink. This updates size will be used for comparison with flushed size.
    - The file logs are verified using the pytest framework and loghook library. `regex` is used to
      verify that logs are not streamed to console. `pytatoo.DltReader` is used to check that log
      messages should not appear remotely.

Test Preparation
----------------
    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the ara::log::CreateLogger() and LogStream APIs.

Test Steps
----------
    - The log messages `Pattern 1`, `Pattern 2` are logged to file sink.
    - The log messages should not be logged to console or remote sinks.
    - The size of the file is `120 bytes`.


Test Cases
----------
    **Test Case: FileLogging_WriteLogsToRemoteAndFileSinks_WithoutDltContext**

    Verifies:
        - logs are written to file sink only without context element defined

    When no DltContext element is defined, the log messages are streamed to file sink successfully

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/FileLogging_BT/                   reported.
              test_file_logging.py::test_file_logging_file_only_no_ctx"
    ========= ===================================================================== ============================================================

Justification for unused test strategies
----------------------------------------
    1. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    2. The test does not introduce any faults as we are simply calling CreateLogger() and LogStream APIs to validate different file-logging permutations. Hence, fault injection test strategy is not used.



.. test_spec:: VRTE_BT.FileLogging_BT.test_file_logging
    :id: TS_BT_FILELOGGINGALLWITHDIFFLOGLEVELS
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_183621, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_ARA_LOG_LOGGING, TPS_MANI_02384, TPS_MANI_02386, TPS_MANI_02387
    :satisfied_by: BT_TESTFILE_FILELOGGING
    :tags: test_interface, test_req_based, test_equi_class, no_test_boundary, no_test_fault_inj

Test Environment
----------------
    The Test environment is explained in more detail :ref:`here <filelogging_common_test_env>`.

Test Design
-----------
    - Test Application with multiple log sinks defined with different log levels streams log messages
      to defined sinks with appropriate log level
    - The application is configured to log messages to all sinks with different log levels i.e.,
      console(kDebug), remote(kInfo), file(kError). A loghook library is linked to record the
      updated size of each message when messages are logged to file sink. This updates size will
      be used for comparison with flushed size. The console logs are verified using regex, remote
      logs are verified using `pytatoo.DltReader` and the file logs are verified using the pytest framework.

Test Preparation
----------------
    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the ara::log::CreateLogger() and LogStream APIs.

Test Steps
----------
    - The log messages with level equals to or lower than `kError` (`kError`, `KFatal`) will appear on all
      three sinks (console, remote, file).
    - The log messages with level equals to or lower than `kInfo` and higher than `kError` (`kInfo`, `kWarn`)
      will appear on both console and remote sinks.
    - The log messages with `kDebug` level will appear on console sink only.
    - The log messages with `kVerbose` level will not appear on any of the three sinks.
    - The size of the file is `210 bytes`.

Test Cases
----------
    **Test Case: FileLogging_WriteLogsToFileSink_WithErrorLevel**

    Verifies:
        - logs are written to file sink with `kError` level

    Multiple sinks defined with different log levels, all log messages stream to file sink with level `kError` taken
    from the `DLT-LOG-SINK` element configured with `DLT_LOGSINK_FILE` category.

    **Test Case: FileLogging_WriteLogsToRemoteSink_WithInfoLevel**

    Verifies:
        - logs are written to console sink with `kInfo` level

    Multiple sinks defined with different log levels, all log messages stream to remote sink with level `kInfo` taken
    from the `DLT-LOG-SINK` element configured with `DLT_LOGSINK_REMOTE` category.

    **Test Case: FileLogging_WriteLogsToConsoleSink_WithDebugLevel**

    Verifies:
        - logs are written to console sink with `kDebug` level

    Multiple sinks defined with different log levels, all log messages stream to console sink with level `kDebug` taken
    from the `DLT-LOG-SINK` element configured with `DLT_LOGSINK_CONSOLE` category.

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/FileLogging_BT/                   reported.
              test_file_logging.py::test_file_logging_all_with_diff_loglevels"
    ========= ===================================================================== ============================================================

Justification for unused test strategies
----------------------------------------
    1. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    2. The test does not introduce any faults as we are simply calling CreateLogger() and LogStream APIs to validate different file-logging permutations. Hence, fault injection test strategy is not used.


Test Results
------------

.. test-file:: FileLogging_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_FILELOGGING
   :tags: BT
   :auto_suites:
   :auto_cases:
