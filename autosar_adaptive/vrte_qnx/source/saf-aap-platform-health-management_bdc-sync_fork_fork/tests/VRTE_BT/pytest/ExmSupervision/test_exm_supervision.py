# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  copyright (c) 2023-2024 by ETAS GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =============================================================================

"""Test for EXM supervision.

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

    The test reports checkpoints to the librb-phm via the tester daemon and phmtest-lib (plugin).
    The test specifies a checkpoint flow and forwards it to the phmtest-lib.
    The test triggers the specified checkpoint flow (signal to phmtest-lib).
    The test verifies the rb-phmd internal state via DLT messages.

"""



import time
from typing import Tuple

import pytatoo
import pytest
from conftest import PhmParams, TedParams
from Local.test_local_supervision import LocalSupervisionExm

from tools.check_dlt.check_dlt import check_dlt_messages, check_dlt_messages_timestamps, phm_filter, wait_for_matches
from tools.ted_facade.ted_facade import (
    EXM_PROTOTYPE0_SPECIFIER,
    CheckpointReport,
    Delay,
    ProcessError,
    ProcessErrorCode,
    ProcessErrorSource,
    ProcessEvents,
    TedFacade,
)
from tools.tester_daemon_com.ted_exm_plugin import (
    FG0_MON1_INIT_FGSTATE,
    FG0_MON1_MODEA_FGSTATE,
    PHMTEST_0_PROCESS,
    PHMTEST_1_PROCESS,
    PROC_INITIALIZING,
    PROC_RUNNING,
    PROC_STARTING,
)


