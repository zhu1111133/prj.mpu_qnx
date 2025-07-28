""" Example showing how to run binary tests using the pytatoo framework.

    The binary tests are located and executed in the "_bt" folder.
"""

# *****************************************************************************
# *                                                                           *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2023. All rights reserved.         *
# * The reproduction, distribution and utilization of this document as well   *
# * as the communication of its contents to others without explicit           *
# * authorization is prohibited. Offenders will be held liable for the        *
# * payment of damages. All rights reserved in the event of the grant of a    *
# * patent, utility model or design.                                          *
# *****************************************************************************

import glob
import logging
import os
import shutil
import subprocess
from pathlib import Path, PosixPath

from pytatoo import (
    ConnectionDetails,
    ConnectionDetailsFactory,
    FsLocal,
    FsRemoteScp,
    GTestParse,
    ProcessConfiguration,
    QemuCtrl,
    RemoteTest,
    RemoteTestExecutor,
    RemoteTestExecutorFactory,
    RunBinaryTest,
    SshClient,
)

LOGGER: logging.Logger = logging.getLogger(__name__)


class FcBlueprintRunBinaryTests(RunBinaryTest):
    """Execute binary tests implementation."""

    def install_devtools(self, connection: ConnectionDetails):
        """Install tools from Yocto Devtools."""
        LOGGER.info("Installing Yocto Devtools.")

        # Only available for Linux x86_64
        target_info = self.variant_data.target_info
        target_os = target_info.operating_system.name
        target_arch = target_info.architecture
        if "linux" not in target_os.lower():
            LOGGER.info(
                f"Target OS is not Linux ({target_os}),"
                "skipping devtool installation."
            )
            return
        elif "x86_64" not in target_arch:
            LOGGER.info(
                f"Target architecture is no x86_64 ({target_arch}),"
                "skipping devtool installation."
            )
            return

        # Check that Devtools are installed
        devtools_path = (
                Path.home()
                / ".conan"
                / "data"
                / "yocto-devtools"
                / "3.8.0-202303b1"
                / "vrte-ci"
                / "tools"
                / "package"
                / "291c2fb84fb12366d02a861210b4b324d9397b8b"
                / "ipk-devtools"
        )
        if not devtools_path.exists() or not devtools_path.is_dir():
            LOGGER.warning(
                "Devtools not in Conan cache, skipping installation"
                f"(searched for {devtools_path})."
            )
            return

        # Install tools
        tools = [
            "valgrind",
            "libunwind",  # required by heaptrack
            "heaptrack",
            "libncurses",  # required by nano
            "nano",
        ]
        for tool in tools:

            # Check that tool exists in Devtools
            tool_path = None
            for path in devtools_path.iterdir():
                if tool in path.name.lower():
                    tool_path = path
                    break
            if tool_path is None:
                LOGGER.warning(
                    f"{tool} not found in devtools, skipping"
                    "installation (searched in {devtools_path})."
                )
                return

            # Copy over tool
            with FsRemoteScp(connection=connection) as scp:
                scp.upload(local_path=tool_path,
                           remote_path=Path("/opt/vrte/tools"))
                LOGGER.info(f"Copied {tool} to"
                            f"/opt/vrte/tools/{tool_path.name}")

            # Install tool
            with SshClient(connection_details=connection) as ssh:
                cmd = f"opkg install /opt/vrte/tools/{tool_path.name}"
                ssh.exec_command_blocking(cmd)
                LOGGER.info(f"Installed {tool} on the remote QEMU instance.")

    def run_cmd(self, connection_details: ConnectionDetails):
        """
        Run commands on the target

        :param SSHClient ssh: ssh Client to use
        :param list[str] cmds: list of commands to execute, needs full path to
            the binary
        """
        LOGGER.info("Running tests with run.sh")

        ssh = SshClient(connection_details=connection_details)

        ssh.connect()
        print("Qemu startup successful.")

        # Get all tests to execute
        _, out, err = ssh.exec_command("find /opt/vrte/VRTE_BT -iname run.sh")
        exit_status = out.channel.recv_exit_status()

        if exit_status == 0:
            LOGGER.debug('testbench "find" success')
        else:
            err = err.readlines()
            LOGGER.error('testbench "find" failed with %d - %s',
                         exit_status, err)
            # Cannot execute tests!
            return

        cmds = out.readlines()

        rte = RemoteTestExecutor(connection=ssh)
        for i in cmds:
            cmd = i.strip()
            name = cmd.split("/")[-2]
            LOGGER.info('Executing "%s"', cmd)

            # Add each test.
            rt1 = RemoteTest(
                name=name,
                executable_process_configuration=ProcessConfiguration(
                    executable_path=PosixPath(cmd),
                    name=name,
                    monitor_process=False,
                    # is_googletest=True,
                    # local_report_path=self.paths.binary_test_logs_path,
                    environment_variables={
                        "LD_LIBRARY_PATH": "$LD_LIBRARY_PATH:/opt/vrte/lib"
                    },
                ),
            )
            rte.add_test(remote_test=rt1)

        # Run a tests with successful execution.
        # Check if returned files are available.
        rte.shuffle_tests_to_buckets(max_buckets=1)

        rte.run_tests()

        ssh.close()

        # Fetch a log file from the target using the pytatoo framework.
        with FsRemoteScp(connection_details) as scp_client:
            LOGGER.info("Downloading log files.")
            scp_client.download(
                Path("/opt/vrte/_test_reports/."),
                self.paths.binary_test_logs_path,
                skip_last_folder=True,
            )

    def run_new(self, connection_details):

        LOGGER.info("Running native gtests")

        rte: RemoteTestExecutor = (
            RemoteTestExecutorFactory()
            .with_test_definition_path(Path("test-list.yaml"))
            .with_connection(connection_details)
            .build()
        )

        rte.shuffle_tests_to_buckets(max_buckets=1)
        try:
            rte.run_tests()
        except RuntimeError:
            LOGGER.info("Some tests failed")

    def find_repo_root(self, path: str) -> str:
        """
        Find the root of a git repository by searching for ".git" in parent
        directories
        :param str path: absolute path to start searching from
        """
        for i in Path(path).parents:
            git_dir = i.joinpath(".git")
            if git_dir.exists():
                return i
        return ""

    def testbench_host_bt(self):
        host_bt_search_path = os.path.join(
            self.find_repo_root(os.getcwd()),
            "tests", "VRTE_BT", "**", "run_on_host.sh")
        files = glob.glob(host_bt_search_path, recursive=True)
        for f in files:
            LOGGER.info('Executing "%s"', f)
            with subprocess.Popen(
                    ["bash", f], stdout=subprocess.PIPE, stderr=subprocess.STDOUT
            ) as out:
                out.communicate()
                exit_code = out.wait()
                LOGGER.info('Finished with exit_code "%d"', exit_code)

    def parse_test_results(self, report_dir: str):
        """
        Parse test results using GTestParse

        :param str report_dir: test report directory
        """

        # If there's a xfail_list.csv file in the test directory
        # use GTestParse to parse test results
        xfail_list_file_path = os.path.join(Path.cwd(), "xfail_list.csv")
        if os.path.isfile(xfail_list_file_path):
            gtest_parser = GTestParse()
            xpectedtofail = gtest_parser.csv_read(xfail_list_file_path)

            # The xfail list csv is a list of rows, with each row's first
            # element being the filename of the test
            # We can iterate over the rows, and capture all of the file names
            files_with_xfail_results = []
            for row in xpectedtofail:
                file_name = row[0]
                if file_name not in files_with_xfail_results:
                    # We haven't already parsed this file,
                    # add it to the list so we don't parse it again
                    files_with_xfail_results.append(file_name)

                    # Make sure that the file exists in the test report
                    # directory before parsing it
                    if os.path.isfile(os.path.join(report_dir, file_name)):
                        status = gtest_parser.xml_parse(
                            report_dir + "/", file_name, xpectedtofail
                        )
                        LOGGER.info(f"Parsed test for {file_name}"
                                    f"with status {status}")
                    else:
                        LOGGER.error(
                            "Could not find test result file for '"
                            + file_name
                            + "' in '"
                            + report_dir
                            + "' even though it's in the xfail list"
                        )

    def custom_arguments(self):
        """Custom argument handler."""
        self.arguments.add_argument(
            "w",
            "wait",
            help="wait for key press before terminating QEMU",
            action="store_true",
        )
        self.arguments.add_argument(
            "d",
            "dry-run",
            help="Start the image but don't run any tests",
            action="store_true",
        )

    def execute(self):
        """Run method."""
        LOGGER.info("Running STR binary tests.")

        # Target info is not used here, just added for demo purposes.
        target_info = self.variant_data.target_info
        LOGGER.info(
            "OS: %s v%s",
            target_info.operating_system.name,
            target_info.operating_system.version,
        )
        LOGGER.info("Architecture: %s", target_info.architecture)

        # Create log-files directories from scratch using the pytatoo framework
        FsLocal.create_directory(self.paths.binary_test_logs_path)

        # Copy over the qcow2 image so that the original qcow2 stays unchanged.
        LOGGER.info("Copy qcow2 image.")
        shutil.copy(
            self.paths.cwd.joinpath("qemu-disk.qcow2"),
            self.paths.cwd.joinpath("qemu-disk-bt-tmp.qcow2"),
        )

        # Define connection details using the pytatoo framework.
        connection_details: ConnectionDetails = (
            ConnectionDetailsFactory()
            .with_name("qemu")
            .with_hostname("127.0.0.1")
            .with_port(2210)
            .with_credentials_from_variants()
            .build()
        )

        # Start a QEMU target using the pytatoo framework.
        LOGGER.info("Starting Qemu instance.")
        qemu: QemuCtrl = QemuCtrl("qemu-config.json")
        qemu.start()

        # Install devtools such as Valgrind
        self.install_devtools(connection=connection_details)

        if self.arguments.get_argument("dry_run"):
            LOGGER.info("QEMU Image started")
        else:
            # Open SSH connection to the qemu

            # Run old tests
            self.run_cmd(connection_details)

            # Run new tests
            self.run_new(connection_details)

            self.testbench_host_bt()

            self.parse_test_results(str(self.paths.binary_test_logs_path))

        if self.arguments.get_argument("wait") or self.arguments.get_argument(
                "dry_run"
        ):
            input("Press Enter to terminate QEMU ...")


if __name__ == "__main__":
    FcBlueprintRunBinaryTests().ara_dev_execute()