BT_Pimp_MultiProducer
*********************

Member description
------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**
    This is a test in which it is checked that a single client can receive data (numbers from 0 to 3000000) with 3 different partitions (0 to 1000000, 1000000 to 2000000, 2000000 to 3000000)
    from 3 different producers using PIMP (Paranoid Interprocess Message Passing) sockets. The main focus of this test is to check the PIMP sockets functioning, as such, no boundaries can be applied to
    the already identified partitions

**Test techniques rationale:**
    - **equivalence classes method** is applicable because we send values between 0 and 3000000 (different partitions, 0 to 1000000, 1000000 to 2000000, 2000000, to 3000000)
    - **boundary testing method** is not applicable, no boundary testing in scope of this BT.
    - **requirement based method** is not applicable, no requirements traced here, they are tested in COM
    - **interface method** is applicable because we are checking the functions of the pub_sub and pimp components (although not all functions are tested here, missing wait() and notifySelf(), for more extensive testing please see Pimp_UT)

**For more detailed test techniques rationale please see below in each doxygengroup, the extended rationale**

.. doxygengroup:: T_PimpMultiProducer_Consumer_a_Tests
    :project: PIPC

.. doxygengroup:: T_PimpMultiProducer_Producer_a_Tests
    :project: PIPC

.. doxygengroup:: T_PimpMultiProducer_Producer_b_Tests
    :project: PIPC

.. doxygengroup:: T_PimpMultiProducer_Producer_c_Tests
    :project: PIPC

Test Results
-------------

.. test-file:: T_PimpMultiProducer_Consumer_a_Tests Results
     :file: _test_reports/_bt_reports/pimp_multiproducer_BT_[pimp_multiproducer_BT_consumer_a]_report.xml
     :id: T_PimpMultiProducer_Consumer_a_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: T_PimpMultiProducer_Producer_a_Tests Results
     :file: _test_reports/_bt_reports/pimp_multiproducer_BT_[pimp_multiproducer_BT_producer_a]_report.xml
     :id: T_PimpMultiProducer_Producer_a_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: T_PimpMultiProducer_Producer_b_Tests Results
     :file: _test_reports/_bt_reports/pimp_multiproducer_BT_[pimp_multiproducer_BT_producer_b]_report.xml
     :id: T_PimpMultiProducer_Producer_b_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: T_PimpMultiProducer_Producer_c_Tests Results
     :file: _test_reports/_bt_reports/pimp_multiproducer_BT_[pimp_multiproducer_BT_producer_c]_report.xml
     :id: T_PimpMultiProducer_Producer_c_Tests_Results
     :auto_suites:
     :auto_cases:

