ExM_em_NO_scheduling_QT
=================================================

.. test_spec:: ExM_em_NO_scheduling_QT
   :id: TS_QT_EXM_EM_NO_SCHEDULING
   :status: accepted
   :tests: SWS_EM_EXT_175207

    This test shall check that if no scheduling policy or priority is defined by the user for the Execution Manager, these parameters should not change.

    **Test Case Design**

    This test shall check that if no scheduling policy or priority is defined by the user for the Execution Manager, these parameters should not change.

    Inside the Execution Manager configuration, the current scheduling parameters shall be passed as parameter, which can be read in by a test application to check that the scheduling of the Execution Manager has not changed.


   **Test Steps**

        1. The test application shall retrieve the parent (ExM) scheduling priority

        **Expected Result:**

            * The function call “sched_getparam()” shall return the value 0

        2. The test application shall retrieve the parent (ExM) scheduling policy

        **Expected Result:**

            * The function call “sched_getscheduler()” shall not return the value -1

        3. Check the retrieved parent (ExM) scheduling policy

        **Expected Result:**

            * The value shall be equal to the value of the second argument in the test application process

        4. Check the retrieved parent (ExM) scheduling priority

        **Expected Result:**

            * The value shall be equal to the value of the third argument in the test application process

