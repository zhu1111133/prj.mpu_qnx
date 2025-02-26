Early Logging Binary-Test
=========================

Test Specification
------------------

.. test_spec:: VRTE_BT.ReadConfigWithCreateLogger_BT.test_read_config_with_create_logger
    :id: TS_BT_READCONFIGWITHCREATELOGGER
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_183621, TPS_MANI_02384, TPS_MANI_02387, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF,
            SB_LOG-DLT-DAEMON, PUB_ARA_LOG_LOGGING, CFG_LOG_PROCESS, CFG_LOG_MACHINE, CFG_LOG_DAEMON
    :satisfied_by: BT_TESTFILE_READCONFIGWITHCREATELOGGER
    :tags: test_req_based, test_interface, test_boundary, no_test_equi_class, no_test_fault_inj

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

    - Logging configuration is loaded successfully with ``ara::log::CreateLogger()`` call before ``ara::core::Initialize()``
      to support early-logging use-cases.
    - An application configured with console, remote sink with level set to ``kDebug`` is executed with :need:`SB_LOG-DLT-DAEMON`
      running in the background. A logger is created before ``ara::core::Initialize()``.
    - All the valid log messages should be streamed to console and remote with level read from configuration.

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the logging interface provided by ara::log::CreateLogger() and other interfaces provided by ara::core::Initialize() and ara::core::Deinitialize().
    3. Boundary value based based test strategy is adopted as this is a dedicated test for early logging use-cases (before ``main()`` loop).

    Test Steps
    """"""""""

    - The application should execute successfully, without any errors reported.
    - ``DltReader`` class of the pytatoo framework should receive the logs which are sent by the application to DLT-Daemon.
    - The regular expression comparison against the set of regex patterns mentioned
      in the ``test_remote_sink.py`` file must succeed, after being captured on console.

    Test Cases
    """"""""""

    **Test Case: ReadConfigWithCreateLogger**

    Verifies:
        - read configuration with a call to ``ara::log::CreateLogger()`` API

    A Logger object created before ``ara::core::Initialize()`` call should have all its cfg parameters loaded from flat-configuration.

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/ReadConfigWithCreateLogger_BT/    reported.
    ========= ===================================================================== ============================================================

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. The test does not introduce any faults as we are simply calling the LOG public APIs to test with the configuration values. As such, we do not use fault injection test strategy.


Test Results
------------

.. test-file:: ReadConfigWithCreateLogger_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_READCONFIGWITHCREATELOGGER
   :tags: BT
   :auto_suites:
   :auto_cases:
