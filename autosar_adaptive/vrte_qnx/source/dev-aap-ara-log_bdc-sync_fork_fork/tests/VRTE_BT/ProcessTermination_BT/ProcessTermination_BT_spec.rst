ProcessTermination Binary-Test
==============================

Test Specification
------------------

.. test_spec:: VRTE_BT.ProcessTermination_BT.test_process_termination
    :id: TS_BT_ProcessTermination
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_10005, SWS_AUTOSAR_LOGANDTRACE_EXT_10006, SWS_AUTOSAR_LOGANDTRACE_EXT_183621, SWS_AUTOSAR_LOGANDTRACE_EXT_181109,
            SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_ARA_LOG_LOGGING, DD_LOG_IPC_FIFO
    :satisfied_by: BT_TESTFILE_PROCESSTERMINATION
    :tags: test_req_based, test_interface, test_fault_inj, no_test_equi_class, no_test_boundary

    Test Environment
    """"""""""""""""

    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together with
      :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - Test configuration flatbuffers binary files such as :need:`CFG_LOG_DAEMON`, :need:`CFG_LOG_PROCESS`, and :need:`CFG_LOG_MACHINE` are also copied.
    - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log files are copied back to
      the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    - The log messages sent to the DLT-Daemon via RemoteSink must be reflected at the DLT Client side.
    - Tests the Safe IPC interaction of :need:`SB_LOG-DLT-DAEMON` and ara-log.
    - The test application is configured with a Remote DltLogSink and executed with DLT-Daemon running in the background.
    - The application sends some test logs messages, which are received by the pytatoo framework ``DltReader`` class.
    - Received test logs messages by the pytatoo framework ``DltReader`` class are validated.
    - The DLT-Daemon is terminated by pytest for deleting the log FIFO. The test application is expected to exit successfully
      after sending its log messages, without being blocked or entering into an internal wait state.

    **Positive Case:**

    .. uml:: sequence_positive.puml
      :scale: 80%

    **Negative Case:**

    .. uml:: sequence_negative.puml
      :scale: 80%

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the LOG public APIs to test the IPC communication with DLT-Daemon.
    3. The negative case of deleting the log FIFO while the test app is still running is a fault-injection test.

    Test Steps
    """"""""""

    - The application should execute successfully, without any errors reported.
    - The DLT-Daemon is terminated by pytest.

      - Positive case : pytest script terminates the DLT-Daemon after the application is exited.
      - Negative case : pytest script terminates the DLT-Daemon while the application are sending logs to the log FIFO.

    - The application should be terminated after sending the log without internal wait state.
    - ``DltReader`` class from pytatoo framework should receive the logs which are sent by the application to DLT-Daemon.
    - The regular expression comparison against the set of regex patterns mentioned
      in the ``test_process_termination.py`` file must succeed, after being captured on console.

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. There are no configuration or API input values we're testing here for boundary or equivalence class testing to be used.


Test Results
------------

.. test-file:: ProcessTermination_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_PROCESSTERMINATION
   :tags: BT
   :auto_suites:
   :auto_cases:
