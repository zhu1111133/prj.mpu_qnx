RegisterConnectionStateHandler API Binary-Test
==============================================

- Tests the log client state-change notification handler functionality offered by :need:`SB_LOG-FRAMEWORK-IF`.

Control Flow
------------

.. uml:: ../../../docs/architecture/diagrams/public-interfaces/pubif_register-connection-handler.puml


Test Specification
------------------

.. test_spec:: VRTE_BT.LogState_BT.test_log_state
   :id: TS_BT_LOGSTATE
   :status: accepted
   :tests: SWS_LOG_00205, SWS_AUTOSAR_LOGANDTRACE_EXT_10005, SWS_AUTOSAR_LOGANDTRACE_EXT_183621, PUB_ARA_LOG_LOGGING,
           SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, DD_LOG_IPC_FIFO
   :satisfied_by: BT_TESTFILE_LOGSTATE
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

   - This test verifies the behaviour of the log library when it receives log state change messages from the DLT backend.
   - The application is configured with console logging, having DLT-Daemon running in the background and not connected to
     any DLT Client. By default the connection state would be ``kUnknown``.
   - A Connection State Handler function is registered using ``ara::log::RegisterConnectionStateHandler()`` to log the
     connection status to console.
   - While the test application waits for given TIMEOUT, the log state is changed to ``kNotConnected`` by writing data
     to Application Control FIFO (ACF) via pytatoo framework.
   - Receiver thread inside the ara::log library reads the ACF and changes the log state to ``kConnected`` and invokes
     Connection State Handler.
   - The behavior is tested with a second callback registered changing state to ``kConnected`` as well, to validate that
     the only newly registered callback function is now called.
   - The logs are verified after a state change message was transmitted using pytatoo framework.

   Test Preparation
   """"""""""""""""

   1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
   2. Interface test strategy is adopted to verify the correctness and usability of the LOG public API ``ara::log::RegisterConnectionStateHandler()``.

   Test Steps
   """"""""""

   - The application should execute successfully, without any errors reported.
   - The regular expression comparison against the set of regex patterns mentioned
     in the ``test_log_state.py`` file must succeed, after being captured on console.

   Test Cases
   """"""""""

   **Test Case: LogState_LogStateChange**

   Verifies:
      - Log State Change Behaviour

   ara::log shall create a safe IPC application control to receive injection messages from the logging backend.
   The client state is updated and a ``ConnectionStateHandler`` is called if registered using ``RegisterConnectionStateHandler()``
   The state change should be visible in the console logs.

   ========= ===================================================================== ============================================================
   Test Step         Description                                                   Expected Result
   ========= ===================================================================== ============================================================
      1      Pytest framework is used for test verification.                       All test-cases must pass successfully, without any errors
             Run command "pytest -s tests/VRTE_BT/LogState_BT/"                    reported.
   ========= ===================================================================== ============================================================

   Justification for unused test strategies
   """"""""""""""""""""""""""""""""""""""""

   1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
   2. The API under test accepts no input parameters, so we do not use boundary value test strategy.
   3. The test does not introduce any faults as we are simply calling the LOG public API and verifying its functional correctness. As such, we do not use fault injection test strategy.


Test Results
------------

.. test-file:: LogState_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_LOGSTATE
   :tags: BT
   :auto_suites:
   :auto_cases:
