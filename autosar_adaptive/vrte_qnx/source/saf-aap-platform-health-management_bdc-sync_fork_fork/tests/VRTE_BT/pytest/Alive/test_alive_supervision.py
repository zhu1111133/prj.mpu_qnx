# ===================================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------------
# @copyright (c) 2022 - 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# ===================================================================================

"""Test for alive supervision.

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

import pytatoo
import pytest
from conftest import PhmParams, TedParams

from tools.check_dlt.check_dlt import (
    CountBehavior,
    check_dlt_messages,
    check_dlt_messages_timestamps,
    wait_for_matches,
    wait_for_matches_timestamps,
)
from tools.ted_facade.ted_facade import (
    PHMTEST0_PROTOTYPE1_SPECIFIER,
    CheckpointReport,
    CheckpointReportInLoop,
    Delay,
    ProcessEvents,
    TedFacade,
)
from tools.tester_daemon_com.ted_exm_plugin import (
    FG0_MON1_INIT_FGSTATE,
    FG0_MON1_MODEA_FGSTATE,
    FG0_MON1_MODEB_FGSTATE,
    FG0_MON2_DEGRADED_FGSTATE,
    FG0_MON7_MODEA_FGSTATE,
    FG0_MON8_FGSTATE,
    FG0_MON12_FGSTATE,
    LOG_PROC_INITIALIZING,
    LOG_PROC_RUNNING,
    LOG_PROC_STARTING,
    LOG_PROC_TERMINATED,
    LOG_PROC_TERMINATING,
    PHMTEST_0_PROCESS,
    PHMTEST_1_PROCESS,
    PHMTEST_3_PROCESS,
    PROC_INITIALIZING,
    PROC_RUNNING,
    PROC_STARTING,
    PROC_TERMINATED,
    PROC_TERMINATING,
)


class TestAliveSupervision:
    """Test specification for alive supervision.

    .. test_spec:: TestAliveSupervision
        :id: TS_BINARY_QUAL_ALIVE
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

        Boundaries for the alive supervision behavior are covered exhaustively on unit test level (refer to :need:`TS_UT_SUPERVISION-ALIVE`), while boundaries of the configuration values are covered in Factory SCT (:need:`TS_CT_FACTORY`).
        On binary level, boundaries for the core functionality of alive supervision are exercised. This includes reasonable minimum and maximum values for minAliveIndications, maxAliveIndications and aliveReferenceCycle.

        +------------------------+-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Feature                | Requirements                                                          | Equivalence classes                                        | Test                                                                                                     |
        +========================+=======================================================================+============================================================+==========================================================================================================+
        | Successful             | :need:`ASWS_HM_00074`, :need:`ASWS_HM_00098`                          | 0 < *minAliveIndications* <=                               | | :any:`test_alive_min_max`                                                                              |
        | supervision            |                                                                       | **aliveIndications** <=                                    | | Boundary test for high values: :any:`test_alive_boundary_max`,                                         |
        |                        |                                                                       | *maxAliveIndications* < UINT32_MAX                         |   :any:`test_alive_boundary_max_negative`                                                                |
        |                        |                                                                       |                                                            | |    - *minAliveIndications*: 4000                                                                       |
        |                        |                                                                       |                                                            | |    - *maxAliveIndications*: 5000                                                                       |
        |                        |                                                                       |                                                            | |    - *aliveReferenceCycle*: 10s                                                                        |
        |                        |                                                                       |                                                            | |    - **aliveIndications**: [4000, 5000] (valid), [3999, 5001] (invalid)                                |
        |                        |                                                                       |                                                            | |                                                                                                        |
        |                        |                                                                       |                                                            | | Boundary test for low values: :any:`test_alive_boundary_min`,                                          |
        |                        |                                                                       |                                                            |   :any:`test_alive_boundary_min_negative`                                                                |
        |                        |                                                                       |                                                            | |    - *minAliveIndications*: 1                                                                          |
        |                        |                                                                       |                                                            | |    - *maxAliveIndications*: 2                                                                          |
        |                        |                                                                       |                                                            | |    - *aliveReferenceCycle*: 10ms                                                                       |
        |                        |                                                                       |                                                            | |    - **aliveIndications**: [1, 2] (valid), [0, 3] (invalid)                                            |
        |                        +-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`TPS_MANI_03575`                                                | 0 <= **aliveIndications** <= *maxAliveIndications*         | :any:`test_alive_min_disabled`                                                                           |
        |                        |                                                                       | (minDisabled)                                              |                                                                                                          |
        |                        +-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`TPS_MANI_03576`                                                | 0 < *minAliveIndications* <= **aliveIndications**          | :any:`test_alive_max_disabled`                                                                           |
        |                        |                                                                       | (maxDisabled)                                              |                                                                                                          |
        +------------------------+-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Failed                 | :need:`ASWS_HM_00074`, :need:`ASWS_HM_00098`                          | **aliveIndications** > *maxAliveIndications*               | :any:`test_alive_min_max`                                                                                |
        | Supervision            +-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`ASWS_HM_00074`, :need:`ASWS_HM_00098`                          | **aliveIndications** < *minAliveIndications*               | :any:`test_alive_min_max`                                                                                |
        |                        +-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`ASWS_HM_00075`, :need:`TPS_MANI_03515`,                        | 0 < **failed reference cycles**                            | :any:`test_alive_increment_alive_debounce_counter`,                                                      |
        |                        | :need:`ASWS_HM_00098`                                                 | < *FailedReferenceCyclesTolerance*                         | :any:`test_alive_examination_of_alive_counter`, :any:`test_alive_starting_point`                         |
        |                        +-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`ASWS_HM_00079`                                                 | **failed reference cycles** = 0                            | :any:`test_alive_decrement_alive_debounce_counter`                                                       |
        |                        |                                                                       |                                                            |                                                                                                          |
        +------------------------+-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Expired                | :need:`ASWS_HM_00098`                                                 | **failed reference cycles** >                              | :any:`test_alive_examination_of_alive_counter`                                                           |
        | Supervision            |                                                                       | *FailedReferenceCyclesTolerance*                           |                                                                                                          |
        |                        +-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027`       | history buffer configuration & overflow                    | :any:`test_alive_buffer_size_usage`, :any:`test_alive_buffer_size_usage_overflow`                        |
        +------------------------+-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Mode Dependency        | :need:`ASWS_HM_00083`, :need:`SWS_PHM_00243`                          | supervision disabled for mode / between modes              | :any:`test_alive_ignored_counter`, :any:`test_alive_fgstatechange_ok_deactivated`                        |
        |                        +-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`TPS_MANI_03513`, :need:`TPS_MANI_03633`                        | supervision enabled for mode / between modes               | :any:`test_alive_fgstatechange_failed_expired` , :any:`test_alive_fgstatechange_ok_deactivated`          |
        +------------------------+-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Process crash          | :need:`SWS_SAF_PHM_SUPERVISION_CONTINUES_AFTER_PROCESS_CRASHES_00041` | - supervision continues upon process crash                 | :any:`test_alive_process_crash_heal`                                                                     |
        |                        |                                                                       | - supervision is healed upon crashed process restart       |                                                                                                          |
        +------------------------+-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+

        .. note::
            - *maxAliveIndications* = *ExpectedAliveIndications* + *MaxMargin*
            - *minAliveIndications* = *ExpectedAliveIndications* - *MinMargin*
            - *minDisabled* = (*MinMargin* == 0)
            - *maxDisabled* = (*MaxMargin* == UINT32_MAX)
            - Configuration values are highlighted in *italic* while runtime values are highlighted in **bold**

    """

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_alive_min_max(self, get_ted_facade, get_dlt):
        """Test for minimum and maximum indications of alive supervision.

        .. test_spec:: test_alive_min_max
            :id: TS_BINARY_ALIVE-MIN-MAX
            :status: accepted
            :tests:
                ASWS_HM_00074,
                ASWS_HM_00098,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that alive supervision fails when the number of alive indications are less than the configured**
            **minAliveIndications and also when it is greater than configured maxAliveIndications.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with asv_prc0_prt0_201.
                    - Failing MaxAlive by reporting maxAliveIndications+1
                    - Correct Alive by reporting maxAliveIndications
                    - Failing MinAlive by reporting minAliveIndications-1

                **Expected Result:**
                    - Alive Supervision asv_prc0_prt0_201 is OK
                    - Alive Supervision asv_prc0_prt0_201 has FAILED
                    - Alive Supervision asv_prc0_prt0_201 is OK
                    - Alive Supervision asv_prc0_prt0_201 has FAILED

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        max_alive_indications=7
        min_alive_indications=4
        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            Delay(5),
            # Failing MaxAlive
            CheckpointReportInLoop(CheckpointId=201,times=max_alive_indications+1), Delay(100), # End of Reference Cycle 1
            # Correct Alive
            CheckpointReportInLoop(CheckpointId=201,times=max_alive_indications), Delay(100), # End of Reference Cycle 2
            # Failing MinAlive
            CheckpointReportInLoop(CheckpointId=201,times=min_alive_indications-1), Delay(100), # End of Reference Cycle 3
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED],fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result
        flag_found, time_asv_correct = wait_for_matches_timestamps(dlt, ['asv_prc0_prt0_201 ', ' OK'], count=2, count_behavior=CountBehavior.EXACT)
        assert flag_found
        flag_found, time_asv_incorrect = wait_for_matches_timestamps(dlt, ['asv_prc0_prt0_201 ', ' FAILED'], count=2, count_behavior=CountBehavior.EXACT)
        assert flag_found

        assert (time_asv_correct[0] <= time_asv_incorrect[0])
        assert (time_asv_incorrect[0] <= time_asv_correct[1])
        assert (time_asv_correct[1] <= time_asv_incorrect[1])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_alive_min_disabled(self, get_ted_facade, get_dlt):
        """Test for disabled evaluation of minimum indications in alive supervision.

        .. test_spec:: test_alive_min_disabled
            :id: TS_BINARY_ALIVE-MIN-DISABLED
            :status: accepted
            :tests:
                TPS_MANI_03575,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that alive supervision is successful when the number of alive indications is less than the**
            **expected alive indications.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_202
                    :end-before: end_asv_prc0_prt0_202

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with asv_prc0_prt0_202.
                    - Failing MaxAlive (Alive Indications > Maximum Alive Indications)
                    - Correct Alive (No Alive Indications)

                **Expected Result:**
                    - Alive Supervision asv_prc0_prt0_202 is OK
                    - Alive Supervision asv_prc0_prt0_202 has FAILED
                    - Alive Supervision asv_prc0_prt0_202 is OK

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING],fgStatePath=FG0_MON1_INIT_FGSTATE),
            # Failing MaxAlive (Alive Indications > Maximum Alive Indications)
            CheckpointReportInLoop(CheckpointId=202,times=9), Delay(105), # End of Reference Cycle 1
            # Correct Alive (No Alive Indications)
            Delay(105),  # End of Reference Cycle 2
        ])
        ted.start_flow()

        # Expected Result
        flag_found, time_asv_correct = wait_for_matches_timestamps(dlt, ['asv_prc0_prt0_202', ' OK'], count=2, count_behavior=CountBehavior.EXACT)
        assert flag_found
        flag_found, time_asv_incorrect = wait_for_matches_timestamps(dlt, ['asv_prc0_prt0_202', ' FAILED', 'expected <='])
        assert flag_found

        assert (time_asv_correct[0] <= time_asv_incorrect[0])
        assert (time_asv_incorrect[0] <= time_asv_correct[1])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_alive_max_disabled(self, get_ted_facade, get_dlt):
        """Test for disabled evaluation of maximum indications in alive supervision.

        .. test_spec:: test_alive_max_disabled
            :id: TS_BINARY_ALIVE-MAX-DISABLED
            :status: accepted
            :tests:
                TPS_MANI_03576,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that alive supervision is successful when configured with infinite max alive indications and the**
            **alive indications is greater than the expected alive indications.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt1_203
                    :end-before: end_asv_prc0_prt1_203

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON8_FGSTATE which is configured with asv_prc0_prt1_203.
                    - Failing MinAlive (Alive Indications < Minimum Alive Indications)
                    - Correct Alive (Alive Indications >> Expected Alive Indications)

                **Expected Result:**
                    - Alive Supervision asv_prc0_prt1_203 is OK
                    - Alive Supervision asv_prc0_prt1_203 has FAILED
                    - Alive Supervision asv_prc0_prt1_203 is OK

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON8_FGSTATE),
            # Failing MinAlive (Alive Indications < Minimum Alive Indications)
            CheckpointReportInLoop(CheckpointId=203,times=3,delayInMs=1,instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER),
            Delay(102), # End of Reference Cycle 1
            # Correct Alive (Alive Indications >> Expected Alive Indications)
            CheckpointReportInLoop(CheckpointId=203,times=13,delayInMs=1,instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER),
            Delay(92), # End of Reference Cycle 2
        ])
        ted.start_flow()

        # Expected Result
        flag_found, time_asv_correct = wait_for_matches_timestamps(dlt, ['asv_prc0_prt1_203', ' OK'], count=2, count_behavior=CountBehavior.EXACT)
        assert flag_found
        flag_found, time_asv_incorrect = wait_for_matches_timestamps(dlt, ['asv_prc0_prt1_203', ' FAILED', 'expected >='])
        assert flag_found

        assert (time_asv_correct[0] <= time_asv_incorrect[0])
        assert (time_asv_incorrect[0] <= time_asv_correct[1])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_alive_increment_alive_debounce_counter(self, get_ted_facade, get_dlt):
        """Test for increment of debounce counter in alive supervision.

        .. test_spec:: test_alive_increment_alive_debounce_counter
            :id: TS_BINARY_INCREMENT-ALIVE-DEBOUNCE-COUNTER
            :status: accepted
            :tests:
                ASWS_HM_00075,
                TPS_MANI_03508,
                TPS_MANI_03515,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that when alive supervision fails the failed reference cycles counter shall be incremented until it**
            **reaches FailedReferenceCyclesTolerance, post which alive supervision is set to EXPIRED.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with asv_prc0_prt0_201.
                    - Failing MinAlive
                    - Correct Alive
                    - Correct Alive
                    - Correct Alive
                    - Failing MinAlive
                    - Failing MinAlive
                    - Failing MinAlive

                **Expected Result:**
                    - Alive Supervision asv_prc0_prt0_201 correct (OK)
                    - Alive Supervision asv_prc0_prt0_201 incorrect (FAILED)
                    - Alive Supervision asv_prc0_prt0_201 correct (OK)
                    - Alive Supervision asv_prc0_prt0_201 incorrect (FAILED)
                    - Alive Supervision asv_prc0_prt0_201 incorrect (EXPIRED)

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
            # Failing MinAlive
            CheckpointReportInLoop(CheckpointId=201,times=2,delayInMs=1), Delay(98), # End of Reference Cycle 1
            # Correct Alive
            CheckpointReportInLoop(CheckpointId=201,times=5,delayInMs=1), Delay(95), # End of Reference Cycle 2
            # Correct Alive
            CheckpointReportInLoop(CheckpointId=201,times=5,delayInMs=1), Delay(95), # End of Reference Cycle 3
            # Correct Alive
            CheckpointReportInLoop(CheckpointId=201,times=5,delayInMs=1), Delay(95), # End of Reference Cycle 4
            # Failing MinAlive
            CheckpointReportInLoop(CheckpointId=201,times=2,delayInMs=1), Delay(98), # End of Reference Cycle 5
            # Failing MinAlive
            CheckpointReportInLoop(CheckpointId=201,times=2,delayInMs=1), Delay(98), # End of Reference Cycle 6
            # Failing MinAlive
            CheckpointReportInLoop(CheckpointId=201,times=2,delayInMs=1), Delay(103), # End of Reference Cycle 7
        ])
        ted.start_flow()

        # Expected Result
        flag_found, time_asv_correct_ok = wait_for_matches_timestamps(dlt, ['asv_prc0_prt0_201 ', ' OK'], count=2, count_behavior=CountBehavior.EXACT)
        assert flag_found
        flag_found, time_asv_incorrect_failed = wait_for_matches_timestamps(dlt, ['asv_prc0_prt0_201 ', ' FAILED'], count=3, count_behavior=CountBehavior.EXACT)
        assert flag_found
        flag_found, time_asv_incorrect_expired = wait_for_matches_timestamps(dlt, ['asv_prc0_prt0_201 ', ' EXPIRED'])
        assert flag_found

        assert (time_asv_correct_ok[0] <= time_asv_incorrect_failed[0])
        assert (time_asv_incorrect_failed[0] <= time_asv_correct_ok[1])
        assert (time_asv_correct_ok[1] <= time_asv_incorrect_failed[1])
        assert (time_asv_incorrect_failed[1] <= time_asv_incorrect_expired[0])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_alive_examination_of_alive_counter(self, get_ted_facade, get_dlt):
        """Test for alive counter.

        .. test_spec:: test_alive_examination_of_alive_counter
            :id: TS_BINARY_EXAMINATION_OF_ALIVE_COUNTER
            :status: accepted
            :tests:
                ASWS_HM_00098,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that the alive counter is examined at the end of every alive reference cycle**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc1_prt0_204
                    :end-before: end_asv_prc1_prt0_204

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON7_MODEA_FGSTATE which is configured with asv_prc1_prt0_204.
                    - Report too few checkpoints to fail alive supervision, moving it first to FAILED and then to EXPIRED

                **Expected Result:**
                    - Initially Alive Supervision is correct (OK)
                    - Alive Supervision switches to FAILED after the first alive reference cycle is over (2s +- tolerance)
                    - Alive Supervision stays in FAILED for another alive reference cycle
                    - Alive Supervision switches to EXPIRED after another alive reference cycle

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        event_flow = []
        event_flow.append(ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON7_MODEA_FGSTATE))
        event_flow.append(CheckpointReport(CheckpointId=204))
        event_flow.append(Delay(110))

        dlt: pytatoo.dlt.DltReader = get_dlt
        dlt.clear_list()

        ted.setup(event_flow)
        ted.start_flow()

        assert wait_for_matches(dlt, ['asv_prc1_prt0_204 ', 'OK'])
        assert wait_for_matches(dlt, ['asv_prc1_prt0_204 ', 'FAILED'], count=2, count_behavior=CountBehavior.EXACT)
        assert wait_for_matches(dlt, ['asv_prc1_prt0_204 ', 'EXPIRED'])

        messages = dlt.get_list()
        _, ok_time = check_dlt_messages_timestamps(messages, ['asv_prc1_prt0_204 ', 'OK'])
        _, failed_time = check_dlt_messages_timestamps(messages, ['asv_prc1_prt0_204 ', 'FAILED'])
        _, expired_time = check_dlt_messages_timestamps(messages, ['asv_prc1_prt0_204 ', 'EXPIRED'])

        # Verify that the time between alive state changes is roughly equal to the alive reference cycle
        # Note: This only works because we have a small daemon cycle (10ms) and a large alive reference cycle configured
        assert len(ok_time) == 1
        assert len(failed_time) == 2
        assert len(expired_time) == 1
        assert ok_time[0] < failed_time[0]
        assert failed_time[0] < failed_time[1]
        assert failed_time[1] < expired_time[0]
        tolerance_sec = 0.3
        reference_cycle_sec = 2
        state_times = ok_time + failed_time + expired_time
        time_diffs = [state_times[n]-state_times[n-1] for n in range(1,len(state_times))]
        for diff in time_diffs:
            assert diff >= reference_cycle_sec - tolerance_sec
            assert diff <= reference_cycle_sec + tolerance_sec

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_alive_decrement_alive_debounce_counter(self, get_ted_facade, get_dlt):
        """Test for decrement of alive counter.

        .. test_spec:: test_alive_decrement_alive_debounce_counter
            :id: TS_BINARY_DECREMENT-ALIVE-DEBOUNCE-COUNTER
            :status: accepted
            :tests:
                ASWS_HM_00079,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that if the result of Alive Supervision is determined to be correct, then the counter for**
            **failed Alive Supervision reference cycles shall be decremented until it is zero.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with asv_prc0_prt0_201.
                    - Correct Alive
                    - Failing MinAlive
                    - Failing MinAlive
                    - Correct Alive
                    - Correct Alive
                    - Correct Alive

                **Expected Result:**
                    - Alive Supervision asv_prc0_prt0_201 correct (OK)
                    - Alive Supervision asv_prc0_prt0_201 incorrect (FAILED)
                    - Alive Supervision asv_prc0_prt0_201 correct (OK)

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
            # Correct Alive
            CheckpointReportInLoop(CheckpointId=201,times=7,delayInMs=1), Delay(93), # End of Reference Cycle 1
            # Failing MinAlive
            CheckpointReportInLoop(CheckpointId=201,times=2,delayInMs=1), Delay(98), # End of Reference Cycle 2
            # Failing MinAlive
            CheckpointReportInLoop(CheckpointId=201,times=2,delayInMs=1), Delay(98), # End of Reference Cycle 3
            # Correct Alive
            CheckpointReportInLoop(CheckpointId=201,times=7,delayInMs=1), Delay(93), # End of Reference Cycle 4
            # Correct Alive
            CheckpointReportInLoop(CheckpointId=201,times=7,delayInMs=1), Delay(93), # End of Reference Cycle 5
            # Correct Alive
            CheckpointReportInLoop(CheckpointId=201,times=7,delayInMs=1), Delay(98), # End of Reference Cycle 6
        ])
        ted.start_flow()

        # Expected Result:
        flag_found, time_asv_correct_ok = wait_for_matches_timestamps(dlt, ['asv_prc0_prt0_201 ', ' OK'], count=2, count_behavior=CountBehavior.EXACT)
        assert flag_found
        flag_found, time_asv_incorrect_failed = wait_for_matches_timestamps(dlt, ['asv_prc0_prt0_201 ', ' FAILED'])
        assert flag_found

        assert (time_asv_correct_ok[0] <= time_asv_incorrect_failed[0])
        assert (time_asv_incorrect_failed[0] <= time_asv_correct_ok[1])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_alive_fgstatechange_failed_expired(self, get_ted_facade, get_dlt):
        """Test for state transition from failed to expired with function group state change in alive supervision.

        .. test_spec:: test_alive_fgstatechange_failed_expired
            :id: TS_BINARY_ALIVE_CONTINUATION_FAILED_EXPIRED
            :status: accepted
            :tests:
                SWS_PHM_00243,
                TPS_MANI_03633,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Alive Supervision Status FAILED and EXPIRED is maintained over FG State change when supervision is configured for both FG states**

            Note: The negative test case is already addressed by :need:`TS_BINARY_MODE_DEPENDENCY_FGSTATECHANGE_CONFIGCHANGE`

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

                For the full configuration, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in a FGState with supervision configured
                    - Incorrect number of checkpoints reported leading to one failed supervision cycle
                    - Function groups state changes, such that process continues executing and continues to be supervised
                    - Incorrect number of checkpoints reported leading to a second failed supervision cycle
                    - Incorrect number of checkpoints reported leading to EXPIRED state
                    - Function groups state changes, such that process continues executing and continues to be supervised

                **Expected Result:**
                    - Alive Supervision asv_prc0_prt0_201 activated (OK)
                    - Alive Supervision asv_prc0_prt0_201 incorrect (FAILED) with 1 failed supervision cycle
                    - Alive Supervision asv_prc0_prt0_201 incorrect (FAILED) with 2 failed supervision cycle after FGState \
                        change
                    - Alive Supervision asv_prc0_prt0_201 incorrect (EXPIRED)
                    - Alive Supervision asv_prc0_prt0_201 continues to be incorrect (EXPIRED) after FGState change (no new \
                        DLT log)

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        event_flow = []
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE))
        event_flow.append(CheckpointReport(CheckpointId=201))
        event_flow.append(Delay(105))
        # Note: Exm will not actually inform about the FG state since the supervision config stays the same
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=FG0_MON1_MODEA_FGSTATE))
        event_flow.append(CheckpointReport(CheckpointId=201))
        event_flow.append(Delay(105))

        dlt: pytatoo.dlt.DltReader = get_dlt
        dlt.clear_list()

        ted.setup(event_flow)
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING], count=2, count_behavior=CountBehavior.EXACT)

        # Verify that failed supervision cycle count is not reset, but continues to be incremented
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', ' OK'])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'Failed supervision cycles', '2 / 2'])
        messages = dlt.get_list()
        assert check_dlt_messages(messages, ['asv_prc0_prt0_201 ', 'Failed supervision cycles', '1 / 2'])
        assert check_dlt_messages(messages, ['asv_prc0_prt0_201 ', 'Failed supervision cycles', '2 / 2'])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'EXPIRED'])

        dlt.clear_list()
        event_flow = []
        # Note: Exm will not actually inform about the FG state since the supervision config stays the same
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=FG0_MON1_MODEB_FGSTATE))
        event_flow.append(CheckpointReport(CheckpointId=201))
        event_flow.append(Delay(105))
        ted.setup(event_flow)
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])

        # Verify that no further state change occurred for Alive supervision: EXPIRED state is retained
        time.sleep(3)
        messages = dlt.get_list()
        assert not check_dlt_messages(messages, ['asv_prc0_prt0_201 ', 'FAILED'])
        assert not check_dlt_messages(messages, ['asv_prc0_prt0_201 ', 'EXPIRED'])
        assert not check_dlt_messages(messages, ['asv_prc0_prt0_201 ', 'OK'])
        assert not check_dlt_messages(messages, ['asv_prc0_prt0_201 ', 'DEACTIVATED'])

    @pytest.mark.usefixtures('restart_ted')
    def test_alive_fgstatechange_ok_deactivated(self, restart_phm, get_ted_facade, get_dlt):
        """Test for state transition from ok to deactivated with function group state change in alive supervision.

        .. test_spec:: test_alive_fgstatechange_ok
            :id: TS_BINARY_ALIVE_FGSTATE_CONTINUATION_OK_DEACTIVATED
            :status: accepted
            :tests:
                SWS_PHM_00243,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Alive Supervision Status OK and DEACTIVATED are maintained over FG State changes.**

            Note: The negative test case is already addressed by :need:`TS_BINARY_MODE_DEPENDENCY_FGSTATECHANGE_CONFIGCHANGE`

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

                For the full configuration, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    - Process is started in a FGState without supervision configured, leading to Alive Supervision being DEACTIVATED
                    - FGState changes to another FG state without supervision configured

                    - Process is started in a FGState with supervision configured, leading to Alive Supervision OK state
                    - FGState is changed to a state where supervision is configured as well
                    - Process is terminated (this is required for alive supervision not to fail after we stop checkpoint reporting)

                **Expected Result:**
                    - Alive Supervision asv_prc0_prt0_201 stays in DEACTIVATED in FG state without configured supervision
                    - Alive Supervision asv_prc0_prt0_201 activated (OK) when a FG state is reached with supervision configured
                    - Alive Supervision asv_prc0_prt0_201 still activated (OK) after FG State change with supervision configured
                    - Alive Supervision asv_prc0_prt0_201 deactivated after process termination

        """
        # 1
        phm_startup_msg, _ = restart_phm

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        non_supervising_fg_state1 = '/NoSupervisionState1'
        non_supervising_fg_state2 = '/NoSupervisionState2'
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=non_supervising_fg_state1),
            Delay(10),
            CheckpointReport(CheckpointId=201),
            # Note: Exm will not actually inform about the FG state since the supervision config stays the same
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=non_supervising_fg_state2),
            Delay(10),
            CheckpointReport(CheckpointId=201),
        ])
        dlt.clear_list()
        ted.start_flow()

        # It is ensured by implementation that state is set to DEACTIVATED during construction
        assert check_dlt_messages(phm_startup_msg, ['Successfully created', 'asv_prc0_prt0_201'])
        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING], count=2, count_behavior=CountBehavior.EXACT)

        time.sleep(1)
        assert not check_dlt_messages(dlt.get_list(), ['asv_prc0_prt0_201 ', 'OK'])
        assert not check_dlt_messages(dlt.get_list(), ['asv_prc0_prt0_201 ', 'FAILED'])
        assert not check_dlt_messages(dlt.get_list(), ['asv_prc0_prt0_201 ', 'EXPIRED'])
        dlt.clear_list()

        ted.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReport(CheckpointId=201),
            Delay(10),
            # Note: Exm will not actually inform about the FG state since the supervision config stays the same
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=FG0_MON1_MODEA_FGSTATE),
            CheckpointReport(CheckpointId=201),
            Delay(10),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_MODEA_FGSTATE),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_RUNNING], count=2, count_behavior=CountBehavior.EXACT)
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED])

        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'OK'])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'DEACTIVATED'])
        time.sleep(1)
        messages = dlt.get_list()
        assert not check_dlt_messages(messages, ['asv_prc0_prt0_201 ', 'FAILED'])
        assert not check_dlt_messages(messages, ['asv_prc0_prt0_201 ', 'EXPIRED'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_alive_ignored_counter(self, get_ted_facade, get_dlt):
        """Test for ignored alive counter.

        .. test_spec:: test_alive_ignored_counter
            :id: TS_BINARY_ALIVE_IGNORED_COUNTER
            :status: accepted
            :tests:
                ASWS_HM_00083,
                TPS_MANI_03513,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Only the alive supervisions are evaluated that are configured for the current mode**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201_degraded
                    :end-before: end_asv_prc0_prt0_201_degraded

                For the full configuration, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE with alive asv_prc0_prt0_201 active and asv_prc0_prt0_201_degraded inactive
                    - Report incorrect checkpoint sequence to move asv_prc0_prt0_201 to FAILED and EXPIRED
                    - Restart the process in FG state FG0_MON2_DEGRADED_FGSTATE
                    - Report checkpoint 201 to check if asv_prc0_prt0_201 status is changed

                **Expected Result:**
                    - In FG state FG0_MON1_INIT_FGSTATE, asv_prc0_prt0_201 is OK and asv_prc0_prt0_201_degraded stays DEACTIVATED
                    - asv_prc0_prt0_201 moves to FAILED, EXPIRED after reporting wrong sequence of checkpoints
                    - gsv_1 moves to OK and EXPIRED
                    - In FG state FG0_MON2_DEGRADED_FGSTATE, asv_prc0_prt0_201 is DEACTIVATED and asv_prc0_prt0_201_degraded is activated
                    - Reporting Report checkpoint 201 does not influence the state of asv_prc0_prt0_201
                    - gsv_1 moves to OK and FAILED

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
            # Failed asv_prc0_prt0_201, Correct asv_prc0_prt0_202
            CheckpointReportInLoop(CheckpointId=201,times=1),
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
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        dlt.clear_list()
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])

        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'OK'])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'FAILED'])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'EXPIRED'])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'DEACTIVATED'])
        assert not wait_for_matches(dlt, ['asv_prc0_prt0_201_degraded ', 'OK'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['asv_prc0_prt0_201_degraded ', 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['asv_prc0_prt0_201_degraded ', 'EXPIRED'], timeout_seconds=1)
        assert wait_for_matches(dlt, ['gsv_1 ', 'OK'])
        assert wait_for_matches(dlt, ['gsv_1 ', 'EXPIRED'])

        # Restart in different FG state with different supervision configuration
        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON2_DEGRADED_FGSTATE),
            Delay(5),
            # Failed asv_prc0_prt0_201_degraded
            CheckpointReportInLoop(CheckpointId=201,times=1), Delay(100),
            # Failed asv_prc0_prt0_201_degraded
            CheckpointReportInLoop(CheckpointId=201,times=1), Delay(100),
            # Failed asv_prc0_prt0_201_degraded
            CheckpointReportInLoop(CheckpointId=201,times=1), Delay(100),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON2_DEGRADED_FGSTATE),
        ])
        dlt.clear_list()
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])

        assert not wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'OK'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'EXPIRED'], timeout_seconds=1)
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201_degraded ', 'OK'])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201_degraded ', 'FAILED'])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201_degraded ', 'DEACTIVATED'])
        assert wait_for_matches(dlt, ['gsv_1 ', 'OK'])
        assert wait_for_matches(dlt, ['gsv_1 ', 'FAILED'])

    @pytest.mark.parametrize('restart_phm',
                            [PhmParams(cycle_time=1000,
                                        config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_1000ms_small_alive_buffer')
                                        .to_param()],
                            indirect=True)
    @pytest.mark.usefixtures('restart_ted')
    def test_alive_buffer_size_usage(self, restart_phm, get_ted_facade, get_dlt):
        """Test for full alive history buffer.

        .. test_spec:: test_alive_buffer_size_usage
            :id: TS_BINARY_ALIVE_BUFFER_SIZE_USAGE
            :status: accepted
            :tests:
                SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Alive supervision is initialized with the buffer size that is specified in machine configuration.
            The buffer is filled 100%**

            Note: See test :any:`test_alive_buffer_size_usage_overflow` where the buffer is overflowed by reporting
            a single additional checkpoint.

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_1000ms_small_alive_buffer
                    :end-before: end_machine_1000ms_small_alive_buffer

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                    - Machine configuration with alive supervision buffer size is loaded
                2. Get TED interface
                3. Setup and trigger event flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE with alive asv_prc0_prt0_201 active
                    - Report checkpoints to fill 100% of the configured buffer size

                **Expected Result:**
                    - Machine configuration is loaded with expected alive buffer size
                    - Initially, asv_prc0_prt0_201 is in OK state
                    - No buffer overflow occurs as buffer size is not exceeded

        """
        restart_messages, _ = restart_phm
        buffer_size = 20

        # 1
        assert check_dlt_messages(restart_messages, ['Alive Supervision buffer size', str(buffer_size)])

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Verify that no overflow occurs when buffer size is not exceeded
        event_flow = []
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE))
        remaining_buffer_size = buffer_size - 2 # Subtract init/running events
        event_flow.append(CheckpointReportInLoop(CheckpointId=201,times=remaining_buffer_size))
        ted.setup(event_flow)
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'OK'])
        assert not wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'EXPIRED', 'due to buffer overflow'], timeout_seconds=2)


    @pytest.mark.parametrize('restart_phm',
                            [PhmParams(cycle_time=1000,
                                        config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_1000ms_small_alive_buffer')
                                        .to_param()],
                            indirect=True)
    @pytest.mark.usefixtures('restart_ted')
    def test_alive_buffer_size_usage_overflow(self, restart_phm, get_ted_facade, get_dlt):
        """Test for overflowing alive history buffer.

        .. test_spec:: test_alive_buffer_size_usage_overflow
            :id: TS_BINARY_ALIVE_BUFFER_SIZE_USAGE_OVERFLOW
            :status: accepted
            :tests:
                SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Alive supervision is initialized with the buffer size that is specified in machine configuration.
            The buffer is overflowed by reporting one additional checkpoint beyond the buffer capacity**

            Note: See test :any:`test_alive_buffer_size_usage` where the buffer does not overflow by reporting
            one less checkpoint.

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_1000ms_small_alive_buffer
                    :end-before: end_machine_1000ms_small_alive_buffer

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                    - Machine configuration with alive supervision buffer size is loaded
                2. Get TED interface
                3. Setup and trigger event flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE with alive asv_prc0_prt0_201 active
                    - Report checkpoints to fill 100% of the configured buffer size
                    - Report one additional checkpoint

                **Expected Result:**
                    - Machine configuration is loaded with expected alive buffer size
                    - asv_prc0_prt0_201 moves to expired after history buffer overflow when buffer size is exceeded

        """
        restart_messages, _ = restart_phm
        buffer_size = 20

        # 1
        assert check_dlt_messages(restart_messages, ['Alive Supervision buffer size', str(buffer_size)])

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Verify that overflow occurs when buffer size is exceeded
        event_flow = []
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE))
        remaining_buffer_size = buffer_size - 2 # Subtract init/running events
        event_flow.append(CheckpointReportInLoop(CheckpointId=201,times=remaining_buffer_size + 1))
        ted.setup(event_flow)
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert not wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'OK'], timeout_seconds=2)
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'EXPIRED', 'due to buffer overflow'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_alive_process_crash_heal(self, get_ted_facade, get_dlt):
        """Test of alive supervision with crashed and healed process.

        .. test_spec:: test_alive_process_crash_heal
            :id: TS_BINARY_ALIVE-PROCESS-CRASH-HEAL
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that alive supervision continues after crash and is back in OK state after process restart**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    1. Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with asv_prc0_prt0_201.
                    2. Report repeatedly incorrect number of checkpoints
                    3. Process crashes
                    4. Process gets restarted

            **Expected Result:**
                1. Alive Supervision asv_prc0_prt0_201 is in OK state.
                2. Alive Supervision asv_prc0_prt0_201 is in FAILED state.
                3. Alive Supervision asv_prc0_prt0_201 is switched to EXPIRED state after crash as supervision continues
                4. Alive supervision asv_prc0_prt0_201 is DEACTIVATED & immediately afterwards set to OK again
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
            # Correct Alive in first reference cycle
            CheckpointReportInLoop(CheckpointId=201,times=7), Delay(100),
            # Incorrect number of checkpoints: Failed (Failed reference cycle counter == 1) in second reference cycle
            CheckpointReportInLoop(CheckpointId=201,times=1), Delay(100),
            # Incorrect number of checkpoints: Failed (Failed reference cycle counter == 2) in third reference cycle
            CheckpointReportInLoop(CheckpointId=201,times=2), Delay(100),
            # Incorrect number of checkpoints: Expired (Failed reference cycle counter == 3) at the end of fourth reference cycle
            CheckpointReportInLoop(CheckpointId=201,times=2), Delay(10),
            # Process crash
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATED], fgStatePath=FG0_MON1_MODEA_FGSTATE),
            # Supervision continues and moves to expired during delay
            Delay(140),
            # Process start leads to set supervision to Deactivated and immediately afterwards to OK
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            Delay(10),
            # Keep asv_prc0_prt0_201 in OK state
            CheckpointReportInLoop(CheckpointId=201,times=100, delayInMs=20),
        ])
        ted.start_flow()

        # Expected Result
        flag_found, time_asv_correct = wait_for_matches_timestamps(dlt, ['asv_prc0_prt0_201 ', ' OK'], count=2, count_behavior=CountBehavior.EXACT)
        assert flag_found
        flag_found, time_asv_failed = wait_for_matches_timestamps(dlt, ['asv_prc0_prt0_201 ', ' FAILED'], count=2, count_behavior=CountBehavior.EXACT)
        assert flag_found
        flag_found, time_asv_expired = wait_for_matches_timestamps(dlt, ['asv_prc0_prt0_201 ', ' EXPIRED'])
        assert flag_found
        flag_found, time_asv_deactivated = wait_for_matches_timestamps(dlt, ['asv_prc0_prt0_201 ', ' DEACTIVATED'])
        assert flag_found

        # Verify order of state changes according to expected result test steps
        assert (time_asv_correct[0] <= time_asv_failed[0])
        assert (time_asv_failed[1] <= time_asv_expired[0])
        assert (time_asv_expired[0] <= time_asv_deactivated[0])
        assert (time_asv_deactivated[0] <= time_asv_correct[1])


    @pytest.mark.parametrize('checkpoint_count', [4000, 5000])
    @pytest.mark.parametrize('restart_ted', [TedParams(config_name='librb_phmtest_process_3').to_param()], indirect=True)
    @pytest.mark.parametrize('restart_phm',
                            [PhmParams(cycle_time=10,
                                        config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_10ms_large_supervision_buffer')
                                        .to_param()],
                            indirect=True)
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_alive_boundary_max(self, checkpoint_count, get_ted_facade, get_dlt):
        """Positive test of maximum indications of alive supervision.

        .. test_spec:: test_alive_boundary_max
            :id: TS_BINARY_ALIVE-BOUNDARY-MAX
            :status: accepted
            :tests:
                ASWS_HM_00074,
                ASWS_HM_00098,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify successful alive supervision with very high configuration values and reporting maximum number of allowed indications**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc3_prt0_201_max_boundary
                    :end-before: end_asv_prc3_prt0_201_max_boundary

                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_10ms_large_supervision_buffer
                    :end-before: end_machine_10ms_large_supervision_buffer

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON12_FGSTATE which is configured with asv_prc3_prt0_201_max_boundary
                    - Report exact number of checkpoints as the configured boundary for minAliveIndications (first test run)
                    - Report exact number of checkpoints as the configured boundary for maxAliveIndications (second test run)

                **Expected Result:**
                    - Alive Supervision asv_prc3_prt0_201_max_boundary is still OK after the first aliveReferenceCycle

        """

        # 1
        # see input fixtures

        reference_cycle_ms = 10000

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        events = [ProcessEvents(asrPath=PHMTEST_3_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON12_FGSTATE)]
        # Report checkpoint in packs of 500 to avoid overflow of buffers
        for _ in range(0, checkpoint_count, 500):
            events.append(CheckpointReportInLoop(CheckpointId=201,times=500))
            events.append(Delay(10))
        events.append(Delay(reference_cycle_ms)) # Wait till after end of first reference cycle
        events.append(ProcessEvents(asrPath=PHMTEST_3_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED],fgStatePath=FG0_MON12_FGSTATE))
        ted.setup(events)
        ted.start_flow()

        # Expected Result
        assert wait_for_matches(dlt, ['asv_prc3_prt0_201_max_boundary ', ' OK'])
        assert not wait_for_matches(dlt, ['asv_prc3_prt0_201_max_boundary ', ' FAILED'], timeout_seconds=12)
        assert not wait_for_matches(dlt, ['asv_prc3_prt0_201_max_boundary ', ' EXPIRED'])


    @pytest.mark.parametrize('checkpoint_count', [3999, 5001])
    @pytest.mark.parametrize('restart_ted', [TedParams(config_name='librb_phmtest_process_3').to_param()], indirect=True)
    @pytest.mark.parametrize('restart_phm',
                            [PhmParams(cycle_time=10,
                                        config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_10ms_large_supervision_buffer')
                                        .to_param()],
                            indirect=True)
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_alive_boundary_max_negative(self, checkpoint_count, get_ted_facade, get_dlt):
        """Negative test of maximum indications of alive supervision.

        .. test_spec:: test_alive_boundary_max_negative
            :id: TS_BINARY_ALIVE-BOUNDARY-MAX-NEGATIVE
            :status: accepted
            :tests:
                ASWS_HM_00074,
                ASWS_HM_00098,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify expired alive supervision with very high configuration values and reporting just below/above the valid range**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc3_prt0_201_max_boundary
                    :end-before: end_asv_prc3_prt0_201_max_boundary

                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_10ms_large_supervision_buffer
                    :end-before: end_machine_10ms_large_supervision_buffer

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON12_FGSTATE which is configured with asv_prc3_prt0_201_max_boundary
                    - Report minAliveIndications-1 checkpoints (first test run)
                    - Report maxAliveIndications+1 checkpoints (second test run)

                **Expected Result:**
                    - Alive Supervision asv_prc3_prt0_201_max_boundary is EXPIRED after first reference cycle

        """

        # 1
        # see input fixtures

        reference_cycle_ms = 10000

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        events = [ProcessEvents(asrPath=PHMTEST_3_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON12_FGSTATE)]
        iterations = checkpoint_count // 500
        remaining_checkpoint = checkpoint_count % 500
        # Report checkpoint in packs of 500 to avoid overflow of buffers
        for _ in range(0, iterations):
            events.append(CheckpointReportInLoop(CheckpointId=201,times=500))
            events.append(Delay(10))
        events.append(CheckpointReportInLoop(CheckpointId=201,times=remaining_checkpoint))
        events.append(Delay(reference_cycle_ms)) # Wait till after end of first reference cycle
        events.append(ProcessEvents(asrPath=PHMTEST_3_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED],fgStatePath=FG0_MON12_FGSTATE))
        ted.setup(events)
        ted.start_flow()

        # Expected Result
        assert wait_for_matches(dlt, ['asv_prc3_prt0_201_max_boundary ', ' OK'])
        assert wait_for_matches(dlt, ['asv_prc3_prt0_201_max_boundary ', ' EXPIRED', 'due to ' + str(checkpoint_count) + ' reported alive indications'], timeout_seconds=12)


    @pytest.mark.parametrize('checkpoint_count', [1, 2])
    @pytest.mark.parametrize('restart_ted', [TedParams(config_name='librb_phmtest_process_3').to_param()], indirect=True)
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_alive_boundary_min(self, checkpoint_count, get_ted_facade, get_dlt):
        """Positive test of minimum indications of alive supervision.

        .. test_spec:: test_alive_boundary_min
            :id: TS_BINARY_ALIVE-BOUNDARY-MIN
            :status: accepted
            :tests:
                ASWS_HM_00074,
                ASWS_HM_00098,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify successful alive supervision with very low configuration values and reporting minimum number of allowed indications**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc3_prt0_202_min_boundary
                    :end-before: end_asv_prc3_prt0_202_min_boundary

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON12_FGSTATE which is configured with asv_prc3_prt0_202_min_boundary
                    - Report exact number of checkpoints as the configured boundary for minAliveIndications (first test run)
                    - Report exact number of checkpoints as the configured boundary for maxAliveIndications (second test run)

                **Expected Result:**
                    - Alive Supervision asv_prc3_prt0_202_min_boundary is still OK after the first aliveReferenceCycle

        """

        # 1
        # see input fixtures

        reference_cycle_ms = 10

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt
        ted.setup([
            ProcessEvents(asrPath=PHMTEST_3_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON12_FGSTATE),
            CheckpointReportInLoop(CheckpointId=202,times=checkpoint_count),
            Delay(reference_cycle_ms+1),
            ProcessEvents(asrPath=PHMTEST_3_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED],fgStatePath=FG0_MON12_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result
        assert wait_for_matches(dlt, ['asv_prc3_prt0_202_min_boundary ', ' OK'])
        assert not wait_for_matches(dlt, ['asv_prc3_prt0_202_min_boundary ', ' FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['asv_prc3_prt0_202_min_boundary ', ' EXPIRED'], timeout_seconds=1)


    @pytest.mark.parametrize('checkpoint_count', [0, 3])
    @pytest.mark.parametrize('restart_ted', [TedParams(config_name='librb_phmtest_process_3').to_param()], indirect=True)
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_alive_boundary_min_negative(self, checkpoint_count, get_ted_facade, get_dlt):
        """Negative test of minimum indications of alive supervision.

        .. test_spec:: test_alive_boundary_min_negative
            :id: TS_BINARY_ALIVE-BOUNDARY-MIN-NEGATIVE
            :status: accepted
            :tests:
                ASWS_HM_00074,
                ASWS_HM_00098,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify expired alive supervision with very low configuration values and reporting just below/above the valid range**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc3_prt0_202_min_boundary
                    :end-before: end_asv_prc3_prt0_202_min_boundary

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON12_FGSTATE which is configured with asv_prc3_prt0_202_min_boundary
                    - Report minAliveIndications-1 checkpoints (first test run)
                    - Report maxAliveIndications+1 checkpoints (second test run)

                **Expected Result:**
                    - Alive Supervision asv_prc3_prt0_202_min_boundary is EXPIRED after first reference cycle

        """

        # 1
        # see input fixtures

        reference_cycle_ms = 10

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt
        ted.setup([
            ProcessEvents(asrPath=PHMTEST_3_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON12_FGSTATE),
            CheckpointReportInLoop(CheckpointId=202,times=checkpoint_count),
            Delay(reference_cycle_ms+1),
            ProcessEvents(asrPath=PHMTEST_3_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED],fgStatePath=FG0_MON12_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result
        assert wait_for_matches(dlt, ['asv_prc3_prt0_202_min_boundary ', ' OK'])
        assert wait_for_matches(dlt, ['asv_prc3_prt0_202_min_boundary ', ' EXPIRED', 'due to ' + str(checkpoint_count) + ' reported alive indications'], timeout_seconds=1)

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_alive_starting_point(self, get_ted_facade, get_dlt):
        """Test for starting of alive supervision.

        .. test_spec:: test_alive_starting_point
            :id: TS_BINARY_ALIVE_STARTING_POINT
            :status: accepted
            :tests:
                DD_SUPERVISION_START,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify that alive supervision starts immediately after process start**

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - PHMTEST_0_PROCESS changes from STARTING->INITIALIZING->RUNNING
                    - No checkpoint is reported

                **Expected Result:**
                    - Alive Supervision asv_prc0_prt0_201 activated (OK)
                    - Alive Supervision asv_prc0_prt0_201 incorrect (FAILED) after 100ms (one failed alive reference cycle)
        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        event_flow = []
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE))
        event_flow.append(Delay(105)) # asv_prc0_prt0_201 fails as alive reference cycle is 100ms

        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup(event_flow)
        ted.start_flow()

        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'OK' ])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', ' FAILED'], timeout_seconds=3)
