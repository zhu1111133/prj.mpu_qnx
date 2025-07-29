FileLogging Tests For Sync Behavior
===================================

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

     VRTE_BT.FileLoggingSync_BT.test_file_logging_sync.TestFileLoggingSync

   () log_file
   package "dlt-daemon" {
    [rb-dltd(dlt-daemon)] - [loghook] : uses(hook specific function)
    [loghook] - [libc.so] : uses
    [libc.so] --> log_file : write
   }

.. test_spec:: VRTE_BT.FileLoggingSync_BT.test_file_logging_sync.TestFileLoggingSync
     :id: TS_BINARY_FILELOGGINGSYNCONDAEMONEXIT
     :status: accepted
     :tests: PUB_LOG_LOGGING_INTERFACE_R21-11, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON

     **Test Design**

     This test verifies the update size for synced on the daemon exit.
     DLT Daemon opens the log file. Then dlt-daemon updates the log using `fwrite` function without file writing.
     Before the dlt-daemon exit, it reflects the log data to the file using `fflush` function.
     This test hook function records the log for file writing with `loghook` binary.
     Verification is conducted by comparing the expected update size and flushed size.

     **Test Scope**

     It is verified that the log-file is synced on daemon exit.
     Tests the interaction of rb-dltd and ara-log.

     **Expected Result**

     Dlt-daemon writes the file by the correct size for sync on daemon exit.

.. test_spec:: VRTE_BT.FileLoggingSync_BT.test_file_logging_sync.TestFileLoggingSync
     :id: TS_BINARY_FILELOGGINGSYNCONFILESIZE
     :status: accepted
     :tests: PUB_LOG_LOGGING_INTERFACE_R21-11, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON

     **Test Design**

     Cmake testing suite is used.

     **Test Scope**

     It is verified that the log-file is synced on a specific file size.
     Tests the interaction of rb-dltd and ara-log.

     **Expected Result**

     Test pass successfully, without any errors reported.

.. test_spec:: VRTE_BT.FileLoggingSync_BT.test_file_logging_sync.TestFileLoggingSync
     :id: TS_BINARY_FILELOGGINGSYNCONMSG
     :status: accepted
     :tests: PUB_LOG_LOGGING_INTERFACE_R21-11, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON

     **Test Design**

     This test verifies update size for synced on message.
     Dlt-damon open the log file. Then dlt-daemon write the log to file on each message.
     This test hook functions and record the log for file writing with loghook binaly.
     Verification is conducted by comparing expected update size and flushed size.

     **Test Scope**

     It is verified that the log-file is synced on every message by default.
     Tests the interaction of rb-dltd and ara-log.

     **Expected Result**

     Dlt-daemon writes to the file with the expected size for sync on every message.

.. test_spec:: VRTE_BT.FileLoggingSync_BT.test_file_logging_sync.TestFileLoggingSync
     :id: TS_BINARY_FILELOGGINGSYNCONSPECIFICSIZE
     :status: accepted
     :tests: PUB_LOG_LOGGING_INTERFACE_R21-11, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON

     **Test Design**

     This test verifies the update size for synced on the specific file size.
     DLT-daemon opens the log file. Then dlt-daemon updates the log using `fwrite` function without file writing.
     Once the total size by `fwrite` reaches the specific size, DLT-daemon reflects the log data to the file using `fflush` function.
     This test hook function records the log for file writing with `loghook` binary.
     Verification is conducted by comparing the expected update size and flushed size.

     **Test Scope**

     It is verified that the log-file is synced on a specific size (set in flatcfg)
     Tests the interaction of rb-dltd and ara-log.

     **Expected Result**

     Dlt-daemon writes to the file with the expected size for synced on specific file size.

.. test_spec:: VRTE_BT.FileLoggingSync_BT.test_file_logging_sync.TestFileLoggingSync
     :id: TS_BINARY_FILELOGGINGDISCARDOLD
     :status: accepted
     :tests: PUB_LOG_LOGGING_INTERFACE_R21-11, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON

     **Test Design**

     This test verifies the overwrite strategy: discard old messages for synced on the specific file size.
     As already explained in other test cases, DLT-daemon will flush log messages to log file (.dlt files).
     Each time flush is called, size change will be recorded together with a file name to be cross-checked
     later. The test framework also checks if only new files exist after the overwriting.


     **Test Scope**

     It is verified that the log-file is synced on a specific size (set in flatcfg). Discard-old strategy
     will be verified. The interaction of rb-dltd and ara-log is tested.

     **Expected Result**

     Dlt-daemon writes to the file with the expected size for synced on specific file size. When a log file
     is full, a new one will be created. Each of them is marked with an index. When maximum logging capacity is
     reached, the oldest log file will be removed and a new log file will be created according to discard-old strategy.
     Discard-old should also be reflected by a higher index in log file name. After the test is finished, only newest
     log files remains.

.. test_spec:: VRTE_BT.FileLoggingSync_BT.test_file_logging_sync.TestFileLoggingSync
     :id: TS_BINARY_FILELOGGINGDISCARDNEW
     :status: accepted
     :tests: PUB_LOG_LOGGING_INTERFACE_R21-11, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON

     **Test Design**

     This test verifies the overwrite strategy: discard new messages for synced on the specific file size.
     As already explained in other test cases, DLT-daemon will flush log messages to log file (.dlt files).
     Each time flush is called, size change will be recorded together with a file name to be cross-checked
     later. The test framework also checks if only old files exist after the overwriting.


     **Test Scope**

     It is verified that the log-file is synced on a specific size (set in flatcfg). Discard-new strategy
     will be verified. The interaction of rb-dltd and ara-log is tested.

     **Expected Result**

     Dlt-daemon writes to the file with the expected size for synced on specific file size. When a log file
     is full, a new one will be created. Each of them is marked with an index. When maximum logging capacity is
     reached, any new message will be discarded, earlier created log files remain unchanged according to
     discard-new strategy. This should be reflected by unchanged index in file names. After the test is finished,
     only initial created log files present.
