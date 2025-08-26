Logging With Default Configuration Binary-Test
==============================================

Test Specification
------------------

.. test_spec:: VRTE_BT.LoggingWithDefaultConfig_BT.test_logging_with_default_config
    :id: TS_BT_LOGGINGWITHDEFAULTCONFIG
    :status: accepted
    :tests: SWS_LOG_00006, SWS_LOG_00008, SWS_LOG_00009, SWS_LOG_00010, SWS_LOG_00011, SWS_LOG_00012, SWS_LOG_00013, SWS_LOG_00064,
            SWS_LOG_00065, SWS_LOG_00066, SWS_LOG_00067, SWS_LOG_00068, SWS_LOG_00069, SWS_AUTOSAR_LOGANDTRACE_EXT_00004,
            SWS_AUTOSAR_LOGANDTRACE_EXT_183621, PUB_ARA_LOG_LOGGING, PUB_ARA_LOG_LOGSTREAM, SB_LOG-FRAMEWORK-CORE,
            SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON
    :satisfied_by: BT_TESTFILE_LOGGINGWITHDEFAULTCONFIG
    :tags: test_req_based, test_interface, no_test_equi_class, no_test_boundary, no_test_fault_inj

    Test Environment
    """"""""""""""""

    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together with
      :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - Test configuration flatbuffers binary files such as :need:`CFG_LOG_DAEMON`, :need:`CFG_LOG_PROCESS`, and :need:`CFG_LOG_MACHINE` are also copied.
    - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log files are
      copied back to the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    - Test Application with no configuration given should use default configuration to send logs
      to default Sink which is the console. When the user sets the log level with CreateLogger() API,
      the application sends the logs with the given log level. When the user doesn't set the log level
      with CreateLogger() API, the application uses the default log level which is kWarn to send the logs.
    - The application defines two contexts one with log level set to kVerbose and the other without
      log level is set. For Context1, all the logs should appear on the console.
    - For Context2, logs with the same or higher level as Warn should appear on the console.
    - Pytest framework is used to verify the console logs for both contexts.

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the LOG public APIs together with the pre-defined
       default configuration values.

    Test Steps
    """"""""""

    - The application should execute successfully, without any errors reported.
    - The regular expression comparison against the set of regex patterns mentioned
      in the ``test_logging_with_default_config.py`` file must succeed, after being captured on the console.


    Test Cases
    ==========

    **Test Case: LoggingWithDefaultConfig_LogLevelSet**

    Verifies:
        - LoggingWithDefaultConfig_LogLevelSet

    When the user sets the log level with CreateLogger() API, the application sends the logs with the given log level.

    **Test Case: LoggingWithDefaultConfig_LogLevelIsNotSet**

    Verifies:
        - LoggingWithDefaultConfig_LogLevelIsNotSet

    When the user doesn't set log level with CreateLogger() API, the application uses default log level which is
    ``kWarn`` to send the logs.

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1      Pytest framework is used for test verification.                       All test-cases must pass successfully, without any errors
               Run command "pytest -s tests/VRTE_BT/LoggingWithDefaultConfig_BT/"    reported.
    ========= ===================================================================== ============================================================

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    3. The test does not introduce any faults as we are simply calling the LOG public APIs to verify their behaviour with default configuration values. As such, we do not use fault injection test strategy.


Test Results
------------

.. test-file:: LoggingWithDefaultConfig_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_LOGGINGWITHDEFAULTCONFIG
   :tags: BT
   :auto_suites:
   :auto_cases:
