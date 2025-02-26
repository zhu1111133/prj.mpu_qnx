BT_sd_rpc
*********

Member description
------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**
    This test checks how rpc works in pipc, it contains 2 clients and a server, and tests a simple connect-request-response pattern.
    The server starts offering services and two clients connect to the server. Each client sends a request to the server and the server sends back a response.

**Test techniques rationale:**
    - **equivalence classes method** applicable, we test method of precessing requests for empty and non-empty queue.
    - **interface method** is applicable because we are checking the functions of the RPC components.
    - **boundary testing method** is not applicable, no boundary testing in scope of this BT.
    - **requirement based method** is not applicable, no requirements traced here, but they are tested in COM.

**For more details concerning the methods that are being tested, please see extended rationale below**

.. doxygengroup:: BT_sd_rpc_server_a_Tests
    :project: PIPC

.. doxygengroup:: BT_sd_rpc_client_b_Tests
    :project: PIPC

.. doxygengroup:: BT_sd_rpc_client_c_Tests
    :project: PIPC

Test Results
-------------

.. test-file:: BT_sd_rpc_server_a_Test Results
     :file: _test_reports/_bt_reports/sd_rpc_BT_[sd_rpc_BT_server_a]_report.xml
     :id: BT_sd_rpc_server_a_Results
     :auto_suites:
     :auto_cases:

.. test-file:: BT_sd_rpc_client_b_Test Results
     :file: _test_reports/_bt_reports/sd_rpc_BT_[sd_rpc_BT_client_b]_report.xml
     :id: BT_sd_rpc_client_b_Results
     :auto_suites:
     :auto_cases:

.. test-file:: BT_sd_rpc_client_c_Test Results
     :file: _test_reports/_bt_reports/sd_rpc_BT_[sd_rpc_BT_client_c]_report.xml
     :id: BT_sd_rpc_client_c_Test_Results
     :auto_suites:
     :auto_cases: