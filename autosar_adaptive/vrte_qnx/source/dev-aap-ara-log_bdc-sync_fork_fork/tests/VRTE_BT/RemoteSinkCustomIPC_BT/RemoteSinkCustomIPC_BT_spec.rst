RemoteSink IPC Binary-Test
==========================

Test Specification
------------------

.. test_spec:: VRTE_BT.RemoteSinkCustomIPC_BT.test_remote_sink
    :id: TS_BT_REMOTESINKCUSTOMIPC
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_10005, SWS_AUTOSAR_LOGANDTRACE_EXT_181109, SWS_AUTOSAR_LOGANDTRACE_EXT_183621,
            SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_ARA_LOG_LOGGING, DD_CONFIGURATION_IPC_PATH
    :satisfied_by: BT_TESTFILE_REMOTESINKCUSTOMIPC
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

    - Log messages are sent via custom IPC Path to the dlt daemon, and they should be reflected at the DLT Client side.
      Additionally, system logs from the OS will also be generated and reflected.
    - This test is based on RemoteSink_BT with a custom IPC directory path introduced to validate :need:`DD_CONFIGURATION_IPC_PATH`.
    - In general, the application is still configured with RemoteSink, DLT-Daemon will run in the background, the test application
      will log, and pytatoo framework i.e ``DLTReader`` class will receive logs.
    - Only difference is dlt-daemon will be started with non-default IPC path option, and IPC path enviroment variable
      ``DLT_PIPE_DIR`` will be set to apply the same configuration for log library.

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the LOG public APIs.
    3. Boundary value based test strategy is adopted as we are using custom IPC path via environment variable.

    Test Steps
    """"""""""

    - The application should execute successfully, without any errors reported.
    - DltReader should receive the logs which are sent by the application to DLT-Daemon.
    - The regular expression comparison against the set of regex patterns mentioned
      in the ``test_remote_sink.py`` file must succeed, after being captured on console.

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. The test does not introduce any faults as we are simply calling CreateLogger() and other interfaces (ara::core::Initialize() and ara::core::Deinitialize()). As such, we do not use fault injection test strategy.


Test Results
------------

.. test-file:: RemoteSinkCustomIPC_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_REMOTESINKCUSTOMIPC
   :tags: BT
   :auto_suites:
   :auto_cases:
