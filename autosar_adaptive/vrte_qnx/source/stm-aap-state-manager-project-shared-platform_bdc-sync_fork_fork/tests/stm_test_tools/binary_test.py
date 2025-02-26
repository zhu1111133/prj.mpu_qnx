#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2023"

from pytatoo import QemuCtrl, DltReader,FsRemoteScp, AppConfig, ConnectionDetails,ConnectionDetailsFactory, Process, Variants,SshClient
from pytatoo.dlt.filter import DltFilterAppId, DltFilterLogLevel
from pytatoo.target.process_configuration import ProcessConfiguration
from pytatoo.target.target_os_commands import TargetOsCommands
from typing import List, Dict
import time
import os
import logging
import shutil
import signal
import pytest
import json
import unittest
import re
import bisect
from collections import Counter
from pathlib import Path
from datetime import datetime

from stm_test_tools.example_apps import *
from stm_test_tools import core_files
import pexpect

class TraceMethod(enum.Enum):
    DLT     = 0,
    LOGFILE = 1

class DLT(DltReader):
    '''
    Class is for wrapping DltReader
    Get traces by handling logfile instead of using Dlt
    '''
    def __init__(self, connection_details : ConnectionDetails ) -> None:
        self.ssh_client = SshClient(connection_details)
        self.ssh_client.connect()
        super().__init__()

    def get_messages_dlt(self) -> list:
        '''
        Get traces from DltReader
        '''

        return [f'{m.header.timestamp:.6f} {m.extended_header.app_id} {m.extended_header.context_id } ' \
                f'{m.extended_header.message_type_info_string} {m.payload.get_payload_as_string()}' for m in self.get_list()]

    def get_messages_in_error_level (self) -> list:
        '''
        Get filtered traces from DltReader
        '''

        # Create filters to catch specific log level messages from STM
        app_id_filter: DltFilterAppId = DltFilterAppId(filters_app_id='STM')
        log_level_filter: DltFilterLogLevel = DltFilterLogLevel(filters_level=['fatal','error'])
        # Get list of messages of fatal and error log levels
        dlt_messages_list_filtered: List[DltMessage] = self.get_list_filtered(filters=[app_id_filter, log_level_filter])
        return dlt_messages_list_filtered


    def get_messages_logfile(self) -> list:
        '''
        Get traces from logfile
        '''
        _,stdout, _ = self.ssh_client.exec_command_non_blocking('cat /tmp/STM.traces')
        _,stdout_apps, _ = self.ssh_client.exec_command_non_blocking('cat /tmp/*.traces')
        traces_stm = stdout.readlines()
        traces_app = stdout_apps.readlines()
        for trace_local in traces_app:
            if not trace_local in traces_stm:
                bisect.insort(traces_stm, trace_local)
        return traces_stm


@pytest.mark.usefixtures('get_options')
class TestCase(unittest.TestCase):
    '''
    Base class for STM test cases.


    Usage
    ----------------
    Create a subclass that makes use of the assert_* methods.

    class MyTest(binary_test.TestCase):
        def test_001(self):
            self.assert_trace('StartupFinished')


    Assertions
    ----------------
    The assert_* methods will make sure that your test case fails, if the test
    system did not work as expected. There is no need for additional error handling in the script.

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
    machine_name = 'machine-01'
    hostname = 'localhost'
    username = 'root'
    traces = list()
    expected_error_traces = list()
    faulty_logs=list()
    log_checker = True
    trace_method = TraceMethod.LOGFILE

    # Named pipes base path
    np_base = '/opt/vrte/share/test/stm'

    # Setting default parameters in case BT script is run without pytest
    subdir = '_bt'
    logs_dir = 'logs'
    cm_activated = False
    safe_memory_allocator = False
    snapshot_name_file = 'snap_qemu-disk-copy.qcow2'
    snapshot_name_file_linux = 'snap_rfs_qemu-disk-copy.qcow2'

    # configuration set shall be used in test case
    configset = ''

    qemu_origin_image = 'qemu-disk.qcow2'

    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)
        self.log = logging.getLogger(self.__class__.__name__)

    def setUp(self):
        self.log.info('Execute test case with config: ' + self.configset)
        '''
        Setup method called before every test case.

        The setup will start a fresh copy of the Qemu image and start
        the DLT client.
        '''
        self.expected_error_traces = list()
        # Load settings from qemu-config.json
        self.qemu_config = self.subdir + '/qemu-config.json'
        with open(self.qemu_config, 'r') as file:
            config = json.load(file)
            self.qemu_disk_file_name = config['qemu']['disk_image']
            self.qemu_log_file_path = config['qemu']['logfile']
            for port_config in config['qemu']['host_qemu_network']['port_forwarding']:
                if port_config['description'] == 'SSH':
                    self.ssh_port = port_config['host_port']
                elif port_config['description'] == 'DLT':
                    self.dlt_port = port_config['host_port']
            if config['qemu']['enable_kvm'] and not os.path.exists('/dev/kvm'):
                raise RuntimeError('Trying to run qemu with kvm enabled, but the system does not support it!')

        # Load settings from bt.json
        with open(self.subdir + '/bt.json') as file:
            config = json.load(file)
            self.domain = config['domain']
            self.variant = config['variant']
            self.qemu_origin_image = os.path.abspath(config['image'])

        self.log.info(f'qemu_disk_file_name: "{self.qemu_disk_file_name}", qemu_log_file_path: "{self.qemu_log_file_path}", ssh_port: {self.ssh_port}, dlt_port: {self.dlt_port}, domain: {self.domain}')

        variant_path = os.environ.get('VARIANTDATAPACKAGENAME', f'{self.subdir}/../_sys_variants')

        # Load variant data from profiles path and read the variant data from the given path.This information is needed by Qemu_ctr
        variants: Variants = Variants()
        variants.load_from_profiles_path(
            profiles_path=Path(variant_path),
            variant=self.variant,
            domain=self.domain
        )

        # Create a localhost:ssh_port connection with name machine_name and username and password from variant management.
        self.connection_details: ConnectionDetails = ConnectionDetailsFactory() \
            .with_name(self.machine_name) \
            .with_hostname_port(self.hostname, self.ssh_port) \
            .with_credentials_from_variants() \
            .build()

        # Remove qemu.log from previous tests
        try:
            os.remove(self.qemu_log_file_path)
        except OSError as e:
            pass

        self.qemu = QemuCtrl(self.qemu_config)

        self.next_trace_idx = 0
        self.execute_idx = 0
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

        #Set snapshot paths depending on domain type
        if self.domain == 'VRTEonQNX':
            self.snapshot_name_file = self.subdir + '/'+'snap_qemu-disk-copy.qcow2'
        elif self.domain == 'VRTEonLinux':
            self.snapshot_name_file =  self.subdir + '/'+'snap_rfs_qemu-disk-copy.qcow2'

        # Start Qemu instance
        if os.path.exists(self.snapshot_name_file):
            self.qemu.start_snapshot('startup-snapshot',Path(self.subdir))
        else:
            # start qemu normally and create the snapshot
            shutil.copy(self.qemu_origin_image, self.qemu_disk_file_name)
            self.log.info("Starting QEMU")
            self.qemu.start()
            self.log.info(f'Creating snapshot at: "{Path(self.subdir)}"')
            self.qemu.create_snapshot('startup-snapshot',Path(self.subdir))

        self.__start_exmd()

        # Make sure rb-dltd, and rb-stm are running before starting the test case.
        # Since failures in setUp() will not result in a call to tearDown() we
        # have to call it manually here
        try:
            self.assert_process('rb-dltd')

            # Create a DltReader instance.
            self.dlt_reader = DLT(self.connection_details)

            # Connect to a DLT daemon and start collecting messages in the internal buffer, this call is equivalent to
            # dlt.start_trace()
            if not self.dlt_reader.connect_hostname_port(hostname=self.hostname, port= self.dlt_port):
                raise RuntimeError('Failed to connect to DLT daemon.')

            self.assert_process('rb-stm')
        except Exception:
            self.tearDown()
            raise

    def tearDown(self):
        '''
        Teardown method called after every test case.
        '''
        test_passed = True
        is_core_found = False

        self.__fetch_local_logs()

        # Check if there any error or fatal level log messages were produced in test
        test_passed = self.__check_faulty_logs()

        if hasattr(self, 'dlt') and self.dlt:
            self.dlt.stop_trace()
            del self.dlt

        # Check if the qemu object is still the same type, this is needed when running a QNX system, because
        # qemu.stop() will be called in assert_stopped which changes the object type to pexepect
        if isinstance(self.qemu.qemu, pexpect.spawn):

            if self.qemu.qemu.isalive():
                # Print useful information for debugging.
                if self.domain == 'VRTEonQNX':
                    _, stdout, _ = self.execute('pidin')
                    with open(f'{self.logs_base_dir}/pidin.txt.{self.restart_counter}', 'w') as log_file:
                        log_file.write('\n'.join(stdout))

                    _, stdout, _ = self.execute('slog2info')
                    with open(f'{self.logs_base_dir}/slog2info.txt.{self.restart_counter}', 'w') as log_file:
                        log_file.write('\n'.join(stdout))
                elif self.domain == 'VRTEonLinux':
                    _, stdout, _ = self.execute('ps')
                    with open(f'{self.logs_base_dir}/ps.txt.{self.restart_counter}', 'w') as log_file:
                        log_file.write('\n'.join(stdout))

                    _, stdout, _ = self.execute('journalctl -u vrte-init')
                    with open(f'{self.logs_base_dir}/journalctl-init.txt.{self.restart_counter}', 'w') as log_file:
                        log_file.write('\n'.join(stdout))

                    _, stdout, _ = self.execute('journalctl -u vrte-start')
                    with open(f'{self.logs_base_dir}/journalctl-start.txt.{self.restart_counter}', 'w') as log_file:
                        log_file.write('\n'.join(stdout))

                self.__fetch_remote_logs()

                # Check for core dumps and download them.
                if self.domain == 'VRTEonQNX':
                    _, stdout, _ = self.execute('ls -l /tmp/')
                    if '.core' in '\n'.join(stdout):
                        scp = FsRemoteScp(self.connection_details)
                        scp.download(Path('/tmp/'), Path(f'{self.logs_base_dir}/'), file_filter='.core')
                        is_core_found = True

                elif self.domain == 'VRTEonLinux':
                    _, stdout, _ = self.execute('find /dev/shm/ -name "core.*"')
                    if 'core.' in '\n'.join(stdout):
                        scp = FsRemoteScp(self.connection_details)
                        scp.download(Path('/dev/shm/'), Path(f'{self.logs_base_dir}/'), file_filter='core.')
                        is_core_found = True


            # Kill qemu image
            self.qemu.stop()
        #  Report a test failure after stopping qemu, otherweise the "fail" action could block qemu from stopping,
        #  causing problems to start the new qemu images and therefore making other tests to fail

        del self.qemu
        if is_core_found:
            self.fail('Core file found')
        if test_passed == False:
            self.fail('Unexpected ERROR/FATAL traces where found during test execution, test failed. Analyze traces for further details ')

    # ToDo, remove this function once the PWI 58834 is solved
    def check_error_logs(self,checker):
        self.log_checker=checker

    def __check_faulty_logs(self):

        test_status = True
        self.faulty_logs = self.dlt_reader.get_messages_in_error_level()
        if self.log_checker:
            if len(self.faulty_logs)> 0 :
                self.log.info('Error/fatal traces found in test execution, checking if they are expected')
                # Only check similarities if both lists are the same size, the other two scenarios mean
                # already a failed test (more faulty_logs as expected or less faulty_logs as expected)
                # Due to that all error expected traces have to be found via "assert_trace", it is not necessary
                # to search/compare for the expected traces
                if len(self.faulty_logs) == len(self.expected_error_traces):
                    self.log.info('All error/fatal traces were expected')
                elif len(self.faulty_logs) > len(self.expected_error_traces):
                    difference = len(self.faulty_logs)-len(self.expected_error_traces)
                    self.log.info(f'There are : {difference} more error traces as expected')
                    test_status= False
                    diff_list = [item for item in self.faulty_logs if item not in self.expected_error_traces]
                    diff_traces = 'Unexpected error/fatal traces: \n\n'
                    for i in range (len (diff_list)):
                        diff_traces += str(i+1) + '. ' + diff_list[i].__str__() + '\n\n'
                    self.log.info(diff_traces)
            else:
                self.log.info('No errors/fatal traces found in test execution')

        return test_status

    def start_app(self, app : ExampleApp, args : List[str] = [], env : Dict[str, str] = {}, timeout : int = 60):
        '''
        Start an STM example app.

        Example:
            self.start_app(binary_test.ExampleApp.UCM_MOCK)
            self.execute('echo "1" > /tmp/StartUpdateSession')

        :param app:                 An application from the ExampleApp enum.
        :param args:                List of arguments for the example app binary.
        :param env:                 Additional environment variables for the app.
        :param timeout:             Timeout in seconds for the app startup.
        '''

        self.log.info(f'Starting app "{app}" ...')

        process_config =ProcessConfiguration(executable_path=Path('/opt/vrte/share/test/stm-app-example-apps/bin/' + app.value.binary_name),
                                             name= app.value.binary_name,
                                             arguments= args,
                                             environment_variables= {
                                                 'LD_LIBRARY_PATH': '/opt/vrte/lib',
                                                 'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/share/test/stm-app-example-apps/etc/ecu-cfg/' + app.value.ecucfg_subfolder + '/' + self.configset,
                                                 'PROCESSIDENTIFIER': app.value.process_identifier
                                                 },
                                             optional=False,
                                             )
        if env:
            process_config.environment_variables.update()

        ssh_client = SshClient(self.connection_details)
        ssh_client.connect()
        pytatoo_app = Process(connection=ssh_client,process_configuration=process_config)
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

        traces = self.dlt_reader.get_messages_logfile() if self.trace_method == TraceMethod.LOGFILE else self.dlt_reader.get_messages_dlt()
        self.execute_idx = len(traces)
        exit_status, stdout, stderr = self.execute(command)

        if (print_stdout) or (exit_status is not expected_exit_status):
            for line in stdout:
                self.log.info(line)
            for line in stderr:
                self.log.error(line)

        if exit_status != expected_exit_status:
            self.fail(f'{command} returned with exit status {exit_status}')

    def execute(self, command : str,timeout : int = 60):
        '''
        Execute a command inside the Qemu image.

        :param command:                 The command to be executed.
        :return:                        exit_status, stdout (list), stderr (list)
        '''

        self.log.info(command)
        ssh_client = SshClient(self.connection_details)
        ssh_client.connect()
        exit_code, stdout,stderr = ssh_client.exec_command_non_blocking(command)

        timeout_expired: float = time.time() + (timeout if timeout else 60000000.0)
        # Wait for the command to finish.
        while time.time() < timeout_expired:
            if stdout.channel.exit_status_ready():
                exit_code = stdout.channel.recv_exit_status()
                break
            # Sleep for a short time to avoid busy waiting and yield to other threads.
            time.sleep(0.0001)
        else:
                # No break occurred, timeout expired.
                self.log.error('Timeout expired while waiting for command to finish.')
                return -1, '', ''
        return  exit_code, stdout,stderr

    def assert_restart(self, timeout : int = 150):
        '''
        Handle restart of the Qemu image.

        :param timeout:     Seconds to wait for qemu to terminate
        '''

        self.log.info('Handling restart ...')

        # TODO: How to fetch files from already stopped system?
        # self.__fetch_remote_logs()

        # Store log files from previous system start.
        self.__fetch_local_logs()

        # Since we cannot synchronize stopping the DltReceive thread,
        # we delete the old instance and create a new one, this will also call dlt_reader.shutdown() in destructor
        del self.dlt_reader

        self.restart_counter += 1
        self.next_trace_idx = 0
        self.execute_idx = 0
        self.traces = []

        self.log.info(f'Wait for the initial command prompt output to ensure that the reboot is complete.')
        if self.domain == 'VRTEonLinux':
            self.qemu.qemu.expect('qemux86-64 login:', timeout=timeout)
            self.qemu.qemu.sendline(self.username)
            self.qemu.qemu.expect(self.username + '@qemux86-64:~#', timeout=timeout)
        elif self.domain == 'VRTEonQNX':
            self.qemu.qemu.expect('Starting shell ... Have fun', timeout=timeout)
        else:
            self.fail(f'Unknown domain: "{self.domain}"')

        self.__start_exmd()
        self.assert_process('rb-dltd')

        # Create a DltReader instance.
        self.dlt_reader = DLT(self.connection_details)

        # Connect to a DLT daemon and start collecting messages in the internal buffer, this call is equivalent to
        # dlt.start_trace()
        if not self.dlt_reader.connect(connection_details=self.connection_details):
            raise RuntimeError('Failed to connect to DLT daemon.')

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
            self.fail(f'Unknown domain: "{self.domain}"')

    def restart(self):
        '''
        Perform 'Restart' on the Qemu instance.
        '''
        if self.domain == 'VRTEonLinux':
            self.qemu.qemu.sendline('/sbin/shutdown -r now')
        elif self.domain == 'VRTEonQNX':
            self.qemu.qemu.sendline('/sbin/shutdown')
        else:
            self.fail(f'Unknown domain: "{self.domain}"')

    def shutdown(self):
        '''
        Perform 'Shutdown' on the Qemu instance.
        '''
        if self.domain == 'VRTEonLinux':
            self.qemu.qemu.sendline('/sbin/shutdown -P now')
        elif self.domain == 'VRTEonQNX':
            self.qemu.qemu.sendline('/sbin/shutdown -b')
        else:
            self.fail(f'Unknown domain: "{self.domain}"')

    def assert_kill_process(self, process : str, timeout : int = 60):
        '''
        Send SIGTERM to a process.

        Note: This method can fail, when the process is immediately being restarted.

        :param process:     Process name
        :param timeout:     Timeout in seconds after which the process should have died.
        '''

        self.log.info(f'Killing "{process}" ...')

        ssh_client = SshClient(self.connection_details)
        ssh_client.connect()

        _, process_list_file, _ = ssh_client.exec_command_non_blocking(TargetOsCommands.get_process_list())
        process_list=process_list_file.readlines()
        process_pid = 0
        process_pid = str(next(p.split()[0] for p in process_list if process in p))

        if process_pid != 0 :
            self.log.info(f'Got PID "{process_pid}" for  process : "{process}", proceed to kill it')
            kill_command='kill -'+ signal.SIGTERM.name +' ' + process_pid
            self.log.debug(f'Killing command is "{kill_command}"')
            _, _, error = ssh_client.exec_command_blocking(kill_command)
            if error:
                 self.log.error(f'something  went wrong when terminanting "{process}" error is {error}')
        else:
            self.log.warning(f'Process "{process}" was not found in process list, it can not be killed')

        self.assert_process(process,timeout,False)

    def assert_trace(self, pattern : str, log_app_id: str = None, start_index : int = -1, timeout : int = 90, use_regex : bool = False, is_error_trace : bool= False):
        '''
        Wait for a DLT trace.

        :param pattern:     The pattern to search for in a DLT trace
        :param start_index: The index at which the lookup shall begin (0 is the first entry)
                            When not defined, it will begin searching at the last position
                            a previous call to assert_execute() was done.
        :timeout:           Maximum seconds to wait for trace.
        :is_error_trace     This flag indicates that the requested trace is in ERROR/FATAL level
                            and should be saved in an special list in order to be compared at
                            the end of the test for the check about expected traces in ERROR/FATAL
                            level

        When the trace was not received before the timeout exceeded,
        the test case will fail.

        Returns the index of the found trace.

        When calling this method with a custom start_index, the stored index
        will not be reset.
        Example:
            assert_trace('foo')  # Searches from index 0 to x
            assert_trace('bar')  # Searches from index x to y
            assert_trace('foobar', 0)  # Searches from index 0
            assert_trace('oof')  # Searches from index y (where the assert_trace('bar') stopped)
        '''
        self.log.info(f'Waiting for trace "{pattern}" ...  (log-app-id: {"" if log_app_id == None else log_app_id }, start-idx: {start_index}, timeout: {timeout}, use-regex: {use_regex})')

        retry_count = 0
        found = False
        index = start_index
        if index == -1:
            index = self.next_trace_idx

        if use_regex:
            re_pattern = re.compile(pattern)

        if is_error_trace:
            self.expected_error_traces.append(pattern)

        while not found:
            index = 0
            try:
                self.traces = self.dlt_reader.get_messages_logfile() if self.trace_method == TraceMethod.LOGFILE else self.dlt_reader.get_messages_dlt()
            except Exception:
                pass

            while len(self.traces) > index and not found:
                if use_regex:
                    found = re_pattern.search(self.traces[index])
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
                    self.fail(f'Waiting for trace "{pattern}" {"" if log_app_id == None else "from " + log_app_id + " "}timed out.')
                if retry_count % 5 == 0:
                    index = 0
                    self.log.info(('[Logfile]' if self.trace_method == TraceMethod.LOGFILE else '[Dlt]') + ' Waiting for trace ...')
                time.sleep(1)

        if start_index == -1:
            self.next_trace_idx = index

        return index

    def get_message_of_trace(self, pattern : str):
        '''
        Get DltMessage that contain pattern
        This function do not check whether the trace is existed

        :param pattern:     The pattern to search for in a DLT trace

        '''
        for trace in self.traces:
            if pattern in trace:
                return trace

    def get_boottime(self, timestring : str):
        '''
        Parse time in the format "%xxxxxxxxx.yyyyyy", where "x" means seconds and "y" means microseconds
        Returns time in millisconds

        :param timestring:     timestring in that format
        '''
        parts = timestring.split('.')
        return int(parts[0]) * 1000000 + (int)(parts[1])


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

        time_start = self.get_message_of_trace(first_trace).split(' ')[1]
        time_final = self.get_message_of_trace(last_trace).split(' ')[1]
        time_object_start = self.get_boottime(time_start)
        time_object_final = self.get_boottime(time_final)

        self.log.debug(time_object_start)
        self.log.debug(time_object_final)

        delta = time_object_final - time_object_start
        period = delta / 1000000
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
        if next((t for t in self.traces[self.execute_idx:] if pattern in t), None):
            # next() found such a trace.
            self.fail(f'Trace found unexpectedly "{pattern}"')

    def assert_process(self, process_Name : str, timeout : int = 60, expect_running : bool = True):
        '''
        Wait until a process with given name is running.

        If the process is not running before timeout, the
        testcase will fail.

        :param process_Name:    Process name
        :param timeout:         Timeout in seconds after which the test will abort.
        :param expect_running:  Expected status of the process.
                                Use False in order to check that a process is NOT running.
        '''

        self.log.info(f'Waiting for process "{process_Name}" ...')

        ssh_client = SshClient(self.connection_details)
        ssh_client.connect()
        retry_count = 0
        get_process_list_command = TargetOsCommands.get_process_list()
        while retry_count < timeout:
            # Find 'process' in the list of running processes
            _, process_list, _ = ssh_client.exec_command(command=get_process_list_command)
            running = bool(next((p for p in process_list if process_Name in p), None))
            if running == expect_running:
                break
            retry_count += 1
            time.sleep(1)

        if retry_count >= timeout:
            self.fail(f'Waiting for process "{process_Name}" timed out.')

    def assert_stopped(self, timeout : int = 120):
        '''
        Wait for the Qemu instance to shut down.

        :param timeout:     Seconds to wait for qemu to terminate
        '''

        if self.domain == 'VRTEonLinux':
            retry_count = 0
            if isinstance(self.qemu.qemu, pexpect.spawn):
                while self.qemu.qemu.isalive() and retry_count < timeout:
                    retry_count += 1
                    self.log.info('waiting for shutdown ...')
                    time.sleep(1)

                if retry_count >= timeout:
                    self.fail('Waiting for shutdown timed out.')
            else:
                self.log.info('Qemu has been already stopped')

        elif self.domain == 'VRTEonQNX':
            # shutdown on QNX will not set qemu.isalive() to false. Therefore we have to kill it forcefully
            self.log.info('Terminating qemu process ...')
            self.qemu.stop()
            if isinstance(self.qemu.qemu, pexpect.spawn):
                self.fail('Could not terminate qemu instance.')
        else:
            self.fail(f'Unknown domain: "{self.domain}"')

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
        scp = FsRemoteScp(self.connection_details)
        scp.download(Path('/opt/vrte/'), Path(f'{self.logs_base_dir}'), r'exm.*\.log',skip_last_folder=True)
        scp.download(Path('/opt/vrte/'), Path(f'{self.logs_base_dir}'), r'heap\.log*', skip_last_folder=True)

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
        if self.trace_method == TraceMethod.LOGFILE and hasattr(self, 'dlt_reader') and self.dlt_reader:
            dlt_file_name = f'{self.logs_base_dir}/dlt.all.txt.{self.restart_counter}'
            self.log.info(f'Creating {dlt_file_name} ...')
            with open(dlt_file_name, 'w') as file:
                file.write('\n'.join(self.dlt_reader.get_messages_dlt()))

        # Copy qemu.log
        dest = f'{self.logs_base_dir}/{os.path.basename(self.qemu_log_file_path)}.{self.restart_counter}'
        if os.path.exists(self.qemu_log_file_path):
            self.log.info(f'Move {self.qemu_log_file_path} to {dest}')
            os.rename(self.qemu_log_file_path, dest)
            self.qemu.qemu.logfile = open(self.qemu_log_file_path, 'wb')

    def __start_exmd(self):
        ''' When rb-exmd is not started automatically (because the startup_test.sh script was found)
        we can use this method to start it manually.

        Will append the `restart_counter` to EXM log files.
        '''
        exm_config = ProcessConfiguration(executable_path=Path('/opt/vrte/exm-aap-execution-manager/bin/rb-exmd'),
                                          arguments= [f'-t 60000 2> /opt/vrte/exm-err.log.{self.restart_counter} > /opt/vrte/exm.log.{self.restart_counter}'],
                                          environment_variables={
                                              'LD_LIBRARY_PATH': '/opt/vrte/lib',
                                              'ECUCFG_ENV_VAR_ROOTFOLDER':f'/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/{self.configset}'
                                              },
                                          optional=False,
                                          log_to_file=False
                                          )
        if self.domain == 'VRTEonLinux':
            exm_config.pre_execution_command = ('ulimit -c unlimited && echo "/dev/shm/core.%e" > /proc/sys/kernel/core_pattern')

        ssh_client = SshClient(self.connection_details)
        ssh_client.connect()
        exmdaemon = Process(connection=ssh_client,process_configuration=exm_config)
        exmdaemon.start()

        #Verify that exm is runnig before continuing
        try:
            exmdaemon.wait_for_running()
        except TimeOutError:
            self.log.error("Timeout while waiting for exm in running state.")

def run():
    '''
    Run all tests cases.
    '''

    unittest.main(exit = False)
