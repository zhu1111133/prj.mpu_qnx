Conversion Tests
================

.. test_spec:: VRTE_BT.Conversion_BT.test_conversion
    :id: TS_BINARY_CONVERSION
    :status: accepted
    :tests: SWS_LOG_00016, SWS_LOG_00017, SWS_LOG_00022, SWS_LOG_00023,
            SWS_LOG_00024, SWS_LOG_00025, SWS_LOG_00026, SWS_LOG_00027,
            SWS_LOG_00028, SWS_LOG_00029, SWS_LOG_00030, SWS_LOG_00031,
            SWS_LOG_00032, SWS_LOG_00033, SWS_LOG_00034, SWS_LOG_00035,
            SWS_LOG_00036, SWS_LOG_00037, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF

    **Test Scope**

    | Tests the conversion of decimal values to binary and hexadecimal formats.

    **Test Design**

    | Unsigned and Signed integers are converted to binary and hexadecimal using `BinFormat()`
    | and `HexFormat()`. The converted values are logged to console and verified with PyTest framework.

    **Expected Result**

    | The application should execute successfully, without any errors reported.
    | The regular expression comparison against the set of regex patterns mentioned
    | in the test_conversion.py file must succeed, after being captured on console.

    Test cases
    ==========

    **Test case: HexFormat_Conversion**

    **Verifies**
    - :need:`SWS_LOG_00016` Function HexFormat() shall provide functionality to convert an integer decimal number into a string with hexadecimal representation
    - :need:`SWS_LOG_00022` Conversion of a uint8 into a hexadecimal value
    - :need:`SWS_LOG_00023` Conversion of a int8 into a hexadecimal value
    - :need:`SWS_LOG_00024` Conversion of a uint16 into a hexadecimal value
    - :need:`SWS_LOG_00025` Conversion of a int16 into a hexadecimal value
    - :need:`SWS_LOG_00026` Conversion of a uint32 into a hexadecimal value
    - :need:`SWS_LOG_00027` Conversion of a int32 into a hexadecimal value
    - :need:`SWS_LOG_00028` Conversion of a uint64 into a hexadecimal value
    - :need:`SWS_LOG_00029` Conversion of a int64 into a hexadecimal value

    HexFormat accepts in integer as argument which results in Conversion of the value into hexadecimal.
    LogHexXX type that has a built-in stream handler.

    **Test case: BinFormat_Conversion**

    **Verifies**
    - :need:`SWS_LOG_00017` Function BinFormat() shall provide functionality to convert an integer decimal number into a string with binary representation
    - :need:`SWS_LOG_00030` Conversion of a uint8 into a binary value
    - :need:`SWS_LOG_00031` Conversion of a int8 into a binary value
    - :need:`SWS_LOG_00032` Conversion of a uint16 into a binary value
    - :need:`SWS_LOG_00033` Conversion of a int16 into a binary value
    - :need:`SWS_LOG_00034` Conversion of a uint32 into a binary value
    - :need:`SWS_LOG_00035` Conversion of a int32 into a binary value
    - :need:`SWS_LOG_00036` Conversion of a uint64 into a binary value
    - :need:`SWS_LOG_00037` Conversion of a int64 into a binary value

    BinFormat accepts in integer as argument which results in Conversion of the value into binary value.
    LogBinXX type that has a built-in stream handler.

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/Conversion_BT/"                   reported
    ========= ===================================================================== ============================================================
