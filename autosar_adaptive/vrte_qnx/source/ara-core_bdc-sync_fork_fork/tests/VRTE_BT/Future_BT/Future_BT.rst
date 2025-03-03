Future then() API - Binary-Test
===============================

Test Specification
------------------

.. test_spec:: Future_BT
    :id: TS_BT_FUTURE
    :status: accepted
    :satisfied_by: BT_TC_FUTURE
    :tests: SWS_CORE_00331, SWS_CORE_06231, SB_CORETYPES, PUB_CORE_FUTURE_INTERFACE
    :tags: test_req_based, test_interface, test_equi_class

    **Test Scope:**

        - This test verifies the behavior of :need:`PUB_CORE_FUTURE_INTERFACE`, with and without custom allocators, together
          with all possible permutations of callables as captured in the :ref:`product documentation<productdoc_future_callables>`

    **Test Design:**

        - The test application uses :need:`PUB_CORE_FUTURE_INTERFACE` to fetch and process the location received
          from a GPS receiver.
        - The status of GPS signal is updated once the location is fetched and processed.
        - During this operation, parallel tasks are also performed to verify its asynchronous behavior.

    **Expected Result:**

        - The signal status, which is initially set set to the expected message ``Searching for GPS signal...``,
          should be updated to the expected message ``GPS signal found.`` after the continuation passed to the
          :cpp:func:`ara::core::Future\<T, E>::then` API has been called.

    Test Cases
    ^^^^^^^^^^

    **Test Case:** *ThenAPI_UpdateGPSSignalStatusAndProcessLocationDataWithLambda*

    **Verifies:**
        - Behavior of :need:`PUB_CORE_FUTURE_INTERFACE` with Lambda expressions

    lambda expressions passed to the ``then()`` API will be executed after the input future is satisfied. Heap
    allocations are tracked during test execution to prove that lambda expressions can be used as continuations without
    allocating any heap memory.

    ========= ================================================= ========================================
    Test Step Description                                       Expected Result
    ========= ================================================= ========================================
        1     PyTest framework is used to implement tests.      All test-cases must pass successfully,
              Run command `pytest -s tests/VRTE_BT/Future_BT/`  without any errors reported.
    ========= ================================================= ========================================

    **Test Case:** *ThenAPI_UpdateGPSSignalStatusAndProcessLocationDataWithBind*

    **Verifies:**
        - Behavior of :need:`PUB_CORE_FUTURE_INTERFACE` when using ``std::bind``

    bind instances created using member function pointers passed to the ``then()`` API will be executed after the input
    future is satisfied. Heap allocations are tracked during test execution to prove that bind instances can be used as
    continuations without allocating any heap memory.

    ========= ================================================= ========================================
    Test Step Description                                       Expected Result
    ========= ================================================= ========================================
        1     PyTest framework is used to implement tests.      All test-cases must pass successfully,
              Run command `pytest -s tests/VRTE_BT/Future_BT/`  without any errors reported.
    ========= ================================================= ========================================

    **Test Case:** *ThenAPI_UpdateGPSSignalStatusAndProcessLocationDataWithFunctionPointer*

    **Verifies:**
        - Behavior of :need:`PUB_CORE_FUTURE_INTERFACE` with function pointers

    Function pointers passed to the ``then()`` API will be executed after the input future is satisfied. Heap allocations are tracked
    the test execution to prove that function pointers can be used as continuations without allocating any heap memory.

    ========= ================================================= ========================================
    Test Step Description                                       Expected Result
    ========= ================================================= ========================================
        1     PyTest framework is used to implement tests.      All test-cases must pass successfully,
              Run command `pytest -s tests/VRTE_BT/Future_BT/`  without any errors reported.
    ========= ================================================= ========================================


Test Results
------------

.. test-file:: Future_BT test-results
   :id: BT_TC_FUTURE
   :file: _test_reports/bt_reports/Future_BT_report.xml
   :auto_suites:
   :auto_cases:
   :tags: BT

Test Execution Log
------------------

.. include:: ../../../_test_reports/bt_reports/Future_BT_report.xml
   :literal:
