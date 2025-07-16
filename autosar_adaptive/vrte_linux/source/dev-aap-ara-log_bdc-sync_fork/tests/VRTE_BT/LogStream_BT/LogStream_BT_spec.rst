LogStream Tests
===============

.. test_spec:: VRTE_BT.LogStream_BT.test_logstream
     :id: TS_BINARY_LOGSTREAM
     :status: accepted
     :tests: SWS_LOG_00040, SWS_LOG_00041, SWS_LOG_00042, SWS_LOG_00043, SWS_LOG_00044, SWS_LOG_00045,
             SWS_LOG_00046, SWS_LOG_00047, SWS_LOG_00048, SWS_LOG_00053, SWS_LOG_00054, SWS_LOG_00055,
             SWS_LOG_00056, SWS_LOG_00057, SWS_LOG_00058, SWS_LOG_00059, SWS_LOG_00060, SWS_LOG_00049,
             SWS_LOG_00050, SWS_LOG_00051, SWS_LOG_00062, SWS_LOG_00021, SWS_LOG_00124, SWS_LOG_00063,
             SWS_LOG_00018, SWS_LOG_00019, SWS_LOG_00015, SWS_LOG_00120, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF,
             PUB_LOG_LOGGING_INTERFACE_R21-11, PUB_LOG_LOGSTREAM_INTERFACE_R21-11

     **Test Design**

     Pytest framework, with usage of the CreateLogger to output a value of the specified type to the log-stream.

     **Test Scope**

     Built-in operators for natively supported types, conversion types, user defined types, LogLevel and error code type.

     **Expected Result**

     All test-cases must pass successfully, without any errors reported.
