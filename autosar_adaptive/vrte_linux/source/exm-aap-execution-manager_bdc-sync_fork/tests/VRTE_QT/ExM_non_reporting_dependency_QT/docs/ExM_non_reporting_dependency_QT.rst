ExM_non_reporting_dependency_QT
=================================================

.. test_spec:: ExM_non_reporting_dependency_QT
   :id: TS_QT_EXM_NON_REPORTING_DEPENDENCY
   :status: accepted
   :tests: SWS_EM_01000, SWS_EM_01050, SWS_EM_01402

    This test is intended to check that the Execution Manager resolves the execution dependency of processes (which do not report their ExecutionState) correctly

    **Test Case Design**

    The test is designed to test the dependency between non-reporting applications.

    The Execution Manager configuration in this case consists of two sets of applications (A,B) and (C,D) and a completion app:

        * Application A:

            Shall have a dependency on application B to be “RUNNING” and is non-reporting and not oneshot timeout setting is kept as 0,5 for enter timeout and exit timeout respectively to verify that the timeout is not fired

        * Application B:

            Shall have no dependency and is non-reporting and is not oneshot timeout setting is kept as 0,5 for enter timeout and exit timeout respectively to verify that the timeout is not fired

        * Application C:

            ​Shall have no dependency - is non-reporting and oneshot timeout setting is kept as 0,5 for enter timeout and exit timeout respectively to verify that the timeout is not fired

        * ​Application D:

            ​Shall have a dependency on application C to be “TERMINATED” - is non-reportinf and oneshot timeout setting is kept as 0,5 for enter timeout and exit timeout respectively to verify that the timeout is not fired

        * Application App_Dummy (for completion check):

                * Shall have a dependency on application A to be RUNNING
                * Shall have a dependency on Application D to be TERMINATED
                * is reporting
                * is oneshot

    The test can be completed:

        1. If application A is “RUNNING”and D is “TERMINATED”,
        2. The completion app reports RUNNING (as it is dependent on AppA RUNNING and AppD TERMINATED)

    To check if any errors occur semaphore shall be used

    Application B (which is be running for the complete test run) shall lock a semaphore. If an error is detected and an ErrorHook is called, the semaphore shall be unlocked If the semaphore is unlocked, Application B shall let the test fail

    Using this, the test can be stopped as soon as any application (or the ExM itself) throws an error.



   **Test Steps**

        1. Configure Processes AppA, AppB, AppC, AppD and app_dummy as per test case design and start up the EXM daemon

        **Expected Result:**

            * Configuration is loaded successfully - No configuration errors are reported

        2. Start AppB

        **Expected Result:**

            * AppB enter timeout doesnt fire
            * No errors are reported by error hook
            * if any error is reported, test is set to FAILED

        3. Start AppA

        **Expected Result:**

            * AppA enter timeout doesnt fire
            * No errors are reported by error hook
            * if any error is reported, test is set to FAILED

        4. Start AppC

        **Expected Result:**

            * AppC enter timeout doesnt fire
            * AppC terminates (as it is oneshot)

        5. Start AppD

        **Expected Result:**

            * AppD enter timeout doesnt fire
            * AppD terminates (as it is oneshot)

        6. Start the completion app (app_dummy)

        **Expected Result:**

            * Completion app reports running (AppA is running and AppD is TERMINATED)
            * Completion app terminates (as it is oneshot)

