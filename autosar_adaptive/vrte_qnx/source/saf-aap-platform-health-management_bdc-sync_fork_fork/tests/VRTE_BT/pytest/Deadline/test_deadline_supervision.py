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
"""Test for deadline supervision.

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
    wait_for_matches,
    wait_for_matches_timestamps,
)
from tools.ted_facade.ted_facade import (
    PHMTEST0_PROTOTYPE1_SPECIFIER,
    CheckpointReport,
    Delay,
    ProcessEvents,
    TedFacade,
)
from tools.tester_daemon_com.ted_exm_plugin import (
    FG0_MON1_INIT_FGSTATE,
    FG0_MON7_MODEA_FGSTATE,
    FG0_MON7_MODEB_FGSTATE,
    FG0_MON9_CFG1_FGSTATE,
    FG0_MON12_FGSTATE,
    LOG_PROC_INITIALIZING,
    LOG_PROC_RUNNING,
    LOG_PROC_STARTING,
    PHMTEST_0_PROCESS,
    PHMTEST_1_PROCESS,
    PHMTEST_3_PROCESS,
    PROC_INITIALIZING,
    PROC_RUNNING,
    PROC_STARTING,
    PROC_TERMINATED,
)


class TestDeadlineSupervision:
    """Test specification of deadline supervision.

    .. test_spec:: TestDeadlineSupervision
        :id: TS_BINARY_QUAL_DEADLINE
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

        Boundaries for the deadline supervision behavior are covered exhaustively on unit test level (refer to :need:`TS_UT_SUPERVISION-DEADLINE`), while boundaries of the configuration values are covered in Factory SCT (:need:`TS_CT_FACTORY`).
        On binary level, boundaries for the core functionality of deadline supervision are exercised. This includes reasonable minimum and maximum values for minDeadline and maxDeadline.

        +------------------------+-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Feature                | Requirements                                                          | Equivalence classes                                        | Test                                                                                                     |
        +========================+=======================================================================+============================================================+==========================================================================================================+
        | Successful             | :need:`ASWS_HM_00294`, :need:`TPS_MANI_03511`,                        | 0 < *minDeadline* <= **target checkpoint**                 | | :any:`test_deadline_ok`                                                                                |
        | supervision            | :need:`TPS_MANI_03509`                                                | <= *maxDeadline* < UINT32_MAX                              | | Boundary test for high values: :any:`test_deadline_boundary_max`,                                      |
        |                        |                                                                       |                                                            |   :any:`test_deadline_boundary_max_negative`                                                             |
        |                        |                                                                       |                                                            | |    - *minDeadline*: 9000ms                                                                             |
        |                        |                                                                       |                                                            | |    - *maxDeadline*: 10000ms                                                                            |
        |                        |                                                                       |                                                            | |    - **targetCheckpoint** : [9001ms, 9990ms] (valid), [8990ms, 10010ms] (invalid)                      |
        |                        |                                                                       |                                                            |                                                                                                          |
        |                        |                                                                       |                                                            | | Boundary test for low values: :any:`test_deadline_boundary_min`,                                       |
        |                        |                                                                       |                                                            |   :any:`test_deadline_boundary_min_negative`                                                             |
        |                        |                                                                       |                                                            | |    - *minDeadline*: 1ms                                                                                |
        |                        |                                                                       |                                                            | |    - *maxDeadline*: 3ms                                                                                |
        |                        |                                                                       |                                                            | |    - **targetCheckpoint** : [1ms] (valid), [4ms] (invalid)                                             |
        |                        +-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`TPS_MANI_03574`                                                | 0 < *minDeadline* <= **target checkpoint**                 | :any:`test_deadline_no_max`                                                                              |
        |                        |                                                                       | (maxDeadline disabled)                                     |                                                                                                          |
        |                        +-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`TPS_MANI_03573`                                                | 0 <= **target checkpoint** <= *maxDeadline*                | :any:`test_deadline_no_min`                                                                              |
        |                        |                                                                       | (minDeadline disabled)                                     |                                                                                                          |
        |                        +-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`ASWS_HM_00354`                                                 | Report target checkpoint without source checkpoint         | :any:`test_deadline_consecutive_target`                                                                  |
        |                        +-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`ASWS_HM_00299`, :need:`TPS_MANI_03503`                         | Report checkpoint that is neither the configured source    | :any:`test_deadline_neither_source_target`                                                               |
        |                        |                                                                       | nor target checkpoint                                      | :any:`test_deadline_different_processes`                                                                 |
        +------------------------+-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Expired                | :need:`ASWS_HM_00228`                                                 | **target checkpoint** > *maxDeadline*                      | :any:`test_deadline_max_error`                                                                           |
        | Supervision            +-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`ASWS_HM_00294`                                                 | **target checkpoint** < *minDeadline*                      | :any:`test_deadline_min_error`                                                                           |
        |                        +-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`ASWS_HM_00229`                                                 | >=2 x source checkpoint reported before target checkpoint  | :any:`test_deadline_consecutive_source`                                                                  |
        |                        +-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028`    | history buffer configuration & overflow                    | :any:`test_deadline_buffer_size_usage`, :any:`test_deadline_buffer_size_usage_overflow`                  |
        +------------------------+-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Mode Dependency        | :need:`SWS_PHM_00243`                                                 | supervision disabled for mode / between modes              | :any:`test_deadline_fgstatechange_deactivated_ok`                                                        |
        |                        +-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        |                        | :need:`SWS_PHM_00243`, :need:`TPS_MANI_03633`                         | supervision enabled for mode / between modes               | :any:`test_deadline_fgstatechange_expired` , :any:`test_deadline_fgstatechange_deactivated_ok`           |
        +------------------------+-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Process crash          | :need:`SWS_SAF_PHM_SUPERVISION_CONTINUES_AFTER_PROCESS_CRASHES_00041` | - supervision is healed upon crashed process restart       | :any:`test_deadline_multiple_process_crash_heal`                                                         |
        |                        |                                                                       | - supervision continues upon process crash                 | :any:`test_deadline_one_process_crash_heal`                                                              |
        +------------------------+-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+

        .. note::
            - Configuration values are highlighted in *italic* while runtime values are highlighted in **bold**
            - Configuration of checkpoint transitions can be found at :ref:`Binary Test Configuration<bt_config>`

    """

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_deadline_ok(self, get_ted_facade, get_dlt):
        """Test for OK result of deadline supervision.

        .. test_spec:: test_deadline_ok
            :id: TS_BINARY_DEADLINE-OK
            :status: accepted
            :tests:
                ASWS_HM_00294,
                TPS_MANI_03511,
                TPS_MANI_03509,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Note** TPS_MANI_03511 and TPS_MANI_03509 are on purpose only linked to one deadline supervision test.
            The selection of this single deadline supervision test is unimportant.

            **Verify that deadline supervision is OK, with initial and final checkpoints reported on time with correct
            configuration.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_301_302
                    :end-before: end_dsv_prc0_prt0_301_302

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON7_MODEA_FGSTATE which is configured with dsv_prc0_prt0_301_302.
                    - Correct Deadline, report target checkpoint 20ms after source

                **Expected Result:**
                    - Deadline Supervision dsv_prc0_prt0_301_302 correct (OK)

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON7_MODEA_FGSTATE),
            # Correct Deadline
            CheckpointReport(CheckpointId=301), Delay(20),
            CheckpointReport(CheckpointId=302), Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_301_302 ', ' OK'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_deadline_max_error(self, get_ted_facade, get_dlt):
        """Test for maximum deadline error in deadline supervision.

        .. test_spec:: test_deadline_max_error
            :id: TS_BINARY_DEADLINE-MAX-ERROR
            :status: accepted
            :tests:
                ASWS_HM_00228,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Deadline Supervision expires when target checkpoint is not reached until maxDeadline.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_301_302
                    :end-before: end_dsv_prc0_prt0_301_302

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON7_MODEA_FGSTATE which is configured with dsv_prc0_prt0_301_302.
                    - Correct Deadline, report target checkpoint 20ms after source
                    - Failing MaxDeadline, report target checkpoint 110ms after source

                **Expected Result:**
                    - Deadline Supervision dsv_prc0_prt0_301_302 is activated (OK)
                    - Deadline Supervision dsv_prc0_prt0_301_302 incorrect (EXPIRED)

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON7_MODEA_FGSTATE),
            # Correct Deadline
            CheckpointReport(CheckpointId=301), Delay(20),
            CheckpointReport(CheckpointId=302), Delay(10),
            # Failing MaxDeadline
            CheckpointReport(CheckpointId=301), Delay(110),
            CheckpointReport(CheckpointId=302), Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_301_302 ', ' OK'])
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_301_302 ', ' EXPIRED', 'maximum deadline'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_deadline_min_error(self, get_ted_facade, get_dlt):
        """Test for minimum deadline error in deadline supervision.

        .. test_spec:: test_deadline_min_error
            :id: TS_BINARY_DEADLINE-MIN-ERROR
            :status: accepted
            :tests:
                ASWS_HM_00294,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that Deadline supervision expires when target checkpoint is reported before minDeadline.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_301_302
                    :end-before: end_dsv_prc0_prt0_301_302

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON7_MODEA_FGSTATE which is configured with dsv_prc0_prt0_301_302.
                    - Correct Deadline, report target checkpoint 20ms after source
                    - Failing MinDeadline, report target checkpoint 1ms after source

                **Expected Result:**
                    - Deadline Supervision dsv_prc0_prt0_301_302 correct (OK)
                    - Deadline Supervision dsv_prc0_prt0_301_302 incorrect (EXPIRED)

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON7_MODEA_FGSTATE),
            # Correct Deadline
            CheckpointReport(CheckpointId=301), Delay(20),
            CheckpointReport(CheckpointId=302), Delay(10),
            # Failing MinDeadline
            CheckpointReport(CheckpointId=301), Delay(1),
            CheckpointReport(CheckpointId=302), Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_301_302 ', ' OK'])
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_301_302 ', ' EXPIRED', 'minimum deadline'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_deadline_no_max(self, get_ted_facade, get_dlt):
        """Test for disabled evaluation of maximum deadline in deadline supervision.

        .. test_spec:: test_deadline_no_max
            :id: TS_BINARY_DEADLINE-NO-MAX
            :status: accepted
            :tests:
                TPS_MANI_03574,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that in the case that maxDeadline is set to infinity seconds and all checkpoints are reported
            after minDeadline, deadline supervision is successful.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt1_303_304
                    :end-before: end_dsv_prc0_prt1_303_304

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with dsv_prc0_prt1_303_304.
                    - Report target checkpoint after 11s

                **Expected Result:**
                    - Deadline Supervision dsv_prc0_prt1_303_304 correct (OK)

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            # Ignored MaxDeadline
            CheckpointReport(CheckpointId=303,instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER),
            Delay(11000),
            CheckpointReport(CheckpointId=304,instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER),
            Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['dsv_prc0_prt1_303_304', ' OK'])
        assert not wait_for_matches(dlt, ['dsv_prc0_prt1_303_304', ' EXPIRED'], timeout_seconds=12, step_seconds=1)

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_deadline_no_min(self, get_ted_facade, get_dlt):
        """Test for disabled evaluation of minimum deadline in deadline supervision.

        .. test_spec:: test_deadline_no_min
            :id: TS_BINARY_DEADLINE-NO-MIN
            :status: accepted
            :tests:
                TPS_MANI_03573,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that deadline supervision status doesn't fail if the target checkpoint is reported immediately
            after the source checkpoint, i.e. when minDeadline is configured as 0 second.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc1_prt0_301_302
                    :end-before: end_dsv_prc1_prt0_301_302

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE which is configured with dsv_prc1_prt0_301_302.
                    - Simulate MinDeadline (actual deadline = 0)

                **Expected Result:**
                    - Deadline Supervision dsv_prc1_prt0_301_302 is OK
                    - Deadline Supervision dsv_prc1_prt0_301_302 correct

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            # Ignored MinDeadline
            CheckpointReport(CheckpointId=301), Delay(0),
            CheckpointReport(CheckpointId=302), Delay(10),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['dsv_prc1_prt0_301_302', ' OK'])
        assert not wait_for_matches(dlt, ['dsv_prc1_prt0_301_302', ' EXPIRED'], timeout_seconds=3)

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_deadline_consecutive_source(self, get_ted_facade, get_dlt):
        """Test for consecutive source checkpoints in deadline supervision.

        .. test_spec:: test_deadline_consecutive_source
            :id: TS_BINARY_DEADLINE-CONSECUTIVE-SOURCE
            :status: accepted
            :tests:
                ASWS_HM_00229,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that the deadline supervision expires when source checkpoint is reported twice consecutively.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_301_302
                    :end-before: end_dsv_prc0_prt0_301_302

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON7_MODEA_FGSTATE which is configured with dsv_prc0_prt0_301_302.
                    - Report second source checkpoint 40ms after the first source checkpoint

                **Expected Result:**
                    - Deadline Supervision dsv_prc0_prt0_301_302 is OK
                    - Deadline Supervision dsv_prc0_prt0_301_302 incorrect (EXPIRED)

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON7_MODEA_FGSTATE),
            # Missing Target checkpoint
            CheckpointReport(CheckpointId=301), Delay(40),
            CheckpointReport(CheckpointId=301), Delay(20),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_301_302 ', ' OK'])
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_301_302 ', ' EXPIRED', 'source', 'consecutively'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_deadline_consecutive_target(self, get_ted_facade, get_dlt):
        """Test for consecutive target checkpoints in deadline supervision.

        .. test_spec:: test_deadline_consecutive_target
            :id: TS_BINARY_DEADLINE-CONSECUTIVE-TARGET
            :status: accepted
            :tests:
                ASWS_HM_00354,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that the deadline supervision does not expire when target checkpoints are reported before source
            checkpoint.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_301_302
                    :end-before: end_dsv_prc0_prt0_301_302

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON7_MODEA_FGSTATE which is configured with dsv_prc0_prt0_301_302.
                    - Report Target checkpoint 1 time
                    - Correct Deadline (Source and Target)
                    - Report Target checkpoint 4 times
                    - Correct Deadline (Source and Target)

                **Expected Result:**
                    - Deadline Supervision dsv_prc0_prt0_301_302 is OK
                    - Deadline Supervision dsv_prc0_prt0_301_302 does NOT switch to incorrect
                    - Note: Correct cannot be checked, only the healing (incorrect -> correct) can be verified.

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON7_MODEA_FGSTATE),
            # Report Target checkpoint 1 time
            CheckpointReport(CheckpointId=302), Delay(20),
            # Correct Deadline (Source and Target)
            CheckpointReport(CheckpointId=301), Delay(20),
            CheckpointReport(CheckpointId=302), Delay(20),
            # Report Target checkpoint 4 times
            CheckpointReport(CheckpointId=302), Delay(20),
            CheckpointReport(CheckpointId=302), Delay(20),
            CheckpointReport(CheckpointId=302), Delay(20),
            CheckpointReport(CheckpointId=302), Delay(20),
            # Correct Deadline (Source and Target)
            CheckpointReport(CheckpointId=301), Delay(20),
            CheckpointReport(CheckpointId=302), Delay(20),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_301_302 ', ' OK'])
        assert not wait_for_matches(dlt, ['dsv_prc0_prt0_301_302 ', ' EXPIRED'], timeout_seconds=3)

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_deadline_neither_source_target(self, get_ted_facade, get_dlt):
        """Test for ignored checkpoints in deadline supervision.

        .. test_spec:: test_deadline_neither_source_target
            :id: TS_BINARY_DEADLINE-NEITHER-SOURCE-TARGET
            :status: accepted
            :tests:
                ASWS_HM_00299,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that the deadline supervision is unaffected by checkpoints which are neither source nor target
            checkpoints.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_301_302
                    :end-before: end_dsv_prc0_prt0_301_302

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON7_MODEA_FGSTATE which is configured with dsv_prc0_prt0_301_302.
                    - Report checkpoints of the same Supervised Entity which are neither Source nor Target

                **Expected Result:**
                    - Deadline Supervision dsv_prc0_prt0_301_302 does NOT switch to incorrect

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Configuration for dsv_prc0_prt0_301_302:
        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON7_MODEA_FGSTATE),
            # Report checkpoints of the same Supervised Entity which are neither Source nor Target
            CheckpointReport(CheckpointId=204), Delay(110),
            CheckpointReport(CheckpointId=304), Delay(110),
            CheckpointReport(CheckpointId=404), Delay(110),
        ])
        ted.start_flow()

        # Expected Result:
        assert not wait_for_matches(dlt, ['dsv_prc0_prt0_301_302 ', ' EXPIRED'], timeout_seconds=3)

    @pytest.mark.usefixtures('restart_phm','restart_ted','restart_second_ted')
    def test_deadline_different_processes(self, get_ted_facade, get_second_ted_facade, get_dlt):
        """Test for tracking of reported checkpoints with supervised entity in deadline supervision.

        .. test_spec:: test_deadline_different_processes
            :id: TS_BINARY_DEADLINE-DIFFERENT-PROCESSES
            :status: accepted
            :tests:
                TPS_MANI_03503,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that deadline supervision does not report failure when checkpoints which are configured for supervised
            entity of another process are reported.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_301_302
                    :end-before: end_dsv_prc0_prt0_301_302

                For the full configuration, see :ref:`Global Supervision gsv_3 <bt_config_gsv_3>`

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc1_prt0_301_302
                    :end-before: end_dsv_prc1_prt0_301_302

                For the full configuration, see :ref:`Global Supervision gsv_1 <bt_config_gsv_1>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface for process0
                3. Setup and trigger checkpoint flow for the first process (librb_phmtest_process_0):
                    - Process0 is started in FG state FG0_MON7_MODEA_FGSTATE which is configured with dsv_prc0_prt0_301_302.
                    - Failing MaxDeadline

                **Expected Result:**
                    - Deadline Supervision dsv_prc0_prt0_301_302 correct (OK)
                    - Deadline Supervision dsv_prc0_prt0_301_302 incorrect (EXPIRED)
                    - Deadline Supervision dsv_prc1_prt0_301_302 is inactive.

                4. Get TED interface for process1
                5. Setup and trigger checkpoint flow for the second process (librb_phmtest_process_1):
                    - Process1 is started in FG state FG0_MON1_INIT_FGSTATE which is configured with dsv_prc1_prt0_301_302.
                    - Failing MaxDeadline

                **Expected Result:**
                    - Deadline Supervision dsv_prc1_prt0_301_302 correct (OK)
                    - Deadline Supervision dsv_prc1_prt0_301_302 incorrect (EXPIRED)
                    - Deadline Supervision dsv_prc0_prt0_301_302 is inactive.

        """
        # 1
        # see input fixtures

        # 2
        ted_process0 : TedFacade = get_ted_facade

        dlt: pytatoo.dlt.DltReader = get_dlt

        # 3. Setup and trigger checkpoint flow for the first process (process_0):
        ted_process0.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON7_MODEA_FGSTATE),
            # Failing MaxDeadline
            CheckpointReport(CheckpointId=301), Delay(110),
            CheckpointReport(CheckpointId=302), Delay(10),
        ])
        ted_process0.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_301_302 ', ' OK'])
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_301_302 ', ' EXPIRED', 'maximum deadline'])
        assert not wait_for_matches(dlt, ['dsv_prc1_prt0_301_302 '], timeout_seconds=1)

        # 4
        ted_process1 : TedFacade = get_second_ted_facade

        # 5. Setup and trigger checkpoint flow for the second process (process_1):
        ted_process0.setup( [
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted_process1.setup( [
            # Failing MaxDeadline
            CheckpointReport(CheckpointId=301), Delay(1010),
            CheckpointReport(CheckpointId=302), Delay(10),
        ])
        dlt.clear_list()
        ted_process0.start_flow()
        ted_process1.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['dsv_prc1_prt0_301_302 ', ' OK'])
        assert wait_for_matches(dlt, ['dsv_prc1_prt0_301_302 ', ' EXPIRED', 'maximum deadline'])
        assert not wait_for_matches(dlt, ['dsv_prc0_prt0_301_302 '], timeout_seconds=1)

    @pytest.mark.usefixtures('restart_ted')
    def test_deadline_fgstatechange_deactivated_ok(self, restart_phm, get_ted_facade, get_dlt):
        """Test for state transition from deactivated to ok with function group state change in deadline supervision.

        .. test_spec:: test_deadline_fgstatechange_deactivated_ok
            :id: TS_BINARY_DEADLINE_FGSTATECHANGE_DEACTIVATED_OK
            :status: accepted
            :tests:
                SWS_PHM_00243,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Deadline Supervision maintains its OK and DEACTIVATED state across FG state changes**
            Note: The negative test case is already addressed by :need:`TS_BINARY_MODE_DEPENDENCY_FGSTATECHANGE_CONFIGCHANGE`

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_301_302
                    :end-before: end_dsv_prc0_prt0_301_302

                For the full configuration, see :ref:`Global Supervision gsv_3 <bt_config_gsv_3>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    * Start process in a FG State that has deadline supervision dsv_prc0_prt0_301_302 not configured
                    * Change FG State to a second state that also has deadline supervision dsv_prc0_prt0_301_302 not configured
                    * Change FG State to a FG state that has deadline supervision dsv_prc0_prt0_301_302 configured
                    * Initial checkpoint is reported
                    * Change FG State to a second FG state that also has deadline supervision dsv_prc0_prt0_301_302 configured
                    * Target checkpoint is reported in time

                **Expected Result:**
                    * Deadline Supervision dsv_prc0_prt0_301_302 is deactivated
                    * Deadline Supervision dsv_prc0_prt0_301_302 state does not change upon first FG state change
                    * Deadline Supervision dsv_prc0_prt0_301_302 state changes to OK upon second FG state change
                    * Deadline Supervision dsv_prc0_prt0_301_302 state stays OK upon third FG state change

        """
        # 1
        startup_messages, _ = restart_phm

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        non_supervising_fg_state1 = '/deadline/deactivated1'
        non_supervising_fg_state2 = '/deadline/deactivated2'
        event_flow = []
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=non_supervising_fg_state1))
        event_flow.append(CheckpointReport(CheckpointId=301))
        event_flow.append(Delay(20))
        # Note: Exm will not actually inform about the FG state since the supervision config stays the same
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=non_supervising_fg_state2))
        event_flow.append(CheckpointReport(CheckpointId=301))
        event_flow.append(Delay(20))

        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup(event_flow)
        ted.start_flow()

        # It is ensured by implementation that state is set to DEACTIVATED during construction
        assert check_dlt_messages(startup_messages, ['Successfully created', 'dsv_prc0_prt0_301_302'])
        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING], count=2, count_behavior=CountBehavior.EXACT)
        time.sleep(2)
        messages = dlt.get_list()
        assert not check_dlt_messages(messages, ['dsv_prc0_prt0_301_302 ', 'OK'])
        assert not check_dlt_messages(messages, ['dsv_prc0_prt0_301_302 ', 'EXPIRED'])

        event_flow = []
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=FG0_MON7_MODEA_FGSTATE))
        event_flow.append(CheckpointReport(CheckpointId=301))
        event_flow.append(Delay(80))
        # Note: Exm will not actually inform about the FG state since the supervision config stays the same
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=FG0_MON7_MODEB_FGSTATE))
        event_flow.append(CheckpointReport(CheckpointId=302))

        dlt.clear_list()
        ted.setup(event_flow)
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_RUNNING], count=2, count_behavior=CountBehavior.EXACT)
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_301_302 ', 'OK'])
        time.sleep(2)
        messages = dlt.get_list()
        assert not check_dlt_messages(messages, ['dsv_prc0_prt0_301_302 ', 'EXPIRED'])
        assert not check_dlt_messages(messages, ['dsv_prc0_prt0_301_302 ', 'DEACTIVATED'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_deadline_fgstatechange_expired(self, get_ted_facade, get_dlt):
        """Test for function group state change in expired state of deadline supervision.

        .. test_spec:: test_deadline_fgstatechange_expired
            :id: TS_BINARY_DEADLINE_FGSTATECHANGE_EXPIRED
            :status: accepted
            :tests:
                SWS_PHM_00243,
                TPS_MANI_03633,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Deadline Supervision maintains its EXPIRED state across FG state changes**
            Note: The negative test case is already addressed by :need:`TS_BINARY_MODE_DEPENDENCY_FGSTATECHANGE_CONFIGCHANGE`

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_301_302
                    :end-before: end_dsv_prc0_prt0_301_302

                For the full configuration, see :ref:`Global Supervision gsv_3 <bt_config_gsv_3>`.

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    * Start process in a FG State that has deadline supervision dsv_prc0_prt0_301_302 configured
                    * Report source checkpoint without target checkpoint, thus moving deadline supervision dsv_prc0_prt0_301_302 to EXPIRED
                    * Change FG State to a state where deadline supervision dsv_prc0_prt0_301_302 is configured as well
                    * Report source checkpoint again

                **Expected Result:**
                    * Deadline Supervision dsv_prc0_prt0_301_302 moves to EXPIRED state
                    * EXPIRED state is maintained after FG state change

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON7_MODEA_FGSTATE),
            CheckpointReport(CheckpointId=301),
            Delay(150),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_301_302 ', 'EXPIRED'])

        dlt.clear_list()
        ted.setup([
            # Note: Exm will not actually inform about the FG state since the supervision config stays the same
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=FG0_MON7_MODEB_FGSTATE),
            CheckpointReport(CheckpointId=301),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])

        time.sleep(2)

        # No further log regarding any state change of dsv_prc0_prt0_301_302
        messages = dlt.get_list()
        assert not check_dlt_messages(messages, ['dsv_prc0_prt0_301_302 ', 'OK'])
        assert not check_dlt_messages(messages, ['dsv_prc0_prt0_301_302 ', 'EXPIRED'])
        assert not check_dlt_messages(messages, ['dsv_prc0_prt0_301_302 ', 'DEACTIVATED'])

    @pytest.mark.usefixtures('restart_ted')
    @pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=1000, config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_1000ms_small_deadline_buffer').to_param()], indirect=True)
    def test_deadline_buffer_size_usage(self, restart_phm, get_ted_facade, get_dlt):
        """Test for deadline supervision's history buffer.

        .. test_spec:: test_deadline_buffer_size_usage
            :id: TS_BINARY_DEADLINE_BUFFER_SIZE_USAGE
            :status: accepted
            :tests:
                SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Deadline supervision is initialized with the buffer size that is specified in machine configuration.
            The buffer is filled 100%****

            Note: See test :any:`test_deadline_buffer_size_usage_overflow` where the buffer is overflowed by reporting
            a single additional checkpoint.

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                        :language: html
                        :start-after: begin_machine_1000ms_small_deadline_buffer
                        :end-before: end_machine_1000ms_small_deadline_buffer

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_301_302
                    :end-before: end_dsv_prc0_prt0_301_302

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                    - Machine configuration with deadline supervision buffer size is loaded

                2. Get TED interface
                3. Setup and trigger event flow:
                    - Process is started in FG state FG0_MON7_MODEA_FGSTATE with deadline dsv_prc0_prt0_301_302 active
                    - Report checkpoints to fill 100% of the configured buffer size

                **Expected Result:**
                    - Machine configuration is loaded with expected alive buffer size
                    - Initially dsv_prc0_prt0_301_302 is in state OK
                    - No buffer overflow occurs as buffer size is not exceeded

        """
        restart_messages, _ = restart_phm
        buffer_size = 20

        # 1
        assert check_dlt_messages(restart_messages, ['Deadline Supervision buffer size', str(buffer_size)])

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Verify that no overflow occurs when buffer size is not exceeded
        event_flow = []
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON7_MODEA_FGSTATE))
        remaining_buffer_size = buffer_size - 2 # Subtract init/running events
        for _ in range(remaining_buffer_size // 2):
            event_flow.append(CheckpointReport(CheckpointId=301))
            event_flow.append(CheckpointReport(CheckpointId=302))
        ted.setup(event_flow)
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_301_302 ', 'OK'])
        assert not wait_for_matches(dlt, ['dsv_prc0_prt0_301_302 ', 'EXPIRED', 'due to data loss'], timeout_seconds=2)

    @pytest.mark.usefixtures('restart_ted')
    @pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=1000, config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_1000ms_small_deadline_buffer').to_param()], indirect=True)
    def test_deadline_buffer_size_usage_overflow(self, restart_phm, get_ted_facade, get_dlt):
        """Test for deadline supervision's history buffer overflow.

        .. test_spec:: test_deadline_buffer_size_usage_overflow
            :id: TS_BINARY_DEADLINE_BUFFER_SIZE_USAGE_OVERFLOW
            :status: accepted
            :tests:
                SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Deadline supervision is initialized with the buffer size that is specified in machine configuration.
            The buffer is overflowed by reporting one additional checkpoint beyond the buffer capacity**

            Note: See test :any:`test_alive_buffer_size_usage` where the buffer does not overflow by reporting
            one less checkpoint.

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                        :language: html
                        :start-after: begin_machine_1000ms_small_deadline_buffer
                        :end-before: end_machine_1000ms_small_deadline_buffer

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_301_302
                    :end-before: end_dsv_prc0_prt0_301_302

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                    - Machine configuration with deadline supervision buffer size is loaded
                2. Get TED interface
                3. Setup and trigger event flow:
                    - Process is started in FG state FG0_MON7_MODEA_FGSTATE with deadline dsv_prc0_prt0_301_302 active
                    - Report checkpoints to fill 100% of the configured buffer size
                    - Report one additional checkpoint to overflow the buffer

                **Expected Result:**
                    - Machine configuration is loaded with expected alive buffer size
                    - dsv_prc0_prt0_301_302 moves to expired after history buffer overflow when buffer size is exceeded

        """
        restart_messages, _ = restart_phm
        buffer_size = 20

        # 1
        assert check_dlt_messages(restart_messages, ['Deadline Supervision buffer size', str(buffer_size)])

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Verify that overflow occurs when buffer size is exceeded
        event_flow = []
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON7_MODEA_FGSTATE))
        remaining_buffer_size = buffer_size - 2 # Subtract init/running events
        for _ in range(remaining_buffer_size // 2):
            event_flow.append(CheckpointReport(CheckpointId=301))
            event_flow.append(CheckpointReport(CheckpointId=302))
        event_flow.append(CheckpointReport(CheckpointId=301))
        ted.setup(event_flow)
        ted.start_flow()

        assert wait_for_matches(dlt, ['dsv_prc0_prt0_301_302 ', 'EXPIRED', 'due to data loss', 'History Buffer Overflow'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_deadline_one_process_crash_heal(self, get_ted_facade, get_dlt):
        """Test for crashing and healing of process in deadline supervision with single processes.

        .. test_spec:: test_deadline_one_process_crash
            :id: TS_BINARY_DEADLINE-ONE-PROCESS-CRASH-HEAL
            :status: accepted
            :tests:
                SWS_SAF_PHM_SUPERVISION_CONTINUES_AFTER_PROCESS_CRASHES_00041,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that deadline supervision is back in OK state after process restart after crash**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_301_302
                    :end-before: end_dsv_prc0_prt0_301_302

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    1. Process is started in FG state FG0_MON7_MODEA_FGSTATE which is configured with dsv_prc0_prt0_301_302.
                    2. First checkpoint is reported, however no second checkpoint
                    3. Process crashes and delay > max deadline
                    4. Process gets restarted

                **Expected Result:**
                    1. Deadline Supervision dsv_prc0_prt0_301_302 is in OK state.
                    2. No dsv_prc0_prt0_301_302 state change
                    3. Deadline Supervision dsv_prc0_prt0_301_302 is switched to EXPIRED state after crash as supervision continues
                    4. Deadline supervision dsv_prc0_prt0_301_302 is DEACTIVATED & immediately afterwards set to OK again

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON7_MODEA_FGSTATE),
            # Report source checkpoint
            CheckpointReport(CheckpointId=301), Delay(10),
            # Process crash
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATED], fgStatePath=FG0_MON7_MODEA_FGSTATE),
            # Delay process restart to let supervision expire
            Delay(1100),
            # Process restart
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON7_MODEA_FGSTATE),
            Delay(10),

        ])
        ted.start_flow()

        # Expected Result:
        flag_found, time_dsv_correct = wait_for_matches_timestamps(dlt, ['dsv_prc0_prt0_301_302 ', ' OK'], count = 2)
        assert flag_found

        flag_found, time_dsv_expired = wait_for_matches_timestamps(dlt, ['dsv_prc0_prt0_301_302 ', ' EXPIRED'])
        assert flag_found

        flag_found, time_dsv_deactivated = wait_for_matches_timestamps(dlt, ['dsv_prc0_prt0_301_302 ', ' DEACTIVATED'])
        assert flag_found

        # Verify order of state changes acccording to expected result test steps
        assert(time_dsv_correct[0] <= time_dsv_expired[0])
        assert(time_dsv_expired[0] <= time_dsv_deactivated[0])
        assert(time_dsv_deactivated[0] <= time_dsv_correct[1])

    @pytest.mark.usefixtures('restart_phm','restart_ted','restart_second_ted')
    def test_deadline_multiple_process_crash_heal(self, get_ted_facade, get_dlt):
        """Test for crashing and healing of process in deadline supervision with multiple processes.

        .. test_spec:: test_deadline_multiple_process_crash_heal
            :id: TS_BINARY_DEADLINE-MULTIPLE-PROCESS-CRASH-HEAL
            :status: accepted
            :tests:
                SWS_SAF_PHM_SUPERVISION_CONTINUES_AFTER_PROCESS_CRASHES_00041,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that deadline supervision continues when one process has been crashed and supervision is back in OK state as soon as crashed process has been restarted**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prc1_prt0_301_302
                    :end-before: end_dsv_prc0_prc1_prt0_301_302

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    1. Process 0 is started in FG state FG0_MON9_CFG1_FGSTATE which is configured with dsv_prc0_prc1_prt0_301_302.
                    2. Process 1 is started in FG state FG0_MON9_CFG1_FGSTATE which is configured with dsv_prc0_prc1_prt0_301_302.
                    3. Source checkpoint is reported from process 0, however no target checkpoint is reported from process 1
                    4. Process 1 crashes
                    5. Process 0 reports source checkpoint again
                    6. Process 1 gets restarted

                **Expected Result:**
                    1. -
                    2. Deadline Supervision dsv_prc0_prc1_prt0_301_302 is in OK state.
                    3. No dsv_prc0_prc1_prt0_301_302 state change
                    4. No dsv_prc0_prc1_prt0_301_302 state change
                    5. Deadline Supervision dsv_prc0_prc1_prt0_301_302 is switched to EXPIRED state because source checkpoint has been reported twice
                    6. Deadline supervision dsv_prc0_prc1_prt0_301_302 is DEACTIVATED & immediately afterwards set to OK again

        """
        # 1
        # see input fixtures

        # 2
        ted_process0 : TedFacade = get_ted_facade
        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted_process0.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON9_CFG1_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON9_CFG1_FGSTATE),
            Delay(5),
            CheckpointReport(CheckpointId=301),
            Delay(10),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_TERMINATED], fgStatePath=FG0_MON9_CFG1_FGSTATE),
            Delay(50),
            CheckpointReport(CheckpointId=301),
            Delay(110),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON9_CFG1_FGSTATE),
            Delay(10),
        ])
        ted_process0.start_flow()


        # Expected Result:
        flag_found, time_dsv_correct = wait_for_matches_timestamps(dlt, ['dsv_prc0_prc1_prt0_301_302 ', ' OK'], count = 2)
        assert flag_found

        flag_found, time_process1_crashed = wait_for_matches_timestamps(dlt, ['Process with Id 19', 'changed state', 'PS 5'])
        assert flag_found

        flag_found, time_dsv_expired = wait_for_matches_timestamps(dlt, ['dsv_prc0_prc1_prt0_301_302 ', ' EXPIRED'])
        assert flag_found

        flag_found, time_process1_recovered = wait_for_matches_timestamps(dlt, ['Process with Id 19', 'changed state', 'PS 3'], count = 2)
        assert flag_found

        flag_found, time_dsv_deactivated = wait_for_matches_timestamps(dlt, ['dsv_prc0_prc1_prt0_301_302 ', ' DEACTIVATED'])
        assert flag_found

        assert (time_dsv_correct[0] <= time_process1_crashed[0])
        assert (time_process1_crashed[0] <= time_dsv_expired[0])
        assert (time_dsv_expired[0] <= time_process1_recovered[1])
        assert (time_process1_recovered[0] <= time_dsv_deactivated[0])
        assert (time_dsv_deactivated[0] <= time_dsv_correct[1])


    @pytest.mark.parametrize('target_delay', [9001, 9990])
    @pytest.mark.parametrize('restart_ted', [TedParams(config_name='librb_phmtest_process_3').to_param()], indirect=True)
    @pytest.mark.parametrize('restart_phm',
                            [PhmParams(cycle_time=10,
                                        config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_10ms_large_supervision_buffer')
                                        .to_param()],
                            indirect=True)
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_deadline_boundary_max(self, target_delay, get_ted_facade, get_dlt):
        """Positive test for maximum boundary of deadline supervision.

        .. test_spec:: test_deadline_boundary_max
            :id: TS_BINARY_DEADLINE-BOUNDARY-MAX
            :status: accepted
            :tests:
                ASWS_HM_00294,
                TPS_MANI_03511,
                TPS_MANI_03509,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify successful deadline supervision with very high configuration values and reporting target checkpoints close to min/maxDeadline**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc3_prt0_301_302_max_boundary
                    :end-before: end_dsv_prc3_prt0_301_302_max_boundary

                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_10ms_large_supervision_buffer
                    :end-before: end_machine_10ms_large_supervision_buffer

                For the full configuration, see :ref:`Global Supervision gsv_7_prc3_boundary <bt_config_gsv_7_prc3_boundary>`

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON12_FGSTATE which is configured with dsv_prc3_prt0_301_302_max_boundary
                    - Report source checkpoint
                    - Report target checkpoint 1ms after the configured minDeadline (first test run)
                    - Report target checkpoint 10ms before the configured maxDeadline (second test run)

                **Expected Result:**
                    - Deadline Supervision dsv_prc3_prt0_301_302_max_boundary is OK

        """

        # 1
        # see input fixtures

        max_deadline = 10

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup([
            ProcessEvents(asrPath=PHMTEST_3_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON12_FGSTATE),
            CheckpointReport(CheckpointId=301),
            Delay(delayInMs=target_delay),
            CheckpointReport(CheckpointId=302),
        ])
        ted.start_flow()

        # Expected Result
        assert wait_for_matches(dlt, ['dsv_prc3_prt0_301_302_max_boundary ', ' OK'])
        assert not wait_for_matches(dlt, ['dsv_prc3_prt0_301_302_max_boundary ', ' EXPIRED'], timeout_seconds=max_deadline+1)


    @pytest.mark.parametrize('target_delay', [8990, 10010])
    @pytest.mark.parametrize('restart_ted', [TedParams(config_name='librb_phmtest_process_3').to_param()], indirect=True)
    @pytest.mark.parametrize('restart_phm',
                            [PhmParams(cycle_time=10,
                                        config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_10ms_large_supervision_buffer')
                                        .to_param()],
                            indirect=True)
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_deadline_boundary_max_negative(self, target_delay, get_ted_facade, get_dlt):
        """Negative test for maximum boundary of deadline supervision.

        .. test_spec:: test_deadline_boundary_max_negative
            :id: TS_BINARY_DEADLINE-BOUNDARY-MAX-NEGATIVE
            :status: accepted
            :tests:
                ASWS_HM_00294,
                TPS_MANI_03511,
                TPS_MANI_03509,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify expired deadline supervision with very high configuration values and reporting target checkpoints shortly before minDeadline, shortly after maxDeadline**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc3_prt0_301_302_max_boundary
                    :end-before: end_dsv_prc3_prt0_301_302_max_boundary

                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_10ms_large_supervision_buffer
                    :end-before: end_machine_10ms_large_supervision_buffer

                For the full configuration, see :ref:`Global Supervision gsv_7_prc3_boundary <bt_config_gsv_7_prc3_boundary>`

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON12_FGSTATE which is configured with dsv_prc3_prt0_301_302_max_boundary
                    - Report source checkpoint
                    - Report target checkpoint 10ms before the configured minDeadline (first test run)
                    - Report target checkpoint 10ms after the configured maxDeadline (second test run)

                **Expected Result:**
                    - Deadline Supervision dsv_prc3_prt0_301_302_max_boundary moves to EXPIRED

        """

        # 1
        # see input fixtures

        max_deadline = 10

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup([
            ProcessEvents(asrPath=PHMTEST_3_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON12_FGSTATE),
            CheckpointReport(CheckpointId=301),
            Delay(delayInMs=target_delay),
            CheckpointReport(CheckpointId=302),
        ])
        ted.start_flow()

        # Expected Result
        assert wait_for_matches(dlt, ['dsv_prc3_prt0_301_302_max_boundary ', ' OK'])
        assert wait_for_matches(dlt, ['dsv_prc3_prt0_301_302_max_boundary ', ' EXPIRED'], timeout_seconds=max_deadline+1)


    @pytest.mark.parametrize('restart_ted', [TedParams(config_name='librb_phmtest_process_3').to_param()], indirect=True)
    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_deadline_boundary_min(self, get_ted_facade, get_dlt):
        """Positive test for minimum boundary of deadline supervision.

        .. test_spec:: test_deadline_boundary_min
            :id: TS_BINARY_DEADLINE-BOUNDARY-MIN
            :status: accepted
            :tests:
                ASWS_HM_00294,
                TPS_MANI_03511,
                TPS_MANI_03509,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify successful deadline supervision with very low configuration values**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc3_prt1_303_304_min_boundary
                    :end-before: end_dsv_prc3_prt1_303_304_min_boundary

                For the full configuration, see :ref:`Global Supervision gsv_7_prc3_boundary <bt_config_gsv_7_prc3_boundary>`

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON12_FGSTATE which is configured with dsv_prc3_prt1_303_304_min_boundary
                    - Report source checkpoint
                    - Report target checkpoint after 1ms, but before the maxDeadline of 3ms

                **Expected Result:**
                    - Deadline Supervision dsv_prc3_prt1_303_304_min_boundary is OK

        """

        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup([
            ProcessEvents(asrPath=PHMTEST_3_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON12_FGSTATE),
            CheckpointReport(CheckpointId=303, instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER),
            Delay(delayInMs=1),
            CheckpointReport(CheckpointId=304, instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER),
        ])
        ted.start_flow()

        # Expected Result
        assert wait_for_matches(dlt, ['dsv_prc3_prt1_303_304_min_boundary ', ' OK'])
        assert not wait_for_matches(dlt, ['dsv_prc3_prt1_303_304_min_boundary ', ' EXPIRED'], timeout_seconds=2)


    @pytest.mark.usefixtures('restart_phm','restart_ted')
    @pytest.mark.parametrize('restart_ted', [TedParams(config_name='librb_phmtest_process_3').to_param()], indirect=True)
    def test_deadline_boundary_min_negative(self, get_ted_facade, get_dlt):
        """Negative test for minimum boundary of deadline supervision.

        .. test_spec:: test_deadline_boundary_min_negative
            :id: TS_BINARY_DEADLINE-BOUNDARY-MIN-NEGATIVE
            :status: accepted
            :tests:
                ASWS_HM_00294,
                TPS_MANI_03511,
                TPS_MANI_03509,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify expired deadline supervision with very low configuration values when target checkpoint is reported shortly after the min/maxDeadline**
            Note: Due to the minDeadline of 1ms, we cannot robustly test reporting the target checkpoint before the minDeadline (i.e. in the same millisecond as the source checkpoint).

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc3_prt1_303_304_min_boundary
                    :end-before: end_dsv_prc3_prt1_303_304_min_boundary

                For the full configuration, see :ref:`Global Supervision gsv_7_prc3_boundary <bt_config_gsv_7_prc3_boundary>`

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Process is started in FG state FG0_MON12_FGSTATE which is configured with dsv_prc3_prt1_303_304_min_boundary
                    - Report source checkpoint
                    - Report target checkpoint 1ms after the maxDeadline

                **Expected Result:**
                    - Deadline Supervision dsv_prc3_prt1_303_304_min_boundary is moves the EXPIRED, due to missed target deadline

        """

        # 1
        # see input fixtures

        max_deadline_in_ms=3

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup([
            ProcessEvents(asrPath=PHMTEST_3_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON12_FGSTATE),
            CheckpointReport(CheckpointId=303, instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER),
            Delay(delayInMs=max_deadline_in_ms+1),
            CheckpointReport(CheckpointId=304, instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER),
        ])
        ted.start_flow()

        # Expected Result
        assert wait_for_matches(dlt, ['dsv_prc3_prt1_303_304_min_boundary ', ' OK'])
        assert wait_for_matches(dlt, ['dsv_prc3_prt1_303_304_min_boundary ', ' EXPIRED'])