class TestExmSupervision:
    """Test specification for EXM supervision.

    .. test_spec:: TestExmSupervision
        :id: TS_BINARY_QUAL_EXM_SUPERVISION
        :status: accepted
        :tags:
            test_equi_class,
            test_req_based,
            test_fault_inj,
            no_test_boundary,
            no_test_interface
        :tests:
            SB_EXE_RB-PHMD

        **Test Techniques**

        This test focuses on activation of EXM dependent supervisions only. Detailed tests for supervision state \
            transitions are covered in Alive/Deadline/Logical tests from unit/component/binary test levels. (e.g., refer to \
            :need:`TS_UT_SUPERVISION-ALIVE`, :need:`TS_UT_SUPERVISION-DEADLINE`, :need:`TS_UT_SUPERVISION-LOGICAL` and \
            :need:`TS_CT_SUPERVISION`). Boundary test is not applicable for this test as there is no boundary relevant \
            parameter for testing.

        +-----------------+-------------------------------------------+------------------------------------------------+
        | Feature         | Classes/Partitions/Faults                 | Test                                           |
        +=================+===========================================+================================================+
        | Autostart EXM   | supervision: [alive,deadline,logical],    | :any:`test_exm_deadline_alive_logical`         |
        | Supervision     | supervision_state: [ok]                   |                                                |
        +-----------------+-------------------------------------------+------------------------------------------------+
        | EXM Supervision | supervision: [alive,deadline,logical],    | :any:`test_exm_deadline_alive_logical_error`   |
        | failure         | supervision_state: [ok,failed,expired]    |                                                |
        +-----------------+-------------------------------------------+------------------------------------------------+
        | EXM test        | tests: [process_events, interface_errors, | :any:`test_exm_test_framework`                 |
        | plugin          | function_group_change]                    |                                                |
        +-----------------+-------------------------------------------+------------------------------------------------+

        +-----------------------------------------------------------------------+-----------------------------+
        | Requirement                                                           | Feature                     |
        +=======================================================================+=============================+
        | :need:`SWS_SAF_PHM_SUPERVISION_AUTOSTART_EXM_SUPERVISION_00042`       | Autostart EXM Supervision,  |
        |                                                                       | EXM Supervision failure     |
        +-----------------------------------------------------------------------+-----------------------------+

    """
    periodicity_ms: Tuple[int, ...] = [10, 11, 50, 100]
    @pytest.mark.parametrize(('restart_phm', 'get_periodicity'), \
        [(PhmParams(cycle_time=per_iter).to_param(),per_iter) for per_iter in periodicity_ms], indirect=True)
    @pytest.mark.parametrize('restart_ted', [TedParams(config_name='exm_fake_process').to_param()], indirect=True)
    def test_exm_deadline_alive_logical(self, restart_phm_and_ted, get_periodicity):
        """Positive test for alive, deadline and logical supervisions for EXM process.

        .. test_spec:: test_exm_deadline_alive_logical
            :id: TS_BINARY_EXMSUPERVISION-DEADLINE-ALIVE-LOGICAL
            :status: accepted
            :tests:
                SWS_SAF_PHM_SUPERVISION_AUTOSTART_EXM_SUPERVISION_00042,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify that the Phm daemon starts up exm process successfully and autostart the exm dependent supervisions
            within the configured phm Daemon cycle.**

            **Configuration:**

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_alv_exm_prt0_350
                    :end-before: end_alv_exm_prt0_350

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_exm_prt0_351_352
                    :end-before: end_dsv_exm_prt0_351_352

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_exm_prt0_353_354
                    :end-before: end_logsv_exm_prt0_353_354

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon with exm process for periodicity values in milliseconds
                ['10','11','50','100']

                **Expected Result:**
                    - Deadline Supervision dsv_exm_prt0_351_352 is activated (OK)
                    - Deadline Supervision activated timestamp is within the daemon cycle time in which kRunning is reported
                    - Alive Supervision alv_exm_prt0_350 is activated (OK)
                    - Alive Supervision activated timestamp is within the daemon cycle time in which kRunning is reported
                    - Logical Supervision logsv_exm_prt0_353_354 is activated (OK)
                    - Logical Supervision activated timestamp is within the daemon cycle time in which kRunning is reported

        """
        # 1
        phm_restart_messages, _, _ = restart_phm_and_ted

        # Expected Result
        assert check_dlt_messages(phm_restart_messages, ['Phm Daemon:', 'periodicity', 'in [ns]', \
            str(get_periodicity*1000000)])

        ok_matches, exm_timestamp = check_dlt_messages_timestamps(phm_restart_messages, ['kRunning to ExM'])
        assert ok_matches

        # DEADLINE
        ok_matches, deadline_ok_timestamp = check_dlt_messages_timestamps(phm_restart_messages, ['dsv_exm_prt0_351_352 ', ' OK'])
        assert ok_matches

        assert deadline_ok_timestamp[0] >= exm_timestamp[0]
        time_difference  = deadline_ok_timestamp[0] - exm_timestamp[0]
        assert time_difference  <= get_periodicity

        # ALIVE
        ok_matches, alive_ok_timestamp = check_dlt_messages_timestamps(phm_restart_messages, ['alv_exm_prt0_350 ', ' OK'])
        assert ok_matches

        assert alive_ok_timestamp[0] >= exm_timestamp[0]
        time_difference  = alive_ok_timestamp[0] - exm_timestamp[0]
        assert time_difference  <= get_periodicity

        # LOGICAL
        ok_matches, alive_ok_timestamp = check_dlt_messages_timestamps(phm_restart_messages, ['logsv_exm_prt0_353_354 ', ' OK'])
        assert ok_matches

        assert alive_ok_timestamp[0] >= exm_timestamp[0]
        time_difference  = alive_ok_timestamp[0] - exm_timestamp[0]
        assert time_difference  <= get_periodicity

    @pytest.mark.parametrize('restart_ted', [TedParams(config_name='exm_fake_process').to_param()], indirect=True)
    def test_exm_deadline_alive_logical_error(self, restart_phm_and_ted, get_ted_facade, get_dlt):
        """Negative test for alive, deadline and logical supervisions for EXM process.

        .. test_spec:: test_exm_deadline_alive_logical_error
            :id: TS_BINARY_EXMSUPERVISION-DEADLINE-ALIVE-LOGICAL-ERROR
            :status: accepted
            :tests:
                SWS_SAF_PHM_SUPERVISION_AUTOSTART_EXM_SUPERVISION_00042,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify that the Phm daemon autostarts the EXM-dependent supervisions and all EXM supervisions switched to
            failed and/or expired due to simulated errors.**

            **Configuration:**

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_alv_exm_prt0_350
                    :end-before: end_alv_exm_prt0_350

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_exm_prt0_351_352
                    :end-before: end_dsv_exm_prt0_351_352

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_exm_prt0_353_354
                    :end-before: end_logsv_exm_prt0_353_354

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon with exm process
                2. Trigger minimum error for alv_exm_prt0_350
                3. Report invalid checkpoints to trigger failure in dsv_exm_prt0_351_352 and logsv_exm_prt0_353_354

                **Expected Result:**

                    - Alive Supervision "alv_exm_prt0_350", Deadline supervision "dsv_exm_prt0_351_352" and Logical \
                        supervision "logsv_exm_prt0_353_354" are activated (OK).
                    - Local Supervision "LocalSupervisionExm" and Global supervision "gsv_exm" are OK.
                    - Alive Supervision "alv_exm_prt0_350", Deadline supervision "dsv_exm_prt0_351_352" and Logical \
                        supervision "logsv_exm_prt0_353_354" switched to FAILED/EXPIRED.
                    - Local Supervision "LocalSupervisionExm" and Global supervision "gsv_exm" switched to FAILED and EXPIRED.

        """
        # 1
        phm_restart_messages, _, _ = restart_phm_and_ted

        assert check_dlt_messages(phm_restart_messages, ['alv_exm_prt0_350 ', ' OK'])
        assert check_dlt_messages(phm_restart_messages, ['dsv_exm_prt0_351_352 ', ' OK'])
        assert check_dlt_messages(phm_restart_messages, ['logsv_exm_prt0_353_354 ', ' OK'])
        assert check_dlt_messages(phm_restart_messages, [LocalSupervisionExm, ' OK'])
        assert check_dlt_messages(phm_restart_messages, ['gsv_exm ', ' OK'])

        dlt: pytatoo.dlt.DltReader = get_dlt

        ted : TedFacade = get_ted_facade
        ted.setup([
            # incorrect alv_exm_prt0_350
            #   no checkpoint reporting to simulate min alive error
            Delay(305),
            # incorrect dsv_exm_prt0_351_352
            CheckpointReport(CheckpointId=351, instanceSpecifier=EXM_PROTOTYPE0_SPECIFIER),
            CheckpointReport(CheckpointId=351, instanceSpecifier=EXM_PROTOTYPE0_SPECIFIER),
            # incorrect logsv_exm_prt0_353_354
            CheckpointReport(CheckpointId=353, instanceSpecifier=EXM_PROTOTYPE0_SPECIFIER),
            CheckpointReport(CheckpointId=353, instanceSpecifier=EXM_PROTOTYPE0_SPECIFIER),
            Delay(10),
        ])
        ted.start_flow()

        # Expected Result
        assert wait_for_matches(dlt, ['alv_exm_prt0_350 ', 'FAILED'], timeout_seconds=12)
        assert (check_dlt_messages(phm_restart_messages, [LocalSupervisionExm, 'FAILED']) or \
                wait_for_matches(dlt, [LocalSupervisionExm, ' FAILED']))
        assert (check_dlt_messages(phm_restart_messages, ['gsv_exm ', 'FAILED']) or \
                wait_for_matches(dlt, ['gsv_exm ', 'FAILED']))

        assert wait_for_matches(dlt, ['alv_exm_prt0_350 ', 'EXPIRED'])
        assert wait_for_matches(dlt, ['dsv_exm_prt0_351_352 ', 'EXPIRED'])
        assert wait_for_matches(dlt, ['logsv_exm_prt0_353_354 ', 'EXPIRED'])
        assert wait_for_matches(dlt, [LocalSupervisionExm, 'EXPIRED'])
        assert wait_for_matches(dlt, ['gsv_exm ', 'EXPIRED'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_exm_test_framework(self, get_ted_facade, get_dlt):
        """Test for EXM test framework.

        .. test_spec:: test_exm_test_framework
            :id: TS_BINARY_EXM_TEST_FRAMEWORK
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify ProcessEvents and ProcessQueueOverflow functionality of exm ted plugin**

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - PHMTEST_0_PROCESS changes from STARTING->INITIALIZING->RUNNING
                    - FG State for PHMTEST_0_PROCESS changes from FG0_MON1_INIT_FGSTATE->FG0_MON1_MODEA_FGSTATE
                    - PHMTEST_1_PROCESS changes from STARTING->INITIALIZING->RUNNING
                    - FG State for PHMTEST_1_PROCESS changes from FG0_MON1_INIT_FGSTATE->FG0_MON1_MODEA_FGSTATE
                    - Checkpoint reporting with too few checkpoints for alive supervision asv_prc0_prt0_201
                    - Set PosixProcessQueue overflow

                **Expected Result:**
                    - Alive Supervision asv_prc0_prt0_201 activated (OK)
                    - Alive Supervision asv_prc0_prt0_201 incorrect (FAILED)
                    - Process State & FG State updates for PHMTEST_0_PROCESS
                    - Process State & FG State updates for PHMTEST_1_PROCESS
                    - PosixProcessQueue overflow
        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3. Setup and trigger event flow:
        event_flow = []
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE))
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=FG0_MON1_MODEA_FGSTATE))
        event_flow.append(ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE))
        event_flow.append(ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_RUNNING], fgStatePath=FG0_MON1_MODEA_FGSTATE))
        event_flow.append(Delay(5))

        event_flow.append(CheckpointReport(CheckpointId=201))
        event_flow.append(Delay(5))
        event_flow.append(CheckpointReport(CheckpointId=201))
        event_flow.append(Delay(5))
        event_flow.append(CheckpointReport(CheckpointId=201))
        event_flow.append(Delay(400))

        event_flow.append(ProcessError(errorSource=ProcessErrorSource.PROCESS_STATE_CLIENT_GET_POSIX_PROCESS, errorCode=ProcessErrorCode.POSIX_OVERFLOW_ERROR))
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=FG0_MON1_MODEA_FGSTATE))

        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup(event_flow)
        ted.start_flow()

        time.sleep(3)

        messages = dlt.get_list_filtered(filters=[phm_filter])
        assert check_dlt_messages(messages, ['asv_prc0_prt0_201 ', 'OK' ])
        assert check_dlt_messages(messages, ['asv_prc0_prt0_201 ', ' FAILED'])
        # Ids may change with configuration update
        assert check_dlt_messages(messages, ['Process with Id 19 changed state FG 0 PS 1'])
        assert check_dlt_messages(messages, ['Process with Id 19 changed state FG 0 PS 2'])
        assert check_dlt_messages(messages, ['Process with Id 19 changed state FG 0 PS 3'])
        assert check_dlt_messages(messages, ['Process with Id 19 changed state FG 1 PS 3'])
        assert check_dlt_messages(messages, ['Process with Id 18 changed state FG 0 PS 1'])
        assert check_dlt_messages(messages, ['Process with Id 18 changed state FG 0 PS 2'])
        assert check_dlt_messages(messages, ['Process with Id 18 changed state FG 0 PS 3'])
        assert check_dlt_messages(messages, ['Process with Id 18 changed state FG 1 PS 3'])
        assert check_dlt_messages(messages, ['Process State Reader failed with error', 'PosixProcesses'])
        assert not check_dlt_messages(messages, ['Process with Id 18 changed state FG 1 PS 5'])
