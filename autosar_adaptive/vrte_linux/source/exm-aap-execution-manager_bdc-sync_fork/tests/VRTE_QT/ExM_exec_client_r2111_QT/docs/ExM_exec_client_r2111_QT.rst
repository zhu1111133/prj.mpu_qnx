ExM_exec_client_r2111_QT
=================================================

.. test_spec:: ExM_exec_client_r2111_QT
   :id: TS_QT_EXM_EXEC_CLIENT_R2111
   :status: accepted
   :tests: SWS_EM_02001, SWS_EM_02030, SWS_EM_02000, SWS_EM_02002, SWS_EM_02289, SWS_EM_02283, SWS_EM_02286, SWS_EM_02287, SWS_EM_02003, SWS_EM_02281, SWS_EM_02290, SWS_EM_02291, SWS_EM_02282, SWS_EM_02284, SWS_EM_02292, SWS_EM_02288

    This test is used to check that the interface (execution client) between the application and the execution management is implemented correctly and fulfills the standard defined by AUTOSAR. This test is used to check the execution client interface of two different AUTOSAR specifications in one test: R1810 as well as R2111.
    Rejected: SWS_EM_EXT_208487
    
    **Test Case Design**

    This test is used to check that the interface (execution client) between the application and the execution management is implemented correctly and fulfills the standard defined by AUTOSAR. To test this, an application will use try to use the interface and checks that the following elements adhere to the AUTOSAR specification:

        * The header file which is to be included
        * The ExecutionClient interface
        * The enumerations ExecutionReturnType and ExecutionState

   **Test Steps**

        1. Use the “ExecutionClient::ReportExecutionState” interface to report “ExecutionState::kRunning” for reporting process.

        **Expected Result:**

            * The interface shall return the value “ExecutionReturnType::kSuccess”

        2. Use the “ExecutionClient::ReportExecutionState” interface to report “ExecutionState::kRunning” for non reporting process.

        **Expected Result:**

            * The interface shall return the value “ExecutionReturnType::kCommunicationError"

        3. Check the enum value of “ExecutionState::kRunning”

        **Expected Result:**

            * The value shall be equal to 0

        4. Check the enum value of “ExecutionReturnType::kSuccess”

        **Expected Result:**

            * The value shall be equal to 0

        5. Check the enum value of “ExecutionReturnType::kGeneralError”

        **Expected Result:**

            * The value shall be equal to 1

