BT_sd_rpc_loan_abort
********************

Member description
------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**
    This test checks whether rpc works after an abort. It consists of 2 applications which have a server and client each.

**Test techniques rationale:**
    The test methods for rpc are present in other UTs/BTs. Here we test a specific corner case of rpc communication.

.. doxygengroup:: BT_sd_rpc_loan_abort_Tests
    :project: PIPC

Test Results
-------------

.. test-file:: BT_sd_rpc_loan_abort_app1_Test Results
     :file: _test_reports/_bt_reports/sd_rpc_loan_abort_BT_[sd_rpc_loan_abort_BT_app1]_report.xml
     :id: BT_sd_rpc_loan_abort_app1_Results
     :auto_suites:
     :auto_cases:

.. test-file:: BT_sd_rpc_loan_abort_app2_2_Test Results
     :file: _test_reports/_bt_reports/sd_rpc_loan_abort_BT_[sd_rpc_loan_abort_BT_app2_2]_report.xml
     :id: BT_sd_rpc_loan_abort_app2_2_Test_Results
     :auto_suites:
     :auto_cases: