ExM_internal_error_reporting_QT
=================================================

.. test_spec:: ExM_internal_error_reporting_QT
   :id: TS_QT_EXM_INTERNAL_ERROR_REPORTING 
   :status: accepted
   :tests: SWS_EM_EXT_181013

    This test verifies the Execution Manager’s error reporting functioality

    **Test Case Design**

    The test shall verify, that for each possible Application Error an error message is sent by the Daemon and the User Call back function is called:

    The IApplicationError interface shall be implemented to write a file for each occurred error as a combination <app>-<error>, e.g. “App_EnterTimeout.txt”

    For each Application Error there shall be 1 Function Group with 1 Application bound to its FG state “On” provoking this specific error. The following Function Groups are required:

        * FgEnterTimeout
        * FgExitTimeout
        * FgUnexpectedTermination
        * FgChangeToRunningError
        * FgChangeToTerminatingError

    There shall be a final app app_completion running at the end of the test, which checks the existence of all error files.

    The test is successful, if app_completion verifies all expectations.


   **Test Steps**

        1. Start up the EXM Daemon with the configuration as per Test Case Design.

        Expected Result:

            The configuration is loaded successfully.

        2. Change the FG State of FgChangeToRunningError from “Off” to “On” and then again back from “On” to “Off”

        Expected Result:

            The ChangeToRunningError error is triggered by the app belonging to the FG.

        3. Change the FG State of FgChangeToTerminatingError from “Off” to “On”.

        Expected Result:

            The ChangeToTerminatingError error is triggered by the app belonging to the FG.

        4. Change the FG State of FgEnterTimeout from “Off” to “On”.

        Expected Result:

            The EnterTimeout error is triggered by the app belonging to the FG.

        5. Change the FG State of FgExitTimeout from “Off” to “On” and then again back from “On” to “Off”.

        Expected Result:

            The ExitTimeout error is triggered by the app belonging to the FG.

        6. Change the FG State of FgUnexpectedTermination from “Off” to “On”.

        Expected Result:

            The UnexpectedTermination error is triggered by the app belonging to the FG.

        7. Trigger a function group state transition for function group MachineState from STARTUP to RUNNING

        Expected Result:

            The app_completion verifies the existence of all expected error files.
            Test result - PASSED if all error files are found
            Test result - FAILED if any error file is not found.

