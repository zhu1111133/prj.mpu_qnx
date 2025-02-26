Read Configuration With CreateLogger Test
=========================================

.. test_spec:: VRTE_BT.ReadConfigWithCreateLogger_BT.test_read_config_with_create_logger
    :id: TS_BINARY_READCONFIGWITHCREATELOGGER
    :status: accepted
    :tests: SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_LOG_LOGGING_INTERFACE_R21-11

    **Test Scope**

    | Logging configuration is loaded successfully with `ara::log::CreateLogger()` call
    | before `ara::core::Initialize()`

    **Test Design**

    | An application configured with console, remote sink with level set to `kDebug` is executed
    | with dlt-daemon running in the background. A logger is created before `ara::core::Initialize()`.
    | All the valid log messages should be streamed to console and remote with level read from configuration.

    **Expected Result**

    | The application should execute successfully, without any errors reported.
    | DltReceive should receive the logs which are sent by the application to DltDaemon.
    | The regular expression comparison against the set of regex patterns mentioned
    | in the test_remote_sink.py file must succeed, after being captured on console.


    Test cases
    ==========

    **Test case: ReadConfigWithCreateLogger**

    Verifies:
        - read configuration in CreateLogger() call

    A logger created before `ara::Core::Initialize()` call should have the level loaded from flatcfg configuration

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/ReadConfigWithCreateLogger_BT/    reported.
    ========= ===================================================================== ============================================================
