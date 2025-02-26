"""
Common pytest fixtures for
    - Unit Test
    - Component Test
    - Binary Test
"""

import logging
import os
import shutil
import signal
from typing import List
from pytatoo import FsLocal, FsRemoteScp
from pytatoo.target.connection_details import ConnectionDetails
from pytatoo.target.connection_details_factory import ConnectionDetailsFactory
from pytatoo.target.machine_client import MachineClient
from pytatoo.target.qemu_ctrl import QemuCtrl
from pytatoo.target.app_config import AppConfig
from pytatoo.variants import Variants, TargetInfo
from pathlib import Path
import pytest

logger = logging.getLogger()


def pytest_addoption(parser):
    """
    Add pytest options

    ini file options:
        - test_type: [ut, ct, bt]
        - test_install_location: [VRTE_UT, VRTE_CT, VRTE_BT]
        - test_local_location: [VRTE_UT, VRTE_CT, VRTE_BT]

    command line options:
        - '--ut': Select Unit Test
        - '--clean': Clean up the test report folder prior to the new test execution
    """
    parser.addini(
        "test_type", type="string", help="Select test type [ut, ct, bt]", default=None
    )
    parser.addini(
        "test_location",
        type="string",
        help="Select test location [VRTE_UT, VRTE_CT, VRTE_BT]",
        default=None,
    )
    parser.addoption(
        "--ut",
        action="store",
        help="Run single Unit Test (manual start of qemu required!)",
        default=None,
    )
    parser.addoption(
        "--clean",
        action="store_true",
        help="Delete all existing test reports at the test report location prior to the test execution.",
    )


class BasicConfig:  # pylint: disable=too-few-public-methods
    """
    Common base configuration for pytest
    """

    def __init__(self, request):
        root_dir = Path.cwd()
        test_type: str = request.config.getini("test_type")  # ut, ct or bt
        test_location: str = request.config.getini("test_location")  # VRTE_UT, VRTE_CT or VRTE_BT

        self.test_dir: Path = root_dir.joinpath("_" + test_type)
        self.reports_dir: Path = root_dir.joinpath(
            "_test_reports", "_" + test_type + "_reports"
        )
        self.coverage_dir: Path = root_dir.joinpath(
            "_test_reports", "_codecoverage_reports"
        )
        self.qemu_config_dir: Path = root_dir / "tests" / test_location / "scripts"
        self.logs_dir: Path = self.test_dir / "logs"
        self.tools_dir: Path = "_" + test_type + "_tools"
        self.root_test_location: Path = Path(test_location)
        self.current_test_name: str = None


@pytest.fixture(name="basic_config", scope="session")
def fixture_basic_config(request) -> BasicConfig:
    """
    Fixture: Get basic pytest configuration and load variant configuration from stored file.
    """
    config: BasicConfig = BasicConfig(request)

    # Load variant information from stored archive.
    variants: Variants = Variants()
    variants.load_from_store(
        store_tar_gz_path=Path.cwd()
        .joinpath(config.test_dir)
        .joinpath("variant-store.tar.gz")
    )

    # Cleanup of temporary folder created by extracting the previously stored archive
    tmp_folders: List[Path] = variants._Variants__store_paths
    for tmp_folder in tmp_folders:
        if tmp_folder.exists():
            logger.info(f"Removing temporary folder {tmp_folder}")
            shutil.rmtree(tmp_folder)

    yield config


@pytest.fixture(name="get_ut", scope="session")
def fixture_get_ut(request) -> str:
    """
    Fixture: Get requested Unit Test for single execution
    """
    return request.config.getoption("--ut")


@pytest.fixture(name="reset_report_dir", scope="session", autouse=True)
def fixture_reset_report_dir(request, basic_config: BasicConfig):
    """
    Fixture: Remove an existing report directory if it exists.
    """
    cleanup: bool = request.config.getoption("--clean")

    if cleanup:
        if basic_config.reports_dir.exists():
            shutil.rmtree(basic_config.reports_dir)
        if basic_config.coverage_dir.exists():
            shutil.rmtree(basic_config.coverage_dir)

    os.makedirs(basic_config.reports_dir, exist_ok=True)
    os.makedirs(basic_config.coverage_dir, exist_ok=True)

    if basic_config.logs_dir.exists():
        shutil.rmtree(basic_config.logs_dir)
    os.makedirs(basic_config.logs_dir)


def start_qemu_base(
    request, basic_config: BasicConfig, reset_report_dir, qemu_config: str
) -> QemuCtrl:
    """
    Base function for starting a qemu machine
    """
    test_dir: Path = basic_config.test_dir
    qemu_config_dir: Path = basic_config.qemu_config_dir
    FsLocal.create_directory(basic_config.reports_dir, exist_ok=True)

    if not (test_dir / "qemu-disk-tmp1.qcow2").exists():
        shutil.copy(test_dir / "qemu-disk.qcow2", test_dir / "qemu-disk-tmp1.qcow2")

    qemu: QemuCtrl = QemuCtrl(f"{str(qemu_config_dir)}/{qemu_config}")
    qemu.start()

    return qemu


@pytest.fixture(name="start_qemu_fs1", scope="module")
def fixture_start_qemu_fs1(request, basic_config, reset_report_dir) -> QemuCtrl:
    """Fixture: Start FS1 qemu machine"""
    qemu_vm: QemuCtrl = start_qemu_base(
        request, basic_config, reset_report_dir, "qemu_config_FS1.json"
    )
    yield qemu_vm
    qemu_vm.stop()


@pytest.fixture(name="connection_details_fs1", scope="session")
def fixture_connection_details_fs1() -> ConnectionDetails:
    """Fixture: Connection Details FS1"""
    return ConnectionDetailsFactory().with_name('qemu').with_hostname('localhost').with_port(2210).with_credentials_from_variants().build()


@pytest.fixture(name="machine_client_fs1", scope="module")
def fixture_machine_client_fs1(
    basic_config: BasicConfig,
    connection_details_fs1: ConnectionDetails,
    start_qemu_fs1: QemuCtrl,
) -> MachineClient:
    """Fixture: Machine client FS1"""
    with MachineClient(connection_details_fs1, auto_purge=True) as machine_client:
        yield machine_client
        machine_client.kill_all_apps(signal.SIGKILL)
        machine_client.kill_all_daemons(signal.SIGTERM)
    with FsRemoteScp(connection_details_fs1) as remote_scp:
        remote_scp.download(
            Path(f"/opt/vrte/tests/{basic_config.root_test_location}/results/"),
            basic_config.reports_dir,
            skip_last_folder=True,
        )


def create_pipcd(machine_client: MachineClient):
    """
    Add pipcd daemon to given machine client
    """
    tgt_bin_dir: str = "/opt/vrte/bin"
    pipcd_config: AppConfig = AppConfig(
        src_path=str(Path("_bin") / "pipc" / "bin" / "pipcd"),
        tgt_path=tgt_bin_dir,
        exe_path=f"{tgt_bin_dir}/pipcd",
        name="pipcd",
        env={"LD_LIBRARY_PATH": "/opt/vrte/lib"},
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh",
    )
    machine_client.create_daemon(pipcd_config)


@pytest.fixture(name="reset_machine_with_pipcd_fs1", scope="function")
def fixture_reset_machine_withpipcd_fs1(machine_client_fs1: MachineClient):
    """Clean up machine by killing apps and daemons, clean up SHM"""
    variants: Variants = Variants()

    create_pipcd(machine_client_fs1)
    yield
    logger.debug("Killing all apps & daemons and removing leftover shmem files.")
    machine_client_fs1.kill_all_apps(signal=signal.Signals.SIGKILL)
    machine_client_fs1.kill_all_daemons(signal=signal.Signals.SIGTERM)
    target_info: TargetInfo = variants.variant_data.target_info
    if target_info.operating_system.name == "Linux":
        machine_client_fs1.execute("rm -f /dev/shm/pipc*")
        machine_client_fs1.execute("rm -f /dev/shm/*_*_*")
    elif target_info.operating_system.name == "Neutrino":
        machine_client_fs1.execute("rm -f /dev/shmem/pipc*")
        machine_client_fs1.execute("rm -f /dev/shmem/*_*_*")
