Concurrency Binary-Test
=======================

Test Specification
------------------

.. test_spec:: VRTE_BT.Concurrency_BT.test_concurrency
    :id: TS_BT_CONCURRENCY
    :status: accepted
    :tests: SWS_LOG_00021, SWS_AUTOSAR_LOGANDTRACE_EXT_183621, PUB_ARA_LOG_LOGGER, PUB_ARA_LOG_LOGSTREAM, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF
    :satisfied_by: BT_TESTFILE_CONCURRENCY
    :tags: test_req_based, test_interface, no_test_equi_class, no_test_boundary, no_test_fault_inj

    Test Environment
    """"""""""""""""

    - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
      onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together
      with :need:`SB_LOG-FRAMEWORK-IF`) are copied.
    - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log files
      are copied back to the host machine and generated into the HTML documentation.

    Test Design
    """""""""""

    - A thread per context is spawned to verify that the ring buffer does not cause any deadlocks
    - Different messages are logged from multiple contexts and the output log message strings are verified
    - The test must execute successfully within the defined timeout constraint of 2 seconds

    Test Preparation
    """"""""""""""""

    - This test will access the Logging APIs concurrently
    - Requirement based testing is also used to validate the multi-threaded logging support of specified APIs offered by
      :need:`SB_LOG-FRAMEWORK-IF`, especially :need:`SWS_LOG_00021`

    Test Steps
    """"""""""

    - Process should return exit code 0 i.e ``EXIT_SUCCESS`` within the defined timeout interval of 2 seconds
    - All test-cases must pass successfully, without any errors reported
    - The generated test message strings must be captured on stdout, including concurrent access to write log messages
      from multiple threads works as expected

    Justification for unused test strategies
    """"""""""""""""""""""""""""""""""""""""

	  1. There is no different group of inputs and all threads execute the same logic, so there is no need for equivalence class test strategy
	  2. The test does not involve any specific boundary condition so we do not use boundary value test strategy
	  3. The test checks for multithread-safe execution of the Logging APIs and as such, we do not use fault injection test strategy


Test Results
------------

.. test-file:: Concurrency_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_CONCURRENCY
   :tags: BT
   :auto_suites:
   :auto_cases:
