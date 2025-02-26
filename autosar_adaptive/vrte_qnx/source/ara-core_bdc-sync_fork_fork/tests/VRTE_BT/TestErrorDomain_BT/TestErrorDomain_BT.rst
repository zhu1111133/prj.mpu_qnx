Custom ErrorDomain Binary-Test
==============================

Test Specification
------------------

.. test_spec:: VRTE_BT.TestErrorDomain_BT.test_errordomain
    :id: TS_BT_TESTERRORDOMAIN
    :status: accepted
    :satisfied_by: BT_TESTFILE_TESTERRORDOMAIN
    :tests: SWS_CORE_00110, SWS_CORE_00501, SWS_CORE_00601, SB_CORETYPES, PUB_CORE_ERRORDOMAIN_INTERFACE
    :tags: test_req_based, test_interface, no_test_boundary, no_test_fault_inj

    **Test Scope:**

        - A ``TestErrorDomain`` subclass of :cpp:class:`ara::core::ErrorDomain` is created, to validate the use-cases
          from an end-user perspective as defined in the :ref:`Adaptive Platform Core specification <custom_errdomain>`.
        - This is also documented in the :ref:`Product Documentation section <howto_error_domains>`.

    **Test Design:**

        - Create a custom ``TestErrorDomain`` class, that inherits from :cpp:class:`ara::core::ErrorDomain` and define
          some test attribute values
        - Use the ``TestErrorDomain`` instance to perform different validation operations on it

    **Expected Result:**

        - All test-cases must pass successfully, without any errors reported.
        - The regular expression assertions against the control test set of regex patterns mentioned in the
          ``test_errordomain.py`` file must succeed, after being captured on console.

    Test-Cases
    ^^^^^^^^^^

    **Test Case:** *TestErrorDomain Usage*

    **Verifies:**
        - [:need:`SWS_CORE_00110`] Create a custom ``TestErrorDomain`` test sub-class of ``ara::core::ErrorDomain``
        - [:need:`SWS_CORE_00601`] Create a custom ``TestException`` test sub-class of ``ara::core::Exception``
        - [:need:`SWS_CORE_00501`] Create a custom ``TestErrc`` test sub-class

    Verify all requirements of the members + methods + global overloads of the above classes.

    ========= ============================================== ========================================
    Test Step  Description                                   Expected Result
    ========= ============================================== ========================================
        1     PyTest framework is used to implement tests.   All test-cases must pass successfully,
              Run command "pytest -rP"                       without any errors reported.
    ========= ============================================== ========================================


Test Results
------------

.. test-file:: TestErrorDomain_BT test-results
   :id: BT_TESTFILE_TESTERRORDOMAIN
   :file: _test_reports/bt_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT

Test Execution Logs
-------------------

.. include:: ../../../_test_reports/bt_reports/pytest_execution_report.xml
   :literal:
