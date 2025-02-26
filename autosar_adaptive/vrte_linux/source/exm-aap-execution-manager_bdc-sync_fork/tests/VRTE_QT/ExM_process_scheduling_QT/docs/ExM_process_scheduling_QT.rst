ExM_process_scheduling_QT
=================================================

.. test_spec:: ExM_process_scheduling_QT
   :id: TS_QT_EXM_PROCESS_SCHEDULING
   :status: accepted
   :tests: SWS_EM_EXT_184466, SWS_EM_EXT_184467,SWS_EM_01041,SWS_EM_01043,SWS_EM_01014,SWS_EM_01042,SWS_EM_01015, SWS_EM_EXT_175206, SWS_EM_EXT_175205

   This test checks if Execution Management properly forwards the scheduling policy and priority configuration to started Processes. Furthermore, the test also verifies that the scheduling parameters can also be properly set for the Execution Manager itself.

   **Test Case Design**
      The test relies on a dedicated ExMConfig.so configuration/arxml configuration(depending on the configuration variant selected - MANUAL/ECUCFG) which provides a number of Processes with a specific scheduling priority and policy.

      These Processes are configured in a chain of dependencies, to get a clear picture which of the configurations failed.

      The test uses 4 executables with a specific scheduling configuration:

      - test_app_FIFO: 
      
         - scheduling policy: "FIFO"
         - scheduling priority: sched_get_priority_min(SCHED_FIFO) + 1
      
      - test_app_RR
      
         - ​​​​​scheduling policy: "Round-Robin"
         - scheduling priority: sched_get_priority_min(SCHED_RR) + 15
      
      - test_app_OTHER
      
         - ​scheduling policy: "Other"
         - scheduling priority: sched_get_priority_min(SCHED_OTHER)
      
      - test_app_NONE
      
         - This application shall have no scheduling values configured
      
      The Execution Manager itself shall have a specific scheduling configuration:

      - Scheduling policy: "Round-Robin"
      - Scheduling priority: 11 (we take a value different than 10, as this is the default value attributed by the QNX kernel)
      
      This test is intended to check the scheduling policy and priority of each Process, including the Execution Manager itself.

   **Test Steps**

      1. The Execution Manager Daemon shall read the given configuration with all the processes and set up the environment accordingly.

         **Expected Result:**

         Successful configuration without error.
      
      2. test_app_FIFO shall check its policy and priority by using POSIX calls "sched_getscheduler" and "sched_getparam" respectively.

         **Expected Result:**
         
         TEST_PASSED if returned values are:

         - scheduling policy : "FIFO"

         - scheduling priority : sched_get_priority_min(SCHED_FIFO) + 1

         else TEST_FAILED.

      3. test_app_RR shall check its policy and priority by using POSIX calls "sched_getscheduler" and "sched_getparam" respectively.

         **Expected Result:**

         TEST_PASSED, if returned values are:

            - scheduling policy : "Round-Robin"

            - scheduling priority : sched_get_priority_min(SCHED_RR) + 15

         else TEST_FAILED.

      4. test_app_OTHER shall check its policy and priority by using POSIX calls "sched_getscheduler" and "sched_getparam" respectively.

         **Expected Result:**

         TEST_PASSED, if returned values are:

            - scheduling policy : "Other"

            - scheduling priority : sched_get_priority_min(SCHED_OTHER)

         else TEST_FAILED.

      5. test_app_NONE shall check its policy and priority by using POSIX calls "sched_getscheduler" and "sched_getparam" respectively.

         **Expected Result:**

         TEST_PASSED, if returned values are:
            - scheduling policy : "Round-Robin"
            - scheduling priority : 11

         else TEST_FAILED.




         


