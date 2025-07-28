e2e_UT
******

Test Specifications
-------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**

    Scope of this test is to check the behavior in different cases (on both valid or invalid scenarios) of the objects of
    the tested Integral class. This class is parametrized (uses a template), representing the type of the field that is being
    manipulated inside the object. Various scenarios for creating and copying the objects are tested.
    
*Test techniques rationale:*
       - **equivalence class testing** is applicable. For the scope of this UT, where the get method is called under different scenarios, there can be identified multiple partitions. See extended rational.
       - **boundary testing method** is not applicable, it's not in the scope of current test.
       - **requirement based method** is not applicable, this is a Unit Test
       - **interface testing** is applicable, different methods on Integral objects are used.

.. doxygengroup:: IntegralInverseProtected_UT_Tests
    :project: PIPC

.. doxygengroup:: IntegralUnprotected_UT_Tests
    :project: PIPC

.. doxygengroup:: TypeInverseProtected_UT_Tests
    :project: PIPC

.. doxygengroup:: TypeUnprotected_UT_Tests
    :project: PIPC

Test Results
------------

.. test-file:: e2e_UT Results
     :file: _test_reports/_ut_reports/e2e_UT_report.xml
     :id: e2e_UT_Results
     :auto_suites:
     :auto_cases:
