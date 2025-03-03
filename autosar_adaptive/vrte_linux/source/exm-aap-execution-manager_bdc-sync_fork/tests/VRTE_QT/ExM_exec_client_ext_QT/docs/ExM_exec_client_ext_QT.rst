ExM_exec_client_ext_QT
=================================================

.. test_spec:: ExM_exec_client_ext_QT
   :id: TS_QT_EXM_EXEC_CLIENT_EXT
   :status: accepted
   :tests: SWS_EM_EXT_192442, SWS_EM_EXT_192443, SWS_EM_EXT_192441

    This test verifies if the ExecutionClientExt class provides the required information

    **Test Case Design**

    The following configuration settings shall be tested:

        * Process Identifier
        * LogTraceDefaultLogLevel
        * LogTraceFilePath
        * LogTraceFileSize
        * LogTraceLogMode
        * LogTraceProcessDescription
        * LogTraceProcessId
        * ExecutableVersion

    The environment is configured with 2 processes, which are assigned to the Machine Startup State:

        * process_test_app_A: None of the above parameters except Process Identifier is set
        * process_test_app_B: All of the above parameters is set

    Both processes shall verify that the parameters can be read as expected.

   **Test Steps**

        The Execution Manager Daemon shall read the given configuration with process_test_app_A and process_test_app_B and set up the environment accordingly.

        **Expected Result:**

            * Successful configuration setup with no errors
            * Execute process_test_app_A and check for the correctness of the returned values of the ExecutionClientExt API. The process shall exit afterwards.

        **Expected Result:**

            * As there is no preset value of parameters(except Process id = process_a) for process_test_app_A, ExecutionClientExt should return default values.

            * So expected result is:

                * GetProcessIdentifier() “process_a”
                * GetlogTraceDefaultLoglevel() “”
                * GetLogTraceFilePath() “”
                * GetLogTraceFileSize() “”
                * GetLogTraceLogMode() “”
                * GetLogTraceProcessDesc() “”
                * GetlogTraceProcessId() “”
                * GetExecutableVersion() “”

            * Execute process_test_app_B and check for the correctness of the returned values of the ExecutionClientExt API. The process shall exit afterwards.

        **Expected Result:**

            * ExecutionClientExt returns all preset values of different parameters for process_test_app_B as;

                * GetProcessIdentifier() “process_b”
                * GetlogTraceDefaultLoglevel() “verbose”
                * GetLogTraceFilePath() “logFilePathB.log”
                * GetLogTraceFileSize() 123456
                * GetLogTraceLogMode() “console”
                * GetLogTraceProcessDesc() “Test Process B”
                * GetlogTraceProcessId() “PRCB”
                * GetExecutableVersion() 14.32.266.23253



