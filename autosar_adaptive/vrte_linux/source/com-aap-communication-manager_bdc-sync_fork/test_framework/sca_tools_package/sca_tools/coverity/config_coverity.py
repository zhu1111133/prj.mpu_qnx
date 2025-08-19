# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: config_coverity.py
# Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
#            Andre Silva CC-AD/ESW4 (Maintainer)
# ----------------------------------------------------------------------------
"""Shared coverity project variables"""

from os import path, environ
from common.logger import LOGGER
from common.config.config import Config
from common.return_codes import log_and_exit, RC_MISSING_PARAMETER
from coverity.config_coverity_args import MANDATORY_VARIABLES, \
    PLATFORM_COMMAND_EXTENSION, \
    COV_BUILD_OPTION_LIST, COV_ANALYZE_OPTION_LIST, \
    TRANSLATION_UNITS_BLACKLIST, COV_EXPORT_BLACKLIST, \
    COV_EXPORT_WHITELIST, COVERITY_COMMIT_HOST, \
    COVERITY_COMMIT_DATAPORT, COVERITY_COMMIT_STREAM, \
    BUILD_COMMAND, COMPILER_LIST, \
    DATASTORE_TARGET, HELPER_TARGET, HELPER_SCRIPT_PATH, \
    COVERITY_PROJECT_PATH, COVERITY_BIN_PATH, \
    SKIP_EXIT_ON_ERROR, EXPORT_FORMAT, INCLUDE_TRIAGE_HISTORY, \
    TRIAGE_STORE, WEBAPI_URL, WEBAPI_PROJECT_NAME, WEBAPI_VIEW_NAME, \
    USE_PYTHON_BUILD_SHELL, COVERITY_USERNAME, COVERITY_PASSWORD
from coverity.coverity_commands import git_rev_parse


def _is_filepath_only_basename(filepath):
    return not path.dirname(path.normpath(filepath))


class CoverityConfig(Config):
    """Class that abstracts the four hierarchical levels of configuration.
    Read-only access to the variables themselves, excluding 'project_root'
    variable. This is immutable by design"""
    def __init__(self, general_config: dict, target_config: dict,
                 commandline_config: dict, env_config: dict):
        self._general_config = general_config
        self._target_config = target_config
        self._commandline_config = commandline_config
        self._load_environment_variables()
        self.__mandatory_variables = MANDATORY_VARIABLES
        super().__init__(general_config, target_config, commandline_config,
                         env_config)
        self._check_for_required_variables()

    def _load_environment_variables(self):
        LOGGER.info('Loading Environment Variables')
        self._verbose = bool(environ.get('VERBOSE'))
        LOGGER.info('VERBOSE is: %s', self._verbose)

    @property
    def platform_command_extension(self):
        """Gets the property platform_command_extension"""
        return self._get_cmd_env_target_or_general_config(
            PLATFORM_COMMAND_EXTENSION)

    @property
    def cov_build_option_list(self):
        """Gets the property cov_build_option_list"""
        return self._get_cmd_env_target_or_general_config(
            COV_BUILD_OPTION_LIST)

    @property
    def cov_analyze_option_list(self):
        """Gets the property cov_analyze_option_list"""
        return self._get_cmd_env_target_or_general_config(
            COV_ANALYZE_OPTION_LIST)

    @property
    def translation_units_blacklist(self):
        """Gets the property translation_units_blacklist"""
        return self._get_cmd_env_target_or_general_config(
            TRANSLATION_UNITS_BLACKLIST)

    @property
    def cov_export_blacklist(self):
        """Gets the property cov_export_blacklist"""
        return self._get_cmd_env_target_or_general_config(COV_EXPORT_BLACKLIST)

    @property
    def cov_export_whitelist(self):
        """Gets the property cov_export_whitelist"""
        return self._get_cmd_env_target_or_general_config(COV_EXPORT_WHITELIST)

    @property
    def coverity_commit_host(self):
        """Gets the property coverity_commit_host"""

        if self._get_cmd_env_target_or_general_config(
                COVERITY_COMMIT_HOST) == "":
            LOGGER.info("Datastore COVERITY_COMMIT_HOST empty, "
                        "using environment variable")
            try:
                coverity_commit_host = environ['COVERITY_COMMIT_HOST']
            except EnvironmentError:
                LOGGER.error("Environment variable not found")
                log_and_exit(RC_MISSING_PARAMETER)
        else:
            coverity_commit_host = self._get_cmd_env_target_or_general_config(
                COVERITY_COMMIT_HOST)
        return coverity_commit_host

    @property
    def coverity_commit_dataport(self):
        """Gets the property coverity_commit_dataport"""
        if self._get_cmd_env_target_or_general_config(
                COVERITY_COMMIT_DATAPORT) == "":
            LOGGER.info("Datastore COVERITY_COMMIT_DATAPORT empty, "
                        "using environment variable")
            try:
                coverity_port = environ['COVERITY_COMMIT_DATAPORT']
            except EnvironmentError:
                LOGGER.error("Environment variable not found")
                log_and_exit(RC_MISSING_PARAMETER)
        else:
            coverity_port = self._get_cmd_env_target_or_general_config(
                COVERITY_COMMIT_DATAPORT)
        return coverity_port

    @property
    def coverity_commit_stream(self):
        """Gets the property coverity_commit_stream"""
        try:
            coverity_stream = environ['COVERITY_COMMIT_STREAM']
        except EnvironmentError:
            LOGGER.error(
                "Environment variable COVERITY_COMMIT_STREAM not found, "
                "using datastore value")
            coverity_stream = self._get_cmd_env_target_or_general_config(
                COVERITY_COMMIT_STREAM)
        return coverity_stream

    @property
    def build_command(self):
        """Gets the property build_command"""
        return self._get_cmd_env_target_or_general_config(BUILD_COMMAND)

    @property
    def helper_logs_path(self):
        """Gets the property helper_logs_path"""
        return path.join(self.coverity_project_path, "helper_logs")

    @property
    def compiler_list(self):
        """Gets the property compiler_list"""
        return self._get_cmd_env_target_or_general_config(COMPILER_LIST)

    @property
    def datastore_target(self):
        """Gets the property datastore_target"""
        return self._get_cmd_env_target_or_general_config(DATASTORE_TARGET)

    @property
    def helper_script_path(self):
        """Gets the property helper_script_path"""
        return self._get_cmd_env_target_or_general_config(HELPER_SCRIPT_PATH)

    @property
    def helper_target(self):
        """Gets the property helper_target"""
        return self._get_cmd_env_target_or_general_config(HELPER_TARGET)

    @property
    def project_git_commit(self):
        """Gets the property project_git_commit"""
        def _get_git_hash():
            git_cmd_out, result = git_rev_parse(self)

            return git_cmd_out if result == 0 else "unknown"

        return _get_git_hash()

    @property
    def verbose(self):
        """Gets the property verbose"""
        return self._verbose

    @property
    def coverity_project_path(self):
        """Gets the property coverity_project_path"""
        return self._get_final_path_if_config_exists(COVERITY_PROJECT_PATH)

    @property
    def coverity_bin_path(self):
        """Gets the property coverity_bin_path"""
        return self._get_cmd_env_target_or_general_config(COVERITY_BIN_PATH)

    @property
    def skip_exit_on_error(self):
        """Gets the property skip_exit_on_error"""
        return self._get_cmd_env_target_or_general_config(SKIP_EXIT_ON_ERROR)

    @property
    def use_python_build_shell(self):
        """Gets the property use_python_build_shell"""
        return self._get_cmd_env_target_or_general_config(
            USE_PYTHON_BUILD_SHELL)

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
        return self._commandline_config

    @property
    def export_format(self):
        """Gets the property export_format"""
        return self._get_cmd_env_target_or_general_config(EXPORT_FORMAT,
                                                          default="xlsx")

    @property
    def include_triage_history(self):
        """Gets the property include_triage_history"""
        return self._get_cmd_env_target_or_general_config(
            INCLUDE_TRIAGE_HISTORY)

    @property
    def triage_store(self):
        """Gets the property triage_store"""
        return self._get_cmd_env_target_or_general_config(TRIAGE_STORE)

    @property
    def webapi_url(self):
        """Gets the property webapi_url"""
        return self._get_cmd_env_target_or_general_config(WEBAPI_URL)

    @property
    def webapi_project_name(self):
        """Gets the property webapi_project_name"""
        return self._get_cmd_env_target_or_general_config(WEBAPI_PROJECT_NAME)

    @property
    def webapi_view_name(self):
        """Gets the property webapi_view_name"""
        return self._get_cmd_env_target_or_general_config(WEBAPI_VIEW_NAME)

    @property
    def webapi_coverity_user(self):
        """Gets the property webapi_coverity_user"""
        return self._get_cmd_env_target_or_general_config(COVERITY_USERNAME)

    @property
    def webapi_coverity_passcode(self):
        """Gets the property webapi_coverity_passcode"""
        return self._get_cmd_env_target_or_general_config(COVERITY_PASSWORD)
