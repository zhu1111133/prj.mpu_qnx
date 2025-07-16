Injection Multi-LogSink & LogLevel Binary-Test
==============================================

Test Specification
------------------

.. test_spec:: VRTE_BT.InjectionMulSinkDiffLvl_BT.test_injection_multiple_sink_levels
    :id: TS_BT_INJECTIONMULSINKDIFFLVL
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_181109, SWS_AUTOSAR_LOGANDTRACE_EXT_183621, PUB_ARA_LOG_LOGGING, SB_LOG-FRAMEWORK-CORE,
            SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, CFG_LOG_PROCESS, CFG_LOG_DAEMON, CFG_LOG_MACHINE
    :satisfied_by: BT_TESTFILE_INJECTIONMULSINKDIFFLVL
    :tags: test_interface, test_req_based, no_test_equi_class, no_test_boundary, no_test_fault_inj

    Test Environment
    """"""""""""""""

    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together with
      :need:`SB_LOG-FRAMEWORK-IF`) are copied.

    - Test configuration flatbuffers binary files such as :need:`CFG_LOG_DAEMON`, :need:`CFG_LOG_PROCESS`, and :need:`CFG_LOG_MACHINE` are also copied.

    - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log files are copied
      back to the host machine and generated into the HTML documentation.

    - The setup_target() function defined in test_injection_multiple_sink_levels.py first cleans up any existing resources of
      the DLT daemon. It then copies the DLT configuration file to the target.The DLT daemon process is started and a connection
      is established with the DLT reader. The function returns the DLT daemon object for further use.

    Test Design
    """""""""""

    - Test Application when multiple LogSinks are configured, each using different log levels.

    - For each context, the application should direct the logs to the given Sink with the given LogLevel.

    - The application is configured with two contexts: One with log mode set to console and
      lvl set to kInfo, one with log mode set to Remote and lvl set to kVerbose. Both Contexts
      will be connected to two LogSinks.

    - A log level change message is injected, changing the level of the remote context to Warn. All the logs equal
      or lower than Info should appear only on the console. The Verbose log message and all the logs equal to or lower than Warn
      should be received remotely. Pytest framework is used to verify the console logs and DltReader
      is used to verify remote logs.

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the logging APIs in response to an injection message for different configuration permutations.

    Test Steps
    """"""""""

    - The application should execute successfully, without any errors reported.
    - The regular expression comparison against the set of regex patterns mentioned
      in the ``test_logging_with_multiple_sinks.py`` file must succeed, after being captured on the console.

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. None of the APIs being tested accept an input parameter so we do not use boundary value test strategy.
    3. The test does not introduce any faults as we are simply calling the LOG public APIs (LogFatal(), LogWarn(), etc) . As such, we do not use fault injection test strategy.


Test Results
------------

.. test-file:: InjectionMulSinkDiffLvl_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_INJECTIONMULSINKDIFFLVL
   :tags: BT
   :auto_suites:
   :auto_cases:
