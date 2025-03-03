# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: config_qac.py
# Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
#            Andre Silva CC-AD/ESW4 (Maintainer)
# ----------------------------------------------------------------------------
"""Shared sca_tools QAC project variables"""

from qac.constants import LEVELS
from os import path, environ

from common.logger import LOGGER
from common.config.config import Config
from common.return_codes import log_and_exit, RC_CONFIG_NOT_FOUND, \
    RC_INVALID_FILEPATH
from qac.config_qac_args import *
from qac.qac_version import QacVersion
from qac.qac_commands import cli_version, cli_config_folder, \
    git_rev_parse
from qac.qac import update_baseline as qac_update_baseline

from qac import finder
from qac.finder import SearchablePath


def _is_filepath_only_basename(filepath):
    return not path.dirname(path.normpath(filepath))


# pylint: disable=too-many-public-methods
class QACConfig(Config):
    """Class that abstracts the three hierarchical levels of configuration. \
    Read-only access to the variables themselves. \
    This is immutable by design"""
    def __init__(self, general_config: dict, target_config: dict,
                 commandline_config: dict, env_config: dict):
        self.__mandatory_variables = MANDATORY_VARIABLES
        self._cli_version_string = None
        self._helix_config_path = None
        self._verbose = False
        self._load_environment_variables()
        self._final_baseline_path_cache = None
        super().__init__(general_config, target_config, commandline_config,
                         env_config)
        self._determine_helix_configuration_path()
        self._create_failure_threshold_properties()

    def _load_environment_variables(self):
        LOGGER.info('Loading Environment Variables')
        self._verbose = bool(environ.get('VERBOSE'))
        LOGGER.info('VERBOSE is: %s', self._verbose)

    def _create_failure_threshold_properties(self):
        """Creates """
        for level in reversed(LEVELS):
            setattr(
                self, 'fail_' + str(level),
                self._get_cmd_env_target_or_general_config(
                    'severity_level_fail_threshold_for_level_' + str(level)))

    def _check_for_helix_installation(self):
        if not path.exists(self.qacli):
            LOGGER.error('QAC executable could not be found in path %s. %s',
                         self.qacli,
                         'Please install it with TCC, iSM or manually.')
            log_and_exit(RC_INVALID_FILEPATH)

    def _determine_helix_configuration_path(self):
        """Determines the helix configuration path based on the QAC version and
        the OS. e.g
            If PRQA and Linux           -> /home/my_username/.config/PRQA.
            If QAC 2019.1 and Windows ->
                    C:\\Users\\my_username_\\AppData\\Local\\Perforce\\2019.1_WIN64
        """
        self._check_for_helix_installation()
        self._cli_version_string = cli_version(self)[0]
        helix_base_path = path.dirname(
            path.dirname(path.normpath(self.qac_bin_path)))
        helix_config_basename = path.basename(helix_base_path)
        LOGGER.debug('helix_base_path = %s\nhelix_config_basename = %s',
                     helix_base_path, helix_config_basename)

        qac_version = QacVersion(self.cli_version_string)
        (major, _) = qac_version.major_minor()
        if qac_version.is_helix() and major >= 2020:
            os_config_folder = path.normpath(
                cli_config_folder(self)[0].split('\n')[-1])
        else:
            os_config_folder = path.normpath(
                cli_config_folder(self)[0].split('=')[1].strip())

        self._helix_config_path = path.join(os_config_folder,
                                            helix_config_basename)

        LOGGER.info('QAC configuration path is %s', self._helix_config_path)

    def _create_searchable_paths(self):
        searchable_filepaths = []
        if self.qac_config_path:
            paths_to_append = self.qac_config_path
            if isinstance(self.qac_config_path, str):
                paths_to_append = [self.qac_config_path]

            searchable_filepaths.extend([
                path.normpath(config_path) for config_path in paths_to_append
                if config_path
            ])

        searchable_filepaths.extend(
            [self._helix_config_path, self.project_root])

        return [
            SearchablePath(searchable_filepath, recursive=False)
            for searchable_filepath in searchable_filepaths
        ]

    def _find_in_searchable_paths(self, filepath, default_relative_path):
        if filepath:
            normalized_filepath = path.normpath(filepath)
            filepaths = [normalized_filepath]
            if default_relative_path:
                filepaths.append(
                    path.join(path.normpath(default_relative_path),
                              normalized_filepath))
            (found, result_filepath) = finder.find_files_in_search_paths(
                filepaths, self._create_searchable_paths())
            LOGGER.debug('Filepath %s found? %s with result %s', filepath,
                         found, result_filepath)
            return result_filepath

        return None

    def _find_config_path(self,
                          path_config_name,
                          default_relative_path,
                          exit_on_not_found=True):
        """Finds a path based on the current configs"""
        filepath = self._get_cmd_env_target_or_general_config(path_config_name)
        found_filepath = self._find_in_searchable_paths(
            filepath, default_relative_path)

        if filepath is not None and found_filepath is None:
            LOGGER.error('Config %s with filepath %s not found',
                         path_config_name, filepath)
            if exit_on_not_found:
                log_and_exit(RC_CONFIG_NOT_FOUND)

        return found_filepath

    @property
    def acf_file(self):
        """Gets the property acf_file"""
        return self._find_config_path(ACF_FILE, path.join('config', 'acf'))

    @property
    def analysis_path(self):
        """Gets the property analysis_path"""
        return path.join(self.qac_project_path, "helper_logs", "analysis")

    @property
    def analyze_file(self):
        """Gets the property analyze_file"""
        return self._get_cmd_env_target_or_general_config(ANALYZE_FILE)

    @property
    def analyze_list(self):
        """Gets the property analyze_list"""
        return self._get_cmd_env_target_or_general_config(ANALYZE_LIST)

    @property
    def analyze_params(self):
        """Gets the property analyze_params"""
        return self._get_cmd_env_target_or_general_config(ANALYZE_PARAMS)

    @property
    def sync_build_command(self):
        """Gets the property sync_build_command"""
        return self._get_cmd_env_target_or_general_config(SYNC_BUILD_COMMAND)

    @property
    def sync_build_log_file(self):
        """Gets the property sync_build_log_file"""
        return self._get_final_path_if_config_exists(SYNC_BUILD_LOG_FILE)

    @property
    def cleanup_on_create(self):
        """Gets the property cleanup_on_create"""
        return self._get_cmd_env_target_or_general_config(CLEANUP_ON_CREATE,
                                                          default=True)

    @property
    def cli_version_string(self):
        """Gets the property cli_version_string"""
        return self._cli_version_string

    @property
    def compiler_list(self):
        """Gets the property compiler_list"""
        compiler_list = self._get_cmd_env_target_or_general_config(
            COMPILER_LIST, default=[])

        compiler_ccts = [
            (compiler,
             self._find_in_searchable_paths(compiler,
                                            path.join('config', 'cct')))
            for compiler in compiler_list
        ]

        if not all(compiler_ccts):
            LOGGER.error('%s: \n%s\n\n',
                         'CCT list contains invalid configurations',
                         compiler_list)
            log_and_exit(RC_CONFIG_NOT_FOUND)

        return [cct_filepath for _, cct_filepath in compiler_ccts]

    @property
    def custom_help_path(self):
        """Gets the property custom_help_path"""
        return self._get_final_path_if_config_exists(CUSTOM_HELP_PATH)

    @property
    def datastore_target(self):
        """Gets the property datastore_target"""
        return self._get_cmd_env_target_or_general_config(DATASTORE_TARGET)

    @property
    def export_format(self):
        """Gets the property export_format"""
        return self._get_cmd_env_target_or_general_config(EXPORT_FORMAT,
                                                          default="xlsx")

    @property
    def generate_html(self):
        """Gets the property export_format"""
        return self._get_cmd_env_target_or_general_config(GENERATE_HTML)

    @property
    def helper_create_baseline(self):
        """Gets the property helper_create_baseline"""
        return self._get_cmd_env_target_or_general_config(
            HELPER_CREATE_BASELINE)

    @property
    def helper_logs_path(self):
        """Gets the property helper_logs_path"""
        filepath = self._get_cmd_env_target_or_general_config(
            HELPER_LOGS_PATH,
            default=path.join(self.qac_project_path, "helper_logs"))

        return self.get_path_relative_to_project_root(filepath)

    @property
    def helper_remove_file_list(self):
        """Gets the property helper_remove_file_list"""
        return self._get_or_read_list_of_paths(HELPER_REMOVE_FILE_LIST)

    @property
    def helper_script_path(self):
        """Gets the property helper_script_path"""
        return self._get_cmd_env_target_or_general_config(HELPER_SCRIPT_PATH)

    @property
    def helper_suppress_c_header(self):
        """Gets the property helper_suppress_c_header"""
        return self._get_cmd_env_target_or_general_config(
            HELPER_SUPPRESS_C_HEADER)

    @property
    def helper_suppress_file_list_a(self):
        """Gets the property helper_suppress_file_list_a"""
        filepath_or_none = self._get_or_read_list_of_paths(
            HELPER_SUPPRESS_FILE_LIST_A)
        return filepath_or_none if filepath_or_none else ""

    @property
    def helper_suppress_file_list_s(self):
        """Gets the property helper_suppress_file_list_s"""
        filepath_or_none = self._get_or_read_list_of_paths(
            HELPER_SUPPRESS_FILE_LIST_S)
        return filepath_or_none if filepath_or_none else ""

    @property
    def helper_target(self):
        """Gets the property helper_target"""
        return self._get_cmd_env_target_or_general_config(HELPER_TARGET)

    @property
    def input_ninja_json(self):
        """Gets the property input_ninja_json"""
        return self._get_cmd_env_target_or_general_config(INPUT_NINJA_JSON)

    @property
    def license_servers(self):
        """Gets the property license_servers"""
        default_servers = [
            "5065@rb-lic-rlm-prqa2.de.bosch.com",    # >= QAC 9.7
            "5065@rb-lic-rlm-prqa-gl.de.bosch.com",    # <= QAC 9.6
            "5065@rb-lic-rlm-prqa-cc.de.bosch.com"    # QAC++
        ]
        return self._get_cmd_env_target_or_general_config(
            LICENSE_SERVERS, default=default_servers)

    @property
    def local_baseline_path(self):
        """Gets the property local_baseline_path"""
        return self._get_final_path_if_config_exists(LOCAL_BASELINE_PATH)

    @property
    def local_baseline_cache_dir_path(self):
        """Gets the property local_baseline_cache_dir_path"""
        return path.join(self.qac_project_path, "prqa", "configs", "Initial",
                         "output")

    @property
    def local_baseline_cache_filepath(self):
        """Gets the property local_baseline_cache_filepath"""
        return path.join(self.local_baseline_cache_dir_path, 'files.sup')

    @property
    def final_baseline_path(self):
        """Gets the property final_baseline_path"""
        if not self._final_baseline_path_cache:
            self._final_baseline_path_cache = qac_update_baseline(self)

        return self._final_baseline_path_cache

    @property
    def qac_sync_settings_include_path(self):
        """Gets the property qac_sync_settings_include_path """
        return self._get_cmd_env_target_or_general_config(
            QAC_SYNC_SETTINGS_INCLUDE_PATH)

    @property
    def qac_logging_level(self):
        """Gets the property logging_level"""
        return self._get_cmd_env_target_or_general_config(QAC_LOGGING_LEVEL)

    @property
    def qacli(self):
        """Gets the property qacli"""
        return self._get_cmd_env_target_or_general_config(QACLI)

    @property
    def qagui(self):
        """Gets the property qagui"""
        return self._get_cmd_env_target_or_general_config(QAGUI)

    @property
    def qa_help_path(self):
        """Gets the property qa_help_path (directory)"""
        return path.dirname(self.qac_bin_path)

    @property
    def ncf_file(self):
        """Gets the property ncf_file"""
        return self._find_config_path(NCF_FILE, path.join('config', 'ncf'))

    @property
    def project_git_commit(self):
        def _get_git_hash():
            git_cmd_out, result = git_rev_parse(self)

            return git_cmd_out if result == 0 else "unknown"

        return _get_git_hash()

    @property
    def verbose(self):
        return self._verbose

    @property
    def sync_build_log_via_arg(self):
        """Gets the property sync_build_log_via_arg"""
        return self._get_final_path_if_config_exists(SYNC_BUILD_LOG_VIA_ARG)

    @property
    def qac_analysis_path_blacklist(self):
        """Gets the property qac_analysis_path_blacklist"""
        path_blacklist = self._get_cmd_env_target_or_general_config(
            QAC_ANALYSIS_PATH_BLACKLIST, default=[])

        return [
            self.get_absolute_path_or_relative_to_project_root(analysis_filter)
            for analysis_filter in path_blacklist
        ]

    @property
    def qac_modules(self):
        """Gets the property qac_modules"""
        return self._get_cmd_env_target_or_general_config(QAC_MODULES)

    @property
    def qac_bin_path(self):
        """Gets the property qac_bin_path"""
        return self._get_final_path_if_config_exists(QAC_BIN_PATH)

    @property
    def qac_config_path(self):
        """Gets the property qac_config_path"""
        return self._get_final_path_if_config_exists(QAC_CONFIG_PATH)

    @property
    def qac_log_path(self):
        """Gets the property qac_log_path"""
        return path.join(self._helix_config_path, 'app', 'logs')

    @property
    def qac_project_path(self):
        """Gets the property qac_project_path"""
        return self._get_final_path_if_config_exists(QAC_PROJECT_PATH)

    @property
    def qav_password(self):
        """Gets the property qav_password"""
        return self._get_cmd_env_target_or_general_config(QAV_PASSWORD)

    @property
    def qav_username(self):
        """Gets the property qav_username"""
        return self._get_cmd_env_target_or_general_config(QAV_USERNAME)

    @property
    def qav_project_name(self):
        """Gets the property qav_project_name"""
        return self._get_cmd_env_target_or_general_config(QAV_PROJECT_NAME)

    @property
    def qav_project_snapshot(self):
        """Gets the property qav_project_snapshot"""
        return self._get_cmd_env_target_or_general_config(QAV_PROJECT_SNAPSHOT)

    @property
    def qav_server_url(self):
        """Gets the property qav_server_url"""
        return self._get_cmd_env_target_or_general_config(QAV_SERVER_URL)

    @property
    def qav_upload_source(self):
        """Gets the property qav_upload_source"""
        return self._get_cmd_env_target_or_general_config(QAV_UPLOAD_SOURCE)

    @property
    def helix_config_project_xml_path(self):
        """Gets the property qac_log_path"""
        return path.join(self._helix_config_path, 'app',
                         'qa-framework-app.xml')

    @property
    def project_reports_path(self):
        """Gets the property project_reports_path"""
        return path.join(self.qac_project_path, "prqa", "configs", "Initial",
                         "reports")

    @property
    def project_sync_path_blacklist(self):
        """Gets the property project_sync_path_blacklist"""
        return self._get_cmd_env_target_or_general_config(
            QAC_SYNC_PATH_BLACKLIST, default=[])

    @property
    def sync_type(self):
        """Gets the property sync_type"""
        return self._get_cmd_env_target_or_general_config(SYNC_TYPE)

    @property
    def rcf_file(self):
        """Gets the property rcf_file"""
        return self._find_config_path(RCF_FILE, path.join('config', 'rcf'))

    @property
    def skip_exit_on_analysis_return_codes(self):
        """Gets the property skip_exit_on_analysis_return_codes"""
        return self._get_cmd_env_target_or_general_config(
            SKIP_EXIT_ON_ANALYSIS_RETURN_CODES)

    @property
    def skip_exit_on_build_return_codes(self):
        """Gets the property skip_exit_on_build_return_codes"""
        return self._get_cmd_env_target_or_general_config(
            SKIP_EXIT_ON_BUILD_RETURN_CODES, default=[0])

    @property
    def state_filepath(self):
        """Gets the property state_filepath"""
        return path.join(self.qac_project_path, 'state.json.zip')

    @property
    def sync_type_json_path_pattern(self):
        """Gets the property sync_type_json_path_pattern"""
        return self._get_cmd_env_target_or_general_config(
            SYNC_TYPE_JSON_PATH_PATTERN_WHITELIST)

    @property
    def use_flist(self):
        """Gets the property use_flist"""
        return self.analyze_file != 'no'

    @property
    def use_python_build_shell(self):
        """Gets the property use_python_build_shell"""
        return self._get_cmd_env_target_or_general_config(
            USE_PYTHON_BUILD_SHELL)

    @property
    def use_source_root(self):
        """Gets the property use_source_root"""
        return self._get_cmd_env_target_or_general_config(USE_SOURCE_ROOT)

    @property
    def use_sonarqube(self):
        """Gets the property use_sonarqube"""
        return self._get_cmd_env_target_or_general_config(USE_SONARQUBE)

    @property
    def use_vscode_integration(self):
        """Gets the property use_vscode_integration"""
        return self._get_cmd_env_target_or_general_config(
            USE_VSCODE_INTEGRATION)

    @property
    def user_messages(self):
        """Gets the property user_messages"""
        return self._find_config_path(
            USER_MESSAGES, path.join('user_library', 'user_messages'))

    @property
    def vcf_file(self):
        """Gets the property vcf_file"""
        return self._find_config_path(VCF_FILE, path.join('config', 'vcf'))

    @property
    def via_path(self):
        """Gets the property via_path"""
        return path.join(self.helper_logs_path, 'suppressions')

    @property
    def optimization(self):
        """Gets the property string if an optimization flag is possible"""
        return "--optimize" if QacVersion(
            self._cli_version_string).is_helix() else None

    @property
    def qaview_csv(self):
        """Gets the property qaview_csv"""
        return self._get_cmd_env_target_or_general_config(QAVIEW_CSV)

    @property
    def ignore_ids(self):
        """Gets ids of specified errors to ignore"""
        return self._get_cmd_env_target_or_general_config(IGNORE_IDS)
