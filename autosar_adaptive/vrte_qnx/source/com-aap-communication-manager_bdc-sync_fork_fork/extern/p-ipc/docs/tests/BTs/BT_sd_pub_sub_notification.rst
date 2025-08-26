BT_sd_pub_sub_notification
**************************

Member description
------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**
   In this test we verify that the publisher and subscriber can register successfully, all required resources are allocated after the registration and that the subscriber can subscribe to the publisher.

**Test techniques rationale:**
    - **equivalence classes method** is applicable because we test different state of subscription for client.
    - **interface method** is applicable because we are checking the functions of the pub_sub components.
    - **boundary testing method** is not applicable, no boundary testing in scope of this BT.
    - **requirement based method** is not applicable, no requirements traced here, but they are tested in COM.

**For more details concerning the methods that are being tested, please see extended rationale below**

.. doxygengroup:: BT_SD_Pub_Sub_Notification_Publisher_Tests
    :project: PIPC

.. doxygengroup:: BT_SD_Pub_Sub_Notification_Subscriber_Tests
    :project: PIPC

Test Results
-------------

.. test-file:: SD_Pub_Sub_Notification_Publisher_Test Results
    :file: _test_reports/_bt_reports/sd_pub_sub_notification_BT_[sd_pub_sub_notification_BT_publisher]_report.xml
    :id: SD_Pub_Sub_Notification_Publisher_Results
    :auto_suites:
    :auto_cases:

.. test-file:: SD_Pub_Sub_Notification_Subscriber_Test Results
    :file: _test_reports/_bt_reports/sd_pub_sub_notification_BT_[sd_pub_sub_notification_BT_subscriber]_report.xml
    :id: SD_Pub_Sub_Notification_Subscriber_Results
    :auto_suites:
    :auto_cases: