Logging With Default Configuration Tests
========================================

.. test_spec:: VRTE_BT.LoggingWithDefaultConfig_BT.test_logging_with_default_config
    :id: TS_BINARY_LOGGINGWITHDEFAULTCONFIG
    :status: accepted
    :tests: SWS_LOG_00006, PUB_LOG_LOGGING_INTERFACE_R21-11, SWS_LOG_00008, SWS_LOG_00009,
            SWS_LOG_00010, SWS_LOG_00011, SWS_LOG_00012, SWS_LOG_00013, SWS_LOG_00064, SWS_LOG_00065,
            SWS_LOG_00066, SWS_LOG_00067, SWS_LOG_00068, SWS_LOG_00069, SWS_AUTOSAR_LOGANDTRACE_EXT_LOG_00004,
            SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON

    **Test Scope**

    | Test Application with no configuration given should use default configuration to send logs
    | to default Sink which is the console. When the user sets the log level with CreateLogger() API,
    | the application sends the logs with the given log level. When the user doesn't set the log level
    | with CreateLogger() API, the application uses the default log level which is kWarn to send the logs.

    **Test Design**

    | The application defines two contexts one with log level set to kVerbose and the other without
    | log level is set. For Context1, all the logs should appear on the console.
    | For Context2, logs with the same or higher level as Warn should appear on the console.
    | Pytest framework is used to verify the console logs for both contexts.

    **Expected Result**

    | The application should execute successfully, without any errors reported.
    | The regular expression comparison against the set of regex patterns mentioned
    | in the test_logging_with_default_config.py file must succeed, after being captured on the console.


    Test cases
    ==========

    **Test case: LoggingWithDefaultConfig_LogLevelSet**

    Verifies:
        - LoggingWithDefaultConfig_LogLevelSet

    When the user sets the log level with CreateLogger() API, the application sends the logs with the given log level.

    **Test case: LoggingWithDefaultConfig_LogLevelIsNotSet**

    Verifies:
        - LoggingWithDefaultConfig_LogLevelIsNotSet

    When the user doesn't set log level with CreateLogger() API, the application uses default log level which is
    kWarn to send the logs.

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1      Pytest framework is used for test verification.                       All test-cases must pass successfully, without any errors
               Run command "pytest -s tests/VRTE_BT/LoggingWithDefaultConfig_BT/"    reported.
    ========= ===================================================================== ============================================================
