# @copyright 2022-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

# execute the component tests - script is located and executed in the "_ct" folder

import os
import logging
import shutil
import time
from pathlib import Path
from pytatoo import ConnectionDetails, ConnectionDetailsFactory, FsRemoteScp, QemuCtrl, RunComponentTest, SshClient
import lib.dia_startup_watcher as startup_watcher

LOGGER: logging.Logger = logging.getLogger(__name__)

class DiaRunComponentTests(RunComponentTest):

    def custom_arguments(self):
        """ Custom argument handler. """
        self.arguments.add_argument('w', 'wait', help='Wait for key press before terminating QEMU.', action='store_true')

    def execute(self):
        """ Run method. """
        LOGGER.info('Running DIA component tests.')

        # target info
        LOGGER.info('OS: %s v%s', self.variant_data.target_info.operating_system.name, self.variant_data.target_info.operating_system.version)
        LOGGER.info('Architecture: %s', self.variant_data.target_info.architecture)

        # copy over the qcow2 image, that the original qcow2 stays unchanged
        shutil.copy(self.paths.cwd / 'qemu-disk.qcow2', self.paths.cwd / 'qemu-disk-ct-tmp.qcow2')

        # start target (QEMU)
        qemu = QemuCtrl("qemu-config.json")
        qemu.start()

        # Create connection details for QEMU.
        connection_details: ConnectionDetails = ConnectionDetailsFactory() \
            .with_name('qemu') \
            .with_hostname_port('localhost', 2210) \
            .with_credentials_from_variants() \
            .build()

        # Run the component tests using the pytatoo framework's machine client.
        ssh_client: SshClient = SshClient(connection_details=connection_details)
        with ssh_client:
            exit_status, stdout, _ = ssh_client.exec_command_blocking('(cd /opt/vrte/share/test && ./run_all_ct_batches.sh)')
            LOGGER.info('Command returned:')
            LOGGER.info(stdout)
            if exit_status != 0:
                LOGGER.error('Test execution failed. Exit code: %s', exit_status)

        # Fetch the test reports from the target.
        with FsRemoteScp(ssh_client) as scp_client:
            LOGGER.info('Downloading component test reports.')
            scp_client.download(remote_path=Path('/opt/vrte/share/test/ct'),
                                local_path=self.paths.component_test_report_path,
                                file_filter='\\.(txt|xml)$',
                                recursive=False,
                                skip_last_folder=True)

        # Wait until rb-dm is ready
        LOGGER.info('Wait until rb-dm is ready.')
        startup_watcher.waitForRbDmStartupMsg(ssh_client)

        # Execute CTs
        LOGGER.info('Shutdown rb-dm.')
        check_for_rb_dm_cmd = ''
        if self.variant_data.target_info.operating_system.name == 'Neutrino':
            check_for_rb_dm_cmd = 'pidin -f n | grep -q rb-dm'
            with ssh_client:
                exit_status, _, _ = ssh_client.exec_command_blocking('slay rb-dm')
            LOGGER.info('1st. slay rb-dm returned value: %s  (number processes successfully slayed)', exit_status)
        else:
            check_for_rb_dm_cmd = 'pidof rb-dm > /dev/null'
            with ssh_client:
                exit_status, _, _ = ssh_client.exec_command_blocking('kill $(pidof rb-dm)')
            LOGGER.info('kill $(pidof rb-dm) returned value: %s', exit_status)

        LOGGER.info('Sleep up to 30s to let the rb-dm time for shutting down')
        rbDmSlayError = True
        timeout = 30 # seconds
        for _ in range(timeout):
            print('.', end = '')
            with ssh_client:
                exit_status, _, _ = ssh_client.exec_command_blocking(check_for_rb_dm_cmd)
            if exit_status != 0:
                rbDmSlayError = False
                print('')
                LOGGER.info('rb-dm is shut down.')
                os.system(f'touch {self.paths.component_test_logs_path}/rb_dm_shutdown.log')
                break
            time.sleep(1)
        if rbDmSlayError:
            print('')
            LOGGER.error('Error shutting down rb-dm!')
            os.system(f'cat "Error shutting down rb-dm!" > {self.paths.component_test_logs_path}/rb_dm_shutdown.log')

        # Fetch the test logs from the target.
        with FsRemoteScp(ssh_client) as scp_client:
            LOGGER.info('Downloading component test reports.')
            scp_client.download(remote_path=Path('/tmp'),
                                local_path=self.paths.component_test_logs_path,
                                file_filter=r'\.(log|json|csv)$',
                                recursive=False,
                                skip_last_folder=True)

        LOGGER.info('Analyze rb_dm1.log and rb_dm2.log with logAnalyzer script')
        result = os.system(f'python3 -O logAnalyzer/testPlugins.py -i {self.paths.component_test_logs_path} --name1 rb_dm1.log --name2 rb_dm2.log > {self.paths.component_test_logs_path}/rb_dm_logAnalysis.log')
        LOGGER.info('logAnalyzer returned value: %s', result)

        if result != 0:
            LOGGER.error('ERROR: logAnalyzer found errors while startup-/shutdown test (see rb_dm_logAnalysis.log).')
            LOGGER.info('Dump of rb_dm_logAnalysis.log:')
            result_CatlogAnalysis = os.system(f'cat {self.paths.component_test_logs_path}/rb_dm_logAnalysis.log')
            LOGGER.info('cat rb_dm_logAnalysis.log returns value: %s', result_CatlogAnalysis)

            LOGGER.error('Execution failure')
            result = os.system(f'cp execution_error.xml {self.paths.component_test_report_path}')
            LOGGER.info('cp execution_error.xml returned value: %s', result)
        else:
            result = os.system(f'mv {self.paths.component_test_logs_path}/Plugins_CT_report.xml {self.paths.component_test_report_path}')
            LOGGER.info(f'mv {self.paths.component_test_logs_path}/Plugins_CT_report.xml returned value: %s', result)

        if self.arguments.get_argument('wait'):
            input('Press Enter to terminate QEMU ...')


if __name__ == '__main__':
    DiaRunComponentTests().ara_dev_execute()
