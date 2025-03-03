###########################
grantrequest Component Test
###########################
   
   The grantrequest Component handles the Grant request (PIPC/Someip) and  Grant permission.
   These interfaces are already tested as part grantRequest_PIPC which is linked in the test spec.
   grantRequestSomeIP is not part of the scope.
   Thus a component test would be a duplication of the already existing unit tests.
   Instead of creating these duplicates, we re-use the existing unit tests. 

.. test_spec:: CgrantRequestPIPC_Fixture
   :status: accepted
   :id: TS_COMPONENT_GRANTREQUESTPIPC
   :tests: SC_IAM_GRANT_REQUEST, SC_IAM_GRANT
   :links: TS_UT_grantRequestPIPC

.. test_spec:: CgrantRequestSomeIP_Fixture
   :status: accepted
   :id: TS_COMPONENT_GRANTREQUESTSomeIP
   :tests: SC_IAM_GRANT_REQUEST, SC_IAM_GRANT
   :links: TS_UT_grantRequestSomeIP

***********************************
grantRequest Component Test results
***********************************
    

.. test-file:: GRANTREQUESTPIPC_CT
     :file: _ut/_test_reports/ut_reports/grantRequestPIPC_UT_report.xml
     :id: GRANTREQUESTPIPC_CT_RESULTS
     :auto_suites:
     :auto_cases:

.. test-file:: GRANTREQUESTSomeIP_CT
     :file: _ut/_test_reports/ut_reports/grantRequestSomeIP_UT_report.xml
     :id: GRANTREQUESTSomeIP_CT_RESULTS
     :auto_suites:
     :auto_cases: