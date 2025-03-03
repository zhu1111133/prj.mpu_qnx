# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: args_compiler_warnings.py
# -----------------------------------------------------------------------------
"""The argument subparser for the compiler_warnings command of SWQ SCA Tools"""

from swq.common.args.args_utils import add_common_config_args, \
    map_teams_common_configurable_args
from swq.compiler.args_compiler import add_parse_log_args


def parse_args_compiler_warnings(helper_sub, params, entrypoints):
    """
    Parses compiler_warnings command arguments

    :param helper_sub: SWQ SCA Tools argument parser
    :param params: object of CommandParameters class
    :param entrypoints: dictionary with mapping of keyword to function
                        to be executed
    """
    command_name = 'compiler_warnings'
    compiler_warns_parser = helper_sub.add_parser(
        command_name, help=params.get_description(subparser=command_name))

    add_common_config_args(compiler_warns_parser, params)

    map_teams_common_configurable_args(compiler_warns_parser, params)

    add_parse_log_args(compiler_warns_parser, params)

    compiler_warns_parser.set_defaults(entrypoint=command_name,
                                       func=entrypoints[command_name])
