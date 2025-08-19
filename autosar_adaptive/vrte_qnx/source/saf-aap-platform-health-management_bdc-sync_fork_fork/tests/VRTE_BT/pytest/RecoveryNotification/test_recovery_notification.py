# =================================================================================
#  C O P Y R I G H T
# ---------------------------------------------------------------------------------
#  copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =================================================================================
"""Test for recovery notification.

**Test Scope**
    The test is using the following artifacts:
        - Executable: rb-phmd
        - Library: librb-phm
        - Dependent libraries without mocking
        - Runtime dependent daemons required for:
            - rb-phmd
            - DLT logging

**Test Design**
    The test used the default 'TestFramework' configuration. For details refer to:
        - tests/framework/phmtest-plugin/model_ar-21-11/`*`.arxml

    The test simulates STM recovery handler (StmSimulator).
    The test reports checkpoints to the librb-phm via the tester daemon and phmtest-lib (plugin).
    The test specifies a checkpoint flow and forwards it to the phmtest-lib.
    The test triggers the specified checkpoint flow (signal to phmtest-lib).
    The test verifies the rb-phmd internal state via DLT messages.
"""
import re

import pytatoo
import pytest

from tools.check_dlt.check_dlt import (
    CountBehavior,
    check_dlt_messages,
    wait_for_matches,
    wait_for_matches_timestamps,
)
from tools.ted_facade.ted_facade import (
    PHMTEST0_PROTOTYPE1_SPECIFIER,
    PHMTEST0_PROTOTYPE2_SPECIFIER,
    CheckpointReport,
    CheckpointReportInLoop,
    Delay,
    ProcessEvents,
    TedFacade,
)
from tools.tester_daemon_com.ted_exm_plugin import (
    FG0_MON1_INIT_FGSTATE,
    FG0_MON3_MIN_PROCESS_ERROR_FGSTATE,
    FG0_MON4_MAX_PROCESS_ERROR_FGSTATE,
    FG0_MON5_NO_PROCESS_ERROR_FGSTATE,
    FG0_MON6_MODEA_FGSTATE,
    FG0_MON9_CFG1_FGSTATE,
    FG0_MON9_CFG2_FGSTATE,
    FG0_MON11_FGSTATE,
    PHMTEST_0_PROCESS,
    PHMTEST_1_PROCESS,
    PROC_INITIALIZING,
    PROC_RUNNING,
    PROC_STARTING,
    PROC_TERMINATED,
    PROC_TERMINATING,
)


def helper_stopped_global_supervision_gsv_1(get_ted_facade, fg_state=FG0_MON1_INIT_FGSTATE):
    """Helper for moving global supervision gsv_1 to stopped."""
    ted : TedFacade = get_ted_facade
    ted.setup([
        ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=fg_state),
        #   Correct asv_prc0_prt0_201, asv_prc0_prt0_202
        CheckpointReportInLoop(CheckpointId=201,times=4),
        CheckpointReportInLoop(CheckpointId=202,times=4),
        # Trigger OK state for Global Supervision gsv_1
        #   Correct dsv_prc0_prt0_307_308
        CheckpointReport(CheckpointId=307), Delay(25),
        CheckpointReport(CheckpointId=308), Delay(80),
        #   Correct asv_prc0_prt0_201, asv_prc0_prt0_202
        CheckpointReportInLoop(CheckpointId=201,times=4),
        CheckpointReportInLoop(CheckpointId=202,times=4),
        # Trigger STOPPED state for Global Supervision gsv_1
        #   expired dsv_prc0_prt0_307_308
        CheckpointReport(CheckpointId=307), Delay(10),
        CheckpointReport(CheckpointId=308), Delay(100),
        #   Correct asv_prc0_prt0_201, asv_prc0_prt0_202
        CheckpointReportInLoop(CheckpointId=201,times=4),
        CheckpointReportInLoop(CheckpointId=202,times=4),
        Delay(100),
        #   Correct asv_prc0_prt0_201, asv_prc0_prt0_202
        CheckpointReportInLoop(CheckpointId=201,times=4),
        CheckpointReportInLoop(CheckpointId=202,times=4),
        Delay(100),
        #   Correct asv_prc0_prt0_201, asv_prc0_prt0_202
        CheckpointReportInLoop(CheckpointId=201,times=4),
        CheckpointReportInLoop(CheckpointId=202,times=4),
        Delay(105),
        ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=fg_state),
    ])
    ted.start_flow()

def helper_stopped_global_supervision_gsv_2(get_ted_facade, fg_state=FG0_MON9_CFG1_FGSTATE):
    """Helper for moving global supervision gsv_2 to stopped."""
    ted : TedFacade = get_ted_facade
    ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON6_MODEA_FGSTATE),
            CheckpointReport(CheckpointId=501), Delay(10),
            CheckpointReport(CheckpointId=501), Delay(11000),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=fg_state),
        ])
    ted.start_flow()

def helper_stopped_global_supervision_gsv_5(get_ted_facade, fg_state=FG0_MON9_CFG1_FGSTATE):
    """Helper for moving global supervision gsv_5 to stopped."""
    ted : TedFacade = get_ted_facade
    ted.setup([
        ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=fg_state),
        # Trigger OK state for Global Supervision gsv_5
        #   Correct dsv_prc0_prt2_305_306
        CheckpointReport(CheckpointId=305, instanceSpecifier=PHMTEST0_PROTOTYPE2_SPECIFIER), Delay(25),
        CheckpointReport(CheckpointId=306, instanceSpecifier=PHMTEST0_PROTOTYPE2_SPECIFIER), Delay(80),
        # Trigger STOPPED state for Global Supervision gsv_5
        #   expired dsv_prc0_prt2_305_306
        CheckpointReport(CheckpointId=305, instanceSpecifier=PHMTEST0_PROTOTYPE2_SPECIFIER), Delay(5),
        CheckpointReport(CheckpointId=306, instanceSpecifier=PHMTEST0_PROTOTYPE2_SPECIFIER), Delay(105),
        Delay(305),
        ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=fg_state),
    ])
    ted.start_flow()

def helper_stopped_global_supervision_gsv_4_multiple_rcns(get_ted_facade):
    """Helper for moving global supervision gsv_4_multiple_rcns to stopped."""
    ted: TedFacade = get_ted_facade
    ted.setup([
        ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON11_FGSTATE),

        #   Correct asv_multiple_rcns_prc0_prt1_203 -> gsv_4_multiple_rcns is in OK
        CheckpointReportInLoop(CheckpointId=203, times=4, instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER),

        # Failed asv_multiple_rcns_prc0_prt1_203 -> gsv_4_multiple_rcns is in FAILED
        Delay(110),

        # Failed asv_multiple_rcns_prc0_prt1_203 -> gsv_4_multiple_rcns is in FAILED
        Delay(110),

        # Expired asv_multiple_rcns_prc0_prt1_203 -> gsv_4_multiple_rcns is in EXPIRED, timer starts for measuring expiredSupervisionTolerance (0.1s)
        Delay(110),

        # gsv_4_multiple_rcns is in STOPPED -> Recovery notification gets fired
        Delay(110),

        ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON11_FGSTATE),
    ])
    ted.start_flow()

class TestRecoveryNotification:
    """Test specification for recovery notification.

    .. test_spec:: TestRecoveryNotification
        :id: TS_BINARY_QUAL_RECOVERY-NOTIFICATION
        :status: accepted
        :tags:
            test_equi_class,
            test_req_based,
            test_fault_inj,
            test_boundary,
            no_test_interface
        :tests:
            SB_PHM-RECOVERY-NOTIFICATION-LIB,
            SB_EXE_RB-PHMD

        **Test Techniques**

        Boundaries for the recovery notification behavior are covered exhaustively on unit test level (refer to :need:`TS_UT_RECOVERYNOTIFICATION-RECOVERYACTION` and `TS_UT_RECOVERYNOTIFICATION-RECOVERYACTIONIMPL`), while boundaries of the configuration values are covered in Factory SCT (:need:`TS_CT_FACTORY`).
        Furthermore it is tested on software component level in regards of state transition and fault injection.
        On binary level, boundaries for the core functionality of recovery notification are exercised.

        All tests that do not explicitely note sync/async behaviour, will be executed in both manners.

        +-------------------+-----------------------------------------------------------------------+---------------------+----------------------------------------------------+----------------------------------------------------------------------------------------+
        | Feature           | Requirements                                                          | Test Method         | Details / Equivalence classes                      | Test                                                                                   |
        +===================+=======================================================================+=====================+====================================================+========================================================================================+
        | Disabled          | :need:`SWS_PHM_01148`,                                                | Requirements-based  | Verify that the final timeout is reached when the  | :any:`test_recovery_handler_not_available`                                             |
        | RecoveryHandler   | :need:`SWS_SAF_PHM_RECOVERY_ACTION_00036`,                            |                     | recovery handler service is not available.         |                                                                                        |
        | service           | :need:`SWS_SAF_WATCHDOG_REACTION_UNAVAILABLE_RECOVERY_HANDLER_00004`  |                     |                                                    |                                                                                        |
        +-------------------+-----------------------------------------------------------------------+---------------------+----------------------------------------------------+----------------------------------------------------------------------------------------+
        | Successful        | :need:`SWS_PHM_01147`,                                                | Requirements-based, | Verify that the trigger of RecoveryHandler method  | | - Boundary test for minimal (20ms) and maximal (10s) recovery timeout:               |
        | RecoveryHandler   | :need:`TPS_MANI_01280`,                                               | Boundary            | by PHM daemon succeeds when stm responds within    | | :any:`test_recovery_handler_valid_response_boundary_values`                          |
        | invocation        | :need:`SWS_PHM_00101`,                                                |                     | the configured recovery timeout.                   | | - Boundary test for middle recovery timeout (5s):                                    |
        |                   | :need:`TPS_MANI_03516`                                                |                     |                                                    | | :any:`test_recovery_handler_async_memory_resource_not_exhausted`                     |
        |                   |                                                                       |                     | Equivalence classes:                               |                                                                                        |
        |                   |                                                                       |                     | 20ms <= *recoveryTimeout* <= 10s                   |                                                                                        |
        |                   |                                                                       |                     |                                                    |                                                                                        |
        |                   |                                                                       |                     |                                                    |                                                                                        |
        |                   |                                                                       |                     |                                                    |                                                                                        |
        |                   +-----------------------------------------------------------------------+---------------------+----------------------------------------------------+----------------------------------------------------------------------------------------+
        |                   | :need:`SWS_PHM_00101`                                                 | Boundary            | Verify the trigger of RecoveryHandler method with  | | Boundary test for process execution error:                                           |
        |                   |                                                                       |                     | min/mid/max values for ProcessExecutionError for   | | :any:`test_recovery_handler_min_max_process_execution_error`                         |
        |                   |                                                                       |                     | different FunctionGroupStates.                     | |    - Minimum ProcessExecutionError: 1                                                |
        |                   |                                                                       |                     |                                                    | |    - Mid ProcessExecutionError: 222                                                  |
        |                   |                                                                       |                     | Equivalence classes:                               | |    - Maximum ProcessExecutionError: 4294967295                                       |
        |                   |                                                                       |                     | 1 <= processExecutionError <= 4294967295           |                                                                                        |
        |                   +-----------------------------------------------------------------------+---------------------+----------------------------------------------------+----------------------------------------------------------------------------------------+
        |                   | :need:`SWS_PHM_00101`                                                 | Fault injection     | Verify that the ProcessExecutionError of the       | :any:`test_recovery_handler_processexecutionerror_inter_process_supervision`           |
        |                   |                                                                       |                     | process that caused the supervision failure is     |                                                                                        |
        |                   |                                                                       |                     | sent, in case multiple processes with different    |                                                                                        |
        |                   |                                                                       |                     | ProcessExecutionError are part of the supervision. |                                                                                        |
        |                   |                                                                       |                     |                                                    |                                                                                        |
        |                   |                                                                       |                     | This is verified with the *maximal* (10s) recovery |                                                                                        |
        |                   |                                                                       |                     | timeout.                                           |                                                                                        |
        |                   +-----------------------------------------------------------------------+---------------------+----------------------------------------------------+----------------------------------------------------------------------------------------+
        |                   | :need:`SWS_PHM_01147`,                                                | Boundary            | Verify the trigger of RecoveryHandler method by    | :any:`test_recovery_handler_valid_response_service_reconnected`                        |
        |                   | :need:`TPS_MANI_01280`,                                               |                     | PHM daemon succeeds when the service was not       |                                                                                        |
        |                   | :need:`SWS_PHM_00101`,                                                |                     | available when phm started or lost connectivity    |                                                                                        |
        |                   | :need:`TPS_MANI_03516`,                                               |                     | after phm startup, but became available again      |                                                                                        |
        |                   | :need:`SWS_SAF_PHM_RECOVERY_ACTION_00036`                             |                     | before RecoveryHandler was invoked                 |                                                                                        |
        |                   +-----------------------------------------------------------------------+---------------------+----------------------------------------------------+----------------------------------------------------------------------------------------+
        |                   | :need:`SWS_SAF_PHM_RECOVERY_ACTION_00036`                             | Requirements-based, | Verify that the returned future contains the       | :any:`test_recovery_handler_response_async_promise_result_false`                       |
        |                   |                                                                       | Fault injection     | isSuccess == false, if source future result is     |                                                                                        |
        |                   |                                                                       |                     | false.                                             |                                                                                        |
        |                   |                                                                       |                     |                                                    |                                                                                        |
        |                   |                                                                       |                     | Only applicable for async execution.               |                                                                                        |
        |                   +-----------------------------------------------------------------------+---------------------+----------------------------------------------------+----------------------------------------------------------------------------------------+
        |                   | :need:`SWS_SAF_PHM_RECOVERY_ACTION_00036`,                            | Requirements-based  | Verify that the memory resource is not exhausted,  | :any:`test_recovery_handler_async_memory_resource_not_exhausted`                       |
        |                   | :need:`SWS_SAF_PHM_RECOVERY_ACTION_MEMORY_RESOURCE_CONSTRUCTOR_00042` |                     | if not too many promises are in use in parallel.   |                                                                                        |
        |                   |                                                                       |                     |                                                    |                                                                                        |
        |                   |                                                                       |                     | Only applicable for async execution.               |                                                                                        |
        +-------------------+-----------------------------------------------------------------------+---------------------+----------------------------------------------------+----------------------------------------------------------------------------------------+
        | Timed out         | :need:`SWS_PHM_01147`,                                                | Boundary,           | Verify that the Recovery notification times out,   | | - Boundary test for minimal (20ms), middle (5s), maximum (10s) recovery timeout:     |
        | RecoveryHandler   | :need:`TPS_MANI_01280`,                                               | Fault injection     | when stm does not respond within the configured    | | :any:`test_recovery_handler_response_timeout_boundary_values`                        |
        | invocation        | :need:`SWS_PHM_00101`,                                                |                     | recovery notification timeout.                     |                                                                                        |
        |                   | :need:`SWS_SAF_PHM_RECOVERY_ACTION_00036`                             |                     |                                                    |                                                                                        |
        |                   |                                                                       |                     | Equivalence classes:                               |                                                                                        |
        |                   |                                                                       |                     | 20ms <= *recoveryTimeout* <= 10s                   |                                                                                        |
        +-------------------+-----------------------------------------------------------------------+---------------------+----------------------------------------------------+----------------------------------------------------------------------------------------+
        | Failed            | :need:`SWS_SAF_PHM_RECOVERY_ACTION_00036`,                            | Requirements-based  | Verify that the memory resource is exhausted,      | :any:`test_recovery_handler_async_memory_resource_exhausted`                           |
        | parallel async    | :need:`SWS_SAF_PHM_RECOVERY_ACTION_MEMORY_RESOURCE_CONSTRUCTOR_00042` |                     | if too many promises are in use in parallel.       |                                                                                        |
        | RecoveryHandler   |                                                                       |                     |                                                    |                                                                                        |
        | invocation        |                                                                       |                     |                                                    |                                                                                        |
        +-------------------+-----------------------------------------------------------------------+---------------------+----------------------------------------------------+----------------------------------------------------------------------------------------+

    """

    @pytest.mark.usefixtures('restart_stm_phm_and_ted')
    @pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 0'),('StmSimulator', '-m 0 --async')], indirect=True)
    def test_recovery_handler_not_available(self, get_ted_facade, get_dlt):
        """Test for unavailable recovery handler.

        .. test_spec:: test_recovery_handler_not_available
            :id: TS_BINARY_RECOVERY-HANDLER-NOT-AVAILABLE
            :status: accepted
            :tests:
                SWS_PHM_01148,
                SWS_SAF_WATCHDOG_REACTION_UNAVAILABLE_RECOVERY_HANDLER_00004,
                SB_EXE_RB-PHMD,
                SB_PHM-RECOVERY-NOTIFICATION-LIB,
                DD_RECOVERY_SET-TIMEOUT-IF-PROXY-NOT-AVAILABLE,
                SWS_SAF_PHM_RECOVERY_ACTION_00036
            :tags: no_test_*

            **Verify that the final timeout is reached when the recovery handler service is not available.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_1
                    :end-before: end_rcn_1

                For the full configuration, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Restart StmSimulator with command line options "-m 0 (--async)".
                    - The above command line arguments (-m 0) trigger StopOffer in StmSimulator.
                    - The above command line arguments (--async) make the StmSimulator use the asynchronous variant \
                        of the RecoveryAction API. The test is executed twice: once with the synchronous variant, \
                        once with the async variant.
                2. Start/Restart PHM daemon and tester daemon
                3. Load phmtest-lib plugin
                4. Setup and trigger checkpoint flow:
                    - Trigger OK state for Global Supervision gsv_1
                    - Trigger STOPPED state for Global Supervision gsv_1
                        - Error injection is via incorrect state for Deadline Supervision dsv_prc0_prt0_307_308. \
                            (Failing MaxDeadline)

                **Expected Result:**
                    - Global supervision gsv_1 is STOPPED.
                    - Service call is not available for Recovery Notification rcn_1.
                    - Final timeout is reached for Recovery Notification rcn_1.

        """
        # 1. Restart StmSimulator
        # 2. Start/Restart PHM daemon and tester daemon
        # see input fixtures

        # 3. Load phmtest-lib plugin
        # 4. Setup and trigger checkpoint flow
        dlt: pytatoo.dlt.DltReader = get_dlt
        helper_stopped_global_supervision_gsv_1(get_ted_facade)

        # Expected Result:
        flag_found, time_gsv_stopped = wait_for_matches_timestamps(dlt, ['gsv_1', ' STOPPED'])
        assert flag_found

        flag_found, time_rec_no_service = wait_for_matches_timestamps(dlt, \
            ['rcn_1', 'could not invoke RecoveryHandler', 'service is not available'])
        assert flag_found

        flag_found, time_rec_final_timeout = wait_for_matches_timestamps(dlt, ['rcn_1', 'Final timeout state reached'])
        assert flag_found

        assert (time_gsv_stopped[0] <= time_rec_no_service[0])
        assert (time_rec_no_service[0] <= time_rec_final_timeout[0])

    # Note: Starting timestamps in recovery-notification and StmSimulator are slightly different due to different
    # binaries.  Tolerance (~50ms) is considered to receive correct response.
    @pytest.mark.usefixtures('restart_stm_phm_and_ted')
    @pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 0'),('StmSimulator', '-m 1 -r 0 --async -t 3'),('StmSimulator', '-m 1 -r 9950 --async -t 3')], indirect=True)
    def test_recovery_handler_valid_response_boundary_values(self, request, get_ted_facade, get_dlt):
        """Test for valid response (boundary values) of recovery handler.

        .. test_spec:: test_recovery_handler_valid_response_boundary_values
            :id: TS_BINARY_RECOVERY-HANDLER-VALID-RESPONSE
            :status: accepted
            :tests:
                SWS_PHM_01147,
                TPS_MANI_01280,
                SWS_PHM_00101,
                SB_EXE_RB-PHMD,
                TPS_MANI_03516,
                SB_PHM-RECOVERY-NOTIFICATION-LIB,
                SWS_SAF_PHM_RECOVERY_ACTION_00036
            :tags: no_test_*

            **Verify that the trigger of RecoveryHandler method by PHM daemon succeeds when stm responds within the
            configured *minimal* (20ms) and *maximal* (10s) recovery timeout.**

            **Configuration:**
                Used in Run 1 & 2:
                    .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                        :language: html
                        :start-after: begin_rcn_1
                        :end-before: end_rcn_1

                    For the full configuration, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

                Used in Run 3:
                    .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                        :language: html
                        :start-after: begin_rcn_2
                        :end-before: end_rcn_2

                    For the full configuration, see :ref:`Global Supervision gsv_2 <bt_config_gsv_2>`.

            **Test Steps**

                1. Restart StmSimulator with command line options "-m 1 (--async -t 3) -r 0 OR -r 9950".
                    - The above command line arguments (-m 1) trigger Offer in StmSimulator.
                    - The above command line arguments (--async) make the StmSimulator use the asynchronous variant \
                        of the RecoveryAction API. The test is executed twice: once with the synchronous variant, once \
                        with the async variant.
                    - The command line arguments "-t 3" set number of threads.
                    - Run 1 & 2: The above command line arguments (-r 0) set response time of recovery handler to 0 ms. \
                        and use gsv_1 and rcn_1 in the test. For following test steps and result: id == 1
                    - Run 3: The above command line arguments (-r 9950) set response time of recovery handler to 9950 ms \
                        and use gsv_2 and rcn_2 in the test. For following test steps and result: id == 2
                        - Note: This configuration is not easily testable in synchronous StmSimulator mode, as also two \
                            irrelevant recovery notifications are fired in parallel, so three overall. \
                            Means: it could take up to nearly 30s to get the result of rcn_2 as for each rcn StmSimulator \
                            it sleeps 9950ms. Thus this test is only executed in async mode. The async implementation is \
                            used anyways also by the sync implementation in an encapsulated manner.
                2. Start/Restart PHM daemon and tester daemon
                3. Load phmtest-lib plugin
                4. Setup and trigger checkpoint flow:
                    - Configure gsv_<id> with rcn_<id>. rcn_1 has timeout=20ms, rcn_2 has timeout=10s.
                    - Trigger OK state for Global Supervision gsv_<id>
                    - Trigger STOPPED state for Global Supervision gsv_<id>

                **Expected Result:**
                    - Global supervision gsv_<id> is STOPPED.
                    - Service call is available for Recovery Notification rcn_<id>. Start timestamp is logged.
                    - Correct response is received from the Recovery handler call for Recovery Notification rcn_<id>.
                    - StmSimulator logs following notification details.
                        - Execution error is 222.
                        - Impacted FG is MachineFG.
                        - Type of failed supervision in Run 1 & 2 it is 1, in Run 3 & 4 it is 2.

        """
        # 1. Restart StmSimulator
        # 2. Start/Restart PHM daemon and tester daemon
        # see input fixtures

        # 3. Load phmtest-lib plugin
        # 4. Setup and trigger checkpoint flow
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Retrieve fixture parameter of restart_stm to determine which configuration should be used
        _, binary_arguments = request.node.callspec.params.get('restart_stm')
        waittime = int (re.search(r'\d+', binary_arguments.split('-r ')[1]).group())

        if waittime == 0:
            config_id = '1'
            type_of_failed_sv = '1'
            helper_stopped_global_supervision_gsv_1(get_ted_facade)
        else:
            config_id = '2'
            type_of_failed_sv = '2'
            helper_stopped_global_supervision_gsv_2(get_ted_facade)

        # Expected Result:
        flag_found, time_gsv_stopped = wait_for_matches_timestamps(dlt, ['gsv_' + config_id, ' STOPPED'])
        assert flag_found

        flag_found, time_rec_available_service = wait_for_matches_timestamps(dlt, \
            ['rcn_' + config_id, 'RecoveryHandler invoked', 'timestamp'])
        assert flag_found

        # Starting timestamp for StmSimulator is logged only for debugging purpose.
        flag_found = wait_for_matches(dlt, ['StmSimulator', 'Start timestamp'])
        assert flag_found

        flag_found, time_rec_corr_resp = wait_for_matches_timestamps(dlt, ['rcn_' + config_id, 'Correct response received'])
        assert flag_found

        assert (time_gsv_stopped[0] <= time_rec_available_service[0])
        assert (time_rec_available_service[0] <= time_rec_corr_resp[0])

        flag_found = wait_for_matches(dlt, ['StmSimulator', 'Execution error is', ' 222'])
        assert flag_found

        flag_found = wait_for_matches(dlt, ['StmSimulator', 'Impacted FG', 'MachineFG'])
        assert flag_found

        flag_found = wait_for_matches(dlt, ['StmSimulator', 'Type of failed supervision', type_of_failed_sv])
        assert flag_found


    @pytest.mark.usefixtures('restart_stm_phm_and_ted')
    @pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 0')], indirect=True)
    @pytest.mark.parametrize(('started_in_function_group_state','expected_process_error'), [(FG0_MON9_CFG1_FGSTATE, 222), (FG0_MON3_MIN_PROCESS_ERROR_FGSTATE, 1), \
         (FG0_MON4_MAX_PROCESS_ERROR_FGSTATE, 4294967295), (FG0_MON5_NO_PROCESS_ERROR_FGSTATE, 0)])
    def test_recovery_handler_min_max_process_execution_error(self, started_in_function_group_state, expected_process_error, get_ted_facade, get_dlt):
        """Test for recovery handler with boundary values of process execution error.

        .. test_spec:: test_recovery_handler_min_max_process_execution_error
            :id: TS_BINARY_RECOVERY-HANDLER-MIN-MAX-PROCESS-EXECUTION-ERROR
            :status: accepted
            :tests:
                SWS_PHM_00101,
                SB_PHM-RECOVERY-NOTIFICATION-LIB
            :tags: no_test_*

            **Verify the trigger of RecoveryHandler method with min/mid/max values for ProcessExecutionError for
            different FunctionGroupStates.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_5
                    :end-before: end_rcn_5

                For the full configuration, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Restart StmSimulator with command line options "-m 1 -r 0".
                    - The above command line arguments (-m 1) trigger Offer in StmSimulator.
                    - The above command line arguments (-r 0) set response time of recovery handler to 0 ms.
                2. Start/Restart PHM daemon and tester daemon
                3. Load phmtest-lib plugin
                4. Setup and trigger checkpoint flow:
                    - Configure gsv_5 with rcn_5. rcn_5 has timeout=10ms.
                    - Start Process0 in different FunctionGroupStates (FG0_MON1_INIT_FGSTATE, FG0_MON3_MIN_PROCESS_ERROR_FGSTATE, \
                        FG0_MON4_MAX_PROCESS_ERROR_FGSTATE and FG0_MON5_NO_PROCESS_ERROR_FGSTATE) with different ProcessExecutionError \
                        configured (222, 1, UINT32_MAX, 0)
                    - Trigger OK state for Global Supervision gsv_5
                    - Trigger STOPPED state for Global Supervision gsv_5
                        - Error injection is via incorrect state for Deadline Supervision dsv_prc0_prt2_305_306. \
                            (Failing MinDeadline)

                **Expected Result:**
                    - Global supervision gsv_5 is STOPPED.
                    - Service call is available for Recovery Notification rcn_5.
                    - The correct ProcessExecutionError is logged, conforming to the FunctionGroupState that Process0 was started in.
                    - Correct response is received from the Recovery handler call for Recovery Notification rcn_5.
        """
        # 1. Restart StmSimulator
        # 2. Start/Restart PHM daemon and tester daemon
        # see input fixtures

        # 3. Load phmtest-lib plugin
        # 4. Setup and trigger checkpoint flow
        dlt: pytatoo.dlt.DltReader = get_dlt
        helper_stopped_global_supervision_gsv_5(get_ted_facade, fg_state=started_in_function_group_state)

        # Expected Result:
        assert wait_for_matches(dlt, ['gsv_5', ' STOPPED'])
        assert wait_for_matches(dlt, ['rcn_5', 'RecoveryHandler invoked'])
        assert wait_for_matches(dlt, ['rcn_5', 'Correct response received'])
        assert wait_for_matches(dlt, ['StmSimulator', 'Execution error is', ' '+str(expected_process_error)])
        assert wait_for_matches(dlt, ['StmSimulator', 'Impacted FG', 'MachineFG'])
        assert wait_for_matches(dlt, ['StmSimulator', 'Type of failed supervision', '1'])

    @pytest.mark.usefixtures('restart_stm_phm_and_ted')
    @pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 850'), ('StmSimulator', '-m 1 -r 850 --async -t 5')], indirect=True)
    @pytest.mark.parametrize(('number_of_source_checkpoints','expected_execution_error'), [(1, 444), (2, 222)])
    def test_recovery_handler_processexecutionerror_inter_process_supervision(self,number_of_source_checkpoints, expected_execution_error, get_ted_facade, get_dlt):
        """Test for recovery handler with process execution errors of multiple processes.

        .. test_spec:: test_recovery_handler_processexecutionerror_inter_process_supervision
            :id: TS_BINARY_RECOVERY-PROCESSEXECUTINOERROR-INTER-PROCESS-SUPERVISION
            :status: accepted
            :tests:
                SWS_PHM_00101,
                SB_PHM-RECOVERY-NOTIFICATION-LIB
            :tags: no_test_*

            **Verify that the ProcessExecutionError of the process that caused the supervision failure is sent, in case
            multiple processes with different ProcessExecutionError are part of the supervision**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_5
                    :end-before: end_rcn_5

                For the full configuration, see :ref:`Global Supervision gsv_2 <bt_config_gsv_2>`.

            **Test Steps**
                1. Restart StmSimulator with command line options "-m 1 -r 9950 (--async)".
                    - The above command line arguments (-m 1) trigger Offer in StmSimulator.
                    - The above command line arguments (-r 9950) set response time of recovery handler to 9950 ms.
                    - The above command line arguments (--async) make the StmSimulator use the asynchronous variant \
                        of the RecoveryAction API. The test is executed twice: once with the synchronous variant, once \
                        with the async variant.
                2. Start/Restart PHM daemon and tester daemon
                3. Load phmtest-lib plugin
                4. Setup and trigger checkpoint flow:
                    - Start Process0 with configured ProcessExecutionError 1
                    - Start Process1 with configuration ProcessExecutionError 222
                    - Trigger expiration of deadline supervision dsv_prc0_prc1_prt0_301_302, which is configured across process0 and process1
                        - First Run: Report source checkpoint once: Missing target checkpoint by Process1
                        - Second Run: Report source checkpoint twice: Duplicate source error, reported by Process0

                **Expected Result:**
                    - dsv_prc0_prc1_prt0_301_302 moves to EXPIRED, gsv_5 moves to STOPPED
                    - RecoveryHandler is invoked with
                        - First test run: ProcessExecutionError of Process1 (444)
                        - Second test run: ProcessExecutioNError of Process0 (222)

        """
        # 1. Restart StmSimulator
        # 2. Start/Restart PHM daemon and tester daemon
        # see input fixtures

        # 3. Load phmtest-lib plugin
        # 4. Setup and trigger checkpoint flow
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted : TedFacade = get_ted_facade
        ted.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON9_CFG1_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON9_CFG2_FGSTATE),
            Delay(1),
            # Run1: Report source once: Missing target checkpoint by process 1
            # Run2: Report source twice: Duplicate source error, reported by process 0
            CheckpointReportInLoop(CheckpointId=301, times=number_of_source_checkpoints),
            Delay(195),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON9_CFG1_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON9_CFG2_FGSTATE),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, ['dsv_prc0_prc1_prt0_301_302', ' EXPIRED'])
        assert wait_for_matches(dlt, ['gsv_5', ' STOPPED'])
        assert wait_for_matches(dlt, ['rcn_5', 'RecoveryHandler invoked'])
        assert wait_for_matches(dlt, ['StmSimulator', 'Execution error is', ' '+ str(expected_execution_error)])
        assert wait_for_matches(dlt, ['StmSimulator', 'Type of failed supervision', '1'])

    @pytest.mark.usefixtures('restart_stm_phm_and_ted')
    @pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 3'), ('StmSimulator', '-m 4')], indirect=True)
    def test_recovery_handler_valid_response_service_reconnected(self, get_ted_facade, get_dlt):
        """Test for valid response of recovery handler with reconnected service.

        .. test_spec:: test_recovery_handler_valid_response_service_reconnected
            :id: TS_BINARY_RECOVERY-HANDLER-VALID-RESPONSE-SERVICE-RECONNECTED
            :status: accepted
            :tests:
                SWS_PHM_01147,
                TPS_MANI_01280,
                SWS_PHM_00101,
                SB_EXE_RB-PHMD,
                TPS_MANI_03516,
                SB_PHM-RECOVERY-NOTIFICATION-LIB,
                SWS_SAF_PHM_RECOVERY_ACTION_00036
            :tags: no_test_*

            **Verify that the trigger of RecoveryHandler method by PHM daemon succeeds when the service was not available when phm started
            or lost connectivity after phm startup, but became available again before RecoveryHandler was invoked**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_1
                    :end-before: end_rcn_1

                For the full configuration, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Restart StmSimulator with command line options "-m 3" and "-m 4" in two consecutive test runs
                    - The command line (-m 3) triggers the StmSimulator to stop offering the RecoveryAction service for 2 seconds.
                    - The command line (-m 4) triggers the StmSimulator to offer the RecoveryAction service with 2 seconds delay.
                2. Start/Restart PHM daemon and tester daemon
                3. Verify that RecoveryAction service instance is not yet available
                4. Make sure the RecoveryAction service instance is available
                5. Report checkpoints such that gsv_1 is moved to STOPPED state

                **Expected Result:**
                    - Global supervision gsv_1 is STOPPED.
                    - Recovery handler is invoked and correct response is received from the Recovery handler call for Recovery Notification rcn_1.

        """
        # 1. Restart StmSimulator
        # 2. Start/Restart PHM daemon and tester daemon
        # see input fixtures
        dlt: pytatoo.dlt.DltReader = get_dlt

        # 3. Verify RecoveryAction service is not yet offered
        assert not check_dlt_messages(dlt.get_list(), ['StmSimulator successfully offered RecoveryAction permanently'])

        # 4. Make sure the RecoveryAction service instance is now available
        assert wait_for_matches(dlt, ['StmSimulator successfully offered RecoveryAction permanently'])

        # 5. Make global supervision gsv_1 move to STOPPED
        helper_stopped_global_supervision_gsv_1(get_ted_facade)

        # Expected Result:
        wait_for_matches(dlt, ['gsv_1', ' STOPPED'])
        wait_for_matches(dlt, \
            ['rcn_1', 'RecoveryHandler invoked', 'timestamp'])
        wait_for_matches(dlt, ['StmSimulator', 'Start timestamp'])
        wait_for_matches(dlt, ['rcn_1', 'Correct response received'])

    # Note: Starting timestamps in recovery-notification and StmSimulator are slightly different due to different
    # binaries.  Tolerance (~50ms) is considered to trigger timeout.
    @pytest.mark.usefixtures('restart_stm_phm_and_ted')
    @pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 70'), ('StmSimulator', '-m 1 -r 70 --async -t 3'),
                                             ('StmSimulator', '-m 1 -r 950'), ('StmSimulator', '-m 1 -r 950 --async -t 3'),
                                             ('StmSimulator', '-m 1 -r 10050 --async -t 3'),
                                             ], indirect=True)
    def test_recovery_handler_response_timeout_boundary_values(self, request, get_ted_facade, get_dlt):
        """Test for timeout response (boundary values) of recovery handler.

        .. test_spec:: test_recovery_handler_response_timeout_boundary_values
            :id: TS_BINARY_RECOVERY-HANDLER-RESPONSE-TIMEOUT
            :status: accepted
            :tests:
                SWS_PHM_01147,
                TPS_MANI_01280,
                SWS_PHM_00101,
                SB_EXE_RB-PHMD,
                SB_PHM-RECOVERY-NOTIFICATION-LIB,
                SWS_SAF_PHM_RECOVERY_ACTION_00036
            :tags: no_test_*

            **Verify that the Recovery notification times out, when stm does not respond within the configured recovery
            notification timeout.**

            **Configuration:**
                Used in Run 1 & 2:
                    .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                        :language: html
                        :start-after: begin_rcn_1
                        :end-before: end_rcn_1

                    For the full configuration, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

                Used in Run 3 & 4:
                    .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                        :language: html
                        :start-after: begin_rcn_5
                        :end-before: end_rcn_5

                    For the full configuration, see :ref:`Global Supervision gsv_5 <bt_config_gsv_5>`.

                Used in Run 5:
                    .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                        :language: html
                        :start-after: begin_rcn_2
                        :end-before: end_rcn_2

                    For the full configuration, see :ref:`Global Supervision gsv_2 <bt_config_gsv_2>`.

            **Test Steps**
                1. Restart StmSimulator with command line options "-m 1 (--async -t 3) -r 70 OR -r 950 OR -r 10050".
                    - The above command line arguments (-m 1) trigger Offer in StmSimulator.
                    - The above command line arguments (--async) make the StmSimulator use the asynchronous variant \
                        of the RecoveryAction API. The test is executed twice: once with the synchronous variant, \
                        once with the async variant.
                    - The command line arguments "-t 3" set number of threads.
                    - Run 1 & 2: The above command line arguments (-r 0) set response time of recovery handler to 70 ms. \
                        and use gsv_1 and rcn_1 in the test. For following test steps and result: id == 1
                    - Run 3 & 4: The above command line arguments (-r 950) set response time of recovery handler to 950 ms \
                        and use gsv_5 and rcn_5 in the test. For following test steps and result: id == 5
                    - Run 5: The above command line arguments (-r 10050) set response time of recovery handler to 10050 ms \
                        and use gsv_2 and rcn_2 in the test. For following test steps and result: id == 2
                        - Note: This configuration is not easily testable in synchronous StmSimulator mode, as also two \
                            irrelevant recovery notifications are fired in parallel, so three overall. \
                            Means: A rcn time out in the test, could be also caused by the sum of queued up recovery \
                            notifications. Thus this test is only executed in async mode. The async implementation is used \
                            anyways also by the sync implementation in an encapsulated manner.
                2. Start/Restart PHM daemon and tester daemon
                3. Load phmtest-lib plugin
                4. Setup and trigger checkpoint flow:
                    - Trigger OK state for Global Supervision gsv_<id>
                    - Trigger STOPPED state for Global Supervision gsv_<id>

                **Expected Result:**
                    - Global supervision gsv_<id> is STOPPED.
                    - Service call is available for Recovery Notification rcn_<id>. Start timestamp is logged.
                    - Timeout occurred for the Recovery handler call for Recovery Notification rcn_<id>. End timestamp is \
                        logged.
                    - Final timeout is reached for Recovery Notification rcn_<id>.
                    - StmSimulator logs following notification details.
                        - Execution error is 222.
                        - Impacted FG is MachineFG.
                        - Type of failed supervision in Run 1 - 4 it is 1, in Run 5 & 6 it is 2.

        """
        # 1. Restart StmSimulator
        # 2. Start/Restart PHM daemon and tester daemon
        # see input fixtures

        # 3. Load phmtest-lib plugin
        # 4. Setup and trigger checkpoint flow
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Retrieve fixture parameter of restart_stm to determine which configuration should be used
        _, binary_arguments = request.node.callspec.params.get('restart_stm')
        waittime = int (re.search(r'\d+', binary_arguments.split('-r ')[1]).group())

        type_of_failed_sv = '1'

        if waittime == 70:
            config_id = '1'
            helper_stopped_global_supervision_gsv_1(get_ted_facade)
        elif waittime == 10050:
            config_id = '2'
            helper_stopped_global_supervision_gsv_2(get_ted_facade)
            type_of_failed_sv = '2'
        else:
            config_id = '5'
            helper_stopped_global_supervision_gsv_5(get_ted_facade)


        # Expected Result:
        flag_found, time_gsv_stopped = wait_for_matches_timestamps(dlt, ['gsv_' + config_id, ' STOPPED'])
        assert flag_found

        flag_found, time_rec_available_service = wait_for_matches_timestamps(dlt, \
            ['rcn_' + str(config_id), 'RecoveryHandler invoked', 'timestamp'])
        assert flag_found

        # Starting timestamp for StmSimulator is logged only for debugging purpose.
        flag_found = wait_for_matches(dlt, ['StmSimulator', 'Start timestamp'])
        assert flag_found

        flag_found, time_rec_timeout = wait_for_matches_timestamps(dlt, ['rcn_' + config_id, 'Timeout occurred', 'End timestamp'])
        assert flag_found

        flag_found, time_rec_final_timeout = wait_for_matches_timestamps(dlt, ['rcn_' + config_id, 'Final timeout state reached'])
        assert flag_found

        assert (time_gsv_stopped[0] <= time_rec_available_service[0])
        assert (time_rec_available_service[0] <= time_rec_timeout[0])
        assert (time_rec_timeout[0] <= time_rec_final_timeout[0])

        flag_found = wait_for_matches(dlt, ['StmSimulator', 'Execution error is', ' 222'])
        assert flag_found

        flag_found = wait_for_matches(dlt, ['StmSimulator', 'Impacted FG', 'MachineFG'])
        assert flag_found

        flag_found = wait_for_matches(dlt, ['StmSimulator', 'Type of failed supervision', type_of_failed_sv])
        assert flag_found

    @pytest.mark.usefixtures('restart_stm_phm_and_ted')
    @pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -p 0 --async')], indirect=True)
    def test_recovery_handler_response_async_promise_result_false(self, get_ted_facade, get_dlt):
        """Test for async promise result (false) of recovery handler response.

        .. test_spec:: test_recovery_handler_response_async_promise_result_false
            :id: TS_BINARY_RECOVERY-HANDLER-RESPONSE-FALSE-ASYNC
            :status: accepted
            :tests:
                SWS_PHM_01147,
                TPS_MANI_01280,
                SWS_PHM_00101,
                SB_EXE_RB-PHMD,
                SB_PHM-RECOVERY-NOTIFICATION-LIB,
                SWS_SAF_PHM_RECOVERY_ACTION_00036
            :tags: no_test_*

            **Verify that the returned future contains the isSuccess == false, if source future result is false.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_1
                    :end-before: end_rcn_1

                For the full configuration, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Restart StmSimulator with command line options "-m 1 -p 0 --async".
                    - The above command line arguments (-m 1) trigger Offer in StmSimulator.
                    - The above command line arguments (-p 0 --async) set the returned promise value to false and enables async mode.
                2. Start/Restart PHM daemon and tester daemon
                3. Load phmtest-lib plugin
                4. Setup and trigger checkpoint flow:
                    - Trigger OK state for Global Supervision gsv_1
                    - Trigger STOPPED state for Global Supervision gsv_1
                        - Error injection is via incorrect state for Deadline Supervision dsv_prc0_prt0_307_308. \
                            (Failing MaxDeadline)

                **Expected Result:**
                    - Service call is available for Recovery Notification rcn_1. Start timestamp is logged.
                    - Incorrect response received for the Recovery handler call for Recovery Notification rcn_1. End timestamp is \
                        logged.
                    - Final timeout is reached for Recovery Notification rcn_1, as the incorrect response is handled in the \
                        same way as a timeout

        """
        # 1. Restart StmSimulator
        # 2. Start/Restart PHM daemon and tester daemon
        # see input fixtures

        # 3. Load phmtest-lib plugin
        # 4. Setup and trigger checkpoint flow
        dlt: pytatoo.dlt.DltReader = get_dlt
        helper_stopped_global_supervision_gsv_1(get_ted_facade)

        # Expected Result:
        flag_found, time_rec_available_service = wait_for_matches_timestamps(dlt, \
            ['rcn_1', 'RecoveryHandler invoked', 'timestamp'])
        assert flag_found

        flag_found, time_rec_incorrect_response = wait_for_matches_timestamps(dlt, ['rcn_1', 'Incorrect response received'])
        assert flag_found

        flag_found, time_rec_final_timeout = wait_for_matches_timestamps(dlt, ['rcn_1', 'Final timeout state reached'])
        assert flag_found

        assert (time_rec_available_service[0] <= time_rec_incorrect_response[0])
        assert (time_rec_incorrect_response[0] <= time_rec_final_timeout[0])

    @pytest.mark.usefixtures('restart_stm_phm_and_ted')
    @pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 750 -s 16384 -t 10 --async')], indirect=True)
    def test_recovery_handler_async_memory_resource_not_exhausted(self, get_ted_facade, get_dlt):
        """Test for async recovery handler with unexhausted memory resource.

        .. test_spec:: test_recovery_handler_async_memory_resource_not_exhausted
            :id: TS_BINARY_RECOVERY-HANDLER-ASYNC-MEMORY_RESOURCE-NOT-EXHAUSTED
            :status: accepted
            :tests:
                SWS_PHM_01147,
                TPS_MANI_01280,
                SWS_PHM_00101,
                SB_EXE_RB-PHMD,
                SB_PHM-RECOVERY-NOTIFICATION-LIB,
                SWS_SAF_PHM_RECOVERY_ACTION_00036,
                SWS_SAF_PHM_RECOVERY_ACTION_MEMORY_RESOURCE_CONSTRUCTOR_00042
            :tags: no_test_*

            **Verify that the memory resource is not exhausted, if not too many promises are in use in parallel**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_1
                    :end-before: end_rcn_gsv_4_multiple_rcns_1

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_2
                    :end-before: end_rcn_gsv_4_multiple_rcns_2

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_3
                    :end-before: end_rcn_gsv_4_multiple_rcns_3

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_4
                    :end-before: end_rcn_gsv_4_multiple_rcns_4

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_5
                    :end-before: end_rcn_gsv_4_multiple_rcns_5

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_6
                    :end-before: end_rcn_gsv_4_multiple_rcns_6

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_7
                    :end-before: end_rcn_gsv_4_multiple_rcns_7

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_8
                    :end-before: end_rcn_gsv_4_multiple_rcns_8

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_9
                    :end-before: end_rcn_gsv_4_multiple_rcns_9

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_10
                    :end-before: end_rcn_gsv_4_multiple_rcns_10

                For the full configuration, see :ref:`Global Supervision gsv_4_multiple_rcns <bt_config_gsv_4_multiple_rcns>`.

            **Test Steps**
                1. Restart StmSimulator with command line options "-m 1 -r 750 -s 16384 -t 10 --async".
                    - The above command line arguments (-m 1) trigger Offer in StmSimulator.
                    - The above command line arguments (-r 750) set response time of recovery handler to 750 ms.
                    - The above command line arguments (-t 10 --async) uses 10 threads for handling the recovery handler invocations and enables async mode.
                    - The above command line arguments (-s 16384) set the size of the memory pool to 16384 bytes, which is enough for 10 recovery notifications in parallel
                2. Start/Restart PHM daemon and tester daemon
                3. Load phmtest-lib plugin
                4. Setup and trigger checkpoint flow:
                    - Trigger OK state for Global Supervision gsv_4_multiple_rcns
                    - Trigger STOPPED state for Global Supervision gsv_4_multiple_rcns
                        - Error injection is via incorrect state for Alive Supervision asv_multiple_rcns_prc0_prt1_203. \
                            (Under min margin)

                **Expected Result:**
                    - Service call is available for Recovery Notification rcn_gsv_4_multiple_rcns_1 - 10.
                    - Correct response received for the Recovery handler call for Recovery Notification rcn_gsv_4_multiple_rcns_1 - 10.

        """
        # 1. Restart StmSimulator
        # 2. Start/Restart PHM daemon and tester daemon
        # see input fixtures

        # 3. Load phmtest-lib plugin
        # 4. Setup and trigger checkpoint flow
        dlt: pytatoo.dlt.DltReader = get_dlt
        helper_stopped_global_supervision_gsv_4_multiple_rcns(get_ted_facade)

        # Expected Result:
        assert wait_for_matches(
            dlt, ['rcn_gsv_4_multiple_rcns_', 'RecoveryHandler invoked', 'timestamp'], count=10, count_behavior=CountBehavior.EXACT)

        assert wait_for_matches(
            dlt, ['rcn_gsv_4_multiple_rcns_', 'Correct response received'], count=10, count_behavior=CountBehavior.EXACT)

    @pytest.mark.usefixtures('restart_stm_phm_and_ted')
    @pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 750 -s 4096 -t 10 --async')], indirect=True)
    def test_recovery_handler_async_memory_resource_exhausted(self, get_ted_facade, get_dlt):
        """Test for async recovery handler with exhausted memory resource.

        .. test_spec:: test_recovery_handler_async_memory_resource_exhausted
            :id: TS_BINARY_RECOVERY-HANDLER-ASYNC-MEMORY_RESOURCE-EXHAUSTED
            :status: accepted
            :tests:
                SWS_PHM_01147,
                TPS_MANI_01280,
                SWS_PHM_00101,
                SB_EXE_RB-PHMD,
                SB_PHM-RECOVERY-NOTIFICATION-LIB,
                SWS_SAF_PHM_RECOVERY_ACTION_00036,
                SWS_SAF_PHM_RECOVERY_ACTION_MEMORY_RESOURCE_CONSTRUCTOR_00042
            :tags: no_test_*

            **Verify that the memory resource is exhausted, if too many promises are in use in parallel**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_1
                    :end-before: end_rcn_gsv_4_multiple_rcns_1

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_2
                    :end-before: end_rcn_gsv_4_multiple_rcns_2

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_3
                    :end-before: end_rcn_gsv_4_multiple_rcns_3

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_4
                    :end-before: end_rcn_gsv_4_multiple_rcns_4

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_5
                    :end-before: end_rcn_gsv_4_multiple_rcns_5

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_6
                    :end-before: end_rcn_gsv_4_multiple_rcns_6

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_7
                    :end-before: end_rcn_gsv_4_multiple_rcns_7

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_8
                    :end-before: end_rcn_gsv_4_multiple_rcns_8

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_9
                    :end-before: end_rcn_gsv_4_multiple_rcns_9

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_rcn_gsv_4_multiple_rcns_10
                    :end-before: end_rcn_gsv_4_multiple_rcns_10

                For the full configuration, see :ref:`Global Supervision gsv_4_multiple_rcns <bt_config_gsv_4_multiple_rcns>`.

            **Test Steps**
                1. Restart StmSimulator with command line options "-m 1 -r 750 -p 1 -s 4096 --async".
                    - The above command line arguments (-m 1) trigger Offer in StmSimulator.
                    - The above command line arguments (-r 750) set response time of recovery handler to 750 ms.
                    - The above command line arguments (-t 10 --async) uses 10 threads for handling the recovery handler invocations and enables async mode.
                    - The above command line arguments (-s 4096) set the size of the memory pool to 4096 bytes, which is not enough for 10 recovery notifications in parallel
                2. Start/Restart PHM daemon and tester daemon
                3. Load phmtest-lib plugin
                4. Setup and trigger checkpoint flow:
                    - Trigger OK state for Global Supervision gsv_4_multiple_rcns
                    - Trigger STOPPED state for Global Supervision gsv_4_multiple_rcns
                        - Error injection is via incorrect state for Alive Supervision asv_multiple_rcns_prc0_prt1_203. \
                            (Under min margin)

                **Expected Result:**
                    - Service call is available for Recovery Notification rcn_gsv_4_multiple_rcns_1 - 10.
                    - Response for the Recovery handler call for Recovery Notification rcn_gsv_4_multiple_rcns_1 - 10 could not be completely received, as memory resource runs out of memory.
                    - At least one Recovery handler call will time out

        """
        # 1. Restart StmSimulator
        # 2. Start/Restart PHM daemon and tester daemon
        # see input fixtures

        # 3. Load phmtest-lib plugin
        # 4. Setup and trigger checkpoint flow
        dlt: pytatoo.dlt.DltReader = get_dlt
        helper_stopped_global_supervision_gsv_4_multiple_rcns(get_ted_facade)

        # Expected Result:
        assert wait_for_matches(
            dlt, ['rcn_gsv_4_multiple_rcns_', 'RecoveryHandler invoked', 'timestamp'], count=10, count_behavior=CountBehavior.EXACT)

        assert not wait_for_matches(
            dlt, ['rcn_gsv_4_multiple_rcns_', 'Correct response received'], count=10, count_behavior=CountBehavior.EXACT, timeout_seconds=3)

        # At least one should timeout because of missing memory
        assert wait_for_matches(
            dlt, ['rcn_gsv_4_multiple_rcns_', 'Incorrect response received from the RecoveryHandler call'])

        assert wait_for_matches(
            dlt, ['rcn_gsv_4_multiple_rcns_', 'Final timeout state reached for the RecoveryHandler'])

