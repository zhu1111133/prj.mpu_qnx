Daemon_BT
*********

Sequence diagram
----------------

**Single client**

.. uml:: Daemon_BT/RegisterMaxUsersForProviderSingleClientTestSequence.puml

**Multiple clients**

.. uml:: Daemon_BT/RegisterMaxUsersForProviderMultiClientTestSequence.puml

Member description
------------------

.. include::  common_test_preparation_test_environment.rst

**Test Design**

    Start the PIPC Daemon. Then register and unregister multiple apps and check for success.
    For testing purposes, the superior limit of users per provider is involved, to check the behaviour
    in this extreme case.


*Test techniques rationale:*

    - **equivalence class testing** is applicable, different cases are tested, such as maximum users per provider (single and multi client), also too many users per provider. See extended rationale for details.
    - **boundary testing method** is applicable, superior limit value is involved in the tests, for the number of users on the same provider. See extended rational.
    - **requirements based testing** is applicable. See corresponding diagrams.
    - **interface testing** is applicable, methods related to different app containers are tested.

*Extended test techniques rationale*

    - pipc::transport::Port pipc::transport::PtmpLayer::getSrcPort() const
        - equivalence class testing: applicable. identified equi classes:
            - transport::INVALID_PORT : this one is returned when no more ports are available (value 32627 is reached and crossed) 
            - the port value :  a valid point indicates that a registration of the user was successful. 
        
          In this BT, only first case is included. The second case is included in BT field loan for example.
        - boundary testing: applicable. This BT has in its scope to test various scenarios, that are mainly referring to:
            - register the maximum number of users for one provider with one client
            - register the maximum number of users for one provider with multiple clients
            - register too many users for one provider

        - requirements testing: not applicable. They are checked in COM.
        - interface testing: applicable. The result of the function is checked.

.. doxygengroup:: BT_Daemon_Client_A_Tests
    :project: PIPC

.. doxygengroup:: BT_Daemon_Client_B_Tests
    :project: PIPC

Test Results
-------------

.. test-file:: BT_Daemon_Client_A_Tests Results
     :file: _test_reports/_bt_reports/daemon_BT_[daemon_BT_client_a]_report.xml
     :id: BT_Daemon_Client_A_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: BT_Daemon_Client_B_Tests Results
     :file: _test_reports/_bt_reports/daemon_BT_[daemon_BT_client_b]_report.xml
     :id: BT_Daemon_Client_B_Tests_Results
     :auto_suites:
     :auto_cases:
