BT_Rpc_Loan_FF
***************

Test Specifications
-------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**
    Scope of this test is to check how rpc fire and forget works in pipc, it contains 2 clients and tests a
    simple pattern of connect -> request -> no response sent back to the client. A request is sent by this client
    to the server and the client expects no response back from the server. The test finishes
    when the server process is done processing the requests, as such, due to the design of the test, no equivalence classes can be used here
    and boundary testing is not in scope of this test

**Test techniques rationale:**
    - **equivalence classes method** is not applicable, no partitions identified here
    - **interface method** is applicable because RPC Fire and Forget communication is tested here
    - **boundary testing method** is not applicable, no boundary testing in scope of this BT.
    - **requirement based method** is not applicable because requirements are not present

**For more detailed test techniques rationale please see below in each doxygengroup, the extended rationale**

.. doxygengroup:: BT_server_a_rpc_loan_ff_Tests
    :project: PIPC

.. doxygengroup:: BT_client_b_rpc_loan_ff_Tests
    :project: PIPC

.. doxygengroup:: BT_client_c_rpc_loan_ff_Tests
    :project: PIPC

Test Results
------------

.. test-file:: BT_server_a_rpc_loan_ff_Tests Results
     :file: _test_reports/_bt_reports/rpc_loan_ff_BT_[rpc_loan_ff_BT_server_a]_report.xml
     :id: BT_server_a_rpc_loan_ff_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: BT_client_b_rpc_loan_ff_Tests Results
     :file: _test_reports/_bt_reports/rpc_loan_ff_BT_[rpc_loan_ff_BT_client_b]_report.xml
     :id: BT_client_b_rpc_loan_ff_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: BT_client_c_rpc_loan_ff_Tests Results
     :file: _test_reports/_bt_reports/rpc_loan_ff_BT_[rpc_loan_ff_BT_client_c]_report.xml
     :id: BT_client_c_rpc_loan_ff_Tests_Results
     :auto_suites:
     :auto_cases:
