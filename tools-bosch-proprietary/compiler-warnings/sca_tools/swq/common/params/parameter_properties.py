# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: parameter_properties.py
# ----------------------------------------------------------------------------
"""Defines SCA tools parameters properties class"""
import re
from pydoc import locate
from functools import partial
from pathvalidate.argparse import validate_filepath_arg

from swq.common.params.params_utils import str2bool, existing_path, in_range,\
    valid_int, validate_dict_object


class ParameterProperties:
    """Helper class for Params class, defines params properties"""
    def __init__(self, key, data):
        self.__key = key
        self.__data = data

    @property
    def key(self):
        """Gets property key"""
        return self.__key.lower()

    @property
    def alias(self):
        """Gets property alias"""
        return self.__data.get('alias', self.key)

    @property
    def cli(self):
        """Gets property cli"""
        return self.__data.get('cli', True)

    @property
    def env(self):
        """Gets property env"""
        return self.__data.get('env', True)

    @property
    def json(self):
        """Gets property json"""
        return self.__data.get('json', True)

    @property
    def mandatory(self):
        """Gets property mandatory"""
        return self.__data.get('mandatory', False)

    @property
    def cli_option(self):
        """Gets property cli_option"""
        return self.__data.get('cli_option',
                               self.alias.lower()) if self.cli else None

    @property
    def cli_option_short(self):
        """Gets property cli_option_short"""
        return self.__data['cli_option_short']

    @property
    def flag_long(self):
        """Gets property flag_long"""
        return f'--{self.cli_option}'

    @property
    def flag_short(self):
        """Gets property flag_short"""
        return f'-{self.cli_option_short}'

    @property
    def description(self):
        """Gets property description"""
        return self.__data.get('description', '')

    @property
    def deprecated(self):
        """Gets property deprecated"""
        return self.__data.get('deprecated', False)

    @property
    def deprecation_message(self):
        """Gets property deprecation message"""
        return self.__data['deprecation_message']

    @property
    def list(self):
        """Gets property list"""
        return self.__data.get('list', False)

    @property
    def choices(self):
        """Gets property choices"""
        return self.__data.get('choices', None)

    @property
    def belongs(self):
        """Gets property belongs"""
        return self.__data.get('belongs', ['all'])

    @property
    def type(self) -> callable:
        """Gets property type"""
        # pylint: disable=R0911
        parameter_type = self.__data.get('type', 'str')
        if parameter_type == 'int':
            return valid_int
        if parameter_type == 'bool':
            return str2bool
        if parameter_type.startswith('range'):
            matches = re.search(r'range\((\d+),(\d*)\)', parameter_type)
            range_start = int(matches.group(1))
            range_end = int(matches.group(2)) if matches.group(2) else None
            valid_range_partial = partial(in_range,
                                          range_start=range_start,
                                          range_end=range_end)
            return valid_range_partial
        if parameter_type == 'existing_path':
            return existing_path
        if parameter_type == 'path':
            return validate_filepath_arg
        if parameter_type == 'dict_object':
            schema_filename = self.key + '.json'
            valid_dict_partial = partial(validate_dict_object,
                                         schema_filename=schema_filename)
            return valid_dict_partial

        return locate(parameter_type)
