ExM_fd_lock_QT
=================================================

.. test_spec:: ExM_fd_lock_QT
   :id: TS_QT_EXM_FD_LOCK
   :status: accepted
   :tests: SWS_EM_EXT_185296, SWS_EM_EXT_185297

    The purpose of this test is to verify that it is possible for the user to handle file descriptors in the exm config, without colliding with the exm fd management.

    **Test Design:**

    The exm configuration provides N Processes, which is the max number of Processes. All of them are reporting and one shot. Each Process n depends with a terminated dependency to the Process n-1. The last Process call TEST_PASS() and terminates the test.

    Each Process:

        * checks that it exactly has 4 file descriptors: 1,2,3 and fd for reporting
        * sleeps for 100 us

    In parallel, the ExM Config start method shall spawn a low prio thread that will open/close files in an infinite loop, this happens under the newly provided lock.

    All fd have the “close on exec” flag set. The 100 us sleep will allow this thread to be called in the background, so that the exm’s spawn() runs concurrently to it. If any error occurs in the exm config, the exm shall exit to prevent the test to continue. This will make the test fail.

    **Test Steps:**

        ExMConfig spawns a thread that continuously opens/closes file descriptors

        **Expected Result:**

        * No error while handling the file descriptors
        * Register all Processes

        **Expected Result:**

        * No error using the configuration interface
        * Start all Processes

        **Expected Result:**

        * For each started Process: only 4 file descriptors are available.
        * Last Process prints TEST_PASS()

