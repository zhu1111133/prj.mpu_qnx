LOG OS-Adaptors Binary-Test
===========================

Timing Test Specification
-------------------------

.. test_spec:: VRTE_BT.SystemLogger_BT.test_system_logger
   :id: TS_UT_TS_CT_TS_BT_DLT_SYSTEM_TIMING
   :status: accepted
   :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_10008, SWS_AUTOSAR_LOGANDTRACE_EXT_10010, SWS_AUTOSAR_LOGANDTRACE_EXT_181187,
           SWS_AUTOSAR_LOGANDTRACE_EXT_181189, SB_LOG-DLT-DAEMON, SB_LOG-DLT-LIB, SB_LOG-DLT-QNXSYSTEM, SB_LOG-DLT-SYSTEM,
           SC_LOG-DLT-LIB, SC_LOG-DLT-QNXSYSTEM, SC_LOG-DLT-SYSTEM, CFG_DLT_SYS, CFG_DLT_QNX_SYS
   :satisfied_by: BT_TESTFILE_LOG_OS_ADAPTORS
   :tags: test_req_based, test_interface, no_test_equi_class, no_test_boundary, no_test_fault_inj

   Test Environment
   """"""""""""""""

   - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
     onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-DLT-LIB` together with
     :need:`SB_LOG-DLT-SYSTEM` and :need:`SB_LOG-DLT-QNXSYSTEM`) are copied.
   - Test configuration flatbuffers binary files such as :need:`CFG_LOG_DAEMON` and :need:`CFG_LOG_MACHINE` are also copied.
   - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log
     files are copied back to the host machine and generated into the HTML documentation.
   - The ``check_systemlog()`` function defined in ``test_system_logger.py`` is used to check the expected system logs
     from the test application **and their timestamps**.

   Test Design
   """""""""""

   - ``SystemLogger_BT`` will print system logs directly into journal (for ``Linux``) or it will use slog2 API (for ``QNX``)
   - ``SystemLogger_BT`` will print logs before DLT-Daemon and the respective LOG OS-Adaptors are started.
   - After logging, ``SystemLogger_BT`` is paused and resumed after DLT-Daemon and the LOG OS-Adaptor are running. After
     resuming, it will generate more test system logs.
   - All system logs created by ``SystemLogger_BT``are captured by the ``DltReader`` utility of the pytatoo framework and
     verified for their contents in the ``check_systemlog()`` function.
   - Additionally, the timestamps of the logged test system messages are verified to prove that the buffered log messages
     before ``SystemLogger_BT`` was paused are traced out first followed by the live log messages generated after the
     test application resumes.
   - Heap tracing is skipped in ``SystemLogger_BT``, since the ara-log libraries are not being tested.

   Test Preparation
   """"""""""""""""

   1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
   2. Interface test strategy is adopted to verify the correctness and usability of the Injection interfaces of
      :need:`SB_LOG-DLT-LIB` as used by the :need:`SB_LOG-DLT-QNXSYSTEM` and :need:`SB_LOG-DLT-SYSTEM` processes.

   Test Steps
   """"""""""

   - The application should execute successfully, without any errors reported.
   - The regular expression comparison against the set of regex patterns mentioned
     in the ``test_system_logger.py`` file must succeed, after being captured on ``DltReader``.

   Justification for unused test strategies
   """"""""""""""""""""""""""""""""""""""""

   1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
   2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
   3. The test does not introduce any faults as we are only interested in verifying the functional correctness of the injection feature. As such, we do not use fault injection test strategy.


Logging Test Specification
--------------------------

.. test_spec:: VRTE_BT.SystemLogger_BT.test_system_logger
   :id: TS_UT_TS_CT_TS_BT_DLT_SYSTEM_LOGGING
   :status: accepted
   :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_10008, SWS_AUTOSAR_LOGANDTRACE_EXT_10010, SWS_AUTOSAR_LOGANDTRACE_EXT_181187,
           SWS_AUTOSAR_LOGANDTRACE_EXT_181189,  SWS_AUTOSAR_LOGANDTRACE_EXT_222468, SWS_AUTOSAR_LOGANDTRACE_EXT_222470,
           SB_LOG-DLT-DAEMON, SB_LOG-DLT-LIB, SB_LOG-DLT-QNXSYSTEM, SB_LOG-DLT-SYSTEM, SC_LOG-DLT-LIB,
           SC_LOG-DLT-QNXSYSTEM, SC_LOG-DLT-SYSTEM, CFG_DLT_SYS, CFG_DLT_QNX_SYS
   :satisfied_by: BT_TESTFILE_LOG_OS_ADAPTORS
   :tags: test_req_based, no_test_interface, no_test_equi_class, no_test_boundary, no_test_fault_inj

   Test Environment
   """"""""""""""""

   - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
     onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-DLT-LIB` together with
     :need:`SB_LOG-DLT-SYSTEM` and :need:`SB_LOG-DLT-QNXSYSTEM`) are copied.
   - Test configuration flatbuffers binary files such as :need:`CFG_LOG_DAEMON` and :need:`CFG_LOG_MACHINE` are also copied.
   - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log
     files are copied back to the host machine and generated into the HTML documentation.
   - The ``check_systemlog()`` function defined in ``test_system_logger.py`` is used to check the expected system logs from the test application and their timestamps.
   - The configuration file with application ID and context ID (:need:`CFG_DLT_SYS` and :need:`CFG_DLT_QNX_SYS`) changed is copied.

   Test Design
   """""""""""

   - ``SystemLogger_BT`` will print system log directly into journal (for ``Linux``) or it will use slog2 API (for ``QNX``).
   - ``SystemLogger_BT`` will print logs before LOG OS-Adaptors are started.
   - After logging, ``SystemLogger_BT`` is paused and resumed after LOG OS-Adaptors are up. After resuming, it create more system logs.
   - All system logs created by ``SystemLogger_BT``are caught in ``DltReader`` and checked with ``check_systemlog()`` function.
   - Heap tracing is skipped in ``SystemLogger_BT``, since the ara-log libraries are not being tested.

   Test Preparation
   """"""""""""""""

   1. Requirement based testing is adopted as there are dedicated requirements to be tested regarding the behavior of the LOG OS-Adaptors during startup, configuration and runtime phases.

   Test Steps
   """"""""""

   - The application should execute successfully, without any errors reported.
   - The regular expression comparison against the set of regex patterns mentioned
     in the ``test_system_logger.py`` file must succeed, after being captured on ``DltReader``.
   - Depending on OS, the modified application ID ``TEST`` and context ID ``ADPT`` (for ``Linux``) or context ID ``SLBT`` (for ``QNX``)
     are verified in the captured test log messages, proving the changed LOG OS-Adaptor configuration took effect during runtime.

   Justification for unused test strategies
   """"""""""""""""""""""""""""""""""""""""

   1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
   2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
   3. The test does not introduce any faults as we are only interested in verifying the functional correctness of the injection feature. As such, we do not use fault injection test strategy.
   4. There are no dedicated APIs or interfaces to be tested, hence interface-based testing is not used.


Test Results
------------

.. test-file:: SystemLogger_BT Timing test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_LOG_OS_ADAPTORS
   :tags: BT
   :auto_suites:
   :auto_cases:
