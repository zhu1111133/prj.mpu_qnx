ExM_cpu_runmask_qnx_QT
=================================================

.. test_spec:: ExM_cpu_runmask_qnx_QT
   :id: TS_QT_EXM_CPU_RUNMASK_QNX
   :status: accepted
   :tests: SWS_EM_02104

   This test checks if Execution Management properly forwards core binding configuration for processes. Also, it checks if this information is properly interpreted by QNX.
   
    **Test Case Design**


        The test relies on a dedicated ExMConfig.so configuration. This config library dynamically reads the number of available cores and configures an Application Instance for each valid variant of the core mask. In addition to setting the core mask, the Instances are also configured to receive a startup argument containing the expected mask setting.

        If e.g. 2 CPUs are available, it creates three Instances configured with core mask 0b01, 0b10 and 0b11 respectively. In addition an instance is created to check the default core mask, which is expected to be the equivalent of “all cores”.

        These instances are configured in a chain of dependencies, to get a clear picture which of the configurations failed.

        The test uses a single executable called runmask_check_basic to execute these tests. It essentially performs two dedicated test cases:

            * Test if the core mask of a set of threads is the same as that passed by argument.

            * Test if the core mask of the main thread is the same as that passed by argument.

        Within this executable, tests results are asserted using the gtest framework.

        As this executable is launched multiple times with various configurations, all possible core masks are tested.

   **Test Steps**

        1. Provide one Process configuration with a cleared run mask.

        **Expected Result:**

            * Configuration using the ILoaderRegistrar interface is not successful.

        2. Provide one Process configuration with a run mask nonzero, but valid only for a non-existing CPU

        **Expected Result:**

            * Configuration using the ILoaderRegistrar interface is not successful.

        3. Provide 2^n_cores -1 Process configuration to check all combination of valid runmask. Each Process is configured with:

            * A runmask

            * The runmask passed as an argument

        **Expected Result:**

            * Configuration using the ILoaderRegistrar interface is successful.

        4. Provide one Process configuration without specifying the runmask. Pass the default runmask (2^n_cores -1).

        **Expected Result:**

            * Configuration using the ILoaderRegistrar interface is successful.

        5. Provide one completion Process which depends on the termination of all other processes

        **Expected Result:**

            * Configuration using the ILoaderRegistrar interface is successful.

        6. Start all processes via exm

        **Expected Result:**

            * All processes started successfully

        7. Each started process reads out the runmask out of the main thread

        **Expected Result:**

            * The main thread’s runmask is identical with the one passed as parameter

        8. Each starts a thread and reads out the runmask out of it.

        **Expected Result:**

            * The started thread’s runmask is identical with the one passed as parameter

        9. The completion process gets started

        **Expected Result:**

            * Reports running and then exits (as it is one-shot)

