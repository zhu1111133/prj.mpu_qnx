#########################
GrantStore Component Test
#########################
   
   The grantstore Component realizes the  interfaces for maintaining and checking the grants.This acts like PDP .
   These interfaces are already tested as part iam grantstore which is linked in the test spec.
   Thus a component test would be a duplication of the already existing unit tests.
   Instead of creating these duplicates, we re-use the existing unit tests. 

.. test_spec:: CIam_Fixture
   :status: accepted
   :id: TS_COMPONENT_GRANTSTORE
   :tests: SC_IAM_GRANT_STORE
   :links: TS_UT_GRANTSTORE

*********************************
GrantStore Component Test results
*********************************
    

.. test-file:: GRANTSTORE_CT
     :file: _ut/_test_reports/ut_reports/grantstore_UT_report.xml
     :id: GRANTSTORE_CT_RESULTS
     :auto_suites:
     :auto_cases: