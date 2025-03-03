# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: config.py
# Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
#            Andre Silva CC-AD/ESW4 (Maintainer)
# ----------------------------------------------------------------------------
"""Shared SCA project variables"""

from os import path

from common.config import config_parser_utils
from common.return_codes import log_and_exit, RC_MISSING_PARAMETER
from common.logger import LOGGER

DATASTORE_PATH = 'datastore_path'
PROJECT_ROOT = 'project_root'


def _is_filepath_only_basename(filepath):
    return not path.dirname(path.normpath(filepath))


class Config:
    """Class that abstracts the three hierarchical levels of configuration. \
    Read-only access to the variables themselves. \
    This is immutable by design"""

    __mandatory_variables = []
    __datastore_path = DATASTORE_PATH
    __project_root_name = PROJECT_ROOT

    def __init__(self, general_config: dict, target_config: dict,
                 commandline_config: dict, env_config: dict):
        self._general_config = general_config
        self._target_config = target_config
        self._commandline_config = commandline_config
        self._env_config = env_config
        self._check_for_required_variables()
        self.__project_root = self._get_cmd_env_target_or_general_config(
            self.__project_root_name)

    def _check_for_required_variables(self):
        missing_variables = {
            var
            for var in self.__mandatory_variables
            if self._get_cmd_env_target_or_general_config(var) is None
        }
        if missing_variables:
            LOGGER.error('The following mandatory variables are missing = %s',
                         missing_variables)
            log_and_exit(RC_MISSING_PARAMETER)

    def get_absolute_path_or_relative_to_project_root(self, config_path):
        """Gets an absolute path from a relative or just return
        the original path if the input is already absolute"""
        config_path = path.normpath(config_path)

        return config_path if path.isabs(config_path) else path.join(
            self.project_root, config_path)

    def _get_final_path_if_single_value_or_list_if_list(self, config_name):
        config_value = self._get_cmd_env_target_or_general_config(config_name)

        if isinstance(config_value, list):
            return config_value

        return self.get_absolute_path_or_relative_to_project_root(
            config_value) if config_value else None

    def _get_final_path_if_config_exists(self, path_config_name):
        config_path = self._get_cmd_env_target_or_general_config(
            path_config_name)
        return self.get_absolute_path_or_relative_to_project_root(
            config_path) if config_path else None

    def _get_cmd_env_target_or_general_config(self, config_name, default=None):
        LOGGER.debug('Looking up %s with default %s', config_name, default)
        lookup_dicts = {
            'cmd': self._commandline_config,
            'env': self._env_config,
            'target': self._target_config,
            'general': self._general_config
        }

        for name, lookup_dict in lookup_dicts.items():
            if config_name in lookup_dict:
                value = lookup_dict[config_name]
                LOGGER.debug('Returning from %s %s with value %s', name,
                             config_name, value)
                return value

        return default

    def _get_or_read_list_of_paths(self, config_name):
        config_value = self._get_final_path_if_single_value_or_list_if_list(
            config_name)
        LOGGER.debug('config_value %s', config_value)
        return config_parser_utils.create_list_of_elements_from_file_or_list(
            config_value)

    def get_path_relative_to_project_root(self, filepath):
        """Gets relative path to the project_root"""
        resolved_filepath = \
            self.get_absolute_path_or_relative_to_project_root(
                path.normpath(filepath)
            )
        LOGGER.debug(
            'Getting relative path to the project root for \
            filepath = %s resolved_filepath = %s', filepath, resolved_filepath)

        return resolved_filepath

    @property
    def datastore_path(self):
        """Gets the property datastore_path"""
        return self._get_cmd_env_target_or_general_config(
            self.__datastore_path)

    @property
    def project_root(self):
        """Gets the property project_root"""
        return self.__project_root

    @property
    def general_config(self):
        """Gets the property general_config"""
        return self._general_config

    @property
    def target_config(self):
        """Gets the property target_config"""
        return self._target_config

    @property
    def commandline_config(self):
        """Gets the property commandline_config"""
        return self._general_config

    @property
    def env_config(self):
        """Gets the property env_config"""
        return self._env_config
