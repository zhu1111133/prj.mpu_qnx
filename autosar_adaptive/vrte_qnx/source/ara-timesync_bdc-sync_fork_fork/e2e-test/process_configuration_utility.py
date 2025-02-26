#!/usr/bin/env python3
# ================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------
# (c) [2024] ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy,
# use or distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ================================================================================

"""ProcessConfigurationUtility class definition, used to store Process configuration data."""

import logging
import os
from dataclasses import dataclass, field
from pathlib import Path, PosixPath
from typing import Dict, List, Optional, Union

from pytatoo.target.log_watcher import LogWatcher

LOGGER: logging.Logger = logging.getLogger(__name__)


@dataclass
class ProcessConfigurationUtility:   # pylint: disable=too-many-instance-attributes

    executable_path: PosixPath
    name: Optional[str] = None
    actual_process_name: Optional[str] = None
    arguments: List[str] = field(default_factory=list)
    environment_variables: Dict[str, str] = field(default_factory=dict)
    pre_execution_command: Optional[str] = None
    optional: bool = False
    logwatcher_start: Optional[LogWatcher] = None
    log_watcher_log_file: Optional[PosixPath] = None
    log_watcher_string: Optional[str] = None
    log_to_file: bool = False
    is_googletest: bool = False
    create_coverage_data: bool = False
    local_report_path: Optional[Path] = None
    monitor_process: bool = True
    expected_exit_code: int = 0
    log_stdout: bool = True
    log_stderr: bool = True
    log_path_stdout: Optional[Path] = None
    log_path_stderr: Optional[Path] = None
    uid: Optional[int] = None
    gid: Optional[int] = None
    sgids: Optional[List[int]] = None
    neutrino_secpol_type: Optional[Union[PosixPath, str]] = None
    working_directory: Optional[PosixPath] = None

    def __post_init__(self):
        """Post init method."""
        if self.name is None:
            self.name = self.executable_path.name

        # Set actual_process_name if not provided
        if self.actual_process_name is None:
            self.actual_process_name = self.executable_path

        if os.sep in self.name:
            LOGGER.error('Process name "%s" contains invalid character "%s"', self.name, os.sep)
            raise RuntimeError('Process name contains invalid character.')

        if self.working_directory is None:
            self.working_directory = self.executable_path.parent

        if self.logwatcher_start:
            if self.log_watcher_log_file is None or self.log_watcher_string is None:
                LOGGER.error(
                    'Missing LogWatcher configuration, log_watcher_log_file or log_watcher_string are mandatory to '
                    'configure.'
                )
                raise RuntimeError('Missing LogWatcher configuration')

        if self.uid is None:
            if self.gid is not None:
                LOGGER.error('Missing UID configuration, GID is set and requires UID to be set.')
                raise RuntimeError('Missing UID configuration.')

            if self.sgids is not None and len(self.sgids) > 0:
                LOGGER.error('Missing UID configuration, SGIDs are set and require UID to be set.')
                raise RuntimeError('Missing UID configuration.')

    def set_environment_variable(self, name: str, value: str):
        """Method to set environment variable.

        Args:
            name (str): Environment variable name.
            value (str): Value of the environment variable.
        """
        LOGGER.info('Setting environment variable %s with value %s', name, value)
        self.environment_variables[name] = value

    def append_to_environment_variable(self, name: str, value: str, delimiter: Optional[str] = ''):
        """Method to append value to existing environment or create a variable if not present.

        Args:
            name (str): Environment variable name.
            value (str): Value of the environment variable.
            delimiter (Optional[str], optional): Separation between values in the environment variable. Defaults to ''.
        """
        if name in self.environment_variables:
            LOGGER.info('Appending to environment variable %s with value %s', name, value)
            if delimiter is None:
                delimiter = ''
            self.environment_variables[name] = self.environment_variables[name] + delimiter + value
        else:
            self.set_environment_variable(name, value)

    def clear_environment_variable(self, name: str):
        """Method to clear an environment variable.

        Args:
            name (str): Environment variable name.
        """
        if name in self.environment_variables:
            LOGGER.info('Clearing environment variable %s', name)
            del self.environment_variables[name]
