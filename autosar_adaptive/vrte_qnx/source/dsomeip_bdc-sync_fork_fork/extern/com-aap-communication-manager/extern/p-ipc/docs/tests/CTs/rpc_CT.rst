rpc_CT
******

Test Specifications
-------------------

.. include:: common_test_preparation_test_environment.rst

**Test design**

    This CT tests the rpc component that the sequence connect -> request -> response is supported and that functions which shall be invoked for the test scenarios are called as expected.
    To utilize the rpc component the other components which are needed for the test sequences are mocked or stubbed and are used to inject the required data/behavior for the test case. 

*Test techniques rationale:*
    - **equivalence class testing** is applicable, RPC methods are tested for connect -> request -> reply pattern.
    - **boundary testing method** is not applicable, no specific values are used here
    - **requirement based method** is not applicable, no requirements defined for RPC in PIPC
    - **interface testing** is applicable, different methods related to RPC component are tested.

.. doxygengroup:: CT_rpc_Client_Tests
    :project: PIPC

.. doxygengroup:: CT_rpc_ClientFireAndForget_Tests
    :project: PIPC

.. doxygengroup:: CT_rpc_LoanClient_Tests
    :project: PIPC

.. doxygengroup:: CT_rpc_LoanClientFireAndForget_Tests
    :project: PIPC


Test Results
------------

.. test-file:: CT_rpc_Client_Tests Results
     :file: _test_reports/_ct_reports/rpc_CT_[rpc_CT]_report.xml
     :id: CT_rpc_Results
     :auto_suites:
     :auto_cases:


