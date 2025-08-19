ExM_process_dependencies_QT
=================================================

.. test_spec:: ExM_process_dependencies_QT
   :id: TS_QT_EXM_PROCESS_DEPENDENCIES
   :status: accepted
   :tests: SWS_EM_01006, SWS_EM_EXT_192911, SWS_EM_01051, SWS_EM_01050, SWS_EM_01000, SWS_EM_01004

    This test validates the start and stop dependencies Features

    **Test Case Design**

    The test verifies the start and stop dependencies for reporting processes considering RUNNING as well as TERMINATED dependency

    The ExM’s configuration provides reporting Processes with following dependency (All are RUNNING except process C) graph:

    All Processes are part of the FG1::On state.

    Each Process:

        1. at startup:

            * check that the Process_<PROCESS>_Started.log of the depending Processes are not existing
            * check that the Process_<PROCESS>_Started.log of the resolving Processes are existing
            * sleep 100ms
            * creates Process_<PROCESS>_Started.log
            * reports running

        2. at termination request:

            * check that the Process_<PROCESS>_Stopped.log of the depending Processes are existing
            * check that the Process_<PROCESS>_Stopped.log of the resolving Processes are not existing
            * sleep 100ms
            * creates Process_<PROCESS>_Stopped.log
            * terminates

    Process D will be the first to be started. Once process D terminated, Process C will start and the last to be terminated.


   **Test Steps**

    1. The Execution Manager Daemon shall read the given configuration with all the processes and set up the environment accordingly.

    **Expected Result:**

        * MachineState::Startup is reached without errors

    2. SM process started, sets FG1::On and reset back to FG1::Off.

    **Expected Result:**

        * FG1::On -> Processes described in the design are started according to their dependencies
        * FG1::Off -> Processes described in the design are stopped according to their dependencies

    (In the below steps the individual processes are tested and started/stopped based on the dependencies)

    3. Process D execute and perform start & stop dependencies check.

    **Expected Result:**

    Execution is successful if;

    At start:

        * exm_AppC0_Started doesn’t exist.
        * exm_AppD0_Started exist.

    At stop:

        * No check(process termination doesn’t depend on any other process)

    4. Process C execute and perform start & stop dependencies check.

    **Expected Result:**

    Execution is successful if ;

    At start:

        * exm_AppBx_Started doesn’t exist.
        * exm_AppD0_Stopped exist.

    At stop:

        * exm_AppBx_Stopped exist.

    5. Process B execute and perform start & stop dependencies check.

    **Expected Result:**

    Execution is successful if ;

    At start:

        * exm_AppA0_Started doesn’t exist.
        * exm_AppC0_Started exist.

    At stop:

        * exm_AppC0_Stopped doesn’t exist.
        * exm_AppA0_Stopped exist.

    6. Process A execute and perform start & stop dependencies check.

    **Expected Result:**

    Execution is successful if ;

    At start:

        * exm_AppB0_Started exist.

    At stop:

        * exm_AppB0_Stopped doesn’t exist.

