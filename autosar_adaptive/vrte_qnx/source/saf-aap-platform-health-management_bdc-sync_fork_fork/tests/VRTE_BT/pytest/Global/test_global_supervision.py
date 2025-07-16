# ===================================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------------
#  copyright (c) 2022 - 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# ===================================================================================
"""Test for global supervision.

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


import pytatoo
import pytest
from conftest import PhmParams
from Local.test_local_supervision import (
    AssertStateTransition,
    LocalSupervisionProc0Prot0,
    LocalSupervisionProc0Prot1,
    LocalSupervisionProc1Prot0,
    Process1Restart,
    WaitForNextPhmCycle,
)

from tools.check_dlt.check_dlt import CountBehavior, check_dlt_messages, wait_for_matches, wait_for_matches_timestamps
from tools.ted_facade.ted_facade import (
    PHMTEST0_PROTOTYPE0_SPECIFIER,
    PHMTEST0_PROTOTYPE1_SPECIFIER,
    CheckpointReport,
    CheckpointReportInLoop,
    Delay,
    ProcessEvents,
    TedFacade,
)
from tools.tester_daemon_com.ted_exm_plugin import (
    FG0_MON1_INIT_FGSTATE,
    FG0_MON2_DEGRADED_FGSTATE,
    FG0_MON6_MODEA_FGSTATE,
    FG0_MON7_MODEA_FGSTATE,
    FG0_MON8_FGSTATE,
    FG0_MON10_FGSTATE,
    LOG_PROC_INITIALIZING,
    LOG_PROC_RUNNING,
    LOG_PROC_STARTING,
    LOG_PROC_TERMINATED,
    LOG_PROC_TERMINATING,
    PHMTEST_0_PROCESS,
    PHMTEST_1_PROCESS,
    PHMTEST_2_PROCESS,
    PROC_INITIALIZING,
    PROC_RUNNING,
    PROC_STARTING,
    PROC_TERMINATED,
    PROC_TERMINATING,
)

# Note: Following functions are used in parametrize decorator. "self" methods are not allowed in decorator.

def get_cp_process0_success():
    """Return checkpoints to satisfy process0 alive supervisions with success."""
    satisfy_process0 = []
    for _ in range(0, 100):
        # satisfy asv_prc0_prt0_201
        satisfy_process0.append(CheckpointReport(CheckpointId=201))
        # satisfy asv_prc0_prt1_203
        satisfy_process0.append(CheckpointReport(CheckpointId=203, instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER))
        satisfy_process0.append(Delay(18))
    return satisfy_process0

def get_cp_process0_failure():
    """Return checkpoints to satisfy process0 alive supervisions with failure."""
    satisfy_process0 = []
    for _ in range(0, 100):
        satisfy_process0.append(Delay(18))
    return satisfy_process0

def get_cp_process1_success():
    """Return checkpoints to satisfy process1 deadline supervision with success."""
    return [
        # Satisfy dsv_gsv6_prc1_prt0_301_302
        CheckpointReport(CheckpointId=301),
        CheckpointReport(CheckpointId=302),
    ]

def get_cp_process1_failure():
    """Return checkpoints to satisfy process1 deadline supervision with failure."""
    satisfy_process1 = get_cp_process1_success()
    # Report source checkpoint twice to fail supervision
    satisfy_process1.insert(0, CheckpointReport(CheckpointId=301))
    return satisfy_process1

def get_cp_process2_success():
    """Return checkpoints to satisfy process2 logical supervisions with success."""
    return [
        # Satisfy logsv_gsv6_prc2_prt0_521_522
        CheckpointReport(CheckpointId=521),
        CheckpointReport(CheckpointId=522),
    ]

def get_cp_process2_failure():
    """Return checkpoints to satisfy process2 logical supervisions with failure."""
    satisfy_process2 = get_cp_process2_success()
    # Report initial checkpoint twice to fail the supervision
    satisfy_process2.insert(0, CheckpointReport(CheckpointId=521))
    return satisfy_process2


class TestGlobalSupervision:
    """Test specification for global supervision.

    .. test_spec:: TestGlobalSupervision
        :id: TS_BINARY_QUAL_GLOBAL_SUPERVISION
        :status: accepted
        :tags:
           test_equi_class,
           test_req_based,
           test_fault_inj,
           test_boundary,
           no_test_interface
        :tests:
            SB_PHM-LIB,
            SB_EXE_RB-PHMD

        **Test Techniques**

        Boundaries for the global supervision are covered exhaustively on unit/component test level (refer to :need:`TS_UT_SUPERVISION-GLOBAL` and :need:`TS_CT_FACTORY`).
        On binary level, boundaries for the core functionality of global supervision are exercised. This includes reasonable minimum and maximum values for ExpiredSupervisionTolerance.

        +------------------------+-----------------------------------------------+------------------------------------------------------+
        | Feature                | Classes/Partitions/Faults                     | Test                                                 |
        +========================+===============================================+======================================================+
        | Successful evaluation, | evaluation: [success], result: [ok],          | :any:`test_global_failed_to_ok_positive`,            |
        | Positive supervision   | buffer_condition: [events < buffer_size]      | :any:`test_global_deactivated_stopped_ok`,           |
        | result                 |                                               | :any:`test_global_deactivated_ok`,                   |
        |                        |                                               | :any:`test_global_buffer_size_usage`                 |
        |                        +-----------------------------------------------+------------------------------------------------------+
        |                        | evaluation: [success], result: [ok],          | :any:`test_global_buffer_size_usage`                 |
        |                        | buffer_condition: [events == buffer_size]     |                                                      |
        +------------------------+-----------------------------------------------+------------------------------------------------------+
        | Successful evaluation, | evaluation: [success], result: [failed]       | :any:`test_global_ok_failed`,                        |
        | Negative supervision   |                                               | :any:`test_global_expired_failed`,                   |
        | result                 |                                               | :any:`test_global_deactivated_failed_expired`,       |
        |                        |                                               | :any:`test_global_stopped_failed`,                   |
        |                        |                                               | :any:`test_global_deactivated_failed`                |
        |                        +-----------------------------------------------+------------------------------------------------------+
        |                        | evaluation: [success], result: [expired]      | :any:`test_global_ok_to_expired`,                    |
        |                        |                                               | :any:`test_global_ok_to_expired_logical_only`,       |
        |                        |                                               | :any:`test_global_deactivated_failed_expired`        |
        |                        +-----------------------------------------------+------------------------------------------------------+
        |                        | evaluation: [success], result: [stopped],     | :any:`test_global_ok_to_stopped`,                    |
        |                        | *ExpiredSupervisionTolerance*: min[0s],       | :any:`test_global_expired_to_stopped`,               |
        |                        | mid[200ms], max[2000ms]                       | :any:`test_global_expired_to_stopped_max_tolerance`, |
        |                        |                                               | :any:`test_global_failed_stopped`                    |
        +------------------------+-----------------------------------------------+------------------------------------------------------+
        | Successful evaluation, | evaluation: [success], result: [deactivated]  | :any:`test_global_initially_deactivated`,            |
        | Disabled supervision   |                                               | :any:`test_global_ok_deactivated`,                   |
        |                        |                                               | :any:`test_global_failed_deactivated`,               |
        |                        |                                               | :any:`test_global_expired_deactivated`,              |
        |                        |                                               | :any:`test_global_stopped_deactivated`               |
        +------------------------+-----------------------------------------------+------------------------------------------------------+
        | Failed evaluation      | evaluation: [failed], result: [expired],      | :any:`test_global_buffer_size_usage`                 |
        |                        | buffer_condition: [events > buffer_size]      |                                                      |
        +------------------------+-----------------------------------------------+------------------------------------------------------+
        | Multiple global        | global_supervisions: [gsv_2,gsv_4]            | :any:`test_global_multiple_global_supervisions`      |
        | Supervisions           |                                               |                                                      |
        +------------------------+-----------------------------------------------+------------------------------------------------------+
        | Multiple processes in  | processes: [process0,process1,process2],      | :any:`test_global_multi_process_context`,            |
        | global supervision     |                                               | :any:`test_global_multi_process_context_failure`     |
        +------------------------+-----------------------------------------------+------------------------------------------------------+
        | Process crash          | crashed_process: [process0]                   | :any:`test_global_process_crash_heal`                |
        +------------------------+-----------------------------------------------+------------------------------------------------------+

        +------------------------+----------------------------------------------------------------------+
        | Feature                | Requirement                                                          |
        +========================+======================================================================+
        | Successful evaluation, | :need:`SWS_PHM_00220`, :need:`SWS_PHM_00227`, :need:`SWS_PHM_00235`  |
        | Positive supervision   |                                                                      |
        | result                 |                                                                      |
        +------------------------+----------------------------------------------------------------------+
        | Successful evaluation, | :need:`SWS_PHM_00223`, :need:`SWS_PHM_00224`, :need:`SWS_PHM_00225`, |
        | Negative supervision   | :need:`SWS_PHM_00228`, :need:`SWS_PHM_00229`, :need:`SWS_PHM_00231`, |
        | result                 | :need:`SWS_PHM_00234`, :need:`SWS_PHM_00236`, :need:`SWS_PHM_00237`, |
        |                        | :need:`SWS_PHM_00238`, :need:`TPS_MANI_03514`                        |
        +------------------------+----------------------------------------------------------------------+
        | Successful evaluation, | :need:`SWS_PHM_00100`, :need:`SWS_PHM_00218`, :need:`SWS_PHM_00222`  |
        | Disabled supervision   |                                                                      |
        +------------------------+----------------------------------------------------------------------+
        | Failed evaluation      | :need:`SWS_SAF_PHM_CONFIGURABLE_GLOBAL_SUPERVISION_BUFFER_00031`     |
        +------------------------+----------------------------------------------------------------------+
        | Multiple global        | :need:`SWS_PHM_00100`, :need:`SWS_PHM_00219`                         |
        | Supervisions           |                                                                      |
        +------------------------+----------------------------------------------------------------------+
        | Multiple processes in  | :need:`TPS_MANI_03512`                                               |
        | global supervision     |                                                                      |
        +------------------------+----------------------------------------------------------------------+
        | Process crash          | :need:`SWS_PHM_00100`, :need:`SWS_PHM_00222`                         |
        +------------------------+----------------------------------------------------------------------+

        .. note::
            - Configuration values are highlighted in *italic*.

        **Configuration:**

            .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                :language: html
                :start-after: begin_gsv_1
                :end-before: end_gsv_1

            .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                :language: html
                :start-after: begin_gsv_2
                :end-before: end_gsv_2

            .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                :language: html
                :start-after: begin_gsv_3
                :end-before: end_gsv_3

            .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                :language: html
                :start-after: begin_gsv_4
                :end-before: end_gsv_4

    """

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_global_ok_to_stopped(self, get_ted_facade, get_dlt):
        """Test for state transition from ok to stopped in global supervision.

        .. test_spec:: test_global_ok_to_stopped
            :id: TS_BINARY_GLOBAL-OK-TO-STOPPED
            :status: accepted
            :tests:
                SWS_PHM_00225,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify the Global supervision transition status from OK to STOPPED with a failing deadline supervision.**

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON7_MODEA_FGSTATE which is configured with dsv_prc0_prt0_301_302.
                    - Trigger OK state for Local Supervision LocalSupervisionProc0Prot0
                        - All Alive/Deadline supervisions of local supervision LocalSupervisionProc0Prot0 are correct.
                    - Trigger Expired state for Local Supervision LocalSupervisionProc0Prot0
                        - Error injection is via incorrect state for Deadline Supervision dsv_prc0_prt0_301_302. (Failing \
                            MaxDeadline)

                **Expected Result:**
                    - Global supervision gsv_3 is OK.
                    - Global supervision gsv_3 is STOPPED.

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON7_MODEA_FGSTATE),
            Delay(5),
            # Trigger OK state for Local Supervision LocalSupervisionProc0Prot0
            #   Correct dsv_prc0_prt0_301_302
            CheckpointReport(CheckpointId=301), Delay(10),
            CheckpointReport(CheckpointId=302), Delay(85),
            # Trigger Expired state for Local Supervision LocalSupervisionProc0Prot0
            #   Expired dsv_prc0_prt0_301_302
            CheckpointReport(CheckpointId=301), Delay(110),
            CheckpointReport(CheckpointId=302), Delay(190),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON7_MODEA_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        AssertStateTransition('gsv_3', dlt, 'OK', 'STOPPED')
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, ' EXPIRED', 'due to expired Deadline'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_global_ok_to_expired(self, get_ted_facade, get_dlt):
        """Test for state transition from ok to expired in global supervision.

        .. test_spec:: test_global_ok_to_expired
            :id: TS_BINARY_GLOBAL-OK-TO-EXPIRED
            :status: accepted
            :tests:
                SWS_PHM_00224,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify the Global supervision status from OK to EXPIRED in the event of deadline supervision failure.**

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with dsv_prc0_prt1_303_304.
                    - Trigger OK state for Local Supervision LocalSupervisionProc0Prot1
                        - All Alive/Deadline/Logical supervisions of local supervision LocalSupervisionProc0Prot1 are correct.
                    - Trigger Expired state for Local Supervision LocalSupervisionProc0Prot1
                        - Error injection is via incorrect state for deadline Supervision dsv_prc0_prt1_303_304.

                **Expected Result:**
                    - Global supervision gsv_1 is OK.
                    - Global supervision gsv_1 is EXPIRED.

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            # Trigger OK state for Local Supervision LocalSupervisionProc0Prot1
            Delay(100),
            # Trigger Expired state for Local Supervision LocalSupervisionProc0Prot1
            #   Expired dsv_prc0_prt1_303_304
            CheckpointReport(CheckpointId=303,instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER), Delay(1),
            CheckpointReport(CheckpointId=304,instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER), Delay(305),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        AssertStateTransition('gsv_1', dlt, 'OK', 'EXPIRED')
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot1, ' EXPIRED', 'due to expired Deadline'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_global_ok_to_expired_logical_only(self, get_ted_facade, get_dlt):
        """Test for state transition from ok to expired in global supervision with logical only.

        .. test_spec:: test_global_ok_to_expired_logical_only
            :id: TS_BINARY_GLOBAL-OK-TO-EXPIRED-LOGICAL-ONLY
            :status: accepted
            :tests:
                SWS_PHM_00224,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify the Global supervision status from OK to EXPIRED in the event of logical supervision failure,
            when the Global supervision is only configured with a logical supervision (no alive, no deadline)**

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON6_MODEA_FGSTATE which is configured with logsv_prc0_prt0_501_502.
                    - Report initial checkpoint 501 for logical supervision logsv_prc0_prt0_501_502 twice

                **Expected Result:**
                    - Global supervision gsv_2 is OK.
                    - Global supervision gsv_2 is EXPIRED.

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON6_MODEA_FGSTATE),
            Delay(5),
            # Trigger Expired state for Local Supervision LocalSupervisionProc0Prot0
            #   Expired logsv_prc0_prt0_501_502
            CheckpointReport(CheckpointId=501), Delay(0),
            CheckpointReport(CheckpointId=501), Delay(105),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON6_MODEA_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        AssertStateTransition('gsv_2', dlt, 'OK', 'EXPIRED')
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, ' EXPIRED', 'due to expired Logical'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_global_expired_to_stopped(self, get_ted_facade, get_dlt):
        """Test for state transition from expired to stopped in global supervision.

        .. test_spec:: test_global_expired_to_stopped
            :id: TS_BINARY_GLOBAL-EXPIRED-TO-STOPPED
            :status: accepted
            :tests:
                SWS_PHM_00231,
                TPS_MANI_03514,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify the Global supervision status transition from EXPIRED to STOPPED after the ExpiredSupervisionTolerance
            lapses when the associated local supervisions is/are in EXPIRED state.**

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Load phmtest-lib plugin
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with asv_prc0_prt0_201.
                    - Trigger OK state for Local Supervision LocalSupervisionProc0Prot0
                        - All Alive/Deadline supervisions of local supervision LocalSupervisionProc0Prot0 are correct.
                    - Trigger Expired state for Local Supervision LocalSupervisionProc0Prot0
                        - Error injection is via incorrect state for Alive Supervision asv_prc0_prt0_201, as no checkpoints are reported. \
                            (Failing MinAlive for 3 cycles - 300 ms)

                **Expected Result:**
                    - Global supervision gsv_1 is EXPIRED.
                    - Global supervision gsv_1 is STOPPED.

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            Delay(5),
            # Trigger OK state for Local Supervision LocalSupervisionProc0Prot0
            #   Correct asv_prc0_prt0_201, asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=4),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(95),
            # Trigger Expired state for Local Supervision LocalSupervisionProc0Prot0
            #   Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(95),
            #   Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(95),
            #   Expired asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(305),
        ])
        ted.start_flow()

        # Expected Result:
        flag_found, time_gsv_expired = wait_for_matches_timestamps(dlt, ['gsv_1 ', ' EXPIRED'])
        assert flag_found
        flag_found, time_gsv_stopped = wait_for_matches_timestamps(dlt, ['gsv_1 ', ' STOPPED'])
        assert flag_found
        assert (time_gsv_expired[0] <= time_gsv_stopped[0])

        # Once Global Supervision reaches Expired state, it should take another 0.2 s to reach Stopped state. (if
        # associated local supervision(s) is/are in Expired state.)
        # Tolerance 0.02 s is applied for handling timing tolerance for DLT logging and automated tests in pipeline.
        supervision_tolerance_sec = 0.200
        assess_tolerance_sec = 0.020
        assert ((time_gsv_stopped[0] - time_gsv_expired[0]) > (supervision_tolerance_sec - assess_tolerance_sec))
        assert ((time_gsv_stopped[0] - time_gsv_expired[0]) < (supervision_tolerance_sec + assess_tolerance_sec))

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_global_expired_to_stopped_max_tolerance(self, get_ted_facade, get_dlt):
        """Test for state transition from expired to stopped in global supervision with maximum supervision tolerance.

        .. test_spec:: test_global_expired_to_stopped_max_tolerance
            :id: TS_BINARY_GLOBAL-EXPIRED-TO-STOPPED-MAX-TOLERANCE
            :status: accepted
            :tests:
                SWS_PHM_00231,
                TPS_MANI_03514,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify the Global supervision status transition from EXPIRED to STOPPED after the maximum ExpiredSupervisionTolerance
            lapses when the associated local supervisions is/are in EXPIRED state.**

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Load phmtest-lib plugin
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON2_DEGRADED_FGSTATE which is configured with asv_prc0_prt0_201_degraded.
                    - Trigger OK state for Local Supervision LocalSupervisionProc0Prot0
                        - All Alive/Deadline supervisions of local supervision LocalSupervisionProc0Prot0 are correct.
                    - Trigger Expired state for Local Supervision LocalSupervisionProc0Prot0
                        - Error injection is via incorrect state for Alive Supervision asv_prc0_prt0_201_degraded, as no checkpoints are reported. \
                            (Failing MinAlive for 10 cycles - 1000 ms)

                **Expected Result:**
                    - Global supervision gsv_1 is EXPIRED.
                    - Global supervision gsv_1 is STOPPED.

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON2_DEGRADED_FGSTATE),
            Delay(5),
            # Trigger OK state for Local Supervision LocalSupervisionProc0Prot0
            #   Correct asv_prc0_prt0_201_degraded
            CheckpointReportInLoop(CheckpointId=201,times=4),
            Delay(95),
            # Trigger Expired state for Local Supervision LocalSupervisionProc0Prot0
            #   Failed asv_prc0_prt0_201_degraded
            Delay(1005),
            #   Expired asv_prc0_prt0_201_degraded
            Delay(2105),
        ])
        ted.start_flow()

        # Expected Result:
        flag_found, time_gsv_expired = wait_for_matches_timestamps(dlt, ['gsv_1 ', ' EXPIRED'])
        assert flag_found
        flag_found, time_gsv_stopped = wait_for_matches_timestamps(dlt, ['gsv_1 ', ' STOPPED'])
        assert flag_found
        assert (time_gsv_expired[0] <= time_gsv_stopped[0])

        supervision_tolerance_sec = 2
        assess_tolerance_sec = 0.050
        assert ((time_gsv_stopped[0] - time_gsv_expired[0]) > (supervision_tolerance_sec - assess_tolerance_sec))
        assert ((time_gsv_stopped[0] - time_gsv_expired[0]) < (supervision_tolerance_sec + assess_tolerance_sec))

    def test_global_initially_deactivated(self, restart_phm):
        """Test for initialization of global supervision.

        .. test_spec:: test_global_initially_deactivated
            :id: TS_BINARY_GLOBAL_INITIALLY_DEACTIVATED
            :status: accepted
            :tests:
                SWS_PHM_00218,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Global Supervision starts in state DEACTIVATED**

            **Test Steps**
                1. Start/Restart PHM daemon

                **Expected Result:**
                    - Global Supervision starts in state DEACTIVATED

        """
        # 1
        startup_messages, _ = restart_phm
        # It is ensured by implementation that state is set to DEACTIVATED during construction
        assert check_dlt_messages(startup_messages, ['Successfully created', 'gsv_1'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_global_ok_failed(self, get_ted_facade, get_dlt):
        """Test for state transition from ok to failed in global supervision.

        .. test_spec:: test_global_ok_failed
            :id: TS_BINARY_GLOBAL_OK_FAILED
            :status: accepted
            :tests:
                SWS_PHM_00223,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Global Supervision switches from OK to FAILED when at least local supervision is FAILED and none are EXPIRED**

            **Test Steps**
                1. Start/Restart PHM daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    - Setup: gsv_1 is configured with alive supervision asv_prc0_prt0_201 (SE0) and \
                        deadline supervision dsv_prc0_prt1_303_304 (SE1)
                    - Report too few checkpoints for alive supervision asv_prc0_prt0_201 to move local and global \
                        supervision to FAILED
                    - Restart the process to reset global supervision
                    - Report two source checkpoints consecutively to move dsv_prc0_prt1_303_304 and its local \
                        supervision to EXPIRED
                    - Report too few checkpoints for alive supervision asv_prc0_prt0_201 to move its local supervision \
                        to FAILED

                **Expected Result:**
                    - Local supervision for SE0 LocalSupervisionProc0Prot0 switches to FAILED, moving also the global \
                        supervision to FAILED while Local Supervision for SE1 LocalSupervisionProc1Prot0 stays OK
                    - Global Supervision is back to OK after process restart
                    - Local Supervision for SE1 LocalSupervisionProc1Prot0 switches to EXPIRED, moving also the global \
                        supervision to EXPIRED
                    - Moving Local supervision for SE0 LocalSupervisionProc0Prot0 to FAILED does not change the global \
                        supervision status

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            # Trigger FAILED state for Local Supervision LocalSupervisionProc0Prot0
            #   Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1,instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER),
            CheckpointReportInLoop(CheckpointId=202,times=4,instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER),
            Delay(105),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()
        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED])

        AssertStateTransition('asv_prc0_prt0_201', dlt, 'OK', 'FAILED')
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'FAILED'])
        AssertStateTransition('gsv_1', dlt, 'OK', 'FAILED')

        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'EXPIRED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'EXPIRED'], timeout_seconds=1)

        ted.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            # Trigger EXPIRED state for Local Supervision LocalSupervisionProc0Prot1
            #   Expired dsv_prc0_prt1_303_304
            CheckpointReport(CheckpointId=303,instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER),
            CheckpointReport(CheckpointId=303,instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER),
            #   Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=202,times=4,instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER),
            Delay(105),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        dlt.clear_list()
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED])

        AssertStateTransition('dsv_prc0_prt1_303_304', dlt, 'OK', 'EXPIRED')
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'FAILED'])
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'EXPIRED'])
        AssertStateTransition('gsv_1', dlt, 'OK', 'EXPIRED')

        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'EXPIRED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['gsv_1', 'FAILED'], timeout_seconds=1)

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_global_ok_deactivated(self, get_ted_facade, get_dlt):
        """Test for state transition from ok to deactivated in global supervision.

        .. test_spec:: test_global_ok_deactivated
            :id: TS_BINARY_GLOBAL_OK_DEACTIVATED
            :status: accepted
            :tests:
                SWS_PHM_00100,
                SWS_PHM_00222,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Global Supervision switches from OK to DEACTIVATED when its Local Supervisions are DEACTIVATED**

            **Test Steps**
                1. Start/Restart PHM daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    - PHMTEST_0_PROCESS starts in FG0_MON1_INIT_FGSTATE with several configured supervisions
                    - PHMTEST_0_PROCESS is terminated

                **Expected Result:**
                    - Local and Global Supervision move to OK state after process startup
                    - Local and Global Supervision move to DEACTIVATED state after process termination

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            # Reference cycle is not completed
            Delay(20),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED])

        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'OK'])
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'OK'])
        AssertStateTransition('gsv_1', dlt, 'OK', 'DEACTIVATED')

        assert not wait_for_matches(dlt, ['gsv_1', 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['gsv_1', 'EXPIRED'], timeout_seconds=1)

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_global_failed_deactivated(self, get_ted_facade, get_dlt):
        """Test for state transition from failed to deactivated in global supervision.

        .. test_spec:: test_global_failed_deactivated
            :id: TS_BINARY_GLOBAL_FAILED_DEACTIVATED
            :status: accepted
            :tests:
                SWS_PHM_00222,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Global Supervision switches from FAILED to DEACTIVATED when its Local Supervisions are DEACTIVATED**

            **Test Steps**
                1. Start/Restart PHM daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    - PHMTEST_0_PROCESS starts in FG0_MON1_INIT_FGSTATE with several configured supervisions
                    - Report checkpoints incorrectly to move alive supervision asv_prc0_prt0_201 to FAILED state (and thus \
                        the Local Supervision)
                    - PHMTEST_0_PROCESS is terminated

                **Expected Result:**
                    - Local and Global Supervision move to OK state after process startup
                    - Local and Global Supervision move to FAILED state after checkpoint reporting
                    - Local and Global Supervision move to DEACTIVATED state after process termination

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            # alive failure for 1 reference cycle in asv_prc0_prt0_201
            Delay(110),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED])

        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'FAILED'])
        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'FAILED'], timeout_seconds=1)
        AssertStateTransition('gsv_1', dlt, 'FAILED', 'DEACTIVATED')

        assert not wait_for_matches(dlt, ['gsv_1', 'EXPIRED'], timeout_seconds=1)

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_global_expired_deactivated(self, get_ted_facade, get_dlt):
        """Test for state transition from expired to deactivated in global supervision.

        .. test_spec:: test_global_expired_deactivated
            :id: TS_BINARY_GLOBAL_EXPIRED_DEACTIVATED
            :status: accepted
            :tests:
                SWS_PHM_00222,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Global Supervision switches from EXPIRED to DEACTIVATED when its Local Supervisions are DEACTIVATED**

            **Test Steps**
                1. Start/Restart PHM daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    - PHMTEST_0_PROCESS starts in FG0_MON1_INIT_FGSTATE with several configured supervisions
                    - Report checkpoints incorrectly to move alive supervision asv_prc0_prt0_201 to EXPIRED state (and \
                        thus the Local Supervision)
                    - PHMTEST_0_PROCESS is terminated before Expired Supervision Tolerance for gsv_1 is over

                **Expected Result:**
                    - Local and Global Supervision move to OK state after process startup
                    - Local and Global Supervision move to EXPIRED state after checkpoint reporting
                    - Local and Global Supervision move to DEACTIVATED state after process termination

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            # alive failure for 3 reference cycles in asv_prc0_prt0_201
            Delay(310),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED])

        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'EXPIRED'])
        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'EXPIRED'], timeout_seconds=1)
        AssertStateTransition('gsv_1', dlt, 'EXPIRED', 'DEACTIVATED')

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_global_stopped_deactivated(self, get_ted_facade, get_dlt):
        """Test for state transition from stopped to deactivated in global supervision.

        .. test_spec:: test_global_stopped_deactivated
            :id: TS_BINARY_GLOBAL_STOPPED_DEACTIVATED
            :status: accepted
            :tests:
                SWS_PHM_00222,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Global Supervision switches from STOPPED to DEACTIVATED when its Local Supervisions are DEACTIVATED**

            **Test Steps**
                1. Start/Restart PHM daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    - PHMTEST_0_PROCESS starts in FG0_MON1_INIT_FGSTATE with several configured supervisions
                    - Report checkpoints incorrectly to move alive supervision asv_prc0_prt0_202 to EXPIRED state (and \
                        thus the Local Supervision). asv_prc0_prt0_202 is configured with 1 failed tolerance cycle.
                    - Wait until Expired Supervision Tolerance (0.2 s) for gsv_1 is over and gsv_1 is in STOPPED state
                    - PHMTEST_0_PROCESS is terminated

                **Expected Result:**
                    - Local and Global Supervision move to OK state after process startup
                    - Local and Global Supervision move to STOPPED state after checkpoint reporting and after Expired \
                        Supervision Tolerance is over
                    - Local and Global Supervision move to DEACTIVATED state after process termination

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            # alive failure for 3 reference cycles in asv_prc0_prt0_202
            # after 100ms failed
            # after 200ms expired
            # after 300ms stopped
            Delay(520),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED])

        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'EXPIRED'])
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'OK'])
        AssertStateTransition('gsv_1', dlt, 'STOPPED', 'DEACTIVATED')

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_global_failed_stopped(self, get_ted_facade, get_dlt):
        """Test for state transition from failed to stopped in global supervision.

        .. test_spec:: test_global_failed_stopped
            :id: TS_BINARY_GLOBAL_FAILED_STOPPED
            :status: accepted
            :tests:
                SWS_PHM_00229,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Global Supervision with expiration tolerance 0 switches from FAILED to STOPPED when at least one Local
            Supervisions is EXPIRED**

            **Test Steps**
                1. Start/Restart PHM daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    * Start process PHMTEST_0_PROCESS, global supervision gsv_3 is configured with 2 supervisions
                    * Report wrong checkpoint number to move alive supervision asv_prc1_prt0_204 to FAILED

                **Expected Result:**
                    * Local Supervision of first supervised entity and global supervision gsv_3 switches to FAILED
                    * Local Supervision of first supervised entity switches to EXPIRED after alive supervision tolerance \
                        is over
                    * At the same time, Global Supervision gsv_3 switches from FAILED to STOPPED

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup([
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON7_MODEA_FGSTATE),
            # alive failure for 3 reference cycles in asv_prc1_prt0_204
            # after 2000ms failed
            # after 4000ms failed
            # after 6000ms stopped
            Delay(6200),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON7_MODEA_FGSTATE),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATING], timeout_seconds=20)
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED], timeout_seconds=20)

        assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'EXPIRED'])
        AssertStateTransition('gsv_3', dlt, 'FAILED', 'STOPPED')
        assert not wait_for_matches(dlt, ['gsv_3', 'EXPIRED'], timeout_seconds=1)

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_global_failed_to_ok_positive(self, get_ted_facade, get_dlt):
        """Positvie test for state transition from failed to ok in global supervision.

        .. test_spec:: test_global_failed_to_ok_positive
            :id: TS_BINARY_GLOBAL_FAILED_OK_POSITIVE
            :status: accepted
            :tests:
                SWS_PHM_00227,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Global Supervision switches from FAILED to OK when at least local supervisions are OK or DEACTIVATED (at
            least one in OK)**

            **Test Steps**
                1. Start/Restart PHM daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    * Setup: gsv_1 spans across PROCESS0 and PROCESS1, having two local supervisions. One is configured \
                        with asv_prc0_prt0_201
                    * Start PHMTEST_0_PROCESS
                    * Move asv_prc0_prt0_201 to FAILED (thus moving global supervision to FAILED)
                    * Move asv_prc0_prt0_201 back to OK (thus moving global supervision back to OK)

                **Expected Result:**
                    * gsv_1 switch to OK upon start of PHMTEST_0_PROCESS
                    * When asv_prc0_prt0_201 moves to FAILED, gsv_1 moves to FAILED.
                    * When asv_prc0_prt0_201 moves back to OK, gsv_1 moves to OK.

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # 1. LocalSupProc0Prot0: DEACTIVATED, LocalSupProc0Prot1: DEACTIVATED, LocalSupProc1Prot0: DEACTIVATED
        ted.setup( [
            # 2. LocalSupProc0Prot0: OK, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: OK
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            Delay(5),
            # 3. LocalSupProc0Prot0: OK, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: OK
            #   Correct asv_prc0_prt0_201, asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=4),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # 4. LocalSupProc0Prot0: OK, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: DEACTIVATED
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
            # 5. LocalSupProc0Prot0: FAILED, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: DEACTIVATED
            #   Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # 6. LocalSupProc0Prot0: OK, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: DEACTIVATED
            #   Correct asv_prc0_prt0_201, asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=4),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(105),
            # 7. LocalSupProc0Prot0: DEACTIVATED, LocalSupProc0Prot1: DEACTIVATED, LocalSupProc1Prot0: DEACTIVATED
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'FAILED', 'OK')
        AssertStateTransition(LocalSupervisionProc0Prot1, dlt, 'OK', 'DEACTIVATED')
        AssertStateTransition(LocalSupervisionProc1Prot0, dlt, 'OK', 'DEACTIVATED')
        AssertStateTransition('gsv_1', dlt, 'OK', 'FAILED', 'OK')

        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'FAILED'], timeout_seconds=1)

    @pytest.mark.usefixtures('restart_phm','restart_ted', 'restart_second_ted')
    def test_global_expired_failed(self, get_ted_facade, get_second_ted_facade, get_dlt):
        """Test for state transition from expired to failed in global supervision.

        .. test_spec:: test_global_expired_failed
            :id: TS_BINARY_GLOBAL_EXPIRED_FAILED
            :status: accepted
            :tests:
                SWS_PHM_00234,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Global Supervision switches from EXPIRED to FAILED when at least one Local Supervisions is FAILED and none is
            EXPIRED anymore**

            **Test Steps**
                1. Start/Restart PHM daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    * Setup: gsv_1 is configured across two processes (PHMTEST_0_PROCESS, PHMTEST_1_PROCESS)
                    * Setup: PHMTEST_0_PROCESS is configured with Alive Supervision asv_prc0_prt0_201, PHMTEST_1_PROCESS \
                        is configured with Deadline Supervision dsv_prc1_prt0_301_302
                    * Start both processes
                    * Move asv_prc0_prt0_201 to FAILED and dsv_prc1_prt0_301_302 to EXPIRED
                    * Terminate PHMTEST_1_PROCESS

                **Expected Result:**
                    * gsv_1 switches to OK after processes have been started
                    * gsv_1 switches to EXPIRED when alive and deadline supervision fail
                    * gsv_1 switches to FAILED, after PHMTEST_1_PROCESS terminated

        """
        # 1
        # see input fixtures

        # 2
        ted_process0 : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # 1. LocalSupProc0Prot0: DEACTIVATED, LocalSupProc0Prot1: DEACTIVATED, LocalSupProc1Prot0: DEACTIVATED
        ted_process0.setup( [
            # 2. LocalSupProc0Prot0: OK, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: OK
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            Delay(5),
            # 4. LocalSupProc0Prot0: FAILED, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: EXPIRED
            #   Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(105),
            # 5. LocalSupProc0Prot0: FAILED, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: DEACTIVATED
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
            Delay(5),
            # 6. LocalSupProc0Prot0: DEACTIVATED, LocalSupProc0Prot1: DEACTIVATED, LocalSupProc1Prot0: DEACTIVATED
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])

        ted_process1 : TedFacade = get_second_ted_facade
        ted_process1.setup([
            Delay(10),
            # 3. LocalSupProc0Prot0: OK, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: EXPIRED
            #   Failed dsv_prc1_prt0_301_302
            CheckpointReport(CheckpointId=301),
            CheckpointReport(CheckpointId=301),
        ])
        ted_process0.start_flow()
        ted_process1.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_STARTING], count=2, count_behavior=CountBehavior.EXACT)
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING], count=2, count_behavior=CountBehavior.EXACT)
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING], count=2, count_behavior=CountBehavior.EXACT)
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATING], count=2, count_behavior=CountBehavior.EXACT)
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED], count=2, count_behavior=CountBehavior.EXACT)

        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'FAILED', 'DEACTIVATED')
        AssertStateTransition(LocalSupervisionProc0Prot1, dlt, 'OK', 'DEACTIVATED')
        AssertStateTransition(LocalSupervisionProc1Prot0, dlt, 'OK', 'EXPIRED', 'DEACTIVATED')
        AssertStateTransition('gsv_1', dlt, 'EXPIRED', 'FAILED')

        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'EXPIRED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'FAILED'], timeout_seconds=1)

    @pytest.mark.usefixtures('restart_ted','restart_second_ted')
    def test_global_deactivated_stopped_ok(self, restart_phm, get_ted_facade, get_second_ted_facade, get_dlt):
        """Test for state transition from deactivated -> stopped -> ok in global supervision.

        .. test_spec:: test_global_deactivated_stopped_ok
            :id: TS_BINARY_GLOBAL_DEACTIVATED_STOPPED_OK
            :status: accepted
            :tests:
                SWS_PHM_00239,
                SWS_PHM_00235,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Global Supervision with expiration tolerance 0 switches from DEACTIVATED to STOPPED when at least one Local
            Supervisions is EXPIRED**
            **Global Supervision switches from STOPPED to OK when previously EXPIRED Local Supervision is back to OK**

            **Test Steps**
                1. Start/Restart PHM daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    * Setup: Global Supervision gsv_3 is configured (via local supervision mapping) with deadline \
                        dsv_prc0_prt0_301_302 (PHMTEST_0_PROCESS, LocalSupervisionProc0Prot0) and alive asv_prc1_prt0_204 \
                        (PHMTEST_1_PROCESS, LocalSupervisionProc1Prot0)
                    * Start process PHMTEST_0_PROCESS and PHMTEST_1_PROCESS
                    * Report source checkpoint twice to move deadline supervision of LocalSupervisionProc0Prot0 to expired
                    * Terminate process PHMTEST_0_PROCESS

                **Expected Result:**
                    * Initially gsv_3 is DEACTIVATED when the processes have not started
                    * gsv_3 moves to OK once the processes are started
                    * When the two source checkpoints are reported:
                        - LocalSupervisionProc0Prot0 moves to EXPIRED
                        - LocalSupervisionProc1Prot0 stays OK
                        - gsv_3 switches to STOPPED
                    * Once process PHMTEST_0_PROCESS is terminated:
                        - LocalSupervisionProc0Prot0 moves to DEACTIVATED
                        - LocalSupervisionProc1Prot0 stays OK
                        - gsv_3 moves to OK state

        """
        # 1
        startup_msg, _ = restart_phm

        # 2
        ted_process0 : TedFacade = get_ted_facade
        ted_process1 : TedFacade = get_second_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Implementation guarantees that supervisions are constructed with DEACTIVATED state
        assert check_dlt_messages(startup_msg, ['Successfully created', 'gsv_3'])

        ted_process1.setup([
            Delay(10),
            # 3. LocalSupProc0Prot0: OK, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: OK
            #   Correct asv_prc1_prt0_204
            CheckpointReportInLoop(CheckpointId=204,times=4),
        ])
        # 1. LocalSupProc0Prot0: DEACTIVATED, LocalSupProc0Prot1: DEACTIVATED, LocalSupProc1Prot0: DEACTIVATED
        ted_process0.setup( [
            # 2. LocalSupProc0Prot0: OK, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: OK
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON7_MODEA_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON7_MODEA_FGSTATE),
            Delay(5),
            # 4. LocalSupProc0Prot0: EXPIRED, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: OK
            #   Expired dsv_prc0_prt0_301_302
            CheckpointReport(CheckpointId=301),
            CheckpointReport(CheckpointId=301),
            Delay(105),
            # 5. LocalSupProc0Prot0: DEACTIVATED, LocalSupProc0Prot1: DEACTIVATED, LocalSupProc1Prot0: OK
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON7_MODEA_FGSTATE),
            Delay(5),
            # 6. LocalSupProc0Prot0: DEACTIVATED, LocalSupProc0Prot1: DEACTIVATED, LocalSupProc1Prot0: DEACTIVATED
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON7_MODEA_FGSTATE),
        ])
        ted_process1.start_flow()
        ted_process0.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_STARTING], count=2, count_behavior=CountBehavior.EXACT)
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING], count=2, count_behavior=CountBehavior.EXACT)
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING], count=2, count_behavior=CountBehavior.EXACT)
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATING], count=2, count_behavior=CountBehavior.EXACT)
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED], count=2, count_behavior=CountBehavior.EXACT)

        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'EXPIRED', 'DEACTIVATED')
        AssertStateTransition(LocalSupervisionProc1Prot0, dlt, 'OK', 'DEACTIVATED')
        # DEACTIVATED to STOPPED is possible only with history buffer overflow.
        AssertStateTransition('gsv_3', dlt, 'OK', 'STOPPED', 'OK')

        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'EXPIRED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['gsv_3', 'EXPIRED'], timeout_seconds=1)

    @pytest.mark.usefixtures('restart_ted')
    def test_global_deactivated_failed_expired(self, restart_phm, get_ted_facade, get_dlt):
        """Test for state transition from deactivated -> failed -> expired in global supervision.

        .. test_spec:: test_global_deactivated_failed_expired
            :id: TS_BINARY_GLOBAL_DEACTIVATED_FAILED_EXPIRED
            :status: accepted
            :tests:
                SWS_PHM_00238,
                SWS_PHM_00228,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Global Supervision with expiration tolerance > 0 switches from DEACTIVATED to EXPIRED when at least one Local
            Supervision is EXPIRED**

            **Test Steps**
                1. Start/Restart PHM daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    * Start process PHMTEST_0_PROCESS which is configured with 2 supervised entities
                    * Report wrong number of checkpoints to move alive supervision of the first supervised entity to \
                        failed and expired

                **Expected Result:**
                    * Initially gsv_1 is DEACTIVATED when the process has not started
                    * When the two checkpoints are reported:
                        - Local Supervision (LocalSupProc0Prot0) for the first supervised entity is moved to FAILED and \
                            subsequently EXPIRED
                        - Local Supervision (LocalSupProc1Prot0) for the second supervised entity stays in OK

                    * Global Supervision gsv_1 switches to FAILED and subsequently EXPIRED

        """
        # 1
        startup_messages, _ = restart_phm

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Implementation guarantees that supervisions are constructed with DEACTIVATED state
        assert check_dlt_messages(startup_messages, ['Successfully created', 'gsv_1'])

        # 1. LocalSupProc0Prot0: DEACTIVATED, LocalSupProc0Prot1: DEACTIVATED, LocalSupProc1Prot0: DEACTIVATED
        ted.setup( [
            # 2. LocalSupProc0Prot0: OK, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: OK
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            Delay(5),
            # 3. LocalSupProc0Prot0: FAILED, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: OK
            #   Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            #   Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # 4. LocalSupProc0Prot0: EXPIRED, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: OK
            #   Expired asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(105),
            # 5. LocalSupProc0Prot0: DEACTIVATED, LocalSupProc0Prot1: DEACTIVATED, LocalSupProc1Prot0: DEACTIVATED
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'FAILED', 'EXPIRED')
        AssertStateTransition(LocalSupervisionProc0Prot1, dlt, 'OK', 'DEACTIVATED')
        AssertStateTransition(LocalSupervisionProc1Prot0, dlt, 'OK', 'DEACTIVATED')
        # DEACTIVATED -> FAILED is not possible.
        AssertStateTransition('gsv_1', dlt, 'OK', 'FAILED', 'EXPIRED')

        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['gsv_1', 'STOPPED'], timeout_seconds=1)

    @pytest.mark.usefixtures('restart_phm','restart_ted','restart_second_ted')
    def test_global_stopped_failed(self, get_ted_facade, get_second_ted_facade, get_dlt):
        """Test for state transition from stopped to failed in global supervision.

        .. test_spec:: test_global_stopped_failed
            :id: TS_BINARY_GLOBAL_STOPPED_FAILED
            :status: accepted
            :tests:
                SWS_PHM_00236,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Global Supervision switches from STOPPED to FAILED when at least one Local Supervision is FAILED and no Local
            Supervision is EXPIRED**

            **Test Steps**
                1. Start/Restart PHM daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    * Setup: Global Supervision gsv_1 is configured with alive asv_prc0_prt0_201 (PHMTEST_0_PROCESS,\
                        LocalSupProc0Prot0) and deadline dsv_prc1_prt0_301_302 (PHMTEST_1_PROCESS, LocalSupProc1Prot0)
                    * Start process PHMTEST_0_PROCESS and PHMTEST_1_PROCESS
                    * Report incorrect checkpoints to move dsv_prc1_prt0_301_302 to EXPIRED and thus gsv_1 to \
                        EXPIRED and eventually STOPPED
                    * Report wrong number of checkpoints to move asv_prc0_prt0_201 to FAILED
                    * Terminate PHMTEST_1_PROCESS

                **Expected Result:**
                    * gsv_1 moves to OK when processes are started (LocalSupProc1Prot0: OK, LocalSupProc1Prot0: OK)
                    * gsv_1 moves to EXPIRED and STOPPED when deadline supervision fails (LocalSupProc1Prot0: OK, \
                        LocalSupProc1Prot0: EXPIRED)
                    * asv_prc0_prt0_201 moves to FAILED when wrong number of checkpoints are reported (LocalSupProc1Prot0: \
                        FAILED, LocalSupProc1Prot0: EXPIRED)
                    * Upon termination of PHMTEST_1_PROCESS, gsv_1 moves from STOPPED -> FAILED (LocalSupProc0Prot0: \
                        FAILED, LocalSupProc1Prot0: DEACTIVATED)

        """
        # 1
        # see input fixtures

        # 2
        ted_process0 : TedFacade = get_ted_facade
        ted_process1 : TedFacade = get_second_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted_process1.setup([
            Delay(10),
            # 3. LocalSupProc0Prot0: OK, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: EXPIRED
            #   Expired dsv_prc1_prt0_301_302
            CheckpointReport(CheckpointId=301),
            CheckpointReport(CheckpointId=301),
        ])
        # 1. LocalSupProc0Prot0: DEACTIVATED, LocalSupProc0Prot1: DEACTIVATED, LocalSupProc1Prot0: DEACTIVATED
        ted_process0.setup( [
            # 2. LocalSupProc0Prot0: OK, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: OK
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            Delay(5),
            #   Correct asv_prc0_prt0_201, asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=4),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # 4. LocalSupProc0Prot0: OK, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: EXPIRED
            #   Correct asv_prc0_prt0_201, asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # 5. LocalSupProc0Prot0: FAILED, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: EXPIRED
            #   Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(105),
            # 6. LocalSupProc0Prot0: FAILED, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: DEACTIVATED
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
            Delay(5),
            # 7. LocalSupProc0Prot0: DEACTIVATED, LocalSupProc0Prot1: DEACTIVATED, LocalSupProc1Prot0: DEACTIVATED
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted_process1.start_flow()
        ted_process0.start_flow()

        # Expected Result:
        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'FAILED', 'DEACTIVATED')
        AssertStateTransition(LocalSupervisionProc0Prot1, dlt, 'OK', 'DEACTIVATED')
        AssertStateTransition(LocalSupervisionProc1Prot0, dlt, 'OK', 'EXPIRED', 'DEACTIVATED')
        AssertStateTransition('gsv_1', dlt, 'STOPPED', 'FAILED')

        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'FAILED'], timeout_seconds=1)

    @pytest.mark.usefixtures('restart_ted')
    def test_global_deactivated_failed(self, restart_phm, get_ted_facade, get_dlt):
        """Test for state transition from deactivated to failed in global supervision.

        .. test_spec:: test_global_deactivated_failed
            :id: TS_BINARY_GLOBAL_DEACTIVATED_FAILED
            :status: accepted
            :tests:
                SWS_PHM_00237,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Global Supervision switches from DEACTIVATED to FAILED when at least one Local Supervision is FAILED and
            none is EXPIRED**

            **Test Steps**
                1. Start/Restart PHM daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    * Start process PHMTEST_0_PROCESS which is configured with 2 supervised entities
                    * Report wrong number of checkpoints to move alive supervision of first supervised entity to FAILED

                **Expected Result:**
                    * Alive Supervision for the first supervised entity is moved to FAILED, thus moving its Local \
                        Supervision to FAILED
                    * Global Supervision gsv_1 switches to FAILED (Local Supervision of the second supervised entity stays \
                        OK)

        """
        # 1
        startup_messages, _ = restart_phm

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Implementation guarantees that supervisions are constructed with DEACTIVATED state
        assert check_dlt_messages(startup_messages, ['Successfully created', 'gsv_1'])

        # 1. LocalSupProc0Prot0: DEACTIVATED, LocalSupProc0Prot1: DEACTIVATED, LocalSupProc1Prot0: DEACTIVATED
        ted.setup( [
            # 2. LocalSupProc0Prot0: OK, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: OK
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            Delay(5),
            # 3. LocalSupProc0Prot0: FAILED, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: OK
            #   Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(105),
            # 4. LocalSupProc0Prot0: DEACTIVATED, LocalSupProc0Prot1: DEACTIVATED, LocalSupProc1Prot0: DEACTIVATED
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'FAILED', 'DEACTIVATED')
        AssertStateTransition(LocalSupervisionProc0Prot1, dlt, 'OK', 'DEACTIVATED')
        AssertStateTransition(LocalSupervisionProc1Prot0, dlt, 'OK', 'DEACTIVATED')
        # DEACTIVATED -> FAILED is not possible.
        AssertStateTransition('gsv_1', dlt, 'OK', 'FAILED')

        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['gsv_1', 'EXPIRED'], timeout_seconds=1)

    @pytest.mark.usefixtures('restart_ted')
    def test_global_deactivated_ok(self, restart_phm, get_ted_facade, get_dlt):
        """Test for state transition from deactivated to ok in global supervision.

        .. test_spec:: test_global_deactivated_ok
            :id: TS_BINARY_GLOBAL_DEACTIVATED_OK
            :status: accepted
            :tests:
                SWS_PHM_00220,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Global Supervision switches from DEACTIVATED to OK when at least one Local Supervision is OK, others are
            DEACTIVATED**

            Note: Negative test cases where Local1 is DEACTIVATED and Local2 is FAILED or EXPIRED cannot be tested, since
            Global Supervision will always go through OK state as intermediary while Local2 will go through OK state.

            **Test Steps**
                1. Start/Restart PHM daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    * Start process PHMTEST_0_PROCESS
                    * Do not start PHMTEST_1_PROCESS

                **Expected Result:**
                    * Local supervision of PHMTEST_0_PROCESS moves to OK state
                    * Local supervision of PHMTEST_1_PROCESS stays in DEACTIVATED state
                    * Global Supervision gsv_1 which is mapped to both processes, moves from DEACTIVATED \
                        to OK once PHMTEST_0_PROCESS is started

        """
        # 1
        startup_messages, _ = restart_phm

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Implementation guarantees that supervisions are constructed with DEACTIVATED state
        assert check_dlt_messages(startup_messages, ['Successfully created', 'gsv_1'])

        # 1. LocalSupProc0Prot0: DEACTIVATED, LocalSupProc0Prot1: DEACTIVATED, LocalSupProc1Prot0: DEACTIVATED
        ted.setup( [
            # 2. LocalSupProc0Prot0: OK, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: DEACTIVATED
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE), Delay(5),
            # 3. LocalSupProc0Prot0: OK, LocalSupProc0Prot1: OK, LocalSupProc1Prot0: DEACTIVATED
            #   Correct asv_prc0_prt0_201, asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=4),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(105),
            # 4. LocalSupProc0Prot0: DEACTIVATED, LocalSupProc0Prot1: DEACTIVATED, LocalSupProc1Prot0: DEACTIVATED
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'DEACTIVATED')
        AssertStateTransition(LocalSupervisionProc0Prot1, dlt, 'OK', 'DEACTIVATED')
        assert wait_for_matches(dlt, ['gsv_1', 'OK'])

        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['gsv_1', 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['gsv_1', 'EXPIRED'], timeout_seconds=1)

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_global_multiple_global_supervisions(self, get_ted_facade, get_dlt):
        """Test for multiple global supervision.

        .. test_spec:: test_global_multiple_global_supervisions
            :id: TS_BINARY_GLOBAL_MULTIPLE_GLOBAL_SUPERVISIONS
            :status: accepted
            :tests:
                SWS_PHM_00100,
                SWS_PHM_00219,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **The state of each configured Global Supervision is updated**

            **Test Steps**
                1. Start/Restart PHM daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    - Setup: Global Supervision gsv_2 is configured for PHMTEST_0_PROCESS (Proc0Prot0) and \
                        PHMTEST_1_PROCESS (Proc1Prot0). Global Supervision gsv_4 is configured for PHMTEST_0_PROCESS \
                        (Proc0Prot1)
                    - Start process PHMTEST_0_PROCESS
                    - Report erroneous checkpoints to move gsv_2 to EXPIRED and STOPPED
                    - Terminate the process PHMTEST_0_PROCESS
                    - Start process PHMTEST_0_PROCESS
                    - Report erroneous checkpoints to move gsv_4 to EXPIRED and STOPPED
                    - Terminate the process PHMTEST_0_PROCESS

                **Expected Result:**
                    - gsv_2 moves to OK, EXPIRED, STOPPED and gsv_4 stays at DEACTIVATED
                    - gsv_4 moves to OK, EXPIRED, STOPPED and gsv_2 stays at DEACTIVATED

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # 1. LocalSupervisionProc0Prot0: DEACTIVATED, LocalSupervisionProc0Prot1: DEACTIVATED, LocalSupervisionProc1Prot0: DEACTIVATED
        ted.setup( [
            # 2. LocalSupervisionProc0Prot0: OK, LocalSupervisionProc0Prot1: OK, LocalSupervisionProc1Prot0: DEACTIVATED
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON6_MODEA_FGSTATE),
            Delay(5),
            # 3. LocalSupervisionProc0Prot0: EXPIRED, LocalSupervisionProc0Prot1: OK, LocalSupervisionProc1Prot0: DEACTIVATED
            #   Expired logsv_prc0_prt0_501_502
            CheckpointReport(CheckpointId=502),
            Delay(205),
            # 4. LocalSupervisionProc0Prot0: DEACTIVATED, LocalSupervisionProc0Prot1: DEACTIVATED, LocalSupervisionProc1Prot0: DEACTIVATED
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON6_MODEA_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'EXPIRED')
        AssertStateTransition('gsv_2', dlt, 'OK', 'EXPIRED', 'STOPPED')

        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'EXPIRED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'OK'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['gsv_4', 'OK'], timeout_seconds=1)

        # 1. LocalSupervisionProc0Prot0: DEACTIVATED, LocalSupervisionProc0Prot1: DEACTIVATED, LocalSupervisionProc1Prot0: DEACTIVATED
        ted.setup( [
            # 2. LocalSupervisionProc0Prot0: OK, LocalSupervisionProc0Prot1: OK, LocalSupervisionProc1Prot0: DEACTIVATED
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON8_FGSTATE),
            Delay(5),
            # 3. LocalSupervisionProc0Prot0: OK, LocalSupervisionProc0Prot1: EXPIRED, LocalSupervisionProc1Prot0: DEACTIVATED
            #   Expired asv_prc0_prt1_203
            Delay(205),
            # 4. LocalSupervisionProc0Prot0: DEACTIVATED, LocalSupervisionProc0Prot1: DEACTIVATED, LocalSupervisionProc1Prot0: DEACTIVATED
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON8_FGSTATE),
        ])
        dlt.clear_list()
        ted.start_flow()

        # Expected Result:
        AssertStateTransition(LocalSupervisionProc0Prot1, dlt, 'OK', 'EXPIRED')
        AssertStateTransition('gsv_4', dlt, 'OK', 'EXPIRED', 'STOPPED')

        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'EXPIRED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'OK'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['gsv_2', 'OK'], timeout_seconds=1)

    @pytest.mark.usefixtures('restart_ted')
    @pytest.mark.parametrize('restart_phm',
                            [PhmParams(cycle_time=2000,
                                        config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_2000ms_small_global_buffer')
                                        .to_param()], indirect=True)
    def test_global_buffer_size_usage(self, restart_phm, get_ted_facade, get_dlt):
        """Test for global supervision's history buffer.

        .. test_spec:: test_global_buffer_size_usage
            :id: TS_BINARY_GLOBAL_BUFFER_SIZE_USAGE
            :status: accepted
            :tests:
                SWS_SAF_PHM_CONFIGURABLE_GLOBAL_SUPERVISION_BUFFER_00031,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Global supervision is initialized with the buffer size that is specified in machine configuration**

            **Configuration:**

                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_2000ms_small_global_buffer
                    :end-before: end_machine_2000ms_small_global_buffer

            **Test Steps**
                Setup:
                    Global Supervision gsv_1 aggregates the status of LocalSupervisionProc0Prot0,
                    LocalSupervisionProc0Prot1 and LocalSupervisionProc1Prot0

                1. Start/Restart PHM daemon and tester daemon
                    - Machine configuration with global supervision buffer size is loaded
                2. Get TED interface
                3. Setup and trigger event flow:
                    * Restart the process1 several times to generate state changes of associated Local supervision from \
                        OK->DEACTIVATED and changes in process states (which are stored as well in global history buffer), \
                        staying below the configured buffer size
                    * Restart the process1 several times to generate state changes of associated Local supervision from \
                        OK->DEACTIVATED and changes in process states (which are stored as well in global history buffer), \
                        staying equal to the configured buffer size
                    * Restart the process1 again several times, now causing more local supervision state changes and \
                        process updates than the configured global supervision buffer can hold

                **Expected Result:**
                    - Machine configuration is loaded with expected global buffer size
                    - Initially, global supervision is in OK state
                    - No buffer overflow occurs as long as buffer size is not exceeded
                    - global supervision moves to expired after history buffer overflow when buffer size is exceeded

        """
        restart_messages, _ = restart_phm
        buffer_size = 20

        # Global buffer stores local supervision's state changes and process state changes
        local_updates_per_process_run = 2.0 # Move to OK + Move to DEACTIVATED (only LocalSupervisionProc1Prot0 here)
        process_updates_per_process_run = 2.0 # One update for each process state init/running stored in global history buffer

        # This is banker's rounding. (round half to even)
        max_process_runs = round(buffer_size / (process_updates_per_process_run + local_updates_per_process_run))

        # 1
        assert check_dlt_messages(restart_messages, ['Global Supervision buffer size', str(buffer_size)])

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # 3.1. Verify that no overflow occurs when events < buffer size
        Process1Restart((max_process_runs - 1), dlt, ted)

        assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'OK'])
        assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'DEACTIVATED'])
        assert not wait_for_matches(dlt, ['gsv_1', 'STOPPED', 'history buffer overflow'], timeout_seconds=1)

        # We need to make sure the restart of processes does not spread across two daemon cycles
        WaitForNextPhmCycle(dlt, ted)

        # 3.2. Verify that no overflow occurs when events == buffer size
        Process1Restart(max_process_runs, dlt, ted)

        assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'OK'])
        assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'DEACTIVATED'])
        assert not wait_for_matches(dlt, ['gsv_1', 'STOPPED', 'history buffer overflow'], timeout_seconds=1)

        # We need to make sure the restart of processes does not spread across two daemon cycles
        WaitForNextPhmCycle(dlt, ted)

        # 3.3. Verify that overflow occurs, when events > buffer size
        Process1Restart((max_process_runs + 1), dlt, ted)

        assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'OK'])
        assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'DEACTIVATED'])
        assert wait_for_matches(dlt, ['gsv_1', 'STOPPED', 'history buffer overflow'])


    def get_start_all_processes(self):
        """Return process states to startup processes 0, 1 and 2."""
        return [ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON10_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON10_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_2_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON10_FGSTATE)]

    def get_shutdown_all_processes(self):
        """Return process states to shutdown processes 0, 1 and 2."""
        return [ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON10_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON10_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_2_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON10_FGSTATE)]

    @pytest.mark.usefixtures('restart_phm')
    def test_global_multi_process_context(self, restart_ted, get_ted_facade, restart_second_ted, get_second_ted_facade, restart_third_ted, get_third_ted_facade, get_dlt):
        """Test for global supervision with multiple processes.

        .. test_spec:: test_global_multi_process_context
            :id: TS_BINARY_GLOBAL_MULTI_PROCESS_CONTEXT
            :status: accepted
            :tests:
                TPS_MANI_03512,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Global supervision can be configured with elementary supervisions from multiple processes**

            **Test Steps**
                Setup:
                    Global Supervision gsv_6_multi_process consists of alive, deadline, logical supervisions in three different processes (process0, process1, process2)

                1. Start/Restart PHM daemon
                2. Start processes process0, process1, process2 (sending init/running process states to phm)
                3. All three processes report checkpoints in parallel:
                    * process0 reports checkpoints to satisfy alive supervision
                    * process1 reports source/target checkpoints to satisfy deadline supervision
                    * process2 reports initial/final checkpoints to satisfy logical supervision
                4. Terminate processes process0, process1, process2 (sending terminating/terminated process states to phm)

                **Expected Result:**
                    - Global supervision gsv_6_multi_process moves to OK
                    - Global supervision gsv_6_multi_process does not move to FAILED or EXPIRED or STOPPED

        """
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Process 0
        ted1_cfg_name, _ = restart_ted
        assert 'process_0' in ted1_cfg_name
        ted1 = get_ted_facade
        ted1_events = []
        ted1_events.extend(self.get_start_all_processes())
        ted1_events.extend(get_cp_process0_success())
        ted1_events.extend(self.get_shutdown_all_processes())
        ted1.setup(ted1_events)

        # Process 1
        ted2_cfg_name, _ = restart_second_ted
        assert 'process_1' in ted2_cfg_name
        ted2 = get_second_ted_facade
        ted2.setup(get_cp_process1_success())

        # Process 2
        ted3_cfg_name, _ = restart_third_ted
        assert 'process_2' in ted3_cfg_name
        ted3 = get_third_ted_facade
        ted3.setup(get_cp_process2_success())

        ted1.start_flow()
        ted2.start_flow()
        ted3.start_flow()

        assert wait_for_matches(dlt, ['gsv_6_multi_process', 'OK'])
        assert not wait_for_matches(dlt, ['gsv_6_multi_process', 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['gsv_6_multi_process', 'EXPIRED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['gsv_6_multi_process', 'STOPPED'], timeout_seconds=1)

    @pytest.mark.usefixtures('restart_phm')
    @pytest.mark.parametrize(('checkpoints_prc0','checkpoints_prc1','checkpoints_prc2','failed_supervision'),
                            [(get_cp_process0_failure(), get_cp_process1_success(), get_cp_process2_success(), 'asv_gsv6_prc0_prt0_201'),
                            (get_cp_process0_success(), get_cp_process1_failure(), get_cp_process2_success(), 'dsv_gsv6_prc1_prt0_301_302'),
                            (get_cp_process0_success(), get_cp_process1_success(), get_cp_process2_failure(), 'logsv_gsv6_prc2_prt0_521_522')])
    def test_global_multi_process_context_failure(self, checkpoints_prc0, checkpoints_prc1, checkpoints_prc2, failed_supervision,restart_ted, get_ted_facade, restart_second_ted, get_second_ted_facade, restart_third_ted, get_third_ted_facade, get_dlt):
        """Negative test for global supervision with multiple processes.

        .. test_spec:: test_global_multi_process_context_failure
            :id: TS_BINARY_GLOBAL_MULTI_PROCESS_CONTEXT_FAILURE
            :status: accepted
            :tests:
                TPS_MANI_03512,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Global supervision configured with elementary supervisions from multiple processes fails when supervisions from one process fails**

            **Test Steps**
                Setup:
                    Global Supervision gsv_6_multi_process consists of alive, deadline, logical supervisions in three different processes (process0, process1, process2)

                1. Start/Restart PHM daemon
                2. Start processes process0, process1, process2 (sending init/running process states to phm)
                3. All three processes report checkpoints in parallel:
                    * process0 reports checkpoints to satisfy alive supervision
                    * process1 reports source/target checkpoints to satisfy deadline supervision
                    * process2 reports initial/final checkpoints to satisfy logical supervision
                4. Terminate processes process0, process1, process2 (sending terminating/terminated process states to phm)

                Failure Injection:
                    * For test run 1: Make alive supervision asv_gsv6_prc0_prt0_201 of process0 fail
                    * For test run 2: Make deadline supervision dsv_gsv6_prc1_prt0_301_302 of process1 fail
                    * For test run 3: Make logical supervision logsv_gsv6_prc2_prt0_521_522 of process2 fail

                **Expected Result:**
                    - Global supervision gsv_6_multi_process moves to OK
                    - Based on the test run, one of the elementary supervisions moves to EXPIRED
                    - Global supervision gsv_6_multi_process moves to EXPIRED

        """
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Process 0
        ted1_cfg_name, _ = restart_ted
        assert 'process_0' in ted1_cfg_name
        ted1 = get_ted_facade
        ted1_events = []
        ted1_events.extend(self.get_start_all_processes())
        ted1_events.extend(checkpoints_prc0)
        ted1_events.extend(self.get_shutdown_all_processes())
        ted1.setup(ted1_events)

        # Process 1
        ted2_cfg_name, _ = restart_second_ted
        assert 'process_1' in ted2_cfg_name
        ted2 = get_second_ted_facade
        ted2.setup(checkpoints_prc1)

        # Process 2
        ted3_cfg_name, _ = restart_third_ted
        assert 'process_2' in ted3_cfg_name
        ted3 = get_third_ted_facade
        ted3.setup(checkpoints_prc2)

        ted1.start_flow()
        ted2.start_flow()
        ted3.start_flow()

        assert wait_for_matches(dlt, ['gsv_6_multi_process', 'OK'])
        assert wait_for_matches(dlt, [failed_supervision, 'EXPIRED'])
        assert wait_for_matches(dlt, ['gsv_6_multi_process', 'EXPIRED'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_global_process_crash_heal(self, get_ted_facade, get_dlt):
        """Test for crashing and healing of process in global supervision.

        .. test_spec:: test_global_process_crash_heal
            :id: TS_BINARY_GLOBAL_PROCESS_CRASH_HEAL
            :status: accepted
            :tests:
                SWS_PHM_00100,
                SWS_PHM_00222,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Global Supervision continues to supervise after process crash and is healed after process recover**

            **Test Steps**
                Setup:
                    Global Supervision gsv_4 consists of alive, deadline, logical supervisions in one process (process0)

                1. Start/Restart PHM daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    - PHMTEST_0_PROCESS starts in FG0_MON8_FGSTATE with several configured supervisions
                    - Checkpoints for asv_prc0_prt1_203 are reported to satisfy gsv_4
                    - PHMTEST_0_PROCESS crashes
                    - PHMTEST_0_PROCESS is restarted

                **Expected Result:**
                    - Global Supervision move to OK state after process startup
                    - Alive and Global Supervision continues after process crash
                    - Alive and Global Supervision is healed after process restart

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON8_FGSTATE),
            Delay(5),
            # Trigger OK state for Local Supervision LocalSupervisionProc0Prot1
            #   Correct asv_prc0_prt1_203
            CheckpointReportInLoop(CheckpointId=203,times=4,instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER),
            Delay(90),
            # Crash at the end of reference cycle
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATED], fgStatePath=FG0_MON8_FGSTATE),
            # Switch to failed at end of next reference cycle
            Delay(110),
            # Switch to expired
            Delay(110),
            # GSV switches to stopped
            Delay(110),
            # Recover from crash
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON8_FGSTATE),
            Delay(5),
        ])
        ted.start_flow()

        # Proof that process is crashing (no terminating)
        assert not wait_for_matches(dlt, [LOG_PROC_TERMINATING], timeout_seconds=2)


        flag_found, time_proc_terminated = wait_for_matches_timestamps(dlt, [LOG_PROC_TERMINATED])
        assert flag_found
        flag_found, time_proc_running = wait_for_matches_timestamps(dlt, [LOG_PROC_RUNNING], count=2, count_behavior=CountBehavior.EXACT)
        assert flag_found
        flag_found, time_asv_ok = wait_for_matches_timestamps(dlt, ['asv_prc0_prt1_203 ', ' OK'], count=2, count_behavior=CountBehavior.EXACT)
        assert flag_found
        flag_found, time_gsv_ok = wait_for_matches_timestamps(dlt, ['gsv_4 ', ' OK'], count=2, count_behavior=CountBehavior.EXACT)
        assert flag_found
        flag_found, time_asv_failed = wait_for_matches_timestamps(dlt, ['asv_prc0_prt1_203 ', ' FAILED'])
        assert flag_found
        flag_found, time_asv_expired = wait_for_matches_timestamps(dlt, ['asv_prc0_prt1_203 ', ' EXPIRED'])
        assert flag_found
        flag_found, time_gsv_expired = wait_for_matches_timestamps(dlt, ['gsv_4 ', ' EXPIRED'])
        assert flag_found
        flag_found, time_gsv_stopped = wait_for_matches_timestamps(dlt, ['gsv_4 ', ' STOPPED'])
        assert flag_found

        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'OK'], count=2, count_behavior=CountBehavior.EXACT)

        # Prove continuation of supervision after process crash
        # ASV is set to failed after process crash
        assert (time_proc_terminated < time_asv_failed)
        assert (time_asv_failed < time_asv_expired)
        # GSV is set to expired and afterwards to stop after process crash
        assert (time_asv_expired <= time_gsv_expired)
        assert (time_gsv_expired < time_gsv_stopped)
        assert (time_gsv_stopped[0] < time_proc_running[1])
        # ASV and GSV are set to OK after process restart
        assert (time_proc_running[1] <= time_asv_ok[1])
        assert (time_asv_ok[1] <= time_gsv_ok[1])



