Injection UserApplication Binary-Test
=====================================

- Tests the DLT injection feature of :need:`SB_LOG-FRAMEWORK-CORE` & :need:`SB_LOG-DLT-DAEMON` for a test user-application.

Setup
-----

.. uml::

   () fifo_control
   () fifo_data
   package "process" {
    [BT] - [librb-aralog-if.so] : uses
    [librb-aralog-if.so] - [librb-aralog-core.so] : uses
    fifo_control --> [librb-aralog-core.so]
    [librb-aralog-core.so] <<under test>>
    [librb-aralog-core.so] --> fifo_data
   }

Test Specification
------------------

.. test_spec:: VRTE_BT.Injection_BT.test_injection
   :id: TS_BT_INJECTION
   :status: accepted
   :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_10005, SWS_AUTOSAR_LOGANDTRACE_EXT_181109, SWS_AUTOSAR_LOGANDTRACE_EXT_183621,
           SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_ARA_LOG_LOGGING, DD_LOG_IPC_FIFO
   :satisfied_by: BT_TESTFILE_INJECTION
   :tags: test_req_based, test_interface, no_test_equi_class, no_test_boundary, no_test_fault_inj

   Test Environment
   ================

   - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
     onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together with
     :need:`SB_LOG-FRAMEWORK-IF`) are copied.

   - Test configuration flatbuffers binary files such as :need:`CFG_LOG_DAEMON`, :need:`CFG_LOG_PROCESS`, and :need:`CFG_LOG_MACHINE` are also copied.

   - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log files are
     copied back to the host machine and generated into the HTML documentation.

   - The setup_target() function defined in test_injection.py first cleans up any existing resources of the DLT daemon. It then copies
     the DLT configuration file to the target.The DLT daemon process is started and a connection is established with the DLT reader.
     The function returns the DLT daemon object for further use.

   Test Design
   ===========

   - ara::log shall create a safe IPC application control to receive injection messages
   - from the logging backend.

   - Multiple Logger Contexts are created, they have log level Info, Verbose and Fatal.
     We then use a DLT Control callback to set the context object's log level to Warn,
     and expect log messages of a lesser severity level to be filtered out or shown up again,
     depending on the previous context log level.

   - For logger creation without context ID, we can also do log level injection, provided
     we have already information about log level position (from dlt side) or log offset
     (from ara::log side). After that, we can change the default log level (e.g., warning)
     of that logger to whatever log level we want.

   - The application has three contexts, which are configured with log level Info, Verbose
     and Fatal. All has remote logging and a dlt-daemon is running in the background.

   - While the application waits (for the user input) we set all log levels to Warn and
     write the data to Application Control FIFO (ACF) via Pytest framework. Receiver
     thread on ara::log reads the ACF and changes the log level to Warn. With the log level
     set to Warn, messages of a lesser severity level will be discarded or shown up,
     depending of previous log level. Consumer thread writes the filtered logs to LOG
     Message FIFO (created by dlt-daemon). DltDaemon uses the LMF to send the logs to Console,
     Remote.

   Test Preparation
   ================

   1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
   2. Interface test strategy is adopted to verify the correctness and usability of the logging interface provided by ara::log::CreateLogger() and other interfaces provided by ara::core::Initialize(), ara::core::Deinitialize(), LogFatal() & LogWarn().

   Test Steps
   ==========

   - The application should execute successfully, without any errors reported.
   - The regular expression comparison against the set of regex patterns mentioned
     in the ``test_injection.py`` file must succeed, after being captured on console.

   Test Cases
   ==========

   **Test Case: Injection_IPCApplicationControl**

   Verifies:
      - [:need:`SWS_AUTOSAR_LOGANDTRACE_EXT_10005`] safe IPC application control

   ara::log shall create a safe IPC application control to receive injection messages from the logging backend.

   ========= ===================================================================== ============================================================
   Test Step         Description                                                   Expected Result
   ========= ===================================================================== ============================================================
      1      Pytest framework is used for test verification.                       All test-cases must pass successfully, without any errors
             Run command "pytest -s tests/VRTE_BT/Injection_BT/"                   reported.
   ========= ===================================================================== ============================================================

   Justification for unused test strategies
   ========================================

   1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
   2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
   3. The test does not introduce any faults as we are simply calling the LOG public APIs and verifying their functional correctness. As such, we do not use fault injection test strategy.


Test Results
------------

.. test-file:: Injection_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_INJECTION
   :tags: BT
   :auto_suites:
   :auto_cases:
