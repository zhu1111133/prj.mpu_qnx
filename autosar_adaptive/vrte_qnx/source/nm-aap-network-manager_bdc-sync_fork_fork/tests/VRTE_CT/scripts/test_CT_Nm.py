import logging
from pytatoo.fs.fs_remote_scp import FsRemoteScp
from pytatoo.target.machine_client import MachineClient
import time
from utils import *
import pytest
from signal import Signals

TEST_TIMEOUT = 300

# Test re-work instruction to determine test responsibility:
# If you have re-worked a test and improved test stability to be run in the pipeline,
# please mention your name after the test in the test_list. 

# list of tests to execute
test_list = [
    'CT_network_management_InitTerminate_CT',
    'CT_network_management_FullComNoCom_CT',
    'CT_network_management_RcvNmMsg_CT',
    'CT_states_InitTerminate_CT',
    'CT_states_FullComNoCom_CT',
    'CT_states_RcvNmMsg_CT',
    'CT_nm_message_CT',
    'CT_udp_InitTerminate_CT',
    'CT_udp_SendNmMsg_CT',
    'CT_udp_RcvNmMsg_CT',
    'CT_logging_CT'
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = Path("_ct_fs_extra/share/tests/VRTE_CT")
test_list = keep_existing(test_list, host_base_path)

@pytest.mark.skipif(not test_list, reason="No test in test_list to execute")
@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list)
def test_run_CT_Nm(test_name,
                    machine_client_fs1: MachineClient,
                    remote_scp_fs1: FsRemoteScp,
                    root_test_location
                    ):

    logger = logging.getLogger()
    test_app_list = []

    app_names_fs1 = find_app_names(test_name, root_test_location, 'FS1')
    for app_name in app_names_fs1:
        test_app_list.append(create_ct_app(
            machine_client_fs1, test_name, root_test_location, 'FS1', app_name, gtest=True))

    if not test_app_list:
        logger.error("No gtest app ('main' in filename) was found")

    machine_client_fs1.start_all_apps(pullrate=0.1, write_to_log=False)

    # wait for all test apps to complete. Test passed if all of them exited normally
    success = True
    for test_app in test_app_list:
        success &= (test_app.result() == 0)

    # clean up apps and daemons in machine_client_fs1
    time.sleep(1)
    machine_client_fs1.purge_terminated(True)

    # check if test was passed for overall pytest result
    assert success == True
