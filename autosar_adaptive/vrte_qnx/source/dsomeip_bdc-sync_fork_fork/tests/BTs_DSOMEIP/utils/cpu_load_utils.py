from paramiko import SSHClient
import logging
import threading
import time

logger = logging.getLogger(__name__)

def wait(stdin, stdout, stderr):
    """_summary_ Helper function to wait for runned scripts to terminate, report their output and their exit status.
    """
    # To prevent losing output at the end, first test for exit, then for output
    exit_status = stdout.channel.recv_exit_status()
    logger.debug(f'Process terminated with exit status {exit_status}')
    # cleanup
    stdin.close()
    stdout.close()
    stderr.close()

    """_summary_ CPU load metering framework class, to be used in scapy in tests.
    """
class CPULoad:

    def __init__(self, ssh_client):
        """_summary_ Creating the object: Passing the already connected SSH client and
        creating a lock for the thread that is going to be used for periodic metering.
        Args:
            ssh_client (pytatoo.target.MachineClient.SSHClient | paramiko.SSHClient): the SSH client that is used to send commands and run them inside QEMU image.
        """
        self.ssh_client = ssh_client
        self.__lock = threading.Lock()
        self.__running = False

    def __run__(self, event_name, delay=1.0):
        """_summary_ Run CPU load metering periodically with a given delay for a provided event.
                     Runs in a sepparate thread so operations do not interleave.
        Args:
            event_name (str): The event name that is reffered in the context.
            delay (float, optional): The delay between each performed metering snapshot. Defaults to 1.0.
        """
        while self.__running:
            self.snapshot(event_name)
            time.sleep(delay)

    def start(self, event_name, delay=1.0):
        """_summary_ Start periodic CPU load metering for provided event with given delay.

        Args:
            event_name (str): The event name that is reffered in the context.
            delay (float, optional): The delay between each performed metering snapshot. Defaults to 1.0.
        """
        self.__thread = threading.Thread(target=self.__run__, args=(event_name, delay))
        self.__thread.daemon = True
        logger.debug(f'Running a snapshot every {delay} seconds for event {event_name}')
        self.__running = True
        self.__thread.start()

    def stop(self):
        """_summary_ Stop the periodic CPU load metering.
        """
        if self.__running:
            self.__running = False
        else:
            logger.debug('Periodic snap is not running! Cannot stop!')

    def snapshot(self, event_name):
        """_summary_ Perform a direct snapshot of CPU load meters.

        Args:
            event_name (str): The event name that is reffered in the context.
        """
        logger.debug('Snapshot using the SSHClient')
        with self.__lock:
            stdin, stdout, stderr = self.ssh_client.exec_command(f'sh /opt/vrte/etc/cpu_load_snap.sh {event_name}')
            wait(stdin, stdout, stderr)  # Wait for the process to terminate