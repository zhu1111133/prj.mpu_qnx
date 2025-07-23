# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  copyright (c) 2024 ETAS GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =============================================================================
"""Test for binary integration.

**Test Scope**

    The scope of the binary integration tests is testing the phm binaries rb-phmd, librb-phm.so and librb-recovery-notification.so
    against their static and dynamic architecture description.

**Test Design**

    The structural overview of each binary shall be covered with test cases such that:

    - All (public, internal and external) interfaces are exercised
    - All component interactions are exercised

    For *rb-phmd binary*, refer to :numref:`arch_phmd_structure_overview`.
    For *librb-phm* binary, refer to :numref:`arch_librb-phm_structure_overview`.
    For *librb-recovery-notification* binary, refer to :numref:`arch_librb-recovery-notification_structure_overview`.

    The dynamic overview of each binary shall be covered with test cases such that:

    - All states and transitions are covered (including errors)

    For *rb-phmd binary*, refer to :numref:`arch_phmd_dynamic_overview`.
    For *librb-phm* binary, refer to :numref:`arch_librb-phm_dynamic_overview`.
    For *librb-recovery-notification* binary, refer to :numref:`arch_librb-recovery-notification_dynamic_overview`.

"""

def test_binary_integration_daemon():
    """Test specification for binary integration of daemon.

    .. test_spec:: test_binary_integration_daemon
        :id: TS_BINARY_INTEGRATION_DAEMON
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD
        :tags:
            test_equi_class,
            no_test_boundary,
            test_interface,
            test_fault_inj,
            no_test_req_based

        **Test Techniques**

        This test is a collection of links to tests to cover interfaces and dynamic behavior of phm binaries.
        This test spec shall demonstrate the conformance to the architecture, requirements are verified by remaining binary tests.
        For this integration test, no additional boundaries have been identified compared to the boundaries already tested on component level.

        **Interfaces rb-phmd**

        +-------------------------------+--------------------------------------------+------------------------------------------------------------------+
        | Interface                     | Test details                               | Test                                                             |
        +===============================+============================================+==================================================================+
        | IF_ARA_COM_PROXY              | - rb-phmd can invoke RecoveryHandler       | :need:`TS_BINARY_RECOVERY-HANDLER-VALID-RESPONSE`                |
        |                               |   via IF_ARA_COM_PROXY                     | :need:`TS_BINARY_RECOVERY-HANDLER-RESPONSE-TIMEOUT`              |
        +-------------------------------+--------------------------------------------+------------------------------------------------------------------+
        | IF_ARA_EXEC_CLIENT            | - rb-phmd reports kRunning state           | All BTs, see BT startup code                                     |
        +-------------------------------+--------------------------------------------+------------------------------------------------------------------+
        | IF_PROCESS_STATE_CLIENT       | - rb-phmd can receive Exm process states   | :need:`TS_BINARY_MODE_DEPENDENCY_FGSTATECHANGE_CONFIGCHANGE`     |
        +-------------------------------+--------------------------------------------+------------------------------------------------------------------+
        | IF_STR_FLATCFG                | | - rb-phmd can read SWCL config files     | | :need:`TS_BINARY_PHMD-SINGLE-INSTANCE`                         |
        |                               | | - rb-phmd can read Machine config file   | | :need:`TS_BINARY_SINGLE-WATCHDOG`                              |
        +-------------------------------+--------------------------------------------+------------------------------------------------------------------+
        | IF_ARA_CORE_INIT              | - rb-phmd can init/use ara dependencies    | All BTs                                                          |
        +-------------------------------+--------------------------------------------+------------------------------------------------------------------+
        | IF_WATCHDOG_DEVICE            | - rb-phmd can control configured watchdogs | | :need:`TS_BINARY_SINGLE-WATCHDOG`                              |
        +-------------------------------+--------------------------------------------+------------------------------------------------------------------+
        | IF_ARA_LOG                    | - rb-phmd logs via DLT                     | All BTs (see log assertions)                                     |
        +-------------------------------+--------------------------------------------+------------------------------------------------------------------+
        | IF_OS,                        | - rb-phmd runs on POSIX OS,                | ALL BTs (rb-phmd running on QNX and Linux), links against        |
        | IF_ARA_CORE_DATATYPES         |   makes use of core types                  | core-types library                                               |
        +-------------------------------+--------------------------------------------+------------------------------------------------------------------+
        | IF_CLI                        | - rb-phmd can be started via CLI           | :need:`TS_BINARY_DAEMON_STARTUP_REQUEST`                         |
        |                               |   arguments                                |                                                                  |
        +-------------------------------+--------------------------------------------+------------------------------------------------------------------+
        | IF_COM_PIPC_SOCKET            | - rb-phmd is able to receive               | :need:`TS_BINARY_SUPERVISED-ENTITY-CHECKPOINTS`                  |
        |                               |   checkpoints reported by application      | :need:`TS_BINARY_PHMD-IPC-PERMISSION`                            |
        +-------------------------------+--------------------------------------------+------------------------------------------------------------------+

        **Dynamic Behavior rb-phmd**

        +------------------------+-------------------------------------------------+------------------------------------------------------------------------+
        | Behavior Description   | Details                                         | Test                                                                   |
        +========================+=================================================+========================================================================+
        | Initialization         | | - Success: successful init (S20 - S120)       | | :need:`TS_BINARY_WATCHDOG-SERVICING-NOTIFICATION-NOT-TIMEOUT`        |
        |                        | | - Error: ara::core::Init (E20)                | | SCT: :ref:`AraCoreInitializeFails<AraCoreInitializeFails>`           |
        |                        | | - Success: Cli arguments -h, -v (S50)         | | :need:`TS_BINARY_DAEMON_STARTUP_REQUEST`                             |
        |                        | | - Error: Invalid Cli arguments (E30)          | | :need:`TS_BINARY_DAEMON_STARTUP_REQUEST`                             |
        |                        | | - Success: No Machine Config (S60)            | | :need:`TS_BINARY_PHM_SHUTDOWN_DISABLED_BY_DEFAULT`                   |
        |                        | | - Success: 1 Machine Config (S60)             | | :need:`TS_BINARY_MACHINE_CONFIGURATION-LOADER`                       |
        |                        | | - Error: Invalid Machine Config (E40)         | | :need:`TS_BINARY_DAEMON_MACHINE_CONFIG_FLATBUFFER_COMPATIBILITY`     |
        |                        | | - Error: Multiple Machine Configs (E40)       | | SCT: :ref:`ErrorMultipleMachineConfigs<ErrorMultipleMachineConfigs>` |
        |                        | | - Error: Signal Handler  (E41)                | | SCT: :ref:`IgnoreTerminateSignalsFails<IgnoreTerminateSignalsFails>` |
        |                        | | - Success: 0 SWCL configs (S70)               | | SCT: :ref:`NoSoftwareCluster<NoSoftwareCluster>`                     |
        |                        | | - Success: 1 SWCL configs (S70)               | | :need:`TS_BINARY_SWCL_CONFIGURATION-LOADER`                          |
        |                        | | - Success: Multiple SWCL configs (S70)        | | SCT: :ref:`LoadMultipleSoftwareCluster<LoadMultipleSoftwareCluster>` |
        |                        | | - Error: SWCL config failure (E50)            | | :need:`TS_BINARY_DAEMON_SWCL_FLATBUFFER_COMPATIBILITY`               |
        |                        | | - Error: SWCL construction failure (E60)      | |                                                                      |
        |                        | |    - invalid FG id                            | | :need:`TS_BINARY_MODE_DEPENDENCY_FG_LOOKUP_INVALID_ID_FAILURE`       |
        |                        | |    - error in reading FG id                   | | :need:`TS_BINARY_MODE_DEPENDENCY_FG_LOOKUP_UNRECOVERABLE_FAILURE`    |
        |                        | | - Success: 0 Watchdogs configured (S90)       | | :need:`TS_BINARY_WATCHDOG-NOT-CONFIGURED`                            |
        |                        | | - Success: 1 Watchdog configured (S90)        | |                                                                      |
        |                        | |       - min timeout 100ms (QNX)               | | SCT: :ref:`InitializeMultipleWatchdogs<InitializeMultipleWatchdogs>` |
        |                        | |       - mid timeout 1000ms                    | | :need:`TS_BINARY_SINGLE-WATCHDOG`                                    |
        |                        | |       - max timeout 30s                       | | SCT: :ref:`InitializeMultipleWatchdogs<InitializeMultipleWatchdogs>` |
        |                        | | - Success: Multiple Watchdogs configured      | | :need:`TS_BINARY_TWO-WATCHDOGS`                                      |
        |                        | |   (S90, S100)                                 | |                                                                      |
        |                        | | - Error: Watchdog init failure (E70)          | | SCT: :ref:`WatchdogInitializeFails<WatchdogInitializeFails>`         |
        |                        | | - Error: Watchdog enable failure (E70)        | | SCT: :ref:`SingleWatchdogEnableFails<SingleWatchdogEnableFails>`     |
        +------------------------+-------------------------------------------------+------------------------------------------------------------------------+
        | Runtime                | | - Success: Terminate immediately              | | SCT: :ref:`LoadSingleSoftwareCluster<LoadSingleSoftwareCluster>`     |
        |                        | |   (S120->S130->S210)                          | |                                                                      |
        |                        | | - Success: Terminate after multiple cycles    | |                                                                      |
        |                        | |   (S130->S200)                                | |                                                                      |
        |                        | |    - Service 0 configured watchdogs (S200)    | | :need:`TS_BINARY_WATCHDOG-NOT-CONFIGURED`                            |
        |                        | |    - Service 1 configured watchdog  (S200)    | | :need:`TS_BINARY_SINGLE-WATCHDOG`                                    |
        |                        | |    - Service multiple configured watchdogs    | | :need:`TS_BINARY_TWO-WATCHDOGS`                                      |
        |                        | |      (S200)                                   | |                                                                      |
        |                        | | - Error: Critical Failure (E90, E100)         | |                                                                      |
        |                        | |    - Fire 0 configured watchdogs              | | :need:`TS_BINARY_RECOVERY-HANDLER-NOT-AVAILABLE`                     |
        |                        | |    - Fire 1 configured watchdog               | | :need:`TS_BINARY_WATCHDOG-FIRING-NOTIFICATION-TIMEOUT`               |
        |                        | |    - Fire multiple configured watchdogs       | | :need:`TS_BINARY_WATCHDOG-FIRE-TWO_WATCHDOGS`                        |
        +------------------------+-------------------------------------------------+------------------------------------------------------------------------+
        | Shutdown               | | - Success: Shutdown successfully              | | :need:`TS_BINARY_PHM_SHUTDOWN_ENABLED`                               |
        |                        | |   (S210-S220)                                 | |                                                                      |
        |                        | |    - 0 watchdogs configured                   | | :need:`TS_BINARY_PHM_SHUTDOWN_ENABLED`                               |
        |                        | |    - 1 watchdog configured                    | | :need:`TS_BINARY_SINGLE-WATCHDOG`                                    |
        |                        | |    - multiple watchdogs configured            | | :need:`TS_BINARY_TWO-WATCHDOGS`                                      |
        |                        | | - Error: ara::core::Deinitialize (E110)       | | SCT: :ref:`AraCoreDeinitializeFails<AraCoreDeinitializeFails>`       |
        +------------------------+-------------------------------------------------+------------------------------------------------------------------------+

    """
    assert True


def test_binary_integration_phmlib():
    """Test specification for binary integration of PHM lib.

    .. test_spec:: test_binary_integration_phmlib
        :id: TS_BINARY_INTEGRATION_PHMLIB
        :status: accepted
        :tests:
            SB_PHM-LIB
        :tags:
            test_equi_class,
            no_test_boundary,
            test_interface,
            test_fault_inj,
            no_test_req_based

        **Test Techniques**

        This test is a collection of links to tests to cover interfaces and dynamic behavior of phm binaries.
        This test spec shall demonstrate the conformance to the architecture, requirements are verified by remaining binary tests.
        For this integration test, no additional boundaries have been identified compared to the boundaries already tested on component level.

        **Interfaces lib-phm**

        +-------------------------------+--------------------------------------------+------------------------------------------------------------------+
        | Interface                     | Test details                               | Test                                                             |
        +===============================+============================================+==================================================================+
        | IF_STR_FLATCFG                | - librb-phm can read the supervised        | :need:`TS_BINARY_SUPERVISED-ENTITY-CHECKPOINTS`                  |
        |                               |   entity metadata to send checkpoints      |                                                                  |
        |                               |   to rb-phmd                               |                                                                  |
        +-------------------------------+--------------------------------------------+------------------------------------------------------------------+
        | IF_ARA_LOG                    | - librb-phm logs via DLT                   | :need:`TS_BINARY_SUPERVISED_ENTITY_FLATBUFFER_COMPATIBILITY`     |
        +-------------------------------+--------------------------------------------+------------------------------------------------------------------+
        | IF_OS,                        | - librb-phm runs on POSIX OS,              | ALL BTs (librb-phm running on QNX and Linux), links against      |
        | IF_ARA_CORE_DATATYPES         |   makes use of core types                  | core-types library                                               |
        +-------------------------------+--------------------------------------------+------------------------------------------------------------------+
        | IF_COM_PIPC_SOCKET            | - librb-phm is able to send                | :need:`TS_BINARY_SUPERVISED-ENTITY-CHECKPOINTS`                  |
        |                               |   checkpoints via IPC to rb-phmd           |                                                                  |
        +-------------------------------+--------------------------------------------+------------------------------------------------------------------+
        | PUB_ARA_PHM_SUPERVISED_ENTITY | - Provided SupervisedEntity API is used by | :need:`TS_BINARY_SUPERVISED-ENTITY-CHECKPOINTS`                  |
        |                               |   test application to report checkpoints   |                                                                  |
        +-------------------------------+--------------------------------------------+------------------------------------------------------------------+

        **Dynamic Behavior librb-phm**

        +------------------------+--------------------------------------------+-----------------------------------------------------------------------------------+
        | Behavior Description   | Details                                    | Test                                                                              |
        +========================+============================================+===================================================================================+
        | Construction           | | - Success: Successful init (S10, S20)    | | :need:`TS_BINARY_SUPERVISED-ENTITY-CHECKPOINTS`                                 |
        |                        | | - Error: Invalid phm process config (E10)| | :need:`TS_BINARY_SUPERVISED_ENTITY_FLATBUFFER_COMPATIBILITY`                    |
        |                        | | - Error: No connection to rb-phmd        | | :need:`TS_BINARY_SUPERVISED_ENTITY_NO_CONNECTION_TO_PHMD`                       |
        +------------------------+--------------------------------------------+-----------------------------------------------------------------------------------+
        | Runtime                | - Success: Report checkpoints to rb-phmd   | :need:`TS_BINARY_SUPERVISED-ENTITY-CHECKPOINTS`                                   |
        |                        |   (S30)                                    |                                                                                   |
        +------------------------+--------------------------------------------+-----------------------------------------------------------------------------------+
        | Deconstruction         | - Success: Close IPC connection            | UT: :ref:`destructor_closesInitializedSocket<destructor_closesInitializedSocket>` |
        +------------------------+--------------------------------------------+-----------------------------------------------------------------------------------+

    """
    assert True

def test_binary_integration_recovery_lib():
    """Test specification for binary integration of recovery lib.

    .. test_spec:: test_binary_integration_recovery_lib
        :id: TS_BINARY_INTEGRATION_RECOVERY_LIB
        :status: accepted
        :tests:
            SB_PHM-RECOVERY-NOTIFICATION-LIB
        :tags:
            test_equi_class,
            no_test_boundary,
            test_interface,
            test_fault_inj,
            no_test_req_based

        **Test Techniques**

        This test is a collection of links to tests to cover interfaces and dynamic behavior of phm binaries.
        This test spec shall demonstrate the conformance to the architecture, requirements are verified by remaining binary tests.
        For this integration test, no additional boundaries have been identified compared to the boundaries already tested on component level.

        **Interfaces librb-recovery-notification**

        +-------------------------------+--------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
        | Interface                     | Test details                               | Test                                                                                                                 |
        +===============================+============================================+======================================================================================================================+
        | IF_ARA_COM_SKELETON           | - librb-recovery-notification provides     | :need:`TS_BINARY_RECOVERY-HANDLER-VALID-RESPONSE`                                                                    |
        |                               |   ara::com service for communication       | :need:`TS_BINARY_RECOVERY-HANDLER-RESPONSE-TIMEOUT`                                                                  |
        |                               |   with rb-phmd                             |                                                                                                                      |
        +-------------------------------+--------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
        | IF_ARA_LOG                    | - librb-recovery-notification logs via DLT | SCT: :ref:`VerifyRecoveryHandlerInvocationWhenFGCreationFails<VerifyRecoveryHandlerInvocationWhenFGCreationFails>`   |
        |                               |                                            | Note: Logging only in case of an error, that can only be tested                                                      |
        |                               |                                            | on SCT level.                                                                                                        |
        +-------------------------------+--------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
        | IF_OS,                        | - librb-recovery-notification runs on ,    | ALL BTs (librb-recovery-notification running on QNX and Linux),                                                      |
        | IF_ARA_CORE_DATATYPES         |   POSIX OS makes use of core types         | links against core-types library                                                                                     |
        +-------------------------------+--------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
        | PUB_ARA_PHM_RECOVERY_ACTION   | - Provided RecoveryAction API is used by   | :need:`TS_BINARY_RECOVERY-HANDLER-VALID-RESPONSE`                                                                    |
        | IF_STATE_CLIENT               |   StmSimulator app. Types from             |                                                                                                                      |
        |                               |   IF_STATE_CLIENT are provided as part     |                                                                                                                      |
        |                               |   of the API                               |                                                                                                                      |
        +-------------------------------+--------------------------------------------+----------------------------------------------------------------------------------------------------------------------+

        **Dynamic Behavior librb-recovery-notification**

        +------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Behavior Description   | Details                                                    | Test                                                                                                     |
        +========================+============================================================+==========================================================================================================+
        | Construction           | | - Success: Successful init (S10, S20)                    | | :need:`TS_BINARY_RECOVERY-HANDLER-VALID-RESPONSE`                                                      |
        +------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Runtime                | | - Error: Cannot offer service instance (E20)             | | UT: :ref:`VerifyOfferRecoveryHandlerService<VerifyOfferRecoveryHandlerService>`                        |
        |                        | | - Success: 0 RecoveryHandler invocation (S30->S70)       | | :need:`TS_BINARY_RECOVERY-HANDLER-NOT-AVAILABLE`                                                       |
        |                        | | - Success: 1 RecoveryHandler invocation (S30-S60)        | | :need:`TS_BINARY_RECOVERY-HANDLER-VALID-RESPONSE`                                                      |
        |                        | | - Success: Multiple RecoveryHandler invocation (S30-S60) | | :need:`TS_BINARY_RECOVERY-HANDLER-ASYNC-MEMORY_RESOURCE-EXHAUSTED`                                     |
        |                        | | - Success: RecoveryHandler returns true (S60)            | | :need:`TS_BINARY_RECOVERY-HANDLER-VALID-RESPONSE`                                                      |
        |                        | | - Success: RecoveryHandler returns false (S60)           | | :need:`TS_BINARY_RECOVERY-HANDLER-RESPONSE-FALSE-ASYNC`                                                |
        |                        | | - Error: Memory pool exceeded (E30)                      | | :need:`TS_BINARY_RECOVERY-HANDLER-ASYNC-MEMORY_RESOURCE-EXHAUSTED`                                     |
        |                        | | - Success: Stop offering service instance (S61)          | | SCT: :ref:`VerifyRecoveryActionConstruction<VerifyRecoveryActionMoveConstruction>`                     |
        +------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Deconstruction         | - Success: Stop offering service instance (S70)            | SCT: :ref:`VerifyDestructorStopsOffering<VerifyDestructorStopsOffering>`                                 |
        +------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+

    """
    assert True
