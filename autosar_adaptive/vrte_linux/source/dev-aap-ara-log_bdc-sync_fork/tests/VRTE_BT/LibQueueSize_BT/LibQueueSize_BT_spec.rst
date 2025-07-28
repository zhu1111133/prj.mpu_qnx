LibQueueSize Tests
==================

.. test_spec:: VRTE_BT.LibQueueSize_BT.test_lib_queue_size
     :id: TS_BINARY_LIBQUEUESIZE_LARGE
     :status: accepted
     :tests: SWS_LOG_00001, SWS_LOG_00095, SWS_AUTOSAR_LOGANDTRACE_EXT_10004,  SB_LOG-FRAMEWORK-CORE

     **Test Design**

     Invoke CreateLogger() before ara::core::Initialize() and send log messages.
     After ring buffer size is changed during initialization, verify actual
     log messages dequeued.
     Send log messages afterwards and verify actual log messages dequeued.
     Since Resize() is not wired in yet, the call is directly invoked from
     LogManager.

     **Test Scope**

     Ring buffer size can be configured in libQueueSize ecucfg SDG parameter.
     Ring buffer itself is initialized with default maximum elements if
     ara-log interface is invoked (e.g. CreateLogger()) before
     ara::core::Initialize(). When ara::core::Initialize() is invoked from
     Adaptive application, libQueueSize is read and the ring buffer is
     resized.

     **Expected Result**

     All test-cases must pass successfully, without any errors reported.

.. test_spec:: VRTE_BT.LibQueueSize_BT.test_lib_queue_size
     :id: TS_BINARY_LIBQUEUESIZE_SMALL
     :status: accepted
     :tests: SWS_LOG_00001, SWS_LOG_00095, SWS_AUTOSAR_LOGANDTRACE_EXT_10004, SB_LOG-FRAMEWORK-CORE

     **Test Design**

     Invoke CreateLogger() before ara::core::Initialize() and send log messages.
     After ring buffer size is changed during initialization, verify actual
     log messages dequeued.
     Send log messages afterwards and verify actual log messages dequeued.
     Since Resize() is not wired in yet, the call is directly invoked from
     LogManager.

     **Test Scope**

     Ring buffer size can be configured in libQueueSize ecucfg SDG parameter.
     Ring buffer itself is initialized with default maximum elements if
     ara-log interface is invoked (e.g. CreateLogger()) before
     ara::core::Initialize(). When ara::core::Initialize() is invoked from
     Adaptive application, libQueueSize is read and the ring buffer is
     resized.

     **Expected Result**

     All test-cases must pass successfully, without any errors reported.
