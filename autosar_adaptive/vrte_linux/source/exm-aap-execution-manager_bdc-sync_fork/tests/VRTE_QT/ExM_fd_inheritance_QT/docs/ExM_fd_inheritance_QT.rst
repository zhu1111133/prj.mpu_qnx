ExM_fd_inheritance_QT
=================================================

.. test_spec:: ExM_fd_inheritance_QT
   :id: TS_QT_EXM_FD_INHERITANCE
   :status: accepted
   :tests: SWS_EM_EXT_175210

    This test shall check that a Process’s number of file descriptors is correctly inherited

    **Test Case Design**

    Three Applications are created.

        * Application A, which is a non-reporting, one-shot application
        * Application B, which is a reporting, one-shot application
        * Application C, which is a reporting, one-shot application which is configured as a StateManager

   **Test Steps**

        1. Application A shall be started and use the exm test call “get_n_of_opened_files()” to get the number of file descriptors

        Expected Result:

            * The number of file descriptors shall be equal to 3:

                * 0, 1 and 2 for stdin, stderr, stdout

        2. Application B shall be started and use the exm test call “get_n_of_opened_files()” to get the number of file descriptors

        Expected Result:

            * The number of file descriptors shall be equal to 4:

                * 0, 1 and 2 for stdin, stderr, stdout
                * one file descriptor for the execution client state reporting

        3. Application C shall be started and use the exm test call “get_n_of_opened_files()” to get the number of file descriptors

        Expected Result:

             * The number of file descriptors shall be equal to 6:

                * 0, 1 and 2 for stdin, stderr, stdout

                * one file descriptor for the execution client state reporting

                * two file descriptor for the state client IPC

