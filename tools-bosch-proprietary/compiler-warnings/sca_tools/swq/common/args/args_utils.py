# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: args_utils.py
# -----------------------------------------------------------------------------
"""Helper functions for the argument parser of the SWQ SCA Tools"""

from swq.common.params.params_utils import str2bool


def add_bool_arg_unified(parser, short, name, msg):
    """ Add boolean argument to an argument parser """
    parser.add_argument(short,
                        name,
                        type=str2bool,
                        nargs='?',
                        const=True,
                        help=msg)


def add_common_config_args(parser, params):
    """
    Add swq.common arguments to a helper parser

    :param parser: argument parser
    """
    parser.add_argument(params.DATASTORE_PATH.flag_short,
                        params.DATASTORE_PATH.flag_long,
                        nargs='+',
                        help=params.DATASTORE_PATH.description,
                        type=params.DATASTORE_PATH.type)

    parser.add_argument(params.DATASTORE_TARGET.flag_short,
                        params.DATASTORE_TARGET.flag_long,
                        nargs='+',
                        help=params.DATASTORE_TARGET.description,
                        type=params.DATASTORE_TARGET.type)

    parser.add_argument(params.PROJECT_ROOT.flag_short,
                        params.PROJECT_ROOT.flag_long,
                        help=params.PROJECT_ROOT.description,
                        type=params.PROJECT_ROOT.type)

    parser.add_argument(params.HELPER_LOGS_PATH.flag_short,
                        params.HELPER_LOGS_PATH.flag_long,
                        help=params.HELPER_LOGS_PATH.description,
                        type=params.HELPER_LOGS_PATH.type)


def map_teams_common_configurable_args(parser, params):
    """
    Add swq.common map teams arguments to a parser

    :param parser: argument parser
    """
    parser.add_argument(params.CODEOWNERS_FILE.flag_short,
                        params.CODEOWNERS_FILE.flag_long,
                        nargs='+',
                        help=params.CODEOWNERS_FILE.description,
                        type=params.CODEOWNERS_FILE.type)

    add_bool_arg_unified(parser,
                         params.ONLY_LAST_TEAM.flag_short,
                         params.ONLY_LAST_TEAM.flag_long,
                         msg=params.ONLY_LAST_TEAM.description)

    add_bool_arg_unified(parser,
                         params.GITIGNORE_MAPPING.flag_short,
                         params.GITIGNORE_MAPPING.flag_long,
                         msg=params.GITIGNORE_MAPPING.description)

    add_bool_arg_unified(parser,
                         params.RELATIVE_TO_CODEOWNERS.flag_short,
                         params.RELATIVE_TO_CODEOWNERS.flag_long,
                         msg=params.RELATIVE_TO_CODEOWNERS.description)
