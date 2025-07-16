080007_ExM_execution_error_event_header_mp_QT
===============================================

.. test_spec:: 080007_ExM_execution_error_event_header_mp_QT
   :id: TS_BT_Execution_error_event_header_QT
   :status: accepted
   :tests: SWS_EM_02541, SWS_EM_02544, SWS_EM_02545, SWS_EM_02546
   :tags: test_req_based

    This shall test the syntax and type of method from the EXM_execution_error_event header.


    **Test Environment**
        The script `bt_setup.py` is used to build the binary tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `bt_run.py` to handle test execution.
        The build artifacts are the test executables and various dynamic and static libraries and generated files from ARXML.
        The target image for the Binary tests downloads the required libraries from the conan packages.

    **Test Preparation**
        The Binary Tests are run via the script `bt_run.py`. The tests are built and copied over to the QEMU machine.
        Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
        The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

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
    :file: _bt/_test_reports/bt_logs/080007_ExM_execution_error_event_header_mp_QT_report.xml
    :id: BT_080007_execution_error_event_header_mp_QT
    :auto_suites:
    :auto_cases: 