Psx_acl_UT
**********

Test Specifications
-------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**

    Main scope of this UT is to check AccessControlList functionality.

**Test techniques rationale**

    - **equivalence classes testing** is applicable, different type of values are used/checked
    - **boundary testing** is applicable, added PIPC_MAX_PERMISSION_ENTRIES (68) then tried to add one more entry to overflow entriesCounter
    - **requirement based testing** is applicable, requirements are present
    - **interface testing** is applicable, the public functions of AccessControlList are tested

**For more detailed test techniques rationale please see below in each doxygengroup, the extended rationale**

.. doxygengroup:: AccessControlList_UT_Test
    :project: PIPC

Test Results
------------

.. test-file:: Psx_acl_UT Results
     :file: _test_reports/_ut_reports/psx_acl_UT_report.xml
     :id: Psx_acl_UT_Results
     :auto_suites:
     :auto_cases:
