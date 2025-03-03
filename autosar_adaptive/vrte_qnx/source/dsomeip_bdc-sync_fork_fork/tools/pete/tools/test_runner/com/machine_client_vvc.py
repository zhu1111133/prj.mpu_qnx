# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

from lib.machine_client import MachineClient
from lib.test_config import CopyFile
from lib.Globals import Overwrite

######################################################
# Utility functions
######################################################

# Run a shell command, will prepend PATHs to find the most common commands
# and pipe stderr to stdout

class MachineClientVVC(MachineClient):
    """Machine client with SSH & FTP connections and vvc logic """

    def __init__(self, name, ip, port, user, pw, printMachinePrefix=True):
        super().__init__(name, ip, port, user, pw, printMachinePrefix)
        self.files = []

    def copyFile(self, srcFilePath, tgtFilePath, overwrite=Overwrite.ALWAYS):
        self.files.append(CopyFile(srcFilePath, tgtFilePath))

    def emptyFiles(self):
        self.files = []