#==============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# @copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#==============================================================================

"""
**Test Scope**

    A DLT daemon instance is started and killed 5 seconds later. This test was written
    in order to gauge the ease of use of the pytatoo library.

**Test Design**

    The DLT daemon instance is controlled using the pytatoo MachineClient interface.
    The daemon is started and after 5 seconds killed. The correct app state is checked three times.

**Expected Result**

    All test-cases must pass successfully, without any errors reported.
    It should be possible to use the pytatoo library to control a dlt-daemon instance.
"""

from pytatoo import MachineClient, ConnectionDetails, FsRemoteScp, AppState
from pytatoo.target.app_config import AppConfig
import time
import pathlib

DLTD_PATH = pathlib.Path("/opt/vrte/dev-aap-dlt")
BIN_FILES = pathlib.Path("_bin/tests/etc/DltdStartStop_ST/dltd/*")

config = {
    'name': 'qemu',
    'hostname': 'localhost',
    'port': 2210,
    'username': 'root',
    'password': 'root',
}
daemon_config = AppConfig(
    name="dltd",
    exe_path=f"{DLTD_PATH}/bin/rb-dltd",
    pre_exe_cmd=f'export LD_LIBRARY_PATH=/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/lib:/opt/vrte/test/lib; export ECUCFG_ENV_VAR_ROOTFOLDER={DLTD_PATH}'
)


def test_dltd_start_stop():
    m_conn = ConnectionDetails(**config)
    with MachineClient(m_conn) as machine_client:
        with FsRemoteScp(m_conn) as scp:
            scp.upload(BIN_FILES, DLTD_PATH)

        daemon = machine_client.create_daemon(daemon_config)

        daemon.start()
        assert daemon.state == AppState.RUNNING

        time.sleep(5)
        assert daemon.state == AppState.RUNNING

        daemon.kill()
        assert daemon.state == AppState.TERMINATED