BT_rpc_loan
***********

Member description
------------------

.. include:: common_test_preparation_test_environment.rst


**Test Design**

    Scope of this test is to test how rpc works in PIPC, it contains 2 clients and tests a
    simple pattern of connect - request - response. Request is sent to the server, and once
    a response is intercepted on the client side, the barrier is reached and the wait call
    does not block the current process anymore. This test involves the usage of loans.

*Test techniques rationale:*

    - **equivalence class testing** is applicable. Although this test is focusing mainly on how RPC pattern works in PIPC, there are some equi classes defined that are about sending and processing requests. Please see extended rationale for more information.
    - **boundary testing method** is applicable, since the maximum value allowed for loans number is used for constructing the client/server configuration.
    - **requirements based testing** is not applicable, no requirements defined for RPC
    - **interface testing** is applicable, methods of involving RPC and sockets are checked.

    - network\::Socket / transport\::Msg_Dispatcher / network\::Listener classes and methods: these are useful for facilitating the proper environment for the BT. They are not directly tested in the BT. They are tested in the corresponding UT (Socket_UT, Listener_UT, MsgDispatcher_UT).

.. doxygengroup:: BT_rpc_loan_client_b_Tests
    :project: PIPC

.. doxygengroup:: BT_rpc_loan_client_c_Tests
    :project: PIPC

.. doxygengroup:: BT_rpc_loan_server_a_Tests
    :project: PIPC

Test Results
------------

.. test-file:: BT_rpc_loan_client_b_Tests Results
    :file: _test_reports/_bt_reports/rpc_loan_BT_[rpc_loan_BT_client_b]_report.xml
    :id: BT_rpc_loan_client_b_Tests_Results
    :auto_suites:
    :auto_cases:

.. test-file:: BT_rpc_loan_client_c_Tests Results
    :file: _test_reports/_bt_reports/rpc_loan_BT_[rpc_loan_BT_client_c]_report.xml
    :id: BT_rpc_loan_client_c_Tests_Results
    :auto_suites:
    :auto_cases:

.. test-file:: BT_rpc_loan_server_a_Tests Results
    :file: _test_reports/_bt_reports/rpc_loan_BT_[rpc_loan_BT_server_a]_report.xml
    :id: BT_rpc_loan_server_a_Tests_Results
    :auto_suites:
    :auto_cases:
