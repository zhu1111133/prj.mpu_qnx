File-Logging Sync-Strategy Binary-Test
======================================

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

.. uml::

   () log_file
   package "dlt-daemon" {
    [rb-dltd(dlt-daemon)] - [loghook] : uses(hook specific function)
    [loghook] - [libc.so] : uses
    [libc.so] --> log_file : write
   }

Test Specification
------------------

.. test_spec:: VRTE_BT.FileLoggingSync_BT.test_file_logging_sync.TestFileLoggingSync
    :id: TS_BT_FILELOGGINGSYNCONDAEMONEXIT
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_183621, PUB_ARA_LOG_LOGGING, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON
    :satisfied_by: BT_TESTFILE_FILELOGGINGSYNCONDAEMONEXIT
    :tags: test_interface, test_req_based, no_test_equi_class, no_test_boundary, no_test_fault_inj

.. _fileloggingsync_common_test_env:

Test Environment
----------------
    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together with
      :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - Test configuration flatbuffers binary files such as :need:`CFG_LOG_DAEMON`, :need:`CFG_LOG_PROCESS`, and :need:`CFG_LOG_MACHINE` are also copied.
    - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log files
      are copied back to the host machine and generated into the HTML documentation.

Test Design
-----------
    - This test verifies the file-logging update strategy **sync on the daemon exit**.
    - DLT Daemon opens the log file. Then dlt-daemon updates the log using `fwrite` function without file writing.
    - Before the dlt-daemon exit, it reflects the log data to the file using `fflush` function.
    - This test hook function records the log for file writing with `loghook` binary.
    - Verification is conducted by comparing the expected update size and flushed size.
    - It is verified that the log-file is synced on daemon exit.
    - Tests the interaction of :need:`SB_LOG-DLT-DAEMON` and ara-log.

Test Preparation
----------------
    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the logging public APIs together with DLT-Daemon's behavior for different file-logging strategies.

Test Steps
----------
    - :need:`SB_LOG-DLT-DAEMON` writes the streamed out test logs into the logfile of the correct size before exiting.

Justification for unused test strategies
----------------------------------------
    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    3. The test does not introduce any faults as we are simply calling the LOG public APIs together with DLT-Daemon's behavior for different file-logging strategies. As such, we do not use fault injection test strategy.

Test Results
------------

.. test-file:: FileLoggingSyncOnDaemonExit_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_FILELOGGINGSYNCONDAEMONEXIT
   :tags: BT
   :auto_suites:
   :auto_cases:


Test Specification
------------------

.. test_spec:: VRTE_BT.FileLoggingSync_BT.test_file_logging_sync.TestFileLoggingSync
    :id: TS_BT_FILELOGGINGSYNCONFILESIZE
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_183621, SWS_AUTOSAR_LOGANDTRACE_EXT_181110, PUB_ARA_LOG_LOGGING, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON
    :satisfied_by: BT_TESTFILE_FILELOGGINGSYNCONFILESIZE
    :tags: test_interface, test_req_based, no_test_equi_class, no_test_boundary, no_test_fault_inj

Test Environment
----------------
    The Test environment is explained in more detail :ref:`here <fileloggingsync_common_test_env>`.

Test Design
-----------
    - pytatoo framework based testing is used.
    - It is verified that the **log-file is synced on a specific file size**.
    - Tests the interaction of :need:`SB_LOG-DLT-DAEMON` and ara-log.

Test Preparation
----------------
    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the LOG public APIs together with DLT-Daemon's behavior for different file-logging strategies.

Test Steps
----------
    - The Test passes successfully, without any errors reported.

Justification for unused test strategies
----------------------------------------
    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    3. The test does not introduce any faults as we are simply calling the LOG public APIs together with DLT-Daemon's behavior for different file-logging strategies.. As such, we do not use fault injection test strategy.

Test Results
------------

.. test-file:: FileLoggingSyncOnFileSize_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_FILELOGGINGSYNCONFILESIZE
   :tags: BT
   :auto_suites:
   :auto_cases:


Test Specification
------------------

.. test_spec:: VRTE_BT.FileLoggingSync_BT.test_file_logging_sync.TestFileLoggingSync
     :id: TS_BT_FILELOGGINGSYNCONMSG
     :status: accepted
     :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_183621, PUB_ARA_LOG_LOGGING, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON
     :satisfied_by: BT_TESTFILE_FILELOGGINGSYNCONMSG
     :tags: test_interface, test_req_based, no_test_equi_class, no_test_boundary, no_test_fault_inj

Test Environment
----------------
    The Test environment is explained in more detail :ref:`here <fileloggingsync_common_test_env>`.

Test Design
-----------
    - This test verifies the file-logging sync strategy **sync on message**.
    - DLT-Daemon opens the log file and writes to it each time a message is received.
    - This test hook functions and record the log for file writing with loghook binary.
    - Verification is conducted by comparing expected, updated and flushed size.
    - It is verified that the log-file is synced on every message by default.
    - Tests the interaction of :need:`SB_LOG-DLT-DAEMON` and ara-log.

Test Preparation
----------------
    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the LOG public APIs together with DLT-Daemon's behavior for different file-logging strategies.

Test Steps
----------
     Dlt-daemon writes to the file with the expected size for sync on every message.

Justification for unused test strategies
----------------------------------------
    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    3. The test does not introduce any faults as we are simply calling the LOG public APIs together with DLT-Daemon's behavior for different file-logging strategies. As such, we do not use fault injection test strategy.

Test Results
------------

.. test-file:: FileLoggingSyncOnMsg_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_FILELOGGINGSYNCONMSG
   :tags: BT
   :auto_suites:
   :auto_cases:


Test Specification
------------------

.. test_spec:: VRTE_BT.FileLoggingSync_BT.test_file_logging_sync.TestFileLoggingSync
    :id: TS_BT_FILELOGGINGSYNCONSPECIFICSIZE
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_183621, SWS_AUTOSAR_LOGANDTRACE_EXT_181110, PUB_ARA_LOG_LOGGING, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON
    :satisfied_by: BT_TESTFILE_FILELOGGINGSYNCONSPECIFICSIZE
    :tags: test_interface, test_req_based, no_test_equi_class, no_test_boundary, no_test_fault_inj

Test Environment
----------------
    The Test environment is explained in more detail :ref:`here <fileloggingsync_common_test_env>`.

Test Design
-----------
    - This test verifies the file-logging strategy **sync on specific file size**.
    - DLT-daemon opens the log file and updates the log using `fwrite` function without file writing.
    - Once the total size by `fwrite` reaches the specific size, DLT-daemon reflects the log data to the file using `fflush` function.
    - This test hook function records the log for file writing with `loghook` binary.
    - Verification is conducted by comparing the expected update size and flushed size.
    - It is verified that the log-file is synced on a specific size (set in flatcfg)
    - Tests the interaction of :need:`SB_LOG-DLT-DAEMON` and ara-log.

Test Preparation
----------------
    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the LOG public APIs together with DLT-Daemon's behavior for different file-logging strategies.

Test Steps
----------
    - :need:`SB_LOG-DLT-DAEMON` writes to the file with the expected size for synced on specific file size.

Justification for unused test strategies
----------------------------------------
    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    3. The test does not introduce any faults as we are simply calling the LOG public APIs together with DLT-Daemon's behavior for different file-logging strategies. As such, we do not use fault injection test strategy.

Test Results
------------

.. test-file:: FileLoggingSyncOnSpecificSize_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_FILELOGGINGSYNCONSPECIFICSIZE
   :tags: BT
   :auto_suites:
   :auto_cases:


Test Specification
------------------

.. test_spec:: VRTE_BT.FileLoggingSync_BT.test_file_logging_sync.TestFileLoggingSync
    :id: TS_BT_FILELOGGINGDISCARDOLD
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_183621, SWS_AUTOSAR_LOGANDTRACE_EXT_181110, PUB_ARA_LOG_LOGGING, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON
    :satisfied_by: BT_TESTFILE_FILELOGGINGDISCARDOLD
    :tags: test_interface, test_req_based, no_test_equi_class, no_test_boundary, no_test_fault_inj

Test Environment
----------------
    The Test environment is explained in more detail :ref:`here <fileloggingsync_common_test_env>`.

Test Design
-----------
    - This test verifies the overwrite strategy: **discard old messages for synced on the specific file size**.
    - As already explained in other test cases, DLT-daemon will flush log messages to log file (.dlt files).
    - Each time flush is called, size change will be recorded together with a file name to be cross-checked later.
    - The test framework also checks if only new files exist after the overwriting.
    - It is verified that the log-file is synced on a specific size (set in flatcfg).
    - Discard-old strategy will be verified, together with the interaction between :need:`SB_LOG-DLT-DAEMON` and :need:`SB_LOG-FRAMEWORK-CORE`.

Test Preparation
----------------
    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the LOG public APIs together with DLT-Daemon's behavior for different file-logging strategies.

Test Steps
----------
    - Dlt-daemon writes to the file with the expected size for synced on specific file size.
    - When a log file is full, a new one will be created. Each of them is marked with an index.
    - When maximum logging capacity is reached, the oldest log file will be removed and a new log file will be created according to discard-old strategy.
    - Discard-old should also be reflected by a higher index in log file name.
    - After the test is finished, only newest log files remain.

Justification for unused test strategies
----------------------------------------
    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    3. The test does not introduce any faults as we are simply calling the LOG public APIs together with DLT-Daemon's behavior for different file-logging strategies. As such, we do not use fault injection test strategy.

Test Results
------------

.. test-file:: FileLoggingDiscardOld_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_FILELOGGINGDISCARDOLD
   :tags: BT
   :auto_suites:
   :auto_cases:


Test Specification
------------------

.. test_spec:: VRTE_BT.FileLoggingSync_BT.test_file_logging_sync.TestFileLoggingSync
    :id: TS_BT_FILELOGGINGDISCARDNEW
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_183621, SWS_AUTOSAR_LOGANDTRACE_EXT_181110, PUB_ARA_LOG_LOGGING, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON
    :satisfied_by: BT_TESTFILE_FILELOGGINGDISCARDNEW
    :tags: test_interface, test_req_based, no_test_equi_class, no_test_boundary, no_test_fault_inj

Test Environment
----------------
    The Test environment is explained in more detail :ref:`here <fileloggingsync_common_test_env>`.

Test Design
-----------
    - This test verifies the overwrite strategy: **discard new messages for sync on specific file size**.
    - As already explained in other test cases, DLT-daemon will flush log messages to log file (.dlt files).
    - Each time flush is called, size change will be recorded together with a file name to be cross-checked later.
    - The test framework also checks if only old files exist after the overwriting.
    - It is verified that the log-file is synced on a specific size (set in flatcfg).
    - Discard-new strategy will be verified, together with the interaction between :need:`SB_LOG-DLT-DAEMON` and ara-log.

Test Preparation
----------------
    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the LOG public APIs together with DLT-Daemon's behavior for different file-logging strategies.

Test Steps
----------
    - Dlt-daemon writes to the file with the expected size for sync on specific file size.
    - When a log file is full, a new one will be created. Each of them is marked with an index.
    - When maximum logging capacity is reached, any new message will be discarded, earlier created log files remain unchanged according to discard-new strategy.
    - This should be reflected by unchanged index in file names.
    - After the test is finished, only initial created log files are still present.

Justification for unused test strategies
----------------------------------------
    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    3. The test does not introduce any faults as we are simply calling the LOG public APIs together with DLT-Daemon's behavior for different file-logging strategies. As such, we do not use fault injection test strategy.

Test Results
------------

.. test-file:: FileLoggingDiscardNew_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_FILELOGGINGDISCARDNEW
   :tags: BT
   :auto_suites:
   :auto_cases:
