import logging
from pytatoo.target.machine_client import MachineClient
from conftest import BasicConfig
from utils import *
import pytest
from pathlib import Path

TEST_TIMEOUT = 300

test_list = [
    "BT_IAM_cfg_IAM_enabled",  # Marius Weber
    "BT_IAM_cfg_IAM_not_set",  # Marius Weber
    "BT_IAM_disabled_cfg_IAM_disabled",  # Marius Weber
    "BT_IAM_disabled_cfg_No_IAM_instantiation",  # Marius Weber
    "BT_IPC_Implicit_cfg_IAM_enabled"
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = Path("_bt_fs_extra/share/tests/VRTE_BT")
test_list = keep_existing(test_list, host_base_path)


def run_single_test(
    test_name: str,
    basic_config: BasicConfig,
    machine_client_fs1: MachineClient,
    report_extension: str = "xml",
):

    logger = logging.getLogger()

    copy_config_flatcfg_files(basic_config, machine_client_fs1)

    test_app_list = []
    app_names = find_app_names(basic_config, "FS1")
    for app_name in app_names:
        if "gtest" in app_name:
            test_app_list.append(
                create_app(
                    basic_config,
                    machine_client_fs1,
                    app_name,
                    gtest=True,
                    report_extension=report_extension,
                )
            )
        else:
            create_app(basic_config, machine_client_fs1, app_name)

    if not test_app_list:
        logger.error("No gtest app ('gtest' in filename) was found")

    machine_client_fs1.start_all_daemons(pullrate=0.005)
    machine_client_fs1.start_all_apps(pullrate=0.005)

    # Consolidate all exit codes of all gtest applications
    success = True
    for test_app in test_app_list:
        success &= test_app.result() == 0

    # check if test was passed for overall pytest result
    assert success == True


@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list)
def test_run_BT_IPC_Local_IAM_ON(
    test_name: str,
    basic_config: BasicConfig,
    machine_client_fs1: MachineClient,
    reset_machine_with_arapipcd_fs1_iam_ON: App,
    # , tcpdump_machine_client_scapy_fs3 # needed for packet capture
):
    """Run IPC BTs with arapipcd --use-iam argument."""
    run_single_test(test_name, basic_config, machine_client_fs1)
