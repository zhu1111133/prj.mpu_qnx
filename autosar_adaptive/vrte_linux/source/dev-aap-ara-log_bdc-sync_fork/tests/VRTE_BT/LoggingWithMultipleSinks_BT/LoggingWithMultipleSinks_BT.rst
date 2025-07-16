Logging With Multiple LogSinks Tests
====================================

.. test_spec:: VRTE_BT.LoggingWithMultipleSinks_BT.test_logging_with_multiple_sinks
    :id: TS_BINARY_LOGGINGWITHMULTIPLESINKS
    :status: accepted
    :tests: SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_LOG_LOGGING_INTERFACE_R21-11

    **Test Scope**

    | Test Application when multiple LogSinks are configured.
    | For each context, the application should direct the logs to the given Sink with the given LogLevel.

    **Test Design**

    | The application is configured with two LogSinks one with log mode set to console and
    | lvl set to kInfo. The other LogSink is configured with log mode set to Remote
    | and lvl set to kError. Both Contexts will be connected to two LogSinks. All the logs equal
    | or higher than Info should appear only on the console. All the logs equal to or higher than Error
    | should only be received remotely. Pytest framework is used to verify the console logs and DltReceive
    | is used to verify remote logs.

    | The application is defined with two contexts [CTX1, CTX2]. CTX1 is defined with two log sinks, one with
    | logmode=console, loglevel=kInfo and second sink is configured with logmode=remote, loglevel=kError.
    | CTX2 is defined with another two log sinks, one with logmode=console, loglevel=kError and second sink
    | is configured with logmode=remote, loglevel=kInfo.
    |
    | CTX1 Logging:
    |
    | 1. All the messages streamed with level equal or lower than kError (ex: FATAL) should appear both
    | on console and remote.
    | 2. All the messages streamed with level equal or lower than kInfo and higher than kError should appear
    | only on console.
    |
    | CTX2 Logging:
    |
    | 1. All the messages streamed with level equal or lower than kError (ex: FATAL) should appear both
    | on console and remote.
    | 2. All the messages streamed with level equal or lower than kInfo and higher than kError should appear
    | only on remote.

    **Expected Result**

    | The application should execute successfully, without any errors reported.
    | The regular expression comparison against the set of regex patterns mentioned
    | in the test_logging_with_multiple_sinks.py file must succeed, after being captured on the console.


    Test cases
    ==========

    **Test case: LoggingWithMultipleSinks_ConsoleSink**

    Verifies:
        - LoggingWithMultipleSinks_ConsoleSink

    For both contexts, the application should log messages on the console with log level read from console log sink.

    **Test case: LoggingWithMultipleSinks_RemoteSink**

    Verifies:
        - LoggingWithMultipleSinks_RemoteSink

    For both contexts, the application should log messages on the remote with log level read from remote log sink.

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1      Pytest framework is used for test verification.                       All test-cases must pass successfully, without any errors
               Run command "pytest -s tests/VRTE_BT/LoggingWithMultipleSinks_BT/"    reported.
    ========= ===================================================================== ============================================================
