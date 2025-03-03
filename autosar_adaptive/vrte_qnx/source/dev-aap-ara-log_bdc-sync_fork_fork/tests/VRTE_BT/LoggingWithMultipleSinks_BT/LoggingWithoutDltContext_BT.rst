Logging with Multiple LogSinks without DltContext Binary-Test
=============================================================

Test Specification
------------------

.. test_spec:: VRTE_BT.LoggingWithMultipleSinks_BT.test_logging_without_dltcontext
    :id: TS_BT_LOGGINGWITHOUTDLTCONTEXT
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_10006, SWS_AUTOSAR_LOGANDTRACE_EXT_183621, SWS_AUTOSAR_LOGANDTRACE_EXT_181109, TPS_MANI_02384, TPS_MANI_02387,
            PUB_ARA_LOG_LOGGING, PUB_ARA_LOG_LOGSTREAM, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, CFG_LOG_PROCESS, CFG_LOG_DAEMON
    :satisfied_by: BT_TESTFILE_LOGGINGWITHOUTDLTCONTEXT
    :tags: test_req_based, test_interface, test_equi_class, test_boundary, no_test_fault_inj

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

    - For each context, the application should direct the logs to all the Sinks with the LogLevel taken from first LogSink.
    - The application is set up with two LogSinks, one with log mode ``kConsole`` and level ``kInfo``, and the other with
      log mode ``kRemote`` and level ``kError``.
    - The DltContext element is not defined in the configuration.
    - All contexts using either LogSink should direct their logs to both console and remote, with the default LogLevel
      taken from their respective LogSinks (i.e., ``kInfo`` for console and ``kError`` for remote).
    - The pytatoo framework is used to verify if the logs are received on both console and remote.

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the LOG public APIs with different configuration permutations.
    3. Equivalence class test strategy is adopted as we group the input log types to register for one of two sinks i.e., console or remote as the output.
    4. Boundary value based test strategy is adopted because the test Application, when multiple LogSinks are configured and the DltContext element are not defined in the configuration.

    Test Steps
    """"""""""

    Test Cases
    ==========

    **Test Case: LoggingWithoutDltContext_ConsoleSink**

    Verifies:
        - LoggingWithoutDltContext_ConsoleSink

    The application should send the context1 logs to both the console and remote

    **Test Case: LoggingWithoutDltContext_RemoteSink**

    Verifies:
        - LoggingWithoutDltContext_RemoteSink

    The application should send the context2 logs to both the console and remote

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1      Pytest framework is used for test verification.                       All test-cases must pass successfully, without any errors
               Run command "pytest -s tests/VRTE_BT/LoggingWithMultipleSinks_BT/"    reported.
    ========= ===================================================================== ============================================================

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. The test does not introduce any faults as we are testing different configuration boundary-value permutations. As such, we do not use fault injection test strategy.


Test Results
------------

.. test-file:: LoggingWithoutDltContext_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_LOGGINGWITHOUTDLTCONTEXT
   :tags: BT
   :auto_suites:
   :auto_cases:
