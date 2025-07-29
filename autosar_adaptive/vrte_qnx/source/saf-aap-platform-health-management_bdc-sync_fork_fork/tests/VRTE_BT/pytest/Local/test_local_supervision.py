# =================================================================================
#  C O P Y R I G H T
# ---------------------------------------------------------------------------------
#  copyright (c) 2023-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =================================================================================
"""Test for local supervision.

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
from typing import Optional

import pytatoo
import pytest
from conftest import PhmParams

from tools.check_dlt.check_dlt import (
    check_dlt_messages,
    check_dlt_messages_timestamps,
    wait_for_matches,
    wait_for_matches_timestamps,
)
from tools.ted_facade.ted_facade import (
    PHMTEST0_PROTOTYPE0_SPECIFIER,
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
    FG0_MON1_MODEA_FGSTATE,
    FG0_MON6_MODEA_FGSTATE,
    FG0_MON7_MODEA_FGSTATE,
    FG0_MON9_CFG1_FGSTATE,
    LOG_PROC_INITIALIZING,
    LOG_PROC_RUNNING,
    LOG_PROC_STARTING,
    LOG_PROC_TERMINATED,
    LOG_PROC_TERMINATING,
    PHMTEST_0_PROCESS,
    PHMTEST_1_PROCESS,
    PROC_INITIALIZING,
    PROC_RUNNING,
    PROC_STARTING,
    PROC_TERMINATED,
    PROC_TERMINATING,
    UNUSED_FG_STATE,
)

LocalSupervisionProc0Prot0='LocalSupervision_of_phm_librb_phmtest_process_0_e6676fb75ebf295d'
LocalSupervisionProc1Prot0='LocalSupervision_of_phm_librb_phmtest_process_1_e6676fb75ebf295d'
LocalSupervisionProc0Prot1='LocalSupervision_of_phm_librb_phmtest_process_0_2c9c743f39b3c78'
LocalSupervisionProc0Prot2='LocalSupervision_of_phm_librb_phmtest_process_0_a47395103fdd9484'
LocalSupervisionExm='LocalSupervision_of_phm_exm_fake_process_8698512125992fe1'


class TestLocalSupervision:
    """Test specification for local supervision.

    .. test_spec:: TestLocalSupervision
        :id: TS_BINARY_QUAL_LOCAL_SUPERVISION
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

        Boundaries for the local supervision are covered exhaustively on unit/component test level (refer to :need:`TS_UT_SUPERVISION-LOCAL` and :need:`TS_CT_FACTORY`).

        +------------------------+------------------------------------------------------------+-------------------------------------------------------------------------------+
        | Feature                | Classes/Partitions/Faults                                  | Test                                                                          |
        +========================+============================================================+===============================================================================+
        | Successful evaluation, | evaluation: [success], result: [ok],                       | :any:`test_local_alive_failed_ok`,                                            |
        | Positive supervision   | buffer_condition: [events < buffer_size]                   | :any:`test_local_buffer_size_usage`                                           |
        | result                 +------------------------------------------------------------+-------------------------------------------------------------------------------+
        |                        | evaluation: [success], result: [ok],                       | :any:`test_local_buffer_size_usage`                                           |
        |                        | buffer_condition: [events == buffer_size]                  |                                                                               |
        +------------------------+------------------------------------------------------------+-------------------------------------------------------------------------------+
        | Successful evaluation, | evaluation: [success], result: [failed],                   | :any:`test_local_alive_ok_to_failed_to_expired`                               |
        | Negative supervision   | negative_supervisions: single[alive]                       |                                                                               |
        | result                 +------------------------------------------------------------+-------------------------------------------------------------------------------+
        |                        | evaluation: [success], result: [expired],                  | :any:`test_local_deadline_ok_to_expired`,                                     |
        |                        | negative_supervisions: single[alive,deadline,logical]      | :any:`test_local_alive_ok_to_failed_to_expired`,                              |
        |                        |                                                            | :any:`test_local_logical_ok_to_expired`                                       |
        |                        +------------------------------------------------------------+-------------------------------------------------------------------------------+
        |                        | evaluation: [success], result: [expired],                  | :any:`test_local_alive_logical_failed_expired`,                               |
        |                        | negative_supervisions: multiple[(alive,logical),           | :any:`test_local_alive_deadline_failed_expired`                               |
        |                        | (alive,deadline)], expiring_cycle: [different_cycles]      |                                                                               |
        |                        +------------------------------------------------------------+-------------------------------------------------------------------------------+
        |                        | evaluation: [success], result: [expired],                  | :any:`test_local_alive_logical_same_cycle_ok_expired`,                        |
        |                        | negative_supervisions: multiple[(alive,logical),           | :any:`test_local_alive_deadline_same_cycle_ok_expired`                        |
        |                        | (alive,deadline)], expiring_cycle: [same_cycle]            |                                                                               |
        +------------------------+------------------------------------------------------------+-------------------------------------------------------------------------------+
        | Successful evaluation, | evaluation: [success], result: [deactivated]               | :any:`test_local_ok_deactivated`,                                             |
        | Disabled supervision   |                                                            | :any:`test_local_failed_deactivated`,                                         |
        |                        |                                                            | :any:`test_local_expired_deactivated`,                                        |
        |                        |                                                            | :any:`test_local_deactivated_deactivated`                                     |
        +------------------------+------------------------------------------------------------+-------------------------------------------------------------------------------+
        | Failed evaluation      | evaluation: [failed], result: [expired],                   | :any:`test_local_buffer_size_usage`                                           |
        |                        | buffer_condition: [events > buffer_size]                   |                                                                               |
        +------------------------+------------------------------------------------------------+-------------------------------------------------------------------------------+
        | Tracking each          | process: single[process0],                                 | :any:`test_local_tracking_each_supervised_entity_instance_single_process`     |
        | supervised entity      | prototype: [prot0,prot1,prot2]                             |                                                                               |
        |                        +------------------------------------------------------------+-------------------------------------------------------------------------------+
        |                        | process: multiple[process0, process1],                     | :any:`test_local_tracking_each_supervised_entity_instance_multiple_processes` |
        |                        | prototype: [prot0]                                         |                                                                               |
        +------------------------+------------------------------------------------------------+-------------------------------------------------------------------------------+

        +------------------------+-----------------------------------------------------------------------+
        | Feature                | Requirement                                                           |
        +========================+=======================================================================+
        | Successful evaluation, | :need:`SWS_PHM_00209`, :need:`SWS_PHM_00214`                          |
        | Positive supervision   |                                                                       |
        | result                 |                                                                       |
        +------------------------+-----------------------------------------------------------------------+
        | Successful evaluation, | :need:`SWS_PHM_00206`, :need:`SWS_PHM_00207`, :need:`SWS_PHM_00210`   |
        | Negative supervision   |                                                                       |
        | result                 |                                                                       |
        +------------------------+-----------------------------------------------------------------------+
        | Successful evaluation, | :need:`SWS_PHM_00204`, :need:`SWS_PHM_00211`, :need:`SWS_PHM_00212`,  |
        | Disabled supervision   | :need:`SWS_PHM_00215`,                                                |
        |                        | :need:`SWS_SAF_PHM_SUPERVISION_OF_NON_SELF_TERMINATING_PROCESS_00039` |
        +------------------------+-----------------------------------------------------------------------+
        | Failed evaluation      | :need:`SWS_SAF_PHM_CONFIGURABLE_LOCAL_SUPERVISION_BUFFER_00030`       |
        +------------------------+-----------------------------------------------------------------------+
        | Tracking each          | :need:`SWS_PHM_00201`                                                 |
        | supervised entity      |                                                                       |
        +------------------------+-----------------------------------------------------------------------+

    """

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_local_deadline_ok_to_expired(self, get_ted_facade, get_dlt):
        """Test for state transition from ok to expired in local supervision with deadline supervision.

        .. test_spec:: test_local_deadline_ok_to_expired
            :id: TS_BINARY_LOCAL-DEADLINE-OK-TO-EXPIRED
            :status: accepted
            :tests:
                SWS_PHM_00206,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Local Supervision switches from OK->EXPIRED, when deadline supervision switches from OK->EXPIRED.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_301_302
                    :end-before: end_dsv_prc0_prt0_301_302

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON7_MODEA_FGSTATE in which dsv_prc0_prt0_301_302 is active
                    - All supervisions under local supervision LocalSupervisionProc0Prot0 are correct.
                    - Deadline Supervision dsv_prc0_prt0_301_302 under local supervision LocalSupervisionProc0Prot0 is \
                        incorrect. All other supervisions in that local supervision are correct.

                **Expected Result:**
                    - Local supervision LocalSupervisionProc0Prot0 is OK.
                    - Local supervision LocalSupervisionProc0Prot0 is EXPIRED.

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
            # Failed dsv_prc0_prt0_301_302
            CheckpointReport(CheckpointId=301), Delay(110),
            CheckpointReport(CheckpointId=302), Delay(195),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON7_MODEA_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'EXPIRED')
        AssertStateTransition('dsv_prc0_prt0_301_302', dlt, 'OK', 'EXPIRED')

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_local_alive_ok_to_failed_to_expired(self, get_ted_facade, get_dlt):
        """Test for state transition from ok -> failed -> expired in local supervision with alive supervision.

        .. test_spec:: test_local_alive_ok_to_failed_to_expired
            :id: TS_BINARY_LOCAL-ALIVE-OK-TO-FAILED-TO-EXPIRED
            :status: accepted
            :tests:
                SWS_PHM_00206,
                SWS_PHM_00207,
                SWS_PHM_00210,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Local Supervision switches from OK->FAILED->EXPIRED, when alive supervision transitions
            from OK->FAILED->EXPIRED.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE in which asv_prc0_prt0_201 is active
                    - All supervisions under local supervision LocalSupervisionProc0Prot0 are correct.
                    - Alive Supervision asv_prc0_prt0_201 under local supervision LocalSupervisionProc0Prot0 is incorrect \
                        (for 3 cycles - 900 ms). All other supervisions in that local supervision are correct.

                **Expected Result:**
                    - Local supervision LocalSupervisionProc0Prot0 is OK.
                    - Local supervision LocalSupervisionProc0Prot0 is FAILED.
                    - Local supervision LocalSupervisionProc0Prot0 is EXPIRED.

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            # Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Expired asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(105),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'FAILED', 'EXPIRED')
        AssertStateTransition('asv_prc0_prt0_201', dlt, 'OK', 'FAILED', 'EXPIRED')

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_local_logical_ok_to_expired(self, get_ted_facade, get_dlt):
        """Test for state transition from ok to expired in local supervision with logical supervision.

        .. test_spec:: test_local_logical_ok_to_expired
            :id: TS_BINARY_LOCAL-LOGICAL-OK-TO-EXPIRED
            :status: accepted
            :tests:
                SWS_PHM_00206,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Local Supervision switches from OK->EXPIRED, when logical supervision switches from OK->EXPIRED.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_501_502
                    :end-before: end_logsv_prc0_prt0_501_502

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON6_MODEA_FGSTATE in which logsv_prc0_prt0_501_502 is active
                    - All supervisions under local supervision LocalSupervisionProc0Prot0 are correct.
                    - Logical Supervision logsv_prc0_prt0_501_502 under local supervision LocalSupervisionProc0Prot0 is \
                        incorrect due to invalid checkpoint transition. All other supervisions in that local supervision \
                        LocalSupervisionProc0Prot0 are correct.

                **Expected Result:**
                    - Local supervision LocalSupervisionProc0Prot0 is OK.
                    - Local supervision LocalSupervisionProc0Prot0 is EXPIRED.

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
            # Correct logsv_prc0_prt0_501_502
            CheckpointReport(CheckpointId=501), Delay(10),
            CheckpointReport(CheckpointId=502), Delay(290),
            # Failed logsv_prc0_prt0_501_502
            CheckpointReport(CheckpointId=501), Delay(10),
            CheckpointReport(CheckpointId=501), Delay(295),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON6_MODEA_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'EXPIRED')
        AssertStateTransition('logsv_prc0_prt0_501_502', dlt, 'OK', 'EXPIRED')

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_local_alive_failed_ok(self, get_ted_facade, get_dlt):
        """Test for state transition from failed to ok in local supervision with alive supervision.

        .. test_spec:: test_local_alive_failed_ok
            :id: TS_BINARY_LOCAL-ALIVE-FAILED-TO-OK
            :status: accepted
            :tests:
                SWS_PHM_00209,
                SWS_PHM_00207,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Local Supervision switches from OK->FAILED->OK, when alive supervision switches from
            OK->FAILED->OK.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE in which asv_prc0_prt0_201 is active
                    - All supervisions under local supervision LocalSupervisionProc0Prot0 are correct.
                    - Alive Supervision asv_prc0_prt0_201 under local supervision LocalSupervisionProc0Prot0 is incorrect \
                        for 2 cycles. All other supervisions in that local supervision are correct.

                **Expected Result:**
                    - Local supervision LocalSupervisionProc0Prot0 is OK.
                    - Local supervision LocalSupervisionProc0Prot0 is FAILED.
                    - Local supervision LocalSupervisionProc0Prot0 is OK.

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
            # Correct asv_prc0_prt0_201, asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=4),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Correct asv_prc0_prt0_201, asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=4),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Correct asv_prc0_prt0_201, asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=4),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Correct asv_prc0_prt0_201, asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=4),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(105),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'FAILED', 'OK')
        AssertStateTransition('asv_prc0_prt0_201', dlt, 'OK', 'FAILED', 'OK')

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_local_alive_logical_failed_expired(self, get_ted_facade, get_dlt):
        """Test for state transition from failed to expired in local supervision with alive and logical supervisions.

        .. test_spec:: test_local_alive_logical_failed_expired
            :id: TS_BINARY_LOCAL-ALIVE-LOGICAL-FAILED-EXPIRED
            :status: accepted
            :tests:
                SWS_PHM_00207,
                SWS_PHM_00209,
                SWS_PHM_00210,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Local Supervision switches from OK->FAILED->EXPIRED, when alive supervision switches from
            OK->FAILED and logical supervision switches from OK->EXPIRED.**

            **Configuration:**

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_511_517
                    :end-before: end_logsv_prc0_prt0_511_517

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE in which asv_prc0_prt0_201 and \
                        logsv_prc0_prt0_511_517 are active
                    - All supervisions under local supervision LocalSupervisionProc0Prot0 are correct.
                    - Alive Supervision asv_prc0_prt0_201 under local supervision LocalSupervisionProc0Prot0 is incorrect \
                        (for 1 cycle - 100 ms) thus moving the local supervision to FAILED.
                    - Logical Supervision logsv_prc0_prt0_511_517 is incorrect by reporting an invalid checkpoint \
                        transition, thus moving the local supervision from FAILED to EXPIRED.
                    - Alive Supervision asv_prc0_prt0_201 is reported correctly again, but not changing the local \
                        supervision status.

                **Expected Result:**
                    - Local supervision LocalSupervisionProc0Prot0 is OK.
                    - Local supervision LocalSupervisionProc0Prot0 is FAILED.
                    - Local supervision LocalSupervisionProc0Prot0 is EXPIRED.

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
            # Correct asv_prc0_prt0_201, asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=4),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Expired logsv_prc0_prt0_511_517
            CheckpointReport(CheckpointId=511), Delay(10),
            CheckpointReport(CheckpointId=511), Delay(105),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'FAILED', 'EXPIRED')
        AssertStateTransition('asv_prc0_prt0_201', dlt, 'OK', 'FAILED')
        AssertStateTransition('logsv_prc0_prt0_511_517', dlt, 'OK', 'EXPIRED')
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'FAILED', 'due to failed Alive Supervision'])
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'EXPIRED', 'due to expired Logical Supervision'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_local_alive_deadline_failed_expired(self, get_ted_facade, get_dlt):
        """Test for state transition from failed to expired in local supervision with alive and deadline supervisions.

        .. test_spec:: test_local_alive_deadline_failed_expired
            :id: TS_BINARY_LOCAL-ALIVE-DEADLINE-FAILED-EXPIRED
            :status: accepted
            :tests:
                SWS_PHM_00207,
                SWS_PHM_00210,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Local Supervision switches from OK->FAILED->EXPIRED, when alive supervision switches from
            OK->FAILED and deadline supervision switches from OK->EXPIRED.**

            **Configuration:**

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_307_308
                    :end-before: end_dsv_prc0_prt0_307_308

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Load phmtest-lib plugin
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE in which asv_prc0_prt0_201 and dsv_prc0_prt0_307_308 \
                        are active
                    - All supervisions under local supervision LocalSupervisionProc0Prot0 are correct.
                    - Alive Supervision asv_prc0_prt0_201 under local supervision LocalSupervisionProc0Prot0 is incorrect \
                        (for 1 cycle - 100 ms) thus moving the local supervision to FAILED.
                    - Deadline Supervision dsv_prc0_prt0_307_308 is incorrect by reporting two source checkpoints \
                        consecutively, thus moving the local supervision from FAILED to EXPIRED.
                    - Alive Supervision asv_prc0_prt0_201 is reported correctly again, but not changing the local \
                        supervision status.

                **Expected Result:**
                    - Local supervision LocalSupervisionProc0Prot0 is OK.
                    - Local supervision LocalSupervisionProc0Prot0 is FAILED.
                    - Local supervision LocalSupervisionProc0Prot0 is EXPIRED.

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
            # Correct asv_prc0_prt0_201, asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=4),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Expired dsv_prc0_prt0_307_308
            CheckpointReport(CheckpointId=307), Delay(10),
            CheckpointReport(CheckpointId=307), Delay(10),
            # Correct asv_prc0_prt0_201, asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=4),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(280),
            # Correct asv_prc0_prt0_201, asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=4),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(105),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'FAILED', 'EXPIRED')
        AssertStateTransition('asv_prc0_prt0_201', dlt, 'OK', 'FAILED')
        AssertStateTransition('dsv_prc0_prt0_307_308', dlt, 'OK', 'EXPIRED')
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'FAILED', 'due to failed Alive Supervision'])
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'EXPIRED', 'due to expired Deadline Supervision'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    @pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=3000).to_param()], indirect=True)
    def test_local_alive_logical_same_cycle_ok_expired(self, get_ted_facade, get_dlt):
        """Test for state transition from ok to expired in local supervision with alive and logical supervisions in same cycle.

        .. test_spec:: test_local_alive_logical_same_cycle_ok_expired
            :id: TS_BINARY_LOCAL-ALIVE-LOGICAL-SAME-CYCLE-OK-EXPIRED
            :status: accepted
            :tests:
                SWS_PHM_00206,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Local Supervision switches from OK->EXPIRED, when alive supervision and logical supervision
            fail in the same cycle.**

            **Configuration:**

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_511_517
                    :end-before: end_logsv_prc0_prt0_511_517

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                    - PHM Daemon is started with a large cycle time to ensure that multiple supervisions fail during the \
                        same cycle
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE in which asv_prc0_prt0_201 and \
                        logsv_prc0_prt0_511_517 are active
                    - All supervisions under local supervision LocalSupervisionProc0Prot0 are correct.
                    - Alive Supervision asv_prc0_prt0_201 under local supervision LocalSupervisionProc0Prot0 is incorrect \
                        (for 3 cycles) and logical supervision logsv_prc0_prt0_511_517 fails during third supervision cycle.

                **Expected Result:**
                    - Local supervision LocalSupervisionProc0Prot0 is OK.
                    - Local supervision LocalSupervisionProc0Prot0 is EXPIRED.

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
            # Correct asv_prc0_prt0_201, asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=4),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Expired asv_prc0_prt0_201
            CheckpointReportInLoop(CheckpointId=201,times=1), Delay(10),
            # Expired logsv_prc0_prt0_511_517
            CheckpointReport(CheckpointId=511), Delay(10),
            CheckpointReport(CheckpointId=511), Delay(10),
            # Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(75),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'EXPIRED')
        AssertStateTransition('asv_prc0_prt0_201', dlt, 'OK', 'EXPIRED')
        AssertStateTransition('logsv_prc0_prt0_511_517', dlt, 'OK', 'EXPIRED')
        # Note: Logical supervision detects invalid checkpoint before alive reference cycle. Due to this reason, logical
        # supervision takes local supervision to EXPIRED state.
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'EXPIRED', 'due to expired Logical Supervision'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    @pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=3000).to_param()], indirect=True)
    def test_local_alive_deadline_same_cycle_ok_expired(self, get_ted_facade, get_dlt):
        """Test for state transition from ok to expired in local supervision with alive and deadline supervisions in same cycle.

        .. test_spec:: test_local_alive_deadline_same_cycle_ok_expired
            :id: TS_BINARY_LOCAL-ALIVE-DEADLINE-SAME-CYCLE-OK-EXPIRED
            :status: accepted
            :tests:
                SWS_PHM_00206,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Local Supervision switches from OK->EXPIRED, when alive supervision and deadline supervision
            fail in the same cycle.**

            **Configuration:**

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_307_308
                    :end-before: end_dsv_prc0_prt0_307_308

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                    - PHM Daemon is started with a large cycle time to ensure that multiple supervisions fail during the \
                        same cycle
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE in which asv_prc0_prt0_201 and dsv_prc0_prt0_307_308 \
                        are active
                    - All supervisions under local supervision LocalSupervisionProc0Prot0 are correct.
                    - Alive Supervision asv_prc0_prt0_201 under local supervision LocalSupervisionProc0Prot0 is incorrect \
                        (for 3 cycles) and deadline supervision dsv_prc0_prt0_307_308 fails during third supervision cycle.

                **Expected Result:**
                    - Local supervision LocalSupervisionProc0Prot0 is OK.
                    - Local supervision LocalSupervisionProc0Prot0 is EXPIRED.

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
            # Correct asv_prc0_prt0_201, asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=4),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Expired asv_prc0_prt0_201
            CheckpointReportInLoop(CheckpointId=201,times=1), Delay(10),
            # Expired dsv_prc0_prt0_307_308
            CheckpointReport(CheckpointId=307), Delay(10),
            CheckpointReport(CheckpointId=307), Delay(10),
            # Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(75),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'EXPIRED')
        AssertStateTransition('asv_prc0_prt0_201', dlt, 'OK', 'EXPIRED')
        AssertStateTransition('dsv_prc0_prt0_307_308', dlt, 'OK', 'EXPIRED')
        # Note: Due to debouncing, alive supervision goes to expired after deadline supervision reaches expired state.
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'EXPIRED', 'due to expired Deadline Supervision'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_local_ok_deactivated(self, get_ted_facade, get_dlt):
        """Test for state transition from ok to deactivated in local supervision.

        .. test_spec:: test_local_ok_deactivated
            :id: TS_BINARY_LOCAL-OK-DEACTIVATED
            :status: accepted
            :tests:
                SWS_PHM_00211,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Local Supervision switches from OK->DEACTIVATED, when the process of the Supervised Entity is terminated**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE in which LocalSupervisionProc0Prot0 is active
                    - Report checkpoints for Alive Supervisions from LocalSupervisionProc0Prot0 correctly
                    - Send process update for Process Termination

                **Expected Result:**
                    - Local supervision LocalSupervisionProc0Prot0 is OK.
                    - Local supervision LocalSupervisionProc0Prot0 switches to DEACTIVATED.

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3. Setup and trigger event flow:
        event_flow = []
        # Process Startup
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE))
        event_flow.append(Delay(5))
        # Alive supervision is OK
        #   Correct asv_prc0_prt0_201, asv_prc0_prt0_202
        event_flow.append(CheckpointReportInLoop(CheckpointId=201,times=4))
        event_flow.append(CheckpointReportInLoop(CheckpointId=202,times=4))
        event_flow.append(Delay(105))
        # Process Termination, Alive supervision is DEACTIVATED
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE))

        dlt: pytatoo.dlt.DltReader = get_dlt
        ted.setup(event_flow)
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED])

        # Expected Result:
        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'DEACTIVATED')
        AssertStateTransition('asv_prc0_prt0_201', dlt, 'OK', 'DEACTIVATED')
        assert not wait_for_matches(dlt, ['asv_prc0_prt0_201 ', ' FAILED'], timeout_seconds=2)
        assert not wait_for_matches(dlt, ['asv_prc0_prt0_201 ', ' EXPIRED'], timeout_seconds=2)

    @pytest.mark.usefixtures('restart_ted')
    def test_local_deactivated_ok(self, restart_phm, get_ted_facade, get_dlt):
        """Test for state transition from deactivated to ok in local supervision.

        .. test_spec:: test_local_deactivated_ok
            :id: TS_BINARY_LOCAL-DEACTIVATED-OK
            :status: accepted
            :tests:
                SWS_PHM_00214,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Local Supervision switches from DEACTIVATED->OK**

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is not running, Local Supervision state is DEACTIVATED
                    - Process is started in a FGState with supervision configured

                **Expected Result:**
                    - Local supervision LocalSupervisionProc0Prot0 is DEACTIVATED.
                    - Local supervision LocalSupervisionProc0Prot0 switches to OK.

        """
        # 1
        startup_messages, _ = restart_phm

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        event_flow = []

        dlt: pytatoo.dlt.DltReader = get_dlt

        # Process Startup in FG state without supervision
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=UNUSED_FG_STATE))
        ted.setup(event_flow)
        ted.start_flow()

        # It is ensured by implementation that state is set to DEACTIVATED during construction
        assert check_dlt_messages(startup_messages, ['Successfully created', LocalSupervisionProc0Prot0])
        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'OK'], timeout_seconds=2)

        dlt.clear_list()
        # FG State changes to a state with supervision
        event_flow = []
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=FG0_MON1_MODEA_FGSTATE))
        ted.setup(event_flow)
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'OK'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_local_expired_deactivated(self, get_ted_facade, get_dlt):
        """Test for state transition from expired to deactivated in local supervision.

        .. test_spec:: test_local_expired_deactivated
            :id: TS_BINARY_LOCAL-EXPIRED-DEACTIVATED
            :status: accepted
            :tests:
                SWS_PHM_00204,
                SWS_PHM_00215,
                SWS_SAF_PHM_SUPERVISION_OF_NON_SELF_TERMINATING_PROCESS_00039,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Local Supervision switches from EXPIRED->DEACTIVATED and resets failed alive reference cycle to 0**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface with phmtest and exm plugins
                3. Setup and trigger checkpoint flow:
                    - Start process in mode with supervision
                    - Bring alive supervision to FAILED and EXPIRED (alive supervision asv_prc0_prt0_201 has a tolerance \
                        of 2 failed cycles)
                    - Terminate Process, moving Alive and Local Supervision to DEACTIVATED
                    - Restart Process
                    - Move Alive Supervision to FAILED

                **Expected Result:**
                    - Local supervision LocalSupervisionProc0Prot0 is moved to FAILED and subsequently EXPIRED after \
                        three failed alive reference cycles
                    - Local supervision LocalSupervisionProc0Prot0 switches to DEACTIVATED upon process termination
                    - Local supervision LocalSupervisionProc0Prot0 switches to OK upon process restart
                    - Local supervision LocalSupervisionProc0Prot0 switches to FAILED after one failed alive reference \
                        cycle
                    - Failed supervision cycles for alive supervision start counting again from 1 (so the counter was \
                        reset before)

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_MODEA_FGSTATE),
            Delay(5),
            # Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(100),
            # Expired asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(105),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_MODEA_FGSTATE),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_TERMINATING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'Failed supervision cycles', '2 / 2'])
        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'FAILED','EXPIRED')
        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'EXPIRED', 'DEACTIVATED')
        AssertStateTransition('asv_prc0_prt0_201', dlt, 'OK', 'FAILED','EXPIRED')
        AssertStateTransition('asv_prc0_prt0_201', dlt, 'EXPIRED', 'DEACTIVATED')

        dlt.clear_list()
        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_MODEA_FGSTATE),
            Delay(5),
            # Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(105),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_MODEA_FGSTATE),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'FAILED'])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'Failed supervision cycles', '1 / 2'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_local_failed_deactivated(self, get_ted_facade, get_dlt):
        """Test for state transition from failed to deactivated in local supervision.

        .. test_spec:: test_local_failed_deactivated
            :id: TS_BINARY_LOCAL-FAILED-DEACTIVATED
            :status: accepted
            :tests:
                SWS_PHM_00212,
                SWS_SAF_PHM_SUPERVISION_OF_NON_SELF_TERMINATING_PROCESS_00039,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Local Supervision switches from FAILED->DEACTIVATED and resets failed alive reference cycle to 0**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface with phmtest and exm plugins
                3. Setup and trigger checkpoint flow:
                    - Start process in mode with supervision
                    - Bring alive supervision asv_prc0_prt0_201 to FAILED
                    - Terminate Process, moving alive and local supervision to DEACTIVATED
                    - Restart Process
                    - Move Alive Supervision to FAILED

                **Expected Result:**
                    - Local supervision LocalSupervisionProc0Prot0 is moved to FAILED after one failed alive reference \
                        cycle
                    - Local supervision LocalSupervisionProc0Prot0 switches to DEACTIVATED upon process termination
                    - Local supervision LocalSupervisionProc0Prot0 switches to OK upon process restart
                    - Local supervision LocalSupervisionProc0Prot0 switches to FAILED after one failed alive reference \
                        cycle
                    - Failed supervision cycles for alive supervision start counting again from 1 (so the counter was \
                        reset before)

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_MODEA_FGSTATE),
            Delay(5),
            # Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(105),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_MODEA_FGSTATE),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_TERMINATING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'Failed supervision cycles', '1 / 2'])
        AssertStateTransition(LocalSupervisionProc0Prot0, dlt, 'OK', 'FAILED','DEACTIVATED')
        AssertStateTransition('asv_prc0_prt0_201', dlt, 'OK', 'FAILED','DEACTIVATED')

        dlt.clear_list()
        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_MODEA_FGSTATE),
            Delay(5),
            # Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
            CheckpointReportInLoop(CheckpointId=202,times=4),
            Delay(105),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_MODEA_FGSTATE),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'FAILED'])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'Failed supervision cycles', '1 / 2'])

    @pytest.mark.usefixtures('restart_ted')
    def test_local_deactivated_deactivated(self, restart_phm, get_ted_facade, get_dlt):
        """Test for state transition from deactivated to deactivated in local supervision.

        .. test_spec:: test_local_deactivated_deactivated
            :id: TS_BINARY_LOCAL-DEACTIVATED-DEACTIVATED
            :status: accepted
            :tests:
                SWS_PHM_00204,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Local Supervision stays DEACTIVATED and resets failed alive reference cycle to 0**

            **Configuration:**

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_301_302
                    :end-before: end_dsv_prc0_prt0_301_302

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_501_502
                    :end-before: end_logsv_prc0_prt0_501_502

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface with phmtest and exm plugins
                3. Setup and trigger checkpoint flow:
                    - Machine is in FG0_MON1_INIT_FGSTATE, but process PHMTEST_0_PROCESS is not started (state is TERMINATED)
                    - Process PHMTEST_0_PROCESS starts in a FG state without supervision configured

                **Expected Result:**
                    - Local supervision LocalSupervisionProc0Prot0 starts in DEACTIVATED
                    - Local supervision LocalSupervisionProc0Prot0 stays in DEACTIVATED since process is not started
                    - Local supervision LocalSupervisionProc0Prot0 stays in DEACTIVATED when process is started in FG \
                        state without configured supervision
                    - Same expectation applies to the individual supervisions Alive asv_prc0_prt0_201, Deadline \
                        dsv_prc0_prt0_301_302, Logical logsv_prc0_prt0_501_502

        """
        # 1
        restart_messages, _ = restart_phm

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
            Delay(100),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=UNUSED_FG_STATE),
        ])
        ted.start_flow()

        # Verify that local supervision starts and stays DEACTIVATED, as well as configured alive, deadline and logical
        # supervision. It is ensured by the implementation that upon construction the supervision is set to DEACTIVATED.
        assert check_dlt_messages(restart_messages, ['Successfully created', LocalSupervisionProc0Prot0])
        assert check_dlt_messages(restart_messages, ['Successfully created', 'asv_prc0_prt0_201'])
        assert check_dlt_messages(restart_messages, ['Successfully created', 'dsv_prc0_prt0_301_302'])
        assert check_dlt_messages(restart_messages, ['Successfully created', 'logsv_prc0_prt0_501_502'])
        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])

        time.sleep(2)
        messages = dlt.get_list()
        assert not check_dlt_messages(messages, [LocalSupervisionProc0Prot0, 'OK'])
        assert not check_dlt_messages(messages, [LocalSupervisionProc0Prot0, 'EXPIRED'])
        assert not check_dlt_messages(messages, [LocalSupervisionProc0Prot0, 'FAILED'])
        assert not check_dlt_messages(messages, ['asv_prc0_prt0_201 ', 'OK'])
        assert not check_dlt_messages(messages, ['asv_prc0_prt0_201 ', 'EXPIRED'])
        assert not check_dlt_messages(messages, ['asv_prc0_prt0_201 ', 'FAILED'])
        assert not check_dlt_messages(messages, ['dsv_prc0_prt0_301_302 ', 'OK'])
        assert not check_dlt_messages(messages, ['dsv_prc0_prt0_301_302 ', 'EXPIRED'])
        assert not check_dlt_messages(messages, ['dsv_prc0_prt0_301_302 ', 'FAILED'])
        assert not check_dlt_messages(messages, ['logsv_prc0_prt0_501_502 ', 'OK'])
        assert not check_dlt_messages(messages, ['logsv_prc0_prt0_501_502 ', 'EXPIRED'])
        assert not check_dlt_messages(messages, ['logsv_prc0_prt0_501_502 ', 'FAILED'])


    def count_log_messages(self, dlt_messages : list, supervision_names : list, states : list):
        """Count how often each of the supervisions transition to each of the provided states."""
        count = 0
        for supervision in supervision_names:
            for state in states:
                _, timestamps = check_dlt_messages_timestamps(dlt_messages, [supervision, state])
                count += len(timestamps)
        return count

    @pytest.mark.usefixtures('restart_ted')
    @pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=1000, config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_1000ms_small_local_buffer').to_param()], indirect=True)
    def test_local_buffer_size_usage(self, restart_phm, get_ted_facade, get_dlt):
        """Test for local supervision's history buffer.

        .. test_spec:: test_local_buffer_size_usage
            :id: TS_BINARY_LOCAL_BUFFER_SIZE_USAGE
            :status: accepted
            :tests:
                SWS_SAF_PHM_CONFIGURABLE_LOCAL_SUPERVISION_BUFFER_00030,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Local supervision is initialized with the buffer size that is specified in machine configuration**

            **Configuration:**

                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_1000ms_small_local_buffer
                    :end-before: end_machine_1000ms_small_local_buffer

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc1_prt0_301_302
                    :end-before: end_dsv_prc1_prt0_301_302

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc1_prt0_301_302
                    :end-before: end_logsv_prc1_prt0_301_302

            **Test Steps**
                Setup:
                    Local Supervision `LocalSupervisionProc1Prot0` aggregates the status of elementary supervisions
                    dsv_prc1_prt0_301_302 and logsv_prc1_prt0_301_302

                1. Start/Restart PHM daemon and tester daemon
                    - Machine configuration with local supervision buffer size is loaded
                2. Get TED interface
                3. Setup and trigger event flow:
                    1. Restart the process1 several times to generate state changes of associated supervisions from \
                        OK->DEACTIVATED, staying below the configured buffer size
                    2. Restart the process1 several times to generate state changes of associated supervisions from \
                        OK->DEACTIVATED, staying equal to the configured buffer size
                    3. Restart the process several times to generate state changes of associated supervisions from \
                        OK->DEACTIVATED, causing more state changes than the configured local supervision buffer

                **Expected Result:**
                    - Machine configuration is loaded with expected local buffer size
                    - Initially, local supervision is in OK state
                    - No buffer overflow occurs as long as buffer size is not exceeded
                    - local supervision moves to expired after history buffer overflow when buffer size is exceeded

        """
        restart_messages, _ = restart_phm
        buffer_size = 20

        # Local buffer stores state changes from elementary supervision.
        associated_supervisions = 2.0    # see process1 relevant supervisions under gsv_1
        events_per_process_run = 2.0
        supervisions_for_local = ['dsv_prc1_prt0_301_302', 'logsv_prc1_prt0_301_302']
        # The percentage of the buffer that should be utilized is described by the `factor` (i.e. 90% = 0.9)
        # Results need to be divided by `events_per_process_run` because one process run contains two process events (activation and deactivation)
        # Results need to be divided by the number of supervisions, that are attached to the local supervision. Each supervision
        # will push its state change to the local supervision history buffer

        # This is banker's rounding. (round half to even)
        def calc_process_runs(factor):
            return round((factor * buffer_size) / (events_per_process_run * associated_supervisions))

        # 1
        assert check_dlt_messages(restart_messages, ['Local Supervision buffer size', str(buffer_size)])

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # 3.1
        # Verify that no overflow occurs when events < buffer size
        Process1Restart(calc_process_runs(0.9), dlt, ted)

        assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'OK'])
        assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'DEACTIVATED'])
        assert not wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'EXPIRED', 'due to data loss'], timeout_seconds=1)
        state_changes = self.count_log_messages(dlt.get_list(), supervision_names=supervisions_for_local, states=['OK', 'DEACTIVATED'])

        assert state_changes < buffer_size

        # We need to make sure the restart of processes does not spread across two daemon cycles
        WaitForNextPhmCycle(dlt, ted)

        # 3.2
        # Verify that no overflow occurs when events == buffer size
        Process1Restart(calc_process_runs(1.0), dlt, ted)

        assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'OK'])
        assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'DEACTIVATED'])
        assert not wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'EXPIRED', 'due to data loss'], timeout_seconds=1)
        state_changes = self.count_log_messages(dlt.get_list(), supervision_names=supervisions_for_local, states=['OK', 'DEACTIVATED'])

        assert state_changes == buffer_size

        # We need to make sure the restart of processes does not spread across two daemon cycles
        WaitForNextPhmCycle(dlt, ted)

        # 3.3
        # Verify that overflow occurs, when events > buffer size
        Process1Restart(calc_process_runs(1.1), dlt, ted)

        assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'EXPIRED', 'due to data loss'])
        state_changes = self.count_log_messages(dlt.get_list(), supervision_names=supervisions_for_local, states=['OK', 'DEACTIVATED'])

        assert state_changes > buffer_size

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_local_tracking_each_supervised_entity_instance_single_process(self, get_ted_facade, get_dlt):
        """Test for tracking each supervised entity in local supervision with single process.

        .. test_spec:: test_local_tracking_each_supervised_entity_instance_single_process
            :id: TS_BINARY_LOCAL-TRACKING-EACH-SUPERVISED-ENTITY-INSTANCE-SINGLE-PROCESS
            :status: accepted
            :tests:
                SWS_PHM_00201,
                SWS_SAF_PHM_TRANSFER_OF_REPORTED_CHECKPOINTS_00047,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **PHM tracks the Local Supervision Status of each Supervised Entity instance within a single process**

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface with phmtest and exm plugins
                3. Setup and trigger checkpoint flow:
                    - Setup: Process0 is configured with three different SupervisedEntity instances
                    - Start Process0
                    - Satisfy the supervisions for all three SupervisedEntity instances
                    - Make the supervision for prototype0 fail
                    - Make the supervision for prototype1 expire
                    - Make the supervision for prototype2 success

                **Expected Result:**
                    * Upon starting Process0, three Local Supervision instances are set to OK state. One for each configured SupervisedEntity instance.
                    * Upon injecting the failure for the SupervisedEntity instance for prototype0, only the Local Supervision for prototype0 fails
                    * Upon injecting the failure for the SupervisedEntity instance for prototype1, only the Local Supervision for prototype1 expires

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        satisfy_all_seinstances=[]
        for _ in range(30):
            satisfy_all_seinstances.append(CheckpointReport(CheckpointId=201, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER))
            satisfy_all_seinstances.append(CheckpointReport(CheckpointId=202, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER))
            satisfy_all_seinstances.append(Delay(18))

        expire_prototype1_fail_protoype0=[]
        expire_prototype1_fail_protoype0.append(CheckpointReportInLoop(CheckpointId=303, times=2, instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER))
        expire_prototype1_fail_protoype0.append(Delay(205))

        satisfy_prototype2 =[]
        satisfy_prototype2.append(CheckpointReportInLoop(CheckpointId=305, times=1, instanceSpecifier=PHMTEST0_PROTOTYPE2_SPECIFIER))
        satisfy_prototype2.append(Delay(20))
        satisfy_prototype2.append(CheckpointReportInLoop(CheckpointId=306, times=1, instanceSpecifier=PHMTEST0_PROTOTYPE2_SPECIFIER))

        all_events = []
        all_events.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE))
        all_events.extend(satisfy_all_seinstances)
        all_events.extend(expire_prototype1_fail_protoype0)
        # Restart in another function group state
        all_events.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE))
        all_events.append(Delay(10))
        all_events.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON9_CFG1_FGSTATE))
        all_events.extend(satisfy_prototype2)
        ted.setup(all_events)
        ted.start_flow()

        # Prototype 0-2 OK
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'OK'])
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'OK'])
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot2, 'OK'])

        # Only Prototype0 fails
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'FAILED'])
        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'FAILED'], timeout_seconds=0.5)
        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot2, 'FAILED'], timeout_seconds=0.5)

        # Only Prototype1 expires
        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'EXPIRED'], timeout_seconds=0.5)
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'EXPIRED'])
        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot2, 'EXPIRED'], timeout_seconds=0.5)

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_local_tracking_each_supervised_entity_instance_multiple_processes(self, get_ted_facade, get_dlt):
        """Test for tracking each supervised entity in local supervision with multiple processes.

        .. test_spec:: test_local_tracking_each_supervised_entity_instance_multiple_processes
            :id: TS_BINARY_LOCAL-TRACKING-EACH-SUPERVISED-ENTITY-INSTANCE-MULTIPLE-PROCESSES
            :status: accepted
            :tests:
                SWS_PHM_00201,
                SWS_SAF_PHM_TRANSFER_OF_REPORTED_CHECKPOINTS_00047,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **PHM tracks the Local Supervision Status of each Supervised Entity instance in multiple processes**

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface with phmtest and exm plugins
                3. Setup and trigger checkpoint flow:
                    - Setup: SupervisedEntity at librb_phmtest_executable_0/rootswcomp/prototype_0 is instantiated in Process0 and Process1
                    - Start Process0 and Process1
                    - Make the supervision for SupervisedEntity instance in Process0 fail
                    - Make the supervision for SupervisedEntity instance in Process1 success

                **Expected Result:**
                    * Upon starting Process0 and Process1, the Local Supervision for the SupervisedEntity instance in Process0 and Process1 move to OK state
                    * Upon injecting the failure for the SupervisedEntity instance for Process0, only the Local Supervision for Process0 instance fails

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        satisfy_process0=[]
        for _ in range(30):
            satisfy_process0.append(CheckpointReport(CheckpointId=201, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER))
            satisfy_process0.append(CheckpointReport(CheckpointId=202, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER))
            satisfy_process0.append(Delay(18))

        satisfy_process1_fail_process0 = []
        satisfy_process1_fail_process0.append(CheckpointReportInLoop(CheckpointId=301, times=1, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER))
        satisfy_process1_fail_process0.append(Delay(20))
        satisfy_process1_fail_process0.append(CheckpointReportInLoop(CheckpointId=302, times=1, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER))
        satisfy_process1_fail_process0.append(Delay(205))

        all_events = []
        all_events.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE))
        all_events.append(ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE))
        all_events.extend(satisfy_process0)
        all_events.extend(satisfy_process1_fail_process0)
        ted.setup(all_events)
        ted.start_flow()

        # LocalSupervision for process0 and process1 are OK
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'OK'])
        assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'OK'])

        # Process0 Local Supervision fails
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'FAILED'])
        assert not wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'FAILED'], timeout_seconds=0.5)


class Process1Restart:
    """Send a number of process start and termination events.

    Params:
        :param process_runs: The number of process runs. Each run is a start and subsequent termination of a process
        :param dlt: The DLT interface
        :param ted: The TED interface
    """
    def __init__(self, process_runs : int, dlt: pytatoo.dlt.DltReader, ted : TedFacade):
        """Initialize Process1Restart."""
        event_flow=[]
        for _ in range(process_runs):
            event_flow.append(ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_MODEA_FGSTATE))
            # Delay required to ensure that activation/deactivation events do not get the same timestamp
            # Otherwise it may result in oscillating Local Supervision states, leading to Global Supervision history buffer overflow
            event_flow.append(Delay(1))
            event_flow.append(ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_MODEA_FGSTATE))
            event_flow.append(Delay(1))
        ted.setup(event_flow)
        dlt.clear_list()
        ted.start_flow()

class WaitForNextPhmCycle:
    """Wait for some event to be processed by PHM.

    After PHM reacted to some event (here: process restart) with a DLT log it will go to sleep for the remaining cycle time.

    Params:
        :param dlt: DLT interface
        :param ted: TED interface
    """
    def __init__(self, dlt: pytatoo.dlt.DltReader, ted : TedFacade):
        """Initialize WaitForNextPhmCycle."""
        Process1Restart(process_runs=1, dlt=dlt, ted=ted)
        assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'DEACTIVATED'])

class AssertStateTransition:
    """Assert state transitions for a given supervision.

    Postcondition:
      Chronological order of states initial < source < target

    Params:
        :param supervision_name: The name of the supervision
        :param dlt: dlt object from pytatoo
        :param state1: The name of the initial state (e.g. 'OK')
        :param state2: The name of the subsequent state (e.g. 'FAILED')
        :param state3: The name of the subsequent state (e.g. 'EXPIRED') (optional)
    """
    def __init__(self, supervision_name : str, dlt: pytatoo.dlt.DltReader, state1 : str, state2 : str, state3 : Optional[str] = None):
        """Initialize AssertStateTransition."""
        if state1 is not None:
            count_expected = 2 if state1 == state3 else 1
            flag_found, time_sv_state1 = wait_for_matches_timestamps(dlt, [supervision_name, state1], count=count_expected)
            assert flag_found

            if state2 is not None:
                flag_found, time_sv_state2 = wait_for_matches_timestamps(dlt, [supervision_name, state2])
                assert flag_found

                assert (time_sv_state1[0] <= time_sv_state2[0])

                if state3 is not None:
                    if state1 == state3:
                        assert (time_sv_state2[0] <= time_sv_state1[1])
                    else:
                        flag_found, time_sv_state3 = wait_for_matches_timestamps(dlt, [supervision_name, state3])
                        assert flag_found
                        assert (time_sv_state2[0] <= time_sv_state3[0])
