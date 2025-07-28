080003_ExM_state_client_header_mp_QT
=====================================

.. test_spec:: 080003_ExM_state_client_header_mp_QT
   :id: TS_BT_State_client_header_mp
   :status: accepted
   :tests: SWS_EM_02542

    This test shall verify the return type, the presence of the "noexcept" specifier and the correct returned result of the GetExecutionError function.

    **Selected Test Case Elicitation Methods**

       - Requirements-based Test Definition
    
    **Pre-conditions**

        **Configuration**

          - None

        **Business logic**

            Each requirement is tested by one or more tests, depending on the complexity of its syntax.

                * Requirement SWS_EM_02542: The return type, the presence of the "noexcept" specifier and the returned result of the GetExecutionError function are verified to be the desired ones.


    **Test Case Design**

        These requirements are tested using the GTest facilities.


    **Test Steps**


        1. Testing SWS_EM_02542: Verifying the presence of the "noexcept" specifier.

            **Expected Result:**

                * The "noexcept" specifier precedes the GetExecutionError function.

        2. Testing SWS_EM_02542: Verifying the return type of the GetExecutionError function.

            **Expected Result:**

                * The return type of the GetExecutionError function is "ara::core::Result< ara::exec::ExecutionErrorEvent >".

        3. Testing SWS_EM_02542: Verifying that the GetExecutionError function returns kFailed when the given function group is not in an Undefined Function Group State.

            **Expected Result:**

                * The returned result of the GetExecutionError function is kFailed.
                
    **Post-conditions**

        - terminating any still running process related to this QT.

.. test-file:: 080003_ExM_state_client_header_mp_QT_report.xml
    :file: _test_reports/_bt_reports/080003_ExM_state_client_header_mp_QT_report.xml
    :id: BT_080003_state_client_header_mp_QT
    :auto_suites:
    :auto_cases:                   