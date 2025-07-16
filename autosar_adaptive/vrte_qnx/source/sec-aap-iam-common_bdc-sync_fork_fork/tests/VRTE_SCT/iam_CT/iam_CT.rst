##################
IAM Component Test
##################
   
   The IAM Component realizes the  interfaces for initialising and Generating PIPC and SomeIP object
   These interfaces are already tested as part iam UT which is linked in the test spec.
   Thus a component test would be a duplication of the already existing unit tests.
   Instead of creating these duplicates, we re-use the existing unit tests. 

.. test_spec:: CIam_Fixture
   :status: accepted
   :id: TS_COMPONENT_IAM
   :tests: SC_IAM
   :links: TS_UT_IAM

**************************
IAM Component Test results
**************************
    

.. test-file:: IAM_CT
     :file: _ut/_test_reports/ut_reports/iam_UT_report.xml
     :id: IAM_CT_RESULTS
     :auto_suites:
     :auto_cases: