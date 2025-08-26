# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

from pytatoo.machine_config import MachineConfig
from pytatoo.machine_client import MachineClient
from pytatoo.app_config import AppConfig
from pytatoo.file_interface_scp import FileInterfaceScp
from pytatoo.dlt_receive import DltReceive
from pytatoo.qemu_ctrl import QemuCtrl
from typing import List, Dict
import time
from dataclasses import dataclass
import enum
import os
import re
import logging
import shutil
from pathlib import Path
import signal
import pytest
import json
import unittest
from datetime import datetime
import re

@dataclass
class ExampleAppConfig:
    ''' Configuration of an example app '''

    binary_name: str
    process_identifier: str
    ecucfg_subfolder: str
    sync_trace: str = None
    log_app_id: str = None

class ExampleApp(enum.Enum):
    '''
    Configuration of the example app
    '''

    EXAMPLE_APP         = ExampleAppConfig('ara-exampleapp',    'rb_stm_example_app',            'ara_exampleapp',  'EAPP: startup complete',  "EAPP")
    DIAG_MOCK           = ExampleAppConfig('ara-diagapp',       'rb_stm_diag_mockapp',           'ara_diagapp',     'DIAC: startup complete',  "DIAC")
    UCM_MOCK            = ExampleAppConfig('ara-urproxyapp',     'rb_stm_updaterequest_mockapp',  'ara_urproxyapp',  'UPRP: startup complete',  "UPRP")
    DIAGMONITOR_MOCK    = ExampleAppConfig('ara-diagmonapp',    'rb_stm_diagmonitor_mockapp',    'ara_diagmonapp',  'DIAM: startup complete',  "DIAM")
    ECURESET_MOCK       = ExampleAppConfig('ara-ecureqapp',     'rb_stm_ecuresetclient_mockapp', 'ara_ecureqapp',    'ECUR: startup complete', "ECUR")
    PHMRECOVERY_MOCK    = ExampleAppConfig('ara-phmapp',        'rb_stm_phmrecovery_mockapp',    'ara_phmapp',       None,                     "PHMR")

class TraceMethod(enum.Enum):
    DLT     = 0,
    LOGFILE = 1

class DLT(DltReceive):
    '''
    Class is for wraping Dltreceive
    Get traces by handling logfile instead of using Dlt
    '''

    def __init__(self, machine_config : MachineConfig, dlt_port : int) -> None:
        self.machine_config = machine_config
        self.dlt_port       = dlt_port
        self.log            = logging.getLogger(self.__class__.__name__)
        self.client         = MachineClient(self.machine_config)
        # Timeout: 120 seconds      This is the maximum amount of time between receiving DLT traces.
        #                           If the timeout exceeds, the DltReceive object will stop reading.
        # Connect Retries: 6000     This is the amount of retries for the initial connection (6000 retries -> 600 seconds)
        super().__init__(host = machine_config.ip, port=self.dlt_port, timeout=120, connect_retries=6000)

    def get_messages_dlt(self) -> list:
        '''
        Get traces from Dltreceive
        '''

        DltMessageList = self.get_messages()
        traces = list()
        for m in DltMessageList:
            traces.append(f'{m.get_local_timestamp_time()} {m.get_apid()} {m.get_ctid()} {m.get_loglevel()} {m.get_payload_as_string()}\n')
        return traces

    def get_messages_logfile(self) -> list:
        '''
        Get traces from logfile
        '''

        stdout, _, _ = self.client.execute(f'cat /tmp/*.traces')
        return sorted(stdout)

@pytest.mark.usefixtures('logs_dir')
class TestCase(unittest.TestCase):
    '''
    Base class for STM test cases.


    Usage
    ----------------
    Create a subclass that makes use of the assert_* methods.

    class MyTest(utils.TestCase):
        def test_001(self):
            self.assert_trace('StartupFinished')


    Assertions
    ----------------
    The assert_* methods will make sure that your test case fails, if the test
    system did not work as epxected. There is no need for additional error handling in the script.

    assert_trace(message)       ... Check that a DLT trace was sent.
    assert_execute(command)     ... Run a command on the image and check the return code.
    assert_process(identifier)  ... Check that given process is running
    assert_dlt_connection()      ... Check that the dlt connection is established

    assert_shutdown()           ... Wait for the qemu instance to be terminated completely.
    assert_restart()            ... Wait for the qemu instance to be terminated and then restarted.
    assert_stopped()            ... Check that the qemu instance terminated.


    Helper
    ----------------
    shutdown()                  ... Perform 'Shutdown' on the target.
    restart()                   ... Perform 'Restart' on the target.
    download(src, dst)          ... Download a file from the qemu instance.
    start_app(app)              ... Start an STM example app.
    fail(message)               ... Print an error message and let the test case fail.


    Log Files
    ----------------
    Every test will create the following log files.

    (N is depending on how many restarts the test case has)
    - <TestName>/dlt.txt.[0-N]
    - <TestName>/exm.log.[0-N]
    - <TestName>/exm-err.log.[0-N]
    - <TestName>/qemu.log.[0-N]

    When a test failed, the qemu image will be copied as well for a post-mortem analysis.
    - <TestName>/qemu-disk.qcow2
    '''

    qemu_config = 'qemu-config.json'
    host = 'localhost'
    username = 'root'
    password = 'root'
    backup_root_fs = "rfs-backup-snapshot.qcow2"
    backup_qcow2 = "backup-snapshot.qcow2"
    snapshot_name_file = "snapshot-created"
    traces = list()
    trace_method = TraceMethod.LOGFILE

    # Named pipes base path
    np_base = '/opt/vrte/share/test/stm'

    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)
        self.log = logging.getLogger(self.__class__.__name__)

        # Load settings from qemu-config.json
        with open(self.qemu_config, 'r') as file:
            config = json.load(file)
            self.qemu_disk_file_name = config['qemu']['disk_image']
            self.qemu_log_file_name = config['qemu']['logfile']
            for port_config in config['qemu']['host_qemu_network']['port_forwarding']:
                if port_config['description'] == 'SSH':
                    self.ssh_port = port_config['host_port']
                elif port_config['description'] == 'DLT':
                    self.dlt_port = port_config['host_port']
            if config['qemu']['enable_kvm'] and not os.path.exists('/dev/kvm'):
                raise RuntimeError('Trying to run qemu with kvm enabled, but the system does not support it!')

        self.machine_config = MachineConfig({
            'name': 'qnx-machine-01',
            'ip': self.host,
            'port': self.ssh_port,
            'username': self.username,
            'password': self.password,
        })

        # Read domain from domain_profile.txt
        with open('domain_profile.txt', 'r') as file:
            self.domain = file.read()

    def setUp(self):
        '''
        Setup method called before every test case.

        The setup will start a fresh copy of the Qemu image and start
        the DLT client.
        '''

        self.log.info(f'qemu_disk_file_name: "{self.qemu_disk_file_name}", qemu_log_file_name: "{self.qemu_log_file_name}", ssh_port: {self.ssh_port}, dlt_port: {self.dlt_port}, domain: {self.domain}')

        self.qemu = QemuCtrl(self.qemu_config)

        self.next_trace_idx = 0
        self.restart_counter = 0  # Number of times the Qemu image was restarted.

        # Concatenate classname and test method name to a test case name.
        self.name = self.__class__.__name__ + '/' + self._testMethodName

        self.log.info('SetUp ' + self.name)

        # Specify base directory for log files of this test case.
        self.logs_base_dir = self.logs_dir + '/' + self.name

        # Clear all old log files, so that they are not mistakenly interpreted
        # as from this run.
        self.__clear_logs()

        # Create output directory for logs.
        os.makedirs(self.logs_base_dir, exist_ok=True)

        # Start Qemu instance
        if os.path.exists(self.snapshot_name_file):
            with open(self.snapshot_name_file, 'r') as file:
                self.qemu.drive_cmd = file.read()
            self.log.info('Start startup-snapshot')
            if self.domain == "VRTEonLinux":
                self.log.info('Revert original root_fs image')
                # get rfs image name from drive_cmd
                if matches := re.findall('rfs.+?qcow2', self.qemu.drive_cmd):
                    shutil.copyfile(self.backup_root_fs, matches[0])
            elif self.domain == "VRTEonQNX":
                self.log.info('Revert original qcow2 image')
                if os.path.exists(self.backup_qcow2):
                    shutil.copy(self.backup_qcow2, self.qemu_disk_file_name)
            self.qemu.start_snapshot('startup-snapshot')
        else:
            # start qemu normally and create the snapshot
            shutil.copy('qemu-disk.qcow2', self.qemu_disk_file_name)
            self.qemu.start()
            self.create_snapshot()

        # Make sure rb-exmd, rb-dltd, and rb-stm are running before starting the test case.
        # Since failures in setUp() will not result in a call to tearDown() we
        # have to call it manually here
        try:
            self.assert_process('rb-exmd')
            self.assert_process('rb-dltd')

            # Start DLT client
            self.dlt = DLT(machine_config=self.machine_config, dlt_port=self.dlt_port)
            self.dlt.start_trace()

            self.assert_process('rb-stm')
        except Exception:
            self.tearDown()
            raise

    def tearDown(self):
        '''
        Teardown method called after every test case.
        '''

        self.dlt.stop_trace()

        self.__fetch_local_logs()

        if self.qemu.qemu.isalive():
            # Print useful information for debugging.
            if self.domain == 'VRTEonQNX':
                stdout, _, _ = self.execute('pidin')
                with open(f'{self.logs_base_dir}/pidin.txt.{self.restart_counter}', 'w') as log_file:
                    log_file.write('\n'.join(stdout))

                stdout, _, _ = self.execute('slog2info')
                with open(f'{self.logs_base_dir}/slog2info.txt.{self.restart_counter}', 'w') as log_file:
                    log_file.write('\n'.join(stdout))
            elif self.domain == 'VRTEonLinux':
                stdout, _, _ = self.execute('ps')
                with open(f'{self.logs_base_dir}/ps.txt.{self.restart_counter}', 'w') as log_file:
                    log_file.write('\n'.join(stdout))

                stdout, _, _ = self.execute('journalctl -u vrte-init')
                with open(f'{self.logs_base_dir}/journalctl-init.txt.{self.restart_counter}', 'w') as log_file:
                    log_file.write('\n'.join(stdout))

                stdout, _, _ = self.execute('journalctl -u vrte-start')
                with open(f'{self.logs_base_dir}/journalctl-start.txt.{self.restart_counter}', 'w') as log_file:
                    log_file.write('\n'.join(stdout))

            self.__fetch_remote_logs()

            # Check for core dumps and download them.
            if self.domain == 'VRTEonQNX':
                stdout, _, _ = self.execute('ls -l /dev/shmem')
                if '.core' in '\n'.join(stdout):
                    scp = FileInterfaceScp(self.machine_config)
                    scp.download('/dev/shmem/', f'{self.logs_base_dir}/', file_filter='.core')
                    self.fail('Core file found')
            elif self.domain == 'VRTEonLinux':
                stdout, _, _ = self.execute('ls -l /dev/shm')
                if 'core.' in '\n'.join(stdout):
                    scp = FileInterfaceScp(self.machine_config)
                    scp.download('/dev/shm/', f'{self.logs_base_dir}/', file_filter='core.')
                    self.fail('Core file found')

        # Kill qemu image
        self.qemu.stop()
        del self.qemu
        del self.dlt

    def create_snapshot(self):
        '''
            Create snapshot for test case.
        '''
        self.qemu.create_snapshot('startup-snapshot')
        with open(self.snapshot_name_file, 'w') as snapshot_lock:
            snapshot_lock.writelines(self.qemu.drive_cmd)
        if self.domain == "VRTEonLinux":
            self.log.info('Backup rfs image')
            if os.path.exists(os.path.basename(self.qemu.temp_root_fs)):
                self.log.info("Create rfs image " + os.path.basename(self.qemu.temp_root_fs))
                os.system("rm -rf " + self.backup_root_fs)
                shutil.copy(os.path.basename(self.qemu.temp_root_fs), self.backup_root_fs)
        elif self.domain == "VRTEonQNX":
            self.log.info('Backup qcow2 image')
            if os.path.exists(self.qemu_disk_file_name) and os.path.exists(self.backup_qcow2):
                os.remove(self.backup_qcow2)
                shutil.copy(self.qemu_disk_file_name, self.backup_qcow2)
        self.log.info('Save snapshot successfully')

    def start_app(self, app : ExampleApp, args : List[str] = [], env : Dict[str, str] = {}, timeout : int = 60):
        '''
        Start an STM example app.

        Example:
            self.start_app(utils.ExampleApp.UCM_MOCK)
            self.execute('echo "1" > /tmp/StartUpdateSession')

        :param app:                 An application from the ExampleApp enum.
        :param args:                List of arguments for the example app binary.
        :param env:                 Additional environment variables for the app.
        :param timeout:             Timeout in seconds for the app startup.
        '''

        self.log.info(f'Starting app "{app}" ...')

        app_config = AppConfig.from_dict({
            'name': app.value.binary_name,
            'exePath': '/opt/vrte/share/test/stm-app-example-apps/bin/' + app.value.binary_name,
            'srcPath': '',
            'tgtPath': '/opt/vrte/share/test/stm-app-example-apps/bin/',
            'args': args,
            'env': {
                'LD_LIBRARY_PATH': '/opt/vrte/lib',
                'LOGTRACEDEFAULTLOGLEVEL': 'info',
                'LOGTRACELOGMODE': 'network',
                'PROCESSIDENTIFIER': app.value.process_identifier,
                'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/share/test/stm-app-example-apps/etc/ecu-cfg/' + app.value.ecucfg_subfolder + '/'
            },
        })

        if env:
            app_config.env.update(env)

        client = MachineClient(self.machine_config)
        pytatoo_app = client.create_app(app_config)
        pytatoo_app.start()

        if app.value.sync_trace:
            # We provide the start index manually, so that next_trace_idx is not overwritten and
            # the caller of start_app() can check for the synchronization trace as well.
            self.assert_trace(app.value.sync_trace, start_index = self.next_trace_idx, timeout = timeout)

    def assert_execute(self, command : str, expected_exit_status : int = 0, print_stdout : bool = False):
        '''
        Execute a command inside the Qemu image.

        :param command:                 The command to be executed.
        :param expected_exit_status:    The expected return code of the command.
        :param stdout:                  Whether stdout of the call shall be printed.

        If the command does not return the expected status, the testcase
        will fail.
        '''

        stdout, stderr, exit_status = self.execute(command)

        if (print_stdout) or (exit_status is not expected_exit_status):
            for line in stdout:
                self.log.info(line)
            for line in stderr:
                self.log.error(line)

        if exit_status != expected_exit_status:
            self.fail(f'{command} returned with exit status {exit_status}')

    def execute(self, command : str):
        '''
        Execute a command inside the Qemu image.

        :param command:                 The command to be executed.
        :return:                        stdout (list), stderror (list), exit_status
        '''

        self.log.info(command)
        client = MachineClient(self.machine_config)
        return client.execute(command)

    def assert_restart(self, timeout : int = 120):
        '''
        Handle restart of the Qemu image.

        :param timeout:     Seconds to wait for qemu to terminate
        '''

        self.log.info('Handling restart ...')

        self.dlt.stop_trace()

        # TODO: How to fetch files from already stopped system?
        # self.__fetch_remote_logs()

        # Store log files from previous system start.
        self.__fetch_local_logs()

        # Since we cannot synchronize stopping the DltReceive thread,
        # we delete the old instance and create a new one.
        del self.dlt

        self.restart_counter += 1
        self.next_trace_idx = 0
        self.traces = []

        # Wait for the initial command prompt output to ensure that the reboot is complete.
        if self.domain == 'VRTEonLinux':
            self.qemu.qemu.expect('qemux86-64 login:', timeout=timeout)
            self.qemu.qemu.sendline(self.username)
            self.qemu.qemu.expect(self.username + '@qemux86-64:~#', timeout=timeout)
        elif self.domain == 'VRTEonQNX':
            self.qemu.qemu.expect('Starting shell ... Have fun', timeout=timeout)
        else:
            self.fail(f'Unknown domain: "{domain}"')

        self.assert_process('rb-exmd')
        self.assert_process('rb-dltd')

        # Restart DLT client
        self.dlt = DLT(machine_config=self.machine_config, dlt_port=self.dlt_port)
        self.dlt.start_trace()

        self.assert_process('rb-stm')

    def assert_shutdown(self, timeout : int = 240):
        '''
        Wait for OS to shutdown

        :param timeout:     Seconds to wait for qemu to terminate.

        Testcase will fail if the system is not shutdown or rebooted after
        the timeout expired.
        '''

        if self.domain == 'VRTEonLinux':
            self.qemu.qemu.expect('reboot: Power down', timeout=timeout)
            self.assert_stopped(timeout)
        elif self.domain == 'VRTEonQNX':
            '''
            'Shutdown Complete' shows up when Trigger shutdown using '/sbin/shutdown -b', but it doesn't when using ExampleApp 'echo 'Shutfdown' > /tmp/machinestate_state'
            Comment the line below and find appropriate way later.
            '''
            # self.qemu.qemu.expect('Shutdown Complete', timeout=timeout)
            self.assert_stopped(timeout)
        else:
            self.fail(f'Unknown domain: "{domain}"')

    def restart(self):
        '''
        Perform 'Restart' on the Qemu instance.
        '''

        if self.domain == 'VRTEonLinux':
            self.qemu.qemu.sendline('/sbin/shutdown -r now')
        elif self.domain == 'VRTEonQNX':
            self.qemu.qemu.sendline('/sbin/shutdown')
        else:
            self.fail(f'Unknown domain: "{domain}"')

    def shutdown(self):
        '''
        Perform 'Shutdown' on the Qemu instance.
        '''

        if self.domain == 'VRTEonLinux':
            self.qemu.qemu.sendline('/sbin/shutdown -P now')
        elif self.domain == 'VRTEonQNX':
            self.qemu.qemu.sendline('/sbin/shutdown -b')
        else:
            self.fail(f'Unknown domain: "{domain}"')

    def assert_kill_process(self, process : str, timeout : int = 60):
        '''
        Send SIGTERM to a process.

        Note: This method can fail, when the process is immediately being restarted.

        :param process:     Process name
        :param timeout:     Timeout in seconds after which the process should have died.
        '''

        self.log.info(f'Killing "{process}" ...')

        client = MachineClient(self.machine_config)
        client.send_signal(process, signal.SIGTERM)

        self.assert_process(process = process, timeout = timeout, expect_running = False)

    def assert_trace(self, pattern : str, log_app_id: str = None, start_index : int = -1, timeout : int = 60, use_regex : bool = False):
        '''
        Wait for a DLT trace.

        :param pattern:     The pattern to search for in a DLT trace
        :param start_index: The index at which the lookup shall begin (0 is the first entry)
                            When not defined, it will begin searching at the last position
                            a previous call to assert_trace() stopped.
        :timeout:           Maximum seconds to wait for trace.

        When the trace was not received before the timeout exceeded,
        the test case will fail.

        When calling this method with a custom start_index, the stored index
        will not be reset.
        Example:
            assert_trace('foo')  # Searches from index 0 to x
            assert_trace('bar')  # Searches from index x to y
            assert_trace('foobar', 0)  # Searches from index 0
            assert_trace('oof')  # Searches from index y (where the assert_trace('bar') stopped)
        '''
        self.log.info(f'Waiting for trace "{pattern}" ...  (log-app-id: {"" if log_app_id == None else log_app_id }, (start-idx: {start_index}, timeout: {timeout}), use-regex: {use_regex}')

        retry_count = 0
        found = False
        index = start_index
        if index == -1:
            index = self.next_trace_idx

        while not found:
            while len(self.traces) > index and not found:
                if use_regex:
                    found = re.search(pattern, self.traces[index])
                    if found:
                        self.log.info(f'Found at index [{index}]: {self.traces[index]}')
                else:
                    found = pattern in self.traces[index]

                if log_app_id != None:
                    found &= log_app_id in self.traces[index]

                index += 1

            if not found:
                if self.trace_method == TraceMethod.DLT:
                    if not self.dlt.is_active():
                        if self.qemu.qemu.isalive():
                            self.fail('DLT client stopped unexpectedly')
                        else:
                            # DLT client closed expectedly.
                            self.log.info('DLT client stopped expectedly')
                            break

                retry_count += 1
                if retry_count >= timeout:
                    self.fail(f'Waiting for trace "{log_app_id} {pattern}" timed out.')
                if retry_count % 5 == 0:
                    index = 0
                self.traces = self.dlt.get_messages_logfile() if self.trace_method == TraceMethod.LOGFILE else self.dlt.get_messages_dlt()
                self.log.info(('[Logfile]' if self.trace_method == TraceMethod.LOGFILE else '[Dlt]') + ' Waiting for trace ...')
                time.sleep(1)

        if start_index == -1:
            self.next_trace_idx = index

    def get_message_of_trace(self, pattern : str):
        '''
        Get DltMessage that contain pattern
        This function do not check whether the trace is existed

        :param pattern:     The pattern to search for in a DLT trace

        '''
        for trace in self.traces:
            if pattern in trace:
                return trace

    def assert_period_between_traces(self, first_trace : str, last_trace : str, min : int or float, max : int or float):
        '''
        Check whether the time period between 2 traces satisfy greater than min and less than max

        This method search for 2 messages that contain 2 traces but do not check if the traces are existed or not
        Must be used after using assert_trace() for all the traces

        :param first_trace:     the first pattern for calculating the period
        :param last_trace:      the second pattern for calculating the period
        :param min:             under limitation of the period
        :param max:             upper limitation of the period

        '''

        time_start = self.get_message_of_trace(first_trace).split(' ')[2]
        time_final = self.get_message_of_trace(last_trace).split(' ')[2]
        period = (float(time_final) - float(time_start)) / 1000
        self.log.info(f"Period: {period} seconds")
        if period < min:
            self.fail(f'Period between traces is less than minimum requirement')
        if period > max:
            self.fail(f'Period between traces is greater than maximum requirement')

    def assert_trace_not_received(self, pattern):
        '''
        Check if the trace is found or not. If found, abort
        '''

        self.log.info(f'Expected not found "{pattern}" ...')
        # Get the first trace that matches the given pattern.
        if next((t for t in self.traces if pattern in t), None):
            # next() found such a trace.
            self.fail(f'Trace found unexpectedly "{pattern}"')

    def assert_process(self, process : str, timeout : int = 60, expect_running : bool = True):
        '''
        Wait until a process with given name is running.

        If the process is not running before timeout, the
        testcase will fail.

        :param process:         Process name
        :param timeout:         Timeout in seconds after which the test will abort.
        :param expect_running:  Expected status of the process.
                                Use False in order to check that a process is NOT running.
        '''

        self.log.info(f'Waiting for process "{process}" ...')

        client = MachineClient(self.machine_config)
        retry_count = 0
        while retry_count < timeout:
            # Find 'process' in the list of running processes
            running = bool(next((p for p in client.get_processes() if process in p.name), None))
            if running == expect_running:
                break
            retry_count += 1
            time.sleep(1)

        if retry_count >= timeout:
            self.fail(f'Waiting for process "{process}" timed out.')

    def assert_stopped(self, timeout : int = 120):
        '''
        Wait for the Qemu instance to shut down.

        :param timeout:     Seconds to wait for qemu to terminate
        '''

        if self.domain == 'VRTEonLinux':
            retry_count = 0
            while self.qemu.qemu.isalive() and retry_count < timeout:
                retry_count += 1
                self.log.info('waiting for shutdown ...')
                time.sleep(1)

            if retry_count >= timeout:
                self.fail('Waiting for shutdown timed out.')
        elif self.domain == 'VRTEonQNX':
            # shutdown on QNX will not set qemu.isalive() to false. Therefore we have to kill it forcefully
            self.log.info('Terminating qemu process ...')
            self.qemu.stop()
            if not self.qemu.qemu.closed:
                self.fail('Could not terminate qemu instance.')
        else:
            self.fail(f'Unknown domain: "{domain}"')

    def download(self, remote_path : str, local_path : str):
        '''
        Download file from Qemu image to host machine.

        :param remote_path:     Path to source file on Qemu image
        :param local_path:      Path to destination file on host machine
        '''

        self.log.info(f'Download {remote_path} to {local_path} ...')
        if os.path.isfile(local_path):
            os.remove(local_path)

        try:
            scp = FileInterfaceScp(self.machine_config)
            scp.download(remote_path, '.')
            os.rename(os.path.basename(remote_path), local_path)
        except:
            self.log.warning(f'Downloading {remote_path} failed')

    def fail(self, message):
        ''' Abort test case with an error message '''

        self.log.error(message)
        super().fail(message)

    def __clear_logs(self):
        ''' Clear all logfiles from previous runs. '''

        if os.path.isdir(self.logs_base_dir):
            shutil.rmtree(self.logs_base_dir)

    def __fetch_remote_logs(self):
        ''' Download log files from the Qemu instance. '''

        # Copy exm.log and exm-err.log to host.
        self.download('/tmp/exm.log', f'{self.logs_base_dir}/emx.log.{self.restart_counter}')
        self.download('/tmp/exm-err.log', f'{self.logs_base_dir}/emx-err.log.{self.restart_counter}')

    def __fetch_local_logs(self):
        '''
        Make a copy of the locally created log files and dump all received
        DLT messages into a file.
        '''

        # Write traces to file
        dlt_file_name = f'{self.logs_base_dir}/dlt.txt.{self.restart_counter}'
        self.log.info(f'Creating {dlt_file_name} ...')
        with open(dlt_file_name, 'w') as file:
            for m in self.traces:
                file.write(f'{m}\n')

        # In case we used logfiles and not the dlt daemon, the dlt.txt will only
        # contain traces from rb-stm and the example apps. In order to have all
        # traces available for debugging we create an additional dlt.all.txt with
        # all traces received by the DltReceive class.
        if self.trace_method == TraceMethod.LOGFILE:
            dlt_file_name = f'{self.logs_base_dir}/dlt.all.txt.{self.restart_counter}'
            self.log.info(f'Creating {dlt_file_name} ...')
            with open(dlt_file_name, 'w') as file:
                file.write(''.join(self.dlt.get_messages_dlt()))

        # Copy qemu.log
        dest = f'{self.logs_base_dir}/{self.qemu_log_file_name}.{self.restart_counter}'
        if os.path.exists(self.qemu_log_file_name):
            self.log.info(f'Move {self.qemu_log_file_name} to {dest}')
            os.rename(self.qemu_log_file_name, dest)

def run():
    '''
    Run all tests cases.
    '''

    test = unittest.main(exit = False)
