ExM_check_processdependency_error_QT
=================================================

.. test_spec:: ExM_check_processdependency_error_QT
   :id: TS_QT_EXM_CHECK_PROCESSDEPENDENCIES
   :status: accepted
   :tests: SWS_EM_01001, SWS_EM_EXT_192911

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

   Process A will be the first to be started. Once process A terminated, Process B will start and the last to be terminated.


   **Test Steps**

   1. The Execution Manager Daemon shall read the given configuration with all the processes and set up the environment accordingly.

   **Expected Result:**

       * MachineState::Startup is reached without errors

   2. SM process started, sets FG1::STATE1, sets FG1::STATE2, sets FG1::STATE3 and reset back to FG1::Off.

   **Expected Result:**

       * FG1::STATE1 -> Processes A and B  are started according to their dependencies
       * FG1::STATE2 -> Processes B will not start due to dependency error because process B has dependency with Process A and Process A was not configured for state "STATE2".
       * FG1::STATE3 -> Process   C  is started and stopped to make test pass.
   (In the below steps the individual processes are tested and started/stopped based on the dependencies)

   3. Process A execute and perform start & stop dependencies check.

   **Expected Result:**

   Execution is successful if;

   At start:

       * exm_AppB0_Started doesn’t exist.
       * exm_AppA1_Started exist.

   At stop:

       * No check(process termination doesn’t depend on any other process)

   4. Process B execute and perform start & stop dependencies check.

   **Expected Result:**

   Execution is successful if ;

   At start:

       * exm_AppA0_Stopped exist.

   At stop:

       * exm_AppBx_Stopped exist.

   5. Process C execute and perform start & stop dependencies check.

   **Expected Result:**

   Execution is successful if ;

   At start:

       * No Check

   At stop:

       * No check



