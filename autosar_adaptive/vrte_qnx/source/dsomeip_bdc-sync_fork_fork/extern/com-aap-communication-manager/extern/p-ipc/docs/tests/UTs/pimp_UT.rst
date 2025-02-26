Pimp_UT
*******

Test Specifications
-------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**
    Scope of this test is to check the behavior of following classes from pimp namespace: Queue, Queue in multithreaded environment, SeqAndCnt,
    Socket with notifier and Socket without notifier; in different test cases (valid or invalid values for input parameters).

**Test techniques rationale**
    - **equivalence classes testing** is applicable, different partitions identified, different types of values used
    - **interface testing** is applicable, all functions tested
    - **boundary testing** is applicable, please see extended rationale in each doxygengroup
    - **requirement based testing** is applicable, presence of SWS_PIPC_01000

**For more detailed test techniques rationale please see below in each doxygengroup, the extended rationale**

.. doxygengroup:: Queue_UT_Tests
    :project: PIPC

.. doxygengroup:: QueueMultithreading_UT_Tests
    :project: PIPC

.. doxygengroup:: SeqAndCnt_UT_Tests
    :project: PIPC

.. doxygengroup:: Socket_With_Notifier_UT_Test
    :project: PIPC

.. doxygengroup:: Socket_Without_Notifier_UT_Test
    :project: PIPC

Test Results
------------

.. test-file:: Pimp_UT Results
     :file: _test_reports/_ut_reports/pimp_UT_report.xml
     :id: Pimp_UT_Results
     :auto_suites:
     :auto_cases:
