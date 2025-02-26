""" Example showing how to run binary tests using the pytatoo framework.

    The binary tests are located and executed in the "_bt" folder.
"""
# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2023. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import logging
import shutil
from pathlib import Path

from pytatoo import (
    ConnectionDetails,
    ConnectionDetailsFactory,
    FsLocal,
    FsRemoteScp,
    PytestRunner,
    QemuCtrl,
    RunBinaryTest,
    SshClient
)

LOGGER: logging.Logger = logging.getLogger(__name__)


class ExmRunBinaryTests(RunBinaryTest):
    """ Execute binary tests implementation. """

    def custom_arguments(self):
        """ Custom argument handler. """
        self.arguments.add_argument('w', 'wait', help='wait for key press before terminating QEMU', action='store_true')

    def execute(self):
        """ Run method. """
        LOGGER.info('Running EXM binary tests.')

        # Target info is not used here, just added for demo purposes.
        target_info = self.variant_data.target_info
        LOGGER.info('OS: %s v%s', target_info.operating_system.name, target_info.operating_system.version)
        LOGGER.info('Architecture: %s', target_info.architecture)

        # Create log- and report files directories from scratch using the pytatoo framework.
        FsLocal.create_directory(self.paths.binary_test_logs_path)
        FsLocal.create_directory(self.paths.binary_test_report_path)

        # Copy over the qcow2 image so that the original qcow2 stays unchanged.
        LOGGER.info('Copy qcow2 image.')
        shutil.copy(self.paths.cwd.joinpath('qemu-disk.qcow2'), self.paths.cwd.joinpath('qemu-disk-bt-tmp.qcow2'))

        # Define connection details using the pytatoo framework.
        connection_details: ConnectionDetails = ConnectionDetailsFactory() \
            .with_name('qemu') \
            .with_hostname('127.0.0.1') \
            .with_port(2210) \
            .with_credentials_from_variants() \
            .build()

        # Start a QEMU target using the pytatoo framework.
        LOGGER.info('Starting Qemu instance.')
        qemu: QemuCtrl = QemuCtrl('qemu-config.json')
        qemu.start()

        # Create an instance of SshClient using ConnectionDetails.
        client = SshClient(connection_details=connection_details)
        client.connect()

        # Execute the command by using `exec_command_blocking` method.
        exit_code, stdout, stderr = client.exec_command_blocking('sleep 1 && echo "abc" && sleep 2 && echo "def" >&2', timeout=10)
        LOGGER.info('Exit code: %s', exit_code)
        LOGGER.info('Blocking stdout: %s', stdout)
        LOGGER.info('Blocking stderr: %s', stderr)

        # Execute the command by using `exec_command_non_blocking` method.
        stdin, stdout, stderr = client.exec_command_non_blocking('sleep 1 && echo "non-blocking" && sleep 2 && echo "Test" >&2')
        LOGGER.info('Non-blocking stdin: %s', stdin)
        LOGGER.info('Non-blocking stdout: %s', stdout)
        LOGGER.info('Non-blocking stderr: %s', stderr)

        # Once target is up and running execute the tests located in test_EXM_BTs.py using pytest.
        PytestRunner.execute_ini(Path().cwd().joinpath('..', 'pytest_bt.ini'))
        # Additionally you cann provide arguments for e.g. selecting marked tests.
        # PytestRunner.execute_ini(Path().cwd().joinpath('..', 'pytest_bt.ini'), additional_args='-m longrunning')

        # Fetch a log file from the target using the pytatoo framework.
        # with FsRemoteScp(connection_details) as scp_client:
            # LOGGER.info('Downloading log file.')
            # scp_client.download(Path('/tmp/*.log'), self.paths.binary_test_logs_path)

        if self.arguments.get_argument('wait'):
            input('Press Enter to terminate QEMU ...')


if __name__ == '__main__':
    ExmRunBinaryTests().ara_dev_execute()
