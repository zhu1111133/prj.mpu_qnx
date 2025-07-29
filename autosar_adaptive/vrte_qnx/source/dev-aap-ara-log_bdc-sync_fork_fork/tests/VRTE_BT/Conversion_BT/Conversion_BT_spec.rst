Hexadecimal/Binary Conversion APIs Binary-Test
==============================================

Test Specification
------------------

.. test_spec:: VRTE_BT.Conversion_BT.test_conversion
    :id: TS_BT_CONVERSION
    :status: accepted
    :tests: SWS_LOG_00016, SWS_LOG_00017, SWS_LOG_00022, SWS_LOG_00023, SWS_LOG_00024, SWS_LOG_00025, SWS_LOG_00026,
            SWS_LOG_00027, SWS_LOG_00028, SWS_LOG_00029, SWS_LOG_00030, SWS_LOG_00031, SWS_LOG_00032, SWS_LOG_00033,
            SWS_LOG_00034, SWS_LOG_00035, SWS_LOG_00036, SWS_LOG_00037, SWS_AUTOSAR_LOGANDTRACE_EXT_183621,
            SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF
    :satisfied_by: BT_TESTFILE_CONVERSION
    :tags: test_req_based, test_interface, test_boundary, no_test_equi_class, no_test_fault_inj

    Test Environment
    """"""""""""""""

    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together
      with :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log files
      are copied back to the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    - Tests the conversion of decimal values to Binary and Hexadecimal formats.
    - Signed and Unsigned Signed integers of sizes 8, 16, 32 and 64 bits are converted to Binary and Hexadecimal formats
      for logging, using the ``BinFormat()`` and ``HexFormat()`` APIs respectively.
    - The converted values are logged to console and verified with PyTest framework.

    Test Preparation
    """"""""""""""""

    - Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    - Interface test strategy is adopted to verify the correctness and usability of the logging APIs under test.
    - Boundary value based test strategy is adopted as we are testing dedicated edge case criteria as seen in ``test_conversion_edge_case()``

    Test Steps
    """"""""""

    - The application should execute successfully, without any errors reported.
    - The regular expression comparison against the set of regex patterns mentioned in the ``test_conversion.py`` file
      must succeed, after being captured on console.

    **Test Case: HexFormat_Conversion**

    **Verifies**

    - :need:`SWS_LOG_00016` Function ``HexFormat()`` shall provide functionality to convert an integer decimal number into a string with hexadecimal representation
    - :need:`SWS_LOG_00022` Conversion of a uint8 into a hexadecimal value
    - :need:`SWS_LOG_00023` Conversion of a int8 into a hexadecimal value
    - :need:`SWS_LOG_00024` Conversion of a uint16 into a hexadecimal value
    - :need:`SWS_LOG_00025` Conversion of a int16 into a hexadecimal value
    - :need:`SWS_LOG_00026` Conversion of a uint32 into a hexadecimal value
    - :need:`SWS_LOG_00027` Conversion of a int32 into a hexadecimal value
    - :need:`SWS_LOG_00028` Conversion of a uint64 into a hexadecimal value
    - :need:`SWS_LOG_00029` Conversion of a int64 into a hexadecimal value

    ``HexFormat()`` accepts an integer as argument which results in conversion of the value into Hexadecimal format.
    The ``LogHex<X>`` types all have built-in LogStream operator overload support.

    **Test Case: BinFormat_Conversion**

    **Verifies**

    - :need:`SWS_LOG_00017` Function ``BinFormat()`` shall provide functionality to convert an integer decimal number into a string with binary representation
    - :need:`SWS_LOG_00030` Conversion of a uint8 into a binary value
    - :need:`SWS_LOG_00031` Conversion of a int8 into a binary value
    - :need:`SWS_LOG_00032` Conversion of a uint16 into a binary value
    - :need:`SWS_LOG_00033` Conversion of a int16 into a binary value
    - :need:`SWS_LOG_00034` Conversion of a uint32 into a binary value
    - :need:`SWS_LOG_00035` Conversion of a int32 into a binary value
    - :need:`SWS_LOG_00036` Conversion of a uint64 into a binary value
    - :need:`SWS_LOG_00037` Conversion of a int64 into a binary value

    ``BinFormat()`` accepts an integer as argument which results in conversion of the value into Binary format.
    The ``LogBin<X>`` types all have built-in LogStream operator overload support.

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/Conversion_BT/"                   reported
    ========= ===================================================================== ============================================================

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. The test here is simply a format converter & we have tests in place to verify the max and min decimal values being converted. Inherently, we are covering all fault conditions and therefore, require no explicit fault injection tests.


Test Results
------------

.. test-file:: Conversion_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_CONVERSION
   :tags: BT
   :auto_suites:
   :auto_cases:
