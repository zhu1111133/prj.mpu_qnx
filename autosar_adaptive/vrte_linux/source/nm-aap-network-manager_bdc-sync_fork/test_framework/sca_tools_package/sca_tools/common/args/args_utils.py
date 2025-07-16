# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: args_utils.py
#  Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
#             Andre Silva CC-AD/ESW4 (Maintainer)
# -----------------------------------------------------------------------------
"""Helper functions for the argument parser of the SCA helper"""

import argparse


def _add_bool_arg(parser, short, name, msg):
    def _str2bool(value):
        if isinstance(value, bool):
            return value
        if value.lower() in ('yes', 'true', 't', 'y', '1'):
            return True
        if value.lower() in ('no', 'false', 'f', 'n', '0', ''):
            return False

        raise argparse.ArgumentTypeError('Incorrect boolean value specified.')

    parser.add_argument('-{}'.format(short),
                        '--{}'.format(name),
                        type=_str2bool,
                        nargs='?',
                        const=True,
                        help=msg)


def _add_helper_config_args(parser):
    """
    Add common arguments to a helper parser

    :param parser: argument parser
    """
    parser.add_argument('-dp',
                        '--datastore_path',
                        help='Absolute path to the sca_tools config file.',
                        required=True)

    parser.add_argument('-dt',
                        '--datastore_target',
                        help='Project in map which holds the configuration.',
                        required=True)

    parser.add_argument('-pr', '--project_root', help='Project base folder.')
