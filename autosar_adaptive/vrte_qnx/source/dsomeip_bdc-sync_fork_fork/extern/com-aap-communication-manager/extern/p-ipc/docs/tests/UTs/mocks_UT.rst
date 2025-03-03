mocks
*****

Test Specifications
-------------------

.. include:: common_test_preparation_test_environment.rst

The test is about testing the the mocks of the original classes are complete and correct. Thus, no detailed extended rationale for this test.

*Test techniques rationale:*
       - **equivalence class testing** is not applicable, only getters are tested.
       - **boundary testing method** is not applicable, no specific values limits are used here
       - **requirement based method** is not applicable, this is a Unit Test
       - **interface testing** is not applicable, just mocked methods are tested.

.. doxygengroup:: Mock_MappedPtr_UT_Tests
    :project: PIPC

.. doxygengroup:: Mock_SocketWithNotifier_UT_Tests
    :project: PIPC

.. doxygengroup:: Mock_SocketWithoutNotifier_UT_Tests
    :project: PIPC


Test Results
------------

.. test-file:: mocks_UT Results
     :file: _test_reports/_ut_reports/mocks_UT_report.xml
     :id: mocks_UT_Results
     :auto_suites:
     :auto_cases:
