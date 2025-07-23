# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Provision of an interface for file interfaces (no pun intended).
"""


from .utils import Overwrite


class IFileInterface:
    """
    Interface for uploading to and downloading from machines.

    Upload a local file, a directory, a directory's contents or a glob filter to a remote directory.
    If the remote directory doesn't exist, it will be automatically created.
    Can only upload to directories; if the remote_path is a file, this function will fail.

    Usage examples:

    - Upload a file:
      - local_path = "/my/folder/file.txt"
      - remote_path = "/external/path"
      - file on remote : "/external/path/file.txt"
    - Upload a directory:
      - local_path = "/my/folder"
      - remote_path = "/external/path"
      - dir contents on remote : "/external/path/folder/*"
    - Upload a directory's contents:
      - local_path = "/my/folder/*[*]"
      - remote_path = "/external/path"
      - dir contents on remote : "/external/path/*"
    - Upload with a glob filter expression:
      - local_path = "/my/folder/*.txt"
      - remote_path = "/external/path"
      - dir contents on remote : "/external/path/*.txt"
    """

    def open(self):
        """Open the file interface to the machine."""

    def close(self):
        """Close the file interface of the machine."""

    def prepare_upload(self, local_path: str, remote_path: str, overwrite: Overwrite = Overwrite.ALWAYS):
        """Prepare upload of the given path."""

    def do_upload(self):
        """Execute all prepared upload actions."""
