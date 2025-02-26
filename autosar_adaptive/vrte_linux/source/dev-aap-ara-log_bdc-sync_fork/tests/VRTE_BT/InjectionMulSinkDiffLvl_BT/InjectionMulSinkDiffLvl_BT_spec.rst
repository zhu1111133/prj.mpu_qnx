Multiple Sinks Different Levels Tests
=====================================

.. test_spec:: VRTE_BT.InjectionMulSinkDiffLvl_BT.test_injection_multiple_sink_levels
    :id: TS_BINARY_INJECTIONMULSINKDIFFLVL
    :status: accepted
    :tests: PUB_LOG_LOGGING_INTERFACE_R21-11, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON

    **Test Scope**

    | Test Application when multiple LogSinks are configured at different log levels.
    | For each context, the application should direct the logs to the given Sink with the given LogLevel.

    **Test Design**

    | The application is configured with two contexts: One with log mode set to console and
    | lvl set to kInfo, one with log mode set to Remote and lvl set to kVerbose. Both Contexts 
    | will be connected to two LogSinks. 
    | A log level change message is injected, changing the level of the remote context to Warn. All the logs equal
    | or lower than Info should appear only on the console. The Verbose log message and all the logs equal to or lower than Warn
    | should be received remotely. Pytest framework is used to verify the console logs and DltReceive
    | is used to verify remote logs.

    **Expected Result**

    | The application should execute successfully, without any errors reported.
    | The regular expression comparison against the set of regex patterns mentioned
    | in the test_logging_with_multiple_sinks.py file must succeed, after being captured on the console.
