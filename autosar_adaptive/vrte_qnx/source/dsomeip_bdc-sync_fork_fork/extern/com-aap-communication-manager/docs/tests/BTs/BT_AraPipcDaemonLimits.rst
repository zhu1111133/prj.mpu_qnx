BT_AraPipcDaemonLimits
**********************

This test suite is to verify the AraOnPipcDaemon's limits which are published in the known limitations (see: :doc:`../../product_documentation/known_limitations`) or are internal hard coded limits.

General Test Design
-------------------

BT_AraPipcDaemonLimits aims to test this limit by exceeding it via IPC-implicit/explicit and SOME/IP deployments. It consists of 4 applications:

- app3 which is the provider 
- app1 which is the IPC implicit binding
- app2 which is the IPC explicit binding
- app4 which is the SOME/IP binding

App3 offers a TestController service with implicit, explicit and SOME/IP bindings. The respective Apps subscribe to the TestController service with their above mentioned binding.

.. uml:: diagrams/BT_AraPipcDaemonLimits.plantuml

The following limits are tested:

- PIPC_MAX_USERS_PER_PROVIDER (MaxUsersPerProvider\_IPC\_{Implicit,Explicit.SomeIP})

.. doxygenpage:: BT_AraPipcDaemonLimits
    :project: VRTE

   
Test Results
-------------

.. test-file:: BT_AraPipcDaemonLimits app1 Results
     :file: _test_reports/_bt_reports/BT_AraPipcDaemonLimits_[BT_AraPipcDaemonLimits_app1_gtest]_report.xml
     :id: BT_AraPipcDaemonLimits_app1_RESULTS
     :auto_suites:
     :auto_cases:

.. test-file:: BT_AraPipcDaemonLimits app4 Results
     :file: _test_reports/_bt_reports/BT_AraPipcDaemonLimits_[BT_AraPipcDaemonLimits_app4_gtest]_report.xml
     :id: BT_AraPipcDaemonLimits_app4_RESULTS
     :auto_suites:
     :auto_cases:

.. test-file:: BT_AraPipcDaemonLimits app2 Results
     :file: _test_reports/_bt_reports/BT_AraPipcDaemonLimits_[BT_AraPipcDaemonLimits_app2_gtest]_report.xml
     :id: BT_AraPipcDaemonLimits_app2_RESULTS
     :auto_suites:
     :auto_cases:
