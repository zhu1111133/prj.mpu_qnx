ExM_process_termination_QT
=================================================

.. test_spec:: ExM_process_termination_QT
   :id: TS_QT_EXM_PROCESS_TERMINATION
   :status: accepted
   :tests: SWS_EM_01055, SWS_EM_01006

    This test shall verify that the Execution Manager report error in case of an unexpected Process termination.

    **Test Case Design**

    The test shall verify that the Execution Manager reports an error in case of an unexpected Process termination.

    Therefore, a dedicated ExMConfig.so configuration is provided in which the following Processes are configured:

        * Process A: one-shot, non-reporting
        * Process B: one-shot, non-reporting
        * Process C: one-shot, non-reporting
        * Process D: one-shot, reporting, TERMINATED dependency on Process C.
        * Process E: one-shot, non-reporting
        * Process F: reporting
        * StateManager: reporting

    All Processes are automatically started and execute in parallel under Machine state “Running”.

    The following cases of termination shall be triggered:

        * Process A: De-referencing of a null pointer leading to a page fault (FLTPAGE)
        * Process B: Calling exit(EXIT_FAILURE)
        * Process C: Calling exit(EXIT_SUCCESS
        * Process D: Returning without reporting TERMINATING-(With 20-11 report TERMINATING no more valid.)
        * Process E: Calling abort().
        * Process F: Waiting to get SIGTERM from the Execution Manager

    In all cases except for Process C & F the Execution Manager shall report an error to the user callback function.

    The occurrence of the expected results shall be represented via the creation of an unique file (e.g. <process>_ok.log). In case that an unexpected error occurs, a file representing a negative test result shall be created (e.g. <testname>_failed.log).

    The StateManager continuously checks (e.g. in a 500ms poll cycle) which files have been created during test execution.

   **Test Steps**

        1. Provide the configuration as described in the Test Case Design.

        **Expected Result:**

            * Configurations are successfully loaded using the ILoaderRegistrar Interface.

        2. All Processes are started by the Execution Manager.

            INFO: All Test Steps 2…7 are executed in parallel except process C and D, where process D has TERMINATED dependency on process C. (Test Step 8 is run after Step 7 as expected)

            StateManager is executed and keeps checking for the existence of all expected files.

        **Expected Result:**

            * If all expected files are existent -> TEST_PASSED
            * If file representing negative test result is existent -> TEST_FAILED

        Otherwise, wait 500ms and continue with execution of Completion process.

        3. Process A is executed and tries to de-reference a null pointer.

        An error is reported to the error callback function ErrorApp.

        Check if the reported error conforms to the expected error.

        Create file representing result of error reporting (as described in Test Case Design).

        **Expected Result:**

            * No further instruction of Process A shall be executed.
            * Reported appid equals to appid(Process A).
            * Reported errortype equals to ApplicationError::UNEXPECTED_TERMINATION.
            * Error reporting file successfully created.

        4. Process B is executed and calls exit(EXIT_FAILURE).

        An error is reported to the error callback function ErrorApp.

        Check that the reported error conforms to the expected error.

        Create file representing result of error reporting (as described in Test Case Design).

        **Expected Result:**

            * No further instruction of Process B shall be executed.
            * Reported appid equals to appid(Process B).
            * Reported errortype equals to ApplicationError::UNEXPECTED_TERMINATION.
            * Error reporting file successfully created.

        5. Process C is executed and calls exit(EXIT_SUCCESS).

        **Expected Result:**

            * No further instruction of Process C shall be executed.
            * No error callback function shall be called.

        6. Process D is executed, reports RUNNING and calls exit(EXIT_SUCCESS).-(Not valid any more in 20-11)

        An error is reported to the error callback function ErrorApp.

        Check that the reported error conforms to the expected error.

        Create file representing result of error reporting (as described in Test Case Design).

        **Expected Result:**

            * No further instruction of Process D shall be executed.
            * Reported appid equals to appid(Process D).
            * Reported errortype equals to ApplicationError::UNEXPECTED_TERMINATION.
            * File successfully created.

        7. Process E is executed and calls abort().

        An error is reported to the error callback function ErrorApp.

        Check that the reported error conforms to the expected error.

        Create file representing result of error reporting (as described in Test Case Design)

        **Expected Result:**

            * No further instruction of Process E shall be executed.
            * Reported appid equals to appid(Process E).
            * Reported errortype equals to ApplicationError::UNEXPECTED_TERMINATION.
            * File successfully created.

        8. Check the current state of Machine state.

        Switch Machine state “STARTUP” to “Running”.

        Check whether the expected file from Process F (‘SIGTERM received’) is created

        **Expected Result:**

            * Machine State “STARTUP” reached.
            * SetState returns OK after switching the machine state to “Running”.
            * File successfully created

