# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

import os
from lib.Globals import Overwrite
from lib import machine_client
from lib.utils import shell_cmd_local

######################################################
# Utility functions
######################################################

# Run a shell command, will prepend PATHs to find the most common commands
# and pipe stderr to stdout


class MachineClientCOMVM(machine_client.MachineClient):
    """Machine client with SSH & FTP connections."""

    def __init__(self, name, ip, port, user, password, printMachinePrefix=True):
        super().__init__(name, ip, port, user, password, printMachinePrefix)

        self.shared_prefix_target = "/opt"
        last_ip_digit = ip.split(".")[-1]
        self.shared_prefix_local = ("/export/vm/qnx_vm_x86_64/machines/%s/share" % last_ip_digit)

    def copy_file(self, src_file_path, target_file_path, overwrite=Overwrite.ALWAYS):
        if target_file_path.startswith(self.shared_prefix_target):
            remote_file_path = target_file_path.replace(self.shared_prefix_target, self.shared_prefix_local)
            target_dir = os.path.dirname(remote_file_path)
            shell_cmd_local("mkdir -p %s" % target_dir)
            shell_cmd_local("cp -v %s %s" % (src_file_path, remote_file_path))
            shell_cmd_local("chmod +x %s" % remote_file_path)
        else:
            self.copy_file_ssh(src_file_path, target_file_path, overwrite)

    def copy_file_ssh(self, srcFilePath, tgtFilePath, overwrite=Overwrite.ALWAYS):
        super().copy_file(srcFilePath, tgtFilePath, overwrite)
