# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	config_qac_args.py
# Author(s): 	Andre Silva (CC-AD/ESW4)
# ----------------------------------------------------------------------------
"""Defines variable mappings for the helix helper config"""

# CONFIG/PARSING VARIABLES
ACF_FILE = 'acf_file'
ANALYZE_FILE = 'analyze_file'
ANALYZE_LIST = 'analyze_list'
ANALYZE_PARAMS = 'analyze_params'
COMPILER_LIST = 'compiler_list'
CLEANUP_ON_CREATE = 'cleanup_on_create'
CUSTOM_HELP_PATH = 'custom_help_path'
DATASTORE_PATH = 'datastore_path'
DATASTORE_TARGET = 'datastore_target'
EXPORT_FORMAT = 'export_format'
GENERATE_HTML = 'generate_html'
HELPER_CREATE_BASELINE = 'helper_create_baseline'
HELPER_LOGS_PATH = 'helper_logs_path'
HELPER_REMOVE_FILE_LIST = 'helper_remove_file_list'
HELPER_SCRIPT_PATH = 'helper_script_path'
HELPER_SUPPRESS_C_HEADER = 'helper_suppress_c_header'
HELPER_SUPPRESS_FILE_LIST_A = 'helper_suppress_file_list_a'
HELPER_SUPPRESS_FILE_LIST_S = 'helper_suppress_file_list_s'
HELPER_TARGET = 'helper_target'
IGNORE_IDS = 'ignore_ids'
INPUT_NINJA_JSON = 'input_ninja_json'
LICENSE_SERVERS = 'license_servers'
LOCAL_BASELINE_PATH = 'local_baseline_path'
QAC_BIN_PATH = 'qac_bin_path'
QAC_LOGGING_LEVEL = 'qac_logging_level'
QACLI = 'qacli'
QAGUI = 'qagui'
NCF_FILE = 'ncf_file'
QAC_ANALYSIS_PATH_BLACKLIST = 'qac_analysis_path_blacklist'
QAC_MODULES = 'qac_modules'
QAC_PROJECT_PATH = 'qac_project_path'
QAC_CONFIG_PATH = 'qac_config_path'
QAC_SYNC_PATH_BLACKLIST = 'qac_sync_path_blacklist'
QAC_SYNC_SETTINGS_INCLUDE_PATH = 'qac_sync_settings_include_path'
QAVIEW_CSV = 'qaview_csv'
QAV_PASSWORD = 'qav_password'
QAV_USERNAME = 'qav_username'
QAV_PROJECT_NAME = 'qav_project_name'
QAV_PROJECT_SNAPSHOT = 'qav_project_snapshot'
QAV_SERVER_URL = 'qav_server_url'
QAV_UPLOAD_SOURCE = 'qav_upload_source'
PROJECT_ROOT = 'project_root'
RCF_FILE = 'rcf_file'
SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_0 = \
    'severity_level_fail_threshold_for_level_0'
SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_1 = \
    'severity_level_fail_threshold_for_level_1'
SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_2 = \
    'severity_level_fail_threshold_for_level_2'
SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_3 = \
    'severity_level_fail_threshold_for_level_3'
SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_4 = \
    'severity_level_fail_threshold_for_level_4'
SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_5 = \
    'severity_level_fail_threshold_for_level_5'
SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_6 = \
    'severity_level_fail_threshold_for_level_6'
SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_7 = \
    'severity_level_fail_threshold_for_level_7'
SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_8 = \
    'severity_level_fail_threshold_for_level_8'
SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_9 = \
    'severity_level_fail_threshold_for_level_9'
SKIP_EXIT_ON_ANALYSIS_RETURN_CODES = 'skip_exit_on_analysis_return_codes'
SKIP_EXIT_ON_BUILD_RETURN_CODES = 'skip_exit_on_build_return_codes'
SYNC_BUILD_COMMAND = 'sync_build_command'
SYNC_BUILD_LOG_FILE = 'sync_build_log_file'
SYNC_BUILD_LOG_VIA_ARG = 'sync_build_log_via_arg'
SYNC_TYPE_JSON_PATH_PATTERN_WHITELIST = 'sync_type_json_path_pattern_whitelist'
SYNC_TYPE = 'sync_type'
USE_PYTHON_BUILD_SHELL = 'use_python_build_shell'
USE_SONARQUBE = 'use_sonarqube'
USE_SOURCE_ROOT = 'use_source_root'
USE_VSCODE_INTEGRATION = 'use_vscode_integration'
USER_MESSAGES = 'user_messages'
VCF_FILE = 'vcf_file'
CLI_VERSION_STRING = 'cli_version_string'

BASE_CONFIG_LEVEL = {
    ACF_FILE, ANALYZE_LIST, ANALYZE_PARAMS, CLEANUP_ON_CREATE,
    CLI_VERSION_STRING, COMPILER_LIST, CUSTOM_HELP_PATH, DATASTORE_TARGET,
    EXPORT_FORMAT, GENERATE_HTML, HELPER_LOGS_PATH, HELPER_REMOVE_FILE_LIST,
    HELPER_SUPPRESS_C_HEADER, HELPER_SUPPRESS_FILE_LIST_A,
    HELPER_SUPPRESS_FILE_LIST_S, INPUT_NINJA_JSON, LICENSE_SERVERS,
    LOCAL_BASELINE_PATH, NCF_FILE, QACLI, QAC_ANALYSIS_PATH_BLACKLIST,
    QAC_LOGGING_LEVEL, QAC_MODULES, QAC_BIN_PATH, QAC_CONFIG_PATH,
    QAC_SYNC_PATH_BLACKLIST, QAC_SYNC_SETTINGS_INCLUDE_PATH, QAGUI,
    QAV_PASSWORD, QAV_USERNAME, QAV_PROJECT_NAME, QAV_PROJECT_SNAPSHOT,
    QAV_SERVER_URL, QAV_UPLOAD_SOURCE, QAVIEW_CSV, PROJECT_ROOT, RCF_FILE,
    SKIP_EXIT_ON_ANALYSIS_RETURN_CODES, SKIP_EXIT_ON_BUILD_RETURN_CODES,
    SYNC_BUILD_LOG_FILE, SYNC_BUILD_COMMAND, SYNC_TYPE,
    SYNC_TYPE_JSON_PATH_PATTERN_WHITELIST, USE_PYTHON_BUILD_SHELL,
    USER_MESSAGES, USE_SONARQUBE, USE_VSCODE_INTEGRATION, VCF_FILE
}

TARGET_CONFIG_LEVEL = {
    *BASE_CONFIG_LEVEL, ANALYZE_FILE, DATASTORE_TARGET, HELPER_TARGET,
    QAC_PROJECT_PATH
}

MANDATORY_VARIABLES = [
    ACF_FILE, QACLI, QAGUI, PROJECT_ROOT, QAC_PROJECT_PATH, QAC_BIN_PATH,
    SYNC_TYPE, RCF_FILE, VCF_FILE
]

ARGS_PARSE_TO_CONFIG = [
    ('analyze_file', ANALYZE_FILE),
    ('analyse_list', ANALYZE_LIST),
    ('build_shell', USE_PYTHON_BUILD_SHELL),
    ('cleanup_on_create', CLEANUP_ON_CREATE),
    ('datastore_path', DATASTORE_PATH),
    ('datastore_target', DATASTORE_TARGET),
    ('export_format', EXPORT_FORMAT),
    ('generate_html', GENERATE_HTML),
    ('helper_create_baseline', HELPER_CREATE_BASELINE),
    ('helper_logs_path', HELPER_LOGS_PATH),
    ('helper_remove_file_list', HELPER_REMOVE_FILE_LIST),
    ('helper_set_baseline', LOCAL_BASELINE_PATH),
    ('helper_suppress_c_header', HELPER_SUPPRESS_C_HEADER),
    ('helper_suppress_file_list_a', HELPER_SUPPRESS_FILE_LIST_A),
    ('helper_suppress_file_list_s', HELPER_SUPPRESS_FILE_LIST_S),
    ('helper_target', HELPER_TARGET),
    ('ignore_ids', IGNORE_IDS),
    ('input_ninja_json', INPUT_NINJA_JSON),
    ('project_root', PROJECT_ROOT),
    ('qac_bin_path', QAC_BIN_PATH),
    ('helper_script_path', HELPER_SCRIPT_PATH),
    ('qac_logging_level', QAC_LOGGING_LEVEL),
    ('qac_config_path', QAC_CONFIG_PATH),
    ('qac_project_path', QAC_PROJECT_PATH),
    ('qav_project_name', QAV_PROJECT_NAME),
    ('qav_project_snapshot', QAV_PROJECT_SNAPSHOT),
    ('qav_server_url', QAV_SERVER_URL),
    ('qav_upload_source', QAV_UPLOAD_SOURCE),
    ('qaview_csv', QAVIEW_CSV),
    ('sync_build_log_via_arg', SYNC_BUILD_LOG_VIA_ARG),
    ('severity_level_fail_threshold_for_level_0',
     SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_0),
    ('severity_level_fail_threshold_for_level_1',
     SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_1),
    ('severity_level_fail_threshold_for_level_2',
     SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_2),
    ('severity_level_fail_threshold_for_level_3',
     SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_3),
    ('severity_level_fail_threshold_for_level_4',
     SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_4),
    ('severity_level_fail_threshold_for_level_5',
     SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_5),
    ('severity_level_fail_threshold_for_level_6',
     SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_6),
    ('severity_level_fail_threshold_for_level_7',
     SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_7),
    ('severity_level_fail_threshold_for_level_8',
     SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_8),
    ('severity_level_fail_threshold_for_level_9',
     SEVERITY_LEVEL_FAIL_THRESHOLD_FOR_LEVEL_9),
    ('skip_exit_on_analysis_return_codes', SKIP_EXIT_ON_ANALYSIS_RETURN_CODES),
    ('skip_exit_on_build_return_codes', SKIP_EXIT_ON_BUILD_RETURN_CODES),
    ('sonarqube', USE_SONARQUBE),
    ('source_root', USE_SOURCE_ROOT),
    ('vscode_integration', USE_VSCODE_INTEGRATION),
]
