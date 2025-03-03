Initialize/Deinitialize Binary-Test
===================================

Test Specification
------------------

.. test_spec:: InitDeinit_BT
    :id: TS_BT_InitializationFramework
    :status: accepted
    :satisfied_by: BT_TESTFILE_INITDEINITSUCCESS, BT_TESTFILE_INITFAILURE, BT_TESTFILE_DEINITFAILURE, BT_TESTFILE_INITDEPENDENCY, BT_TESTFILE_INITDUP,
                   BT_TESTFILE_INITDEINITEMPTY, BT_TESTFILE_INITDEINITORDER
    :tests: SWS_CORE_10001, SWS_CORE_10002, SWS_CORE_15003, SWS_CORE_15004, SWS_AUTOSAR_CORETYPES_EXT_222736, SWS_AUTOSAR_CORETYPES_EXT_222462,
            SWS_AUTOSAR_CORETYPES_EXT_222464, SWS_AUTOSAR_CORETYPES_EXT_222648, SWS_AUTOSAR_CORETYPES_EXT_222465, SWS_AUTOSAR_CORETYPES_EXT_222590,
            SWS_AUTOSAR_CORETYPES_EXT_222558, SWS_AUTOSAR_CORETYPES_EXT_222567, SWS_AUTOSAR_CORETYPES_EXT_222662, SWS_AUTOSAR_CORETYPES_EXT_222564,
            SWS_AUTOSAR_CORETYPES_EXT_222384, SWS_AUTOSAR_CORETYPES_EXT_222663, SWS_AUTOSAR_CORETYPES_EXT_222589, SWS_AUTOSAR_CORETYPES_EXT_222565,
            SWS_AUTOSAR_CORETYPES_EXT_222566, SWS_AUTOSAR_CORETYPES_EXT_222559, SB_CORE-TYPES-LIB, PUB_CORE_INITDEINIT_INTERFACE
    :tags: test_req_based, test_interface, test_boundary, test_fault_inj, test_equi_class

    **Test Environment & Preparation:**

        A clean test image of the respective variants (OS) is used as the base, onto which all tests that are expected
        to be executed and their respective dependencies (in this case, the GoogleTest & ara-core libraries) are copied.
        For source-code instrumentation in order to generate code coverage reports, the CTC++ tool library is also
        deployed on the test image. The JSPL tooling scripts are used to achieve this, via the pytatoo framework.

	  **Test Design:**

        We create an application with two example function cluster libraries and simulate initialization for
        different scenarios. The shared libraries are linked dynamically and define (de)init functions which
        either return successfully, return an error or have the wrong function signature. The test cases are
        designed to check the behavior of the initialization framework in these scenarios. Dependency chains,
        duplicate inclusion of shared libraries and absence of shared libraries are also tested.

        The following permutations of possible scenarios are tested:

        - Initialization without Deinitialization
        - Deinitialization without Initialization
        - Multiple Initializations in a row
        - Multiple Initializations and Deinitializations in a row
        - Multiple Initializations and Deinitializations in a row in a multi-threaded environment

	  **Test Techniques:**

        * Equivalence class & boundary-value testing are performed by:

          - Using (de)init functions that return either a Value or an Error
          - Using strings as names for (de)init functions that do or do not exist
          - Using strings as names for shared objects that do or do not exist

        * The error cases of the above equivalence-classes are also used in fault-injection testing
        * Interface testing is performed by testing the API calls with:
        
          - different shared objects
          - different function names
          - multiple times in succession to validate idempotent behavior

        * Requirements-based testing is performed by testing the API calls from an end-user perspective according to the
          expectations from their respective requirement(s)

	  **Test Steps**

    .. list-table::
       :header-rows: 1

       * - Test Case
         - Test Case Description
         - Test Case Expected Result
       * - InitDeinit_deinit_failure_BT
         - init function is successful, but the deinit function will always return an Error
         - ``Deinitialize()`` will always return an Error
       * - InitDeinit_failure_BT
         - init function will always return an Error
         - ``Initialize()`` will always return an Error, ``Deinitialize()`` will always return Success
       * - InitDeinit_init_dependency_BT
         - The init function will signal that a dependency is missing
         - Initialization will return the corresponding Error
       * - InitDeinit_init_dup_BT
         - Two shared objects with the same name are loaded
         - The program will Abort when calling ``Initialize()``
       * - InitDeinit_success_BT
         - init function and deinit function will always return Success
         - ``Initialize()`` and ``Deinitialize()`` will always return Success
       * - InitDeinit_empty_BT
         - init function and deinit function are not defined
         - ``Initialize()`` and ``Deinitialize()`` will always return Success
       * - InitDeinit_order_BT
         - Two shared objects are loaded
         - The init function of the first so will be called first, then the init function of the second so.
           The deinit function of the second so will be called first, then the deinit function of the first so.


Test Results
------------

.. test-file:: InitDeinitSuccess_BT
   :id: BT_TESTFILE_INITDEINITSUCCESS
   :file: _test_reports/bt_reports/InitDeinit_success_BT_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT

.. test-file:: InitFailure_BT
   :id: BT_TESTFILE_INITFAILURE
   :file: _test_reports/bt_reports/InitDeinit_failure_BT_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT

.. test-file:: DeinitFailure_BT
   :id: BT_TESTFILE_DEINITFAILURE
   :file: _test_reports/bt_reports/InitDeinit_deinit_failure_BT_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT

.. test-file:: InitDependency_BT
   :id: BT_TESTFILE_INITDEPENDENCY
   :file: _test_reports/bt_reports/InitDeinit_init_dependency_BT_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT

.. test-file:: InitDup_BT
   :id: BT_TESTFILE_INITDUP
   :file: _test_reports/bt_reports/InitDeinit_init_dup_BT_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT

.. test-file:: InitDeinitEmpty_BT
   :id: BT_TESTFILE_INITDEINITEMPTY
   :file: _test_reports/bt_reports/InitDeinit_empty_BT_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT

.. test-file:: InitDeinitOrder_BT
   :id: BT_TESTFILE_INITDEINITORDER
   :file: _test_reports/bt_reports/InitDeinit_init_order_BT_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT

Test Execution Logs
-------------------

.. include:: ../../../_test_reports/bt_reports/InitDeinit_success_BT_report.xml
   :literal:

.. include:: ../../../_test_reports/bt_reports/InitDeinit_failure_BT_report.xml
   :literal:

.. include:: ../../../_test_reports/bt_reports/InitDeinit_deinit_failure_BT_report.xml
   :literal:

.. include:: ../../../_test_reports/bt_reports/InitDeinit_init_dependency_BT_report.xml
   :literal:

.. include:: ../../../_test_reports/bt_reports/InitDeinit_init_dup_BT_report.xml
   :literal:

.. include:: ../../../_test_reports/bt_reports/InitDeinit_empty_BT_report.xml
   :literal:

.. include:: ../../../_test_reports/bt_reports/InitDeinit_init_order_BT_report.xml
   :literal:
