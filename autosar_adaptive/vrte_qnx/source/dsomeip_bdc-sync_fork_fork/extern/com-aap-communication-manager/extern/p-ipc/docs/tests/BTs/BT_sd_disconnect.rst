BT_sd_disconnect
****************

Member description
------------------

**Test Preparation**
    Fixtures for running the BT are loaded normally from bt_run.py. No GTEST for publisher side.

**Test Environment**
    Build the test normally using conan, install the image and run the test with bt_setup.py.

**Test Design**
    The scope of this BT is to check the normal functioning of a subscriber with different functioning of providers.
    Following equivalence classes are identified for the provider:
    
    - normal functioning: provider comes online, sends data, disconnects normally, comes back online, sends data then finishes
    - abort: provider comes online, sends data, the process aborts, different process with same credentials starts, sends data then finishes

    The client is able to handle the data and the connections successfully without giving errors/terminating abruptly.

**Test techniques rationale:**
    - **equivalence classes testing** is applicable, two partitions identified, *normal functioning* and *the abort* of the provider processes
    - **boundary testing** is applicable, testing the behavior of pipc in corner cases of shutdown (aborting the app, restarting another app with same credentials).
    - **requirement based testing** is not applicable, no requirements traced here, but they are tested in COM
    - **interface testing** is applicable, public functions are tested, more extensive testing in Subscriber_UT

**For more detailed test techniques rationale please see below in the doxygengroup, the extended rationale**

.. doxygengroup:: BT_sd_disconnect_subscriber_Tests
    :project: PIPC

Test Results
------------

.. test-file:: BT_sd_disconnect_subscriber_Tests Results
    :file: _test_reports/_bt_reports/sd_disconnect_BT_[sd_disconnect_BT_subscriber]_report.xml
    :id: BT_sd_disconnect_subscriber_Tests_Results
    :auto_suites:
    :auto_cases:
