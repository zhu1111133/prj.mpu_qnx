BT_LinuxUds
***********

Test Specifications
-------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**
    These binary tests verify the ACL rights management in combination
    with the send and receive functions of the PIMP socket.
    The daemon application creates a UNIX socket that can be used by
    the two client applications to register themselves as communication
    partners.

    .. uml:: BT_LinuxUds/01_uds_server_setup.puml

    During registration of the first client a PIMP socket is created.
    Depending on the actual test case different ACL permissions are set
    for the user the connecting client is running under. As a result
    the connection establishment to the PIMP socket might fail.

    .. uml:: BT_LinuxUds/02_first_client_connects.puml

    For each new connection, the daemon adds a set of predefined ACL
    permissions for the user the connecting client is running under.

    .. uml:: BT_LinuxUds/03_second_client_connects.puml

    Finally, the clients communicate.

**Test techniques rationale:**
    - **equivalence classes method** is applicable, valid and not valid values of credentials are tested here
    - **boundary testing method** is not applicable, no boundary testing in scope of this BT.
    - **requirement based method** is applicable due to the presence of uml diagrams driving the test scenario
    - **interface method** is not applicable because not all the functions of the interface are called (missing call of getPid, although this is tested in UdsConnection_UT.cpp)

**For more detailed test techniques rationale please see below in each doxygengroup, the extended rationale**

.. doxygengroup:: BT_LinuxUds_Daemon_Tests
    :project: PIPC

.. doxygengroup:: BT_LinuxUds_Client_A_Tests
    :project: PIPC

.. doxygengroup:: BT_LinuxUds_Client_B_Tests
    :project: PIPC

Test Results
------------

**TODO:** Test results are not linked right now because the pipeline does not
consider tests running only in Linux.

.. .. test-file:: BT_LinuxUds_Daemon Results
..      :file: _test_reports/_bt_reports/linux_uds_BT_[linux_uds_BT_uds_daemon]_report.xml
..      :id: BT_LinuxUds_Daemon_Results
..      :auto_suites:
..      :auto_cases:

.. .. test-file:: BT_LinuxUds_Client_A Results
..      :file: _test_reports/_bt_reports/linux_uds_BT_[linux_uds_BT_uds_client_a]_report.xml
..      :id: BT_LinuxUds_Client_A_Results
..      :auto_suites:
..      :auto_cases:

.. .. test-file:: BT_LinuxUds_Client_B Results
..      :file: _test_reports/_bt_reports/linux_uds_BT_[linux_uds_BT_uds_client_b]_report.xml
..      :id: BT_LinuxUds_Client_B_Results
..      :auto_suites:
..      :auto_cases:
