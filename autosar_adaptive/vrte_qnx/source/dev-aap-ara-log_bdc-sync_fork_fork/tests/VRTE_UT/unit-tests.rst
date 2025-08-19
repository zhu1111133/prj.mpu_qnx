#############
SW Unit Tests
#############

************************
Unit-Test Specifications
************************

.. toctree::
   :maxdepth: 1

   consumerthread_UT/consumerthread_UT.rst
   fifo_error_domain_UT/fifo_error_domain_UT.rst
   fifo_transport_UT/fifo_transport_UT.rst
   initcallbacks_UT/initcallbacks_UT.rst
   internal_log_UT/internal_log_UT.rst
   log_channel_config_flatcfg_UT/log_channel_config_flatcfg_UT.rst
   log_channel_UT/log_channel_UT.rst
   log_config_default_UT/log_config_default_UT.rst
   log_config_flatcfg_UT/log_config_flatcfg_UT.rst
   log_factory_UT/log_factory_UT.rst
   logchannel_config_default_UT/logchannel_config_default_UT.rst
   logger_UT/logger_UT.rst
   logging_UT/logging_UT.rst
   loglevel_change_handler_UT/loglevel_change_handler_UT.rst
   logmanager_UT/logmanager_UT.rst
   logmanagerbase_Ext_UT/logmanagerbase_Ext_UT.rst
   logmanagerbase_UT/logmanagerbase_UT.rst
   logmessage_UT/logmessage_UT.rst
   logmessagedata_UT/logmessagedata_UT.rst
   logmocks_UT/logmocks_UT.rst
   logsemaphore_UT/logsemaphore_UT.rst
   logstate_change_handler_UT/logstate_change_handler_UT.rst
   logstream_UT/logstream_UT.rst
   logstreamimpl_UT/logstreamimpl_UT.rst
   message_dispatcher_UT/message_dispatcher_UT.rst
   receiver_thread_UT/receiver_thread_UT.rst
   remotesink_UT/remotesink_UT.rst
   ringbuffer_Ext_UT/ringbuffer_Ext_UT.rst
   ringbuffer_UT/ringbuffer_UT.rst
   streamsink_UT/streamsink_UT.rst
   sync_UT/sync_UT.rst
   system_calls_UT/system_calls_UT.rst
   utility_UT/utility_UT.rst
   versioninfo_UT/versioninfo_UT.rst


*****************
Unit-Test Results
*****************

Code Coverage
=============

- `Code Coverage Reports <../../_codecoverage_reports/index.html>`_

.. note::
   By default, the code coverage report is running with code coverage annotation/justification support enabled.
   In order to get the code coverage without annotations, the CMake option ``UT_COVERAGE_ANNOTATION`` can be disabled.

Statistics
==========

- **Test suites:** :need_count:`'UT' in tags and type == 'testsuite'`
- **Test cases:** :need_count:`'UT' in tags and type == 'testcase'`
- **Failed test cases:** :need_count:`'UT' in tags and 'failure' == result and type == 'testcase'`
- **Skipped test cases:** :need_count:`'UT' in tags and 'skipped' == result and type == 'testcase'`

Test Specifications
===================

.. needtable::
   :filter: "UT" in tags
   :types: testfile
   :style: table
   :columns: id;title

Test Cases
==========

.. needtable::
   :filter: "UT" in tags
   :types: testcase
   :style: table
   :columns: result;id;title
   :style_row: needs_[[copy("result")]]
