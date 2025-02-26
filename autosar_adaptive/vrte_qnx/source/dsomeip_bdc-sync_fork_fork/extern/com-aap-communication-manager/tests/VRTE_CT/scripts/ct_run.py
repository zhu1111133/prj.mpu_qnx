#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

import logging
import shutil
import sys

sys.path.append("tests")
from com_machine_client import ComMachineClient
from pathlib import Path
from pytatoo import ConnectionDetailsFactory, QemuCtrl, RunComponentTest, FsRemoteScp
from pytatoo.target.machine_client import MachineClient
from signal import Signals

sys.path.append("tests/common/pytatoo")
from utils import BasicConfig, consume_core_dumps, copy_config_flatcfg_files, \
    create_app, create_arapipcd, find_app_names, reset_report_dir, add_multicast_route, \
    setup_core_dumps, keep_existing, specify_variant_store

LOGGER: logging.Logger = logging.getLogger(__name__)

# List of tests to execute
TEST_LIST = [
    'AraOnPipcDaemon_CT',
    'ByteOrder_CT',
    'ClientFlatbufferReader_CT',
    'E2E_CT',
    'GatewayFlatbufferReader_CT',
    'GeneratorNaming_CT',
    'Iam_Integration_CT',
    'MappingFtl_CT',
    'Proxy_CT',
    'sd_CT',
    'SecOC_CT',
    'Serialization_Deserialization_CT',
    'Skeleton_CT',
    'SerDes_TLV_CT',
]

TEST_WITH_SD_LIST = [
    'ara_com_CT'
]

class ComRunComponentTests(RunComponentTest):
    """Run COM Component Tests"""

    def __init__(self):
        super().__init__()

        self.config: BasicConfig = None
        host_base_path = Path("_ct_fs_extra/share/tests/VRTE_CT")
        self.test_list = keep_existing(TEST_LIST, host_base_path)
        self.test_with_sd_list = keep_existing(TEST_WITH_SD_LIST, host_base_path)

    def execute(self):
        """Prepare and run the tests."""
        self.config = BasicConfig(Path.cwd(), "ct", "VRTE_CT", self.variant_data.target_info.operating_system.name)

        reset_report_dir(self.config, self.arguments.get_argument("clean"))

        # Copy over the qcow2 image so that the original qcow2 stays unchanged.   
        if not (self.config.test_dir / "qemu-disk-tmp1.qcow2").exists():
            LOGGER.info("Copy qcow2 image.")

            shutil.copy(self.config.test_dir / "qemu-disk.qcow2", self.config.test_dir / "qemu-disk-tmp1.qcow2")

        # Start a QEMU target using the pytatoo framework.
        LOGGER.info("Starting Qemu instance.")
        
        qemu: QemuCtrl = QemuCtrl(self.config.qemu_config_dir / "qemu_config_FS1.json")
        qemu.start()
        LOGGER.info("Qemu startup successful.")
        
        # Prepare machine client
        connection_details = ConnectionDetailsFactory() \
            .with_name("FS1") \
            .with_hostname("localhost") \
            .with_port(2210) \
            .with_credentials_from_variants() \
            .build()

        with ComMachineClient(connection_details, auto_purge=True) as machine_client, \
            FsRemoteScp(connection_details) as remote_scp:
            add_multicast_route(machine_client, "192.168.111.10")
            setup_core_dumps(self.config, machine_client)
            machine_client.execute("rm -rf /opt/vrte/share/tests/VRTE_CT/results/*")
            machine_client.execute("mkdir -p /opt/vrte/share/tests/VRTE_CT/results/")
            
            self._run_tests(machine_client, remote_scp)

            machine_client.kill_all_apps(Signals.SIGINT)
            machine_client.kill_all_daemons(Signals.SIGINT)

            remote_scp.download(
                Path(f'/opt/vrte/share/tests/VRTE_CT/results/'),
                self.config.reports_dir,
                skip_last_folder=True
            )

    def custom_arguments(self):
        """Define custom arguments for this script."""
        self.arguments.add_argument("t", "test", help="Run single Component Test", action="store", default=None)
        self.arguments.add_argument("c", "clean", help="Delete all existing test reports at the test report location prior to the test execution", action="store_true")

    def _run_tests(self, machine_client: MachineClient, remote_scp: FsRemoteScp) -> None:
        """
        Run the tests.

        :param machine_client: Instance of the machine client on which the applications run.
        :param remote_scp: The SCP client.
        """
        tests = [(test_name, False) for test_name in self.test_list] + [(test_name, True) for test_name in self.test_with_sd_list]
        
        requested_test = self.arguments.get_argument("test")
        if requested_test is not None:
            tests = [(test_name, with_sd) for test_name, with_sd in tests if test_name == requested_test]

        success = True
        for test_name, with_sd in tests:
            success = self._run_test(machine_client, remote_scp, test_name, with_sd) and success

        assert success

    def _run_test(self, machine_client: MachineClient, remote_scp: FsRemoteScp, test_name: str, with_sd: bool) -> bool:
        """
        Run a single test.

        :param machine_client: Instance of the machine client on which the applications run.
        :param remote_scp: The SCP client.
        :param test_name: Name of the test to execute.
        :param with_sd: True if the arapipcd daemon shall be started.
        :return: True if the test was successful.
        """
        self.config.current_test_name = test_name

        # Start daemons if necessary
        if with_sd:
            LOGGER.debug("Initializing machine client and preparing arapipcd to run.")
            create_arapipcd(self.config, machine_client)

            machine_client.start_all_daemons(timeout=30)
        else:
            copy_config_flatcfg_files(self.config, machine_client)

        # Start apps
        test_app_list = []
        for app_name in find_app_names(self.config, "FS1"):
            test_app_list.append(create_app(
                self.config,
                machine_client,
                app_name,
                gtest=True,
                extra_env={'PROCESSIDENTIFIER': 'aaabbb1234'}
            ))

        if not with_sd and not test_app_list:
            LOGGER.error("No gtest app ('main' in filename) was found")

        machine_client.start_all_apps(pullrate=0.005)

        # Consolidate all exit codes of all gtest applications
        success = True
        for test_app in test_app_list:
            success &= (test_app.result() == 0)

        LOGGER.debug("Killing all apps & daemons and removing leftover shmem files.")
        machine_client.kill_all_apps(signal=Signals.SIGINT)
        machine_client.kill_all_daemons(signal=Signals.SIGINT)
        consume_core_dumps(self.config, machine_client, remote_scp)

        if self.config.os_name == "Linux":
            machine_client.execute("rm -f /dev/shm/pipc*")
            machine_client.execute("rm -f /dev/shm/*_*_*")
        elif self.config.os_name == "Neutrino":
            machine_client.execute("rm -f /dev/shmem/pipc*")
            machine_client.execute("rm -f /dev/shmem/*_*_*")

        return success


if __name__ == "__main__":
    specify_variant_store("./_ct/variant-store.tar.gz")
    ComRunComponentTests().ara_dev_execute()
