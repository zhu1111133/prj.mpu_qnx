080001_ExM_exec_client_header_mp_QT
=====================================

.. test_spec:: 080001_ExM_exec_client_header_mp_QT
   :id: TS_BT_Execution_client_header_mp
   :status: accepted
   :tests: SWS_EM_02000, SWS_EM_02001, SWS_EM_02030, SWS_EM_02002, SWS_EM_02003

    This test shall test the syntax of the methods from the execution_client.h file.

    **Selected Test Case Elicitation Methods**

       - Requirements-based Test Definition
    
    **Pre-conditions**

        **Configuration**

          - None

          **Business logic for applications**  

            Each requirement is tested by one or more tests, depending on the complexity of its syntax

                * Requirement SWS_EM_02000: Safety exception identifier and return type are tested.
                * Requirement SWS_EM_02001: It is tested if ExecutionClient is a class and is final.
                * Requirement SWS_EM_02030: Safety exception identifier is tested.
                * Requirement SWS_EM_02002: Safety exception identifier is tested.
                * Requirement SWS_EM_02003: It is tested if ExecutionState is enum class and the value of kRunning.

    **Test Case Design**

        The syntax, exception safety, and return type of the ExecutionClient class methods are tested using GTest and metaprogramming facilities.

    **Test Steps**


        1. Testing SWS_EM_02003: Check if the ReportExecutionState is a const method.

            **Expected Result:**

                * ReportExecutionState is a const method.

        2. Testing SWS_EM_02001: Check if the ExecutionClient is a class.

            **Expected Result:**

                * ExecutionClient is a class.

        3. Testing SWS_EM_02001: Check if the ExecutionClient class is a final class.

            **Expected Result:**

                * ExecutionClient is a final class.

        4. Testing SWS_EM_02002: Check if the ExecutionClient destructor has the Exception Safety identifier "noexcept".

            **Expected Result:**

                * ExecutionClient destructor has the Exception Safety identifier "noexcept".

        5. Testing SWS_EM_02030: Check if the ExecutionClient default constructor has Exception Safety identifier "noexcept".

            **Expected Result:**

                * ExecutionClient default constructor has Exception Safety identifier "noexcept".

        6. Testing SWS_EM_02003: Check if the ReportExecutionState method has the Exception Safety identifier "noexcept".

            **Expected Result:**

                * ReportExecutionState method has Exception Safety identifier "noexcept".

        7. Testing SWS_EM_02000: Check if the ExecutionState is a enum class.

            **Expected Result:**

                * ExecutionState is a enum class.

        8. Testing SWS_EM_02000: Check if kRunning is 0.

            **Expected Result:**

                * The value of kRunning is 0.

        9. Testing SWS_EM_02001: Check that the return type of ReportExecutionState method is "ara::core::Result<void>"

            **Expected Result:**

                * The return type of ReportExecutionState method is "ara::core::Result<void>".

        10. Print a success or error message

            **Expected Result:**

                * If one or more tests fail, it will display which of the tests failed, the returned result and the expected result.
                * If all tests pass, a success message will be displayed.
   
    **Post-conditions**
    
        - terminating any still running process related to this QT.


.. test-file:: 080001_ExM_exec_client_header_mp_QT_report.xml
    :file: _test_reports/_bt_reports/080001_ExM_exec_client_header_mp_QT_report.xml
    :id: BT_080001_exec_client_header_mp_QT
    :auto_suites:
    :auto_cases:   