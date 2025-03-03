# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: args_coverity.py
# Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
#            Andre Silva CC-AD/ESW4 (Maintainer)
# ----------------------------------------------------------------------------
"""The argument parser for the coverity helper"""

from common.args.args_utils import _add_bool_arg, _add_helper_config_args


def parse_args_coverity(helper_sub, entrypoints):
    """ Parses coverity subcommand arguments """
    coverity_parser = helper_sub.add_parser('coverity',
                                            help='Interacts with Coverity.')
    coverity_subparser = coverity_parser.add_subparsers(
        title='Interacts with Coverity as provided by the tool vendor')

    parse_args_coverity_create(coverity_subparser, entrypoints)
    parse_args_coverity_check_buildlog(coverity_subparser, entrypoints)
    parse_args_coverity_analyze(coverity_subparser, entrypoints)
    parse_args_coverity_export(coverity_subparser, entrypoints)
    parse_args_coverity_preview_report(coverity_subparser, entrypoints)
    parse_args_coverity_upload(coverity_subparser, entrypoints)
    parse_args_coverity_webapi_export(coverity_subparser, entrypoints)

    coverity_parser.set_defaults(entrypoint='coverity')


def add_coverity_common_args(subparser):
    """
    Parse common arguments for helper subcommands

    :param subparser: argument parser
    """
    _add_helper_config_args(subparser)

    subparser.add_argument(
        '-cbp',
        '--coverity_bin_path',
        help='Absolute path to the directory where Coverity binaries are')

    subparser.add_argument(
        '-cpp',
        '--coverity_project_path',
        help='If this value overrides the project path specified in the '
        'json datastore')

    subparser.add_argument('-cll',
                           '--coverity_logging_level',
                           help='Set verbosity of the Coverity output.',
                           choices=['NONE', 'ERROR', 'INFO', 'DEBUG', 'TRACE'],
                           default='ERROR')


def parse_args_coverity_create(coverity_subparser, entrypoints):
    """
    Parse arguments for coverity 'create' helper subcommand

    :param coverity_subparser: subparser for coverity argument parser
    """
    parser_coverity_create = \
        coverity_subparser.add_parser('create',
                                      help='Create Coverity project')

    add_coverity_common_args(parser_coverity_create)

    _add_bool_arg(parser_coverity_create,
                  'pbs',
                  'build_shell',
                  msg='Use python build shell for running the build command.')

    _add_bool_arg(parser_coverity_create,
                  'see',
                  'skip_exit_on_error',
                  msg='Ignore errors and continue execution')

    parser_coverity_create.set_defaults(func=entrypoints['coverity_create'])


def parse_args_coverity_check_buildlog(coverity_subparser, entrypoints):
    """
    Parse arguments for coverity 'check_buildlog' helper subcommand

    :param coverity_subparser: subparser for coverity argument parser
    """
    parser_coverity_check_buildlog = \
        coverity_subparser.add_parser('check_buildlog',
                                      help='Shows project build log')
    add_coverity_common_args(parser_coverity_check_buildlog)

    parser_coverity_check_buildlog.set_defaults(
        func=entrypoints['coverity_check_buildlog'])


def parse_args_coverity_analyze(coverity_subparser, entrypoints):
    """
    Parse arguments for coverity 'analyze' helper subcommand

    :param coverity_subparser: subparser for coverity argument parser
    """
    parser_coverity_analyze = coverity_subparser.add_parser(
        'analyze', help='Performs code analysis on a specified project')
    add_coverity_common_args(parser_coverity_analyze)

    parser_coverity_analyze.set_defaults(func=entrypoints['coverity_analyze'])


def parse_args_coverity_export(coverity_subparser, entrypoints):
    """
    Parse arguments for coverity 'export' helper subcommand

    :param coverity_subparser: subparser for coverity argument parser
    """
    parser_coverity_export = coverity_subparser.add_parser(
        'export', help='Generates analysis result report')
    add_coverity_common_args(parser_coverity_export)
    coverity_export_format_args(parser_coverity_export)

    parser_coverity_export.set_defaults(func=entrypoints['coverity_export'])


def parse_args_coverity_preview_report(coverity_subparser, entrypoints):
    """
    Parse arguments for coverity 'preview_report' helper subcommand

    :param coverity_subparser: subparser for coverity argument parser
    """
    parser_coverity_preview_report = coverity_subparser.add_parser(
        'preview_report',
        help='Instead of sending files, cross-references, and '
        'other assets to the Coverity Connect server, this '
        'option sends only the defect occurrences. The server '
        'returns a commit preview report, which is written in '
        'JSON format')
    add_coverity_common_args(parser_coverity_preview_report)
    coverity_export_format_args(parser_coverity_preview_report)

    parser_coverity_preview_report.set_defaults(
        func=entrypoints['coverity_preview_report'])


def parse_args_coverity_upload(coverity_subparser, entrypoints):
    """
    Parse arguments for coverity 'upload' helper subcommand

    :param coverity_subparser: subparser for coverity argument parser
    """
    parser_coverity_upload = coverity_subparser.add_parser(
        'upload',
        help='Uploads analysis report '
        'and source data to the Coverity '
        'Connect database in a specified '
        'stream')

    add_coverity_common_args(parser_coverity_upload)
    parser_coverity_upload.set_defaults(func=entrypoints['coverity_upload'])


def parse_args_coverity_webapi_export(coverity_subparser, entrypoints):
    """
    Parse arguments for coverity 'webapi_export' helper subcommand

    :param coverity_subparser: subparser for coverity argument parser
    """
    parser_coverity_webapi_export = coverity_subparser.add_parser(
        'webapi_export',
        help='Exports specified view report '
        'from Coverity Connect. If '
        '--include_triage_history argument '
        'is provided, then triage history will be included into view report')
    add_coverity_common_args(parser_coverity_webapi_export)
    coverity_export_format_args(parser_coverity_webapi_export)

    _add_bool_arg(parser_coverity_webapi_export,
                  'ith',
                  'include_triage_history',
                  msg='Include triage history into the report '
                  'from Coverity View')

    parser_coverity_webapi_export.set_defaults(
        func=entrypoints['coverity_webapi_export'])


def coverity_export_format_args(subparser):
    """
    Parse export format arguments in only export related helper subcommands

    :param subparser: argument parser
    """
    subparser.add_argument('-ef',
                           '--export_format',
                           help='Set export format.',
                           choices=['xlsx', 'csv'],
                           default='xlsx')

    _add_bool_arg(subparser,
                  'html',
                  'generate_html',
                  msg='Generate html from reports.')
