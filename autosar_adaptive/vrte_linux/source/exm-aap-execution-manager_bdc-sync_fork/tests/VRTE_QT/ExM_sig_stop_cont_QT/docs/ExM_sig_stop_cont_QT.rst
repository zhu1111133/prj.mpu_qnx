ExM_sig_stop_cont_QT
=================================================

.. test_spec:: ExM_sig_stop_cont_QT
   :id: TS_QT_EXM_SIG_STOP_CONT
   :status: accepted
   :tests: SWS_EM_01006

    This test shall verify whether the application is able to handle SIGSTOP and SIGCONT initiated by the execution management. Moreover it checks that the exm is not disturbed by signals sent between its Processes.

    **Test Case Design**

    The test relies on a dedicated ExMConfig.so configuration. This config library configures the following elements:

        * Configure One Shot application App0
        * Configure One Shot application App1 and establish RUNNING Dependency with App0
        * All Applications are reporting their State.

    The goal of the test is to verify the following aspects:

        * All Applications are started properly by the Execution Management.
        * Applications successfully returns RUNNING state
        * Application receives SIGSTOP signal from execution management and pause its state
        * Application continue its execution once it receives the SIGCONT signal from execution management
        * Reports TERMINATING state to execution Management

    **Test Steps**

        1. Provide the configuration as described in the Test Case Design.

            **Expected Result:**

                * Configuration using the ILoaderRegistrar interface is susccessful.

        2. For Application app0

            * Create file SigStopAppA_pid.txt and store the pid of App0
            * Report State RUNNING
            * Self Raise SIGSTOP and halt App0 execution

            **Expected Result:**

                * No error is reported

        3. For Application app1

            * Report State RUNNING
            * Retrieve App0  pid from SigStopAppA_pid.txt file
            * Sends SIGCONT signal to App0

            **Expected Result:**

                * App0 Continues its execution from the halted state
                * App0 reports TERMINATING
                * App1 Reports TERMINATING
                * No error is reported
