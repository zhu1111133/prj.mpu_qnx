Network_UT
**********

Test Specifications
-------------------

.. include:: common_test_preparation_test_environment.rst

*Test techniques rationale:*
    - **equivalence class testing** is applicable. Equivalence classes are identified for the classes under test, see extended rationals.
    - **boundary testing** is not applicable. No superior or inferior limits are tested nor used to create typical scenarios.
    - **requirements based testing** is not applicable. The requirements are tested in COM.
    - **interface testing** is applicable. The public functions of the Socket, PtpLayer and Listener classes are tested.

.. doxygengroup:: Listener_UT_Test
    :project: PIPC

.. doxygengroup:: PtpLayer_UT_Test
    :project: PIPC

.. doxygengroup:: Socket_UT_Test
    :project: PIPC

.. doxygengroup:: TISocket_UT_Test
    :project: PIPC

Test Results
------------

.. test-file:: Network_UT Results
     :file: _test_reports/_ut_reports/network_UT_report.xml
     :id: Network_UT_Results
     :auto_suites:
     :auto_cases:
