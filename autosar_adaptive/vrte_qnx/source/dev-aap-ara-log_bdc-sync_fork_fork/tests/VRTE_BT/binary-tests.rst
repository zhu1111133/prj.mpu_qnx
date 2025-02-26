###############
SW Binary Tests
###############

**************************
Binary-Test Specifications
**************************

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
   Injection_BT/Injection_OSAdapters_BT_spec.rst
   InjectionMulSinkDiffLvl_BT/InjectionMulSinkDiffLvl_BT_spec.rst
   IPCPerformance_BT/IPCPerformance_BT.rst
   LibQueueSize_BT/LibQueueSize_BT_spec.rst
   Logger_BT/Logger_BT_spec.rst
   LoggingWithDefaultConfig_BT/LoggingWithDefaultConfig_BT.rst
   LoggingWithMultipleSinks_BT/LoggingWithMultipleSinks_BT.rst
   LoggingWithMultipleSinks_BT/LoggingWithoutDltContext_BT.rst
   LogState_BT/LogState_BT_spec.rst
   LogStream_BT/LogStream_BT_spec.rst
   NoCTXCfg_BT/NoCTXCfg_BT_spec.rst
   ProcessTermination_BT/ProcessTermination_BT_spec.rst
   Public_Interface_BT/Public_Interface_BT_spec.rst
   ReadConfigWithCreateLogger_BT/ReadConfigWithCreateLogger_BT_spec.rst
   RemoteSink_BT/RemoteSink_BT_spec.rst
   RemoteSinkCustomIPC_BT/RemoteSinkCustomIPC_BT_spec.rst
   StringTypes_BT/StringTypes_BT_spec.rst
   Sync_BT/Sync_BT_spec.rst
   SystemLogger_BT/SystemLogger_BT_spec.rst


*******************
Binary-Test Results
*******************

Test Execution Log
==================

.. literalinclude:: ../../_test_reports/_bt_reports/pytest_execution_report.xml
   :language: none

Statistics
==========

- **Test suites:** :need_count:`'BT' in tags and type == 'testsuite'`
- **Test cases:** :need_count:`'BT' in tags and type == 'testcase'`
- **Failed test cases:** :need_count:`'BT' in tags and 'failure' == result and type == 'testcase'`
- **Skipped test cases:** :need_count:`'BT' in tags and 'skipped' == result and type == 'testcase'`

Test Specifications
===================

.. needtable::
   :filter: "BT" in tags
   :types: testfile
   :style: table
   :columns: id;title

Test Cases
==========

.. needtable::
   :filter: "BT" in tags
   :types: testcase
   :style: table
   :columns: result;id;title
   :style_row: needs_[[copy("result")]]
