Public Interfaces Binary-Test
=============================

Test Specification
------------------

.. test_spec:: VRTE_BT.Public_Interface_BT.test_pub_interface
    :id: TS_BT_PUBLIC_INTERFACE
    :status: accepted
    :tests: SWS_LOG_00062, SWS_LOG_00125, SWS_LOG_00126, SWS_LOG_00127, SWS_LOG_00128, SWS_LOG_00129, SWS_AUTOSAR_LOGANDTRACE_EXT_10003,
            SWS_AUTOSAR_LOGANDTRACE_EXT_00128, PUB_ARA_LOG_LOGGING, PUB_ARA_LOG_LOGSTREAM, SB_LOG-FRAMEWORK-IF
    :satisfied_by: BT_TESTFILE_PUBLIC_INTERFACE
    :tags: test_req_based, test_interface, no_test_equi_class, no_test_boundary, no_test_fault_inj

    Test Environment
    """"""""""""""""

    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together with
      :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log
      files are copied back to the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    **Setup:**

    - A :cpp:class:`ara::log::Logger` Context object is created inside the ``main()`` function
    - The ``Logger`` instance is then used to log the following set of payload types:

      - ``core::String``
      - ``core::InstanceSpecifier``
      - ``core::Span<const core::Byte>``
      - Permutations of ``std::chrono`` types, based on resolution
      - Filename and line number [using the ``WithLocation()`` API]
      - ``const void *const`` (e.g pointer addresses)

    - The pytatoo framework is used to validate if all the different payload strings are printed onto the console

    **Prerequisites:**

    1. The test DIA flatcfg file (``log_rb_dm__prp_class1_SWCL_flatcfg.bin``) is available in the test workspace.
    2. The ``ECUCFG_ENV_VAR_ROOTFOLDER`` environment variable is exported for the example test process ``rb_dm``.

    **Executing the test:**

    1. Build the dev-aap-ara-log repo with tests enabled, to generate the ara-log libraries and ``Public_Interface_BT`` test binary.
    2. Execute the Public_Interface_BT binary using the command ``pytest -s tests/VRTE_BT/Public_Interface_BT``

    *Expected Result:*

    1. All test-cases must pass successfully, without any errors reported.
    2. The console prints on test execution captured by pytatoo are successfully validated via a regex comparison.

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the logging interface provided by ara::log::CreateLogger() and other interfaces provided by ara::core::Initialize() and ara::core::Deinitialize().

    Test Steps
    """"""""""

    **Test Case:**
    Verify that the LogStream ``operator<<`` overload is invoked for the ``core::String/StringView`` types from the ara-log interface lib.

    *Verifies:*
        - :need:`SWS_LOG_00062`
        - :need:`SWS_AUTOSAR_LOGANDTRACE_EXT_10003`

    *Expected Result:*
        - The ``core::String/StringView`` data provided are streamed out successfully as the payload of log messages.
        - The console output is captured and matched against the expected regex pattern format of the payload data.

    **Test Case:**
    Verify that the LogStream ``operator<<`` overload for the ``core::InstanceSpecifier`` type is invoked from the ara-log interface lib.

    *Verifies:*
        - :need:`SWS_LOG_00126`

    *Expected Result:*
        - The ``core::InstanceSpecifier`` data provided is streamed out successfully as the payload of a log message.
        - The console output is captured and matched against the expected regex pattern format of the payload data.

    **Test Case:**
    Verify that the LogStream ``WithLocation()`` API is invoked for the provided data in the ara-log interface lib.

    *Verifies:*
        - :need:`SWS_LOG_00129`

    *Expected Result:*
        - **Positive Case:** No payload is stored in the LogStream buffer before the ``WithLocation()`` call. In this case, the
          source filename and line data provided are streamed out successfully as the payload of a log message succeeds.
        - **Negative Case:** Some payload data has already been logged via the LogStream instance before the ``WithLocation()``
          call. In this case, the ``WithLocation()`` call is ignored and the source filename and line data provided are **not**
          streamed into the log message.

    **Test Case:**
    Verify that the LogStream ``operator<<`` overload for the ``std::chrono`` type is invoked from the ara-log interface lib.

    *Verifies:*
        - :need:`SWS_LOG_00125`

    *Expected Result:*
        - The ``std::chrono`` data provided is streamed out successfully as the payload of log messages.
        - The console output is captured and matched against the expected regex pattern format of the payload data.

    **Test Case:**
    Verify that the LogStream ``operator<<`` overload for the ``const void *const`` type is invoked from the ara-log interface lib.

    *Verifies:*
        - :need:`SWS_LOG_00127`

    *Expected Result:*
        - The ``const void *const`` data provided as a pointer address value is streamed out successfully as the payload of a log message.
        - The console output is captured and matched against the expected regex pattern format of the payload data.

    **Test Case:**
    Verify that the LogStream ``operator<<`` overload for the ``core::Span<core::Byte>`` type is invoked from the ara-log interface lib.

    *Verifies:*
        - :need:`SWS_LOG_00128`
        - :need:`SWS_AUTOSAR_LOGANDTRACE_EXT_00128`

    *Expected Result:*
        - The ``core::Span<core::Byte>`` data provided is streamed out successfully as the payload of log messages.
        - The console output is captured and matched against the expected regex pattern format of the payload data.

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
    2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
    3. The test does not introduce any faults as we are simply calling CreateLogger() and other interfaces (ara::core::Initialize() and ara::core::Deinitialize()). As such, we do not use fault injection test strategy.


Test Results
------------

.. test-file:: Public_Interface_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_PUBLIC_INTERFACE
   :tags: BT
   :auto_suites:
   :auto_cases:
