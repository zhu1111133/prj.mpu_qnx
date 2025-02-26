CustomTypes Tests
=================

.. test_spec:: VRTE_BT.CustomTypes_BT.test_custom_types
    :id: TS_BINARY_CUSTOMTYPES
    :status: accepted
    :tests: SWS_LOG_00108, SWS_LOG_00109, SWS_LOG_00110, SWS_LOG_00111, SWS_LOG_00112, SWS_LOG_00113, SWS_LOG_00114, SWS_LOG_00115, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF

    **Test Design**

     | Custom types are used to represent integers as Hexadecimal, Binary values and logged with a special format.
     | pytest framework is used for verifying the test results.

    **Test Scope**

     | Representation of hexadecimal, binary value data types.

    **Expected Result**

     | All test-cases must pass successfully, without any errors reported.

    Test cases
    ==========

    **Test case: LogHex_CustomTypes**

    Verifies:
        - :need:`SWS_LOG_00108` Represents a 8 bit hexadecimal value data type
        - :need:`SWS_LOG_00109` Represents a 16 bit hexadecimal value data type
        - :need:`SWS_LOG_00110` Represents a 32 bit hexadecimal value data type
        - :need:`SWS_LOG_00111` Represents a 64 bit hexadecimal value data type

    Helper structures are utilized as custom type. Holds an integer value that will be logged as
    hexadecimal value.


    **Test case: LogBin_CustomTypes**

    Verifies
        - :need:`SWS_LOG_00112` Represents a 8 bit binary value data type
        - :need:`SWS_LOG_00113` Represents a 16 bit binary value data type
        - :need:`SWS_LOG_00114` Represents a 32 bit binary value data type
        - :need:`SWS_LOG_00115` Represents a 64 bit binary value data type

    Helper structures are utilized as custom type. Holds an integer value that will be logged as
    binary value.


    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used for tests verification.                       All test-cases must pass successfully, without any errors
              Run command "pytest -rP"                                               reported
    ========= ===================================================================== ============================================================
