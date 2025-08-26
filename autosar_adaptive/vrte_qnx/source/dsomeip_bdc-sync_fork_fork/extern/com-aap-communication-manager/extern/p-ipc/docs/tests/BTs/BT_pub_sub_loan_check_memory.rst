BT_Pub_Sub_Loan_Check_Memory
*****************************

Member description
------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**
     Testing that two pub process can process the connection requests from two subscribers, then data can be sent from pub to sub using LoanedPtrSample.
     Also before sending the data over to the subscriber, checks the size of the file associated with the publisher shared memory.
     The main scope of this BT is to check that the correct memory is allocated for the publishers and subscribers, hence the usage of LoanedPtrSample

**Test techniques rationale**
     - **equivalence classes method** is applicable because we use different values when sending using LoanedPtrSample and we use different number of slots (10 and 20)
     - **interface method** is applicable because we are checking the functions of the pub_sub components
     - **boundary testing method** is not applicable, no boundary testing in scope of this BT.
     - **requirement based method** is not applicable, no requirements traced here

**For more detailed test techniques rationale please see below in each doxygengroup, the extended rationale**

.. doxygengroup:: Pub_sub_loan_check_memory_BT_publisher_a_Tests
     :project: PIPC

.. doxygengroup:: Pub_sub_loan_check_memory_BT_publisher_b_Tests
     :project: PIPC

.. doxygengroup:: Pub_sub_loan_check_memory_BT_subscriber_c_Tests
     :project: PIPC

.. doxygengroup:: Pub_sub_loan_check_memory_BT_subscriber_d_Tests
     :project: PIPC

Test Results
-------------

.. test-file:: Pub_sub_loan_check_memory_BT_publisher_a_Tests Results
     :file: _test_reports/_bt_reports/pub_sub_loan_check_memory_BT_[pub_sub_loan_check_memory_BT_publisher_a]_report.xml
     :id: Pub_sub_loan_check_memory_BT_publisher_a_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: Pub_sub_loan_check_memory_BT_publisher_b_Tests Results
     :file: _test_reports/_bt_reports/pub_sub_loan_check_memory_BT_[pub_sub_loan_check_memory_BT_publisher_b]_report.xml
     :id: Pub_sub_loan_check_memory_BT_publisher_b_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: Pub_sub_loan_check_memory_BT_subscriber_c_Tests Results
     :file: _test_reports/_bt_reports/pub_sub_loan_check_memory_BT_[pub_sub_loan_check_memory_BT_subscriber_c]_report.xml
     :id: Pub_sub_loan_check_memory_BT_subscriber_c_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: Pub_sub_loan_check_memory_BT_subscriber_d_Tests Results
     :file: _test_reports/_bt_reports/pub_sub_loan_check_memory_BT_[pub_sub_loan_check_memory_BT_subscriber_d]_report.xml
     :id: Pub_sub_loan_check_memory_BT_subscriber_d_Tests_Results
     :auto_suites:
     :auto_cases: