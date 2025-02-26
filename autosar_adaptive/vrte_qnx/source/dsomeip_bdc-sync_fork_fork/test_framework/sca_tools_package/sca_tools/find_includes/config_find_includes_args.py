# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	config_find_includes_args.py
# Author(s): 	Andre Silva (CC-AD/ESW4)
# ----------------------------------------------------------------------------
"""Defines variable mappings for the find_includes functionality \
    of helix helper config"""

from common.config.config import PROJECT_ROOT, DATASTORE_PATH

# CONFIG/PARSING VARIABLES
CODE_DIRS_FILE = 'code_dirs_file'
DATASTORE_TARGET = 'datastore_target'
BLACKLIST_PATTERN = 'blacklist_pattern'
FIND_INCLUDE_STRATEGY = 'find_include_strategy'
FROM_LIST = 'from_list'
FROM_STDIN = 'from_stdin'
HEADER_EXTENSIONS = 'header_extensions'
HELPER_LOGS_PATH = 'helper_logs_path'
MERGE_BASE = 'merge_base'
OUTPUT_FILE = 'output_file'
PROJECT_ROOT = 'project_root'
SOURCE_EXTENSIONS = 'source_extensions'
SOURCE_OUTPUT_EXTENSIONS = 'source_output_extensions'
THIRDPARTY_PREFIXES = 'thirdparty_prefixes'
TO_STDOUT = 'to_stdout'

BASE_CONFIG_LEVEL = {
    BLACKLIST_PATTERN, CODE_DIRS_FILE, FIND_INCLUDE_STRATEGY, FROM_LIST,
    HEADER_EXTENSIONS, HELPER_LOGS_PATH, OUTPUT_FILE, MERGE_BASE, PROJECT_ROOT,
    SOURCE_EXTENSIONS, THIRDPARTY_PREFIXES, SOURCE_OUTPUT_EXTENSIONS
}

TARGET_CONFIG_LEVEL = {*BASE_CONFIG_LEVEL, DATASTORE_TARGET}

ARGS_PARSE_TO_CONFIG = [('code_dirs_file', CODE_DIRS_FILE),
                        ('datastore_path', DATASTORE_PATH),
                        ('datastore_target', DATASTORE_TARGET),
                        ('thirdparty_prefixes', THIRDPARTY_PREFIXES),
                        ('blacklist_pattern', BLACKLIST_PATTERN),
                        ('find_include_strategy', FIND_INCLUDE_STRATEGY),
                        ('from_list', FROM_LIST),
                        ('helper_logs_path', HELPER_LOGS_PATH),
                        ('output_file', OUTPUT_FILE),
                        ('from_stdin', FROM_STDIN), ('merge_base', MERGE_BASE),
                        ('project_root', PROJECT_ROOT),
                        ('to_stdout', TO_STDOUT)]
