BT_sd_pub_sub_loan
******************

Member description
------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**
    This is a test where we check the communication between a publisher and a subscriber. The publisher starts offering services and a client 
    subscribes to it, then the publisher sends multiple loan messages and subscriber receives them successfully.

**Test techniques rationale:**
    - **equivalence classes method** is not applicable, equivalence testing is not in scope of this BT.
    - **interface method** is applicable because we are checking the functions of the pub_sub components.
    - **boundary testing method** is not applicable, no boundary testing in scope of this BT.
    - **requirement based method** is not applicable, no requirements traced here, but they are tested in COM.

**For more details concerning the methods that are being tested, please see extended rationale below**

.. doxygengroup:: BT_SD_Pub_Sub_Loan_Subscriber_Test
    :project: PIPC

.. doxygengroup:: BT_SD_Pub_Sub_Loan_Publisher_Test
    :project: PIPC

Test Results
-------------

.. test-file:: SD_Pub_Sub_Loan_Publisher_Test Result
     :file: _test_reports/_bt_reports/sd_pub_sub_loan_BT_[sd_pub_sub_loan_BT_publisher]_report.xml
     :id: SD_Pub_Sub_Loan_Publisher_Results
     :auto_suites:
     :auto_cases:

.. test-file:: SD_Pub_Sub_Loan_Subscriber_Test Result
     :file: _test_reports/_bt_reports/sd_pub_sub_loan_BT_[sd_pub_sub_loan_BT_subscriber]_report.xml
     :id: SD_Pub_Sub_Loan_Subscriber_Results
     :auto_suites:
     :auto_cases: