ExM_em_scheduling_QT
=================================================

.. test_spec:: ExM_em_scheduling_QT
   :id: TS_QT_EXM_EM_SCHEDULING
   :status: accepted
   :tests: SWS_EM_EXT_175205, SWS_EM_EXT_175206

   This test is intended to check the scheduling policy and priority of the Execution Manager itself which can be set by the user.


   **Test Case Design**

      This test is intended to check the scheduling policy and priority of the Execution Manager itself which can be set by the user.

      The test consists of an Execution Manager configuration which sets a defined scheduling policy and scheduling priority. To test if these parameters are
      set correctly, an application is used. The application shall then get the actual scheduling parameters of the Execution Client (which is its parent process)
      and check if they are equal to the defined values. This can be done by using sched_getparam() and sched_getscheduler().

      To ensure that both the ExMConfig and test application use the same values to set and verify the scheduling parameters, a common header ("testconfig.
      hpp") is used which defines the scheduling policy (EM_POLICY) as "round-robin" and the scheduling priority (EM_PRIORITY) as "25"

   **Test Steps**

      1. The test application shall retrieve the parent (ExM) scheduling priority

      **Expected Result:**

         * The test application shall retrieve the parent (ExM) scheduling priority.

      2. The test application shall retrieve the parent (ExM) scheduling policy

      **Expected Result:**

         * The function call "sched_getscheduler()" shall not return the value -1

      3. Check the retrieved parent (ExM) scheduling priority

      **Expected Result:**

         * The value shall be equal to that defined as "EM_PRIORITY" in the "testconfig.hpp" header file

      4. The value shall be equal to that defined as "EM_PRIORITY" in the "testconfig.hpp" header file

      **Expected Result:**

         * The value shall be equal to that defined as "EM_POLICY" in the "testconfig.hpp" header file.
