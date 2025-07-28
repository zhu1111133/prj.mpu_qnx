Injection OS-Adapter Binary-Test
================================

Test Specification
------------------

.. test_spec:: VRTE_BT.Injection_BT.test_injection_dlt_system
   :id: TS_BT_INJECTION_DLTSYSTEM
   :status: accepted
   :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_10007, SWS_AUTOSAR_LOGANDTRACE_EXT_10014, SWS_AUTOSAR_LOGANDTRACE_EXT_183621,
           SWS_AUTOSAR_LOGANDTRACE_EXT_222467, SWS_AUTOSAR_LOGANDTRACE_EXT_222470, SB_LOG-DLT-DAEMON, SB_LOG-DLT-LIB,
           SB_LOG-DLT-QNXSYSTEM, SB_LOG-DLT-SYSTEM
   :satisfied_by: BT_TESTFILE_INJECTIONSYS
   :tags: test_req_based, test_interface, no_test_equi_class, no_test_boundary, no_test_fault_inj

   Test Environment
   """"""""""""""""

   - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
     onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-DLT-LIB` together with
     :need:`SB_LOG-DLT-SYSTEM` and :need:`SB_LOG-DLT-QNXSYSTEM`) are copied.
   - Test configuration flatbuffers binary files such as :need:`CFG_LOG_DAEMON`, :need:`CFG_LOG_PROCESS` and :need:`CFG_LOG_MACHINE`
     are also copied.
   - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log
     files are copied back to the host machine and generated into the HTML documentation.
   - The ``setup_target()`` function defined in ``test_injection_dlt_system.py`` first cleans up any existing resources
     of the DLT-Daemon. It then copies the DLT configuration files to the target. The DLT-Daemon process is started and
     a connection is established with the pytatoo ``DltReader``. The function returns the DLT-Daemon object for further use.

   Test Design
   """""""""""

   - dlt-qnx-system/dlt-system shall creates an IPC channel to receive injection messages from DLT-Daemon.
   - The OS-Adapters several contexts which are mapped 1:1 to system services (e.g., driver log, console). We check that
     log level injections can be performed for contexts of dlt-qnx-system & dlt-system.
   - We have already information about log level position (from DLT side). Hence, we can change the default log level
     (e.g: ``WARN``) of that ``Logger`` instance to any desired log level.
   - The OS-Adapters have several contexts related to system logs. Hence, we use the Console loglevel for the injection test.
   - The application sends Console logs with default log level (``INFO``). Then the application changes the level to ``WARN``
     for logs routed to the Console DltLogSink.
   - Next, Console loglevel is sent as before. The pytatoo framework compares the logs sent before and after injection.

   Test Preparation
   """"""""""""""""

   1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
   2. Interface test strategy is adopted to verify the correctness and usability of the Injection interfaces of :need:`SB_LOG-DLT-LIB`
      as used within the process contexts of :need:`SB_LOG-DLT-QNXSYSTEM` and :need:`SB_LOG-DLT-SYSTEM`.

   Test Steps
   """"""""""

   - The application should execute successfully, without any errors reported.
   - The regular expression comparison against the set of regex patterns mentioned
     in the ``test_injection_dlt_system.py`` file must succeed, after being captured on console.

   Test Cases
   """"""""""

   **Test Case: Injection_IPCApplicationControl_ForDltSystem**

   Verifies:
      - [:need:`SWS_AUTOSAR_LOGANDTRACE_EXT_222467`] Runtime configuration of default loglevels

   dlt-qnx-system/dlt-system shall support the runtime modification of configured default loglevels via injection messages from the logging backend.

   ========= ===================================================================== ============================================================
   Test Step         Description                                                   Expected Result
   ========= ===================================================================== ============================================================
      1      Pytest framework is used for test verification.                       All test-cases must pass successfully, without any errors
             Run command "pytest -s tests/VRTE_BT/Injection_BT/"                   reported.
   ========= ===================================================================== ============================================================

   Justification for unused test strategies
   """"""""""""""""""""""""""""""""""""""""

   1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
   2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
   3. The test does not introduce any faults as we are only interested in verifying the functional correctness of the injection feature. As such, we do not use fault injection test strategy.


Test Results
------------

.. test-file:: Injection_System_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_INJECTIONSYS
   :tags: BT
   :auto_suites:
   :auto_cases:
