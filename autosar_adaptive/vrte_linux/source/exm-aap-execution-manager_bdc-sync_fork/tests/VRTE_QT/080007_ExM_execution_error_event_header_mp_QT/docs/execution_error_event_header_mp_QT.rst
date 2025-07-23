080007_ExM_execution_error_event_header_mp_QT
===============================================

.. test_spec:: 080007_ExM_execution_error_event_header_mp_QT
   :id: TS_BT_Execution_error_event_header_QT
   :status: accepted
   :tests: SWS_EM_02541, SWS_EM_02544, SWS_EM_02545, SWS_EM_02546

    This shall test the syntax and type of method from the EXM_execution_error_event header.


    **Selected Test Case Elicitation Methods**

       - Requirements-based Test Definition
    

    **Pre-conditions**

        **Configuration**

          - None

        **Business logic**

            Each requirement is tested by one or more tests, depending on the complexity of its syntax
                
                * Requirement SWS_EM_02541: is Testing if ExecutionError type is derived from another type.
                * Requirement SWS_EM_02544: Is testing if ExecutionErrorEvent is a struct and final.
                * Requirement SWS_EM_02545: is testing the executionError variable type.
                * Requirement SWS_EM_02546: is testing the functionGroup variable type.


    **Test Case Design**

        The syntax and type of the ExecutionErrorEvent are tested using metaprogramming.


    **Test Steps**


        1. Testing SWS_EM_02541: Check if ExecutionError is derived from std::uint32_t

            **Expected Result:**

                * ExecutionError is derived from std::uint32_t

        2. Testing SWS_EM_02544: Check if the ExecutionErrorEvent is a struct. 

            **Expected Result:**

                * ExecutionErrorEvent is a struct.

        3. Testing SWS_EM_02544: Check if the ExecutionErrorEvent is a final struct.
        
            **Expected Result:**

                * ExecutionErrorEvent is a final struct.

        4. Testing SWS_EM_02545: Check if the executionError variable is an ExecutionError type.
        
            **Expected Result:**

                * executionError type is ExecutionError.

        5. Testing SWS_EM_02546: Check if the functionGroup variable is a FunctionGroup type.

            **Expected Result:**
        
                * functionGroup type is a FunctionGroup


        6. Print a success or error message
        
            **Expected Result:**

                * If one or more tests fail, it will display which of the tests failed, the returned result and the expected result.
                * If all tests pass, a success message will be displayed.


    **Post-conditions**
        - terminating any still running process related to this QT.


.. test-file:: 080007_ExM_execution_error_event_header_mp_QT_report.xml
    :file: _test_reports/_bt_reports/080007_ExM_execution_error_event_header_mp_QT_report.xml
    :id: BT_080007_execution_error_event_header_mp_QT
    :auto_suites:
    :auto_cases: 