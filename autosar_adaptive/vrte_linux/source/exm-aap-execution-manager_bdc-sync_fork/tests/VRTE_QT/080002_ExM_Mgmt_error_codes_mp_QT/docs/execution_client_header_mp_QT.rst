080002_ExM_Mgmt_error_codes_mp_QT
=====================================

.. test_spec:: 080002_ExM_Mgmt_error_codes_mp_QT
   :id: TS_BT_Execution_client_mgmt_error_codes
   :status: accepted
   :tests: SWS_EM_02281

    This test shall test the values of the different error types contained in the ExecErrc enum class.

    **Selected Test Case Elicitation Methods**

       - Requirements-based Test Definition
    
    **Pre-conditions**

        **Configuration**

          - None

        **Business logic**

            Each requirement is tested by one or more tests, depending on the complexity of its syntax.
            
                * Requirement SWS_EM_02281: The values of all error types contained in the ExecErrc enum class are verified individually to be the desired ones.


    **Test Case Design**

        The values of these error types are tested using the GTest facilities.



    **Test Steps**


        1. Testing SWS_EM_02281: Verifying the values of all the error types contained in the ExecErrc enum class

            **Expected Result:**

                * The value of kGeneralError is 1 

                * The value of kInvalidArguments is 2 

                * The value of kCommunicationError is 3 

                * The value of kMetaModelError is 4 

                * The value of kCancelled is 5 

                * The value of kFailed is 6

                * The value of kFailedUnexpectedTerminationOnExit is 7
                
                * The value of kFailedUnexpectedTerminationOnEnter is 8

                * The value of kInvalidTransition is 9 

                * The value of kAlreadyInState is 10 

                * The value of kInTransitionToSameState is 11 

                * The value of kNoTimeStamp is 12 

                * The value of kCycleOverrun is 13

    **Post-conditions**

        - terminating any still running process related to this QT.


.. test-file:: 080002_ExM_Mgmt_error_codes_mp_QT_report.xml
    :file: _test_reports/_bt_reports/080002_ExM_Mgmt_error_codes_mp_QT_report.xml
    :id: BT_080002_Mgmt_error_codes_mp_QT
    :auto_suites:
    :auto_cases:           