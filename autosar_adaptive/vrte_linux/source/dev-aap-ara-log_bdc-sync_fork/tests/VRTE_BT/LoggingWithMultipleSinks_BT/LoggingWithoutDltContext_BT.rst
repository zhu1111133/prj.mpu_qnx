Logging With Multiple LogSinks and Without DltContext Tests
===========================================================

.. test_spec:: VRTE_BT.LoggingWithMultipleSinks_BT.test_logging_without_dltcontext
    :id: TS_BINARY_LOGGINGWITHOUTDLTCONTEXT
    :status: accepted
    :tests: SWS_LOG_00007, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_LOG_LOGGING_INTERFACE_R21-11

    **Test Scope**

    | Test Application when multiple LogSinks are configured and the DltContext
    | element is not defined in the configuration. For each context, the application
    | should direct the logs to all the Sinks with the LogLevel taken from first LogSink.

    **Test Design**

    | The application is set up with two LogSinks, one with log mode kConsole and level kInfo,
    | and the other with log mode kRemote and level kError. The DltContext element is not defined
    | in the configuration. All contexts using either LogSink should direct their logs to both
    | console and remote, with the default LogLevel taken from their respective LogSinks (i.e., kInfo
    | for console and kError for remote). The Pytest framework is used to verify if the logs are
    | received on both console and remote.

    **Expected Result**

    | The application should execute successfully, without any errors reported.
    | The regular expression comparison against the set of regex patterns mentioned
    | in the test_logging_without_dltcontext.py file must succeed, after being captured on the console.


    Test cases
    ==========

    **Test case: LoggingWithoutDltContext_ConsoleSink**

    Verifies:
        - LoggingWithoutDltContext_ConsoleSink

    The application should send the context1 logs to both the console and remote

    **Test case: LoggingWithoutDltContext_RemoteSink**

    Verifies:
        - LoggingWithoutDltContext_RemoteSink

    The application should send the context2 logs to both the console and remote

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1      Pytest framework is used for test verification.                       All test-cases must pass successfully, without any errors
               Run command "pytest -s tests/VRTE_BT/LoggingWithMultipleSinks_BT/"    reported.
    ========= ===================================================================== ============================================================
