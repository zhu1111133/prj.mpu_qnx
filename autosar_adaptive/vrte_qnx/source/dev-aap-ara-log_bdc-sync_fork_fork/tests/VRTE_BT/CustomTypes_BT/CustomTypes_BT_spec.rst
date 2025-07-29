LogPayload Custom-types Binary-Test
===================================

Test Specification
------------------

.. test_spec:: VRTE_BT.CustomTypes_BT.test_custom_types
    :id: TS_BT_CUSTOMTYPES
    :status: accepted
    :tests: SWS_LOG_00108, SWS_LOG_00109, SWS_LOG_00110, SWS_LOG_00111, SWS_LOG_00112, SWS_LOG_00113, SWS_LOG_00114, SWS_LOG_00115,
            SWS_AUTOSAR_LOGANDTRACE_EXT_183621, PUB_ARA_LOG_LOGSTREAM, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF
    :satisfied_by: BT_TESTFILE_CUSTOMTYPES
    :tags: test_req_based, test_equi_class, test_interface, no_test_boundary, no_test_fault_inj

    Test Environment
    """"""""""""""""

    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together with
      :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - The test is then executed remotely using the pytatoo test framework, post
      which the resulting test report and log files are copied back to the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    - Custom types are used to capture integers as Hexadecimal & Binary values, which are then logged in a special format.
    - pytatoo framework is used for verifying the test results.
    - The expected special representation of integers in hexadecimal & binary value formats is validated.

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the logging conversion interfaces provided by LogHex8(), LogHex16(), LogHex32(), LogHex64(), LogBin8(), LogBin16(), LogBin32() and LogBin64().
    3. Equivalence class test strategy is used as inputs are grouped into equivalence classes of POD types such as uint8, uint16, uint32 and uint64.

    Test Steps
    """"""""""

    - All test-cases must pass successfully, without any errors reported.

    Test Cases
    ==========

    **Test Case: LogHex_CustomTypes**

    Verifies:
     - :need:`SWS_LOG_00108` Represents a 8 bit hexadecimal value data type
     - :need:`SWS_LOG_00109` Represents a 16 bit hexadecimal value data type
     - :need:`SWS_LOG_00110` Represents a 32 bit hexadecimal value data type
     - :need:`SWS_LOG_00111` Represents a 64 bit hexadecimal value data type

    The ``LogHex<X>`` helper structures are utilized as a custom type that will be used to hold integer values and represented
    as Hexadecimal values when logged.

    **Test Case: LogBin_CustomTypes**

    Verifies
     - :need:`SWS_LOG_00112` Represents a 8 bit binary value data type
     - :need:`SWS_LOG_00113` Represents a 16 bit binary value data type
     - :need:`SWS_LOG_00114` Represents a 32 bit binary value data type
     - :need:`SWS_LOG_00115` Represents a 64 bit binary value data type

    The ``LogBin<X>`` helper structures are utilized as a custom type that will be used to hold integer values and represented
    as Binary values when logged.

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used for tests verification.                       All test-cases must pass successfully, without any errors
              Run command "pytest -rP"                                               reported
    ========= ===================================================================== ============================================================

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    2. The test simply validates that logging specific data-types using their custom struct definitions prints them in the output log message in a special format, hence there is no scope for fault injection.


Test Results
------------

.. test-file:: CustomTypes_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_CUSTOMTYPES
   :tags: BT
   :auto_suites:
   :auto_cases:
