090005_ExM_POSIXStruct_mp_QT
====================================

.. test_spec:: 090005_ExM_POSIXStruct_mp_QT
   :id: TS_BT_posixstruct_mp
   :status: accepted
   :tests: SWS_EM_EXT_100150, SWS_EM_EXT_100169

    This test shall verify the implementations of the enum class definition in the ProcessStateClientErrc.hpp and the structure definition in the PosixProcess.hpp  against the corresponding software specifications. 

    **Selected Test Case Elicitation Methods**
       - Requirements-based Test Definition

    **Pre-conditions**

        **Configuration**
          - None

        **Business logic for applications**

          - Each requirement is verified by one or more tests, depending on the complexity of the implementation
                
                - Requirement SWS_EM_EXT_100150: Testing that ProcessStateClientErrc is an enumaration class.
                - Requirement SWS_EM_EXT_100169: Testing that PosixProcess is a structure.


    **Test Case Design**

        Test the enum class definition of the ProcessStateClientErrc enum class and the structure definition of the PosixProcess structure using GTest and metaprogramming features.
        Verify the following:
            - Syntax
            - Exception safety

    **Test Steps**

        1. Testing SWS_EM_EXT_100150: Check if the ProcessStateClientErrc is an enum class. 

            **Expected Result:**

                * ProcessStateClientErrc is an enum class.
        
        2. Testing SWS_EM_EXT_100150: Check if the ProcessStateClientErrc has the underlying type of 'ara::core::ErrorDomain::CodeType'. 

            **Expected Result:**

                * ProcessStateClientErrc has the underlying type of 'ara::core::ErrorDomain::CodeType'.

        
        3. Testing SWS_EM_EXT_100150: Check if the ProcessStateClientErrc contains the entry kGeneralError with a value of 1. 

            **Expected Result:**

                * ProcessStateClientErrc contains the entry kGeneralError with a value of 1.

        4. Testing SWS_EM_EXT_100150: Check if the ProcessStateClientErrc contains the entry kCommunicationError with a value of 2. 

            **Expected Result:**

                * ProcessStateClientErrc contains the entry kCommunicationError with a value of 2.

        5. Testing SWS_EM_EXT_100150: Check if the ProcessStateClientErrc contains the entry kNoPosixProcess with a value of 3. 

            **Expected Result:**

                * ProcessStateClientErrc contains the entry kNoPosixProcess with a value of 3.

        6. Testing SWS_EM_EXT_100150: Check if the ProcessStateClientErrc contains the entry kPosixProcessOverflow with a value of 4. 

            **Expected Result:**

                * ProcessStateClientErrc contains the entry kPosixProcessOverflow with a value of 4.
        
        7. Testing SWS_EM_EXT_100169: Check if the PosixProcess is a struct. 

            **Expected Result:**

                * PosixProcess is a struct.

        8. Testing SWS_EM_EXT_100169: Check if the PosixProcess struct has a field 'id' of type 'int16_t'. 

            **Expected Result:**

                * PosixProcess struct has a field 'id' of type 'int16_t'.

        9. Testing SWS_EM_EXT_100169: Check if the PosixProcess struct has a field 'processStateId' of type 'exm::apl::State'. 

            **Expected Result:**

                * PosixProcess struct has a field 'processStateId' of type 'exm::apl::State'.

        10. Testing SWS_EM_EXT_100169: Check if the PosixProcess struct has a field 'funcGroupStateId' of type 'int16_t'. 

            **Expected Result:**

                * PosixProcess struct has a field 'funcGroupStateId' of type 'int16_t'.

        11. Testing SWS_EM_EXT_100169: Check if the PosixProcess struct has a field 'systemClockTimestamp' of type 'timespec'. 

            **Expected Result:**

                * PosixProcess struct has a field 'systemClockTimestamp' of type 'timespec'.

        12. Testing SWS_EM_EXT_100169: Check if the PosixProcess struct has a field 'parsedByPHM' of type 'bool'. 

            **Expected Result:**

                * PosixProcess struct has a field 'parsedByPHM' of type 'bool'.

    **Post-conditions**

        - Terminate any running process related to this QT.


.. test-file:: 090005_ExM_POSIXStruct_mp_QT_report.xml
    :file: _test_reports/_bt_reports/090005_ExM_POSIXStruct_mp_QT_report.xml
    :id: BT_090005_ExM_POSIXStruct_mp_QT
    :auto_suites:
    :auto_cases:        