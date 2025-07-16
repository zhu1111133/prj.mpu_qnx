# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: config_find_includes.py
# Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
#            Andre Silva CC-AD/ESW4 (Maintainer)
# ----------------------------------------------------------------------------
"""Shared find_includes project variables"""

import os

from common.config.config import Config
from find_includes.config_find_includes_args import CODE_DIRS_FILE, \
        DATASTORE_TARGET, FIND_INCLUDE_STRATEGY, BLACKLIST_PATTERN, \
        FROM_LIST, FROM_STDIN, HELPER_LOGS_PATH, HEADER_EXTENSIONS, \
        MERGE_BASE, OUTPUT_FILE, SOURCE_EXTENSIONS, SOURCE_OUTPUT_EXTENSIONS, \
        THIRDPARTY_PREFIXES, TO_STDOUT


class FIConfig(Config):
    """Class that abstracts the three hierarchical levels of configuration. \
    Read-only access to the variables themselves. \
    This is immutable by design"""
    @property
    def datastore_target(self):
        """Gets the property datastore_target"""
        return self._get_cmd_env_target_or_general_config(DATASTORE_TARGET)

    @property
    def from_list(self):
        """Gets the property from_list"""
        return self._get_or_read_list_of_paths(FROM_LIST)

    @property
    def output_file(self):
        """Gets the property output_file"""
        return self._get_cmd_env_target_or_general_config(OUTPUT_FILE)

    @property
    def find_include_strategy(self):
        """Gets the property find_include_strategy"""
        return self._get_cmd_env_target_or_general_config(
            FIND_INCLUDE_STRATEGY, default='all')

    @property
    def merge_base(self):
        """Gets the property merge_base"""
        return self._get_cmd_env_target_or_general_config(
            MERGE_BASE, default="origin/develop")

    @property
    def code_dirs_file(self):
        """Gets the property code_dirs_file"""
        return self._get_or_read_list_of_paths(CODE_DIRS_FILE)

    @property
    def thirdparty_prefixes(self):
        """Gets the property thirdparty_prefixes"""
        return self._get_or_read_list_of_paths(THIRDPARTY_PREFIXES)

    @property
    def blacklist_pattern(self):
        """Gets the property blacklist_pattern"""
        return self._get_or_read_list_of_paths(BLACKLIST_PATTERN)

    @property
    def header_extensions(self):
        """Gets the property header_extensions"""
        return self._get_cmd_env_target_or_general_config(
            HEADER_EXTENSIONS, default=[".hpp", ".h", ".inl"])

    @property
    def source_extensions(self):
        """Gets the property source_extensions"""
        return self._get_cmd_env_target_or_general_config(
            SOURCE_EXTENSIONS, default=[".cpp", ".c", ".inl"])

    @property
    def source_output_extensions(self):
        """Gets the property source_output_extensions"""
        output_extensions = self._get_cmd_env_target_or_general_config(
            SOURCE_OUTPUT_EXTENSIONS, default=(".cpp", ".c"))

        return output_extensions if output_extensions is tuple else tuple(
            output_extensions)

    @property
    def from_stdin(self):
        """Gets the property from_stdin"""
        return self._get_cmd_env_target_or_general_config(FROM_STDIN)

    @property
    def to_stdout(self):
        """Gets the property to_stdout"""
        return self._get_cmd_env_target_or_general_config(TO_STDOUT)

    @property
    def helper_logs_path(self):
        """Gets the property helper_logs_path"""
        filepath = self._get_cmd_env_target_or_general_config(
            HELPER_LOGS_PATH, default=os.getcwd())

        return self.get_path_relative_to_project_root(filepath)
