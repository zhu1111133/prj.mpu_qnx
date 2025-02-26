#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# Copyright (c) 2023-2024, ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

"""Test for mode dependent supervisions.

**Test Scope**
    The test is using the following artifacts:
        - Executable: rb-phmd
        - Library: librb-phm
        - Dependent libraries without mocking,
            except process-state-client-lib which has been replaced on the target
            (original version not available as of now)
        - Runtime dependent daemons required for:
            - rb-phmd
            - DLT logging

**Test Design**
    The test used the default 'TestFramework' configuration. For details refer to:
        - tests/framework/phmtest-plugin/model_ar-21-11/`*`.arxml

    The test reports checkpoints to the librb-phm via the tester daemon and phmtest-lib (plugin).
    The test reports process events to the phmd via the tester daemon and exm plugin.
    The test specifies an event flow and forwards it to the tester daemon.
    The test triggers the specified event flow (signal to phmtest-lib or exm plugin).
    The test verifies the rb-phmd internal state via DLT messages.
"""

import pytatoo
import pytest
from conftest import get_phm_process_config
from Local.test_local_supervision import (
    LocalSupervisionProc0Prot0,
    LocalSupervisionProc0Prot1,
    LocalSupervisionProc1Prot0,
)

from tools.check_dlt.check_dlt import check_dlt_messages_timestamps, wait_for_matches
from tools.process_handler.process_handler import Process
from tools.ted_facade.ted_facade import (
    PHMTEST0_PROTOTYPE0_SPECIFIER,
    PHMTEST0_PROTOTYPE1_SPECIFIER,
    CheckpointReport,
    CheckpointReportInLoop,
    Delay,
    ProcessError,
    ProcessErrorCode,
    ProcessErrorSource,
    ProcessEvents,
    TedFacade,
)
from tools.tester_daemon_com.ted_exm_plugin import (
    FG0_MON1_INIT_FGSTATE,
    FG0_MON2_DEGRADED_FGSTATE,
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
)


class TestModeDependency:
    """Test specification for mode dependent supervisions.

    .. test_spec:: TestModeDependency
        :id: TS_BINARY_QUAL_MODE_DEPENDENCY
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

        Configuration boundaries of mode dependency are covered exhaustively on unit/component test level. (refer to :need:`TS_UT_SUPERVISION-GLOBAL` and :need:`TS_CT_SUPERVISION`)

        +------------------------+--------------------------------------------------------+----------------------------------------------------------------------+
        | Feature                | Classes/Partitions/Faults                              | Test                                                                 |
        +========================+========================================================+======================================================================+
        | Initialization         | state_client_initialization_state: [success]           | :any:`test_mode_dependency_fgstatechange_configchange`               |
        |                        +--------------------------------------------------------+----------------------------------------------------------------------+
        |                        | state_client_initialization_state: [failed]            | :any:`test_mode_dependency_processstateclient_init_error`            |
        |                        +--------------------------------------------------------+----------------------------------------------------------------------+
        |                        | database_client_initialization_state: [success]        | :any:`test_mode_dependency_fgstatechange_configchange`               |
        |                        +--------------------------------------------------------+----------------------------------------------------------------------+
        |                        | database_client_initialization_state: [failed]         | :any:`test_mode_dependency_processdatabaseclient_init_error`         |
        +------------------------+--------------------------------------------------------+----------------------------------------------------------------------+
        | Database lookup        | function_group_lookup_state: [success]                 | :any:`test_mode_dependency_fgstatechange_configchange`               |
        |                        +--------------------------------------------------------+----------------------------------------------------------------------+
        |                        | function_group_lookup_state: [invalid_id]              | :any:`test_mode_dependency_fg_lookup_invalid_id_failure`             |
        |                        +--------------------------------------------------------+----------------------------------------------------------------------+
        |                        | function_group_lookup_state: [unrecoverable_failure]   | :any:`test_mode_dependency_fg_lookup_unrecoverable_failure`          |
        |                        +--------------------------------------------------------+----------------------------------------------------------------------+
        |                        | process_lookup_state: [success]                        | :any:`test_mode_dependency_fgstatechange_configchange`               |
        |                        +--------------------------------------------------------+----------------------------------------------------------------------+
        |                        | process_lookup_state: [invalid_id]                     | :any:`test_mode_dependency_process_lookup_invalid_id_failure`        |
        |                        +--------------------------------------------------------+----------------------------------------------------------------------+
        |                        | process_lookup_state: [unrecoverable_failure]          | :any:`test_mode_dependency_process_lookup_unrecoverable_failure`     |
        +------------------------+--------------------------------------------------------+----------------------------------------------------------------------+
        | State-dependent        | supervision_config: [active_supervision]               | :any:`test_mode_dependency_fgstatechange_configchange`               |
        | supervision            +--------------------------------------------------------+----------------------------------------------------------------------+
        |                        | supervision_config: [no_supervision]                   | :any:`test_mode_dependency_fgstatechange_nosupervision`              |
        +------------------------+--------------------------------------------------------+----------------------------------------------------------------------+
        | Process crash          | is_process_crashed: [false]                            | :any:`test_mode_dependency_fgstatechange_configchange`               |
        |                        +--------------------------------------------------------+----------------------------------------------------------------------+
        |                        | is_process_crashed: [true]                             | :any:`test_mode_dependency_process_crash`                            |
        +------------------------+--------------------------------------------------------+----------------------------------------------------------------------+


        +-----------------------------------------------------------------------+-----------------------------+
        | Requirement                                                           | Primary Feature             |
        +=======================================================================+=============================+
        | :need:`SWS_PHM_00240`, :need:`SWS_PHM_00241`,                         | State-dependent supervision |
        | :need:`SWS_PHM_00242`, :need:`TPS_MANI_03514`,                        |                             |
        | :need:`SWS_PHM_00204`, :need:`SWS_PHM_00244`                          |                             |
        +-----------------------------------------------------------------------+-----------------------------+
        | :need:`SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038`                       | Database lookup             |
        +-----------------------------------------------------------------------+-----------------------------+
        | :need:`SWS_SAF_PHM_DAEMON_EXM_INIT_FAILED_00036`                      | Initialization              |
        +-----------------------------------------------------------------------+-----------------------------+
        | :need:`SWS_SAF_PHM_SUPERVISION_CONTINUES_AFTER_PROCESS_CRASHES_00041` | Process crash               |
        +-----------------------------------------------------------------------+-----------------------------+

    """

    def verify_global_expiration_time(self, logs : list, global_name : str, expected_expiration_time : float, tolerance=0.1):
        """Verify the time it takes for global supervision to move from EXPIRED to STOPPED.

        :param: logs List of log messages
        :param: global_name The name of the global supervision
        :param: expected_expiration_time The expected expiration time in seconds
        :param: tolerance Tolerance for more robust comparison
        """
        _, time_expired = check_dlt_messages_timestamps(logs, [global_name, 'EXPIRED'])
        _, time_stopped = check_dlt_messages_timestamps(logs, [global_name, 'STOPPED'])
        assert len(time_expired) == 1
        assert len(time_stopped) == 1
        time_diff = time_stopped[0] - time_expired[0]
        assert time_diff > expected_expiration_time - tolerance
        assert time_diff <  expected_expiration_time + tolerance

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_mode_dependency_fgstatechange_configchange(self, get_ted_facade, get_dlt):
        r"""Test for mode dependent supervisions for change in function group state.

        .. test_spec:: test_mode_dependency_fgstatechange_configchange
            :id: TS_BINARY_MODE_DEPENDENCY_FGSTATECHANGE_CONFIGCHANGE
            :status: accepted
            :tests:
                SWS_PHM_00242,
                SWS_PHM_00240,
                SWS_PHM_00241,
                TPS_MANI_03514,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Supervisions change upon FG state change according to their state-dependent configuration.**

            **Configuration:**

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_svmodecondition_FG0_Mon1_normal
                    :end-before: end_svmodecondition_FG0_Mon1_normal

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_SupervisionMode_FG0_Mon1_normal_gsv_1
                    :end-before: end_SupervisionMode_FG0_Mon1_normal_gsv_1

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_svmodecondition_FG0_Mon2_degraded
                    :end-before: end_svmodecondition_FG0_Mon2_degraded

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_SupervisionMode_FG0_Mon2_degraded_gsv_1
                    :end-before: end_SupervisionMode_FG0_Mon2_degraded_gsv_1

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    - Process0 is started in FG state FG0_MON1_INIT_FGSTATE with alive, deadline and logical supervision
                        configured
                    - Fail supervisions asv_prc0_prt0_201, dsv_prc0_prt1_303_304, logsv_prc0_prt0_prt1_521_525
                    - Process0 is terminated and restarted in FG state FG0_MON2_DEGRADED_FGSTATE which has supervisions
                        \*_degraded configured
                    - Fail logical supervision logsv_prc0_prt0_prt1_521_524_degraded, thus also moving gsv_1 to EXPIRED
                        and eventually STOPPED

                **Expected Result:**
                    - asv_prc0_prt0_201, dsv_prc0_prt1_303_304 and logsv_prc0_prt0_prt1_521_525 move to EXPIRED state
                    - gsv_1 moves from EXPIRED to STOPPED after ~0.2s tolerance (Note: this tolerance is specific to
                        FG0_MON1_INIT_FGSTATE)
                    - gsv_1, asv_prc0_prt0_201, dsv_prc0_prt1_303_304 and logsv_prc0_prt0_prt1_521_525 move to DEACTIVATED
                        when process is terminated
                    - asv_prc0_prt0_201, dsv_prc0_prt1_303_304 and logsv_prc0_prt0_prt1_521_525 stay in DEACTIVATED after
                        process is restarted in different FG state
                    - gsv_1 and \*_degraded supervisions are activated (OK) in FG state FG0_MON2_DEGRADED_FGSTATE
                    - logsv_prc0_prt0_prt1_521_524_degraded fails (EXPIRED) by reporting its initial checkpoint twice
                    - gsv_1 moves from EXPIRED to STOPPED after ~2.0s tolerance (Note: this tolerance is specific to
                        FG0_MON2_DEGRADED_FGSTATE)

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Fail all supervisions
        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            # To fail Alive Supervision
            CheckpointReport(CheckpointId=201),
            # To fail Deadline Supervision
            CheckpointReport(CheckpointId=303,instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER),
            CheckpointReport(CheckpointId=304,instanceSpecifier=PHMTEST0_PROTOTYPE1_SPECIFIER),
            # To fail Logical Supervision
            CheckpointReport(CheckpointId=521,instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER),
            CheckpointReport(CheckpointId=521,instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER),
            Delay(120),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'EXPIRED'])
        assert wait_for_matches(dlt, ['dsv_prc0_prt1_303_304 ', 'EXPIRED'])
        assert wait_for_matches(dlt, ['logsv_prc0_prt0_prt1_521_525 ', 'EXPIRED'])
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'EXPIRED'])
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'EXPIRED'])
        assert wait_for_matches(dlt, ['gsv_1', 'EXPIRED'])
        assert wait_for_matches(dlt, ['gsv_1 ', 'STOPPED'])

        # Verify that gsv_1 moved to STOPPED with the expiration time 0.2 specific to FG0_MON1_INIT_FGSTATE
        self.verify_global_expiration_time(dlt.get_list(), 'gsv_1 ', expected_expiration_time=0.2)

        # Restart in different FG state with different supervision configuration
        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
            Delay(1),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON2_DEGRADED_FGSTATE),
            Delay(5),
            # To fail Logical Supervision
            CheckpointReport(CheckpointId=521,instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER),
            CheckpointReport(CheckpointId=521,instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER),
            Delay(2020),
        ])
        dlt.clear_list()
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED])

        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'DEACTIVATED'])
        assert wait_for_matches(dlt, ['dsv_prc0_prt1_303_304 ', 'DEACTIVATED'])
        assert wait_for_matches(dlt, ['logsv_prc0_prt0_prt1_521_525 ', 'DEACTIVATED'])
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'DEACTIVATED'])
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'DEACTIVATED'])
        assert wait_for_matches(dlt, ['gsv_1 ', 'DEACTIVATED'])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201_degraded', 'OK'])
        assert wait_for_matches(dlt, ['dsv_prc0_prt1_303_304_degraded', 'OK'])
        assert wait_for_matches(dlt, ['logsv_prc0_prt0_prt1_521_524_degraded', 'OK'])
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'OK'])
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'OK'])
        assert wait_for_matches(dlt, ['gsv_1 ', 'OK'])

        # Moved Global Supervision to expired and verify that tolerance of 0.1s is used which was set only for the degraded mode
        assert wait_for_matches(dlt, ['logsv_prc0_prt0_prt1_521_524_degraded', 'EXPIRED'])
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'EXPIRED'])
        assert wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'EXPIRED'])
        assert wait_for_matches(dlt, ['gsv_1', 'EXPIRED'])
        assert wait_for_matches(dlt, ['gsv_1', 'STOPPED'])
        self.verify_global_expiration_time(dlt.get_list(), 'gsv_1', expected_expiration_time=2.0)

    @pytest.mark.usefixtures('restart_phm','restart_ted','restart_second_ted')
    def test_mode_dependency_fgstatechange_nosupervision(self, get_ted_facade, get_second_ted_facade, get_dlt):
        """Test for mode dependent inactive supervision.

        .. test_spec:: test_mode_dependency_fgstatechange_nosupervision
            :id: TS_BINARY_MODE_DEPENDENCY_FGSTATECHANGE_NOSUPERVISION
            :status: accepted
            :tests:
                SWS_PHM_00204,
                SWS_PHM_00244,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Supervisions are not active during FG state with configured NoSupervision**

            **Configuration:**

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_svmodecondition_FG0_Mon1_normal
                    :end-before: end_svmodecondition_FG0_Mon1_normal

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_SupervisionMode_FG0_Mon1_normal_gsv_1
                    :end-before: end_SupervisionMode_FG0_Mon1_normal_gsv_1

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_no_sup_p1_gsv_1
                    :end-before: end_no_sup_p1_gsv_1

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_svmodecondition_FG0_Mon2_degraded
                    :end-before: end_svmodecondition_FG0_Mon2_degraded

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_SupervisionMode_FG0_Mon2_degraded_gsv_1
                    :end-before: end_SupervisionMode_FG0_Mon2_degraded_gsv_1

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    - Process1 is started in FG state FG0_MON1_INIT_FGSTATE which is configured with dsv_prc1_prt0_301_302 \
                        and logsv_prc1_prt0_301_302
                    - Report error for supervisions dsv_prc1_prt0_301_302 and logsv_prc1_prt0_301_302
                    - Process1 is terminated and restarted in FG state FG0_MON2_DEGRADED_FGSTATE which is configured as no \
                        supervision for Process1.
                    - Report error for supervisions dsv_prc1_prt0_301_302 and logsv_prc1_prt0_301_302

                **Expected Result:**
                    - In FG0_MON1_INIT_FGSTATE mode, dsv_prc1_prt0_301_302, logsv_prc1_prt0_301_302 and associated local \
                        and global supervisions switched to expired.
                    - In FG0_MON2_DEGRADED_FGSTATE mode, dsv_prc1_prt0_301_302, logsv_prc1_prt0_301_302 and associated local \
                        and global supervisions stay in deactivated as process1 is set to NoSupervision in this mode.

        """
        # 1
        # see input fixtures

        # 2
        ted_process0 : TedFacade = get_ted_facade
        ted_process1 : TedFacade = get_second_ted_facade

        dlt: pytatoo.dlt.DltReader = get_dlt

        ted_process0.setup( [
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            Delay(120),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted_process1.setup( [
            Delay(10),
            CheckpointReport(CheckpointId=301),
            CheckpointReport(CheckpointId=301),
        ])
        dlt.clear_list()
        ted_process0.start_flow()
        ted_process1.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED])

        assert wait_for_matches(dlt, ['dsv_prc1_prt0_301_302 ', 'OK'])
        assert wait_for_matches(dlt, ['logsv_prc1_prt0_301_302 ', 'OK'])
        assert wait_for_matches(dlt, ['dsv_prc1_prt0_301_302 ', 'EXPIRED'])
        assert wait_for_matches(dlt, ['logsv_prc1_prt0_301_302 ', 'EXPIRED'])

        assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'OK'])
        assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'EXPIRED'])
        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'OK'], timeout_seconds=0.5)
        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'OK'], timeout_seconds=0.5)
        assert wait_for_matches(dlt, ['gsv_1 ', 'OK'])
        assert wait_for_matches(dlt, ['gsv_1 ', 'EXPIRED'])

        # Restart in different FG state with different supervision configuration
        ted_process0.setup( [
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON2_DEGRADED_FGSTATE),
            Delay(120),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON2_DEGRADED_FGSTATE),
        ])
        ted_process1.setup( [
            Delay(10),
            CheckpointReport(CheckpointId=301),
            CheckpointReport(CheckpointId=301),
        ])
        dlt.clear_list()
        ted_process0.start_flow()
        ted_process1.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_STARTING])
        assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATING])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED])

        assert not wait_for_matches(dlt, ['dsv_prc1_prt0_301_302 ', 'OK'], timeout_seconds=0.5)
        assert not wait_for_matches(dlt, ['logsv_prc1_prt0_301_302 ', 'OK'], timeout_seconds=0.5)

        assert not wait_for_matches(dlt, [LocalSupervisionProc1Prot0, 'OK'], timeout_seconds=0.5)
        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot0, 'OK'], timeout_seconds=0.5)
        assert not wait_for_matches(dlt, [LocalSupervisionProc0Prot1, 'OK'], timeout_seconds=0.5)
        assert not wait_for_matches(dlt, ['gsv_1 ', 'OK'], timeout_seconds=0.5)

    @pytest.mark.usefixtures('restart_ted')
    def test_mode_dependency_fg_lookup_invalid_id_failure(self, get_ted_facade, get_dlt, get_ssh):
        """Test for mode dependent supervisions for invalid id from function group state lookup.

        .. test_spec:: test_mode_dependency_fg_lookup_invalid_id_failure
            :id: TS_BINARY_MODE_DEPENDENCY_FG_LOOKUP_INVALID_ID_FAILURE
            :status: accepted
            :tests:
                SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **PHM Daemon terminates if the lookup of a configured function group state returns invalid Id via ProcessDataBase interface**

            **Test Steps**
                1. Start tester daemon
                2. Get TED interface
                3. Failure Injection: Mark function group state for lookup failure for invalid Id
                4. Start Phm


                **Expected Result:**
                    - Phm startup fails, due to invalid function group Id. The first error is encountered when creating EXM Process.

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade
        dlt: pytatoo.dlt.DltReader = get_dlt

        # 3
        ted.setup( [
            ProcessError(errorSource=ProcessErrorSource.PROCESS_DATABASE_CLIENT_FG_LOOKUP_INVALID_ID),
        ])
        ted.start_flow()

        # 4
        process_config_phmd = get_phm_process_config(request=None)
        process_config_phmd.expected_exit_code = 1
        process_phmd = Process(get_ssh, process_config_phmd)
        process_phmd.start()

        assert not wait_for_matches(dlt, ['Retrieving Function Group State Ids from EXM failed'], timeout_seconds=0.5)
        assert wait_for_matches(dlt, ['Could not create all necessary Process States'])


    # Hint: Error keywords are available from EXM public header ProcessStateClientErrorCodes.
    @pytest.mark.usefixtures('restart_ted')
    @pytest.mark.parametrize(('error_source', 'error_keyword'),\
        [(ProcessErrorCode.GENERAL_ERROR, 'unspecified'),\
        (ProcessErrorCode.COMMUNICATION_ERROR, 'Communication'),\
        (ProcessErrorCode.POSIX_OVERFLOW_ERROR, 'PosixProcesses'),\
        (ProcessErrorCode.NO_OS_INTERACTION_ERROR, 'posix APIs'),\
        (ProcessErrorCode.NO_STATE_MANAGEMENT_ERROR, 'STM daemon'),\
        (ProcessErrorCode.NO_EXM_CONFIGURATION_ERROR, 'EXM configuration')])
    def test_mode_dependency_fg_lookup_unrecoverable_failure(self, get_ted_facade, get_dlt, get_ssh, \
        error_source, error_keyword):
        """Test for mode dependent supervisions for unrecoverable failure from function group state lookup.

        .. test_spec:: test_mode_dependency_fg_lookup_unrecoverable_failure
            :id: TS_BINARY_MODE_DEPENDENCY_FG_LOOKUP_UNRECOVERABLE_FAILURE
            :status: accepted
            :tests:
                SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **PHM Daemon terminates if the lookup of a configured function group state fails via ProcessDataBase interface**

            **Test Steps**
                1. Start tester daemon
                2. Get TED interface
                3. Failure Injection: Mark function group state for lookup failure with unrecoverable error
                4. Start Phm


                **Expected Result:**
                    - Phm startup fails, due to unrecoverable fg lookup error. The first error is encountered when creating EXM Process.

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade
        dlt: pytatoo.dlt.DltReader = get_dlt

        # 3
        ted.setup( [
            ProcessError(errorSource=ProcessErrorSource.PROCESS_DATABASE_CLIENT_FG_LOOKUP_UNRECOVERABLE_ERROR, errorCode=error_source),
        ])
        ted.start_flow()

        # 4
        process_config_phmd = get_phm_process_config(request=None)
        process_config_phmd.expected_exit_code = 1
        process_phmd = Process(get_ssh, process_config_phmd)
        process_phmd.start()

        assert wait_for_matches(dlt, ['Retrieving Function Group State Ids from EXM failed with error', error_keyword])
        assert wait_for_matches(dlt, ['Could not create all necessary Process States'])

    @pytest.mark.usefixtures('restart_ted')
    def test_mode_dependency_process_lookup_invalid_id_failure(self, get_ted_facade, get_dlt, get_ssh):
        """Test for mode dependent supervisions for invalid id from process state lookup.

        .. test_spec:: test_mode_dependency_process_lookup_invalid_id_failure
            :id: TS_BINARY_MODE_DEPENDENCY_PROCESS_LOOKUP_INVALID_ID_FAILURE
            :status: accepted
            :tests:
                SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **PHM Daemon terminates if the lookup of a configured process path returns invalid Id via ProcessDataBaseClient interface**

            **Test Steps**
                1. Start tester daemon
                2. Get TED interface
                3. Failure Injection: Make the lookup of a process return invalid Id in ProcessDataBaseClient interface
                4. Start Phm


                **Expected Result:**
                    - Phm startup fails, due to invalid process Id

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade
        dlt: pytatoo.dlt.DltReader = get_dlt

        # 3
        ted.setup( [
            ProcessError(errorSource=ProcessErrorSource.PROCESS_DATABASE_CLIENT_PROCESS_LOOKUP_INVALID_ID),
        ])
        ted.start_flow()

        # 4
        process_config_phmd = get_phm_process_config(request=None)
        process_config_phmd.expected_exit_code = 1
        process_phmd = Process(get_ssh, process_config_phmd)
        process_phmd.start()

        assert not wait_for_matches(dlt, ['Retrieving Process Id from EXM failed'], timeout_seconds=0.5)
        assert wait_for_matches(dlt, ['Could not create all necessary Process States'])


    @pytest.mark.usefixtures('restart_ted')
    @pytest.mark.parametrize(('error_source', 'error_keyword'),\
        [(ProcessErrorCode.GENERAL_ERROR, 'unspecified'),\
        (ProcessErrorCode.COMMUNICATION_ERROR, 'Communication'),\
        (ProcessErrorCode.POSIX_OVERFLOW_ERROR, 'PosixProcesses'),\
        (ProcessErrorCode.NO_OS_INTERACTION_ERROR, 'posix APIs'),\
        (ProcessErrorCode.NO_STATE_MANAGEMENT_ERROR, 'STM daemon'),\
        (ProcessErrorCode.NO_EXM_CONFIGURATION_ERROR, 'EXM configuration')])
    def test_mode_dependency_process_lookup_unrecoverable_failure(self, get_ted_facade, get_dlt, \
        get_ssh, error_source, error_keyword):
        """Test for mode dependent supervisions for unrecoverable failure from process state lookup.

        .. test_spec:: test_mode_dependency_process_lookup_unrecoverable_failure
            :id: TS_BINARY_MODE_DEPENDENCY_PROCESS_LOOKUP_UNRECOVERABLE_FAILURE
            :status: accepted
            :tests:
                SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **PHM Daemon terminates if the lookup of a configured process path fails via ProcessDataBaseClient interface**

            **Test Steps**
                1. Start tester daemon
                2. Get TED interface
                3. Failure Injection: Make the lookup of a process fail with unrecoverable error in ProcessDataBaseClient interface
                4. Start Phm


                **Expected Result:**
                    - Phm startup fails, due to unrecoverable process lookup error

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade
        dlt: pytatoo.dlt.DltReader = get_dlt

        # 3
        ted.setup( [
            ProcessError(errorSource=ProcessErrorSource.PROCESS_DATABASE_CLIENT_PROCESS_LOOKUP_UNRECOVERABLE_ERROR, errorCode=error_source),
        ])
        ted.start_flow()

        # 4
        process_config_phmd = get_phm_process_config(request=None)
        process_config_phmd.expected_exit_code = 1
        process_phmd = Process(get_ssh, process_config_phmd)
        process_phmd.start()

        assert wait_for_matches(dlt, ['Retrieving Process Id from EXM failed with error', error_keyword])
        assert wait_for_matches(dlt, ['Could not create all necessary Process States'])

    @pytest.mark.usefixtures('restart_ted')
    def test_mode_dependency_processstateclient_init_error(self, get_ted_facade, get_dlt, get_ssh):
        """Test for mode dependent supervisions for initialization error from process state client.

        .. test_spec:: test_mode_dependency_processstateclient_init_error
            :id: TS_BINARY_MODE_DEPENDENCY_PROCESSSTATECLIENT_INIT_ERROR
            :status: accepted
            :tests:
                SWS_SAF_PHM_DAEMON_EXM_INIT_FAILED_00036,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **PHM Daemon terminates if the ProcessStateClient initialization fails**

            **Test Steps**
                1. Start tester daemon
                2. Get TED interface
                3. Failure Injection: Mark ProcessStateClient for initialization failure
                4. Start Phm


                **Expected Result:**
                    - Phm startup fails, due to ProcessStateClient initialization failure

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade
        dlt: pytatoo.dlt.DltReader = get_dlt

        # 3
        ted.setup( [
            ProcessError(errorSource=ProcessErrorSource.PROCESS_STATE_CLIENT_INIT, errorCode=ProcessErrorCode.COMMUNICATION_ERROR),
        ])
        ted.start_flow()

        # 4
        process_config_phmd = get_phm_process_config(request=None)
        process_config_phmd.expected_exit_code = 1
        process_phmd = Process(get_ssh, process_config_phmd)
        process_phmd.start()

        assert wait_for_matches(dlt, ['Process State Reader failed with initialization error (Process State Client)'])

    @pytest.mark.usefixtures('restart_ted')
    def test_mode_dependency_processdatabaseclient_init_error(self, get_ted_facade, get_dlt, get_ssh):
        """Test for mode dependent supervisions for initialization error from process database client.

        .. test_spec:: test_mode_dependency_processdatabaseclient_init_error
            :id: TS_BINARY_MODE_DEPENDENCY_PROCESSDATABASECLIENT_INIT_ERROR
            :status: accepted
            :tests:
                SWS_SAF_PHM_DAEMON_EXM_INIT_FAILED_00036,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **PHM Daemon terminates if the ProcessDataBaseClient initialization fails**

            **Test Steps**
                1. Start tester daemon
                2. Get TED interface
                3. Failure Injection: Mark ProcessDataBaseClient for initialization failure
                4. Start Phm


                **Expected Result:**
                    - Phm startup fails, due to ProcessDataBaseClient initialization failure

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade
        dlt: pytatoo.dlt.DltReader = get_dlt

        # 3
        ted.setup( [
            ProcessError(errorSource=ProcessErrorSource.PROCESS_DATABASE_CLIENT_INIT, errorCode=ProcessErrorCode.COMMUNICATION_ERROR),
        ])
        ted.start_flow()

        # 4
        process_config_phmd = get_phm_process_config(request=None)
        process_config_phmd.expected_exit_code = 1
        process_phmd = Process(get_ssh, process_config_phmd)
        process_phmd.start()

        assert wait_for_matches(dlt, ['Failed with initialization error (Process Database Client)'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_mode_dependency_process_crash(self, get_ted_facade, get_dlt):
        """Test for mode dependent supervisions for crashing of process.

        .. test_spec:: test_mode_dependency_process_crash
            :id: TS_BINARY_MODE_DEPENDENCY_PROCESS_CRASH
            :status: accepted
            :tests:
                SWS_SAF_PHM_SUPERVISION_CONTINUES_AFTER_PROCESS_CRASHES_00041,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Supervisions continue after a supervised process crashes for non-self-terminating-process and self-terminating process**

            **Configuration:**

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_307_308
                    :end-before: end_dsv_prc0_prt0_307_308

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_511_517
                    :end-before: end_logsv_prc0_prt0_511_517

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    - Process0 is started with alive, deadline and logical supervision configured \
                        Note: To PHM it is oblivious whether Process0 is a non-self-terminating or self-terminating process. \
                        The sequence of events sent to PHM is exactly the same.
                    - Checkpoints are reported to satisfy alive supervision and start the deadline and logical supervision

                4. Simulated process crash
                    - PHM receives TERMINATED status for the process

                **Expected Result:**
                    - After receiving TERMINATED process state, alive and deadline supervision eventually expire \
                        leading to STOPPED global supervision. Logical supervision does not move to expired.

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReportInLoop(CheckpointId=201, times=5), # Satisfy asv_prc0_prt0_201
            Delay(5),
            CheckpointReport(CheckpointId=307), # Start dsv_prc0_prt0_307_308
            CheckpointReport(CheckpointId=511), # activate logsv_prc0_prt0_511_517
            Delay(100),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE), # Simulate process crash
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'OK'])
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_307_308 ', 'OK'])
        assert wait_for_matches(dlt, ['logsv_prc0_prt0_511_517 ', 'OK'])
        assert wait_for_matches(dlt, ['gsv_1 ', 'OK'])
        assert wait_for_matches(dlt, ['gsv_3 ', 'OK'])
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'EXPIRED'])
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_307_308 ', 'EXPIRED'])
        assert not wait_for_matches(dlt, ['logsv_prc0_prt0_511_517 ', 'EXPIRED'], timeout_seconds=0.5)
        assert wait_for_matches(dlt, ['gsv_1 ', 'STOPPED'])
        assert wait_for_matches(dlt, ['gsv_3 ', 'STOPPED'])

