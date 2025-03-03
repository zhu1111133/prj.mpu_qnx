import os

from lib.machine_mgr_gen import MachineManager
from lib.utils import shell_cmd_local


class MachineManagerCOMVMs(MachineManager):

    def __init__(self, machines, baseDir) -> None:
        super().__init__(machines)
        self.base_dir = baseDir

    def print(self, msg: str):
        prefix = "MMGR"
        print("%s - %s" % (prefix, msg), flush=True)

    def machine_access_available(self):
        cmd1 = "%s/do_com_tests.sh" % self.base_dir
        return os.path.isfile(cmd1)

    def initialize_machines(self):
        base_dir = self.base_dir
        for machine in self.machines:
            machine.close()
        if self.machine_access_available():
            shell_cmd_local("%s/do_com_tests.sh kill_vm" % base_dir)
            num_of_machines_to_start = len(self.machines)
            shell_cmd_local("%s/test_framework/qemu/qemu-start.sh -d 1 -n %d" % (base_dir, num_of_machines_to_start))
        else:
            raise Exception(
                "%s/do_com_tests.sh not present at location - doing nothing to reset all machines" % base_dir)

    def shutdown_machines(self):
        base_dir = self.base_dir
        for machine in self.machines:
            machine.close()
        if self.machine_access_available():
            shell_cmd_local("%s/do_com_tests.sh kill_vm" % base_dir)
        else:
            raise Exception(
                "%s/do_com_tests.sh not present at location - doing nothing to shutdown all machines" % base_dir)

    def ensure_machines_up_and_connected(self):
        for machine in self.machines:
            machine.reconnect()
