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
                - Verification of connection parameter (e.g. CtxId, AldIf, ConnectionID)
