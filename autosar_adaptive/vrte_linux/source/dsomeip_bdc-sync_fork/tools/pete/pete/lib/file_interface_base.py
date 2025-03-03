# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Provision of a base class for copying files.
"""

import logging
import os
import glob

from .i_file_interface import IFileInterface
from . import utils


logger = logging.getLogger(__name__)
logging.getLogger("paramiko").setLevel(logging.WARNING)


######################################################
# Global Variables
######################################################

# Workaround for SSH non-interactive mode to find executables
SSH_PATH_EXPORT = "export PATH=$PATH:/bin:/usr/bin:/proc/boot; "


######################################################
# Utility functions
######################################################


def shell_cmd(cmd):
    """
    Prepare a given command to be a shell command.

    This functions prepends the most common dirs to PATH in case a non-interactive
    shell is used. It additionally redirects stderr to stdout.
    """
    return SSH_PATH_EXPORT + cmd + " 2>&1"


class FileInterfaceBase(IFileInterface):
    """
    Base class for for file interfaces.

    This class resolves local src paths to a list of dirs & files, which need
    to be created resp. uploaded.
    It invokes calls to subfunctions _create_dir, _upload_file, _upload_dir to be implemented
    by the concrete implementations.

    Note that the file interface is defined in the given verbose way to support also image creation,
    so information about required files & dirs is available as detailed as possible.
    """

    def __init__(self):
        # Set of directories to be created recursively
        self.create_dir_entries = set()
        # List of files to be uploaded
        self.upload_file_entries = list()

    def prepare_upload(self, local_path: str, remote_path: str, overwrite=utils.Overwrite.ALWAYS):
        # Single file
        if os.path.isfile(local_path):
            self._parse_remote_dir(remote_path)
            self.upload_file_entries.append(
                (local_path, os.path.join(remote_path, os.path.basename(local_path))))
        # Some filter for files
        elif "*." in local_path:
            local_paths = glob.glob(local_path, recursive=True)
            # Flatten the dir hierarchy and copy everything into remote_path
            self._parse_remote_dir(remote_path)
            for path in local_paths:
                effective_remote_path = os.path.join(remote_path, os.path.basename(path))
                self.upload_file_entries.append((path, effective_remote_path))
        # Directory or its contents
        else:
            # If source is a dir, we want to remember the dir name
            if os.path.isdir(local_path):
                local_root_dir = local_path
                remote_root_dir = os.path.join(remote_path, os.path.basename(local_path))
                glob_string = os.path.join(local_path, "**")
            else:
                local_root_dir = os.path.dirname(local_path)
                remote_root_dir = remote_path
                glob_string = local_path
                # For a glob with dir's contents, expand it to give also files
                if local_path.endswith("/*"):
                    glob_string = local_path + "*"
            local_paths = glob.glob(glob_string, recursive=True)
            start_idx = 0
            if os.path.isdir(local_paths[0]) and os.path.samefile(local_root_dir, local_paths[0]):
                start_idx = 1
            for path in local_paths[start_idx:]:
                # HINT: root_dir keyword in glob only supported from Python 3.10
                effective_remote_path = os.path.join(remote_root_dir, os.path.relpath(path, local_root_dir))
                if os.path.isfile(path):
                    self._parse_remote_dir(os.path.dirname(effective_remote_path))
                    self.upload_file_entries.append((path, effective_remote_path))
                else:
                    self._parse_remote_dir(effective_remote_path)

    def do_upload(self):
        list_of_dirs = sorted(self.create_dir_entries)
        debug_str = "Required remote dirs: " + ";".join(list_of_dirs)
        logger.debug(debug_str)
        # Remove all duplicate entries first
        self.upload_file_entries = list(set([i for i in self.upload_file_entries]))
        self._assert_all_remote_paths_unique()
        self._create_dirs(self.create_dir_entries)
        for file in self.upload_file_entries:
            self._upload_file(file[0], file[1])
        # Reset the entries, not sure if we need this
        self.create_dir_entries: set[str] = set()
        self.upload_file_entries: list[tuple[str, str]] = list()

    def _parse_remote_dir(self, remote_dir: str):
        """Parse a remote directory to be considered for creation."""
        tmp_dir = remote_dir
        if tmp_dir.endswith("/."):
            tmp_dir = tmp_dir[:-2]
        while tmp_dir and tmp_dir not in self.create_dir_entries:
            self.create_dir_entries.add(tmp_dir)
            tmp_dir = tmp_dir[:tmp_dir.rfind("/")]

    def _assert_all_remote_paths_unique(self):
        """Assert that all remote paths are unique, so that none are overwritten."""
        remote_paths = {}
        for file in self.upload_file_entries:
            if file[1] in remote_paths and remote_paths[file[1]] != file[0]:
                raise ValueError(f"Duplicate remote path for file:\n{file[0]}, {file[1]}")
            remote_paths[file[1]] = file[0]

    def _create_dirs(self, remote_dirs: set):
        """Create a directory. To be overridden by an implementation."""

    def _upload_file(self, local_path: str, remote_path: str, overwrite: utils.Overwrite = utils.Overwrite.ALWAYS):
        """Upload a single file. To be overridden by an implementation."""
