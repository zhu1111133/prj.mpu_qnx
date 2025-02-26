BT_Pub_Sub_Loan
***************

Member description
------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**
    Testing that one pub process can process the connection requests from two subscribers, then data can be sent from pub to sub using LoanedPtrSample.
    The main scope of this BT is to check that the clients can receive data from the publisher using LoanedPtrSample, boundary testing is out of scope.

**Test techniques rationale:**
    - **equivalence classes method** is applicable because we send different values to the subscribers (size_t from 0 to 5) and because we have two different subscribers(same class, two instances with different configuration)
    - **interface method** is applicable because we are checking the functions of the pub_sub components
    - **boundary testing method** is not applicable, no boundary testing in scope of this BT.
    - **requirement based method** is not applicable, no requirements trace

**For more detailed test techniques rationale please see below in each doxygengroup, the extended rationale**

.. doxygengroup:: Pub_sub_loan_IT_publisher_a_Tests
    :project: PIPC

.. doxygengroup:: Pub_sub_loan_IT_subscriber_b_Tests
    :project: PIPC

.. doxygengroup:: Pub_sub_loan_IT_subscriber_c_Tests
    :project: PIPC

Test Results
------------

.. test-file:: Pub_sub_loan_IT_publisher_a_Tests Results
     :file: _test_reports/_bt_reports/pub_sub_loan_BT_[pub_sub_loan_BT_publisher_a]_report.xml
     :id: Pub_sub_loan_IT_publisher_a_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: Pub_sub_loan_IT_subscriber_b_Tests Results
     :file: _test_reports/_bt_reports/pub_sub_loan_BT_[pub_sub_loan_BT_subscriber_b]_report.xml
     :id: Pub_sub_loan_IT_subscriber_b_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: Pub_sub_loan_IT_subscriber_c_Tests Results
     :file: _test_reports/_bt_reports/pub_sub_loan_BT_[pub_sub_loan_BT_subscriber_c]_report.xml
     :id: Pub_sub_loan_IT_subscriber_c_Tests_Results
     :auto_suites:
     :auto_cases:          