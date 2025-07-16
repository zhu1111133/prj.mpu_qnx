ExM_threadclient_QT
=================================================

.. test_spec:: ExM_threadclient_QT
   :id: TS_QT_EXM_THREADCLIENT
   :status: accepted
   :tests: SWS_EM_EXT_181279, SWS_EM_EXT_216683, SWS_EM_EXT_216889, SWS_EM_EXT_216684, SWS_EM_EXT_216688, SWS_EM_EXT_216685, SWS_EM_EXT_216686, SWS_EM_EXT_216687

    Validation for thread creation and configuration

    **Test Case Design**

    The execution manager starts a test Process that tests the handling of vrte-threads.

    The thread settings are passed by the exm daemon to the test Process via environment variables.

   **Test Steps**

        1. Create a thread with a configured attribute reference (all element configured). Wait for it to terminate using the “join” functionality.

        **Expected Result:**

        In the thread context: all attributes are set according to the configuration.

        In the creator context: the assertion is successful. The thread is terminated after the Join call.

        2. Create a thread with a configured attribute reference (all element configured). Wait for it to terminate with by destruction.

        **Expected Result:**

        In the thread context: all attributes are set according to the configuration.

        In the creator context: the assertion is successful. The thread is terminated after the thread object is destructed.

        3. For each configuration element: Create a thread with a configured attribute that has only the given element configured.

        **Expected Result:**

        In the thread context:

            * The given attribute is set according to the configuration.
            * All other attributes are set according to the OS default value.

        In the creator context: the assertion is successful.

        4. Create a thread with an unconfigured attribute reference.

        **Expected Result:**

        In the thread context: all attributes are set according to the OS default.

        In the creator context: the assertion is successful.

        5. Create a thread with an uconfigured attribute reference. Wait for it to terminate using the “join” functionality.

        **Expected Result:**

        In the thread context: all attributes are set according to the OS default.

        In the creator context: the assertion is successful.

        6. Create a thread attribute object with a configured attribute reference.

        **Expected Result:**

        All element retrieved from the thread attribute object are set according to the configuration.

        7. Create a thread attribute object with an unconfigured attribute reference.

        **Expected Result:**

        runmask is uninitialized

        thread name is uninitialized

        phtread_attr is initialized with the Os default values

