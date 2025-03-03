rte_CT
******

Test Specifications
-------------------

.. include:: common_test_preparation_test_environment.rst

*Test techniques rationale:*
    - **equivalence class testing** is applicable, RTE methods are tested for a group of different subscribers.
    - **boundary testing method** is not applicable, no superior or inferior limits involved in testing.
    - **requirement based method** is not applicable, no requirements defined for RTE in PIPC
    - **interface testing** is applicable, different methods on sockets and client objects are tested from the API.

.. doxygengroup:: CT_rte_ProviderEndpoint_Tests
    :project: PIPC

.. doxygengroup:: CT_rte_User_Tests
    :project: PIPC

.. doxygengroup:: CT_rte_UserEndpoint_Tests
    :project: PIPC

Test Results
------------

.. test-file:: CT_rte_Tests Results
     :file: _test_reports/_ct_reports/rte_CT_[rte_CT]_report.xml
     :id: CT_rte_Results
     :auto_suites:
     :auto_cases:
