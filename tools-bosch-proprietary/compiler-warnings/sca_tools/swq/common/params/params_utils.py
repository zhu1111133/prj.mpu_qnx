# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: params_utils.py
# ----------------------------------------------------------------------------
"""Helper functions for the parameters handler classes of the SCA helper"""

from os import path, environ
from json import loads
from argparse import ArgumentTypeError

import json
import re

from pathvalidate.argparse import validate_filepath_arg

import jsonschema

from swq.common.logger import LOGGER
from swq.common.filesystem.filesystem_utils import open_t, check_readable_file
from swq.common.constants import filter_sensitive_keys_from_dict
from swq.common.return_codes import log_and_exit, RC_INVALID_FILEPATH, \
    RC_CONFIG_PARSING_ERROR, RC_INVALID_PARAMETER, RC_MISSING_PARAMETER

_ENV_CONFIG_FIELD_SEPARATOR = ';'


def str2bool(value):
    """Converts string to boolean"""
    if isinstance(value, bool):
        return value
    if isinstance(value, str):
        if value.lower() in ('yes', 'true', 't', 'y', '1'):
            return True
        if value.lower() in ('no', 'false', 'f', 'n', '0', ''):
            return False

    raise ArgumentTypeError(f"Given value ({value}) is not Boolean type")


def valid_int(value):
    """Tests if value is convertible to integer and is whole number"""
    try:
        _value = int(value)
        if not float(value).is_integer():
            _msg = f"Given value ({value}) is not whole number"
            raise ValueError(_msg)
        return _value
    except ValueError as value_error:
        raise ArgumentTypeError(value_error) from value_error


def validate_dict_object(value, schema_filename):
    """Validates dictionary object structure using jsonschema"""
    schema_file = path.join(path.dirname(__file__), 'schemas', schema_filename)
    try:
        with open(schema_file, 'r') as open_file:
            schema = json.load(open_file)
    except FileNotFoundError as no_file_error:
        raise ArgumentTypeError(no_file_error) from no_file_error

    try:
        jsonschema.validate(instance=value, schema=schema)
    except jsonschema.exceptions.ValidationError as validation_error:
        raise ArgumentTypeError(validation_error) from validation_error

    return value


def in_range(value, range_start, range_end):
    """Checks if provided value is in range"""
    try:
        _value = valid_int(value)
        if _value >= range_start:
            if range_end is None:
                return _value
            if _value > range_end:
                _msg = f"Given value ({value}) is not in" +\
                       f"range {range_start} - {range_end}"
                raise ValueError(_msg)

            return _value

        _msg = f"Given value ({value}) is "
        if range_end is None:
            _msg += f"less then {range_start}"
        else:
            _msg += f"not in range {range_start} - {range_end}"
        raise ValueError(_msg)
    except ValueError as value_error:
        raise ArgumentTypeError(value_error) from value_error


def validate_choices(parameter_value, parameter_choices):
    """Validates parameter value is in parameter choices value"""
    if isinstance(parameter_value, list):
        return set(parameter_value).issubset(parameter_choices)
    return parameter_value in parameter_choices


def existing_path(value):
    """Checks if path is valid and exists on filesystem"""
    if path.isabs(value):
        return check_readable_file(value)

    return validate_filepath_arg(value)


def _get_args_or_none(arg, config_name: str):
    LOGGER.debug('%s = %s', config_name, arg)

    if arg is None:
        return None

    return (config_name, arg)


def _parse_env_string_to_list(config_value):
    return config_value.split(_ENV_CONFIG_FIELD_SEPARATOR) if len(
        config_value.split(_ENV_CONFIG_FIELD_SEPARATOR)) > 1 else config_value


def get_env_var_or_none(param):
    """Gets variable from environment variables"""
    alias_upper = param.alias.upper()
    value = _parse_env_string_to_list(
        environ.get(alias_upper).replace(
            '\"', '')) if environ.get(alias_upper) else None

    if value is None:
        return value
    if param.list:
        return value if isinstance(value, list) else [value]
    return value


def create_validated_parameters_dict(target_parameters, validator_func):
    """Creates dict from list using validation function"""
    return {
        param.key: validator_func(param)
        for param in target_parameters if validator_func(param) is not None
    }


def collect_cli_parameters(args, cli_parameters):
    """Collects parameters defined in CLI"""
    return {
        pair[0]: pair[1]
        for pair in [
            _get_args_or_none(args.get(param.cli_option), param.key)
            for param in cli_parameters
        ] if pair
    }


def collect_environment_parameters(env_parameters):
    """Collects parameters defined in environment"""
    return create_validated_parameters_dict(env_parameters,
                                            get_env_var_or_none)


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
        except ValueError:
            LOGGER.error("Parsing error when loading: {}".format(filepath))
            log_and_exit(RC_CONFIG_PARSING_ERROR)
        return return_values


def is_datastore_target_variable(possible_dt_variable):
    """Check if the variable is a datastore_target"""
    return isinstance(possible_dt_variable, dict)


def is_configured_key(config_key: str, param_aliases: list):
    """Check if configuration key in parameters.
    Key is a datastore configuration key and is a parameter alias
    (of parameter properties class)"""
    return config_key.lower() in param_aliases


def only_unused_keys_not_in_configuration(config: dict, params):
    """Returns unused keys that are not in configuration"""
    _param_aliases = [param.alias for param in params]

    def _only_unused_keys_not_in_configuration(key: str):
        return not is_datastore_target_variable(config.get(key)) and \
            not is_configured_key(key, _param_aliases)

    return filter(_only_unused_keys_not_in_configuration, config.keys())


def print_unused_parameters(config: dict, params):
    """Prints unused parameters that are not defined in datastore
    configuration.
    Key is a datastore configuration key and is a parameter alias
    (of parameter properties class)"""
    for key in only_unused_keys_not_in_configuration(config, params):
        LOGGER.debug('Unused parameter from configuration - %s', key.upper())


def merge_dicts(*dict_args):
    """Given any number of dictionaries, shallow copy and merge into
    a new dict, precedence goes to key-value pairs in latter
    dictionaries."""
    merged_dict = {}
    for dictionary in dict_args:
        merged_dict.update(dictionary)
    return merged_dict


def _merge_datastore_json(json_a: dict,
                          json_b: dict,
                          datastore_target: str = None):
    intersection_keys = json_a.keys() & json_b.keys()
    merged_config = merge_dicts(json_a, json_b)
    config_level_msg = 'base level'
    if datastore_target:
        config_level_msg = f'\'{datastore_target}\' datastore target level'
    if intersection_keys:
        LOGGER.warning(
            f'Overwriting {config_level_msg} parameters: {intersection_keys}')
        for key in intersection_keys:
            if isinstance(json_a[key], dict) and isinstance(json_b[key], dict):
                merged_config[key] = _merge_datastore_json(
                    json_a[key], json_b[key], key)

    return merged_config


def _exit_if_datastore_target_not_in_datastore_config(datastore_target,
                                                      datastore_config):
    if datastore_target not in datastore_config:
        LOGGER.error('Specified datastore target does not exist: %s',
                     datastore_target)
        log_and_exit(RC_INVALID_PARAMETER)


def _get_target_config_from_datastore_config(datastore_targets,
                                             datastore_config,
                                             parameters_list):
    target_config = {}

    for datastore_target in datastore_targets:
        LOGGER.debug('datastore_target = %s', datastore_target)
        _datastore_target = datastore_target.lower()
        _exit_if_datastore_target_not_in_datastore_config(
            _datastore_target, datastore_config)

        LOGGER.debug('Unused parameters from %s config level',
                     _datastore_target)
        print_unused_parameters(datastore_config[_datastore_target],
                                parameters_list)

        target_config = _merge_datastore_json(
            target_config,
            with_keys_in_lowercase(datastore_config[_datastore_target]))
        target_config = filter_parameters_dict(target_config, parameters_list)

    return target_config


def filter_parameters_dict(config_dict, parameters_list):
    """Filters parameters dict"""
    alias_key_map = {param.alias: param.key for param in parameters_list}
    return {
        alias_key_map[k]: config_dict[k]
        for k in config_dict if k in alias_key_map
    }


def parse_configuration_files(merged_input_parameters, datastore_paths,
                              command_parameters, datastore_target_config):
    """Parses JSON configuration file and returns configuration dicts"""
    datastore_config = {}

    for datastore_path in datastore_paths:
        datastore_config = \
            _merge_datastore_json(
                datastore_config,
                load_json_with_comments(path.normpath(datastore_path)))

    LOGGER.debug('Unused parameters from base config level')
    print_unused_parameters(datastore_config, command_parameters)

    datastore_targets = merge_dicts(datastore_config,
                                    merged_input_parameters).get(
                                        datastore_target_config, [])
    target_config = _get_target_config_from_datastore_config(
        datastore_targets, datastore_config, command_parameters)

    general_config = filter_parameters_dict(datastore_config,
                                            command_parameters)

    return (general_config, target_config)


def with_keys_in_lowercase(to_convert: dict):
    """Returns dict keys in lower case"""
    return {key.lower(): to_convert[key] for key in to_convert}


def check_if_parameter_set_and_exit_if_not(variable_name, value):
    """Checks that parameter set or exit if not"""
    if not value:
        LOGGER.error('The parameter is not set: %s', variable_name.upper())
        log_and_exit(RC_MISSING_PARAMETER)


def print_configuration_dicts(commandline_config, env_config, target_config,
                              general_config, merged_config):
    """Print parsed configuration parameters"""
    LOGGER.info(
        "\n\ncommandline config = %s\n\nenv_config = %s\n\n"
        "target_config = %s\n\ngeneral_config = %s\n\n"
        "merged_config = %s\n\n", commandline_config,
        filter_sensitive_keys_from_dict(env_config),
        filter_sensitive_keys_from_dict(target_config, warn=True),
        filter_sensitive_keys_from_dict(general_config, warn=True),
        filter_sensitive_keys_from_dict(merged_config))
