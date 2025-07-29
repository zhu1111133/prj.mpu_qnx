# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: args_find_includes.py
#  Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
#             Andre Silva CC-AD/ESW4 (Maintainer)
# -----------------------------------------------------------------------------
"""The argument subparser for the find_includes command of QAC helper"""

from common.args.args_utils import _add_bool_arg, _add_helper_config_args


def parse_args_find_includes(helper_sub, entrypoints):
    """ Parses find_includes subcommand arguments """
    find_includes_parser = helper_sub.add_parser(
        'find_includes',
        help='Finds all source files which include given header files.')

    _add_helper_config_args(find_includes_parser)

    find_includes_parser.add_argument(
        '-fl',
        '--from_list',
        help='Read file list from specified input file. Otherwise, the list '
        'of source files is taken from the git diff of the current branch '
        'in the repository and its merge-base with origin/develop.'
        'Absolute or relative to repo root paths can be used.')

    find_includes_parser.add_argument(
        '-of',
        '--output_file',
        help='Append result list of source files to specified output file.'
        'Absolute or relative to repo root paths can be used.')

    find_includes_parser.add_argument(
        '-fis',
        '--find_include_strategy',
        help='Specify how many c/cpp files with the given h/hpp/inl files '
        'included (directly or indirectly) to return. '
        'For "all" it returns a list of ALL c/cpp found. This is recommended '
        'when hpp/inl files contain C/C++ template code. '
        'For "minimal", a MINIMAL set of c/cpp is returned.',
        choices=['all', 'minimal'],
        default='minimal')

    find_includes_parser.add_argument(
        '-mb',
        '--merge_base',
        help='Branch the diff is made against, default is origin/develop.')

    find_includes_parser.add_argument(
        '-cdf',
        '--code_dirs_file',
        help='Absolute path to a file that contains a list with folders '
        '(relative to the repo root) that should be scanned on includes.')

    find_includes_parser.add_argument(
        '-tp',
        '--thirdparty_prefixes',
        help='Absolute path to a file that contains a list with 3rdparty '
        'prefixes to be excluded from the scan on includes.')

    find_includes_parser.add_argument(
        '-bp',
        '--blacklist_pattern',
        help='Absolute path to a file that contains only one line'
        'with a pattern for the file blacklist pattern.')

    _add_bool_arg(find_includes_parser,
                  'fs',
                  'from_stdin',
                  msg='Read file list from stdin. Otherwise, the file list '
                  'is taken from git diff of the current branch '
                  'in the repository and its merge-base with origin/develop.')

    _add_bool_arg(find_includes_parser,
                  'ts',
                  'to_stdout',
                  msg='Write results to stdout. Otherwise, the results are '
                  'appended to the file which is specified as output file '
                  'either from JSON configuration file, or from CLI.')

    find_includes_parser.add_argument(
        '-hlp',
        '--helper_logs_path',
        help='Sets the helper logs folder path. Either absolute \
                or relative to PROJECT_ROOT')

    find_includes_parser.set_defaults(entrypoint='find_includes',
                                      func=entrypoints['find_includes'])
