BT_sd_multi_pub_sub
*******************

Member description
------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**

    Main scope of this test is to check the normal functioning of pub_sub, this means that the publisher and subscribers can register successfully,
    all required resources are allocated after the registration and the subscribers can successfully subscribe the publisher. As such, we are running one publisher process and
    one subscriber process, the latter having 5 threads that run subscriber instances. Due to the design of the test, boundary testing
    method is out of scope, no boundaries are checked here.

**Test techniques rationale:**

    - **equivalence classes testing** is applicable, two partitions identified, *valid values* and *invalid values*, the latter being out of scope for this BT
    - **boundary testing** is not applicable, no boundary testing in scope of this BT.
    - **requirement based testing** is not applicable, no requirements traced here, but they are tested in COM
    - **interface testing** is applicable, public functions are tested, more extensive testing in Daemon_UT, Pub_Sub_UT and Runtime_UT

**For more detailed test techniques rationale please see below in the doxygengroups, the extended rationale**

.. doxygengroup:: BT_SD_Multi_Pub_Sub_Publisher_Tests
    :project: PIPC

.. doxygengroup:: BT_SD_Multi_Pub_Sub_Subscriber_Tests
    :project: PIPC

Test Results
------------

.. test-file:: BT_SD_Multi_Pub_Sub_Publisher_Tests Results
    :file: _test_reports/_bt_reports/sd_multi_pub_sub_BT_[sd_multi_pub_sub_BT_publisher]_report.xml
    :id: BT_SD_Multi_Pub_Sub_Publisher_Tests_Results
    :auto_suites:
    :auto_cases:

.. test-file:: BT_SD_Multi_Pub_Sub_Subscriber_Tests Results
    :file: _test_reports/_bt_reports/sd_multi_pub_sub_BT_[sd_multi_pub_sub_BT_subscriber]_report.xml
    :id: BT_SD_Multi_Pub_Sub_Subscriber_Tests_Results
    :auto_suites:
    :auto_cases:
