##########
Crypto IPC
##########

Software component test of Crypto IPC performs verification of public interfaces provided.

.. test_spec:: IpcUdsShmSCT
    :id: TS_SCT_IPC_UDSSHM
    :status: accepted
    :tests: SC_IPC

    **Test Scope**
        Verification of interfaces to establish a connection between two communication endpoints within a single process.

        Cross-process communication is not in scope of this SCT. This component is build on top of the IPC mechanisms of the OS,
        which provide the actual inter-process communication functionality.
        Testing such a cross-process scenario is done on a higher level of integration and is verified as part of the BTs.

    **Test Design**
        The following cases are covered as part of this test
               - a successful server and client connection is established, a request and a response is send and received
               - a failed connection from client (because no server is running)
               - successful communication between client and server, when multiple clients send requests at the same time

        **Verification**
                - Connection is established between server and client
                - Verification of connection parameter (e.g. CtxId, AldId, ConnectionID)

.. test_spec:: IpcUdsShmFailureSCT
    :id: TS_SCT_IPC_UDSSHM_FAILURE
    :status: accepted
    :tests: SC_IPC

    **Test Scope**
        Verify if the client and server behavior remains correct when OS failure happens.

    **Test Design**
        The following scenarios are covered:
            - simulate an error during the initialization of the listener
            - simulate an error during the startup of the accept handler
            - simulate an error during the handshake with the client when the shared memory is created
            - simulate an error during the handshake with the client when the server fails to send the handshake response

        **Verification**
            - for all tests, try to connect to the server and verify that the connection attempt fails and there are no other unexpected errors(e.g. hangups, crashes etc.)


.. test_spec:: IpcUdsShmTimeoutSCT
    :id: TS_SCT_IPC_UDSSHM_TIMEOUT
    :status: accepted
    :tests: SC_IPC

    **Test Scope**
        Verify if the client and server behavior remains correct when a communication
        timeout happens.

    **Test Design**
        The following scenarios are covered:
               - start a IPC listener(server) which waits for requests, sleeps for some time and then sends back the response
               - create a IPC connection(client) with a timeout smaller than the listener's sleep time(e.g. if timeout is set to 2s, listener sleeps for 4s)

        **Verification**
               - Connection::Recv must fail as a result of the timeout
