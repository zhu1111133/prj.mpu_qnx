# @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

# execute the unit tests - script is located and executed in the "_ut" folder

import logging
from pathlib import Path
import shutil

from pytatoo import ConnectionDetails, ConnectionDetailsFactory, FsRemoteScp, QemuCtrl, RunUnitTest, SshClient

LOGGER: logging.Logger = logging.getLogger(__name__)

class DiaRunUnitTests(RunUnitTest):

    def custom_arguments(self):
        """ Custom argument handler. """
        self.arguments.add_argument('w', 'wait', help='Wait for key press before terminating QEMU.', action='store_true')

    def execute(self):
        """ Run method. """
        LOGGER.info('Running DIA unit tests.')

        # Copy over the qcow2 image, that the original qcow2 stays unchanged.
        shutil.copy(self.paths.cwd.joinpath('qemu-disk.qcow2'), self.paths.cwd.joinpath('qemu-disk-ut-tmp.qcow2'))

        # Start target system using QEMU.
        qemu = QemuCtrl("qemu-config.json")
        qemu.start()

        # Create connection details for QEMU.
        connection_details: ConnectionDetails = ConnectionDetailsFactory() \
            .with_name('qemu') \
            .with_hostname_port('localhost', 2210) \
            .with_credentials_from_variants() \
            .build()

        # Run the unit tests using the pytatoo framework's machine client.
        ssh_client: SshClient = SshClient(connection_details=connection_details)
        with ssh_client:
            LOGGER.info('Executing ./run_all_ut_batches.sh')
            exit_status, stdout, _ = ssh_client.exec_command_blocking('(cd /opt/vrte/share/test && ./run_all_ut_batches.sh)')
            LOGGER.info('Command returned:')
            LOGGER.info(stdout)
            if exit_status != 0:
                LOGGER.error('Test execution failed. Exit code: %s', exit_status)

        # Fetch the test reports from the target.
        with FsRemoteScp(ssh_client) as scp_client:
            LOGGER.info('Downloading unit test reports.')
            scp_client.download(remote_path=Path('/opt/vrte/share/test/ut'),
                                local_path=self.paths.unit_test_report_path,
                                file_filter=r'\.(txt|xml)$',
                                recursive=False,
                                skip_last_folder=True)

        if self.arguments.get_argument('wait'):
            input('Press Enter to terminate QEMU ...')

if __name__ == '__main__':
    DiaRunUnitTests().ara_dev_execute()
