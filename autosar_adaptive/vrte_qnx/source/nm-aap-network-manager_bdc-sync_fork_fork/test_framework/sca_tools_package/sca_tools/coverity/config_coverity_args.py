# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename:  config_coverity_args.py
# Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
#            Andre Silva CC-AD/ESW4 (Maintainer)
# ----------------------------------------------------------------------------
"""Defines variable mappings for the coverity helper config"""

# CONFIG/PARSING VARIABLES
COVERITY_COMMIT_HOST = 'coverity_commit_host'
COVERITY_COMMIT_DATAPORT = 'coverity_commit_dataport'
COVERITY_COMMIT_STREAM = 'coverity_commit_stream'
COVERITY_PASSWORD = 'coverity_password'
COVERITY_USERNAME = 'coverity_username'
COV_BUILD_OPTION_LIST = 'cov_build_option_list'
COV_ANALYZE_OPTION_LIST = 'cov_analyze_option_list'
COMPILER_LIST = 'compiler_list'
DATASTORE_PATH = 'datastore_path'
DATASTORE_TARGET = 'datastore_target'
INCLUDE_TRIAGE_HISTORY = 'include_triage_history'
TRANSLATION_UNITS_BLACKLIST = 'translation_units_blacklist'
HELPER_TARGET = 'helper_target'
COVERITY_BIN_PATH = 'coverity_bin_path'
COVERITY_PROJECT_PATH = 'coverity_project_path'
PLATFORM_COMMAND_EXTENSION = 'platform_command_extension'
PROJECT_ROOT = 'project_root'
SKIP_EXIT_ON_ERROR = 'skip_exit_on_error'
TRIAGE_STORE = 'triage_store'
BUILD_COMMAND = 'build_command'
USE_PYTHON_BUILD_SHELL = 'use_python_build_shell'
CLI_VERSION_STRING = 'cli_version_string'
HELPER_SCRIPT_PATH = 'helper_script_path'
EXPORT_FORMAT = 'export_format'
WEBAPI_URL = 'webapi_url'
WEBAPI_PROJECT_NAME = 'webapi_project_name'
WEBAPI_VIEW_NAME = 'webapi_view_name'
COV_EXPORT_WHITELIST = "cov_export_whitelist"
COV_EXPORT_BLACKLIST = "cov_export_blacklist"

BASE_CONFIG_LEVEL = {
    COVERITY_COMMIT_HOST, COVERITY_COMMIT_DATAPORT, COVERITY_COMMIT_STREAM,
    COVERITY_PASSWORD, COVERITY_USERNAME, COMPILER_LIST, COV_BUILD_OPTION_LIST,
    COV_ANALYZE_OPTION_LIST, DATASTORE_TARGET, INCLUDE_TRIAGE_HISTORY,
    TRANSLATION_UNITS_BLACKLIST, COVERITY_PROJECT_PATH, EXPORT_FORMAT,
    PROJECT_ROOT, SKIP_EXIT_ON_ERROR, TRIAGE_STORE, BUILD_COMMAND,
    COVERITY_BIN_PATH, USE_PYTHON_BUILD_SHELL, CLI_VERSION_STRING, WEBAPI_URL,
    WEBAPI_PROJECT_NAME, WEBAPI_VIEW_NAME, COV_EXPORT_WHITELIST,
    COV_EXPORT_BLACKLIST
}

TARGET_CONFIG_LEVEL = {
    *BASE_CONFIG_LEVEL, DATASTORE_TARGET, HELPER_TARGET, COVERITY_PROJECT_PATH
}

MANDATORY_VARIABLES = [PROJECT_ROOT, COVERITY_PROJECT_PATH, COVERITY_BIN_PATH]

ARGS_PARSE_TO_CONFIG = [
    ('build_shell', USE_PYTHON_BUILD_SHELL),
    ('datastore_path', DATASTORE_PATH),
    ('datastore_target', DATASTORE_TARGET),
    ('helper_target', HELPER_TARGET),
    ('include_triage_history', INCLUDE_TRIAGE_HISTORY),
    ('export_format', EXPORT_FORMAT),
    ('project_root', PROJECT_ROOT),
    ('coverity_bin_path', COVERITY_BIN_PATH),
    ('helper_script_path', HELPER_SCRIPT_PATH),
    ('coverity_project_path', COVERITY_PROJECT_PATH),
    ('skip_exit_on_error', SKIP_EXIT_ON_ERROR),
]
