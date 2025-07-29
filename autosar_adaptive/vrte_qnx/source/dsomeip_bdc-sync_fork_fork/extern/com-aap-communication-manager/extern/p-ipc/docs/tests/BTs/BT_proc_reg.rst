BT_Proc_Reg
***********

Member description
------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**
    This is a test in which it is checked that multiple clients can connect 
    to the same server and the server accepts the incoming connections. Mocked use of Client class
    and usage/testing of sendRequest function. The main goal of this test is to check if two clients can connect to the server, as such we expect that correct/valid
    values are used when registering a client. The test is designed to be a good case test, no limits, violation, misusage or boundaries shall be checked by this BT. This is done in COM or PIPC UTs(proc_reg UT to be exact).

**Test techniques rationale:**
    - **equivalence classes method** is applicable because we use different values for node id (0 and 1) and two different clients (same class, two instances with different configuration)
    - **interface method** is applicable because we are checking the functions of the proc_reg components
    - **boundary testing method** is not applicable, no boundary testing in scope of this BT.
    - **requirement based method** is not applicable, no requirements traced here

**For more detailed test techniques rationale please see below in each doxygengroup, the extended rationale**

.. doxygengroup:: BT_proc_reg_BT_client_a_Tests
    :project: PIPC

.. doxygengroup:: BT_proc_reg_BT_client_b_Tests
    :project: PIPC

.. doxygengroup:: BT_proc_reg_BT_server_Tests
    :project: PIPC

Test Results
-------------

.. test-file:: BT_proc_reg_BT_client_a_Tests Results
     :file: _test_reports/_bt_reports/proc_reg_BT_[proc_reg_BT_client_a]_report.xml
     :id: BT_proc_reg_BT_client_a_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: BT_proc_reg_BT_client_b_Tests Results
     :file: _test_reports/_bt_reports/proc_reg_BT_[proc_reg_BT_client_b]_report.xml
     :id: BT_proc_reg_BT_client_b_Tests_Results
     :auto_suites:
     :auto_cases:

.. test-file:: BT_proc_reg_BT_server_Tests Results
     :file: _test_reports/_bt_reports/proc_reg_BT_[proc_reg_BT_server]_report.xml
     :id: BT_proc_reg_BT_server_Tests_Results
     :auto_suites:
     :auto_cases: