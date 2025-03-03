# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: config_parser_utils.py
# Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
#            Andre Silva CC-AD/ESW4 (Maintainer)
# ----------------------------------------------------------------------------
"""Helper functions for the configuration parsers of the SCA helper"""

import re

from os import path, environ
from json import loads
from common.logger import LOGGER
from common.return_codes import log_and_exit, RC_INVALID_FILEPATH, \
    RC_CONFIG_PARSING_ERROR, RC_MISSING_PARAMETER


def open_t(filepath,
           mode='r',
           buffering=1,
           encoding='utf-8',
           errors='replace',
           newline=None,
           closefd=True,
           opener=None):
    """Builtin open text decorator that specifies some defaults"""
    valid_opening_modes = {
        'a': 'at',
        'at': 'at',
        'a+': 'a+t',
        'r': 'rt',
        'rt': 'rt',
        'r+': 'r+t',
        'r+t': 'r+t',
        'rw': 'r+t',
        'w': 'wt',
        'wt': 'wt',
        'w+': 'w+t',
        'w+t': 'w+t'
    }

    if mode not in valid_opening_modes:
        LOGGER.error('Invalid opening mode provided: %s', mode)
        log_and_exit(RC_CONFIG_PARSING_ERROR)

    return open(filepath,
                mode=valid_opening_modes[mode],
                buffering=buffering,
                encoding=encoding,
                errors=errors,
                newline=newline,
                closefd=closefd,
                opener=opener)


def open_b(filepath, mode='r', newline=None, closefd=True, opener=None):
    """Builtin open binary decorator that specifies safe defaults"""
    valid_opening_modes = {
        'a': 'ab',
        'ab': 'ab',
        'a+': 'a+b',
        'rb': 'rb',
        'r': 'rb',
        'r+': 'r+b',
        'r+b': 'r+b',
        'rw': 'r+b',
        'w': 'wb',
        'wb': 'wb',
        'w+': 'w+b',
        'w+b': 'w+b'
    }

    if mode not in valid_opening_modes:
        LOGGER.error('Invalid opening mode provided: %s', mode)
        log_and_exit(RC_CONFIG_PARSING_ERROR)

    return open(filepath,
                mode=valid_opening_modes[mode],
                newline=newline,
                closefd=closefd,
                opener=opener)


def load_json_with_comments(filepath):
    """Loads a JSON file from a given filepath and loads it. \
        It can contain // based comments"""
    if not path.exists(filepath):
        LOGGER.error(
            "load_json_with_comments: {} does not exist".format(filepath))
        log_and_exit(RC_INVALID_FILEPATH)

    with open_t(filepath) as file_with_comments:
        config_file_without_comments = re.sub(r'^\s*//.*\n', '',
                                              file_with_comments.read(), 0,
                                              re.MULTILINE)
        try:
            return_values = with_keys_in_lowercase(
                loads(config_file_without_comments))
        except Exception:
            LOGGER.error("Parsing error when loading: {}".format(filepath))
            log_and_exit(RC_CONFIG_PARSING_ERROR)
        return return_values


def _flatten(list_of_lists):
    """Converts a list of lists into a list leaving the empty strings out"""
    return [item for a_list in list_of_lists for item in a_list if item]


def _create_list_of_strings_from_string_or_list(string_or_list_of_strings):
    """Transforms an input string or list of string lines into a single list"""
    result = None

    if isinstance(string_or_list_of_strings, list):
        result = string_or_list_of_strings
    else:
        result = [string_or_list_of_strings]

    return _flatten([a_string.rstrip("\'\"\n").split() for a_string in result])


def _read_list_from_file(filepath):
    """Reads a list from a given filepath"""
    LOGGER.debug('Reading list from file %s', filepath)
    if path.exists(filepath):
        filepaths = open_t(filepath).readlines()
        return _create_list_of_strings_from_string_or_list(filepaths)

    LOGGER.error('Could not read file %s', filepath)
    log_and_exit(RC_INVALID_FILEPATH)

    return None


def create_list_of_elements_from_file_or_list(value):
    if value is None:
        return None

    if isinstance(value, list):
        return _create_list_of_strings_from_string_or_list(value)

    if not path.exists(value):
        LOGGER.error('Invalid filepath provided %s', value)

    return _read_list_from_file(value)


def create_parsed_config(parsed_config, ARGS_PARSE_TO_CONFIG):
    return {
        pair[0]: pair[1]
        for pair in [
            _get_args_or_none(parsed_config.get(k), v)
            for (k, v) in ARGS_PARSE_TO_CONFIG
        ] if pair
    }


def _get_first_valid_config_of_two(first, second, config_name):
    return _get_first_str_or_second_if_none(first.get(config_name),
                                            second.get(config_name))


def _get_first_valid_config_of_three(first, second, third, config_name):
    result = _get_first_str_or_second_if_none(first.get(config_name),
                                              second.get(config_name))

    return result if result else third.get(config_name)


def _get_first_valid_config_of_four(first, second, third, fourth, config_name):
    result = _get_first_valid_config_of_three(first, second, third,
                                              config_name)

    return result if result else fourth.get(config_name)


def _get_first_str_or_second_if_none(first: str, second: str):
    return first if first else second


def _get_args_or_none(arg, config_name: str):
    LOGGER.debug('%s = %s', config_name, arg)

    if arg is None:
        return None

    return (config_name, arg)


def _return_self_or_exit_if_none(config_name, config_value):
    error_msg = 'Missing %s definition in configs.'
    if not config_value:
        LOGGER.error(error_msg, config_name)
        log_and_exit(RC_MISSING_PARAMETER)

    return config_value


def get_config_and_exit_on_failure(first_config, second_config, third_config,
                                   fourth_config, config_name):
    config_value = _get_first_valid_config_of_four(first_config, second_config,
                                                   third_config, fourth_config,
                                                   config_name)

    return _return_self_or_exit_if_none(config_name, config_value)


def get_config_arg_or_target_and_exit_on_failure(first_config, second_config,
                                                 third_config, config_name):
    config_value = _get_first_valid_config_of_three(first_config,
                                                    second_config,
                                                    third_config, config_name)

    return _return_self_or_exit_if_none(config_name, config_value)


def get_env_var_or_none(param_name):
    return environ.get(param_name) if bool(environ.get(param_name)) else None


def with_keys_in_lowercase(to_convert: dict):
    return {key.lower(): to_convert[key] for key in to_convert}


def normalize_path_related_config(parsed_config: dict, env_config: dict,
                                  base_config: dict, target_config: dict,
                                  config_name):
    """ Normalizes path in config """
    return path.normpath(
        get_config_and_exit_on_failure(parsed_config, env_config,
                                       target_config, base_config,
                                       config_name))
