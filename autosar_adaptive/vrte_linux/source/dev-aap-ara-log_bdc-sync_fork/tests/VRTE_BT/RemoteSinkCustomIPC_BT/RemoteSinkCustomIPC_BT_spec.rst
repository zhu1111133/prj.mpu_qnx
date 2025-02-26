RemoteSink custom IPC Tests
===========================

.. test_spec:: VRTE_BT.RemoteSinkCustomIPC_BT.test_remote_sink
    :id: TS_BINARY_REMOTESINKCUSTOMIPC
    :status: accepted
    :tests: SWS_AUTOSAR_LOGANDTRACE_EXT_10005,  SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_LOG_LOGGING_INTERFACE_R21-11

    **Test Scope**

    | The log messages sent to the dlt daemon via RemoteSink must be reflected at the dlt receive side.
    | Tests the Safe IPC interaction of rb-dltd and ara-log with custome IPC Path

    **Test Design**
    | The application is configured with Remote sink is executed with dlt-daemon
    | running in the background. The application send N number of logs. Pytest framework
    | with DltReceive is used to receive the logs. Custome IPC Path is set for dlt-daemon
    | per parameter and enviroment variable for log library. For dlt-daemon, IPC path is
    | given directly through running parameter. For application, IPC path is given through
    | enviroment variable.

    **Expected Result**

    | The application should execute successfully, without any errors reported.
    | DltReceive should receive the logs which are sent by the application to DltDaemon.
    | The regular expression comparison against the set of regex patterns mentioned
    | in the test_remote_sink.py file must succeed, after being captured on console.
