090004_ExM_IProcDataBaseCl_mp_QT
====================================

.. test_spec:: 090004_ExM_IProcDataBaseCl_mp_QT
   :id: TS_BT_iprocdatabasecl_mp
   :status: accepted
   :tests: SWS_EM_EXT_100151, SWS_EM_EXT_100153, SWS_EM_EXT_100154, SWS_EM_EXT_100155

    This test shall verify the implementations of the class definition, destructor and copy and move operators within IProcessDataBaseClient.hpp against the corresponding software specifications. 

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
    :file: _test_reports/_bt_reports/090004_ExM_IProcDataBaseCl_mp_QT_report.xml
    :id: BT_090004_ExM_IProcDataBaseCl_mp_QT
    :auto_suites:
    :auto_cases:        