# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =============================================================================
"""
This file is only for demonstrating the test framework usage and does not implement any
binary tests.
"""

import time
import pytatoo
import pytest
from conftest import PhmParams
from tools.check_dlt.check_dlt import check_dlt_messages, check_dlt_messages_timestamps, wait_for_matches, wait_for_matches_timestamps, phm_filter # pylint: disable=import-error
from tools.checkpoint_generator.flow_generator import FlowGenerator, CheckpointPartFlow
from tools.ted_facade.ted_facade import CheckpointReport, Delay, ProcessEvent, ProcessQueueOverflow, TedFacade # pylint: disable=import-error
from tools.tester_daemon_com.ted_com_phm_plugin import TedComPhmPlugin
from tools.tester_daemon_com.ted_exm_plugin import * # pylint: disable=import-error

def test_exm_test_framework(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_exm_test_framework
        :id: TS_BINARY_EXM_TEST_FRAMEWORK
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Get TED interface
            3. Setup and trigger checkpoint flow:
                - PHMTEST_0_PROCESS changes from STARTING->INITIALIZING->RUNNING
                - FG State for PHMTEST_0_PROCESS changes from FG0_INIT->FG0_MODEA
                - PHMTEST_1_PROCESS changes from STARTING->INITIALIZING->RUNNING
                - FG State for PHMTEST_2_PROCESS changes from FG0_INIT->FG0_MODEA
                - Checkpoint reporting with too few checkpoints for alive supervision asv_32_0_10
                - Set PosixProcessQueue overflow

            **Expected Result:**
                - Alive Supervision asv_32_0_10 activated (OK)
                - Alive Supervision asv_32_0_10 incorrect (FAILED)
                - Process State & FG State updates for PHMTEST_0_PROCESS
                - Process State & FG State updates for PHMTEST_1_PROCESS
                - PosixProcessQueueQueue overflow
    """
    # 1
    restart_phm_success, restart_messages = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2
    ted : TedFacade = get_ted_facade

    # 3. Setup and trigger event flow:
    event_flow = []
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_MODEA_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_MODEA_FGSTATE))
    event_flow.append(Delay(5))

    event_flow.append(CheckpointReport(CheckpointId=10))
    event_flow.append(Delay(5))
    event_flow.append(CheckpointReport(CheckpointId=10))
    event_flow.append(Delay(5))
    event_flow.append(CheckpointReport(CheckpointId=10))
    event_flow.append(Delay(300))

    event_flow.append(ProcessQueueOverflow())
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_MODEA_FGSTATE))

    dlt: pytatoo.dlt.DltReader = get_dlt

    ted.setup(event_flow)
    ted.start_flow()

    time.sleep(3)
 
    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(messages, ["asv_32_0_10 ", "OK" ]) is True
    assert check_dlt_messages(messages, ["asv_32_0_10 ", " FAILED"]) is True
    # Ids may change with configuration update
    # assert check_dlt_messages(messages, ["Process with Id  1  changed state FG  4  PS  1"]) is True
    # assert check_dlt_messages(messages, ["Process with Id  1  changed state FG  4  PS  2"]) is True
    # assert check_dlt_messages(messages, ["Process with Id  1  changed state FG  4  PS  3"]) is True
    # assert check_dlt_messages(messages, ["Process with Id  1  changed state FG  5  PS  3"]) is True
    # assert check_dlt_messages(messages, ["Process with Id  0  changed state FG  4  PS  1"]) is True
    # assert check_dlt_messages(messages, ["Process with Id  0  changed state FG  4  PS  2"]) is True
    # assert check_dlt_messages(messages, ["Process with Id  0  changed state FG  4  PS  3"]) is True
    # assert check_dlt_messages(messages, ["Process with Id  0  changed state FG  5  PS  3"]) is True
    assert check_dlt_messages(messages, ["Process State Reader failed with queue overflow"]) is True
    # assert check_dlt_messages(messages, ["Process with Id  0  changed state FG  3  PS  5"]) is False

@pytest.mark.xfail(reason="Alive supervision is not correctly started without an initial checkpoint.")
def test_alive_starting_point(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_alive_starting_point
        :id: TS_BINARY_ALIVE_STARTING_POINT
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Get TED interface
            3. Setup and trigger checkpoint flow:
                - PHMTEST_0_PROCESS changes from STARTING->INITIALIZING->RUNNING
                - No checkpoint is reported

            **Expected Result:**
                - Alive Supervision asv_32_0_10 activated (OK)
                - Alive Supervision asv_32_0_10 incorrect (FAILED) after 100ms (one failed alive reference cycle)
    """
    # 1
    restart_phm_success, restart_messages = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    event_flow = []
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE))

    dlt: pytatoo.dlt.DltReader = get_dlt

    ted.setup(event_flow)
    ted.start_flow()

    assert wait_for_matches(dlt, ["asv_32_0_10 ", "OK" ]) is True
    assert wait_for_matches(dlt, ["asv_32_0_10 ", " FAILED"], timeoutInSeconds=3) is True
