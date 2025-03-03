NoCTXCfg Binary-Test
====================

Test Specification
------------------

.. test_spec:: VRTE_BT.NoCTXCfg_BT.test_no_ctx_cfg
    :id: TS_BT_NOCTXCFG
    :status: accepted
    :tests: SWS_LOG_00006, SWS_AUTOSAR_LOGANDTRACE_EXT_183621, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF,
            SC_LOG_CONFIG, PUB_ARA_LOG_LOGGING, CFG_LOG_PROCESS, DD_LOG_CFG_DEFAULT
    :satisfied_by: BT_TESTFILE_NOCTXCFG
    :tags: test_req_based, test_interface, test_boundary, no_test_equi_class, no_test_fault_inj

    Test Environment
    """"""""""""""""

    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together with
      :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - The test is then executed remotely using the pytatoo test framework, post
      which the resulting test report and log files are copied back to the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    - The log messages sent via NoCTXCfg test binary must be reflected on the console LogSink i.e standard output stream.
    - Log configuration existed and loaded successfully. However, no passed CTXID is found in current configuration.
    - Default configuration should be loaed and internal log message should report this behavior.
    - Pytatoo framework is used to receive and validate the received log messages.

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the LOG public APIs together with the test configuration.
    3. Boundary value test-case of creating a Logger object with no valid DltContext ID in the test-configuration is added, to validate that the API behaves as expected from the requirement.

    Test Steps
    """"""""""

    - The binary test requires the ara-log and GoogleTest libraries only, as dependencies.
    - Execute the test-binary post compilation.
    - Pytatoo framework should receive the logs which are sent by log library.
    - The regular expression comparison against the set of regex patterns mentioned in the test_no_ctx_cfg.py file must succeed, after being captured on console.
    - All test-cases must pass successfully, without any errors reported.

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. No inherent grouping of inputs into equivalence classes is required here as all inputs produce the desired output, so there is no need for equivalence class test strategy.
    2. The test does not introduce any faults as we are simply calling CreateLogger() and other interfaces (ara::core::Initialize() and ara::core::Deinitialize()). As such, we do not use fault injection test strategy.


Test Results
------------

.. test-file:: NoCTXCfg_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_NOCTXCFG
   :tags: BT
   :auto_suites:
   :auto_cases:
