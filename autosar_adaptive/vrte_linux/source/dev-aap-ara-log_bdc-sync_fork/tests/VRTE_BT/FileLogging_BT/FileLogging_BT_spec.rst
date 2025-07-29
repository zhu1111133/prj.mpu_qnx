FileLogging Tests For Multiple Sinks And Contexts
=================================================

.. table:: FileLogging Tests

   +------+------------------------------------+----------------+-----------------------+
   | S.No.| Test Name                          | Context Defined| Target Sinks          |
   +======+====================================+================+=======================+
   | 1    | FileLoggingAllWithCtx_BT           | Yes            | Console, Network, File|
   +------+------------------------------------+----------------+-----------------------+
   | 2    | FileLoggingAllNoCtx_BT             | No             | Console, Network, File|
   +------+------------------------------------+----------------+-----------------------+
   | 3    | FileLoggingConsoleFileWithCtx_BT   | Yes            | Console, File         |
   +------+------------------------------------+----------------+-----------------------+
   | 4    | FileLoggingConsoleFileNoCtx_BT     | No             | Console, File         |
   +------+------------------------------------+----------------+-----------------------+
   | 5    | FileLoggingRemoteFileWithCtx_BT    | Yes            | Network, File         |
   +------+------------------------------------+----------------+-----------------------+
   | 6    | FileLoggingRemoteFileNoCtx_BT      | No             | Network, File         |
   +------+------------------------------------+----------------+-----------------------+
   | 7    | FileLoggingFileOnlyWithCtx_BT      | Yes            | File                  |
   +------+------------------------------------+----------------+-----------------------+
   | 8    | FileLoggingFileOnlyNoCtx_BT        | No             | File                  |
   +------+------------------------------------+----------------+-----------------------+
   | 9    | FileLoggingAllWithDiffLogLevels_BT | Yes            | Console(DEBUG),       |
   |      |                                    |                | Network(INFO),        |
   |      |                                    |                | File(ERROR)           |
   +------+------------------------------------+----------------+-----------------------+


.. test_spec:: VRTE_BT.FileLogging_BT.test_file_logging
    :id: TS_BINARY_FILELOGGINGALLWITHCTX
    :status: accepted
    :tests: PUB_LOG_LOGGING_INTERFACE_R21-11, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON

    **Test Scope**

    | Test Application with multiple contexts defined where each context logs messages to
    | all three sinks (console, remote, file).

    **Test Design**

    | The application is configured to log messages to all sinks with DltContext element defined.
    | A loghook library is linked to record the updated size of each message when messages are
    | logged to file sink. This updates size will be used for comparison with flushed size.
    | The console logs are verified using regex, remote logs are verified using `pytatoo.DltReceive`
    | and the file logs are verified using the pytest framework.

    **Expected Result**

    | 1. The log messages `Pattern 1`, `Pattern 2` are logged to console, remote, file sinks.
    | 2. The size of the file is `120 bytes`.


    Test cases
    ==========

    **Test case: FileLogging_WriteLogsToAllSinks_WithDltContext**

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

.. test_spec:: VRTE_BT.FileLogging_BT.test_file_logging
    :id: TS_BINARY_FILELOGGINGALLNOCTX
    :status: accepted
    :tests: SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_LOG_LOGGING_INTERFACE_R21-11

    **Test Scope**

    | Test Application without any context defined in ARXML logs messages to all three sinks (console, remote, file)

    **Test Design**

    | The application is configured to log messages to all sinks without DltContext element defined.
    | A loghook library is linked to record the updated size of each message when messages are
    | logged to file sink. This updates size will be used for comparison with flushed size.
    | The console logs are verified using regex, remote logs are verified using `pytatoo.DltReceive`
    | and the file logs are verified using the pytest framework.

    **Expected Result**

    | 1. The log messages `Pattern 1`, `Pattern 2` are logged to console, remote, file sinks.
    | 2. The size of the file is `120 bytes`.


    Test cases
    ==========

    **Test case: FileLogging_WriteLogsToAllSinks_WithoutDltContext**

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

.. test_spec:: VRTE_BT.FileLogging_BT.test_file_logging
    :id: TS_BINARY_FILELOGGINGCONSOLEFILEWITHCTX
    :status: accepted
    :tests: SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_LOG_LOGGING_INTERFACE_R21-11

    **Test Scope**

    | Test Application with multiple contexts defined where each context logs messages to
    | console and file sinks.

    **Test Design**

    | The application is configured to log messages to all sinks with DltContext element defined.
    | A loghook library is linked to record the updated size of each message when messages are
    | logged to file sink. This updates size will be used for comparison with flushed size.
    | The console logs are verified using regex, and the file logs are verified using the pytest framework.
    | `pytatoo.DltReceive` is used to check that log messages should not appear remotely.

    **Expected Result**

    | 1. The log messages `Pattern 1`, `Pattern 2` are logged to console and file sinks.
    | 2. The log messages should not be logged to remote sink.
    | 3. The size of the file is `120 bytes`.


    Test cases
    ==========

    **Test case: FileLogging_WriteLogsToConsoleAndFileSinks_WithDltContext**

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

.. test_spec:: VRTE_BT.FileLogging_BT.test_file_logging
    :id: TS_BINARY_FILELOGGINGCONSOLEFILENOCTX
    :status: accepted
    :tests: SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_LOG_LOGGING_INTERFACE_R21-11

    **Test Scope**

    | Test Application without any context defined in ARXML logs messages to console and file sinks.

    **Test Design**

    | The application is configured to log messages to all sinks without DltContext element defined.
    | A loghook library is linked to record the updated size of each message when messages are
    | logged to file sink. This updates size will be used for comparison with flushed size.
    | The console logs are verified using regex, and the file logs are verified using the pytest framework.
    | `pytatoo.DltReceive` is used to check that log messages should not appear remotely.

    **Expected Result**

    | 1. The log messages `Pattern 1`, `Pattern 2` are logged to console and file sinks.
    | 2. The log messages should not be logged to remote sink.
    | 3. The size of the file is `120 bytes`.


    Test cases
    ==========

    **Test case: FileLogging_WriteLogsToConsoleAndFileSinks_WithoutDltContext**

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

.. test_spec:: VRTE_BT.FileLogging_BT.test_file_logging
    :id: TS_BINARY_FILELOGGINGREMOTEFILEWITHCTX
    :status: accepted
    :tests: SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_LOG_LOGGING_INTERFACE_R21-11

    **Test Scope**

    | Test Application with multiple contexts defined where each context logs messages to
    | remote and file sinks.

    **Test Design**

    | The application is configured to log messages to all sinks with DltContext element defined.
    | A loghook library is linked to record the updated size of each message when messages are
    | logged to file sink. This updates size will be used for comparison with flushed size.
    | The remote logs are verified using `pytatoo.DltReceive` and the file logs are verified using
    | the pytest framework. `regex` is used to verify that logs are not streamed to console.

    **Expected Result**

    | 1. The log messages `Pattern 1`, `Pattern 2` are logged to remote and file sinks.
    | 2. The log messages should not be logged to console sink.
    | 3. The size of the file is `120 bytes`.


    Test cases
    ==========

    **Test case: FileLogging_WriteLogsToRemoteAndFileSinks_WithDltContext**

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

.. test_spec:: VRTE_BT.FileLogging_BT.test_file_logging
    :id: TS_BINARY_FILELOGGINGREMOTEFILENOCTX
    :status: accepted
    :tests: SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_LOG_LOGGING_INTERFACE_R21-11

    **Test Scope**

    | Test Application without any context defined in ARXML logs messages to remote and file sinks.

    **Test Design**

    | The application is configured to log messages to all sinks without DltContext element defined.
    | A loghook library is linked to record the updated size of each message when messages are
    | logged to file sink. This updates size will be used for comparison with flushed size.
    | The remote logs are verified using `pytatoo.DltReceive` and the file logs are verified using
    | the pytest framework. `regex` is used to verify that logs are not streamed to console.

    **Expected Result**

    | 1. The log messages `Pattern 1`, `Pattern 2` are logged to remote and file sinks.
    | 2. The log messages should not be logged to console sink.
    | 3. The size of the file is `120 bytes`.


    Test cases
    ==========

    **Test case: FileLogging_WriteLogsToRemoteAndFileSinks_WithoutDltContext**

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

.. test_spec:: VRTE_BT.FileLogging_BT.test_file_logging
    :id: TS_BINARY_FILELOGGINGFILEONLYWITHCTX
    :status: accepted
    :tests: SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_LOG_LOGGING_INTERFACE_R21-11

    **Test Scope**

    | Test Application with multiple contexts defined where each context logs messages to file sink only.

    **Test Design**

    | The application is configured to log messages to all sinks with DltContext element defined.
    | A loghook library is linked to record the updated size of each message when messages are
    | logged to file sink. This updates size will be used for comparison with flushed size.
    | The file logs are verified using the pytest framework and loghook library. `regex` is used to
    | verify that logs are not streamed to console. `pytatoo.DltReceive` is used to check that log
    | messages should not appear remotely.

    **Expected Result**

    | 1. The log messages `Pattern 1`, `Pattern 2` are logged to file sink.
    | 2. The log messages should not be logged to console or remote sinks.
    | 3. The size of the file is `120 bytes`.


    Test cases
    ==========

    **Test case: FileLogging_WriteLogsToFileSink_WithDltContext**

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

.. test_spec:: VRTE_BT.FileLogging_BT.test_file_logging
    :id: TS_BINARY_FILELOGGINGFILEONLYNOCTX
    :status: accepted
    :tests: SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_LOG_LOGGING_INTERFACE_R21-11

    **Test Scope**

    | Test Application without any context defined in ARXML logs messages to file sink only.

    **Test Design**

    | The application is configured to log messages to all sinks without DltContext element defined.
    | A loghook library is linked to record the updated size of each message when messages are
    | logged to file sink. This updates size will be used for comparison with flushed size.
    | The file logs are verified using the pytest framework and loghook library. `regex` is used to
    | verify that logs are not streamed to console. `pytatoo.DltReceive` is used to check that log
    | messages should not appear remotely.

    **Expected Result**

    | 1. The log messages `Pattern 1`, `Pattern 2` are logged to file sink.
    | 2. The log messages should not be logged to console or remote sinks.
    | 3. The size of the file is `120 bytes`.


    Test cases
    ==========

    **Test case: FileLogging_WriteLogsToRemoteAndFileSinks_WithoutDltContext**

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

.. test_spec:: VRTE_BT.FileLogging_BT.test_file_logging
    :id: TS_BINARY_FILELOGGINGALLWITHDIFFLOGLEVELS
    :status: accepted
    :tests: SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_LOG_LOGGING_INTERFACE_R21-11

    **Test Scope**

    | Test Application with multiple log sinks defined with different log levels streams log messages
    | to defined sinks with appropriate log level

    **Test Design**

    | The application is configured to log messages to all sinks with different log levels i.e.,
    | console(kDebug), remote(kInfo), file(kError). A loghook library is linked to record the
    | updated size of each message when messages are logged to file sink. This updates size will
    | be used for comparison with flushed size. The console logs are verified using regex, remote
    | logs are verified using `pytatoo.DltReceive` and the file logs are verified using the pytest framework.

    **Expected Result**

    | 1. The log messages with level equals to or lower than `kError` (`kError`, `KFatal`) will appear on all
    |    three sinks (console, remote, file).
    | 2. The log messages with level equals to or lower than `kInfo` and higher than `kError` (`kInfo`, `kWarn`)
    |    will appear on both console and remote sinks.
    | 3. The log messages with `kDebug` level will appear on console sink only.
    | 4. The log messages with `kVerbose` level will not appear on any of the three sinks.
    | 2. The size of the file is `210 bytes`.


    Test cases
    ==========

    **Test case: FileLogging_WriteLogsToFileSink_WithErrorLevel**

    Verifies:
        - logs are written to file sink with `kError` level

    Multiple sinks defined with different log levels, all log messages stream to file sink with level `kError` taken
    from the `DLT-LOG-SINK` element configured with `DLT_LOGSINK_FILE` category.

    **Test case: FileLogging_WriteLogsToRemoteSink_WithInfoLevel**

    Verifies:
        - logs are written to console sink with `kInfo` level

    Multiple sinks defined with different log levels, all log messages stream to remote sink with level `kInfo` taken
    from the `DLT-LOG-SINK` element configured with `DLT_LOGSINK_REMOTE` category.

    **Test case: FileLogging_WriteLogsToConsoleSink_WithDebugLevel**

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
