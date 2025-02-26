# @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

# execute the binary tests - script must be executed in the folder where it is located

import os
import sys
import logging
import shutil
import time
from pathlib import Path
from pytatoo import ConnectionDetails, ConnectionDetailsFactory, PytestRunner, QemuCtrl, RunBinaryTest, SshClient
sys.path.append("./pytest/")
import lib.dia_startup_watcher as startup_watcher
import lib.utils as utils
from netconfig import netConfig

LOGGER: logging.Logger = logging.getLogger(__name__)

class DiaRunBinaryTests(RunBinaryTest):
    """ Execute binary tests implementation. """

    def custom_arguments(self):
        """ Custom argument handler. """
        self.arguments.add_argument('w', 'wait', help='wait for key press before terminating QEMU', action='store_true')
        self.arguments.add_argument('a', 'pytestArgs', help='additional args to pytest', default='')
        self.arguments.add_argument('p', 'pytestFileOrFolder', help='pytest file or folder to execute (path relative to location of this script)',
                                    default='pytest/BT')

    def execute(self):
        """ Run method. """
        LOGGER.info('Running DIA binary tests.')

        # target info
        target_info = self.variant_data.target_info
        LOGGER.info('OS: %s v%s', target_info.operating_system.name, target_info.operating_system.version)
        LOGGER.info('Architecture: %s', target_info.architecture)

        pytest_args: str = self.arguments.get_argument('pytestArgs')
        if pytest_args == '':
            # -x : stop on 1st failing test
            pytest_args = '-v -x'
        LOGGER.info('pytest arguments: %s', pytest_args)

        # copy over the qcow2 image, that the original qcow2 stays unchanged
        shutil.copy(self.paths.cwd/'qemu-disk.qcow2', self.paths.cwd/'qemu-disk-bt-tmp.qcow2')

        # start target (QEMU)
        qemu = QemuCtrl("qemu-config.json")
        # We use the start_raw() API to start QEMU instead of start().
        # start() API starts and controls QEMU using pexpect.
        # This had some problems while executing ecu-reset use cases on Linux target.
        # For more info please refer to Problem WI #27334.
        qemu.start_raw()

        # Wait for ssh_client connection to be established to determine startup of qemu
        connection_details: ConnectionDetails = ConnectionDetailsFactory() \
            .with_name('bt_run') \
            .with_hostname_port(netConfig.ipAddress, netConfig.sshPort) \
            .with_credentials_from_variants() \
            .build()
        ssh_client = SshClient(connection_details=connection_details)
        attempt_ctr = 0
        startup_done = False
        while attempt_ctr < 5:
            try:
                ssh_client.connect()
                LOGGER.info('Qemu startup successful.')
                ssh_client.close()
                startup_done = True
                break
            except:
                attempt_ctr += 1
            LOGGER.info('Still waiting for Qemu to start.')
            time.sleep(5)
        if not startup_done:
            LOGGER.info('Qemu startup failed. Please see qemu.log for more information.')
            RESULT = os.system(f"cp execution_error.xml {self.paths.binary_test_report_path}")
            LOGGER.info('cp execution_error.xml returned value: {RESULT}')
            sys.exit(0)

        RESULT_1 = 0
        RESULT_2 = 0

        # Wait until rb-dm is ready
        LOGGER.info("=> Wait until rb-dm and test apps are ready.")
        binaries_started = startup_watcher.waitForStartupOfSwBinUnderTest(ssh_client)

        if binaries_started:
            LOGGER.info("rb_dm and test apps started. Starting tests.")

            # Execute BTs
            # increase it for developing purposes (check stability), default should be 1
            ROUNDS = 1
            for i in range(ROUNDS):
                LOGGER.info(f"=> Execute BTs (round {i+1} of {ROUNDS})")

                try:
                    report_xml_file = self.paths.binary_test_report_path / Path(str(self.paths.cwd.stem) + "_BT_report.xml")
                    report_html_file = self.paths.binary_test_report_path / Path(str(self.paths.cwd.stem) + "_BT_report.html")
                    pytest_file_or_folder = self.arguments.get_argument('pytestFileOrFolder')
                    PytestRunner.execute(f'{pytest_args} --junitxml={report_xml_file} --html={report_html_file} {pytest_file_or_folder}')
                except Exception as ex:
                    LOGGER.warning('Test failed: %s', ex)
                    RESULT_1 = 1
                    break

            # Copy html logs
            RESULT_2 = os.system("mkdir -p /tmp/logfiles")
            LOGGER.info('mkdir -p /tmp/logfiles returned value: {RESULT_2}')
            if RESULT_2 == 0:
                LOGGER.info("=> Get the logfiles from Docker")
                RESULT_2 = os.system("cp -r /tmp/logfiles _test_reports/bt_logs")
                LOGGER.info(f'copy html logs returned value: {RESULT_2}')

        else:
            LOGGER.info("Failed to start all the required binaries. Copy logs and exit")

        # Shutdown rb-dm and test apps before copying the logs
        if not self.arguments.get_argument('wait'): # let the rb-dm and test apps running for developer analysis purposes if wait option is activated
            LOGGER.info("=> Shutdown rb-dm and test apps.")
            apps_to_kill = [ "rb-dm", "RbdiagServiceValidationTestApp", "RbdiagUdsservicesTestApp", "RbdiagEventmanagementTestApp" ]
            if target_info.operating_system.name == 'Neutrino':
                command = "slay -f "
            else:
                command = "killall "
            for app in apps_to_kill:
                ssh_cmd = command + app
                LOGGER.info('Executing: %s', ssh_cmd)
                utils.exec_ssh_command_blocking( ssh_client, ssh_cmd )
            time.sleep(3) # wait for applications to shutdown

        # Fetch the test logs from the target.
        LOGGER.info("=> Get the logfiles from the Target")
        os.system(f"mkdir -p {self.paths.binary_test_logs_path}")
        try:
            utils.scp_download(ssh_client,
                            '/tmp',
                            self.paths.binary_test_logs_path,
                            r'*.log')
        except Exception as ex:
            LOGGER.exception('Failed to copy logs from /tmp.')

        try:
            utils.scp_download(ssh_client,
                            '/opt/vrte/dia-diagnostic-manager/per/var',
                            self.paths.binary_test_logs_path,
                            recursive=True)
        except Exception as ex:
            LOGGER.exception('Failed to copy per data.')

        try:
            utils.scp_download(ssh_client,
                            '/opt/vrte/dia-diagnostic-manager/logs',
                            self.paths.binary_test_logs_path,
                            recursive=True)
        except Exception as ex:
            LOGGER.exception('Failed to copy logs from DM logs dir.')

        if ((not binaries_started) or (RESULT_1 != 0) or (RESULT_2 != 0)):
            LOGGER.info("Execution failure")
            RESULT = os.system(f'cp execution_error.xml {self.paths.binary_test_report_path}')
            LOGGER.info(f'cp execution_error.xml returned value: {RESULT}')

        if self.arguments.get_argument('wait'):
            input('Press Enter to terminate QEMU ...')

if __name__ == '__main__':
    DiaRunBinaryTests().ara_dev_execute()
