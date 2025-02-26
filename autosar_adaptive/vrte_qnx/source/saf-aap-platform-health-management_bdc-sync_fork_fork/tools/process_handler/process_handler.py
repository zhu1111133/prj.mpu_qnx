"""Process handler methods."""
import logging
import signal
import time
from pathlib import PosixPath

import pytatoo
import pytest
from pytatoo import TargetOsCommands
from pytatoo.variants import Variants


class Process:
    """Class for process handler."""
    def __init__(self, ssh: pytatoo.SshClient, process_config : pytatoo.ProcessConfiguration):
        """Initialize process handler."""
        self.process = pytatoo.Process(ssh, process_config)
        self.name = process_config.name
        self.ssh = ssh
        self.is_spawned = False
        self.spawned_pids = []

    def __del__(self):
        """Destructor for process handler."""
        # For spawned process, pytatoo does not update internal process state.
        # Calling wait_for_terminated() will cause exception for spawned process.
        if not self.is_spawned:
            self.wait_for_terminated(timeout=6)

    def start(self) -> bool:
        """Start process.

        Returns:
            True if started, otherwise False
        """
        self.process.start()
        return self.process.is_starting() or self.process.is_running()

    def stop(self, force: bool = False): # noqa FBT001
        """Stop process.

        Args:
            force: stop using SIGKILL if true
        """
        if self.process.is_starting() or self.process.is_running():
            self.process.stop(force=force)

    def restart(self) -> bool:
        """Restart process.

        Returns:
            True if restarted, otherwise False
        """
        self.stop()
        return self.start()

    def is_starting(self) -> bool:
        """Check if process is started.

        Returns:
            True if started, otherwise False
        """
        return self.process.is_starting()

    def is_running(self) -> bool:
        """Check if process is running.

        Returns:
            True if running, otherwise False
        """
        return self.process.is_running()

    def is_terminated(self) -> bool:
        """Check if process is terminated.

        Returns:
            True if terminated, otherwise False
        """
        return self.process.is_terminated()

    def get_name(self) -> str:
        """Get process name.

        Returns:
            process name
        """
        return self.process.process_configuration.name

    def get_pid(self) -> int:
        """Get pid of process.

        Returns:
            pid
        """
        return self.process.process_info.pid

    def detect_spawned_pids(self):
        """If a process is spawned from another process, auto-detect pids of spawned process."""
        _, pipe_out, _ = self.ssh.exec_command(TargetOsCommands.get_process_list())
        for out in pipe_out:
            if self.name in out:
                pid = int(out.split()[0])
                logging.info('%s is auto-detected with pid %d', self.name, pid)
                self.is_spawned = True
                self.spawned_pids.append(pid)
        if not self.is_spawned:
            pytest.fail('%s is not auto-detected with any pid.', self.name)

    def stop_spawned_pids(self, parent_id: int):
        """Stop all spawned process.

        Args:
            parent_id: parent id which is to be ignored in this stop function.
        """
        if self.is_spawned:
            for pid in self.spawned_pids:
                # stop only spawned pids but not parent pid
                if parent_id != pid:
                    logging.info('Stopping spawned pid %d of %s', pid, self.name)
                    self.process.set_pid(pid)
                    self.process.stop()

    def send_signal(self, shutdown_signal: signal.Signals):
        """Send signal to process.

        Args:
            shutdown_signal: the signal which is to be sent to process
        """
        command = TargetOsCommands.kill_process(self.process.process_info.pid, shutdown_signal)
        _, _, _ = self.ssh.exec_command_blocking(command=command)

    def wait_for_terminated(self, timeout: int):
        """Wait for terminated process. Verify if the process is terminated within timeout.

        Args:
            timeout: timeout for expected termination
        """
        try:
            self.process.wait_for_termination(timeout=timeout)
        except TimeoutError:
            pytest.fail('%s did not terminate.', self.process.process_configuration.name)

    def wait_for_running(self, timeout: int):
        """Wait for running process. Verify if the process reaches running state within timeout.

        Args:
            timeout: timeout for expected running state
        """
        try:
            self.process.wait_for_running(timeout=timeout)
        except TimeoutError:
            pytest.fail('%s did not reach running state within timeout.', self.process.process_configuration.name)

def search_string(watcher: pytatoo.LogWatcher, path: PosixPath, expected: str):
    """Search string in remote file.

    Args:
        watcher: log watcher object
        path: remote file path
        expected: the string which is to be searched in remote file
    """
    try:
        watcher.wait_for_string(logfile=path, string=expected, timeout=3)
    except TimeoutError:
        pytest.fail('Timeout occurred while searching for string.')

def get_shared_memory_path():
    """Helper to verify the OS and to get the shared memory path."""
    shared_memory_path = ''
    os_info = Variants().variant_data.target_info.operating_system.name.lower()
    if os_info == 'neutrino':
        shared_memory_path = '/dev/shmem'
    elif os_info == 'linux':
        shared_memory_path = '/dev/shm'
    else:
        raise Exception('Unkown operating system')

    return shared_memory_path

def remove_shmem_files(ssh: pytatoo.SshClient, del_exm_shmem = True): # noqa FBT001
    """Cleanup any phm related shared memory files.

    Args:
        ssh: SSH connection
        del_exm_shmem: delete exm server's shared memory
    """
    shmem_path = get_shared_memory_path()
    _, _, pipe_err1 = ssh.exec_command(f'rm -rf {shmem_path}/phm_librb_*')
    time.sleep(1)
    _, _, pipe_err2 = ssh.exec_command(f'rm -rf {shmem_path}/phm_exm_fake_*')
    time.sleep(1)
    _, _, pipe_err3 = ssh.exec_command(f'rm -rf {shmem_path}/phm_stm_fake_*')
    time.sleep(1)
    if pipe_err1.readline() != '' or pipe_err2.readline() != '' or pipe_err3.readline() != '':
        raise Exception('Cannot delete shared memory files')
    if del_exm_shmem:
        _, _, pipe_err4 = ssh.exec_command(f'rm -rf {shmem_path}/phm_exm*')
        if pipe_err4.readline() != '':
            raise Exception('Cannot delete shared memory files of exm')


def watchdog_enable(ssh: pytatoo.SshClient, watchdog_device: str):
    """Enable watchdog.

    Args:
        ssh: SSH connection
        watchdog_device: watchdog to be enabled
    """
    dummy_text : str = 'h'
    _, _, pipe_err = ssh.exec_command(f'echo {dummy_text} >> {watchdog_device}')
    if pipe_err.readline() != '':
        raise Exception('Cannot enable watchdog')


