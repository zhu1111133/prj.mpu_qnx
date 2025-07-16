Supported String-types Binary-Test
==================================

Test Specification
------------------

.. table:: Binary tests for support string types (Equivalence Class Partitions)

   +------+------------------------------------+------------------------+
   | S.No.| Test Name                          | Common string types    |
   +======+====================================+========================+
   | 1    | writes_char_array()                | const char*            |
   +------+------------------------------------+------------------------+
   | 2    | writes_const_char_const_arr()      | const char* const      |
   +------+------------------------------------+------------------------+
   | 3    | writes_std_string()                | std::string            |
   +------+------------------------------------+------------------------+
   | 4    | writes_core_string()               | ara::core::String      |
   +------+------------------------------------+------------------------+
   | 5    | writes_core_stringview()           | ara::core::StringView  |
   +------+------------------------------------+------------------------+


.. test_spec:: VRTE_BT.StringTypes_BT.test_string_types
    :id: TS_BT_STRINGTYPES
    :status: accepted
    :tests: SWS_LOG_00051, SWS_AUTOSAR_LOGANDTRACE_EXT_183621, PUB_ARA_LOG_LOGSTREAM, PUB_ARA_LOG_LOGGING, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF
    :satisfied_by: BT_TESTFILE_STRINGTYPES
    :tags: test_req_based, test_interface, test_equi_class, no_test_boundary, no_test_fault_inj

    Test Environment
    """"""""""""""""

    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together with
      :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - The test is then executed remotely using the pytatoo test framework, post
      which the resulting test report and log files are copied back to the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    - All the 4 different common string types i.e C-style ``const char*`` (or) ``const char* const``, ``std::string``,
      ``ara::core::String`` as well as ``ara::core::StringView`` types (offered by core-types) are used to create Logger
      objects by passing the context ID as the respective type. We then log each string type as a message parameter to
      ensure the LogStream class supports it.
    - Individual test functions are implemented in a modular manner, one to log each type as a message parameter and 4
      functions corresponding to creation of Logger objects with each String type passed to it.
    - They are then collectively invoked inside the main function.
    - The control test set of regex patterns are specified in the pytest file and validated against.

    Test Preparation
    """"""""""""""""

    1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
    2. Interface test strategy is adopted to verify the correctness and usability of the logging APIs.
    3. Creating Logger objects and tracing out messages using all 5 different possible types of Strings in C/C++ supported
       by the platform implicitly makes use of the quivalence class testing strategy.

    Test Steps
    """"""""""

    - All test-cases must pass successfully, without any errors reported.
    - The regular expression comparison against the control test set of regex patterns
      mentioned in the ``test_string_types.py`` file must succeed, after being captured on console.

    Test Cases
    """"""""""

    **Test Case:** ``StringTypes_WritesConstCharArr()``

    *Verifies:*
        - Writes null terminated string into message

    **Test Case:** ``StringTypes_WritesConstCharConstArr()``

    *Verifies:*
        - Writes null terminated ``const char`` array into message

    **Test Case:** ``StringTypes_WritesStandardString()``

    *Verifies:*
        - Writes ``std::string`` into message

    **Test Case:** ``StringTypes_WritesCoreString()``

    *Verifies:*
        - Writes ``ara::core::String`` into message

    **Test Case:** ``StringTypes_WritesCoreStringView()``

    *Verifies:*
        - Writes ``ara::core::StringView`` into message

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
         1    Pytest framework is used for test verification.                       All test cases must pass successfully, without any errors
              Run command "pytest -s tests/VRTE_BT/StringTypes_BT/" reported.
    ========= ===================================================================== ============================================================

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

    1. The test does not introduce any faults as we are simply calling the public API and other related interfaces to ensure
       they work with all possible permutations of the String type. As such, we do not use fault injection test strategy.
    2. The test does not involve any boundary conditions as we are not testing any specific range of values. Hence, we do not
       use boundary value testing strategy.


Test Results
------------

.. test-file:: StringTypes_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_STRINGTYPES
   :tags: BT
   :auto_suites:
   :auto_cases:
