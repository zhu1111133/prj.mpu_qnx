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

    An app which logs to a remote sink every second is started. A DLT daemon is started as well.
    Two tests are performed: One to check whether the app continues running after the DLT daemon
    is killed, and one which tests whether logs are captured after the DLT daemon is killed and
    restarted after 5 seconds.

**Test Design**

    Individual test functions are implemented in a modular manner, one for each of the two cases.
    The pytatoo MachineClient interface is used to control test setup and execution.
    The pytatoo DltReceive interface is used to capture DLT logs.

**Expected Result**

    All test-cases must pass successfully, without any errors reported.
"""

from pytatoo import MachineClient, ConnectionDetails, FsRemoteScp, AppState, DltReceive
from pytatoo.target.app_config import AppConfig
import time
import pathlib

TESTNAME="KillDaemon_ST"
PATH = pathlib.Path("/opt/vrte")
BIN_FILES = pathlib.Path(f"_bin/tests/etc/{TESTNAME}")
BINARY_PATH = pathlib.Path(f'_bin/share/test/VRTE_ST/dev-aap-ara-log/{TESTNAME}')

config = {
    'name': 'qemu',
    'hostname': 'localhost',
    'port': 2210,
    'username': 'root',
    'password': 'root',
}
daemon_config = AppConfig(
    name="dltd",
    exe_path=f"/opt/vrte/dev-aap-dlt/bin/rb-dltd",
    pre_exe_cmd=f'export LD_LIBRARY_PATH=/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/lib:/opt/vrte/test/lib; export ECUCFG_ENV_VAR_ROOTFOLDER={PATH}/{TESTNAME}/dltd'
)
logging_config = AppConfig(
    name="infinite_log",
    exe_path=f'{PATH}/{TESTNAME}/{TESTNAME}',
    pre_exe_cmd=f'export LD_LIBRARY_PATH=/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/lib:/opt/vrte/test/lib; export ECUCFG_ENV_VAR_ROOTFOLDER={PATH}/{TESTNAME}/process'
)

# A test scenario verifying whether the behavior of ara::log in case dlt-daemon dies during runtime and doesn't start again is implemented correctly
def test_kill_daemon():
    m_conn = ConnectionDetails(**config);

    with MachineClient(m_conn) as machine_client:
        with FsRemoteScp(m_conn) as scp:
            scp.upload(BIN_FILES,PATH)
            scp.upload(BINARY_PATH, pathlib.Path(f'{PATH}/{TESTNAME}'))

        daemon = machine_client.create_daemon(daemon_config)

        daemon.start()
        assert daemon.state == AppState.RUNNING

        app = machine_client.create_app(logging_config)
        app.start()
        assert app.state == AppState.RUNNING

        time.sleep(5)
        assert app.state == AppState.RUNNING
        assert daemon.state == AppState.RUNNING

        daemon.kill()
        assert daemon.state == AppState.TERMINATED

        time.sleep(5)
        assert app.state == AppState.RUNNING
        app.kill()

# A test scenario verifying whether the behavior of ara::log in case dlt-daemon dies during runtime and restarts in 5 seconds is implemented correctly
def test_restart_daemon():
    m_conn = ConnectionDetails(**config)

    with MachineClient(m_conn) as machine_client:
        with FsRemoteScp(m_conn) as scp:
            scp.upload(BIN_FILES,PATH)
            scp.upload(BINARY_PATH, pathlib.Path(f'{PATH}/{TESTNAME}'))
            
        daemon = machine_client.create_daemon(daemon_config)
        daemon.start()

        app = machine_client.create_app(logging_config)
        app.start()

        time.sleep(5)
        daemon.kill()

        time.sleep(5)

        assert app.state == AppState.RUNNING
        daemon.start()
        assert daemon.state == AppState.RUNNING
        time.sleep(1)
        dlt_receive = DltReceive(hostname='localhost', port = 3490)
        
        dlt_receive.start_trace()
        time.sleep(5)
        dlt_receive.stop_trace()

        dlt_msgs = dlt_receive.get_messages(app_id='MSAP')
        assert dlt_msgs

        app.kill()
        daemon.kill()
