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
"""
# Reuse existing test cases for recovery notification
import sys
import os
curDir = os.path.dirname(os.path.realpath(__file__))
parent = os.path.dirname(curDir)
sys.path.append(parent)

from tools.process_handler.process_handler import Process, terminate_process, restart_process, watchdog_enable  # pylint: disable=import-error
from tools.tester_daemon_com.ted_com_phm_plugin import TedComPhmPlugin  # pylint: disable=import-error
from tools.tester_daemon_com.ted_com import TedCom  # pylint: disable=import-error
from tools.checkpoint_generator.flow_generator import FlowGenerator, CheckpointPartFlow  # pylint: disable=import-error
from tools.check_dlt.check_dlt import check_dlt_messages, wait_for_matches  # pylint: disable=import-error
from RecoveryNotification.test_recovery_notification import helper_stopped_global_supervision
import time
import pytatoo
import logging
import pytest
from conftest import PhmParams

def get_phm_process(cycle_time_ms = None, wdg_file = None, wdg_timeout_max = None, config = None):
    """
    Helper to build the phm process struct.

    Args:
    cycle_time_ms: The phmd cycle time in ms
    wdg_file: The device file path of the watchdog device
    wdg_timeout_max: The maximum watchdog timeout in ms
    config: A complete configuration path. If provided, this takes precedence over other values
    """
    params = PhmParams(cycle_time=cycle_time_ms, wdg_file=wdg_file, wdg_timeout_max=wdg_timeout_max, config=config)

    phmd = Process()
    phmd.identifier = params.exec
    phmd.bin_folder = "/opt/vrte/saf-aap-platform-health-management/bin/"
    phmd.bin_name = params.exec
    phmd.env_variables = params.env
    return phmd


@pytest.fixture(name="qnx_only")
def fixture_qnx_only(get_os_info):
    """
    Fixture: Enables test only for QNX, disables test for Linux
    """
    if get_os_info.name != "QNX":
        pytest.skip(
            "Virtual watchdog currently only supported for QNX. Skipping test for Linux")

def test_watchdog_no_watchdog_configured(qnx_only, start_phmd_required_processes, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_watchdog_no_watchdog_configured
        :id: TS_BINARY_WATCHDOG-NOT-CONFIGURED
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD,
            SWS_SAF_PHM_CONFIGURATION_SPECIFY_USED_WATCHDOGS_00009,
            SWS_SAF_SUPPORT_NO_WATCHDOG_00010

        **Verify that when phm is started without a watchdog configured, there is not error but 
        watchdog is not enabled.**

        **Test Design**

            We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

        **Test Case 1**

            **Test Steps**

            0. *Start Virtual Watchdog Driver and PHM dependencies*

                **Expected Result:**
                *Virtual Watchdog Driver and PHM dependencies started*

            1. *Start PHM without a watchdog configuration*

                **Expected Result:**

                    - PHM initialization succeeds
                    - Warning is logged that no watchdog is configured
                    - No watchdog is enabled
    """
    # Step 0
    assert start_phmd_required_processes is True
    dlt: pytatoo.dlt.DltReader = get_dlt

    # Step 1
    phmd = get_phm_process()
    restart_process(get_ssh, phmd, get_os_info)

    # Step 1 Verify
    assert wait_for_matches(dlt, ["Configured watchdogs:", "0"]) is True

    assert check_dlt_messages(
        dlt.get_list(), ["watchdog", "enabled successfully"]) is False

    terminate_process(get_ssh, phmd, get_os_info)


