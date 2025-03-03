RemoteSink Binary-Test
======================

Test Specification
------------------

.. test_spec:: VRTE_BT.RemoteSink_BT.test_remote_sink
    :id: TS_BT_REMOTESINK
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_10005, SWS_AUTOSAR_LOGANDTRACE_EXT_10006, SWS_AUTOSAR_LOGANDTRACE_EXT_183621, SWS_AUTOSAR_LOGANDTRACE_EXT_181109,
            TPS_MANI_02384, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_ARA_LOG_LOGGING, DD_LOG_IPC_FIFO
    :satisfied_by: BT_TESTFILE_REMOTESINK
    :tags: test_req_based, test_interface, no_test_equi_class, no_test_boundary, no_test_fault_inj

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

    - The log messages sent to the DLT-Daemon via RemoteSink must be reflected at the DLT Client side.
    - Tests the Safe IPC interaction of :need:`SB_LOG-DLT-DAEMON` and ara-log.
    - The test application is configured with a Remote DltLogSink and executed with DLT-Daemon running in the background.
    - The application sends some test logs messages, which are received by the pytatoo framework ``DltReader`` class and
      validated for their correctness.

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the LOG public APIs to test the IPC communication with DLT-Daemon.

    Test Steps
    """"""""""

    - The application should execute successfully, without any errors reported.
    - ``DltReader`` class from pytatoo framework should receive the logs which are sent by the application to DLT-Daemon.
    - The regular expression comparison against the set of regex patterns mentioned
      in the ``test_remote_sink.py`` file must succeed, after being captured on console.

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. There are no identifiable boundary values for the IPC channel under test, so we do not use boundary value test strategy.
    3. The test does not introduce any faults as we are simply testing the IPC communication channel owned by the OS kernel. As such, we do not use fault injection test strategy.


Test Results
------------

.. test-file:: RemoteSink_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_REMOTESINK
   :tags: BT
   :auto_suites:
   :auto_cases:
