LogStream APIs Binary-Test
==========================

Test Specification
------------------

.. test_spec:: VRTE_BT.LogStream_BT.test_logstream
    :id: TS_BT_LOGSTREAM
    :status: accepted
    :tests: SWS_LOG_00040, SWS_LOG_00041, SWS_LOG_00042, SWS_LOG_00043, SWS_LOG_00044, SWS_LOG_00045,
            SWS_LOG_00046, SWS_LOG_00047, SWS_LOG_00048, SWS_LOG_00049, SWS_LOG_00050, SWS_LOG_00051,
            SWS_LOG_00053, SWS_LOG_00054, SWS_LOG_00055, SWS_LOG_00056, SWS_LOG_00057, SWS_LOG_00058,
            SWS_LOG_00059, SWS_LOG_00060, SWS_LOG_00062, SWS_LOG_00063, SWS_LOG_00124, SWS_LOG_00173,
            SWS_AUTOSAR_LOGANDTRACE_EXT_183621, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF,
            PUB_ARA_LOG_LOGGING, PUB_ARA_LOG_LOGSTREAM
    :satisfied_by: BT_TESTFILE_LOGSTREAM
    :tags: test_req_based, test_interface, no_test_equi_class, no_test_boundary, no_test_fault_inj

    Test Environment
    """"""""""""""""

    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together with
      :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and
      log files are copied back to the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    - The ``CreateLogger()`` API is invoked to construct a ``Logger`` object, which is then used to create a ``LogStream``
      object and log values of all data-types that have in-built support via the Stream operator overload:

        - ``uint8_t``, ``uint16_t``, ``uint32_t``, ``uint64_t``
        - ``int8_t``, ``int16_t``, ``int32_t``, ``int64_t``
        - ``float``, ``double``

    - The test is then repeated for:
    
      - Natively supported (primitive) types
      - Signed and Unsigned Integer decimal values that can be represented in Hexadecimal and Binary formats
      - User-defined types
      - The ``LogLevel`` enumeration
      - ``ara::core::ErrorCode`` and ``ara::core::StringView`` types

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the ``LogStream`` public APIs.

    Test Steps
    """"""""""

    - All test-cases must pass successfully, without any errors reported.

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. The LogStream APIs accept no other input parameter apart from the log-message payload so we do not use boundary value test strategy.
    3. The test does not introduce any faults as we are simply calling the LogStream public APIs. As such, we do not use fault injection test strategy.


Test Results
------------

.. test-file:: LogStream_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_LOGSTREAM
   :tags: BT
   :auto_suites:
   :auto_cases:
