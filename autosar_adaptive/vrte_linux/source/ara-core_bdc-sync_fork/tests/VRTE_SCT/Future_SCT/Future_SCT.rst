Future Tests
============

.. test_spec:: FutureThenTest
    :id: TS_COMPONENT_FUTURE
    :status: accepted
    :tests: SC_ARA_CORE_Future, DD_SW_FW_FUTURE_THEN, PUB_CORE_FUTURE_THEN_INTERFACE

    **Test Scope**

    | This test verifies the behavior of the `ara::core::Future::then()` API.

    **Test Design**

    | The application uses `Future::then()` API to fetch and process the location received
    | from a GPS receiver. The status of GPS signal is updated once the location is fetched
    | and processed. During this operation, other tasks were performed as well.

    **Expected Result**

    | The signal status which is initially set set to the expected message `Searching for GPS signal...`
    | should be updated to the expected message `GPS signal found.` after the callback passed to `then()`
    | function has been called.


    Test cases
    ==========

    **Test case: FutureThenTest_UpdatesGPSSignalStatusAndProcessesLocationData**

    Verifies:
        - verify the behavior of Future::then()

    A callback passed to `then()` will be executd after the input future is satisfied.

    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command `pytest -s tests/VRTE_SCT/Future_SCT/`                     reported.
    ========= ===================================================================== ============================================================
