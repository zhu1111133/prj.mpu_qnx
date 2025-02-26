# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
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

**Test Design**
    The test used the default 'TestFramework' configuration. For details refer to:
        - tests/framework/phmtest-plugin/model_ar-21-11/`*`.arxml

    The test specifies a periodicity value and forwards it to the rb-phmd
    The test trigger the specified periodicity flow
    The test verifies the rb-phmd periodicity via DLT messages
"""
import logging
import time
import pytatoo
import paramiko
from conftest import PhmParams
from tools.check_dlt.check_dlt import check_dlt_messages, wait_for_matches # pylint: disable=import-error
from tools.process_handler.process_handler import Process # pylint: disable=import-error
from tools.process_handler.process_handler import OsInfo # pylint: disable=import-error
from tools.process_handler.process_handler import start_process # pylint: disable=import-error
from tools.process_handler.process_handler import restart_process # pylint: disable=import-error

def test_phmdaemon_periodicity_min_max(start_phmd_required_processes, get_ssh, get_os_info, get_dlt):
    """
    .. test_spec:: test_phmdaemon_periodicity_min_max
        :id: TS_BINARY_PHMDAEMON-PERIODICITY-MIN-MAX
        :status: accepted
        :tests:
            SWS_SAF_DAEMON_POST_BUILD_CONFIG_CYCLE_TIME_00002,
            SB_EXE_RB-PHMD

        **Verify that the Phm daemon starts up successfully when a valid range of min and max periodicity values are 
        configured.**

        **Test Steps**
            1. Start other processes required for PHM
            2. Set list of valid periodicity values in milliseconds ['10','11','60000','59999']
            3. Load valid periodicity value
            4. Start/Restart PHM daemon process with valid periodicity
            5. Repeat with next valid periodicity value

               **Expected Result:**
                - Phm Daemon periodicity in [ns] 10000000
                - Phm Daemon periodicity in [ns] 11000000
                - Phm Daemon periodicity in [ns] 60000000000
                - Phm Daemon periodicity in [ns] 59999000000

    """
    logger = logging.getLogger()

    ssh: paramiko.SSHClient = get_ssh
    assert start_phmd_required_processes is True
    dlt: pytatoo.dlt.DltReader = get_dlt

    periodicityList = ['10', '11', '60000','59999']
    for periodicity in periodicityList:
        # PhmParams finds the right machine config matching the given periodicity
        params = PhmParams(cycle_time=periodicity)

        phmd = Process()
        phmd.identifier = "rb_phmd"
        phmd.bin_folder = "/opt/vrte/saf-aap-platform-health-management/bin/"
        phmd.bin_name = params.exec
        phmd.env_variables = params.env
        phmd.optional = False
        phmd.force_shutdown = True

        assert restart_process(ssh, phmd, get_os_info) is True

    assert wait_for_matches(dlt, ["Phm Daemon:", "periodicity", 'in [ns]', '10000000']) is True
    assert wait_for_matches(dlt, ["Phm Daemon:", "periodicity", 'in [ns]', '11000000']) is True
    assert wait_for_matches(dlt, ["Phm Daemon:", "periodicity", 'in [ns]', '60000000000']) is True
    assert wait_for_matches(dlt, ["Phm Daemon:", "periodicity", 'in [ns]', '59999000000']) is True