def test_watchdog_servicing_single_watchdog(qnx_only, restart_watchdog_driver, start_phmd_required_processes, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_watchdog_servicing_single_watchdog
        :id: TS_BINARY_SINGLE-WATCHDOG
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD,
            SWS_SAF_PHM_CONFIGURATION_SPECIFY_USED_WATCHDOGS_00009,
            SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_MAGIC_CLOSE_00015,
            SWS_SAF_WATCHDOG_DEVICE_TIMEOUT_00005

        **Verify that a configured watchdog with active magic close feature is enabled and serviced when phm is started 
        and disabled when phm is cleanly terminated.**


        **Test Design**

            We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

        **Test Case 1**

            **Test Steps**

            0. *Start Virtual Watchdog Driver and PHM dependencies*

                **Expected Result:**
                *Virtual Watchdog Driver and PHM dependencies started*

            1. *Start PHM with configured watchdog and wait a few seconds for watchdog servicing*

                **Expected Result:**

                    - Watchdog device was enabled successfully
                    - Watchdog device timeout was set by PHM
                    - Watchdog device was serviced by PHM

            2. *Terminate the PHM cleanly by sending SIGTERM signal*

                **Expected Result:**

                    - PHM Daemon terminates successfully
                    - Watchdog device was successfully disabled by PHM

    """
    # Step 0
    assert restart_watchdog_driver is True
    assert start_phmd_required_processes is True
    dlt: pytatoo.dlt.DltReader = get_dlt

    # Step 1
    phmd = get_phm_process(config="/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_500ms_wdg_1000ms_magicclose")
    restart_process(get_ssh, phmd, get_os_info)
    # Step 1 Verify
    assert wait_for_matches(
        dlt, ["User application opens", "/dev/watchdog"]) is True
    assert wait_for_matches(dlt, ["watchdog", "enabled successfully"]) is True
    assert wait_for_matches(dlt, ["IOCTL WDIOS_ENABLECARD"]) is True
    assert wait_for_matches(dlt, ["IOCTL WDIOC_GETTIMEOUT"]) is True
    assert wait_for_matches(dlt, ["IOCTL WDIOC_SETTIMEOUT"]) is True
    assert wait_for_matches(dlt, ["IOCTL WDIOC_KEEPALIVE"]) is True

    assert wait_for_matches(dlt, ["Current watchdog (/dev/watchdog) timeout is"]) is True
    assert wait_for_matches(dlt, ["Remaining time for watchdog (/dev/watchdog) is"]) is True
    assert wait_for_matches(dlt, ["Watchdog (/dev/watchdog) is configured with timeout = 1000ms"]) is True

    # Step 2
    terminate_process(get_ssh, phmd, get_os_info)

    # Step 2 Verify
    assert wait_for_matches(dlt, ["IOCTL WDIOS_DISABLECARD"]) is True
    assert wait_for_matches(
        dlt, ["Disable watchdog as magic char 'V' is read"]) is True
    assert wait_for_matches(
        dlt, ["watchdog", "successfully", "disabled"]) is True

@pytest.mark.parametrize('restart_watchdog_driver', [[("WDG", "1"), ("WDG", "2")]], indirect=True)
def test_watchdog_servicing_multiple_watchdogs(qnx_only, restart_watchdog_driver, start_phmd_required_processes, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_watchdog_servicing_multiple_watchdogs
        :id: TS_BINARY_MULTIPLE-WATCHDOGS
        :status: accepted
        :tests:
            SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016,
            SB_EXE_RB-PHMD,
            SWS_SAF_PHM_CONFIGURATION_SPECIFY_USED_WATCHDOGS_00009

        **Verify that 2 configured watchdogs are enabled and serviced when phm is started 
        and are disabled when phm is cleanly terminated.**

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
                    - Both Watchdog devices timeout was set by PHM
                    - Both Watchdog devices were serviced by PHM

            2. *Terminate the PHM cleanly by sending SIGTERM signal*

                **Expected Result:**

                    - PHM Daemon terminates successfully
                    - Both Watchdog devices were successfully disabled by PHM

    """
    # Step 0
    assert restart_watchdog_driver is True
    assert start_phmd_required_processes is True
    dlt: pytatoo.dlt.DltReader = get_dlt

    # Step 1
    phmd = get_phm_process(config="/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_1000ms_wdg_2000ms_wdg_2000ms")
    restart_process(get_ssh, phmd, get_os_info)

    # Step 1 Verify
    assert wait_for_matches(
        dlt, ["/dev/watchdog1", "User application opens", "/dev/watchdog1"]) is True
    assert wait_for_matches(
        dlt, ["/dev/watchdog1", "watchdog", "enabled successfully"]) is True
    assert wait_for_matches(
        dlt, ["/dev/watchdog1", "IOCTL WDIOS_ENABLECARD"]) is True
    assert wait_for_matches(
        dlt, ["/dev/watchdog1", "IOCTL WDIOC_GETTIMEOUT"]) is True
    assert wait_for_matches(
        dlt, ["/dev/watchdog1", "IOCTL WDIOC_SETTIMEOUT"]) is True
    assert wait_for_matches(
        dlt, ["/dev/watchdog1", "IOCTL WDIOC_KEEPALIVE"]) is True
    assert wait_for_matches(
        dlt, ["/dev/watchdog2", "User application opens", "/dev/watchdog2"]) is True
    assert wait_for_matches(
        dlt, ["/dev/watchdog2", "watchdog", "enabled successfully"]) is True
    assert wait_for_matches(
        dlt, ["/dev/watchdog2", "IOCTL WDIOS_ENABLECARD"]) is True
    assert wait_for_matches(
        dlt, ["/dev/watchdog2", "IOCTL WDIOC_GETTIMEOUT"]) is True
    assert wait_for_matches(
        dlt, ["/dev/watchdog2", "IOCTL WDIOC_SETTIMEOUT"]) is True
    assert wait_for_matches(
        dlt, ["/dev/watchdog2", "IOCTL WDIOC_KEEPALIVE"]) is True

    assert wait_for_matches(dlt, ["Current watchdog (/dev/watchdog1) timeout is"]) is True
    assert wait_for_matches(dlt, ["Remaining time for watchdog (/dev/watchdog1) is"]) is True
    assert wait_for_matches(dlt, ["Watchdog (/dev/watchdog1) is configured with timeout = 2000ms"]) is True
    assert wait_for_matches(dlt, ["Current watchdog (/dev/watchdog2) timeout is"]) is True
    assert wait_for_matches(dlt, ["Remaining time for watchdog (/dev/watchdog2) is"]) is True
    assert wait_for_matches(dlt, ["Watchdog (/dev/watchdog2) is configured with timeout = 2000ms"]) is True

    # Step 2
    terminate_process(get_ssh, phmd, get_os_info)
    # Step 2 Verify
    assert wait_for_matches(
        dlt, ["/dev/watchdog1", "IOCTL WDIOS_DISABLECARD"]) is True
    assert wait_for_matches(
        dlt, ["/dev/watchdog1", "watchdog", "successfully", "disabled"]) is True
    assert wait_for_matches(
        dlt, ["/dev/watchdog2", "IOCTL WDIOS_DISABLECARD"]) is True
    assert wait_for_matches(
        dlt, ["/dev/watchdog2", "watchdog", "successfully", "disabled"]) is True

def test_watchdog_expiration_when_phm_killed(qnx_only, restart_watchdog_driver, start_phmd_required_processes, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_watchdog_expiration_when_phm_killed
        :id: TS_BINARY_WATCHDOG-EXPIRATION-PHM-KILLED
        :status: accepted
        :tests:
            SWS_SAF_PHM_SUPPORT_TIMEOUT_WATCHDOG_00011,
            SB_EXE_RB-PHMD,
            SWS_SAF_PHM_DAEMON_DOES_NOT_CALL_WATCHDOG_DISABLE_WHEN_KILLED_00006

        **Verify that a configured watchdog is enabled when phm is started and is still enabled when phm is terminated 
        with SIGKILL.**

        **Test Design**

            We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

        **Test Case 1**

            **Test Steps**

            0. *Start Virtual Watchdog Driver and PHM dependencies*

                **Expected Result:**
                *Virtual Watchdog Driver and PHM dependencies started*

            1. *Start PHM with one configured watchdog*

                **Expected Result:**

                    - PHM initialization succeeds
                    - Watchdog is enabled

            2. *Kill PHM with SIGKILL*

                **Expected Result:**

                    - Watchdog is not disabled and will expire
    """
   # Step 0
    assert restart_watchdog_driver is True
    assert start_phmd_required_processes is True
    dlt: pytatoo.dlt.DltReader = get_dlt

    # Step 1
    phmd = get_phm_process(cycle_time_ms=500, wdg_file="/dev/watchdog", wdg_timeout_max=1000)
    restart_process(get_ssh, phmd, get_os_info)
    # Step 1 Verify
    assert wait_for_matches(dlt, ["watchdog", "enabled successfully"]) is True

    # Step 2
    phmd.force_shutdown = True
    terminate_process(get_ssh, phmd, get_os_info)
    time.sleep(5)

    # Step 2 Verify
    messages = dlt.get_list()
    assert check_dlt_messages(
        messages, ["watchdog", "successfully", "disabled"]) is False
    assert check_dlt_messages(messages, ["watchdog expired"]) is True

def test_watchdog_firing_for_notification_timeout_autodoc():

    #this dummy test case is a workaround to get the test spec of the below test case due to the autodoc issue currently
    assert True

    """
    .. test_spec:: test_watchdog_firing_for_notification_timeout
        :id: TS_BINARY_WATCHDOG-FIRING-NOTIFICATION-TIMEOUT
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD,
            SWS_PHM_00104

        **Verify that the watchdog actions are triggered when the response time from SM for the recovery notification 
        has timed out.**

        **Test Design**

            We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

        **Test Case 1**

            **Test Steps**

            0. *Start Virtual Watchdog Driver, STM Simulator, PHM, TED, PHM dependencies*

                **Expected Result:**
                *All processes started successfully*

            1. *Trigger checkpoint leading to stopped Global Supervision.
            The RecoveryNotification is only answered by STM after 2s, causing a Recovery Notification timeout*

                **Expected Result:**

                    - PHM detects Recovery Notification Timeout
                    - PHM fires the watchdog

            2. *Cleanup: Kill PHM forcefully, as it is stuck in infinite sleep waiting for reset by watchdog*

                **Expected Result:**

                    - PHM terminated
    """

@pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 2000')], indirect=True)
@pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=500, wdg_file="/dev/watchdog", wdg_timeout_max=1000).to_param()], indirect=True)
def test_watchdog_firing_for_notification_timeout(qnx_only, restart_watchdog_driver,restart_stm_phm_and_ted, get_ted_plugin, get_dlt, get_ssh, get_os_info):

    # test spec for this testcase is above as autodoc is not recognizing the test specs which have > 1 paramterize calls
    # Step 0
    assert restart_stm_phm_and_ted is True
    assert restart_watchdog_driver is True

    # Step 1
    dlt: pytatoo.dlt.DltReader = get_dlt
    helper_stopped_global_supervision(get_ted_plugin)

    # Step 1 Verify
    assert wait_for_matches(
        dlt, ["recovery_notification_32_0", "Final timeout state reached"]) is True
    assert wait_for_matches(
        dlt, ["Timeout for watchdog is set to 0 successfully"]) is True
    assert wait_for_matches(dlt, ["watchdog expired"]) is True

    # Step 2
    phmd = get_phm_process()
    phmd.force_shutdown = True
    terminate_process(get_ssh, phmd, get_os_info)

def test_watchdog_servicing_for_notification_not_timedout_autodoc():
    """
    .. test_spec:: test_watchdog_servicing_for_notification_not_timedout
        :id: TS_BINARY_WATCHDOG-SERVICING-NOTIFICATION-NOT-TIMEOUT
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD,
            SWS_PHM_00104

        **Verify that the watchdog actions are not triggered when the response from SM for the recovery notification 
        has come in time.**

        **Test Design**

            We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

        **Test Case 1**

            **Test Steps**

            0. *Start Virtual Watchdog Driver, STM Simulator, PHM, TED, PHM dependencies*

                **Expected Result:**
                *All processes started successfully*

            1. *Trigger checkpoint leading to stopped Global Supervision.
            The RecoveryNotification is only answered by STM in time, not causing a Recovery Notification timeout*

                **Expected Result:**

                    - PHM receives Recovery Notification response
                    - PHM continues to service the watchdog
                    - PHM does not fire the watchdog
    """

    #this dummy test case is a workaround to get the test spec of the below test case due to the autodoc issue currently
    assert True

@pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 0')], indirect=True)
@pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=500, wdg_file="/dev/watchdog", wdg_timeout_max=1000).to_param()], indirect=True)
def test_watchdog_servicing_for_notification_not_timedout(qnx_only, restart_watchdog_driver,restart_stm_phm_and_ted, get_ted_plugin, get_dlt, get_ssh, get_os_info):
    # test spec for this testcase is above as autodoc is not recognizing the test specs which have > 1 paramterize calls
    # Step 0
    assert restart_stm_phm_and_ted is True
    assert restart_watchdog_driver is True

    # Step 1
    dlt: pytatoo.dlt.DltReader = get_dlt
    helper_stopped_global_supervision(get_ted_plugin)

    # Step 1 Verify
    assert wait_for_matches(
        dlt, ["recovery_notification_32_0", "Correct response received"]) is True
    assert wait_for_matches(dlt, ["IOCTL WDIOC_KEEPALIVE"]) is True
    time.sleep(3)
    messages = dlt.get_list()
    assert check_dlt_messages(
        messages, ["Timeout for watchdog is set to 0 successfully"]) is False
    assert check_dlt_messages(messages, ["watchdog expired"]) is False


def helper_stopped_global_supervision_stm(get_ted_plugin):
    """
    Cause the a Global Supervision of the STM process to go to STOPPED
    """
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin
    part_flow = []
    # Reporting of second checkpoint is missing -> global supervision will fail
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=14, DelayInMs=0))
    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

def test_watchdog_firing_stm_failure_autodoc():
    """
    .. test_spec:: test_watchdog_firing_stm_failure
        :id: TS_BINARY_WATCHDOG-FIRING-STM-FAILURE
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD,
            SWS_PHM_00105

        **Verify that the watchdog reaction was triggered by PHM daemon, due to supervision failures in State Management 
        process.**

        **Test Design**

            We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

        **Test Case 1**

            **Test Steps**

            0. *Start Virtual Watchdog Driver, PHM, TED, PHM dependencies*

                **Expected Result:**
                *All processes started successfully*

            1. *Trigger checkpoint leading to a stopped Global Supervision.
            The Global Supervision belongs to a STM process with functional cluster affiliation STATE_MANAGEMENT*

                **Expected Result:**

                    - Global Supervision gsv_stm_fake STOPPED
                    - Dummy Notification set to timeout state
                    - Watchdog is fired

            2. *Cleanup: Kill PHM forcefully, as it is stuck in infinite sleep waiting for reset by watchdog*

                **Expected Result:**

                    - PHM terminated
    """
    #this dummy test case is a workaround to get the test spec of the below test case due to the autodoc issue currently
    assert True

@pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=500, wdg_file="/dev/watchdog", wdg_timeout_max=1000).to_param()], indirect=True)
@pytest.mark.parametrize('restart_ted', [("stm_fake_process")], indirect=True)
def test_watchdog_firing_stm_failure(qnx_only, restart_watchdog_driver, restart_phm_and_ted, get_ted_plugin, get_dlt, get_ssh, get_os_info):
    # test spec for this testcase is above as autodoc is not recognizing the test specs which have > 1 paramterize calls
    # Step 0
    assert restart_phm_and_ted[0] is True
    assert restart_watchdog_driver is True

    # Step 1
    dlt: pytatoo.dlt.DltReader = get_dlt
    helper_stopped_global_supervision_stm(get_ted_plugin)

    # Step 1 Verify
    assert wait_for_matches(
        dlt, ["Global Supervision", "gsv_stm_fake", "switched to STOPPED"]) is True
    assert wait_for_matches(
        dlt, ["Notification ( / )", "Final timeout state reached"]) is True
    assert wait_for_matches(
        dlt, ["Timeout for watchdog is set to 0 successfully"]) is True
    assert wait_for_matches(dlt, ["watchdog expired"]) is True

    # Step 2
    phmd = get_phm_process()
    phmd.force_shutdown = True
    terminate_process(get_ssh, phmd, get_os_info)


def helper_valid_global_supervision_stm(get_ted_plugin):
    """
    Cause the a Global Supervision of the STM process to stay at OK
    """
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin
    part_flow = []

    # Deadline supervision only requires transition 14->13
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=14, DelayInMs=0))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=13, DelayInMs=20))
    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

def test_watchdog_servicing_stm_no_failure_autodoc():
    """
    .. test_spec:: test_watchdog_servicing_stm_no_failure
        :id: TS_BINARY_WATCHDOG-SERVICING-STM-NO-FAILURE
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD,
            SWS_PHM_00106

        **Verify that the watchdog was not fired by PHM daemon, when the supervisions in State Management 
        process are all in OK state.**

        **Test Design**

            We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

        **Test Case 1**

            **Test Steps**

            0. *Start Virtual Watchdog Driver, PHM, TED, PHM dependencies*

                **Expected Result:**
                *All processes started successfully*

            1. *Trigger checkpoints leading to a Global Supervision staying in OK state.
               The Global Supervision belongs to a STM process with functional cluster affiliation STATE_MANAGEMENT*

                **Expected Result:**

                    - Global Supervision gsv_stm_fake does not switch to STOPPED
                    - Dummy Notification is never set to timeout state
                    - Watchdog is not fired
    """
    #this dummy test case is a workaround to get the test spec of the below test case due to the autodoc issue currently
    assert True

@pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=500, wdg_file="/dev/watchdog", wdg_timeout_max=1000).to_param()], indirect=True)
@pytest.mark.parametrize('restart_ted', [("stm_fake_process")], indirect=True)
def test_watchdog_servicing_stm_no_failure(qnx_only, restart_watchdog_driver, restart_phm_and_ted, get_ted_plugin, get_dlt, get_ssh, get_os_info):
    # test spec for this testcase is above as autodoc is not recognizing the test specs which have > 1 parameterize calls
    # Step 0
    assert restart_phm_and_ted[0] is True
    assert restart_watchdog_driver is True

    # Step 1
    dlt: pytatoo.dlt.DltReader = get_dlt
    helper_valid_global_supervision_stm(get_ted_plugin)
    time.sleep(5)
    messages = dlt.get_list()

    # Step 1 Verify
    # Neither global supervision fails, nor watchdog is triggered
    assert check_dlt_messages(
        messages, ["Global Supervision", "gsv_stm_fake", "switched to STOPPED"]) is False
    assert check_dlt_messages(
        messages, ["Notification ( / )", "Final timeout state reached"]) is False
    assert check_dlt_messages(
        messages, ["Timeout for watchdog is set to 0 successfully"]) is False
    assert check_dlt_messages(messages, ["watchdog expired"]) is False


def helper_stopped_global_supervision_exm(get_ted_plugin):
    """
    Cause the a Global Supervision of the EXM process to go to STOPPED
    """
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin
    part_flow = []
    # Reporting of second checkpoint is missing -> global supervision will fail
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=15, DelayInMs=0))
    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

def test_watchdog_firing_exm_failure_autodoc():
    """
    .. test_spec:: test_watchdog_firing_exm_failure
        :id: TS_BINARY_WATCHDOG-FIRING-EXM-FAILURE
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD,
            SWS_PHM_00105

        **Verify that the watchdog reaction was triggered by PHM daemon, due to supervision failures in Execution
        Management process.**

        **Test Design**

            We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

        **Test Case 1**

            **Test Steps**

            0. *Start Virtual Watchdog Driver, PHM, TED, PHM dependencies*

                **Expected Result:**
                *All processes started successfully*

            1. *Trigger checkpoint leading to a stopped Global Supervision.
               The Global Supervision belongs to a EXM process with functional cluster affiliation EXECUTION_MANAGEMENT*

                **Expected Result:**

                    - Global Supervision gsv_exm_fake STOPPED
                    - Dummy Notification set to timeout state
                    - Watchdog is fired

            2. *Cleanup: Kill PHM forcefully, as it is stuck in infinite sleep waiting for reset by watchdog*

                **Expected Result:**

                    - PHM terminated
    """

    #this dummy test case is a workaround to get the test spec of the below test case due to the autodoc issue currently
    assert True

@pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=500, wdg_file="/dev/watchdog", wdg_timeout_max=1000).to_param()], indirect=True)
@pytest.mark.parametrize('restart_ted', [("exm_fake_process")], indirect=True)
def test_watchdog_firing_exm_failure(qnx_only, restart_watchdog_driver, restart_phm_and_ted, get_ted_plugin, get_dlt, get_ssh, get_os_info):
    # test spec for this testcase is above as autodoc is not recognizing the test specs which have > 1 paramterize calls
    # Step 0
    assert restart_phm_and_ted[0] is True
    assert restart_watchdog_driver is True

    # Step 1
    dlt: pytatoo.dlt.DltReader = get_dlt
    helper_stopped_global_supervision_exm(get_ted_plugin)

    # Step 1 Verify
    assert wait_for_matches(
        dlt, ["Global Supervision", "gsv_exm_fake", "switched to STOPPED"]) is True
    assert wait_for_matches(
        dlt, ["Notification ( / )", "Final timeout state reached"]) is True
    assert wait_for_matches(
        dlt, ["Timeout for watchdog is set to 0 successfully"]) is True
    assert wait_for_matches(dlt, ["watchdog expired"]) is True

    # Step 2
    phmd = get_phm_process()
    phmd.force_shutdown = True
    terminate_process(get_ssh, phmd, get_os_info)


def helper_valid_global_supervision_exm(get_ted_plugin):
    """
    Cause the a Global Supervision of the EXM process to go to STOPPED
    """
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin
    part_flow = []
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=15, DelayInMs=0))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=16, DelayInMs=20))
    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

def test_watchdog_servicing_exm_no_failure_autodoc():
    """
    .. test_spec:: test_watchdog_servicing_exm_no_failure
        :id: TS_BINARY_WATCHDOG-SERVICING-EXM-NO-FAILURE
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD,
            SWS_PHM_00106

        **Verify that the watchdog was not fired by PHM daemon, when the supervisions in Execution Management 
        process are all in OK state.**

        **Test Design**

            We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

        **Test Case 1**

            **Test Steps**

            0. *Start Virtual Watchdog Driver, PHM, TED, PHM dependencies*

                **Expected Result:**
                *All processes started successfully*

            1. *Trigger checkpoints leading to a Global Supervision staying in OK state.
               The Global Supervision belongs to a EXM process with functional cluster affiliation EXECUTION_MANAGEMENT*

                **Expected Result:**

                    - Global Supervision gsv_exm_fake does not switch to STOPPED
                    - Dummy Notification is never set to timeout state
                    - Watchdog is not fired
    """
    #this dummy test case is a workaround to get the test spec of the below test case due to the autodoc issue currently
    assert True

@pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=500, wdg_file="/dev/watchdog", wdg_timeout_max=1000).to_param()], indirect=True)
@pytest.mark.parametrize('restart_ted', [("exm_fake_process")], indirect=True)
def test_watchdog_servicing_exm_no_failure(qnx_only, restart_watchdog_driver, restart_phm_and_ted, get_ted_plugin, get_dlt, get_ssh, get_os_info):
    # test spec for this testcase is above as autodoc is not recognizing the test specs which have > 1 paramterize calls
    # Step 0
    assert restart_phm_and_ted[0] is True
    assert restart_watchdog_driver is True

    # Step 1
    dlt: pytatoo.dlt.DltReader = get_dlt
    helper_valid_global_supervision_exm(get_ted_plugin)
    time.sleep(5)
    messages = dlt.get_list()

    # Step 1 Verify
    # Neither global supervision fails, nor watchdog is triggered
    assert check_dlt_messages(
        messages, ["Global Supervision", "gsv_exm_fake", "switched to STOPPED"]) is False
    assert check_dlt_messages(
        messages, ["Notification ( / )", "Final timeout state reached"]) is False
    assert check_dlt_messages(
        messages, ["Timeout for watchdog is set to 0 successfully"]) is False
    assert check_dlt_messages(messages, ["watchdog expired"]) is False

def helper_get_time(dlt : pytatoo.dlt.DltReader, find_match: str) -> str:
    messages = dlt.get_list()
    find_time = ''
    for message in messages:
        payload = message.payload.get_payload_as_string()
        if (find_match in payload):
            find_time = payload

    time_parsed = find_time.split()[-1]
    # Slice string to remove last 2 characters (ms) from string and keep only the timeout value
    time_parsed = int(time_parsed[:-2])

    return time_parsed

def test_watchdog_remaining_time(qnx_only, restart_watchdog_driver, start_phmd_required_processes, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_watchdog_remaining_time
        :id: TS_BINARY_WATCHDOG-REMAININGTIME
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD,
            SWS_SAF_PHM_LOGS_WATCHDOG_REMAINING_TIME_00021,
            SWS_SAF_WATCHDOG_DEVICE_TIMEOUT_00005

        **Verify that a watchdog is enabled before starting the phm then simulate and validate the remaining time out.**


        **Test Design**

            We use QNX virtual watchdog driver to verify interaction between PHM Daemon and watchdog device file.

        **Test Case 1**

            **Test Steps**

            0. *Start Virtual Watchdog Driver and PHM dependencies*

                **Expected Result:**
                *Virtual Watchdog Driver started and PHM dependencies started*

            1. *Enable Watchdog device*

                **Expected Result:**
                *Watchdog device was enabled successfully*

            2. *Start PHM with configured watchdog*

                **Expected Result:**

                    - Watchdog device was already enabled
                    - PHM got configured timeout from watchdog device.
                    - PHM got remaining time from watchdog device. 
                    - Received remaining time showed that ~1 second passed since watchdog was enabled.
                    - PHM set timeout for watchdog device.

    """
    # Step 0
    assert restart_watchdog_driver is True
    assert start_phmd_required_processes is True
    dlt: pytatoo.dlt.DltReader = get_dlt

    # Step 1
    watchdog_device = '/dev/watchdog'
    watchdog_enable(get_ssh, watchdog_device)
    # Step 1 Verify
    assert wait_for_matches(
        dlt, ["User application opens", "/dev/watchdog"]) is True
    assert wait_for_matches(dlt, ["watchdog", "enabled successfully"]) is True


    # Step 2
    phmd = get_phm_process(config="/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_500ms_wdg_1000ms_magicclose")

    logger = logging.getLogger()
    sleepInSec = 1
    time.sleep(sleepInSec)
    restart_process(get_ssh, phmd, get_os_info)

    # Step 2 Verify
    assert wait_for_matches(dlt, ["watchdog", "already enabled"]) is True
    assert wait_for_matches(dlt, ["IOCTL WDIOS_ENABLECARD"]) is True 
    assert wait_for_matches(dlt, ["IOCTL WDIOC_GETTIMEOUT"]) is True
    assert wait_for_matches(dlt, ["IOCTL WDIOC_GETTIMELEFT"]) is True
    assert wait_for_matches(dlt, ["IOCTL WDIOC_SETTIMEOUT"]) is True
    assert wait_for_matches(dlt, ["IOCTL WDIOC_KEEPALIVE"]) is True

    assert wait_for_matches(dlt, ["Current watchdog (/dev/watchdog) timeout is"]) is True
    assert wait_for_matches(dlt, ["Remaining time for watchdog (/dev/watchdog) is"]) is True

    timeout = helper_get_time(dlt, "Current watchdog (/dev/watchdog) timeout is")
    remaining_time =  helper_get_time(dlt, "Remaining time for watchdog (/dev/watchdog) is")

    logger.info("The configured timeout in [ms] = " + str(timeout))
    logger.info("The remaining time in [ms] = " + str(remaining_time))

    assert (remaining_time <= (timeout - sleepInSec*1000)) is True

    assert wait_for_matches(dlt, ["Watchdog (/dev/watchdog) is configured with timeout = 1000ms"]) is True
