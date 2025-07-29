import logging
import shutil
import subprocess
import sys
from pathlib import Path
from pytatoo import ConnectionDetailsFactory, QemuCtrl, RunUnitTest, SshClient

sys.path.append("tests/common/pytatoo")
from utils import BasicConfig, reset_report_dir, specify_variant_store

LOGGER: logging.Logger = logging.getLogger(__name__)


class ComRunUnitTests(RunUnitTest):
    """Run COM Unit Tests"""

    def __init__(self):
        super().__init__()

        self.config: BasicConfig = None

    def execute(self):
        """Prepare and run the tests."""
        self.config = BasicConfig(Path.cwd(), "ut", "VRTE_UT", self.variant_data.target_info.operating_system.name)

        reset_report_dir(self.config, self.arguments.get_argument("clean"))

        # Copy over the qcow2 image so that the original qcow2 stays unchanged.   
        if not (self.config.test_dir / "qemu-disk-tmp1.qcow2").exists():
            LOGGER.info("Copy qcow2 image.")

            shutil.copy(self.config.test_dir / "qemu-disk.qcow2", self.config.test_dir / "qemu-disk-tmp1.qcow2")

        # Start a QEMU target using the pytatoo framework.
        LOGGER.info("Starting Qemu instance.")
        
        qemu: QemuCtrl = QemuCtrl(self.config.qemu_config_dir / "qemu_config_FS1.json")
        qemu.start()

        connection_details = ConnectionDetailsFactory() \
            .with_name("FS1") \
            .with_hostname("localhost") \
            .with_port(2210) \
            .with_credentials_from_variants() \
            .build()
        
        # Open SSH connection to the qemu
        ssh_client = SshClient(connection_details=connection_details)

        ssh_client.connect()
        sftp_client = ssh_client.get_sftp_client()
        LOGGER.info("Qemu startup successful.")

        # Execute test in batches with shell script
        path = "/opt/vrte/share/test"
        requested_test = self.arguments.get_argument("test")

        if requested_test is None:
            cmd = f"cd {path}; ./run_all_ut_batches.sh"
        else:
            # Remove old files and upload single tests
            LOGGER.info("Upload test files to Qemu.")

            ssh_client.exec_command("rm -rf /tmp/*.txt")
            ssh_client.exec_command("rm -rf /tmp/*.xml")
            # Ensure that commands finished via block_until_eof=True before uploading the executable
            ssh_client.exec_command("rm -rf /tmp/*_UT", block_until_eof=True)
            sftp_client.put(f"_bin/share/tests/VRTE_UT/{requested_test}_UT/bin/FS1/{requested_test}_UT", f"/tmp/{requested_test}_UT")
            ssh_client.exec_command(f"chmod +x /tmp/{requested_test}_UT")
        
            cmd = f"cd /tmp; LD_LIBRARY_PATH=/opt/vrte/lib ./{requested_test}_UT --gtest_output='xml:./{requested_test}_UT_report.xml'"

        _, pipe_out, pipe_err = ssh_client.exec_command(cmd)

        # Check command output
        is_success = True
        for out in pipe_out:
            LOGGER.info(out.strip())
            if "ERROR" in out:
                is_success = False
        for err in pipe_err:
            is_success = False
            LOGGER.info(err.strip())

        # Fetch results, execution report and coverage information
        if requested_test is None:
            assert is_success is True

            _, results, _ = ssh_client.exec_command(f"ls {path}/ut | grep -E '.xml|.txt'")
            for result in results:
                result = result[:-1]
                LOGGER.info("Fetching result: %s", result)

                sftp_client.get(f"{path}/ut/{result}", str(self.config.reports_dir) + f"/{result}")
        else:
            try:
                sftp_client.get(f"/tmp/{requested_test}_UT_report.xml", str(self.config.reports_dir) + f"/{requested_test}_UT_report.xml")
            except Exception:
                LOGGER.warning("Google test report was NOT generated.")
            try:
                sftp_client.get("/tmp/MON.txt", str(self.config.reports_dir) + "/MON.txt")
            except Exception:
                LOGGER.info("CTC code coverage was NOT generated.")

        ssh_client.close()

    def custom_arguments(self):
        """Define custom arguments for this script."""

        self.arguments.add_argument("t", "test", help="Run single Unit Test", action="store", default=None)
        self.arguments.add_argument("c", "clean", help="Delete all existing test reports at the test report location prior to the test execution", action="store_true")


if __name__ == "__main__":
    specify_variant_store("./_ut/variant-store.tar.gz")
    ComRunUnitTests().ara_dev_execute()
