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
"""Test for logical supervision.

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
from conftest import PhmParams

from tools.check_dlt.check_dlt import (
    CountBehavior,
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
    FG0_MON6_MODEA_FGSTATE,
    FG0_MON6_MODEB_FGSTATE,
    FG0_MON13_FGSTATE,
    LOG_PROC_INITIALIZING,
    LOG_PROC_RUNNING,
    LOG_PROC_STARTING,
    PHMTEST_0_PROCESS,
    PHMTEST_1_PROCESS,
    PROC_INITIALIZING,
    PROC_RUNNING,
    PROC_STARTING,
    PROC_TERMINATED,
    PROC_TERMINATING,
)


class TestLogicalSupervision:
    """Test specification for logical supervision.

    .. test_spec:: TestLogicalSupervision
        :id: TS_BINARY_QUAL_LOGICAL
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

        Boundaries for the logical supervision behavior are covered exhaustively on unit test level (refer to :need:`TS_UT_SUPERVISION-LOGICAL`), while boundaries of the configuration values are covered in Factory SCT (:need:`TS_CT_FACTORY`).
        On binary level, boundaries for the core functionality of logical supervision are exercised. This includes reasonable minimum and maximum values for the size of the logical supervision graph.

        +------------------------+-----------------------------------------------------------------------+------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Feature                | Requirements                                                          | Test Method                  | Details                                                    | Test                                                                                                     |
        +========================+=======================================================================+==============================+============================================================+==========================================================================================================+
        | Successful             | | Graph activation/deactivation:                                      | Requirements-based           | | Graph activation/deactivation:                           | |                                                                                                        |
        | supervision            | |    - :need:`ASWS_HM_00296`                                          |                              | |    - Graph is initially inactive                         | | :any:`test_logical_only_configuration_pos`                                                             |
        |                        | |    - :need:`ASWS_HM_00273`                                          |                              | |    - Graph is activated by initial checkpoint            | | :any:`test_logical_simplest_supervision_pos`, :any:`test_logical_start_with_2nd_initial_pos`           |
        |                        | |    - :need:`ASWS_HM_00297`                                          |                              | |    - Checkpoint not belonging to the graph are ignored   | | :any:`test_logical_only_configuration_pos`                                                             |
        |                        | |    - :need:`ASWS_HM_00331`                                          |                              | |    - Graph is deactivated by final checkpoint            | | :any:`test_logical_simplest_supervision_pos`                                                           |
        |                        |                                                                       |                              |                                                            |                                                                                                          |
        |                        +-----------------------------------------------------------------------+------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        |                                                                       | Exploratory Testing,         | | Graph properties                                         | |                                                                                                        |
        |                        |                                                                       | Equivalence class            | |  - Graph with cycles                                     | | - :any:`test_logical_cycle_pos`                                                                        |
        |                        |                                                                       |                              | |  - Graph with multiple initial nodes                     | | - :any:`test_logical_multiple_initial_final_nodes`                                                     |
        |                        |                                                                       |                              | |  - Graph with multiple final nodes                       | | - :any:`test_logical_multiple_initial_final_nodes`                                                     |
        |                        |                                                                       |                              | |  - Graph with self-transitions                           | | - :any:`test_logical_self_transition_pos`                                                              |
        |                        +-----------------------------------------------------------------------+------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`ASWS_HM_00460`                                                 | Requirements-based,          | - Graph across 1 SupervisedEntity                          | - :any:`test_logical_simplest_supervision_pos`                                                           |
        |                        |                                                                       | Boundary, Fault-Injection    | - Graph across multiple SupervisedEntities                 | - :any:`test_logical_across_supervised_entities_pos`, :any:`test_logical_across_supervised_entities_neg` |
        |                        +-----------------------------------------------------------------------+------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`ASWS_HM_00295`, :need:`ASWS_HM_00271`                          | Requirements-based           | - Multiple concurrent graphs are independent               | - :any:`test_logical_multiple_supervisions_pos`                                                          |
        |                        |                                                                       | Fault-Injection              |                                                            | - :any:`test_logical_one_fail_of_multiple_supervisions_neg`                                              |
        |                        +-----------------------------------------------------------------------+------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        |                                                                       | Boundary                     | Graphs with varying size / complexity                      |                                                                                                          |
        |                        |                                                                       |                              |  - Minimal Graph:                                          | - Minimal Graph:                                                                                         |
        |                        |                                                                       |                              |      - 2 Nodes, single initial, single final nodes         |     - Positive: :any:`test_logical_simplest_supervision_pos`                                             |
        |                        |                                                                       |                              |      - 1 transition                                        |     - Negative: :any:`test_logical_final_after_final_neg`                                                |
        |                        |                                                                       |                              |  - Large Graph                                             | - Large Graph:                                                                                           |
        |                        |                                                                       |                              |      - 100 Nodes, single initial, single final node        |     - Positive: :any:`test_logical_boundary_max`                                                         |
        |                        |                                                                       |                              |      - 99 Transitions                                      |     - Negative: :any:`test_logical_boundary_max`                                                         |
        +------------------------+-----------------------------------------------------------------------+------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Expired                | :need:`ASWS_HM_00252`                                                 | Requirements-based           | First checkpoint is not an initial checkpoint              | :any:`test_logical_start_at_non_initial_neg`, :any:`test_logical_start_at_final_neg`                     |
        | Supervision            |                                                                       | Failure-Injection,           |                                                            |                                                                                                          |
        |                        +-----------------------------------------------------------------------+------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`ASWS_HM_00252`                                                 | Requirements-based           | Invalid Transition                                         | :any:`test_logical_non_existing_transition_neg`, :any:`test_logical_non_existing_transition2_neg`,       |
        |                        |                                                                       | Failure-Injection,           |                                                            | :any:`test_logical_non_existing_transition3_neg`                                                         |
        |                        +-----------------------------------------------------------------------+------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029`     | Requirements-based           | history buffer configuration & overflow                    | :any:`test_logical_buffer_size_usage`, :any:`test_logical_buffer_size_usage_overflow`                    |
        |                        |                                                                       | Failure-Injection,           |                                                            | :any:`test_logical_non_existing_transition3_neg`                                                         |
        |                        |                                                                       | Boundary,                    |                                                            |                                                                                                          |
        +------------------------+-----------------------------------------------------------------------+------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Mode Dependency        | :need:`SWS_PHM_00243`                                                 | Requirements-based           | supervision disabled for mode / between modes              | :any:`test_logical_fgstatechange_ok_deactivated`, :any:`test_logical_fgstatechange_expired`              |
        |                        +-----------------------------------------------------------------------+------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`TPS_MANI_03633`                                                | Requirements-based           | supervision enabled for mode / between modes               | :any:`test_logical_fgstatechange_expired`                                                                |
        +------------------------+-----------------------------------------------------------------------+------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Process crash          | :need:`SWS_SAF_PHM_SUPERVISION_CONTINUES_AFTER_PROCESS_CRASHES_00041` | Requirements-based           | - supervision continues upon process crash                 | - :any:`test_logical_one_process_crash_heal`                                                             |
        |                        |                                                                       |                              | - supervision is healed upon crashed process restart       | - :any:`test_logical_multiple_process_crash_heal`                                                        |
        +------------------------+-----------------------------------------------------------------------+------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+

    """

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_only_configuration_pos(self, get_ted_facade, get_dlt):
        """Positive test for configuration-only logical supervision.

        .. test_spec:: test_logical_only_configuration_pos
            :id: TS_BINARY_LOGICAL-ONLY-CONFIGURATION-POS
            :status: accepted
            :tests:
                ASWS_HM_00296,
                ASWS_HM_00297,
                TPS_MANI_03509,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Logical Supervision does not detect a supervision failure
            if there is no checkpoint reported.**

            **Note** TPS_MANI_03509 is on purpose only linked to one logical supervision test.
            The selection of this single logical supervision test is unimportant.

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_501_502
                    :end-before: end_logsv_prc0_prt0_501_502

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_501_502_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_501_502
                    :scale: 80%

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_511_517
                    :end-before: end_logsv_prc0_prt0_511_517

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_511_517_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_511_517
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>` and :ref:`Global Supervision gsv_2 <bt_config_gsv_2>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON6_MODEA_FGSTATE which is configured with logsv_prc0_prt0_501_502 and \
                        FG0_MON1_INIT_FGSTATE which is configured with logsv_prc0_prt0_511_517.
                    - Report 508 which is not belonging to any supervision

                    **Expected Result:**
                        - All Logical Supervisions graphs stay inactive -> \
                            no switch to EXPIRED for 'logsv_prc0_prt0_501_502' and 'logsv_prc0_prt0_511_517' observable

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON6_MODEA_FGSTATE),
            CheckpointReport(CheckpointId=508),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON6_MODEA_FGSTATE),
            Delay(10),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReport(CheckpointId=508),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_501_502 ) switched to OK'])
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to OK'])
        assert not wait_for_matches(dlt, ['Logical Supervision ( logsv_', ' ) switched to EXPIRED'], \
            timeout_seconds=2)

    # ------------------------------------------------------------------------------
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_simplest_supervision_pos(self, get_ted_facade, get_dlt):
        """Positive test for simple logical supervision.

        .. test_spec:: test_logical_simplest_supervision_pos
            :id: TS_BINARY_LOGICAL-SIMPLEST-SUPERVISION-POS
            :status: accepted
            :tests:
                ASWS_HM_00252,
                ASWS_HM_00273,
                ASWS_HM_00296,
                ASWS_HM_00331,
                TPS_MANI_03510,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Logical Supervision does not detect a supervision failure
            if the simplest graph is configured.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_501_502
                    :end-before: end_logsv_prc0_prt0_501_502

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_501_502_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_501_502
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_2 <bt_config_gsv_2>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON6_MODEA_FGSTATE which is configured with logsv_prc0_prt0_501_502.
                    - Report checkpoints 501 and 502.

                    **Expected Result:**
                        - Logical Supervision 'logsv_prc0_prt0_501_502' switches to OK state -> \
                            no switch to EXPIRED for 'logsv_prc0_prt0_501_502' observable

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON6_MODEA_FGSTATE),
            CheckpointReport(CheckpointId=501), Delay(10),
            CheckpointReport(CheckpointId=502), Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_501_502 ) switched to OK'])
        assert not wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_501_502 ) switched to EXPIRED'], \
            timeout_seconds=2)

    # ------------------------------------------------------------------------------
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_start_with_2nd_initial_pos(self, get_ted_facade, get_dlt):
        """Positive test for multiple valid initial checkpoints in logical supervision.

        .. test_spec:: test_logical_start_with_2nd_initial_pos
            :id: TS_BINARY_LOGICAL-START-WITH-2ND-INITIAL-POS
            :status: accepted
            :tests:
                ASWS_HM_00252,
                ASWS_HM_00273,
                ASWS_HM_00296,
                ASWS_HM_00297,
                TPS_MANI_03510,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Logical Supervision does not detect a supervision failure
            if the first reported checkpoint is an initial checkpoint which is a child
            checkpoint of another initial checkpoint.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_511_517
                    :end-before: end_logsv_prc0_prt0_511_517

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_511_517_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_511_517
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with logsv_prc0_prt0_511_517.
                    - Report 512 which is initial CP and child node of initial CP 511
                    - Report 508 which is is not belonging to any supervision
                    - Report 513 which is final CP

                    **Expected Result:**
                        - Logical Supervision 'logsv_prc0_prt0_511_517' switches to OK state -> \
                            no switch to EXPIRED for 'logsv_prc0_prt0_511_517' observable

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # NOTE: Also checks if a CP not belonging to the logical supervision has no influence
        #       to that logical supervision!
        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReport(CheckpointId=512), Delay(10),
            CheckpointReport(CheckpointId=508), Delay(10),
            CheckpointReport(CheckpointId=513), Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to OK'])
        assert not wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to EXPIRED'], \
            timeout_seconds=2)

    # ------------------------------------------------------------------------------
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_cycle_pos(self, get_ted_facade, get_dlt):
        """Positive test for valid cyclic transition in logical supervision.

        .. test_spec:: test_logical_cycle_pos
            :id: TS_BINARY_LOGICAL-CYCLE-POS
            :status: accepted
            :tests:
                ASWS_HM_00296,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Logical Supervision does not detect a supervision failure
            if there are cycles in the graph.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_511_517
                    :end-before: end_logsv_prc0_prt0_511_517

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_511_517_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_511_517
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with logsv_prc0_prt0_511_517.
                    - Report checkpoints: 511 -> 512 -> 511 -> 512 -> 513

                    **Expected Result:**
                        - Logical Supervision 'logsv_prc0_prt0_511_517' switches to OK state -> \
                            no switch to EXPIRED for 'logsv_prc0_prt0_511_517' observable

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReport(CheckpointId=511), Delay(10),
            CheckpointReport(CheckpointId=512), Delay(10),
            CheckpointReport(CheckpointId=511), Delay(10),
            CheckpointReport(CheckpointId=512), Delay(10),
            CheckpointReport(CheckpointId=513), Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to OK'])
        assert not wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to EXPIRED'], \
            timeout_seconds=2)

    # ------------------------------------------------------------------------------
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_self_transition_pos(self, get_ted_facade, get_dlt):
        """Positive test for valid self-transition in logical supervision.

        .. test_spec:: test_logical_self_transition_pos
            :id: TS_BINARY_LOGICAL-SELF-TRANSITION-POS
            :status: accepted
            :tests:
                ASWS_HM_00252,
                ASWS_HM_00296,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Logical Supervision does not detect a supervision failure
            if there is a self-transition in the graph.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_511_517
                    :end-before: end_logsv_prc0_prt0_511_517

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_511_517_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_511_517
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with logsv_prc0_prt0_511_517.
                    - Report checkpoints: 511 -> 514 -> 514 -> 514 -> 513

                    **Expected Result:**
                        - Logical Supervision 'logsv_prc0_prt0_511_517' switches to OK state -> \
                            no switch to EXPIRED for 'logsv_prc0_prt0_511_517' observable

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReport(CheckpointId=511), Delay(10),
            CheckpointReport(CheckpointId=514), Delay(10),
            CheckpointReport(CheckpointId=514), Delay(10),
            CheckpointReport(CheckpointId=514), Delay(10),
            CheckpointReport(CheckpointId=513), Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to OK'])
        assert not wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to EXPIRED'], \
            timeout_seconds=2)

    # ------------------------------------------------------------------------------
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_multiple_supervisions_pos(self, get_ted_facade, get_dlt):
        """Positive test for multiple logical supervisions.

        .. test_spec:: test_logical_multiple_supervisions_pos
            :id: TS_BINARY_LOGICAL-MULTIPLE-SUPERVISIONS-POS
            :status: accepted
            :tests:
                ASWS_HM_00271,
                ASWS_HM_00295,
                ASWS_HM_00296,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that multiple Logical Supervisions do not detect supervision failures
            if their graphs are active concurrently.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_prt1_521_525
                    :end-before: end_logsv_prc0_prt0_prt1_521_525

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_prt1_521_525_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_prt1_521_525
                    :scale: 80%

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_511_517
                    :end-before: end_logsv_prc0_prt0_511_517

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_511_517_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_511_517
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>` and :ref:`Global Supervision gsv_2 <bt_config_gsv_2>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with logsv_prc0_prt0_prt1_521_525 and \
                        logsv_prc0_prt0_511_517.
                    - Report checkpoints: 511 -> 521 -> 514 -> 522 -> 513

                    **Expected Result:**
                        - Logical Supervision 'logsv_prc0_prt0_prt1_521_525' switches to OK state -> \
                            no switch to EXPIRED for 'logsv_prc0_prt0_prt1_521_525' observable
                        - Logical Supervision 'logsv_prc0_prt0_511_517' switches to OK state -> \
                            no switch to EXPIRED for 'logsv_prc0_prt0_511_517' observable

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReport(CheckpointId=511), Delay(10),
            CheckpointReport(CheckpointId=521), Delay(10),
            CheckpointReport(CheckpointId=514), Delay(10),
            CheckpointReport(CheckpointId=522), Delay(10),
            CheckpointReport(CheckpointId=513), Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_prt1_521_525 ) switched to OK'])
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to OK'])
        assert not wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_prt1_521_525 ) switched to EXPIRED'], \
            timeout_seconds=2)
        assert not wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to EXPIRED'], \
            timeout_seconds=2)

    # ------------------------------------------------------------------------------
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_start_at_non_initial_neg(self, get_ted_facade, get_dlt):
        """Negative test for invalid initial checkpoint in logical supervision.

        .. test_spec:: test_logical_start_at_non_initial_neg
            :id: TS_BINARY_test_LOGICAL-START-AT-NON-INITIAL-NEG
            :status: accepted
            :tests:
                ASWS_HM_00252,
                ASWS_HM_00296,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Logical Supervision is detecting a supervision failure if the
            first reported checkpoint is not an initial checkpoint.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_511_517
                    :end-before: end_logsv_prc0_prt0_511_517

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_511_517_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_511_517
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with logsv_prc0_prt0_511_517.
                    - Report 514 which is non-initial CP

                    **Expected Result:**
                        - Logical Supervision 'logsv_prc0_prt0_511_517' switches to EXPIRED state

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReport(CheckpointId=514), Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to OK'])
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to EXPIRED', \
            '514 is no initial checkpoint'])

    # ------------------------------------------------------------------------------
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_non_existing_transition_neg(self, get_ted_facade, get_dlt):
        """Negative test for invalid transition in logical supervision.

        .. test_spec:: test_logical_non_existing_transition_neg
            :id: TS_BINARY_LOGICAL-NON-EXISTING-TRANSITION-NEG
            :status: accepted
            :tests:
                ASWS_HM_00252,
                ASWS_HM_00296,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Logical Supervision is detecting a supervision failure if there
            is a checkpoint transition performed which is not configured. The last reported checkpoint
            is neither an initial or final checkpoint.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_511_517
                    :end-before: end_logsv_prc0_prt0_511_517

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_511_517_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_511_517
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with logsv_prc0_prt0_511_517.
                    - Report checkpoints: 516 -invalid-> 512

                    **Expected Result:**
                        - Logical Supervision 'logsv_prc0_prt0_511_517' switches to EXPIRED state

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReport(CheckpointId=516), Delay(10),
            CheckpointReport(CheckpointId=512), Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to OK'])
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to EXPIRED', \
            'no transition from checkpoint 516 to 512'])

    # ------------------------------------------------------------------------------
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_non_existing_transition2_neg(self, get_ted_facade, get_dlt):
        """Negative test for invalid transition in logical supervision.

        .. test_spec:: test_logical_non_existing_transition2_neg
            :id: TS_BINARY_LOGICAL-NON-EXISTING-TRANSITION2-NEG
            :status: accepted
            :tests:
                ASWS_HM_00252,
                ASWS_HM_00296,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Logical Supervision is detecting a supervision failure if there
            is a checkpoint transition performed which is not configured. The last reported checkpoint
            is the correct final checkpoint.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_511_517
                    :end-before: end_logsv_prc0_prt0_511_517

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_511_517_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_511_517
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with logsv_prc0_prt0_511_517.
                    - Report checkpoints: 511 -invalid-> 515

                    **Expected Result:**
                        - Logical Supervision 'logsv_prc0_prt0_511_517' switches to EXPIRED state

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReport(CheckpointId=511), Delay(10),
            CheckpointReport(CheckpointId=515), Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to OK'])
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to EXPIRED', \
            'no transition from checkpoint 511 to 515'])

    # ------------------------------------------------------------------------------
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_non_existing_transition3_neg(self, get_ted_facade, get_dlt):
        """Negative test for invalid transition in logical supervision.

        .. test_spec:: test_logical_non_existing_transition3_neg
            :id: TS_BINARY_LOGICAL-NON-EXISTING-TRANSITION3-NEG
            :status: accepted
            :tests:
                ASWS_HM_00252,
                ASWS_HM_00296,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Logical Supervision is detecting a supervision failure if there
            is a checkpoint transition performed which is not configured. Therefore the initial
            checkpoint is reported multiple times in a row.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_511_517
                    :end-before: end_logsv_prc0_prt0_511_517

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_511_517_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_511_517
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with logsv_prc0_prt0_511_517.
                    - Report checkpoints: 516 -invalid-> 516 -> 517

                    **Expected Result:**
                        - Logical Supervision 'logsv_prc0_prt0_511_517' switches to EXPIRED state

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReport(CheckpointId=516), Delay(10),
            CheckpointReport(CheckpointId=516), Delay(10),
            CheckpointReport(CheckpointId=517), Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to OK'])
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to EXPIRED', \
            'no transition from checkpoint 516 to 516'])

    # ------------------------------------------------------------------------------
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_start_at_final_neg(self, get_ted_facade, get_dlt):
        """Negative test for final checkpoint as initial checkpoint in logical supervision.

        .. test_spec:: test_logical_start_at_final_neg
            :id: TS_BINARY_LOGICAL-START-AT-FINAL-NEG
            :status: accepted
            :tests:
                ASWS_HM_00296,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Logical Supervision is detecting a supervision failure if the
            first reported checkpoint is a final checkpoint.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_511_517
                    :end-before: end_logsv_prc0_prt0_511_517

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_511_517_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_511_517
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with logsv_prc0_prt0_511_517.
                    - Report checkpoints: -invalid-> 513 -> 516 -> 517

                    **Expected Result:**
                        - Logical Supervision 'logsv_prc0_prt0_511_517' switches to EXPIRED state

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReport(CheckpointId=513), Delay(10),
            CheckpointReport(CheckpointId=516), Delay(10),
            CheckpointReport(CheckpointId=517), Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to OK'])
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to EXPIRED', \
            '513 is no initial checkpoint'])

    # ------------------------------------------------------------------------------
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_final_after_final_neg(self, get_ted_facade, get_dlt):
        """Negative test for invalid transition with final checkpoint in logical supervision.

        .. test_spec:: test_logical_final_after_final_neg
            :id: TS_BINARY_LOGICAL-FINAL-AFTER-FINAL-NEG
            :status: accepted
            :tests:
                ASWS_HM_00296,
                ASWS_HM_00331,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Logical Supervision is detecting a supervision failure if a
            final checkpoint is reported multiple times in a row.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_501_502
                    :end-before: end_logsv_prc0_prt0_501_502

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_501_502_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_501_502
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_2 <bt_config_gsv_2>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON6_MODEA_FGSTATE which is configured with logsv_prc0_prt0_501_502.
                    - Report checkpoints: 501 -> 502 -invalid-> 502

                    **Expected Result:**
                        - Logical Supervision 'logsv_prc0_prt0_501_502' switches to EXPIRED state

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON6_MODEA_FGSTATE),
            CheckpointReport(CheckpointId=501), Delay(10),
            CheckpointReport(CheckpointId=502), Delay(10),
            CheckpointReport(CheckpointId=502), Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_501_502 ) switched to OK'])
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_501_502 ) switched to EXPIRED', \
            '502 is no initial checkpoint'])

    # ------------------------------------------------------------------------------
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_one_fail_of_multiple_supervisions_neg(self, get_ted_facade, get_dlt):
        """Negative test for a failing logical supervision among multiple logical supervisions.

        .. test_spec:: test_logical_one_fail_of_multiple_supervisions_neg
            :id: TS_BINARY_LOGICAL-ONE-FAIL-OF-MULTIPLE-SUPERVISIONS-NEG
            :status: accepted
            :tests:
                ASWS_HM_00271,
                ASWS_HM_00296,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that multiple Logical Supervisions are not influencing each other when a
            supervision failure happens in one Logical Supervision.
            The failure is resulting from a checkpoint transition which is not configured.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_prt1_521_525
                    :end-before: end_logsv_prc0_prt0_prt1_521_525

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_prt1_521_525_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_prt1_521_525
                    :scale: 80%

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_511_517
                    :end-before: end_logsv_prc0_prt0_511_517

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_511_517_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_511_517
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>` and :ref:`Global Supervision gsv_2 <bt_config_gsv_2>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with logsv_prc0_prt0_prt1_521_525 and \
                        logsv_prc0_prt0_511_517.
                    - Report checkpoints: 511 -> 521 -> 514 -> 521 -> 515
                        - 521 ... -invalid-> ... 521

                    **Expected Result:**
                        - Logical Supervision 'logsv_prc0_prt0_prt1_521_525' switches to EXPIRED state
                        - Logical Supervision 'logsv_prc0_prt0_511_517' switches to OK state -> \
                            no switch to EXPIRED for 'logsv_prc0_prt0_511_517' observable

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReport(CheckpointId=511), Delay(10),
            CheckpointReport(CheckpointId=521), Delay(10),
            CheckpointReport(CheckpointId=514), Delay(10),
            CheckpointReport(CheckpointId=521), Delay(10),
            CheckpointReport(CheckpointId=515), Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_prt1_521_525 ) switched to OK'])
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_prt1_521_525 ) switched to EXPIRED', \
            'no transition from checkpoint 521 to 521'])
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to OK'])
        assert not wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to EXPIRED'], \
            timeout_seconds=2)

    # ------------------------------------------------------------------------------
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_across_supervised_entities_pos(self, get_ted_facade, get_dlt):
        """Positive test for logical supervision across supervised entities.

        .. test_spec:: test_logical_across_supervised_entities_pos
            :id: TS_BINARY_LOGICAL-ACROSS-SUPERVISED-ENTITIES-POS
            :status: accepted
            :tests:
                ASWS_HM_00460,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Logical Supervision is working across multiple Supervised Entities w/o supervision failure.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_prt1_521_525
                    :end-before: end_logsv_prc0_prt0_prt1_521_525

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_prt1_521_525_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_prt1_521_525
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with logsv_prc0_prt0_prt1_521_525.
                    - Report checkpoints: 521 -> 522 -> 523 -> 524 -> 525
                        - SE1: 521, 522, 523
                        - SE2: 524, 525

                    **Expected Result:**
                        - Logical Supervision 'logsv_prc0_prt0_prt1_521_525' switches to OK state -> \
                            no switch to EXPIRED for 'logsv_prc0_prt0_prt1_521_525' observable

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReport(CheckpointId=521, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER), Delay(10),
            CheckpointReport(CheckpointId=522, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER), Delay(10),
            CheckpointReport(CheckpointId=523, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER), Delay(10),
            CheckpointReport(CheckpointId=524, instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER), Delay(10),
            CheckpointReport(CheckpointId=525, instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER), Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_prt1_521_525 ) switched to OK'])
        assert not wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_prt1_521_525 ) switched to EXPIRED'], \
            timeout_seconds=2)

    # ------------------------------------------------------------------------------
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_across_supervised_entities_neg(self, get_ted_facade, get_dlt):
        """Negative test for logical supervision across supervised entities.

        .. test_spec:: test_logical_across_supervised_entities_neg
            :id: TS_BINARY_LOGICAL-ACROSS-SUPERVISED-ENTITIES-NEG
            :status: accepted
            :tests:
                ASWS_HM_00460,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that a Logical Supervision across multiple Supervised Entities is detecting a supervision failure.
            The failure is resulting from a checkpoint transition which is not configured.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_prt1_521_525
                    :end-before: end_logsv_prc0_prt0_prt1_521_525

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_prt1_521_525_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_prt1_521_525
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with logsv_prc0_prt0_prt1_521_525.
                    - Report checkpoints: 521 -> 522 -> 523 -> 524 -invalid-> 522 -invalid-> 525
                        - SE1: 521, 522, 523
                        - SE2: 524, 525

                    **Expected Result:**
                        - Logical Supervision 'logsv_prc0_prt0_prt1_521_525' switches to EXPIRED state

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReport(CheckpointId=521, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER), Delay(10),
            CheckpointReport(CheckpointId=522, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER), Delay(10),
            CheckpointReport(CheckpointId=523, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER), Delay(10),
            CheckpointReport(CheckpointId=524, instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER), Delay(10),
            CheckpointReport(CheckpointId=522, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER), Delay(10),
            CheckpointReport(CheckpointId=525, instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER), Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_prt1_521_525 ) switched to OK'])
        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_prt1_521_525 ) switched to EXPIRED', \
            'no transition from checkpoint 524 to 522'])

    @pytest.mark.usefixtures('restart_ted')
    def test_logical_fgstatechange_ok_deactivated(self, restart_phm, get_ted_facade, get_dlt):
        """Test for state transition from ok to deactivated with function group state change in logical supervision.

        .. test_spec:: test_logical_fgstatechange_ok_deactivated
            :id: TS_BINARY_LOGICAL_FGSTATE_CONTINUATION_OK_DEACTIVATED
            :status: accepted
            :tests:
                SWS_PHM_00243,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Logical Supervision Status OK and DEACTIVATED are maintained over FG State changes**
            Note: The negative test case is already addressed by :need:`TS_BINARY_MODE_DEPENDENCY_FGSTATECHANGE_CONFIGCHANGE`

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_501_502
                    :end-before: end_logsv_prc0_prt0_501_502

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_501_502_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_501_502
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_2 <bt_config_gsv_2>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    - Process is started in a FGState without supervision configured, leading to Logical Supervision being \
                        DEACTIVATED
                    - FGState changes to another FG state without supervision configured

                    - Process is started in a FGState with logical supervision configured, leading to Logical Supervision \
                        OK state
                    - FGState is changed to a state where supervision is configured as well

                **Expected Result:**
                    - Logical Supervision ( logsv_prc0_prt0_501_502 ) stays in DEACTIVATED on FG state without configured \
                        supervision

                    - Logical Supervision ( logsv_prc0_prt0_501_502 ) activated (OK) when a FG state is reached with \
                        supervision configured
                    - Logical Supervision ( logsv_prc0_prt0_501_502 ) still activated (OK) after FG State change with \
                        supervision configured
        """
        # 1
        phm_startup_msg, _ = restart_phm

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        non_supervising_fg_state1 = '/logical/deactivated1'
        non_supervising_fg_state2 = '/logical/deactivated2'
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=non_supervising_fg_state1),
            Delay(20),
            CheckpointReport(CheckpointId=501),
            # Note: Exm will not actually inform about the FG state since the supervision config stays the same
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=non_supervising_fg_state2),
            Delay(20),
            CheckpointReport(CheckpointId=501),
        ])
        ted.start_flow()

        # It is ensured by implementation that state is set to DEACTIVATED during construction
        assert check_dlt_messages(phm_startup_msg, ['Successfully created', 'logsv_prc0_prt0_501_502'])
        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        time.sleep(1)
        assert not wait_for_matches(dlt, ['logsv_prc0_prt0_501_502 ', 'OK'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['logsv_prc0_prt0_501_502 ', 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['logsv_prc0_prt0_501_502 ', 'EXPIRED'], timeout_seconds=1)

        ted.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=FG0_MON6_MODEA_FGSTATE),
            CheckpointReport(CheckpointId=501), Delay(10),
            # Note: Exm will not actually inform about the FG state since the supervision config stays the same
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=FG0_MON6_MODEB_FGSTATE),
            CheckpointReport(CheckpointId=502), Delay(10),
        ])
        dlt.clear_list()
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_RUNNING], count=2, count_behavior=CountBehavior.EXACT)
        assert wait_for_matches(dlt, ['logsv_prc0_prt0_501_502 ', 'OK'])
        time.sleep(1)
        assert not wait_for_matches(dlt, ['logsv_prc0_prt0_501_502 ', 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['logsv_prc0_prt0_501_502 ', 'EXPIRED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['logsv_prc0_prt0_501_502 ', 'DEACTIVATED'], timeout_seconds=1)

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_fgstatechange_expired(self, get_ted_facade, get_dlt):
        """Test for function group state change in expired state of logical supervision.

        .. test_spec:: test_logical_fgstatechange_expired
            :id: TS_BINARY_LOGICAL_FGSTATE_CONTINUATION_EXPIRED
            :status: accepted
            :tests:
                SWS_PHM_00243,
                TPS_MANI_03633,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Logical Supervision Status EXPIRED is maintained over FG State changes**
            Note: The negative test case is already addressed by :need:`TS_BINARY_MODE_DEPENDENCY_FGSTATECHANGE_CONFIGCHANGE`

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_501_502
                    :end-before: end_logsv_prc0_prt0_501_502

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_501_502_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_501_502
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_2 <bt_config_gsv_2>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    - Process is started in a FGState with Logical Supervision configured
                    - Report correct initial checkpoint, moving the logical supervision to OK
                    - Report wrong next checkpoint, moving the logical supervision to EXPIRED
                    - FGState changes to a FG state where the logical supervision is configured as well

                **Expected Result:**
                    - Logical Supervision ( logsv_prc0_prt0_501_502 ) moves to EXPIRED due to wrong initial checkpoint
                    - Logical Supervision ( logsv_prc0_prt0_501_502 ) is still EXPIRED after move to another FG state with \
                        same supervision configuration
        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON6_MODEA_FGSTATE),
            CheckpointReport(CheckpointId=501),
            Delay(10),
            CheckpointReport(CheckpointId=501),
            # Note: Exm will not actually inform about the FG state since the supervision config stays the same
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=FG0_MON6_MODEB_FGSTATE),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING], count=2, count_behavior=CountBehavior.EXACT)

        assert wait_for_matches(dlt, ['logsv_prc0_prt0_501_502 ', 'EXPIRED'])
        time.sleep(1)

        # Verify that only one transition from OK->EXPIRED occurred and no additional transition between those states
        messages = dlt.get_list()
        assert not check_dlt_messages(messages, ['logsv_prc0_prt0_501_502 ', 'DEACTIVATED'])
        ok_matches, ok_timestamps = check_dlt_messages_timestamps(messages, ['logsv_prc0_prt0_501_502 ', 'OK'])
        expired_matches, expired_timestamps = check_dlt_messages_timestamps(messages, ['logsv_prc0_prt0_501_502 ', 'EXPIRED'])
        assert ok_matches
        assert len(ok_timestamps) == 1
        assert expired_matches
        assert len(expired_timestamps) == 1
        assert ok_timestamps[0] < expired_timestamps[0]

    def start_and_fill_buffer_events(self, buffer_size:int):
        """Return the events to start the process and fill the buffer up to 100% capacity with checkpoints 501 and 502."""
        event_flow = []
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON6_MODEA_FGSTATE))
        remaining_buffer_size = buffer_size - 2 # Subtracting init/running events
        for _ in range(remaining_buffer_size // 2):
            event_flow.append(CheckpointReport(CheckpointId=501))
            event_flow.append(CheckpointReport(CheckpointId=502))
        return event_flow

    @pytest.mark.usefixtures('restart_ted')
    @pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=1000, config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_1000ms_small_logical_buffer').to_param()], indirect=True)
    def test_logical_buffer_size_usage(self, restart_phm, get_ted_facade, get_dlt):
        """Test for logical supervision's history buffer.

        .. test_spec:: test_logical_buffer_size_usage
            :id: TS_BINARY_LOGICAL_BUFFER_SIZE_USAGE
            :status: accepted
            :tests:
                SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Logical supervision is initialized with the buffer size that is specified in machine configuration.
            The buffer is filled 100%**

            Note: See test :any:`test_logical_buffer_size_usage_overflow` where the buffer is overflowed by reporting
            a single additional checkpoint.

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_1000ms_small_logical_buffer
                    :end-before: end_machine_1000ms_small_logical_buffer

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_501_502
                    :end-before: end_logsv_prc0_prt0_501_502

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_501_502_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_501_502
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_2 <bt_config_gsv_2>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                    - Machine configuration with logical supervision buffer size is loaded
                2. Get TED interface
                3. Setup and trigger event flow:
                    - Process is started in FG state FG0_MON6_MODEA_FGSTATE with logical logsv_prc0_prt0_501_502 active
                    - Report checkpoints to fill 100% of the configured buffer size

                **Expected Result:**
                    - Machine configuration is loaded with expected logical buffer size
                    - Initially, logsv_prc0_prt0_501_502 is in OK state
                    - No buffer overflow occurs as buffer size is not exceeded

        """
        restart_messages, _ = restart_phm
        buffer_size = 20

        # 1
        assert check_dlt_messages(restart_messages, ['Logical Supervision buffer size', str(buffer_size)])

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Verify that no overflow occurs when buffer size is not exceeded
        events = self.start_and_fill_buffer_events(buffer_size)
        ted.setup(events)
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, ['logsv_prc0_prt0_501_502 ', 'OK'])
        assert not wait_for_matches(dlt, ['logsv_prc0_prt0_501_502 ', 'EXPIRED', 'due to data loss'], timeout_seconds=2)

    @pytest.mark.usefixtures('restart_ted')
    @pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=1000, config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_1000ms_small_logical_buffer').to_param()], indirect=True)
    def test_logical_buffer_size_usage_overflow(self, restart_phm, get_ted_facade, get_dlt):
        """Test for logical supervision's history buffer overflow.

        .. test_spec:: test_logical_buffer_size_usage_overflow
            :id: TS_BINARY_LOGICAL_BUFFER_SIZE_USAGE_OVERFLOW
            :status: accepted
            :tests:
                SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Logical supervision is initialized with the buffer size that is specified in machine configuration.
            The buffer is overflowed by reporting one additional checkpoint beyond the buffer capacity**

            Note: See test :any:`test_logical_buffer_size_usage` where the buffer does not overflow by reporting
            one less checkpoint.

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_1000ms_small_logical_buffer
                    :end-before: end_machine_1000ms_small_logical_buffer

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_501_502
                    :end-before: end_logsv_prc0_prt0_501_502

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_501_502_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_501_502
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_2 <bt_config_gsv_2>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                    - Machine configuration with logical supervision buffer size is loaded
                2. Get TED interface
                3. Setup and trigger event flow:
                    - Process is started in FG state FG0_MON6_MODEA_FGSTATE with logical logsv_prc0_prt0_501_502 active
                    - Report checkpoints to fill 100% of the configured buffer size
                    - Report one additional checkpoint

                **Expected Result:**
                    - Machine configuration is loaded with expected logical buffer size
                    - logsv_prc0_prt0_501_502 moves to expired after history buffer overflow when buffer size is exceeded

        """
        restart_messages, _ = restart_phm
        buffer_size = 20

        # 1
        assert check_dlt_messages(restart_messages, ['Logical Supervision buffer size', str(buffer_size)])

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Verify that overflow occurs when buffer size is exceeded
        events = self.start_and_fill_buffer_events(buffer_size)
        events.append(CheckpointReport(CheckpointId=501)) # Additional event overflows the buffer
        ted.setup(events)
        ted.start_flow()

        assert wait_for_matches(dlt, ['logsv_prc0_prt0_501_502 ', 'EXPIRED', 'due to data loss'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_one_process_crash_heal(self, get_ted_facade, get_dlt):
        """Test for crashing and healing of process in logical supervision with single process.

        .. test_spec:: test_logical_one_process_crash_heal
            :id: TS_BINARY_LOGICAL-ONE-PROCESS-CRASH-HEAL
            :status: accepted
            :tests:
                ASWS_HM_00252,
                ASWS_HM_00296,
                SWS_SAF_PHM_SUPERVISION_CONTINUES_AFTER_PROCESS_CRASHES_00041,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Logical Supervision is back in OK state after process restart after crash.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_511_517
                    :end-before: end_logsv_prc0_prt0_511_517

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_511_517_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_511_517
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    1. Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with logsv_prc0_prt0_511_517.
                    2. Report 511 which is an initial CP
                    3. Report 515 which is a wrong successor CP
                    4. Process crashes and gets restarted

                **Expected Result:**
                    1. Logical Supervision logsv_prc0_prt0_511_517 is in OK state.
                    2. Logical Supervision logsv_prc0_prt0_511_517 is in OK state.
                    3. Logical Supervision logsv_prc0_prt0_511_517 is in EXPIRED state.
                    4. Logical supervision logsv_prc0_prt0_511_517 is DEACTIVATED & immediately afterwards set to OK again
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
            CheckpointReport(CheckpointId=511),
            Delay(10),
            # Report wrong successor CP which leads to set supervision to EXPIRED
            CheckpointReport(CheckpointId=515),
            Delay(10),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
            Delay(10),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        flag_found, time_lsv_correct = wait_for_matches_timestamps(dlt, ['logsv_prc0_prt0_511_517 ', ' OK'], count=2, count_behavior=CountBehavior.EXACT)
        assert flag_found
        flag_found, time_lsv_expired = wait_for_matches_timestamps(dlt, ['logsv_prc0_prt0_511_517 ', ' EXPIRED'])
        assert flag_found
        flag_found, time_lsv_deactivated = wait_for_matches_timestamps(dlt, ['logsv_prc0_prt0_511_517 ', ' DEACTIVATED'])
        assert flag_found

        # Verify order of state changes according to expected result test steps
        assert (time_lsv_correct[0] <= time_lsv_expired[0])
        assert (time_lsv_expired[0] <= time_lsv_deactivated[0])
        assert (time_lsv_deactivated[0] <= time_lsv_correct[1])

    @pytest.mark.usefixtures('restart_phm','restart_ted','restart_second_ted')
    def test_logical_multiple_process_crash_heal(self, get_ted_facade, get_dlt):
        """Test for crashing and healing of process in logical supervision with multiple processes.

        .. test_spec:: test_logical_multiple_process_crash_heal
            :id: TS_BINARY_LOGICAL-MULTIPLE-PROCESS-CRASH-HEAL
            :status: accepted
            :tests:
                SWS_SAF_PHM_SUPERVISION_CONTINUES_AFTER_PROCESS_CRASHES_00041,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that logical supervision continues when one process has been crashed and supervision is back in OK state as soon as crashed process has been restarted**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prc1_prt0_526_528
                    :end-before: end_logsv_prc0_prc1_prt0_526_528

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prc1_prt0_526_528_graph.puml
                    :align: center
                    :caption: logsv_prc0_prc1_prt0_526_528
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_2 <bt_config_gsv_2>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    1. Process 0 is started in FG state FG0_MON6_MODEA_FGSTATE which is configured with logsv_prc0_prc1_prt0_526_528.
                    2. Process 1 is started in FG state FG0_MON6_MODEA_FGSTATE which is configured with logsv_prc0_prc1_prt0_526_528.
                    3. scp_log_se0_ex0_prc0_prt0_526 and scp_log_se0_ex0_prc0_prt0_527 checkpoint is reported from process 0
                    4. Process 1 crashes
                    5. Process 0 reports checkpoint scp_log_se0_ex0_prc0_prt0_526, which is no valid successor for scp_log_se0_ex0_prc0_prt0_527
                    6. Process gets restarted

                **Expected Result:**
                    1. -
                    2. Logical Supervision logsv_prc0_prc1_prt0_526_528 is in OK state.
                    3. No logsv_prc0_prc1_prt0_526_528 state change
                    4. No logsv_prc0_prc1_prt0_526_528 state change
                    5. logsv_prc0_prc1_prt0_526_528 is in EXPIRED state.
                    6. logsv_prc0_prc1_prt0_526_528 is DEACTIVATED & immediately afterwards set to OK again

        """
        # 1
        # see input fixtures

        # 2
        ted_process0 : TedFacade = get_ted_facade
        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted_process0.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON6_MODEA_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON6_MODEA_FGSTATE),
            Delay(5),
            CheckpointReport(CheckpointId=526),
            Delay(10),
            CheckpointReport(CheckpointId=527),
            Delay(10),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_TERMINATED], fgStatePath=FG0_MON6_MODEA_FGSTATE),
            Delay(10),
            CheckpointReport(CheckpointId=526),
            Delay(10),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON6_MODEA_FGSTATE),
            Delay(10),
        ])
        ted_process0.start_flow()


        # Expected Result:
        flag_found, time_dsv_correct = wait_for_matches_timestamps(dlt, ['logsv_prc0_prc1_prt0_526_528 ', ' OK'], count = 2)
        assert flag_found

        flag_found, time_process1_crashed = wait_for_matches_timestamps(dlt, ['Process with Id 19 changed state FG 8 PS 5'])
        assert flag_found

        flag_found, time_dsv_expired = wait_for_matches_timestamps(dlt, ['logsv_prc0_prc1_prt0_526_528 ', ' EXPIRED'])
        assert flag_found

        flag_found, time_process1_recovered = wait_for_matches_timestamps(dlt, ['Process with Id 19 changed state FG 8 PS 3'], count = 2)
        assert flag_found

        flag_found, time_dsv_deactivated = wait_for_matches_timestamps(dlt, ['logsv_prc0_prc1_prt0_526_528 ', ' DEACTIVATED'])
        assert flag_found

        assert (time_dsv_correct[0] <= time_process1_crashed[0])
        assert (time_process1_crashed[0] <= time_dsv_expired[0])
        assert (time_dsv_expired[0] <= time_process1_recovered[1])
        assert (time_process1_recovered[0] <= time_dsv_deactivated[0])
        assert (time_dsv_deactivated[0] <= time_dsv_correct[1])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    @pytest.mark.parametrize('restart_phm',
                            [PhmParams(cycle_time=10,
                                        config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_10ms_large_supervision_buffer')
                                        .to_param()],
                            indirect=True)
    def test_logical_boundary_max(self, get_ted_facade, get_dlt):
        """Test for maximum nodes in logical graph.

        .. test_spec:: test_logical_boundary_max
            :id: TS_BINARY_LOGICAL-BOUNDARY-MAX
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify successful and unsuccessful Logical Supervision for large graphs**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/PhmContributions_TestFramework_logical_max_boundary.arxml
                    :language: html
                    :start-after: begin_lsv_prc0_prt2_400_499_max_boundary
                    :end-before: end_lsv_prc0_prt2_400_499_max_boundary

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_lsv_prc0_prt2_400_499_max_boundary_graph.puml
                    :align: center
                    :caption: lsv_prc0_prt2_400_499_max_boundary
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_8_prc0_boundary <bt_config_gsv_8_prc0_boundary>`.

                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_10ms_large_supervision_buffer
                    :end-before: end_machine_10ms_large_supervision_buffer

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    1. Process is started in FG state FG0_MON13_FGSTATE which is configured with lsv_prc0_prt2_400_499_max_boundary.
                    2. Report checkpoints 400-499 (successful logical supervision)
                    3. Report checkpoints 400-449 (successful logical supervision)
                    4. Report checkpoints 412 (invalid transition, expired logical supervision)

                **Expected Result:**
                    1. Logical Supervision lsv_prc0_prt2_400_499_max_boundary is in OK state.
                    2. Logical Supervision lsv_prc0_prt2_400_499_max_boundary is in OK state.
                    3. Logical Supervision lsv_prc0_prt2_400_499_max_boundary is in OK state.
                    4. Logical supervision lsv_prc0_prt2_400_499_max_boundary moves in EXPIRED state, due to invalid transition 449 to 412
        """

        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade
        dlt: pytatoo.dlt.DltReader = get_dlt

        # 3
        # 3.1
        events = [ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON13_FGSTATE)]
        # 3.2
        for cp_id in range(400, 500):
            events.append(CheckpointReport(CheckpointId=cp_id, instanceSpecifier=PHMTEST0_PROTOTYPE2_SPECIFIER))
        ted.setup(events)
        ted.start_flow()

        assert wait_for_matches(dlt, ['lsv_prc0_prt2_400_499_max_boundary ', ' OK'])
        assert not wait_for_matches(dlt, ['lsv_prc0_prt2_400_499_max_boundary ', ' EXPIRED'], timeout_seconds=5)

        events = []
        # 3.3
        for cp_id in range(400, 450):
            events.append(CheckpointReport(CheckpointId=cp_id, instanceSpecifier=PHMTEST0_PROTOTYPE2_SPECIFIER))
        # 3.4 Inject invalid checkpoint transition: 449->412
        events.append(CheckpointReport(CheckpointId=412, instanceSpecifier=PHMTEST0_PROTOTYPE2_SPECIFIER))
        ted.setup(events)
        ted.start_flow()

        assert wait_for_matches(dlt, ['lsv_prc0_prt2_400_499_max_boundary ', ' OK'])
        assert wait_for_matches(dlt, ['lsv_prc0_prt2_400_499_max_boundary ', ' EXPIRED', '449 to 412'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_multiple_initial_final_nodes(self, get_ted_facade, get_dlt):
        """Test for multiple initial nodes and multiple final nodes in logical supervision.

        .. test_spec:: test_logical_multiple_initial_final_nodes
            :id: TS_BINARY_LOGICAL-MULTIPLE-INITIAL-FINAL-NODES
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Logical Supervision graph is activated for any of multiple initial nodes and deactivated for any
            of multiple final nodes**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_511_517
                    :end-before: end_logsv_prc0_prt0_511_517

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_511_517_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_511_517
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with logsv_prc0_prt0_511_517.
                    - Report valid sequence of checkpoints, starting at initial node 516, finish at final node 517
                    - Report valid sequence of checkpoints, starting at initial node 511, finish at final node 513
                    - Report valid sequence of checkpoints, starting at initial node 512, finish at final node 513
                    - Report valid sequence of checkpoints, starting at initial node 511, finish at final node 515
                    - Report invalid sequence of checkpoints, starting at initial node 516, invalid transition to 512

                    **Expected Result:**
                        - Logical Supervision 'logsv_prc0_prt0_511_517' starts in OK state
                        - Logical Supervision 'logsv_prc0_prt0_511_517' stays in OK state for valid sequence of checkpoints
                        - Logical Supervision 'logsv_prc0_prt0_511_517' moves to EXPIRED for invalid transition 516->512

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReportInLoop(checkpoints=[516, 517]),
            CheckpointReportInLoop(checkpoints=[511, 512, 513]),
            CheckpointReportInLoop(checkpoints=[512, 513]),
            CheckpointReportInLoop(checkpoints=[511, 514, 515]),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to OK'])
        assert not wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to EXPIRED'], timeout_seconds=2)

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReportInLoop(checkpoints=[516, 512]),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, ['Logical Supervision ( logsv_prc0_prt0_511_517 ) switched to EXPIRED', '516 to 512'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_logical_reset_graph_on_deactivation(self, get_ted_facade, get_dlt):
        """Test for reset of logical supervision's graph.

        .. test_spec:: test_logical_reset_graph_on_deactivation
            :id: TS_BINARY_LOGICAL-RESET-GRAPH-ON-DEACTIVATION
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Logical Supervision graph is reset when deactivated**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_501_502
                    :end-before: end_logsv_prc0_prt0_501_502

                .. uml:: ../../framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logsv_prc0_prt0_501_502_graph.puml
                    :align: center
                    :caption: logsv_prc0_prt0_501_502
                    :scale: 80%

                For the configuration of checkpoint transitions, see :ref:`Global Supervision gsv_2 <bt_config_gsv_2>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON6_MODEA_FGSTATE which is configured with logsv_prc0_prt0_501_502.
                    - Report initial checkpoint (501) 2 times, moving the logical supervision to EXPIRED (graph active, invalid transition)
                    - Terminate process
                    - Process is started in FG state FG0_MON6_MODEA_FGSTATE which is configured with logsv_prc0_prt0_501_502.
                    - Report valid sequence of checkpoints, starting at initial node 501, finish at final node 502

                    **Expected Result:**
                        - Logical Supervision 'logsv_prc0_prt0_501_502' starts in OK state
                        - Logical Supervision 'logsv_prc0_prt0_501_502' moves to EXPIRED due to invalid transition
                        - Logical Supervision 'logsv_prc0_prt0_501_502' moves to DEACTIVATED
                        - Logical Supervision 'logsv_prc0_prt0_501_502' moves to OK and does not switch to EXPIRED
        """

        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON6_MODEA_FGSTATE),
            CheckpointReportInLoop(checkpoints=[501, 501]),
        ])
        ted.start_flow()
        assert wait_for_matches(dlt, ['logsv_prc0_prt0_501_502 ', ' OK'])
        assert wait_for_matches(dlt, ['logsv_prc0_prt0_501_502 ', ' EXPIRED'])

        ted.setup([ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING], fgStatePath=FG0_MON6_MODEA_FGSTATE)])
        ted.start_flow()
        assert wait_for_matches(dlt, ['logsv_prc0_prt0_501_502 ', ' DEACTIVATED'])

        dlt.clear_list()

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON6_MODEA_FGSTATE),
            CheckpointReportInLoop(checkpoints=[501, 502]),
        ])
        ted.start_flow()
        assert wait_for_matches(dlt, ['logsv_prc0_prt0_501_502 ', ' OK'], count=1, count_behavior=CountBehavior.EXACT)
        assert not wait_for_matches(dlt, ['logsv_prc0_prt0_501_502 ', ' EXPIRED'], timeout_seconds=2)
