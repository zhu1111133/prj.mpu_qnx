BT_sd_check_peer_uid
********************

Member description
------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**
    The main scope of this BT is to check that the correct UID is set on publisher and subscriber side. 
    We expect that the return value of the *getPeerUID* is the same one that was already set. This is tested in network\/Socket_UT
    As such, boundary testing is not in scope of this BT.

**Test techniques rationale:**
    - **equivalence classes testing** is applicable, two partition identified, valid and not valid values for UID, valid values are in scope of this BT
    - **boundary testing** is not applicable, no boundary testing in scope of this BT.
    - **requirement based testing** is not applicable, no requirements traced here, but they are tested in COM
    - **interface testing** is applicable 

**For more detailed test techniques rationale please see below in each doxygengroup, the extended rationale**

.. doxygengroup:: BT_sd_check_peer_uid_publisher_Tests
    :project: PIPC

.. doxygengroup:: BT_sd_check_peer_uid_subscriber_Tests
    :project: PIPC

Test Results
------------

.. test-file:: BT_sd_check_peer_uid_publisher_Tests Results
    :file: _test_reports/_bt_reports/sd_check_peer_uid_BT_[sd_check_peer_uid_BT_publisher]_report.xml
    :id: BT_sd_check_peer_uid_publisher_Tests_Results
    :auto_suites:
    :auto_cases:

.. test-file:: BT_sd_check_peer_uid_subscriber_Tests Results
    :file: _test_reports/_bt_reports/sd_check_peer_uid_BT_[sd_check_peer_uid_BT_subscriber]_report.xml
    :id: BT_sd_check_peer_uid_subscriber_Tests_Results
    :auto_suites:
    :auto_cases: