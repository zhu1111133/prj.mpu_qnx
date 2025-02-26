BT_Pub_Sub_Loan_MaxSampleCount
******************************

Member description
------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**

    This test is a test to check that the publisher subscriber mechanism works and slow event
    receivers behave as expected. A slow event receiver shall not block any other subscriber
    from receiving new samples, but some events won't be received by it and will be dropped.

    FMEA_REF: 5_Failures_Mitigation
    Function 7: Send events to 1 or n receivers
    Failure: System Error
    Description: Receiver of event is too slow, pipc queue is full.

*Test techniques rationale:*

    - **equivalence class testing** is applicable. Due to the test goal of this BT, identified equivalence classes are about sending and receiving samples with the slow event receiver mechanism. See extended test case specific rational.
    - **boundary testing method** is applicable. maxSampleCount is used in the configuration of the subscriber/publisher.
    - **requirements based testing** is not applicable, no specific requirements are defined.
    - **interface testing** is applicable, methods of pub sub components are checked.

    - network::Socket / transport::Msg_Dispatcher / network::Listener classes and methods: these are useful for facilitating the proper environment for the BT. They are not directly tested in the BT. They are tested in the corresponding UT (Socket_UT, Listener_UT, MsgDispatcher_UT).

.. doxygengroup:: BT_pub_sub_loan_maxSampleCount_publisher_a_Tests
    :project: PIPC

.. doxygengroup:: BT_pub_sub_loan_maxSampleCount_subscriber_b_Tests
    :project: PIPC

.. doxygengroup:: BT_pub_sub_loan_maxSampleCount_subscriber_c_Tests
    :project: PIPC

.. doxygengroup:: BT_pub_sub_loan_maxSampleCount_subscriber_d_Tests
    :project: PIPC

.. doxygengroup:: BT_pub_sub_loan_maxSampleCount_subscriber_e_Tests
    :project: PIPC

Test Results
------------

.. test-file:: BT_pub_sub_loan_maxSampleCount_publisher_a_Tests Results
     :file: _test_reports/_bt_reports/pub_sub_loan_maxSampleCount_BT_[pub_sub_loan_maxSampleCount_BT_publisher_a]_report.xml
     :id: BT_pub_sub_loan_maxSampleCount_publisher_a_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: BT_pub_sub_loan_maxSampleCount_subscriber_b_Tests Results
     :file: _test_reports/_bt_reports/pub_sub_loan_maxSampleCount_BT_[pub_sub_loan_maxSampleCount_BT_subscriber_b]_report.xml
     :id: BT_pub_sub_loan_maxSampleCount_subscriber_b_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: BT_pub_sub_loan_maxSampleCount_subscriber_c_Tests Results
     :file: _test_reports/_bt_reports/pub_sub_loan_maxSampleCount_BT_[pub_sub_loan_maxSampleCount_BT_subscriber_c]_report.xml
     :id: BT_pub_sub_loan_maxSampleCount_subscriber_c_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: BT_pub_sub_loan_maxSampleCount_subscriber_d_Tests Results
     :file: _test_reports/_bt_reports/pub_sub_loan_maxSampleCount_BT_[pub_sub_loan_maxSampleCount_BT_subscriber_d]_report.xml
     :id: BT_pub_sub_loan_maxSampleCount_subscriber_d_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: BT_pub_sub_loan_maxSampleCount_subscriber_e_Tests Results
     :file: _test_reports/_bt_reports/pub_sub_loan_maxSampleCount_BT_[pub_sub_loan_maxSampleCount_BT_subscriber_e]_report.xml
     :id: BT_pub_sub_loan_maxSampleCount_subscriber_e_Tests_Results
     :auto_suites:
     :auto_cases:
