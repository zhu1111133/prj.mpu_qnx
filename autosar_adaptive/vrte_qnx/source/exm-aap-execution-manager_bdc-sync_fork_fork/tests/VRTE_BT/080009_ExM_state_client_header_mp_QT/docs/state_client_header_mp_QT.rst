080009_ExM_state_client_header_mp_QT
====================================

.. test_spec:: 080009_ExM_state_client_header_mp_QT
   :id: TS_BT_state_client_header_mp
   :status: accepted
   :tests: SWS_EM_02275, SWS_EM_02276, SWS_EM_02277, SWS_EM_02278, SWS_EM_02279, SWS_EM_02542
   :tags: test_req_based

    This test shall verify the implementation of the class definitions, constructors, destructors and methods within state_client.h against the corresponding software specifications. 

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

        **Business logic for applications**

          - Each requirement is verified by one or more tests, depending on the complexity of the implementation
                
                - Requirement SWS_EM_02275: It is tested that StateClient is a class and is final. 
                - Requirement SWS_EM_02276: StateClient can be constructed using a single callback parameter that requires a single const ara::exec::ExecutionErrorEvent as an input parameter, explicit and safety exception specifiers are tested.
                - Requirement SWS_EM_02277: StateClient destructor safety exception specifier is tested.
                - Requirement SWS_EM_02278: Method return type, const and exception safety exception specifiers are tested.
                - Requirement SWS_EM_02279: Method return type, const and exception safety exception specifiers are tested.
                - Requirement SWS_EM_02542: Method return type and exception safety exception specifier are tested.


    **Test Case Design**

        Test the class definition, constructors, destructors, and methods defined in the StateClient class using GTest and metaprogramming features.
        Verify the following:
            - Syntax
            - Exception safety
            - Return type of the methods


    **Test Steps**

        1. Testing SWS_EM_02275: Check if the StateClient is a class. 

            **Expected Result:**

                * StateClient is a class.

        2. Testing SWS_EM_02275: Check if the StateClient class is a final class.

            **Expected Result:**

                * StateClient is a final class.

        3. Testing SWS_EM_02276: Check that StateClient can be constructed using a single callback parameter that requires a single const ara::exec::ExecutionErrorEvent as an input parameter.

            **Expected Result:**
        
                * StateClient can be constructed using a single callback parameter that requires a single const ara::exec::ExecutionErrorEvent as an input parameter.

        4. Testing SWS_EM_02276: Check if the StateClient constructor has the exception safety specifier "noexcept".

            **Expected Result:**

                * StateClient constructor has the exception safety specifier "noexcept".

        5. Testing SWS_EM_02276: Check if the StateClient constructor has the explicit specifier.

            **Expected Result:**

                * StateClient constructor has the explicit specifier.

        6. Testing SWS_EM_02277: Check if the StateClient destructor has the exception safety specifier "noexcept".

            **Expected Result:**

                * StateClient destructor has the exception safety specifier "noexcept".

        7. Testing SWS_EM_02278: Check that the StateClient::SetState method has a return type of ara::core::Future< void >. 

            **Expected Result:**

                * StateClient::SetState method has a return type of ara::core::Future< void >.

        8. Testing SWS_EM_02278: Check that the StateClient::SetState method has the exception safety specifier "noexcept".

            **Expected Result:**

                * StateClient::SetState method has the exception safety specifier "noexcept".

        9. Testing SWS_EM_02278: Check that the StateClient::SetState method has the const specifier.

            **Expected Result:**

                * StateClient::SetState method has the const specifier.

        10. Testing SWS_EM_02279: Check that the StateClient::GetInitialMachineStateTransitionResult method has a return type of ara::core::Future< void >. 

            **Expected Result:**

                * StateClient::GetInitialMachineStateTransitionResult method has a return type of ara::core::Future< void >.

        11. Testing SWS_EM_02279: Check that the StateClient::GetInitialMachineStateTransitionResult method has the exception safety specifier "noexcept".

            **Expected Result:**

                * StateClient::GetInitialMachineStateTransitionResult method has the exception safety specifier "noexcept".

        12. Testing SWS_EM_02279: Check that the StateClient::GetInitialMachineStateTransitionResult method has the const specifier.

            **Expected Result:**

                * StateClient::GetInitialMachineStateTransitionResult method has the const specifier.

        13. Testing SWS_EM_02542: Check that the StateClient::GetExecutionError method has a return type of ara::core::Result< ara::exec::ExecutionErrorEvent >. 

            **Expected Result:**

                * StateClient::GetExecutionError method has a return type of ara::core::Result< ara::exec::ExecutionErrorEvent >. 

        14. Testing SWS_EM_02542:  Check that the StateClient::GetExecutionError method has the exception safety specifier "noexcept".

            **Expected Result:**

                * StateClient::GetExecutionError method has the exception safety specifier "noexcept".

        15. Testing SWS_EM_02542:  Check that the StateClient::GetExecutionError method has a argument type of "const ara::exec::FunctionGroup&".

            **Expected Result:**

                * StateClient::GetExecutionError method has a argument type of "const ara::exec::FunctionGroup&".


    **Post-conditions**

        - Terminate any running process related to this QT.


.. test-file:: 080009_ExM_state_client_header_mp_QT_report.xml
    :file: _bt/_test_reports/bt_logs/080009_ExM_state_client_header_mp_QT_report.xml
    :id: BT_080009_state_client_header_mp_QT
    :auto_suites:
    :auto_cases:        