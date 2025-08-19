#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# Copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================
"""Test for watchdog.

**Test Scope**
    The test is using the following artifacts:

        - Executable: rb-phmd
        - Library: librb-phm
        - Dependent libraries without mocking
        - Runtime dependent daemons required for:

            - rb-phmd
            - DLT logging
            - rb-watchdog

**Test Design**
    The test used the default 'TestFramework' configuration. For details refer to:
        - tests/framework/phmtest-plugin/model_ar-21-11/`*`.arxml

    We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.
"""

import logging
import time

import pytatoo
import pytest
from conftest import PhmParams, TedParams, get_phm_process_config_without_parameterized
from pytatoo import SshClient
from RecoveryNotification.test_recovery_notification import helper_stopped_global_supervision_gsv_5

from tools.check_dlt.check_dlt import check_dlt_messages, check_dlt_messages_timestamps, wait_for_matches
from tools.process_handler.process_handler import Process, remove_shmem_files, watchdog_enable
from tools.ted_facade.ted_facade import (
    EXM_PROTOTYPE0_SPECIFIER,
    STM_PROTOTYPE0_SPECIFIER,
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
    PHMTEST_0_PROCESS,
    PROC_INITIALIZING,
    PROC_RUNNING,
    PROC_STARTING,
    PROC_TERMINATED,
    PROC_TERMINATING,
    STM_FAKE_PROCESS,
)


class TestWatchdog:
    """Test specification for watchdog.

    .. test_spec:: TestWatchdog
        :id: TS_BINARY_QUAL_WATCHDOG
        :status: accepted
        :tags:
           test_equi_class,
           test_req_based,
           test_fault_inj,
           test_boundary,
           no_test_interface
        :tests:
            SB_EXE_RB-PHMD

        **Test Techniques**

        Failure scenarios and configuration boundaries of watchdog are covered exhaustively on unit/component test level (refer to :need:`TS_CT_TS_UT_WATCHDOG-WATCHDOGIMPL`).

        +------------------------+-----------------------------------------------------------+----------------------------------------------------------------------+
        | Feature                | Classes/Partitions/Faults                                 | Test                                                                 |
        +========================+===========================================================+======================================================================+
        | Watchdog count         | number_of_watchdog: empty [0]                             | :any:`test_watchdog_no_watchdog_configured`                          |
        |                        +-----------------------------------------------------------+----------------------------------------------------------------------+
        |                        | number_of_watchdog: min [1]                               | :any:`test_watchdog_servicing_single_watchdog`                       |
        |                        +-----------------------------------------------------------+----------------------------------------------------------------------+
        |                        | number_of_watchdog: mid [2]                               | :any:`test_watchdog_servicing_two_watchdogs`,                        |
        |                        |                                                           | :any:`test_watchdog_fire_two_watchdogs`                              |
        |                        +-----------------------------------------------------------+----------------------------------------------------------------------+
        |                        | number_of_watchdog: max [3]                               | :any:`test_watchdog_servicing_three_watchdogs`                       |
        +------------------------+-----------------------------------------------------------+----------------------------------------------------------------------+
        | Watchdog activation/   | activation: [true], *deactivateOnShutdown*: [false],      | :any:`test_watchdog_nowayout`                                        |
        | deactivation           | *requireMagicClose*: [false]                              |                                                                      |
        |                        +-----------------------------------------------------------+----------------------------------------------------------------------+
        |                        | activation: [true], *deactivateOnShutdown*: [true],       | :any:`test_watchdog_servicing_two_watchdogs`                         |
        |                        | *requireMagicClose*: [false]                              |                                                                      |
        |                        +-----------------------------------------------------------+----------------------------------------------------------------------+
        |                        | | watchdog1:                                              | :any:`test_watchdog_servicing_two_watchdogs_deactivation`            |
        |                        | |   activation: [true], *deactivateOnShutdown*: [true],   |                                                                      |
        |                        | |   *requireMagicClose*: [false]                          |                                                                      |
        |                        | | watchdog2:                                              |                                                                      |
        |                        | |   activation: [true], *deactivateOnShutdown*: [false],  |                                                                      |
        |                        | |   *requireMagicClose*: [false]                          |                                                                      |
        |                        +-----------------------------------------------------------+----------------------------------------------------------------------+
        |                        | activation: [true], *deactivateOnShutdown*: [true],       | :any:`test_watchdog_servicing_single_watchdog`                       |
        |                        | *requireMagicClose*: [true], *maxTimeout*: mid [1000ms]   |                                                                      |
        |                        +-----------------------------------------------------------+----------------------------------------------------------------------+
        |                        | *maxTimeout*: min [100ms], mid [1000ms], max [30000ms]    | :any:`test_watchdog_expiration_when_phm_killed`                      |
        +------------------------+-----------------------------------------------------------+----------------------------------------------------------------------+
        | Watchdog               | reconfigure: [true], access_remaining_time: [true]        | :any:`test_watchdog_remaining_time`                                  |
        | reconfiguration        |                                                           |                                                                      |
        +------------------------+-----------------------------------------------------------+----------------------------------------------------------------------+
        | Watchdog reaction      | critical_error: [phm process is killed]                   | :any:`test_watchdog_expiration_when_phm_killed`                      |
        |                        +-----------------------------------------------------------+----------------------------------------------------------------------+
        |                        | critical_error: [recovery service is not available]       | :any:`test_watchdog_firing_for_recovery_not_available`               |
        |                        +-----------------------------------------------------------+----------------------------------------------------------------------+
        |                        | critical_error: [STM failed]                              | :any:`test_watchdog_firing_stm_failure`                              |
        |                        +-----------------------------------------------------------+----------------------------------------------------------------------+
        |                        | critical_error: [EXM failed]                              | :any:`test_watchdog_firing_exm_failure`                              |
        |                        +-----------------------------------------------------------+----------------------------------------------------------------------+
        |                        | critical_error: [process states from EXM cannot be read]  | :any:`test_watchdog_fire_when_error_reading_processstates`           |
        |                        +-----------------------------------------------------------+----------------------------------------------------------------------+
        |                        | supervision_error: [true], critical_error: [false],       | :any:`test_watchdog_firing_for_notification_timeout`                 |
        |                        | recovery_response: [timed out]                            |                                                                      |
        +------------------------+-----------------------------------------------------------+----------------------------------------------------------------------+
        | Watchdog servicing     | supervision_error: [false], critical_error: [false]       | :any:`test_watchdog_servicing_single_watchdog`,                      |
        |                        |                                                           | :any:`test_watchdog_servicing_two_watchdogs`,                        |
        |                        |                                                           | :any:`test_watchdog_servicing_stm_no_failure`,                       |
        |                        |                                                           | :any:`test_watchdog_servicing_exm_no_failure`                        |
        |                        +-----------------------------------------------------------+----------------------------------------------------------------------+
        |                        | supervision_error: [true], critical_error: [false],       | :any:`test_watchdog_servicing_for_notification_not_timedout`         |
        |                        | recovery_response: [within time]                          |                                                                      |
        +------------------------+-----------------------------------------------------------+----------------------------------------------------------------------+

        .. note::
            - Configuration values are highlighted in *italic*.

        +-----------------------------------------------------------------------------+------------------------------------+
        | Requirement                                                                 | Primary Feature                    |
        +=============================================================================+====================================+
        | :need:`SWS_SAF_PHM_CONFIGURATION_SPECIFY_USED_WATCHDOGS_00009`              | Watchdog count                     |
        +-----------------------------------------------------------------------------+------------------------------------+
        | :need:`SWS_SAF_SUPPORT_NO_WATCHDOG_00010`                                   | Watchdog count                     |
        +-----------------------------------------------------------------------------+------------------------------------+
        | :need:`SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_MAGIC_CLOSE_00015`                 | Watchdog activation/deactivation   |
        +-----------------------------------------------------------------------------+------------------------------------+
        | :need:`SWS_SAF_WATCHDOG_DEVICE_TIMEOUT_00005`                               | Watchdog activation/deactivation,  |
        |                                                                             | Watchdog reconfiguration           |
        +-----------------------------------------------------------------------------+------------------------------------+
        | :need:`SWS_SAF_WATCHDOG_DEVICE_ENABLE_00018`                                | Watchdog activation/deactivation   |
        +-----------------------------------------------------------------------------+------------------------------------+
        | :need:`SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_QNX_00044`                      | Watchdog reconfiguration           |
        +-----------------------------------------------------------------------------+------------------------------------+
        | :need:`SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_NO_WAY_OUT_00014`                  | Watchdog activation/deactivation   |
        +-----------------------------------------------------------------------------+------------------------------------+
        | :need:`SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016`                       | Watchdog count                     |
        +-----------------------------------------------------------------------------+------------------------------------+
        | :need:`SWS_SAF_WATCHDOG_DISABLE_DEVICE_00045`                               | Watchdog activation/deactivation   |
        +-----------------------------------------------------------------------------+------------------------------------+
        | :need:`SWS_SAF_PHM_SUPPORT_TIMEOUT_WATCHDOG_00011`                          | Watchdog activation/deactivation   |
        +-----------------------------------------------------------------------------+------------------------------------+
        | :need:`SWS_SAF_PHM_DAEMON_DOES_NOT_CALL_WATCHDOG_DISABLE_WHEN_KILLED_00006` | Watchdog reaction                  |
        +-----------------------------------------------------------------------------+------------------------------------+
        | :need:`SWS_PHM_00104`                                                       | Watchdog reaction                  |
        +-----------------------------------------------------------------------------+------------------------------------+
        | :need:`SWS_PHM_00105`                                                       | Watchdog reaction                  |
        +-----------------------------------------------------------------------------+------------------------------------+
        | :need:`SWS_PHM_00106`                                                       | Watchdog servicing                 |
        +-----------------------------------------------------------------------------+------------------------------------+
        | :need:`SWS_SAF_WATCHDOG_REACTION_UNAVAILABLE_RECOVERY_HANDLER_00004`        | Watchdog reaction                  |
        +-----------------------------------------------------------------------------+------------------------------------+
        | :need:`SWS_SAF_PHM_LOGS_WATCHDOG_REMAINING_TIME_QNX_00021`                  | Watchdog reconfiguration           |
        +-----------------------------------------------------------------------------+------------------------------------+
        | :need:`SWS_SAF_PHM_DAEMON_EXM_PROCESS_STATE_ERROR_00037`                    | Watchdog reaction                  |
        +-----------------------------------------------------------------------------+------------------------------------+

    """

    def get_phm_process_config(self, cycle_time_ms = None, wdg_file = None, wdg_timeout_max = None, config = None):
        """Helper to build the phm process configuration.

        Args:
        cycle_time_ms: The phmd cycle time in ms
        wdg_file: The device file path of the watchdog device
        wdg_timeout_max: The maximum watchdog timeout in ms
        config: A complete configuration path. If provided, this takes precedence over other values
        """
        params = PhmParams(cycle_time=cycle_time_ms, wdg_file=wdg_file, wdg_timeout_max=wdg_timeout_max, config=config)

        process_config_phm =  get_phm_process_config_without_parameterized()
        process_config_phm.environment_variables = dict(params.env)

        return process_config_phm


    @pytest.fixture(name='qnx_only')
    def fixture_qnx_only(self, get_os_info):
        """Fixture: Enables test only for QNX, disables test for Linux."""
        if get_os_info != 'neutrino':
            pytest.skip(
                'Virtual watchdog currently only supported for QNX. Skipping test for Linux')

    @pytest.mark.usefixtures('qnx_only','restart_ted','get_ted_facade')
    @pytest.mark.usefixtures('start_phmd_required_processes')
    def test_watchdog_no_watchdog_configured(self, get_ssh, get_dlt):
        """Test for zero watchdog configuration.

        .. test_spec:: test_watchdog_no_watchdog_configured
            :id: TS_BINARY_WATCHDOG-NOT-CONFIGURED
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD,
                SWS_SAF_PHM_CONFIGURATION_SPECIFY_USED_WATCHDOGS_00009,
                SWS_SAF_SUPPORT_NO_WATCHDOG_00010
            :tags: no_test_*

            **Verify that when phm is started without a watchdog configured, there is not error but
            watchdog is not enabled.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/Machines_testframework_machine.arxml
                    :language: html
                    :start-after: begin_testframework_machine
                    :end-before: end_testframework_machine

            **Test Design**

                We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

            **Test Case 1**

                **Test Steps**

                0. *Start Virtual Watchdog Driver and PHM dependencies*

                    **Expected Result:**
                    Virtual Watchdog Driver and PHM dependencies started

                1. Start PHM without a watchdog configuration

                    **Expected Result:**

                        - PHM initialization succeeds
                        - Warning is logged that no watchdog is configured
                        - No watchdog is enabled

        """
        # Step 0
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Step 1
        process_config_phmd = self.get_phm_process_config()
        process_phmd = Process(get_ssh, process_config_phmd)
        assert process_phmd.restart()

        # Step 1 Verify
        assert wait_for_matches(dlt, ['Configured watchdogs:', '0'])

        assert not check_dlt_messages(
            dlt.get_list(), ['watchdog', 'enabled successfully'])

        process_phmd.stop()

    @pytest.mark.usefixtures('qnx_only','restart_ted','get_ted_facade')
    @pytest.mark.usefixtures('start_phmd_required_processes', 'restart_watchdog_driver')
    def test_watchdog_servicing_single_watchdog(self, get_ssh, get_dlt):
        """Test servicing of single watchdog.

        .. test_spec:: test_watchdog_servicing_single_watchdog
            :id: TS_BINARY_SINGLE-WATCHDOG
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD,
                SWS_SAF_PHM_CONFIGURATION_SPECIFY_USED_WATCHDOGS_00009,
                SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_MAGIC_CLOSE_00015,
                SWS_SAF_WATCHDOG_DEVICE_TIMEOUT_00005,
                SWS_SAF_WATCHDOG_DEVICE_ENABLE_00018,
                SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_QNX_00044
            :tags: no_test_*

            **Verify that a configured watchdog with active magic close feature is enabled and serviced when phm is started
            and disabled when phm is cleanly terminated.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_500ms_wdg_1000ms_magicclose
                    :end-before: end_machine_500ms_wdg_1000ms_magicclose

            **Test Design**

                We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

            **Test Case 1**

                **Test Steps**

                0. Start Virtual Watchdog Driver and PHM dependencies

                    **Expected Result:**
                    Virtual Watchdog Driver and PHM dependencies started

                1. Start PHM with configured watchdog and wait a few seconds for watchdog servicing

                    **Expected Result:**

                        - Watchdog device was enabled successfully
                        - Watchdog device timeout was set by PHM
                        - Watchdog device was serviced by PHM

                2. Terminate the PHM cleanly by sending SIGTERM signal

                    **Expected Result:**

                        - PHM Daemon terminates successfully
                        - Watchdog device was successfully disabled by PHM

        """
        # Step 0
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Step 1
        process_config_phmd = self.get_phm_process_config(config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_500ms_wdg_1000ms_magicclose')
        process_phmd = Process(get_ssh, process_config_phmd)
        assert process_phmd.restart()

        # Step 1 Verify
        assert wait_for_matches(
            dlt, ['User application opens', '/dev/watchdog'])
        assert wait_for_matches(dlt, ['watchdog', 'enabled successfully'])
        assert wait_for_matches(dlt, ['IOCTL WDIOS_ENABLECARD'])
        assert wait_for_matches(dlt, ['IOCTL WDIOC_GETTIMEOUT'])
        assert wait_for_matches(dlt, ['IOCTL WDIOC_SETTIMEOUT'])
        assert wait_for_matches(dlt, ['IOCTL WDIOC_KEEPALIVE'])

        assert wait_for_matches(dlt, ['Current watchdog ( /dev/watchdog ) timeout is'])
        assert wait_for_matches(dlt, ['Remaining time for watchdog ( /dev/watchdog ) is'])
        assert wait_for_matches(dlt, ['Watchdog ( /dev/watchdog ) is configured with timeout = 1000 ms'])

        # Step 2
        process_phmd.stop()

        # Step 2 Verify
        assert wait_for_matches(dlt, ['IOCTL WDIOS_DISABLECARD'])
        assert wait_for_matches(
            dlt, ["Disable watchdog as magic char 'V' is read"])
        assert wait_for_matches(
            dlt, ['watchdog', 'successfully', 'disabled'])

    @pytest.mark.usefixtures('qnx_only','restart_ted','get_ted_facade')
    @pytest.mark.usefixtures('start_phmd_required_processes','restart_watchdog_driver')
    def test_watchdog_nowayout(self, get_ssh, get_dlt):
        """Test for watchdog nowayout.

        .. test_spec:: test_watchdog_nowayout
            :id: TS_BINARY_WATCHDOG-NOWAYOUT
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD,
                SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_NO_WAY_OUT_00014
            :tags: no_test_*

            **Verify that phm daemon does not try to disable watchdog that is configured with no-way-out property.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_500ms_wdg_1000ms_nowayout
                    :end-before: end_machine_500ms_wdg_1000ms_nowayout

            **Test Case 1**

                **Test Steps**

                0. Start Virtual Watchdog Driver and PHM dependencies

                    **Expected Result:**

                        - Virtual Watchdog Driver and PHM dependencies started

                1. Start PHM with configured watchdog and wait a few seconds for watchdog servicing

                    **Expected Result:**

                        - Watchdog device was enabled successfully

                2. Terminate the PHM cleanly by sending SIGTERM signal

                    **Expected Result:**

                        - PHM Daemon terminates successfully
                        - Watchdog device was not disabled by PHM and will expire

        """
        # Step 0
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Step 1
        process_config_phmd = self.get_phm_process_config(config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_500ms_wdg_1000ms_nowayout')
        process_phmd = Process(get_ssh, process_config_phmd)
        assert process_phmd.restart()

        # Step 1 Verify
        assert wait_for_matches(
            dlt, ['User application opens', '/dev/watchdog'])
        assert wait_for_matches(dlt, ['watchdog', 'enabled successfully'])
        assert wait_for_matches(dlt, ['IOCTL WDIOS_ENABLECARD'])
        assert wait_for_matches(dlt, ['IOCTL WDIOC_KEEPALIVE'])
        assert not wait_for_matches(dlt, ['watchdog expired'], timeout_seconds=1)

        # Step 2
        process_phmd.stop()
        assert not wait_for_matches(dlt, ['IOCTL WDIOS_DISABLECARD'], timeout_seconds=1)

        # Step 2 Verify
        assert wait_for_matches(dlt, ['Phm Daemon', 'Received termination request'])
        assert not wait_for_matches(
            dlt, ['watchdog', 'successfully', 'disabled'], timeout_seconds=1)
        assert wait_for_matches(dlt, ['watchdog expired'])

    @pytest.mark.parametrize('restart_watchdog_driver', [[('WDG', '1'), ('WDG', '2')]], indirect=True)
    @pytest.mark.usefixtures('qnx_only','start_phmd_required_processes','restart_watchdog_driver','restart_ted','get_ted_facade')
    def test_watchdog_servicing_two_watchdogs(self, get_ssh, get_dlt):
        """Test servicing of two watchdogs.

        .. test_spec:: test_watchdog_servicing_two_watchdogs
            :id: TS_BINARY_TWO-WATCHDOGS
            :status: accepted
            :tests:
                SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016,
                SB_EXE_RB-PHMD,
                SWS_SAF_PHM_CONFIGURATION_SPECIFY_USED_WATCHDOGS_00009,
                SWS_SAF_WATCHDOG_DEVICE_ENABLE_00018
            :tags: no_test_*

            **Verify that 2 configured watchdogs are enabled and serviced when phm is started
            and are disabled when phm is cleanly terminated.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_1000ms_wdg_2000ms_wdg_2000ms
                    :end-before: end_machine_1000ms_wdg_2000ms_wdg_2000ms

            **Test Design**

                We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

            **Test Case 1**

                **Test Steps**

                0. Start Virtual Watchdog Driver and PHM dependencies

                    **Expected Result:**

                        - PHM dependencies started
                        - Virtual Watchdog Driver is started twice, creating /dev/watchdog1 and /dev/watchdog2

                1. Start PHM with configured watchdogs and wait a few seconds for servicing both watchdogs

                    **Expected Result:**

                        - Both Watchdog devices were enabled successfully
                        - Both Watchdog devices timeout was set by PHM
                        - Both Watchdog devices were serviced by PHM

                2. Terminate the PHM cleanly by sending SIGTERM signal

                    **Expected Result:**

                        - PHM Daemon terminates successfully
                        - Both Watchdog devices were successfully disabled by PHM

        """
        # Step 0
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Step 1
        process_config_phmd = self.get_phm_process_config(config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_1000ms_wdg_2000ms_wdg_2000ms')
        process_phmd = Process(get_ssh, process_config_phmd)
        assert process_phmd.restart()

        # Step 1 Verify
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'User application opens', '/dev/watchdog1'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'watchdog', 'enabled successfully'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'IOCTL WDIOS_ENABLECARD'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'IOCTL WDIOC_GETTIMEOUT'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'IOCTL WDIOC_SETTIMEOUT'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'IOCTL WDIOC_KEEPALIVE'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog2', 'User application opens', '/dev/watchdog2'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog2', 'watchdog', 'enabled successfully'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog2', 'IOCTL WDIOS_ENABLECARD'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog2', 'IOCTL WDIOC_GETTIMEOUT'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog2', 'IOCTL WDIOC_SETTIMEOUT'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog2', 'IOCTL WDIOC_KEEPALIVE'])

        assert wait_for_matches(dlt, ['Current watchdog ( /dev/watchdog1 ) timeout is'])
        assert wait_for_matches(dlt, ['Remaining time for watchdog ( /dev/watchdog1 ) is'])
        assert wait_for_matches(dlt, ['Watchdog ( /dev/watchdog1 ) is configured with timeout = 2000 ms'])
        assert wait_for_matches(dlt, ['Current watchdog ( /dev/watchdog2 ) timeout is'])
        assert wait_for_matches(dlt, ['Remaining time for watchdog ( /dev/watchdog2 ) is'])
        assert wait_for_matches(dlt, ['Watchdog ( /dev/watchdog2 ) is configured with timeout = 2000 ms'])

        # Step 2
        process_phmd.stop()
        # Step 2 Verify
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'IOCTL WDIOS_DISABLECARD'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'watchdog', 'successfully', 'disabled'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog2', 'IOCTL WDIOS_DISABLECARD'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog2', 'watchdog', 'successfully', 'disabled'])

    @pytest.mark.parametrize('restart_watchdog_driver', [[('WDG', '1'), ('WDG', '2')]], indirect=True)
    @pytest.mark.usefixtures('qnx_only','start_phmd_required_processes','restart_watchdog_driver','restart_ted','get_ted_facade')
    def test_watchdog_servicing_two_watchdogs_deactivation(self, get_ssh, get_dlt):
        """Test for deactivation of one watchdog among two watchdogs.

        .. test_spec:: test_watchdog_servicing_two_watchdogs_deactivation
            :id: TS_BINARY_TWO-WATCHDOGS-SINGLE-DEACTIVATION
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD,
                SWS_SAF_WATCHDOG_DISABLE_DEVICE_00045
            :tags: no_test_*

            **Verify that when 2 watchdogs are configured, only one of which shall be deactivated upon shutdown,
            phm daemon only deactivates the watchdog which is configured for deactivation**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_1000ms_wdg_2000ms_wdg_2000ms_single_deactivate
                    :end-before: end_machine_1000ms_wdg_2000ms_wdg_2000ms_single_deactivate

            **Test Design**

                We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

            **Test Case 1**

                **Test Steps**

                0. *Start Virtual Watchdog Driver and PHM dependencies*

                    **Expected Result:**
                    *PHM dependencies started*
                    *Virtual Watchdog Driver is started twice, creating /dev/watchdog1 and /dev/watchdog2*

                1. *Start PHM with configured watchdogs and wait a few seconds for servicing both watchdogs*

                    **Expected Result:**

                        - Both Watchdog devices were enabled successfully

                2. *Terminate the PHM cleanly by sending SIGTERM signal*

                    **Expected Result:**

                        - PHM Daemon terminates successfully
                        - Only /dev/watchdog1 was successfully disabled by PHM, /dev/watchdog2 was not disabled

        """
        # Step 0
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Step 1
        process_config_phmd = self.get_phm_process_config(config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_1000ms_wdg_2000ms_wdg_2000ms_single_deactivate')
        process_phmd = Process(get_ssh, process_config_phmd)
        assert process_phmd.restart()

        # Step 1 Verify
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'User application opens', '/dev/watchdog1'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'watchdog', 'enabled successfully'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog2', 'User application opens', '/dev/watchdog2'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog2', 'watchdog', 'enabled successfully'])

        time.sleep(1)

        # Step 2
        process_phmd.stop()
        # Step 2 Verify
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'IOCTL WDIOS_DISABLECARD'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'watchdog', 'successfully', 'disabled'])
        assert not wait_for_matches(
            dlt, ['/dev/watchdog2', 'IOCTL WDIOS_DISABLECARD'], timeout_seconds=1)
        assert not wait_for_matches(
            dlt, ['/dev/watchdog2', 'watchdog', 'successfully', 'disabled'], timeout_seconds=1)
        assert wait_for_matches(dlt, ['/dev/watchdog2', 'watchdog expired'])

    @pytest.mark.parametrize('restart_watchdog_driver', [[('WDG', '1'), ('WDG', '2'), ('WDG', '3')]], indirect=True)
    @pytest.mark.parametrize('restart_ted', [TedParams(config_name='exm_fake_process').to_param()], indirect=True)
    @pytest.mark.usefixtures('qnx_only','start_phmd_required_processes','restart_watchdog_driver','restart_ted')
    def test_watchdog_servicing_three_watchdogs(self, get_ssh, get_dlt, get_ted_facade):
        """Test servicing of three watchdogs.

        .. test_spec:: test_watchdog_servicing_three_watchdogs
            :id: TS_BINARY_THREE-WATCHDOGS
            :status: accepted
            :tests:
                SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify that 3 configured watchdogs are enabled and serviced when phm is started
            and are disabled when phm is cleanly terminated.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_1000ms_wdg_2000ms_wdg_2000ms_wdg_2000ms
                    :end-before: end_machine_1000ms_wdg_2000ms_wdg_2000ms_wdg_2000ms

            **Test Design**

                We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

            **Test Case 1**

                **Test Steps**

                0. Start Virtual Watchdog Driver and PHM dependencies

                    **Expected Result:**

                        - PHM dependencies started
                        - Virtual Watchdog Driver is started twice, creating /dev/watchdog1, /dev/watchdog2 and /dev/watchdog3

                1. Start PHM with configured watchdogs and wait a few seconds for servicing both watchdogs

                    **Expected Result:**

                        - All Watchdog devices were enabled successfully
                        - All Watchdog devices timeout was set by PHM
                        - All Watchdog devices were serviced by PHM

                2. Terminate the PHM cleanly by sending SIGTERM signal

                    **Expected Result:**

                        - PHM Daemon terminates successfully
                        - All Watchdog devices were successfully disabled by PHM

        """
        # Step 0
        dlt: pytatoo.dlt.DltReader = get_dlt
        ssh: SshClient = get_ssh

        # Step 1
        process_config_phmd = self.get_phm_process_config(config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_1000ms_wdg_2000ms_wdg_2000ms_wdg_2000ms')
        process_phmd = Process(ssh, process_config_phmd)
        assert process_phmd.restart()
        # Keep reporting EXM checkpoints to avoid firing of watchdog
        self.helper_valid_global_supervision_exm(get_ted_facade)

        # Step 1 Verify
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'User application opens', '/dev/watchdog1'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'watchdog', 'enabled successfully'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'IOCTL WDIOS_ENABLECARD'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'IOCTL WDIOC_GETTIMEOUT'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'IOCTL WDIOC_SETTIMEOUT'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'IOCTL WDIOC_KEEPALIVE'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog2', 'User application opens', '/dev/watchdog2'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog2', 'watchdog', 'enabled successfully'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog2', 'IOCTL WDIOS_ENABLECARD'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog2', 'IOCTL WDIOC_GETTIMEOUT'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog2', 'IOCTL WDIOC_SETTIMEOUT'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog2', 'IOCTL WDIOC_KEEPALIVE'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog3', 'User application opens', '/dev/watchdog3'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog3', 'watchdog', 'enabled successfully'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog3', 'IOCTL WDIOS_ENABLECARD'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog3', 'IOCTL WDIOC_GETTIMEOUT'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog3', 'IOCTL WDIOC_SETTIMEOUT'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog3', 'IOCTL WDIOC_KEEPALIVE'])

        assert wait_for_matches(dlt, ['Current watchdog ( /dev/watchdog1 ) timeout is'])
        assert wait_for_matches(dlt, ['Remaining time for watchdog ( /dev/watchdog1 ) is'])
        assert wait_for_matches(dlt, ['Watchdog ( /dev/watchdog1 ) is configured with timeout = 2000 ms'])
        assert wait_for_matches(dlt, ['Current watchdog ( /dev/watchdog2 ) timeout is'])
        assert wait_for_matches(dlt, ['Remaining time for watchdog ( /dev/watchdog2 ) is'])
        assert wait_for_matches(dlt, ['Watchdog ( /dev/watchdog2 ) is configured with timeout = 2000 ms'])
        assert wait_for_matches(dlt, ['Current watchdog ( /dev/watchdog3 ) timeout is'])
        assert wait_for_matches(dlt, ['Remaining time for watchdog ( /dev/watchdog3 ) is'])
        assert wait_for_matches(dlt, ['Watchdog ( /dev/watchdog3 ) is configured with timeout = 2000 ms'])

        # Step 2
        process_phmd.stop()
        remove_shmem_files(ssh)

        # Step 2 Verify
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'IOCTL WDIOS_DISABLECARD'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog1', 'watchdog', 'successfully', 'disabled'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog2', 'IOCTL WDIOS_DISABLECARD'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog2', 'watchdog', 'successfully', 'disabled'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog3', 'IOCTL WDIOS_DISABLECARD'])
        assert wait_for_matches(
            dlt, ['/dev/watchdog3', 'watchdog', 'successfully', 'disabled'])

    @pytest.mark.parametrize(('cycle_time_param', 'max_timeout_param'), [(20, 100), (500, 1000), (500, 30000)])
    @pytest.mark.usefixtures('qnx_only','start_phmd_required_processes','restart_watchdog_driver','restart_ted','get_ted_facade')
    def test_watchdog_expiration_when_phm_killed(self, get_ssh, get_dlt, cycle_time_param, \
                                                 max_timeout_param):
        """Test for expiring watchdog when PHM is killed.

        .. test_spec:: test_watchdog_expiration_when_phm_killed
            :id: TS_BINARY_WATCHDOG-EXPIRATION-PHM-KILLED
            :status: accepted
            :tests:
                SWS_SAF_PHM_SUPPORT_TIMEOUT_WATCHDOG_00011,
                SB_EXE_RB-PHMD,
                SWS_SAF_PHM_DAEMON_DOES_NOT_CALL_WATCHDOG_DISABLE_WHEN_KILLED_00006
            :tags: no_test_*

            **Verify that a configured watchdog is enabled when phm is started and is still enabled when phm is terminated
            with SIGKILL.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_20ms_wdg_100ms
                    :end-before: end_machine_20ms_wdg_100ms

                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_500ms_wdg_1000ms
                    :end-before: end_machine_500ms_wdg_1000ms

                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_500ms_wdg_30000ms
                    :end-before: end_machine_500ms_wdg_30000ms

            **Test Design**

                We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

            **Test Case 1**

                **Test Steps**

                0. Start Virtual Watchdog Driver and PHM dependencies

                    **Expected Result:**
                    Virtual Watchdog Driver and PHM dependencies started

                1. Start PHM with one configured watchdog

                    **Expected Result:**

                        - PHM initialization succeeds
                        - Watchdog is enabled

                2. Kill PHM with SIGKILL

                    **Expected Result:**

                        - Watchdog is not disabled and will expire

        """
        # Step 0
        dlt: pytatoo.dlt.DltReader = get_dlt
        ssh: SshClient = get_ssh

        # Step 1
        process_config_phmd = self.get_phm_process_config(cycle_time_ms=cycle_time_param, wdg_file='/dev/watchdog', wdg_timeout_max=max_timeout_param)
        process_phmd = Process(ssh, process_config_phmd)
        assert process_phmd.restart()

        # Step 1 Verify
        assert wait_for_matches(dlt, ['Watchdog ( /dev/watchdog ) is configured with timeout = ' + str(max_timeout_param) + ' ms'])
        assert wait_for_matches(dlt, ['watchdog', 'enabled successfully'])

        # Step 2
        process_phmd.stop(force=True)
        time.sleep((max_timeout_param/1000) + 5)

        # Step 2 Verify
        messages = dlt.get_list()
        assert not check_dlt_messages(
            messages, ['watchdog', 'successfully', 'disabled'])
        assert check_dlt_messages(messages, ['watchdog expired'])

        # Clean
        remove_shmem_files(ssh)


    @pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 2000')], indirect=True)
    @pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=500, wdg_file='/dev/watchdog', wdg_timeout_max=1000).to_param()], indirect=True)
    @pytest.mark.usefixtures('qnx_only','restart_watchdog_driver','restart_ted','get_ted_facade')
    def test_watchdog_firing_for_notification_timeout(self,restart_stm_phm_and_ted, \
        get_ted_facade, get_dlt, get_ssh):
        """Test for watchdog firing when notification times out.

        .. test_spec:: test_watchdog_firing_for_notification_timeout
            :id: TS_BINARY_WATCHDOG-FIRING-NOTIFICATION-TIMEOUT
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD,
                SWS_PHM_00104,
                SWS_PHM_00106
            :tags: no_test_*

            **Verify that the watchdog actions are triggered when the response time from SM for the recovery notification
            has timed out.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_500ms_wdg_1000ms
                    :end-before: end_machine_500ms_wdg_1000ms

            **Test Design**

                We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

            **Test Case 1**

                **Test Steps**

                0. Start Virtual Watchdog Driver, STM Simulator, PHM, TED, PHM dependencies

                    **Expected Result:**
                    All processes started successfully

                1. Trigger checkpoint leading to stopped Global Supervision.
                The RecoveryNotification is only answered by STM after 2s, causing a Recovery Notification timeout

                    **Expected Result:**

                        - PHM detects Recovery Notification Timeout
                        - PHM fires the watchdog

                2. Cleanup: Kill PHM forcefully, as it is stuck in infinite sleep waiting for reset by watchdog

                    **Expected Result:**

                        - PHM terminated

        """
        # Step 0
        _, process_phmd, _ = restart_stm_phm_and_ted

        # Step 1
        dlt: pytatoo.dlt.DltReader = get_dlt
        helper_stopped_global_supervision_gsv_5(get_ted_facade)

        # Step 1 Verify
        assert wait_for_matches(dlt, ['gsv_5', ' STOPPED'])
        assert wait_for_matches(
            dlt, ['rcn_5', 'Final timeout state reached'])
        assert wait_for_matches(
            dlt, ['RESET for watchdog /dev/watchdog'])
        assert wait_for_matches(
            dlt, ['Timeout for watchdog is set to 0 successfully'])
        assert wait_for_matches(dlt, ['watchdog expired'])

        # Step 2
        process_phmd.stop(force=True)
        remove_shmem_files(get_ssh)

    @pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 0'), ('StmSimulator', '-m 2')], indirect=True)
    @pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=500, wdg_file='/dev/watchdog', wdg_timeout_max=1000).to_param()], indirect=True)
    @pytest.mark.usefixtures('qnx_only','restart_watchdog_driver','restart_ted','get_ted_facade')
    def test_watchdog_firing_for_recovery_not_available(self,restart_stm_phm_and_ted, \
        get_ted_facade, get_dlt, get_ssh):
        """Test for watchdog firing when recovery is not available.

        .. test_spec:: test_watchdog_firing_for_recovery_not_available
            :id: TS_BINARY_WATCHDOG-FIRING-RECOVERY-NOT-AVAILABLE
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD,
                SWS_SAF_WATCHDOG_REACTION_UNAVAILABLE_RECOVERY_HANDLER_00004
            :tags: no_test_*

            **Verify that the watchdog is fired, when the RecoveryAction service is not available when a global supervision moves to STOPPED.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_500ms_wdg_1000ms
                    :end-before: end_machine_500ms_wdg_1000ms

            **Test Design**

                We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

            **Test Case 1**

                **Test Steps**

                0. Start Virtual Watchdog Driver, STM Simulator, PHM, TED, PHM dependencies

                    First test run: Make StmSimulator not offer the RecoveryAction service instance at all (Args: '-m 0')
                    Second test run: Make StmSimulator offer RecoveryAction service instance only for a short time (Args: '-m 2')

                    **Expected Result:**
                    *All processes started successfully*

                1. Ensure StmSimulator has stopped offering the RecoveryAction Service instance

                2. Trigger checkpoint reporting leading to stopped Global Supervision.

                    **Expected Result:**

                        - PHM fires the watchdog

                3. Cleanup: Kill PHM forcefully, as it is stuck in infinite sleep waiting for reset by watchdog

                    **Expected Result:**

                        - PHM terminated
        """
        # Step 0
        _, process_phmd, _ = restart_stm_phm_and_ted

        dlt: pytatoo.dlt.DltReader = get_dlt

        # Step 1
        assert wait_for_matches(dlt, ['StmSimulator stopped offering RecoveryAction'])

        # Step 2
        helper_stopped_global_supervision_gsv_5(get_ted_facade)

        # Step 2 Verify
        assert wait_for_matches(
            dlt, ['RESET for watchdog /dev/watchdog'])

        # Step 3
        process_phmd.stop(force=True)
        remove_shmem_files(get_ssh)


    @pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 0')], indirect=True)
    @pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=500, wdg_file='/dev/watchdog', wdg_timeout_max=1000).to_param()], indirect=True)
    @pytest.mark.usefixtures('qnx_only','restart_watchdog_driver','restart_ted','get_ted_facade','restart_stm_phm_and_ted')
    def test_watchdog_servicing_for_notification_not_timedout(self, get_ted_facade, get_dlt):
        """Test for watchdog servicing when recovery notification is done within configured time.

        .. test_spec:: test_watchdog_servicing_for_notification_not_timedout
            :id: TS_BINARY_WATCHDOG-SERVICING-NOTIFICATION-NOT-TIMEOUT
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD,
                SWS_PHM_00104,
                SWS_PHM_00106,
                SWS_SAF_WATCHDOG_REACTION_UNAVAILABLE_RECOVERY_HANDLER_00004
            :tags: no_test_*

            **Verify that the watchdog actions are not triggered when the response from SM for the recovery notification
            has come in time.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_500ms_wdg_1000ms
                    :end-before: end_machine_500ms_wdg_1000ms

            **Test Design**

                We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

            **Test Case 1**

                **Test Steps**

                0. Start Virtual Watchdog Driver, STM Simulator, PHM, TED, PHM dependencies

                    **Expected Result:**
                    All processes started successfully

                1. Trigger checkpoint leading to stopped Global Supervision.
                The RecoveryNotification is only answered by STM in time, not causing a Recovery Notification timeout

                    **Expected Result:**

                        - PHM receives Recovery Notification response
                        - PHM continues to service the watchdog
                        - PHM does not fire the watchdog

        """
        # Step 0
        # see input fixtures

        # Step 1
        dlt: pytatoo.dlt.DltReader = get_dlt
        helper_stopped_global_supervision_gsv_5(get_ted_facade)

        # Step 1 Verify
        assert wait_for_matches(
            dlt, ['rcn_5', 'Correct response received'])
        assert wait_for_matches(dlt, ['IOCTL WDIOC_KEEPALIVE'])
        time.sleep(3)
        messages = dlt.get_list()
        assert not check_dlt_messages(
            messages, ['Timeout for watchdog is set to 0 successfully'])
        assert not check_dlt_messages(messages, ['watchdog expired'])

    def helper_stopped_global_supervision_stm(self, get_ted_facade):
        """Cause the a Global Supervision of the STM process to go to STOPPED."""
        ted : TedFacade = get_ted_facade
        ted.setup([
            ProcessEvents(asrPath=STM_FAKE_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReportInLoop(CheckpointId=353, times=5, delayInMs=100, instanceSpecifier=STM_PROTOTYPE0_SPECIFIER),
            # alv_stm_prt0_353 in Failed state for 1 second (10 failed cycles, 0.1s ref cycle)
            # alv_stm_prt0_353 in Expired
        ])
        ted.start_flow()


    @pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=500, wdg_file='/dev/watchdog', wdg_timeout_max=1000).to_param()], indirect=True)
    @pytest.mark.parametrize('restart_ted', [TedParams(config_name='stm_fake_process').to_param()], indirect=True)
    @pytest.mark.usefixtures('qnx_only','restart_watchdog_driver','restart_ted','get_ted_facade')
    def test_watchdog_firing_stm_failure(self, restart_phm_and_ted, get_ted_facade, get_dlt, get_ssh):
        """Test for watchdog firing if STM supervision fails.

        .. test_spec:: test_watchdog_firing_stm_failure
            :id: TS_BINARY_WATCHDOG-FIRING-STM-FAILURE
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD,
                SWS_PHM_00105,
                SWS_PHM_00106
            :tags: no_test_*

            **Verify that the watchdog reaction was triggered by PHM daemon, due to supervision failures in State Management
            process.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_500ms_wdg_1000ms
                    :end-before: end_machine_500ms_wdg_1000ms

            **Test Design**

                We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

            **Test Case 1**

                **Test Steps**

                0. Start Virtual Watchdog Driver, PHM, TED, PHM dependencies

                    **Expected Result:**
                    All processes started successfully

                1. Trigger checkpoint leading to a stopped Global Supervision.
                The Global Supervision belongs to a STM process with functional cluster affiliation STATE_MANAGEMENT

                    **Expected Result:**

                        - Global Supervision gsv_stm STOPPED
                        - Dummy Notification set to timeout state
                        - Watchdog is fired only when STOPPED state is reached, watchdog is not fired while in OK, FAILED, or EXPIRED

                2. Cleanup: Kill PHM forcefully, as it is stuck in infinite sleep waiting for reset by watchdog

                    **Expected Result:**

                        - PHM terminated

        """
        # Step 0
        phm_restart_messages, process_phmd, _ = restart_phm_and_ted

        # Step 1
        dlt: pytatoo.dlt.DltReader = get_dlt
        self.helper_stopped_global_supervision_stm(get_ted_facade)
        time.sleep(5)

        # Step 1 Verify
        assert wait_for_matches(
            dlt, ['Global Supervision', 'gsv_stm', 'switched to STOPPED'])
        assert wait_for_matches(
            dlt, ['Notification ( / )', 'Final timeout state reached'])
        assert wait_for_matches(
            dlt, ['RESET for watchdog /dev/watchdog'])
        assert wait_for_matches(
            dlt, ['Timeout for watchdog is set to 0 successfully'])
        assert wait_for_matches(dlt, ['watchdog expired'])

        self.verify_watchdog_expiration_time(phm_restart_messages, dlt.get_list(), 'gsv_stm')

        # Step 2
        process_phmd.stop(force=True)
        remove_shmem_files(get_ssh)


    def helper_valid_global_supervision_stm(self, get_ted_facade):
        """Cause the a Global Supervision of the STM process to stay at OK."""
        ted : TedFacade = get_ted_facade
        ted.setup([
            ProcessEvents(asrPath=STM_FAKE_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            Delay(5),
            # Correct alv_stm_prt0_353
            CheckpointReportInLoop(CheckpointId=353, times=100, delayInMs=95, instanceSpecifier=STM_PROTOTYPE0_SPECIFIER),
            ProcessEvents(asrPath=STM_FAKE_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()


    @pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=500, wdg_file='/dev/watchdog', wdg_timeout_max=1000).to_param()], indirect=True)
    @pytest.mark.parametrize('restart_ted', [TedParams(config_name='stm_fake_process').to_param()], indirect=True)
    @pytest.mark.usefixtures('qnx_only','restart_watchdog_driver','restart_ted','get_ted_facade','restart_phm_and_ted')
    def test_watchdog_servicing_stm_no_failure(self, get_ted_facade, get_dlt ):
        """Test for watchdog servicing if STM supervision does not fail.

        .. test_spec:: test_watchdog_servicing_stm_no_failure
            :id: TS_BINARY_WATCHDOG-SERVICING-STM-NO-FAILURE
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD,
                SWS_PHM_00106
            :tags: no_test_*

            **Verify that the watchdog was not fired by PHM daemon, when the supervisions in State Management
            process are all in OK state.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_500ms_wdg_1000ms
                    :end-before: end_machine_500ms_wdg_1000ms

            **Test Design**

                We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

            **Test Case 1**

                **Test Steps**

                0. Start Virtual Watchdog Driver, PHM, TED, PHM dependencies

                    **Expected Result:**
                    All processes started successfully

                1. Trigger checkpoints leading to a Global Supervision staying in OK state.
                The Global Supervision belongs to a STM process with functional cluster affiliation STATE_MANAGEMENT

                    **Expected Result:**

                        - Global Supervision gsv_stm does not switch to STOPPED
                        - Dummy Notification is never set to timeout state
                        - Watchdog is not fired

        """
        # Step 0
        # see input fixtures

        # Step 1
        dlt: pytatoo.dlt.DltReader = get_dlt
        self.helper_valid_global_supervision_stm(get_ted_facade)
        time.sleep(5)
        messages = dlt.get_list()

        # Step 1 Verify
        # Neither global supervision fails, nor watchdog is triggered
        assert not check_dlt_messages(
            messages, ['Global Supervision', 'gsv_stm', 'switched to STOPPED'])
        assert not check_dlt_messages(
            messages, ['Notification ( / )', 'Final timeout state reached'])
        assert not check_dlt_messages(
            messages, ['Timeout for watchdog is set to 0 successfully'])
        assert not check_dlt_messages(messages, ['watchdog expired'])


    def helper_stopped_global_supervision_exm(self, get_ted_facade):
        """Cause the a Global Supervision of the EXM process to go to STOPPED."""
        ted : TedFacade = get_ted_facade
        ted.setup([
            CheckpointReportInLoop(CheckpointId=350, times=60, delayInMs=150, instanceSpecifier=EXM_PROTOTYPE0_SPECIFIER),
            # NOTE: Tester daemon has some delay in reporting of checkpoint(after 1 or 2 alive failed cycles) for the exm supervisions.
            # alv_exm_prt0_350 in Failed state for 10 second (20 failed cycles, 0.5s ref cycle)
            # alv_exm_prt0_350 Expired
        ])
        ted.start_flow()

    def verify_watchdog_expiration_time(self, phm_restart_messages, messages, global_supervision_name : str):
        """Verify that the watchdog reset occurs only after reaching STOPPED state.

        The watchdog reset does not occur while global supervision is in OK, FAILED or EXPIRED state.

        :param messages: The dlt log messages
        :param global_supervision_name: The name of the global supervision to check for state transitions
        """
        found, wdg_fire_timestamp = check_dlt_messages_timestamps(messages, ['Timeout for watchdog is set to 0 successfully'])
        assert found
        assert len(wdg_fire_timestamp) == 1

        found, gsv_ok_timestamp = check_dlt_messages_timestamps(phm_restart_messages, ['Global Supervision', global_supervision_name, 'switched to OK'])
        if found:
            assert found
            assert len(gsv_ok_timestamp) == 1
        else:
            found, gsv_ok_timestamp = check_dlt_messages_timestamps(messages, ['Global Supervision', global_supervision_name, 'switched to OK'])
            assert found
            assert len(gsv_ok_timestamp) == 1

        found, gsv_failed_timestamp = check_dlt_messages_timestamps(phm_restart_messages, ['Global Supervision', global_supervision_name, 'switched to FAILED'])
        if found:
            assert found
            assert len(gsv_ok_timestamp) == 1
        else:
            found, gsv_failed_timestamp = check_dlt_messages_timestamps(messages, ['Global Supervision', global_supervision_name, 'switched to FAILED'])
            assert found
            assert len(gsv_ok_timestamp) == 1

        found, gsv_expired_timestamp = check_dlt_messages_timestamps(messages, ['Global Supervision', global_supervision_name, 'switched to EXPIRED'])
        assert found
        assert len(gsv_expired_timestamp) == 1

        found, gsv_stopped_timestamp = check_dlt_messages_timestamps(messages, ['Global Supervision', global_supervision_name, 'switched to STOPPED'])
        assert found
        assert len(gsv_stopped_timestamp) == 1

        # Verify that watchdog is only fired after moving to STOPPED, but not while in OK, FAILED or EXPIRED state
        assert gsv_ok_timestamp[0] < gsv_failed_timestamp[0]
        assert gsv_failed_timestamp[0] < gsv_expired_timestamp[0]
        assert gsv_expired_timestamp[0] < gsv_stopped_timestamp[0]
        assert gsv_stopped_timestamp[0] <= wdg_fire_timestamp[0]


    @pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=500, wdg_file='/dev/watchdog', wdg_timeout_max=1000).to_param()], indirect=True)
    @pytest.mark.parametrize('restart_ted', [TedParams(config_name='exm_fake_process').to_param()], indirect=True)
    @pytest.mark.usefixtures('qnx_only','restart_watchdog_driver','restart_ted','get_ted_facade')
    def test_watchdog_firing_exm_failure(self, restart_phm_and_ted, get_ted_facade, get_dlt, get_ssh):
        """Test for watchdog firing if EXM supervision fails.

        .. test_spec:: test_watchdog_firing_exm_failure
            :id: TS_BINARY_WATCHDOG-FIRING-EXM-FAILURE
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD,
                SWS_PHM_00105,
                SWS_PHM_00106
            :tags: no_test_*

            **Verify that the watchdog reaction was triggered by PHM daemon, due to supervision failures in Execution
            Management process.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_500ms_wdg_1000ms
                    :end-before: end_machine_500ms_wdg_1000ms

            **Test Design**

                We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

            **Test Case 1**

                **Test Steps**

                0. Start Virtual Watchdog Driver, PHM, TED, PHM dependencies

                    **Expected Result:**
                    *All processes started successfully*

                1. Trigger checkpoint leading to a stopped Global Supervision.
                The Global Supervision belongs to a EXM process with functional cluster affiliation EXECUTION_MANAGEMENT

                    **Expected Result:**

                        - Global Supervision gsv_exm STOPPED
                        - Dummy Notification set to timeout state
                        - Watchdog is fired only when STOPPED state is reached, watchdog is not fired while in OK, FAILED, or EXPIRED

                2. Cleanup: Kill PHM forcefully, as it is stuck in infinite sleep waiting for reset by watchdog

                    **Expected Result:**

                        - PHM terminated

        """
        # Step 0
        phm_restart_messages, process_phmd, _ = restart_phm_and_ted

        # Step 1
        dlt: pytatoo.dlt.DltReader = get_dlt
        self.helper_stopped_global_supervision_exm(get_ted_facade)

        # Step 1 Verify
        assert wait_for_matches(
            dlt, ['Global Supervision', 'gsv_exm', 'switched to STOPPED'])
        assert wait_for_matches(
            dlt, ['Notification ( / )', 'Final timeout state reached'])
        assert wait_for_matches(
            dlt, ['RESET for watchdog /dev/watchdog'])
        assert wait_for_matches(
            dlt, ['Timeout for watchdog is set to 0 successfully'])
        assert wait_for_matches(dlt, ['watchdog expired'])

        self.verify_watchdog_expiration_time(phm_restart_messages, dlt.get_list(), 'gsv_exm')

        # Step 2
        process_phmd.stop(force=True)
        remove_shmem_files(get_ssh)


    def helper_valid_global_supervision_exm(self, get_ted_facade):
        """Cause the a Global Supervision of the EXM process to stay in OK."""
        ted : TedFacade = get_ted_facade
        ted.setup([
            Delay(5),
            # Correct alv_exm_prt0_350
            # alv_exm_prt0_350 configuration (20 failed cycles, 0.5s ref cycle)
            CheckpointReportInLoop(CheckpointId=350, times=100, delayInMs=495, instanceSpecifier=EXM_PROTOTYPE0_SPECIFIER),
        ])
        ted.start_flow()


    @pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=500, wdg_file='/dev/watchdog', wdg_timeout_max=1000).to_param()], indirect=True)
    @pytest.mark.parametrize('restart_ted', [TedParams(config_name='exm_fake_process').to_param()], indirect=True)
    @pytest.mark.usefixtures('qnx_only','restart_watchdog_driver','restart_ted','restart_phm_and_ted')
    def test_watchdog_servicing_exm_no_failure(self, get_ted_facade, get_dlt):
        """Test for watchdog servicing if EXM supervision does not fail.

        .. test_spec:: test_watchdog_servicing_exm_no_failure
            :id: TS_BINARY_WATCHDOG-SERVICING-EXM-NO-FAILURE
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD,
                SWS_PHM_00106
            :tags: no_test_*

            **Verify that the watchdog was not fired by PHM daemon, when the supervisions in Execution Management
            process are all in OK state.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_500ms_wdg_1000ms
                    :end-before: end_machine_500ms_wdg_1000ms

            **Test Design**

                We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

            **Test Case 1**

                **Test Steps**

                0. Start Virtual Watchdog Driver, PHM, TED, PHM dependencies

                    **Expected Result:**
                    All processes started successfully

                1. Trigger checkpoints leading to a Global Supervision staying in OK state.
                The Global Supervision belongs to a EXM process with functional cluster affiliation EXECUTION_MANAGEMENT

                    **Expected Result:**

                        - Global Supervision gsv_exm does not switch to STOPPED
                        - Dummy Notification is never set to timeout state
                        - Watchdog is not fired

        """
        # Step 0
        # see input fixtures

        # Step 1
        dlt: pytatoo.dlt.DltReader = get_dlt
        self.helper_valid_global_supervision_exm(get_ted_facade)

        # Step 1 Verify
        # Neither global supervision fails, nor watchdog is triggered
        assert not wait_for_matches(
            dlt, ['Global Supervision', 'gsv_exm', 'switched to STOPPED'], timeout_seconds=2)
        assert not wait_for_matches(
            dlt, ['Notification ( / )', 'Final timeout state reached'], timeout_seconds=1)
        assert not wait_for_matches(
            dlt, ['Timeout for watchdog is set to 0 successfully'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['watchdog expired'], timeout_seconds=1)

    def helper_get_time(self, dlt : pytatoo.dlt.DltReader, find_match: str) -> str:
        """Helper to get time from dlt message."""
        messages = dlt.get_list()
        find_time = ''
        for message in messages:
            payload = message.payload.get_payload_as_string()
            if find_match in payload:
                find_time = payload

        # Slice string to remove last 2 characters ( ms) from string and keep only the timeout value
        return int(find_time.split()[-2])

    @pytest.mark.usefixtures('qnx_only','start_phmd_required_processes','restart_watchdog_driver','restart_ted','get_ted_facade')
    def test_watchdog_remaining_time(self, get_ssh, get_dlt):
        """Test for remaining time of watchdog timeout.

        .. test_spec:: test_watchdog_remaining_time
            :id: TS_BINARY_WATCHDOG-REMAININGTIME
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD,
                SWS_SAF_PHM_LOGS_WATCHDOG_REMAINING_TIME_QNX_00021,
                SWS_SAF_WATCHDOG_DEVICE_TIMEOUT_00005
            :tags: no_test_*

            **Verify that a watchdog is enabled before starting the phm then simulate and validate the remaining time out.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_500ms_wdg_1000ms_magicclose
                    :end-before: end_machine_500ms_wdg_1000ms_magicclose

            **Test Design**

                We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

            **Test Case 1**

                **Test Steps**

                0. Start Virtual Watchdog Driver and PHM dependencies

                    **Expected Result:**
                    Virtual Watchdog Driver started and PHM dependencies started

                1. Enable Watchdog device

                    **Expected Result:**
                    Watchdog device was enabled successfully

                2. Start PHM with configured watchdog

                    **Expected Result:**

                        - Watchdog device was already enabled
                        - PHM got configured timeout from watchdog device.
                        - PHM got remaining time from watchdog device.
                        - Received remaining time is roughly equivalent to: Initial Watchdog timeout - (Timestamp of GETTIMELEFT operation - Timestamp of watchdog enablement)
                        - PHM set timeout for watchdog device.

        """
        # Step 0
        dlt: pytatoo.dlt.DltReader = get_dlt
        ssh: SshClient = get_ssh
        logger = logging.getLogger()

        # Step 1
        watchdog_device = '/dev/watchdog'
        watchdog_enable(ssh, watchdog_device)

        # Step 1 Verify
        assert wait_for_matches(
            dlt, ['User application opens', '/dev/watchdog'])
        assert wait_for_matches(dlt, ['watchdog', 'enabled successfully'])
        _, timestamp_wdg_enabled = check_dlt_messages_timestamps(dlt.get_list(), ['watchdog', 'enabled successfully'])

        # Step 2
        process_config_phmd = self.get_phm_process_config(config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_500ms_wdg_1000ms_magicclose')
        process_phmd = Process(ssh, process_config_phmd)
        assert process_phmd.restart()

        # Step 2 Verify
        assert wait_for_matches(dlt, ['watchdog', 'already enabled'])
        assert wait_for_matches(dlt, ['IOCTL WDIOC_GETTIMELEFT'])

        assert wait_for_matches(dlt, ['Current watchdog ( /dev/watchdog ) timeout is'])
        assert wait_for_matches(dlt, ['Remaining time for watchdog ( /dev/watchdog ) is'])
        assert wait_for_matches(dlt, ['Watchdog ( /dev/watchdog ) is configured with timeout = 1000 ms'])

        initial_wdg_timeout = self.helper_get_time(dlt, 'Current watchdog ( /dev/watchdog ) timeout is')
        actual_remaining_time_in_ms =  self.helper_get_time(dlt, 'Remaining time for watchdog ( /dev/watchdog ) is')
        _, timestamp_phm_get_time_left = check_dlt_messages_timestamps(dlt.get_list(), ['IOCTL WDIOC_GETTIMELEFT'])

        logger.info('The configured timeout in [ms] = %s', initial_wdg_timeout)
        logger.info('The remaining time in [ms] = %s', actual_remaining_time_in_ms)

        time_since_enabling_watchdog_in_ms = int ( (timestamp_phm_get_time_left[0]*1000) - (timestamp_wdg_enabled[0]*1000))
        expected_remaining_time_in_ms = initial_wdg_timeout - time_since_enabling_watchdog_in_ms
        tolerance_in_ms = 500 # Allow for 500ms tolerance, since we cannot get the timing exact in the test
        assert ((expected_remaining_time_in_ms - tolerance_in_ms) < actual_remaining_time_in_ms < (expected_remaining_time_in_ms + tolerance_in_ms))

        process_phmd.stop()

    @pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=500, wdg_file='/dev/watchdog', wdg_timeout_max=1000, exit_code=1).to_param()], indirect=True)
    @pytest.mark.parametrize(('error_source', 'error_keyword'),\
        [(ProcessErrorCode.GENERAL_ERROR, 'unspecified'),\
        (ProcessErrorCode.COMMUNICATION_ERROR, 'Communication'),\
        (ProcessErrorCode.POSIX_OVERFLOW_ERROR, 'PosixProcesses'),\
        (ProcessErrorCode.NO_OS_INTERACTION_ERROR, 'posix APIs'),\
        (ProcessErrorCode.NO_STATE_MANAGEMENT_ERROR, 'STM daemon'),\
        (ProcessErrorCode.NO_EXM_CONFIGURATION_ERROR, 'EXM configuration')])
    @pytest.mark.usefixtures('qnx_only','restart_watchdog_driver','restart_ted','get_ted_facade')
    def test_watchdog_fire_when_error_reading_processstates(self, restart_phm_and_ted, get_ted_facade, get_dlt, \
                                                            get_ssh, error_source, error_keyword):
        """Test for watchdog firing if EXM proces-state-client is not accessible.

        .. test_spec:: test_watchdog_fire_when_error_reading_processstates
            :id: TS_BINARY_WATCHDOG-FIRE-WHEN-ERROR-READING-PROCESS-STATES
            :status: accepted
            :tests:
                SWS_SAF_PHM_DAEMON_EXM_PROCESS_STATE_ERROR_00037,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify that phm daemon fires the watchdog in case an error is returned when reading process states via ProcessStateClient**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_500ms_wdg_1000ms
                    :end-before: end_machine_500ms_wdg_1000ms

            **Test Design**

                We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

            **Test Case**

                **Test Steps**

                0. Start Virtual Watchdog Driver, phm and ted

                    **Expected Result:**

                        - Processes started successfully
                        - PHM is servicing the configured watchdog

                1. Failure Injection: Return an error to Phm when invoking ProcessStateClient::GetNextChangedPosixProcess()

                    **Expected Result:**

                        - PHM fires the watchdog
        """
        # Step 0
        _, process_phmd, _ = restart_phm_and_ted

        dlt: pytatoo.dlt.DltReader = get_dlt
        assert wait_for_matches(
            dlt, ['/dev/watchdog', 'IOCTL WDIOC_KEEPALIVE'])

        # Step 1
        ted : TedFacade = get_ted_facade
        ted.setup([
            ProcessError(errorSource=ProcessErrorSource.PROCESS_STATE_CLIENT_GET_POSIX_PROCESS, errorCode=error_source),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, ['Process State Reader failed with error', error_keyword])
        assert wait_for_matches(
            dlt, ['RESET for watchdog /dev/watchdog'])
        assert wait_for_matches(
            dlt, ['Timeout for watchdog is set to 0 successfully'])
        assert wait_for_matches(dlt, ['watchdog expired'])

        # Force phm daemon shutdown after watchdog fired
        process_phmd.stop(force=True)
        remove_shmem_files(get_ssh)

    @pytest.mark.parametrize('restart_watchdog_driver', [[('WDG', '1'), ('WDG', '2')]], indirect=True)
    @pytest.mark.usefixtures('qnx_only','start_phmd_required_processes','restart_watchdog_driver','restart_ted','get_ted_facade')
    def test_watchdog_fire_two_watchdogs(self, get_ted_facade, get_dlt, get_ssh):
        """Test for firing of two watchdogs.

        .. test_spec:: test_watchdog_fire_two_watchdogs
            :id: TS_BINARY_WATCHDOG-FIRE-TWO_WATCHDOGS
            :status: accepted
            :tests:
                SWS_SAF_PHM_SUPPORT_TIMEOUT_WATCHDOG_00011,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify that phm daemon fires all configured watchdogs in case of an critical error**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_1000ms_wdg_2000ms_wdg_2000ms_single_deactivate
                    :end-before: end_machine_1000ms_wdg_2000ms_wdg_2000ms_single_deactivate

            **Test Design**

                We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

            **Test Case**

                **Test Steps**

                0. Start Virtual Watchdog Driver, phm required processes and ted

                    **Expected Result:**
                        - Processes started successfully

                1. Start rb-phm, configured with multiple watchdogs

                    **Expected Result:**
                        - PHM started successfully

                2. Inject critical error (ProcessStateClient queue overflow)

                    **Expected Result:**
                        - PHM fires both configured watchdogs
        """
        # Step 0
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Step 1
        process_config_phmd = self.get_phm_process_config(config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_1000ms_wdg_2000ms_wdg_2000ms_single_deactivate')
        process_phmd = Process(get_ssh, process_config_phmd)
        assert process_phmd.restart()

        # Step 2
        ted : TedFacade = get_ted_facade
        ted.setup([
            ProcessError(errorSource=ProcessErrorSource.PROCESS_STATE_CLIENT_GET_POSIX_PROCESS, errorCode=ProcessErrorCode.POSIX_OVERFLOW_ERROR),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        # Step 3
        assert wait_for_matches(
            dlt, ['RESET for watchdog /dev/watchdog1'])
        assert wait_for_matches(
            dlt, ['RESET for watchdog /dev/watchdog2'])

        # close
        process_phmd.stop(force=True)
        remove_shmem_files(get_ssh)

