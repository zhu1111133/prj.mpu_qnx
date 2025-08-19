ArgumentWrapperType Binary-Test
===============================

Test Specification
------------------

.. test_spec:: VRTE_BT.ArgumentWrapperType_BT.test_argument_wrapper_type
    :id: TS_BT_ARGUMENTWRAPPERTYPE
    :status: accepted
    :tests: SWS_LOG_00201, SWS_LOG_00203, SWS_AUTOSAR_LOGANDTRACE_EXT_183621, PUB_ARA_LOG_LOGGER, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF
    :satisfied_by: BT_TESTFILE_ARGUMENTWRAPPERTYPE
    :tags: test_req_based, test_interface, test_boundary, test_equi_class, no_test_fault_inj

    Test Environment
    """"""""""""""""

    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together
      with :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log files
      are copied back to the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    - The :cpp:func:`ara::log::Arg` API provided by the ara-log library is tested from the end-user perspective
    - A wrapper Argument object with the user-supplied arguments is created by invoking the function
    - The result Argument object is then logged via the Stream Operator overload for the Argument type
    - The generated console logs are then captured and validated for correctness according to the expected log message string
    - The console log validation also verifies that all value attributes of the wrapper object are printed as one argument

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Usage of interface based testing is justified since :cpp:func:`ara::log::Arg` is the API under test.
    3. All supported data-types by the Argument structure are tested to ensure that the API behaves as expected, including
       empty attributes treated as boundary values.
    4. Test Argument wrapper objects are constructed using a wide variety of input values such as data types (float, string etc),
       positive values, negative values etc. We treat these as Equivalence class partition values.

    Test Steps
    """"""""""

    **Tests:** :need:`SWS_LOG_00201`

        **1. Test Case (Equivalence Class):** A wrapper object of the `Argument` structure is created by passing Arithmetic types

            **List of tested Arithmetic Types:**
            ``uint8``, ``uint16``, ``uint32``, ``uint64``, ``int8``, ``int16``, ``int32``, ``int64``, ``float`` and ``double``

            **Expected Result:**
            *An Argument object is created successfully for Arithmetic Types*

        **2. Test Case:** A wrapper object of the `Argument` structure is created by passing the ``bool`` type

            **Expected Result:**
            *An Argument object is created successfully for Boolean Type*

        **3. Test Case:** A wrapper object of the `Argument` structure is created  by passing ``String`` / ``StringView`` types

            **Expected Result:**
            *An Argument object is created successfully for StringView and String Types*

        **4. Test Case:** A wrapper object of the `Argument` structure is created by passing ``Span<byte>`` type

            **Expected Result:**
            *An Argument object is created successfully for Span<byte> type*

    **Tests:** :need:`SWS_LOG_00203`

        **1. Test Case:** Support logging for Argument structure with ``bool`` type attribute

            **Expected Result:**
            *The Argument object with boolean type attribute is written successfully into a LogStream object*

        **2. Test Case:** Support logging for Argument structure with ``StringView`` type attribute

            **Expected Result:**
            *The Argument object with StringView type attribute is written successfully into a LogStream object*

        **3. Test Case:** Support logging for Argument structure with ``Span<Byte>`` type attribute

            **Expected Result:**
            *The Argument object with Span<Byte> type attribute is written successfully into a LogStream object*

        **4. Test Case:** Support logging for Argument structure with unsigned-integer type attribute

            **Expected Result:**
            *The Argument object instance with unsigned-integer as attribute is written successfully into a LogStream object*

        **5. Test Case:** Support logging for Argument structure with signed-integer type attribute

            **Expected Result:**
            *The Argument object instance with signed-integer as attribute is written successfully into a LogStream object*

        **6. Test Case:** Support logging for Argument structure with floating-point type attribute

            **Expected Result:**
            *The Argument object instance with float type as attribute is written successfully into a LogStream object*

        **7. Test Case: (Boundary Value)** Support logging for Argument structure without name & unit attribute

            **Expected Result:**
            *The Argument object instance without name and unit attribute is written successfully into a LogStream object*

        **8. Test Case: (Boundary Value)** Support logging for Argument structure with temporary attribute

            **Expected Result:**
            *The Argument object instance with temporary attributes is written successfully into a LogStream object*

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. Since the :cpp:func:`ara::log::Arg` simply frames a structure that is forwarded to the Stream Operator Overload APIs, Fault injection tests are not
       in scope for the Arg() method itself.


Test Results
------------

.. test-file:: ArgumentWrapperType_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_ARGUMENTWRAPPERTYPE
   :tags: BT
   :auto_suites:
   :auto_cases:
