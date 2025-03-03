# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =============================================================================
"""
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
    The test specifies a checkpoint flow and forwards it to the phmtest-lib
    The test trigger the specified checkpoint flow (signal to phmtest-lib)
    The test verifies the rb-phmd internal state via DLT messages
"""
import time
import pytatoo
import paramiko
import logging
import pytest
from tools.check_dlt.check_dlt import check_dlt_messages, check_dlt_messages_timestamps, wait_for_matches, wait_for_matches_timestamps # pylint: disable=import-error
from tools.checkpoint_generator.flow_generator import FlowGenerator, CheckpointPartFlow # pylint: disable=import-error
from tools.tester_daemon_com.ted_com import TedCom # pylint: disable=import-error
from tools.tester_daemon_com.ted_com_phm_plugin import TedComPhmPlugin # pylint: disable=import-error

# helper function for triggering STOPPED global supervision
def helper_stopped_global_supervision(get_ted_plugin):

    # Configuration for Health Channel Supervision "HCS1":
    #   Linked Global Supervision : "GSV1"
    #   Linked Recovery Notification : "RN1"

    # Configuration for Global Supervision "GSV1":
    #   expiredSupervisionTolerance = 0.1 s
    # Local supervisions under gsv_32_0 ("GSV1") are:
    #   - LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0 ("LSV1")

    # Configuration for Recovery Notification "RN1":
    #   RecoveryNotificationTimeout = 0.8 s

    # Configuration for Local Supervision "LSV1":
    # Alive/Deadline supervisions under LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0 ("LSV1")
    # are:
    #   - dsv_32_0_0to4  ("DSV1")
    #   - dsv_33_0
    #   - dsv_33_1
    #   - dsv_32_0_1to4
    #   - dsv_32_0_1to6
    #   - dsv_32_0_2to5
    #   - dsv_32_0_3to6
    #   - dsv_32_0_6to7
    #   - asv_32_0_10
    #   - asv_32_0_11
    #   - asv_32_0_12

    # Configuration for Deadline supervision "DSV1":
    #   MinDeadline = 0.01 s, MaxDeadline = 0.1 s
    #   Source checkpoint id = 0, Target checkpoint id = 4

    # Hint: If a deadline supervision or alive supervision is yet to receive first data, it will be in OK state.

    # Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # Setup and trigger checkpoint flow:
    part_flow = []

    # Trigger "OK" state for Global Supervision "GSV1"
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=25))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=80))

    # Trigger "STOPPED" state for Global Supervision "GSV1"
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=110))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=10))

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()


@pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 0')], indirect=True)
def test_recovery_handler_not_available(restart_stm_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_recovery_handler_not_available
        :id: TS_BINARY_RECOVERY-HANDLER-NOT-AVAILABLE
        :status: accepted
        :tests:
            SWS_PHM_01148,
            SWS_SAF_WATCHDOG_REACTION_UNAVAILABLE_RECOVERY_HANDLER_00004,
            SB_EXE_RB-PHMD,
            SB_PHM-RECOVERY-NOTIFICATION-LIB,
            DD_RECOVERY_SET-TIMEOUT-IF-PROXY-NOT-AVAILABLE

        **Verify that the final timeout is reached when the recovery handler service is not available.**

        **Test Steps**
            1. Restart StmSimulator with command line options "-m 0".
                - The above command line arguments (-m 0) trigger StopOffer in StmSimulator.
            2. Start/Restart PHM daemon and tester daemon
            3. Load phmtest-lib plugin
            4. Setup and trigger checkpoint flow:
                - Alias:
                  DSV1 -> dsv_32_0_0to4
                  LSV1 -> LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0
                  GSV1 -> gsv_32_0
                  RN1 -> recovery_notification_32_0
                  HCS1 -> hcsv_32_0
                - Configuration:
                    - Deadline supervision "DSV1" are configured under Local supervision "LSV1".
                    - Local supervision "LSV1" is configured under Global supervision "GSV1".
                    - Global supervision "GSV1" is referenced by Health Channel Supervision "HCS1".
                    - Health Channel Supervision "HCS1" is attached to Recovery Notification "RN1".
                - Trigger "OK" state for Global Supervision "GSV1"
                    - All Alive/Deadline supervisions of local supervision "LSV1" are correct.
                - Trigger "STOPPED" state for Global Supervision "GSV1"
                    - Error injection is via incorrect state for Deadline Supervision "DSV1". (Failing MaxDeadline)

            **Expected Result:**
                - Global supervision "GSV1" is STOPPED.
                - Service call is not available for Recovery Notification "RN1".
                - Final timeout is reached for Recovery Notification "RN1".

    """
    # 1. Restart StmSimulator
    # 2. Start/Restart PHM daemon and tester daemon
    assert restart_stm_phm_and_ted is True

    # 3. Load phmtest-lib plugin
    # 4. Setup and trigger checkpoint flow
    dlt: pytatoo.dlt.DltReader = get_dlt
    helper_stopped_global_supervision(get_ted_plugin)

    # Expected Result:
    #   - Global supervision "GSV1" is STOPPED.
    #   - Service call is not available for Recovery Notification "RN1".
    #   - Final timeout is reached for Recovery Notification "RN1".

    # Note: In future implementation, log message for "OK" will be available for verification.

    flag_found, timeGsvStopped = wait_for_matches_timestamps(dlt, ["gsv_32_0", " STOPPED"])
    assert flag_found is True

    flag_found, timeRecNoService = wait_for_matches_timestamps(dlt, \
        ["recovery_notification_32_0", "could not invoke RecoveryHandler", "service is not available"])
    assert flag_found is True

    flag_found, timeRecFinalTimeout = wait_for_matches_timestamps(dlt, \
        ["recovery_notification_32_0", "Final timeout state reached"])
    assert flag_found is True

    assert (timeGsvStopped[0] <= timeRecNoService[0]) is True
    assert (timeRecNoService[0] <= timeRecFinalTimeout[0]) is True


# Note: Starting timestamps in recovery-notification and StmSimulator are slightly different due to different
# binaries.  Tolerance (~50ms) is considered to receive correct response.
@pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 750')], indirect=True)
def test_recovery_handler_valid_response(restart_stm_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_recovery_handler_valid_response
        :id: TS_BINARY_RECOVERY-HANDLER-VALID-RESPONSE
        :status: accepted
        :tests:
            SWS_PHM_01147,
            TPS_MANI_01280,
            SWS_PHM_00101,
            SB_EXE_RB-PHMD,
            TPS_MANI_03516,
            SB_PHM-RECOVERY-NOTIFICATION-LIB

        **Verify that the trigger of RecoveryHandler method by PHM daemon succeeds when stm responds within the 
        configured recovery timeout.**

        **Test Steps**
            1. Restart StmSimulator with command line options "-m 1 -r 750".
                - The above command line arguments (-m 1) trigger Offer in StmSimulator.
                - The above command line arguments (-r 750) set response time of recovery handler to 750 ms.
            2. Start/Restart PHM daemon and tester daemon
            3. Load phmtest-lib plugin
            4. Setup and trigger checkpoint flow:
                - Alias:
                  DSV1 -> dsv_32_0_0to4
                  LSV1 -> LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0
                  GSV1 -> gsv_32_0
                  RN1 -> recovery_notification_32_0
                  HCS1 -> hcsv_32_0
                - Configuration:
                    - Deadline supervision "DSV1" are configured under Local supervision "LSV1".
                    - Local supervision "LSV1" is configured under Global supervision "GSV1".
                    - Global supervision "GSV1" is referenced by Health Channel Supervision "HCS1".
                    - Health Channel Supervision "HCS1" is attached to Recovery Notification "RN1".
                - Trigger "OK" state for Global Supervision "GSV1"
                    - All Alive/Deadline supervisions of local supervision "LSV1" are correct.
                - Trigger "STOPPED" state for Global Supervision "GSV1"
                    - Error injection is via incorrect state for Deadline Supervision "DSV1". (Failing MaxDeadline)

            **Expected Result:**
                - Global supervision "GSV1" is STOPPED.
                - Service call is available for Recovery Notification "RN1". Start timestamp is logged.
                - Correct response is received from the Recovery handler call for Recovery Notification "RN1".
                - StmSimulator logs following notification details.
                    - Execution error is 0.
                    - Impacted FG is MachineFG.
                    - Type of failed supervision is 1.

    """
    # 1. Restart StmSimulator
    # 2. Start/Restart PHM daemon and tester daemon
    assert restart_stm_phm_and_ted is True

    # 3. Load phmtest-lib plugin
    # 4. Setup and trigger checkpoint flow
    dlt: pytatoo.dlt.DltReader = get_dlt
    helper_stopped_global_supervision(get_ted_plugin)

    # Expected Result:
    #   - Global supervision "GSV1" is STOPPED.
    #   - Service call is available for Recovery Notification "RN1".
    #   - Correct response is received for Recovery Notification "RN1".
    #   - Execution error, impacted FG and type of failed supervision are logged by StmSimulator.

    # Note: In future implementation, log message for "OK" will be available for verification.

    flag_found, timeGsvStopped = wait_for_matches_timestamps(dlt, ["gsv_32_0", " STOPPED"])
    assert flag_found is True

    flag_found, timeRecAvailableService = wait_for_matches_timestamps(dlt, \
        ["recovery_notification_32_0", "RecoveryHandler invoked", "timestamp"])
    assert flag_found is True

    # Starting timestamp for StmSimulator is logged only for debugging purpose.
    flag_found = wait_for_matches(dlt, ["StmSimulator", "Start timestamp"])
    assert flag_found is True

    flag_found, timeRecCorrResp = wait_for_matches_timestamps(dlt, \
        ["recovery_notification_32_0", "Correct response received"])
    assert flag_found is True

    assert (timeGsvStopped[0] <= timeRecAvailableService[0]) is True
    assert (timeRecAvailableService[0] <= timeRecCorrResp[0]) is True

    flag_found = wait_for_matches(dlt, ["StmSimulator", "Execution error is", " 0"])
    assert flag_found is True

    flag_found = wait_for_matches(dlt, ["StmSimulator", "Impacted FG", "MachineFG"])
    assert flag_found is True

    flag_found = wait_for_matches(dlt, ["StmSimulator", "Type of failed supervision", "1"])
    assert flag_found is True


# Note: Starting timestamps in recovery-notification and StmSimulator are slightly different due to different
# binaries.  Tolerance (~50ms) is considered to trigger timeout.
@pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 850')], indirect=True)
def test_recovery_handler_response_timeout(restart_stm_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_recovery_handler_response_timeout
        :id: TS_BINARY_RECOVERY-HANDLER-RESPONSE-TIMEOUT
        :status: accepted
        :tests:
            SWS_PHM_01147,
            TPS_MANI_01280,
            SWS_PHM_00101,
            SB_EXE_RB-PHMD,
            SB_PHM-RECOVERY-NOTIFICATION-LIB

        **Verify that the Recovery notification times out, when stm does not respond within the configured recovery 
        notification timeout.**

        **Test Steps**
            1. Restart StmSimulator with command line options "-m 1 -r 850".
                - The above command line arguments (-m 1) trigger Offer in StmSimulator.
                - The above command line arguments (-r 850) set response time of recovery handler to 850 ms.
            2. Start/Restart PHM daemon and tester daemon
            3. Load phmtest-lib plugin
            4. Setup and trigger checkpoint flow:
                - Alias:
                  DSV1 -> dsv_32_0_0to4
                  LSV1 -> LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0
                  GSV1 -> gsv_32_0
                  RN1 -> recovery_notification_32_0
                  HCS1 -> hcsv_32_0
                - Configuration:
                    - Deadline supervision "DSV1" are configured under Local supervision "LSV1".
                    - Local supervision "LSV1" is configured under Global supervision "GSV1".
                    - Global supervision "GSV1" is referenced by Health Channel Supervision "HCS1".
                    - Health Channel Supervision "HCS1" is attached to Recovery Notification "RN1".
                - Trigger "OK" state for Global Supervision "GSV1"
                    - All Alive/Deadline supervisions of local supervision "LSV1" are correct.
                - Trigger "STOPPED" state for Global Supervision "GSV1"
                    - Error injection is via incorrect state for Deadline Supervision "DSV1". (Failing MaxDeadline)

            **Expected Result:**
                - Global supervision "GSV1" is STOPPED.
                - Service call is available for Recovery Notification "RN1". Start timestamp is logged.
                - Timeout occurred for the Recovery handler call for Recovery Notification "RN1". End timestamp is
                  logged.
                - Final timeout is reached for Recovery Notification "RN1".
                - StmSimulator logs following notification details.
                    - Execution error is 0.
                    - Impacted FG is MachineFG.
                    - Type of failed supervision is 1.

    """
    # 1. Restart StmSimulator
    # 2. Start/Restart PHM daemon and tester daemon
    assert restart_stm_phm_and_ted is True

    # 3. Load phmtest-lib plugin
    # 4. Setup and trigger checkpoint flow
    dlt: pytatoo.dlt.DltReader = get_dlt
    helper_stopped_global_supervision(get_ted_plugin)

    # Expected Result:
    #   - Global supervision "GSV1" is STOPPED.
    #   - Service call is available for Recovery Notification "RN1".
    #   - Timeout occurred for Recovery Notification "RN1.
    #   - Final timeout is reached for Recovery Notification "RN1.
    #   - Execution error, impacted FG and type of failed supervision are logged by StmSimulator.

    # Note: In future implementation, log message for "OK" will be available for verification.

    flag_found, timeGsvStopped = wait_for_matches_timestamps(dlt, ["gsv_32_0", " STOPPED"])
    assert flag_found is True

    flag_found, timeRecAvailableService = wait_for_matches_timestamps(dlt, \
        ["recovery_notification_32_0", "RecoveryHandler invoked", "timestamp"])
    assert flag_found is True

    # Starting timestamp for StmSimulator is logged only for debugging purpose.
    flag_found = wait_for_matches(dlt, ["StmSimulator", "Start timestamp"])
    assert flag_found is True

    flag_found, timeRecTimeout = wait_for_matches_timestamps(dlt, \
        ["recovery_notification_32_0", "Timeout occurred", "End timestamp"])
    assert flag_found is True

    flag_found, timeRecFinalTimeout = wait_for_matches_timestamps(dlt, \
        ["recovery_notification_32_0", "Final timeout state reached"])
    assert flag_found is True

    assert (timeGsvStopped[0] <= timeRecAvailableService[0]) is True
    assert (timeRecAvailableService[0] <= timeRecTimeout[0]) is True
    assert (timeRecTimeout[0] <= timeRecFinalTimeout[0]) is True

    flag_found = wait_for_matches(dlt, ["StmSimulator", "Execution error is", " 0"])
    assert flag_found is True

    flag_found = wait_for_matches(dlt, ["StmSimulator", "Impacted FG", "MachineFG"])
    assert flag_found is True

    flag_found = wait_for_matches(dlt, ["StmSimulator", "Type of failed supervision", "1"])
    assert flag_found is True
