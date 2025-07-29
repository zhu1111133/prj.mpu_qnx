# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: config_coverity_parser.py
# Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
#            Andre Silva CC-AD/ESW4 (Maintainer)
# ----------------------------------------------------------------------------
"""Configurations parsing utilities"""

from os import path
from common.logger import LOGGER
from common.config import config_parser_utils
from common.return_codes import log_and_exit, RC_INVALID_FILEPATH
from common.constants import IS_WINDOWS
from coverity.config_coverity import CoverityConfig
from coverity.config_coverity_args import ARGS_PARSE_TO_CONFIG, \
    BASE_CONFIG_LEVEL, DATASTORE_PATH, DATASTORE_TARGET, HELPER_SCRIPT_PATH, \
    COVERITY_BIN_PATH, PROJECT_ROOT, COVERITY_PROJECT_PATH, \
    TARGET_CONFIG_LEVEL


def parse_configuration_dicts(helper_filepath, args=None):
    """Parsing configuration dicts from file"""
    helper_script_path = path.dirname(helper_filepath)

    parsed_args = {**args, **{HELPER_SCRIPT_PATH: helper_script_path}}
    (parsed_config, general_config, target_config,
     env_config) = _parse_configuration_dicts(parsed_args)
    return CoverityConfig(general_config, target_config, parsed_config,
                          env_config)


def _parse_configuration_dicts(parsed_config: dict):
    LOGGER.debug("datastore_path = %s", parsed_config[DATASTORE_PATH])
    base_config = config_parser_utils.load_json_with_comments(
        parsed_config[DATASTORE_PATH])

    env_config = {
        k: config_parser_utils.get_env_var_or_none(k.upper())
        for k in TARGET_CONFIG_LEVEL
        if config_parser_utils.get_env_var_or_none(k.upper())
    }

    datastore_target = \
        config_parser_utils.get_config_arg_or_target_and_exit_on_failure(
            parsed_config, env_config, base_config,
            DATASTORE_TARGET).lower()
    LOGGER.debug("datastore_target = %s", datastore_target)

    target_config = config_parser_utils.with_keys_in_lowercase(
        base_config[datastore_target])

    parsed_config = config_parser_utils.create_parsed_config(
        parsed_config, ARGS_PARSE_TO_CONFIG)

    base_config = {
        k: base_config[k]
        for k in base_config if k in BASE_CONFIG_LEVEL
    }
    target_config = {
        k: target_config[k]
        for k in target_config if k in TARGET_CONFIG_LEVEL
    }

    config_from_file = {**base_config, **target_config}

    if "coverity_username" in config_from_file or (
            "coverity_password" in config_from_file):
        LOGGER.warning("'COVERITY_USERNAME' and 'COVERITY_PASSWORD' "
                       "should not be used from configuration file. "
                       "Please, use environment variables instead.")

    path_related_configs = {
        'project_root': PROJECT_ROOT,
        'datastore_path': DATASTORE_PATH,
        'coverity_project_path': COVERITY_PROJECT_PATH,
        'coverity_bin_path': COVERITY_BIN_PATH
    }

    normalized_configs = {
        config_name: config_parser_utils.normalize_path_related_config(
            parsed_config, env_config, base_config, target_config,
            config_value)
        for config_name, config_value in path_related_configs.items()
    }

    if not path.isabs(normalized_configs['coverity_project_path']):
        normalized_configs['coverity_project_path'] = path.join(
            normalized_configs['project_root'],
            normalized_configs['coverity_project_path'])

    if not path.exists(normalized_configs['coverity_bin_path']):
        LOGGER.error("%s folder does not exist",
                     normalized_configs['coverity_bin_path'])
        log_and_exit(RC_INVALID_FILEPATH)

    normalized_configs['platform_command_extension'] = ""
    if IS_WINDOWS:
        normalized_configs['platform_command_extension'] = '.exe'

    parsed_config.update(normalized_configs)

    LOGGER.info(
        "\n\nparsed config = %s\n\nenv_config = %s\n\n"
        "target_config = %s\n\nbase_config = %s\n\n", parsed_config,
        env_config, target_config, base_config)

    return (parsed_config, base_config, target_config, env_config)
