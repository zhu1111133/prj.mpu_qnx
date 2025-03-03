ExM_process_timeout_QT
=================================================

.. test_spec:: ExM_process_timeout_QT
   :id: TS_QT_EXM_PROCESS_TIMEOUT
   :status: accepted
   :tests: SWS_EM_02258, SWS_EM_02259, SWS_EM_01065, SWS_EM_02253

    This test checks if Execution Management properly monitors the enter timeout of each Process, according to their configuration. Also, it checks if this timeout errors are properly reported.

    **Test Case Design**

    This test involves 5 executables :

        * exmd : The execution manager deamon.
        * Process_A: Executable for Process_A.
        * Process_B: The executable for Process_B (oneshot process) which raise ENTER_TIMEOUT in certain conditions.
        * Process_C: Executable for Process_C which raise EXIT_TIMEOUT under specific scenarios.
        * StateManager: Executable to perform state client operations.

    Test Case Design:

        * Process_B reports ENTER_TIMEOUT which puts the function group in uncertain state but the process recovers after switching Function Group to “Off” state and setting back to same state.
        * Process_C reports EXIT_TIMEOUT which puts the function group in uncertain state but the process recovers after switching Function Group to “Off” state and setting back to same state.

    State manager monitor each process and report appropriate error message.


   **Test Steps**

        1. Configure function groups Machine state & MyFunctionGroup and create associated processes to get enter timeout error. Perform state transition for MyFunctionGroup and verify the intermediate results coming for all the processes.

        **Expected Result:**

            * Machine state should be in Startup state.
            * Process throws ENTER_TIMEOUT error and recover after returning back to same FG state from “Off”.
            * State Client returns StateClientResult::FAILED when a process has enter timeout error

        2. Configure function group MyFunctionGroup and create associated processes to get exit timeout. Perform state transition for MyFunctionGroup and verify the intermediate results coming for all the processes.

        **Expected Result:**

            * Process throws EXIT_TIMEOUT error and recover after returning back to same FG state from “Off”.
            * State Client returns StateClientResult::OK even if a process has exit timeout error.(TODO:modification required after discussion)

