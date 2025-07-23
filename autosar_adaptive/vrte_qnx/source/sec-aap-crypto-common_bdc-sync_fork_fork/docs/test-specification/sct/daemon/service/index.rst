Service component
=================

.. test_spec:: UtDaemonExeServiceEntrypoint
    :id: TS_SCT_DAEMON_SERVICE
    :status: accepted
    :tests: SC_SVC_SERVICE
    :links: TS_UT_DAEMON_EXE_FlagParser, TS_UT_DAEMON_EXE_IpcConnectionHandler, TS_UT_DAEMON_EXE_ServiceEntrypoint
    

    The Service component on the daemon side implements the startup logic and integrates all other daemon components.

    This component is already tested by unit tests, which are linked in the test spec.

    Thus a component test would be a duplication of the already existing unit tests.

    Instead of creating these duplicates, we re-use the existing unit tests.

    Additionally, the UCM trigger of the service component is tested via the linked binary test.

    The exposed interfaces for the UCM trigger are the same for the binary and component tests.

    Thus, the corresponding binary test is reused here.
