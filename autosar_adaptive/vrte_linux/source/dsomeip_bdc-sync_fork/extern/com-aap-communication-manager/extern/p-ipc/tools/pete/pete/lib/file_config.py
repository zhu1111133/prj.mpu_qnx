# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Module with classes to support file configuration.
"""


class FileConfig:
    """A single entry for copying a file from host to target."""

    def __init__(self, file_json: dict = None):
        # The source path on the host
        self.src_path: str = None
        # The target path on the target
        self.tgt_path: str = None
        if file_json:
            self.src_path = file_json["srcPath"]
            self.tgt_path = file_json.get("tgtPath", self.src_path)

    @staticmethod
    def from_values(src_path: str, tgt_path: str):
        file_config = FileConfig()
        file_config.src_path = src_path
        file_config.tgt_path = tgt_path
        return file_config
