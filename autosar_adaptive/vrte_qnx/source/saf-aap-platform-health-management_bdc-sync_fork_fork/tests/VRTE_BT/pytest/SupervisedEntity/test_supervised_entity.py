# ===================================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------------
# @copyright (c) 2023 - 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# ===================================================================================
"""Test for supervised entity.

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
from typing import List

import pytatoo
import pytest
from conftest import K_SUPERVISED_ENTITY_IPC_SIZE, PhmParams, TedParams, wait_for_process_restart

from tools.check_dlt.check_dlt import check_dlt_messages, check_dlt_messages_timestamps, wait_for_matches
from tools.ted_facade.ted_facade import (
    CheckpointReport,
    CheckpointReportInLoop,
    Delay,
    ProcessEvents,
    TedFacade,
)
from tools.tester_daemon_com.ted_exm_plugin import (
    FG0_MON1_INIT_FGSTATE,
    LOG_PROC_RUNNING,
    PHMTEST_0_PROCESS,
    PROC_INITIALIZING,
    PROC_RUNNING,
    PROC_STARTING,
    PROC_TERMINATED,
    PROC_TERMINATING,
)


class TestSupervisedEntity:
    """Test specification for supervised entity.

    .. test_spec:: TestSupervisedEntity
        :id: TS_BINARY_QUAL_SUPERVISED_ENTITY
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

        +------------------------+-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Feature                | Requirements                                                          | Equivalence classes                                        | Test                                                                                                     |
        +========================+=======================================================================+============================================================+==========================================================================================================+
        | Construction of        | :need:`SWS_SAF_PHM_LIB_PROCESS_FLATBUFFER_COMPATIBILITY_CHECK_00034`  | | - Construction successful                                | | - :any:`test_supervised_entity_checkpoints`                                                            |
        | Supervised Entity      |                                                                       | | - Construction successful, but no connection to daemon   | | - :any:`test_supervised_entity_no_connection_to_phmd`                                                  |
        |                        |                                                                       | | - Construction failed:                                   | |                                                                                                        |
        |                        |                                                                       | |   - Error: Flatbuffer file version incompatible          | | - Major / Minor version incompatible: :any:`test_supervised_entity_swcl_flatbuffer_compatibility`      |
        |                        |                                                                       | |   - Error: Error during configuration reading            | | - SCT: :ref:`ErrorDuringLoading<SupervisedEntityInvalidInstanceSpecifier>`                             |
        |                        |                                                                       |                                                            |                                                                                                          |
        +------------------------+-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Report of checkpoints  | :need:`TPS_MANI_03500`                                                | | - Successful reporting [0 <= checkpointId <= UINT32_MAX] | | - Boundary test: checkpoint Id 0,UINT32_MAX :any:`test_supervised_entity_checkpoints`                  |
        |                        |                                                                       | | - Reporting failed  (no observable error within          | | - SCT: :ref:`ConnectionFails<SupervisedEntity_ConstructionSucceeds_IfNoConnectionToPhmDaemon>`         |
        |                        |                                                                       |   SupervisedEntity API)                                    |                                                                                                          |
        |                        |                                                                       |                                                            |                                                                                                          |
        |                        |                                                                       | Note: Due to UINT32 data type, no checkpoint ids outside   |                                                                                                          |
        |                        |                                                                       | the valid range are possible                               |                                                                                                          |
        |                        |                                                                       |                                                            |                                                                                                          |
        +------------------------+-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Configurable ring      | :need:`SWS_SAF_PHM_CONFIGURABLE_SUPERVISED_ENTITY_BUFFER_00032`       | | - Ring buffer size not configured (taking default value) | | - :any:`test_supervised_entity_buffer_size_usage`                                                      |
        | buffer size            |                                                                       | | - Ring buffer size configured, not supported             | | - :any:`test_supervised_entity_buffer_size_usage`                                                      |
        |                        |                                                                       |   (still taking 512 default value, warning is logged)      |                                                                                                          |
        |                        |                                                                       |                                                            |                                                                                                          |
        +------------------------+-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Ring Buffer Overflow   | :need:`DD_RING_BUFFER_OVERFLOW`                                       | |                                                          | | Boundary Test:                                                                                         |
        | detection              |                                                                       | | - No Overflow [amount of checkpoints <= ringbuffer size] | | - checkpoints=ringbuffer size: :any:`test_supervised_entity_ring_buffer_overflow_negative`             |
        |                        |                                                                       | | - Overflow [amount of checkpoints > ringbuffer size]     | | - checkpoints=ringbuffer size+1: :any:`test_supervised_entity_ring_buffer_overflow`                    |
        |                        |                                                                       |                                                            |                                                                                                          |
        +------------------------+-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+

        Note: Requirements defining the C++ API of SupervisedEntity are verified in phmlib component tests :need:`TS_CT_PHM-LIBRARY` which can directly access the C++ API.

    """

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_supervised_entity_checkpoints(self, get_ted_facade, get_dlt):
        """Test for received checkpoints of supervised entity.

        .. test_spec:: test_supervised_entity_checkpoints
            :id: TS_BINARY_SUPERVISED-ENTITY-CHECKPOINTS
            :status: accepted
            :tests:
                TPS_MANI_03500,
                SB_EXE_RB-PHMD,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that the supervised entity receives the configured number of checkpoints.**

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - For below supervised entity, report 5 checkpoints
                        - Process: "/librb_phmtest/librb_phmtest_process_0"
                        - RPortPrototype: "/librb_phmtest/librb_phmtest_executable_0/rootswcomp"
                        - Instance specifier: "librb_phmtest_executable_0/rootswcomp/prototype_0"
                    - Note: Reported checkpoint ids range from 0 to UINT32_MAX

                **Expected Result:**
                    - Supervised entity instance "phm_librb_phmtest_process_0_e6676fb75ebf295d" received 5 \
                        checkpoints in its buffer.

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # 3. Setup and trigger checkpoint flow:
        # Report 5 checkpoints
        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReport(CheckpointId=0), Delay(1),
            CheckpointReport(CheckpointId=308), Delay(1),
            CheckpointReport(CheckpointId=303), Delay(1),
            CheckpointReport(CheckpointId=304), Delay(1),
            CheckpointReport(CheckpointId=4294967295), Delay(100),
        ])
        ted.start_flow()

        time.sleep(3)

        # Expected Result:
        assert wait_for_matches(dlt,
            ['SupervisedEntity', 'Instance', 'phm_librb_phmtest_process_0_e6676fb75ebf295d'])
        messages = dlt.get_list()

        def check_dlt_messages_count(messages : List[pytatoo.dlt.DltMessage], checkpoints : int):
            _, timestamps = check_dlt_messages_timestamps(messages, ['Amount of checkpoints', ' '+str(checkpoints)])
            return len(timestamps)

        total_checkpoints = 0
        total_checkpoints += (1 * check_dlt_messages_count(messages, 1))
        total_checkpoints += (2 * check_dlt_messages_count(messages, 2))
        total_checkpoints += (3 * check_dlt_messages_count(messages, 3))
        total_checkpoints += (4 * check_dlt_messages_count(messages, 4))
        total_checkpoints += (5 * check_dlt_messages_count(messages, 5))

        assert (total_checkpoints == 5)

    @pytest.mark.usefixtures('restart_ted')
    @pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=2000, \
        config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_2000ms_small_supervisedentity_buffer').to_param(),
        PhmParams(cycle_time=3000).to_param()], indirect=True)
    def test_supervised_entity_buffer_size_usage(self, request, restart_phm, get_ted_facade, get_dlt):
        """Test for supervised entity's buffer.

        .. test_spec:: test_supervised_entity_buffer_size_usage
            :id: TS_BINARY_SUPERVISED_ENTITY_BUFFER_SIZE_USAGE
            :status: accepted
            :tests:
                SWS_SAF_PHM_CONFIGURABLE_SUPERVISED_ENTITY_BUFFER_00032,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Supervised Entity is initialized with the buffer size that is specified in machine configuration**

            Note: Due to known limitation, the default buffer size is applied instead of the configured buffer size.

            **Configuration:**
                **Test Run1: Supervised Entity buffer size is set to 100**

                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_2000ms_small_supervisedentity_buffer
                    :end-before: end_machine_2000ms_small_supervisedentity_buffer

                **Test Run2: Supervised Entity buffer size is not configured**

                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_3000ms
                    :end-before: end_machine_3000ms


            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                    - Run1: Machine configuration with supervised entity buffer size set to 100 is loaded
                    - Run2: Machine configuration without configured supervised entity buffer size is loaded

                2. Get TED interface
                3. Setup and trigger event flow:
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE
                    - Report checkpoints to fill 90% of the configured supervised entity buffer size
                    - Restart process to robustly enter next phm daemon cycle
                    - Report checkpoints to fill 110% of the configured supervised entity buffer size

                **Expected Result:**
                    - Machine configuration is loaded and the default buffer size used (rejected the configured buffer size with warning)
                    - No buffer overflow occurs as long as buffer size is not exceeded
                    - Shared memory buffer overflows when buffer size is exceeded

        """
        # Retrieve fixture parameter to determine if buffer size is configured for this test run
        _, config, _, _ = request.node.callspec.params.get('restart_phm')
        buffer_size_configured = 'supervisedentity_buffer' in config

        restart_messages, _ = restart_phm
        # Currently, Buffer size from machine config is ignored and default supervised entity buffer is used
        buffer_size = K_SUPERVISED_ENTITY_IPC_SIZE

        # 1
        assert check_dlt_messages(restart_messages, ['SupervisedEntity buffer size', str(buffer_size)])
        if buffer_size_configured:
            assert check_dlt_messages(restart_messages, ['Configuring Supervised Entity buffer size from machine config is currently not supported'])

        # 2
        ted : TedFacade = get_ted_facade
        dlt: pytatoo.dlt.DltReader = get_dlt

        # 3
        # Verify that no overflow occurs when buffer size is not exceeded
        event_flow = []
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE))
        for _ in range(int(0.9 * buffer_size)):
            event_flow.append(CheckpointReport(CheckpointId=307))
        ted.setup(event_flow)
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert not wait_for_matches(dlt, ['SupervisedEntityInterface', 'data loss of checkpoint ring buffer occurred'], timeout_seconds=1)

        # Restart process
        wait_for_process_restart(ted, dlt)

        # Verify that overflow occurs, when buffer size is exceeded
        dlt.clear_list()
        event_flow = []
        for _ in range(int(1.1 * buffer_size)):
            event_flow.append(CheckpointReport(CheckpointId=307))
        ted.setup(event_flow)
        ted.start_flow()
        assert wait_for_matches(dlt, ['SupervisedEntityInterface', 'data loss of checkpoint ring buffer occurred'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    @pytest.mark.parametrize('restart_ted', [TedParams(config_name='librb_phmtest_process0_invalid_major',exit_code=134).to_param(),
                                            TedParams(config_name='librb_phmtest_process0_invalid_minor',exit_code=134).to_param()], indirect=True)
    def test_supervised_entity_swcl_flatbuffer_compatibility(self, get_ted_facade, get_dlt):
        """Negative test for incompatible SWCL flatbuffer.

        .. test_spec:: test_supervised_entity_swcl_flatbuffer_compatibility
            :id: TS_BINARY_SUPERVISED_ENTITY_FLATBUFFER_COMPATIBILITY
            :status: accepted
            :tests:
                SWS_SAF_PHM_LIB_PROCESS_FLATBUFFER_COMPATIBILITY_CHECK_00034,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that librb-phm SupervisedEntity instantiation fails if a flatbuffer with incompatible version is read**

            **Test Steps**
                1. Start Tester Daemon
                    - Deploy a phm process flatbuffer file with incompatible version
                    - Test Run1: Flatbuffer file has an invalid major version
                    - Test Run2: Flatbuffer file has an invalid minor version

                2. Setup checkpoint reporting, so that Tester Daemon instantiates SupervisedEntity API

                **Expected Result:**
                    - Tester Daemon startup is successful
                    - Tester Daemon (librb-phm) logs an error about unexpected flatbuffer version

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # 4
        ted.setup([CheckpointReport(CheckpointId=0)])
        ted.start_flow()

        # rb_ted crash (exit_code=134) is expected.
        assert wait_for_matches(dlt, ['Failed to load configuration data for SupervisedEntity'])
        assert wait_for_matches(dlt, ['Unexpected', 'version'])


    def test_supervised_entity_no_connection_to_phmd(self, restart_ted, get_ted_facade, get_dlt):
        """Negative test for missing connection to phmd.

        .. test_spec:: test_supervised_entity_no_connection_to_phmd
            :id: TS_BINARY_SUPERVISED_ENTITY_NO_CONNECTION_TO_PHMD
            :status: accepted
            :tests:
                SB_PHM-LIB
            :tags: no_test_*

            **Supervised Entity shows an error when no connection to rb-phmd can be established**

            **Test Steps**
                1. Start/Restart tester daemon (rb-phmd is not started)
                2. Get TED interface
                3. Setup and trigger event flow:
                    - Try to report a checkpoint

                **Expected Result:**
                    - SupervisedEntity logs an error, stating that no connection to rb-phmd is possible

        """
        # 1
        assert restart_ted

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt
        ted.setup([CheckpointReport(CheckpointId=307)])
        ted.start_flow()

        assert wait_for_matches(dlt, ['Connection to PHM daemon failed'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    @pytest.mark.parametrize('restart_phm',
                            [PhmParams(cycle_time=2000,
                                    config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_2000ms_large_supervision_buffer')
                                        .to_param()],
                            indirect=True)
    def test_supervised_entity_ring_buffer_overflow_negative(self, get_ted_facade, get_dlt):
        """Negative test for supervised entity's ring buffer overflow.

        .. test_spec:: test_supervised_entity_ring_buffer_overflow_negative
            :id: TS_BINARY_SUPERVISED_ENTITY-RING-BUFFER-OVERFLOW-NEGATIVE
            :status: accepted
            :tests:
                DD_RING_BUFFER_OVERFLOW,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            Given Alive, Deadline, Logical supervision configured for the same SupervisedEntity,
            when the ring buffer of the SupervisedEntity overflows,
            then Alive, Deadline, Logical supervisions move to EXPIRED state and stay in EXPIRED after process restart.

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_3000ms
                    :end-before: end_machine_3000ms

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_307_308
                    :end-before: end_dsv_prc0_prt0_307_308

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
                3. Setup and trigger event flow:
                    - Default ring buffer size = 512
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE, Alive (asv_prc0_prt0_201), Deadline \
                    (dsv_prc0_prt0_307_308), Logical (logsv_prc0_prt0_511_517) supervision configured for the same SupervisedEntity
                    - Report 1 checkpoint more than configured ring buffer size
                    - Restart the process in FG state FG0_MON1_INIT_FGSTATE

                **Expected Result:**
                    - In FG state FG0_MON1_INIT_FGSTATE, asv_prc0_prt0_201, dsv_prc0_prt0_307_308 and logsv_prc0_prt0_511_517 are in state OK
                    - asv_prc0_prt0_201, dsv_prc0_prt0_307_308, logsv_prc0_prt0_511_517 move to EXPIRED after reporting one checkpoint more than configured ring buffer size
                    - asv_prc0_prt0_201, dsv_prc0_prt0_307_308, logsv_prc0_prt0_511_517 move to DEACTIVATED as the process is terminated
                    - asv_prc0_prt0_201, dsv_prc0_prt0_307_308, logsv_prc0_prt0_511_517 move in EXPIRED after the process restart

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Cause overflow
        event_flow = []
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE))
        event_flow.append(CheckpointReportInLoop(CheckpointId=308,times=K_SUPERVISED_ENTITY_IPC_SIZE))
        event_flow.append(CheckpointReport(CheckpointId=307))
        ted.setup(event_flow)
        ted.start_flow()

        assert wait_for_matches(dlt, ['data loss', 'ring buffer occurred', 'process_0'])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'EXPIRED', 'due to shared memory overflow'])
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_307_308 ', 'EXPIRED', 'Ring Buffer Overflow'])
        assert wait_for_matches(dlt, ['logsv_prc0_prt0_511_517 ', 'EXPIRED', 'data loss'])

        # Terminate process
        dlt.clear_list()
        event_flow = []
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE))
        ted.setup(event_flow)
        ted.start_flow()
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'DEACTIVATED'])
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_307_308 ', 'DEACTIVATED'])
        assert wait_for_matches(dlt, ['logsv_prc0_prt0_511_517 ', 'DEACTIVATED'])

        # Restart process
        dlt.clear_list()
        event_flow = []
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE))
        ted.setup(event_flow)
        ted.start_flow()

        assert not wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'OK'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['dsv_prc0_prt0_307_308 ', 'OK'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['logsv_prc0_prt0_511_517 ', 'OK'], timeout_seconds=1)
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'EXPIRED', 'due to shared memory overflow'])
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_307_308 ', 'EXPIRED', 'Ring Buffer Overflow'])
        assert wait_for_matches(dlt, ['logsv_prc0_prt0_511_517 ', 'EXPIRED', 'data loss'])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    @pytest.mark.parametrize('restart_phm',
                            [PhmParams(cycle_time=2000,
                                    config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_2000ms_large_supervision_buffer')
                                        .to_param()],
                            indirect=True)
    def test_supervised_entity_ring_buffer_overflow(self, get_ted_facade, get_dlt):
        """Positive test for supervised entity's ring buffer.

        .. test_spec:: test_supervised_entity_ring_buffer_overflow
            :id: TS_BINARY_SUPERVISED_ENTITY-RING-BUFFER-OVERFLOW
            :status: accepted
            :tests:
                DD_RING_BUFFER_OVERFLOW,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            Given Alive, Deadline, Logical supervision configured for the same SupervisedEntity,
            when the ring buffer of the SupervisedEntity is filled 100%,
            then no overflow occurs and Alive, Deadline, Logical supervisions stay in OK.

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_3000ms
                    :end-before: end_machine_3000ms

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt0_307_308
                    :end-before: end_dsv_prc0_prt0_307_308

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
                3. Setup and trigger event flow:
                    - Default ring buffer size = 512
                    - Process is started in FG state FG0_MON1_INIT_FGSTATE, Alive (asv_prc0_prt0_201), Deadline \
                    (dsv_prc0_prt0_307_308), Logical (logsv_prc0_prt0_511_517) supervision configured for the same SupervisedEntity
                    - Report as many checkpoints as the configured ring buffer size

                **Expected Result:**
                    - In FG state FG0_MON1_INIT_FGSTATE, asv_prc0_prt0_201, dsv_prc0_prt0_307_308 and logsv_prc0_prt0_511_517 are in state OK
                    - asv_prc0_prt0_201, dsv_prc0_prt0_307_308, logsv_prc0_prt0_511_517 stay in OK, as no overflow occurs

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        event_flow = []
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE))
        event_flow.append(CheckpointReportInLoop(CheckpointId=308,times=K_SUPERVISED_ENTITY_IPC_SIZE))
        event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE))
        ted.setup(event_flow)
        ted.start_flow()

        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'OK'])
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_307_308 ', 'OK'])
        assert wait_for_matches(dlt, ['logsv_prc0_prt0_511_517 ', 'OK'])
        assert not wait_for_matches(dlt, ['data loss', 'ring buffer occurred', 'process_0'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'EXPIRED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['dsv_prc0_prt0_307_308 ', 'EXPIRED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['logsv_prc0_prt0_511_517 ', 'EXPIRED'], timeout_seconds=1)
