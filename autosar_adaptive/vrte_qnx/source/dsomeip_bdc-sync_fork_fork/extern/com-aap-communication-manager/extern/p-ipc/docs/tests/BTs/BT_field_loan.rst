BT_field_loan
*************

Member description
------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**

    The publisher application offers a field at startup. 
    Afterwards, the test design involves two subscribers that send the subscribe(..) to the field publisher.
    Due to the behavior of fields, each subscriber expects an initial sample after a successful subscribe, a
    so called initial event shall be sent by the field publisher. In addition to the initial event, the subscribers
    wait for other samples to be received.

*Test techniques rationale:*

    - **equivalence class testing** is applicable. Due to the test goal of this BT, identified equivalence classes are about sending and receiving samples. See extended test case specific rational.
    - **boundary testing method** is not applicable. No superior or inferior limits involved for testing.
    - **requirements based testing** is not applicable, no specific requirements are defined.
    - **interface testing** is applicable, methods of pub sub components are checked.

    - network::Socket / transport::Msg_Dispatcher / network::Listener classes and methods: these are useful for facilitating the proper environment for the BT. They are not directly tested in the BT. They are tested in the corresponding UT (Socket_UT, Listener_UT, MsgDispatcher_UT).


.. doxygengroup:: BT_field_loan_publisher_a_Tests
    :project: PIPC

.. doxygengroup:: BT_field_loan_subscriber_b_Tests
    :project: PIPC

.. doxygengroup:: BT_field_loan_subscriber_c_Tests
    :project: PIPC

Test Results
------------

.. test-file:: BT_field_loan_publisher_a_Tests Results
     :file: _test_reports/_bt_reports/field_loan_BT_[field_loan_BT_publisher_a]_report.xml
     :id: BT_field_loan_publisher_a_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: BT_field_loan_subscriber_b_Tests Results
     :file: _test_reports/_bt_reports/field_loan_BT_[field_loan_BT_subscriber_b]_report.xml
     :id: BT_field_loan_subscriber_b_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: BT_field_loan_subscriber_c_Tests Results
     :file: _test_reports/_bt_reports/field_loan_BT_[field_loan_BT_subscriber_c]_report.xml
     :id: BT_field_loan_subscriber_c_Tests_Results
     :auto_suites:
     :auto_cases:
