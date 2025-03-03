Pipc_Sa_BT
**********

Sequence Diagrams
-----------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**
    These tests check the Socket and MappedPtr classes that are included
    in the PIPC-SA library.
    The server creates the Socket or MappedPtr, the client connects and
    data is exchanged.

**Test techniques rationale:**
    - **equivalence classes method** is not applicable, no partitions identified here, only one value is sent, 42, and the scope of the BT is to test PIPC-SA
    - **interface method** is applicable because PIPC Stand-Alone interface is tested
    - **boundary testing method** is not applicable, no boundary testing in scope of this BT.
    - **requirement based method** is applicable because requirements are present

**For more detailed test techniques rationale please see below in each doxygengroup, the extended rationale**

For MappedPtr test:

.. uml:: Pipc_Sa_BT/MappedPtrTestSequence.puml

For Socket test:

.. uml:: Pipc_Sa_BT/SocketTestSequence.puml

Test Specifications
-------------------

.. doxygengroup:: BT_Pipc_Sa_Server_Tests
    :project: PIPC

.. doxygengroup:: BT_Pipc_Sa_Client_Tests
    :project: PIPC

.. doxygengroup:: BT_Pipc_Sa_Server_Daemon_Tests
    :project: PIPC

Test Results
------------

.. test-file:: BT_Pipc_Sa_Server_Tests Results
     :file: _test_reports/_bt_reports/pipc_sa_BT_[pipc_sa_BT_server]_report.xml
     :id: BT_Pipc_Sa_Server_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: BT_Pipc_Sa_Client_Tests Results
     :file: _test_reports/_bt_reports/pipc_sa_BT_[pipc_sa_BT_client]_report.xml
     :id: BT_Pipc_Sa_Client_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: BT_Pipc_Sa_Server_Daemon_Tests Results
     :file: _test_reports/_bt_reports/pipc_sa_BT_[pipc_sa_BT_server_daemon]_report.xml
     :id: BT_Pipc_Sa_Server_Daemon_Tests_Results
     :auto_suites:
     :auto_cases:
