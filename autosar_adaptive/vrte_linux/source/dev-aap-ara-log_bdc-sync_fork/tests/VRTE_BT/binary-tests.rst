Binary Tests
============

.. toctree::
   :maxdepth: 1

   ArgumentWrapperType_BT/ArgumentWrapperType_BT_spec.rst
   Concurrency_BT/Concurrency_BT_spec.rst
   Conversion_BT/Conversion_BT_spec.rst
   CreateLogger_BT/CreateLogger_BT_spec.rst
   CustomTypes_BT/CustomTypes_BT_spec.rst
   FileLogging_BT/FileLogging_BT_spec.rst
   FileLoggingSync_BT/FileLoggingSync_BT_spec.rst
   Flush_BT/Flush_BT_spec.rst
   Injection_BT/Injection_BT_spec.rst
   InjectionMulSinkDiffLvl_BT/InjectionMulSinkDiffLvl_BT_spec.rst
   IPCPerformance_BT/IPCPerformance_BT.rst
   LibQueueSize_BT/LibQueueSize_BT_spec.rst
   Logger_BT/Logger_BT_spec.rst
   LoggingWithDefaultConfig_BT/LoggingWithDefaultConfig_BT.rst
   LoggingWithMultipleSinks_BT/LoggingWithMultipleSinks_BT.rst
   LoggingWithMultipleSinks_BT/LoggingWithoutDltContext_BT.rst
   LogState_BT/LogState_BT_spec.rst
   LogStream_BT/LogStream_BT_spec.rst
   Public_Interface_BT/Public_Interface_BT_spec.rst
   ReadConfigWithCreateLogger_BT/ReadConfigWithCreateLogger_BT_spec.rst
   RemoteSink_BT/RemoteSink_BT_spec.rst
   RemoteSinkCustomIPC_BT/RemoteSinkCustomIPC_BT_spec.rst
   StringTypes_BT/StringTypes_BT_spec.rst
   Sync_BT/Sync_BT_spec.rst

Test Results
************

.. test-file:: ArgumentWrapperType_BT
   :file: _test_reports/_bt_reports/ArgumentWrapperType_BT_report.xml
   :id: BT_ARGUMENTWRAPPERTYPE_RESULTS
   :auto_suites:
   :auto_cases:
   :tags: BT

.. test-file:: Concurrency_BT
   :id: BT_TC_CONCURRENCY
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_CONCURRENCY

.. test-file:: Conversion_BT
   :id: BT_TC_CONVERSION
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_CONVERSION

.. test-file:: CreateLogger with FIFO
   :id: BT_TC_CREATELOGGER_FIFO
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_CREATELOGGER

.. test-file:: CreateLogger without FIFO
   :id: BT_TC_CREATELOGGER_WO_FIFO
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_CREATELOGGER

.. test-file:: CustomTypes_BT
   :id: BT_TC_CUSTOMTYPES
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_CUSTOMTYPES

.. test-file:: FileLoggingAllWithCtx_BT
   :id: BT_TC_FILELOGGINGALLWITHCTX
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE

.. test-file:: FileLoggingAllNoCtx_BT
   :id: BT_TC_FILELOGGINGALLNOCTX
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE

.. test-file:: FileLoggingConsoleFileWithCtx_BT
   :id: BT_TC_FILELOGGINGCONSOLEFILEWITHCTX
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE

.. test-file:: FileLoggingConsoleFileNoCtx_BT
   :id: BT_TC_FILELOGGINGCONSOLEFILENOCTX
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE

.. test-file:: FileLoggingRemoteFileWithCtx_BT
   :id: BT_TC_FILELOGGINGREMOTEFILEWITHCTX
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE

.. test-file:: FileLoggingRemoteFileNoCtx_BT
   :id: BT_TC_FILELOGGINGREMOTEFILENOCTX
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE

.. test-file:: FileLoggingFileOnlyWithCtx_BT
   :id: BT_TC_FILELOGGINGFILEONLYWITHCTX
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE

.. test-file:: FileLoggingFileOnlyNoCtx_BT
   :id: BT_TC_FILELOGGINGFILEONLYNOCTX
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE

.. test-file:: FileLoggingAllWithDiffLogLevels_BT
   :id: BT_TC_FILELOGGINGALLWITHDIFFLOGLEVELS
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE

.. test-file:: FileLoggingSyncOnDaemonExit_BT
   :id: BT_TC_FILELOGGINGSYNCONDAEMONEXIT
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE

.. test-file:: FileLoggingSyncOnFileSize_BT
   :id: BT_TC_FILELOGGINGSYNCONFILESIZE
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_FILELOGGINGSYNCONFILESIZE

.. test-file:: FileLoggingSyncOnMsg_BT
   :id: BT_TC_FILELOGGINGSYNCONMSG
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_FILELOGGINGSYNCONMSG

.. test-file:: FileLoggingSyncOnSpecificSize_BT
   :id: BT_TC_FILELOGGINGSYNCONSPECIFICSIZE
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_FILELOGGINGSYNCONSPECIFICSIZE

.. test-file:: FileLoggingDiscardOld_BT
   :id: BT_TC_FILELOGGINGDISCARDOLD
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_FILELOGGINGDISCARDOLD

.. test-file:: FileLoggingDiscardNew_BT
   :id: BT_TC_FILELOGGINGDISCARDNEW
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_FILELOGGINGDISCARDNEW

.. test-file:: Flush_BT
   :id: BT_TC_FLUSH
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_FLUSH

.. test-file:: Injection_BT
   :id: BT_TC_INJECTION
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_INJECTION

.. test-file:: InjectionMulSinkDiffLvl_BT
   :id: BT_TC_INJECTIONMULSINKDIFFLVL
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_INJECTIONMULSINKDIFFLVL

.. test-file:: IPCPerformance_BT
   :id: BT_TC_IPCPERFORMANCE
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_IPCPERFORMANCE

.. test-file:: LibQueueSize_Large_BT
   :id: BT_TC_LIBQUEUESIZE_LARGE
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_LIBQUEUESIZE_LARGE

.. test-file:: LibQueueSize_Small_BT
   :id: BT_TC_LIBQUEUESIZE_SMALL
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_LIBQUEUESIZE_SMALL

.. test-file:: Logger_BT
   :file: _test_reports/_bt_reports/Logger_BT_report.xml
   :id: BT_LOGGER_RESULTS
   :auto_suites:
   :auto_cases:
   :tags: BT

.. test-file:: LoggingWithDefaultConfig_BT
   :id: BT_TC_LOGGINGWITHDEFAULTCONFIG
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_LOGGINGWITHDEFAULTCONFIG

.. test-file:: LoggingWithMultipleSinks_BT
   :id: BT_TC_LOGGINGWITHMULTIPLESINKS
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_LOGGINGWITHMULTIPLESINKS

.. test-file:: LoggingWithoutDltContext_BT
   :id: BT_TC_LOGGINGWITHOUTDLTCONTEXT
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_LOGGINGWITHOUTDLTCONTEXT

.. test-file:: LogState_BT
   :id: BT_TC_LOGSTATE
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_LOGSTATE

.. test-file:: LogStream_BT
   :id: BT_TC_LOGSTREAM
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_LOGSTREAM

.. test-file:: Public_Interface_BT
   :id: BT_TC_PUBLIC_INTERFACE
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_PUBLIC_INTERFACE

.. test-file:: ReadConfigWithCreateLogger_BT
   :id: BT_TC_READCONFIGWITHCREATELOGGER
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_READCONFIGWITHCREATELOGGER

.. test-file:: RemoteSink_BT
   :id: BT_TC_REMOTESINK
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_REMOTESINK

.. test-file:: RemoteSinkCustomIPC_BT
   :id: BT_TC_REMOTESINKCUSTOMIPC
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: TRUE
   :links: TS_BINARY_REMOTESINKCUSTOMIPC

.. test-file:: StringTypes_BT
   :id: BT_TC_STRINGTYPES
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_STRINGTYPES

.. test-file:: Sync_Console_BT
   :id: BT_TC_SYNC_CONSOLE
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_SYNC_CONSOLE

.. test-file:: Sync_Network_BT
   :id: BT_TC_SYNC_NETWORK
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_SYNC_NETWORK

.. test-file:: Sync_Order_BT
   :id: BT_TC_SYNC_ORDER
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT
   :collapse: FALSE
   :links: TS_BINARY_SYNC_ORDER
