# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: config_find_includes_parser.py
# Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
#            Andre Silva CC-AD/ESW4 (Maintainer)
# ----------------------------------------------------------------------------
"""Configurations parsing of find_includes utilities"""

from common.logger import LOGGER
from common.config import config_parser_utils
from find_includes.config_find_includes import FIConfig
from find_includes.config_find_includes_args \
    import ARGS_PARSE_TO_CONFIG, BASE_CONFIG_LEVEL, DATASTORE_PATH, \
    DATASTORE_TARGET, PROJECT_ROOT, TARGET_CONFIG_LEVEL


def parse_configuration_dicts(args=None):
    (parsed_config, general_config, target_config,
     env_config) = _parse_configuration_dicts(args)
    return FIConfig(general_config, target_config, parsed_config, env_config)


def _parse_configuration_dicts(parsed_config: dict):
    LOGGER.debug('parsed_config = %s\n\n', parsed_config)

    base_config = config_parser_utils.load_json_with_comments(
        parsed_config[DATASTORE_PATH])

    LOGGER.debug('base_config = %s\n\n', base_config)

    env_config = {
        k: config_parser_utils.get_env_var_or_none(k.upper())
        for k in TARGET_CONFIG_LEVEL
        if config_parser_utils.get_env_var_or_none(k.upper())
    }

    datastore_target = \
        config_parser_utils.get_config_arg_or_target_and_exit_on_failure(
            parsed_config,
            env_config,
            base_config,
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

    path_related_configs = {
        'project_root': PROJECT_ROOT,
        'datastore_path': DATASTORE_PATH
    }

    normalized_configs = {
        config_name: config_parser_utils.normalize_path_related_config(
            parsed_config, env_config, base_config, target_config,
            config_value)
        for config_name, config_value in path_related_configs.items()
    }

    parsed_config.update(normalized_configs)

    LOGGER.info(
        "\n\nparsed config = %s\n\nenv_config = %s\n\n"
        "target_config = %s\n\nbase_config = %s\n\n", parsed_config,
        env_config, target_config, base_config)

    return (parsed_config, base_config, target_config, env_config)
