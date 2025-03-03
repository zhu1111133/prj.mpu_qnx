090004_ExM_IProcDataBaseCl_mp_QT
====================================

.. test_spec:: 090004_ExM_IProcDataBaseCl_mp_QT
   :id: TS_BT_iprocdatabasecl_mp
   :status: accepted
   :tests: SWS_EM_EXT_100151, SWS_EM_EXT_100153, SWS_EM_EXT_100154, SWS_EM_EXT_100155
   :tags: test_req_based

    This test shall verify the implementations of the class definition, destructor and copy and move operators within IProcessDataBaseClient.hpp against the corresponding software specifications. 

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
                
                - Requirement SWS_EM_EXT_100151: Testing that IProcessDataBaseClient is a class. 
                - Requirement SWS_EM_EXT_100153: Testing the the destructor of IProcessDataBaseClient.
                - Requirement SWS_EM_EXT_100154: Testing that the copy assignment operator is a deleted method.
                - Requirement SWS_EM_EXT_100155: Testing that the move assignment operator is a deleted method.

    **Test Case Design**

        Test the class definition, destructor, and methods defined in the IProcessDataBaseClient class using GTest and metaprogramming features.
        Verify the following:
            - Syntax
            - Exception safety

    **Test Steps**

        1. Testing SWS_EM_EXT_100151: Check if the IProcessDataBaseClient is a class. 

            **Expected Result:**

                * IProcessDataBaseClient is a class.
       
        2. Testing SWS_EM_EXT_100153: Check if the IProcessDataBaseClient destructor has the exception safety specifier "noexcept".

            **Expected Result:**

                * IProcessDataBaseClient destructor has the exception safety specifier "noexcept".
        
        3. Testing SWS_EM_EXT_100153: Check if the IProcessDataBaseClient is destructible.

            **Expected Result:**

                * The IProcessDataBaseClient class is destructible.

        4. Testing SWS_EM_EXT_100154: Check if the IProcessDataBaseClient's copy constructor is a deleted function.

            **Expected Result:**

                * IProcessDataBaseClient's copy constructor is a deleted function.

        5. Testing SWS_EM_EXT_100155: Check if the IProcessDataBaseClient's move assignment operator is a deleted function.

            **Expected Result:**

                * IProcessDataBaseClient's move assignment operator is a deleted function.


    **Post-conditions**

        - Terminate any running process related to this QT.


.. test-file:: 090004_ExM_IProcDataBaseCl_mp_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090004_ExM_IProcDataBaseCl_mp_QT_report.xml
    :id: BT_090004_ExM_IProcDataBaseCl_mp_QT
    :auto_suites:
    :auto_cases:        