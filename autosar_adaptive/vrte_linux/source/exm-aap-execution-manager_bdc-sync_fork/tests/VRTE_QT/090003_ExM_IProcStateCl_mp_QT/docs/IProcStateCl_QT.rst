090003_ExM_IProcStateCl_mp_QT
====================================

.. test_spec:: 090003_ExM_IProcStateCl_mp_QT
   :id: TS_BT_iprocstatecl_mp
   :status: accepted
   :tests: SWS_EM_EXT_100160, SWS_EM_EXT_100162, SWS_EM_EXT_100163, SWS_EM_EXT_100164

    This test shall verify the implementations of the class definition, destructor and copy and move operators within IProcessStateClient.hpp against the corresponding software specifications. 

    **Selected Test Case Elicitation Methods**
       - Requirements-based Test Definition

    **Pre-conditions**

        **Configuration**
          - None

        **Business logic for applications**

          - Each requirement is verified by one or more tests, depending on the complexity of the implementation
                
                - Requirement SWS_EM_EXT_100160: Testing that IProcessStateClient is a class. 
                - Requirement SWS_EM_EXT_100162: Testing the destructor of IProcessStateClient.
                - Requirement SWS_EM_EXT_100163: Testing that the copy constructor is a deleted method.
                - Requirement SWS_EM_EXT_100164: Testing that the move assignment operator is a deleted method.

    **Test Case Design**

        Test the class definition, destructor, and methods defined in the IProcessStateClient class using GTest and metaprogramming features.
        Verify the following:
            - Syntax
            - Exception safety

    **Test Steps**

        1. Testing SWS_EM_EXT_100160: Check if the IProcessStateClient is a class. 

            **Expected Result:**

                * IProcessStateClient is a class.

        2. Testing SWS_EM_EXT_100162: Check if the IProcessStateClient destructor has the exception safety specifier "noexcept".

            **Expected Result:**

                * IProcessStateClient destructor has the exception safety specifier "noexcept".
        3. Testing SWS_EM_EXT_100162: Check if the IProcessStateClient is destructible.

            **Expected Result:**

                * The IProcessStateClient class is destructible.

        4. Testing SWS_EM_EXT_100163: Check if the IProcessStateClient's copy constructor is a deleted function.

            **Expected Result:**

                * IProcessStateClient's copy constructor is a deleted function.

        5. Testing SWS_EM_EXT_100164: Check if the IProcessStateClient's move assignment operator is a deleted function.

            **Expected Result:**

                * IProcessStateClient's move assignment operator is a deleted function.


    **Post-conditions**

        - Terminate any running process related to this QT.


.. test-file:: 090003_ExM_IProcStateCl_mp_QT_report.xml
    :file: _test_reports/_bt_reports/090003_ExM_IProcStateCl_mp_QT_report.xml
    :id: BT_090003_ExM_IProcStateCl_mp_QT
    :auto_suites:
    :auto_cases:        