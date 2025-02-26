# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

from pete.lib.qcow2_config import Qcow2Config
from pete.lib.file_interface_qcow2_qnx import FileInterfaceQcow2Qnx
from pete.lib.machine_config import MachineConfig
from os.path import abspath
import os

os.chdir(os.path.dirname(__file__))


machine_config = MachineConfig({"name": "test_qcow2", "ip": "123.456.789"})
qcow2_config = Qcow2Config({"imageOutputDir": "_gen_qcow2", "qnxHostDir": os.environ["QNX_HOST"]})


class Assertions:
    """Container with assertions for FileInterface tests."""

    def __init__(self):
        self.create_dir_entries = set()
        self.upload_file_entries = list()


class FileInterfaceQcow2QnxSpy(FileInterfaceQcow2Qnx):
    """
    Class to test callouts done from FileInterfaceBase.

    This class is a spy, which records all forwarding calls
    from FileInterfaceBase.
    """

    def __init__(self, assertions):
        super().__init__(machine_config, qcow2_config)
        self.assertions: Assertions = assertions

    def test_upload_batch(self, local_path, remote_path):
        self.prepare_upload(local_path, remote_path)
        self.do_upload()


def test_upload_batch_single_file():
    """Upload a single file."""
    assertions = Assertions()
    assertions.create_dir_entries.add("/test_files_out")
    assertions.upload_file_entries.append((abspath("test_files/my_file_in_tmp.txt"),
                                           "/test_files_out/my_file_in_tmp.txt"))
    FileInterfaceQcow2QnxSpy(assertions).test_upload_batch(
        abspath("test_files/my_file_in_tmp.txt"),
        "/test_files_out")


if __name__ == "__main__":
    test_upload_batch_single_file()
