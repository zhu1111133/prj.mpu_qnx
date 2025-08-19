Logging with Multiple LogSinks Binary-Test
==========================================

Test Specification
------------------

.. table:: Binary tests for logging with multiple log sinks (Equivalence Class Partitions)

   +------+------------------+----------------------------------+---------------------------------+
   | S.No.| Contexts (CTX)   | Associated log sink 1            | Associated log sink 2           |
   +======+==================+==================================+=================================+
   | 1    | CTX1             | logmode=console, loglevel=kInfo  | logmode=remote, loglevel=kError |
   +------+------------------+----------------------------------+---------------------------------+
   | 2    | CTX2             | logmode=console, loglevel=kError | logmode=remote, loglevel=kInfo  |
   +------+------------------+----------------------------------+---------------------------------+


.. test_spec:: VRTE_BT.LoggingWithMultipleSinks_BT.test_logging_with_multiple_sinks
    :id: TS_BT_LOGGINGWITHMULTIPLESINKS
    :status: accepted
    :tests: TPS_MANI_02384, TPS_MANI_02387, SWS_AUTOSAR_LOGANDTRACE_EXT_10006, SWS_AUTOSAR_LOGANDTRACE_EXT_183621, SWS_AUTOSAR_LOGANDTRACE_EXT_181109,
            PUB_ARA_LOG_LOGGING, PUB_ARA_LOG_LOGSTREAM, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON,
            CFG_LOG_PROCESS, CFG_LOG_DAEMON, CFG_LOG_MACHINE
    :satisfied_by: BT_TESTFILE_LOGGINGWITHMULTIPLESINKS
    :tags: test_req_based, test_interface, test_equi_class, no_test_boundary, no_test_fault_inj

    Test Environment
    """"""""""""""""

    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together with
      :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - Test configuration flatbuffers binary files such as :need:`CFG_LOG_DAEMON`, :need:`CFG_LOG_PROCESS`, and :need:`CFG_LOG_MACHINE` are also copied.
    - The test is then executed remotely using the pytatoo test framework, post
      which the resulting test report and log files are copied back to the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    - Test Application when multiple LogSinks are configured.
    - For each context, the application should direct the logs to the given Sink with the given LogLevel.
    - The application is configured with two LogSinks one with log mode set to console and lvl set to kInfo.
    - The other LogSink is configured with log mode set to Remote and lvl set to kError.
    - Both Contexts will be connected to two LogSinks.
    - All the logs equal or higher than Info should appear only on the console. All the logs equal to or higher than Error
      should only be received remotely.
    - pytatoo framework is used to verify the console logs and DltReader is used to verify remote logs.
    - The application is defined with two contexts [CTX1, CTX2]. CTX1 is defined with two log sinks, one with
      logmode=console, loglevel=kInfo and second sink is configured with logmode=remote, loglevel=kError.
    - CTX2 is defined with another two log sinks, one with logmode=console, loglevel=kError and second sink
      is configured with logmode=remote, loglevel=kInfo.
    - CTX1 Logging:

        - 1. All the messages streamed with level equal or lower than kError (ex: FATAL) should appear both
          on console and remote.
        - 2. All the messages streamed with level equal or lower than kInfo and higher than kError should appear
          only on console.

    - CTX2 Logging:

        - 1. All the messages streamed with level equal or lower than kError (ex: FATAL) should appear both
          on console and remote.
        - 2. All the messages streamed with level equal or lower than kInfo and higher than kError should appear
          only on remote.

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the LOG public APIs with the test flat-configuration permutations.
    3. Equivalence class test strategy is adopted as the application is defined with two contexts [CTX1, CTX2]. CTX1 & CTX2 are defined with two log sinks.

    Test Steps
    """"""""""

    - The application should execute successfully, without any errors reported.
    - The regular expression comparison against the set of regex patterns mentioned
    - in the ``test_logging_with_multiple_sinks.py`` file must succeed, after being captured on the console.

    Test Cases
    ==========

    **Test Case: LoggingWithMultipleSinks_ConsoleSink**

    Verifies:
        - LoggingWithMultipleSinks_ConsoleSink

    For both contexts, the application should log messages on the console with log level read from console log sink.

    **Test Case: LoggingWithMultipleSinks_RemoteSink**

    Verifies:
        - LoggingWithMultipleSinks_RemoteSink

    For both contexts, the application should log messages on the remote with log level read from remote log sink.

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1      Pytest framework is used for test verification.                       All test-cases must pass successfully, without any errors
               Run command "pytest -s tests/VRTE_BT/LoggingWithMultipleSinks_BT/"    reported.
    ========= ===================================================================== ============================================================

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    2. The test does not introduce any faults as we are simply calling the LOG public APIs. As such, we do not use fault injection test strategy.


Test Results
------------

.. test-file:: LoggingWithMultipleSinks_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_LOGGINGWITHMULTIPLESINKS
   :tags: BT
   :auto_suites:
   :auto_cases:
