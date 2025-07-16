BT_Pub_Sub
**********

Member description
------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**
    The PIPC Publish Subscribe communication features requires that a Publisher offers so that Subscribers are able to Subscribe. The sequence to establish the communication between Publisher and Subscriber is handled by the PIPC stack, the user activates it by call Pubsliher.startOffer and Subscriber.subscribe(...).
    The goal of this test is, that establishing such a connection works successfully. The test assumes that a user does everything correct and fulfills the expected usage sequence. The environment is assumed to work as expected. 

**Test techniques rationale:**
    - **equivalence classes method** is applicable because we send different values to the subscribers (42 and 43) and two different subscribers(same class, two instances with different configuration)
    - **interface method** is applicable because we are checking the functions of the pub_sub components
    - **boundary testing method** is not applicable, no boundary testing in scope of this BT.
    - **requirement based method** is not applicable, no requirements traced here

**For more detailed test techniques rationale please see below in each doxygengroup, the extended rationale**

.. doxygengroup:: BT_Pub_Sub_Publisher_Tests
    :project: PIPC

.. doxygengroup:: T_PubSub_Subscriber_b_Tests
    :project: PIPC

.. doxygengroup:: T_PubSub_Subscriber_c_Tests
    :project: PIPC

Test Results
-------------

.. test-file:: BT_Pub_Sub_Publisher_Tests Results
     :file: _test_reports/_bt_reports/pub_sub_BT_[pub_sub_BT_publisher_a]_report.xml
     :id: BT_Pub_Sub_Publisher_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: T_PubSub_Subscriber_b_Tests Results
     :file: _test_reports/_bt_reports/pub_sub_BT_[pub_sub_BT_subscriber_b]_report.xml
     :id: T_PubSub_Subscriber_b_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: T_PubSub_Subscriber_c_Tests Results
     :file: _test_reports/_bt_reports/pub_sub_BT_[pub_sub_BT_subscriber_c]_report.xml
     :id: T_PubSub_Subscriber_c_Tests_Results
     :auto_suites:
     :auto_cases:
