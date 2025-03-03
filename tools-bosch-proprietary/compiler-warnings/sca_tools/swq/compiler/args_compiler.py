# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: args_compiler.py
# -----------------------------------------------------------------------------
"""The argument subparser for the compiler command"""

from swq.common.args.args_utils import add_bool_arg_unified, \
    add_common_config_args, map_teams_common_configurable_args


def parse_args_compiler(helper_sub, params, entrypoints):
    """ Parses compiler subcommand arguments """
    compiler_parser = helper_sub.add_parser('compiler',
                                            help=params.get_description())
    compiler_subparser = compiler_parser.add_subparsers(
        title=params.get_subparser_description())

    parse_args_parse_log(compiler_subparser, params, entrypoints)
    parse_args_diff_reports(compiler_subparser, params, entrypoints)

    compiler_parser.set_defaults(entrypoint='compiler', parser=compiler_parser)


def parse_args_parse_log(compiler_subparser, params, entrypoints):
    """
    Parses parse_log command arguments

    :param helper_sub: SWQ SCA Tools argument parser
    :param params: object of CommandParameters class
    :param entrypoints: dictionary with mapping of keyword to function
                        to be executed
    """
    command_name = 'parse_log'
    warnings_parser = compiler_subparser.add_parser(
        command_name, help=params.get_description(subparser=command_name))

    add_common_config_args(warnings_parser, params)
    map_teams_common_configurable_args(warnings_parser, params)

    add_parse_log_args(warnings_parser, params)

    warnings_parser.set_defaults(func=entrypoints['compiler_parse_log'],
                                 subcommand=command_name)


def parse_args_diff_reports(compiler_subparser, params, entrypoints):
    """
    Parses diff_reports command arguments

    :param helper_sub: SWQ SCA Tools argument parser
    :param params: object of CommandParameters class
    :param entrypoints: dictionary with mapping of keyword to function
                        to be executed
    """
    command_name = 'diff_reports'
    diff_reports_parser = compiler_subparser.add_parser(
        command_name, help=params.get_description(subparser=command_name))

    add_common_config_args(diff_reports_parser, params)

    diff_reports_parser.add_argument(
        params.DIFF_REPORTS_FOR_FILES.flag_short,
        params.DIFF_REPORTS_FOR_FILES.flag_long,
        help=params.DIFF_REPORTS_FOR_FILES.description,
        type=params.DIFF_REPORTS_FOR_FILES.type)

    diff_reports_parser.add_argument(params.DIFF_REPORTS_OLD.flag_short,
                                     params.DIFF_REPORTS_OLD.flag_long,
                                     help=params.DIFF_REPORTS_OLD.description,
                                     type=params.DIFF_REPORTS_OLD.type)

    diff_reports_parser.add_argument(params.DIFF_REPORTS_NEW.flag_short,
                                     params.DIFF_REPORTS_NEW.flag_long,
                                     help=params.DIFF_REPORTS_NEW.description,
                                     type=params.DIFF_REPORTS_NEW.type)

    diff_reports_parser.add_argument(
        params.DIFF_REPORTS_COMMIT_ID.flag_short,
        params.DIFF_REPORTS_COMMIT_ID.flag_long,
        help=params.DIFF_REPORTS_COMMIT_ID.description,
        type=params.DIFF_REPORTS_COMMIT_ID.type)

    diff_reports_parser.add_argument(
        params.DIFF_REPORTS_EXPORT_FORMATS.flag_short,
        params.DIFF_REPORTS_EXPORT_FORMATS.flag_long,
        help=params.DIFF_REPORTS_EXPORT_FORMATS.description,
        nargs='+',
        choices=params.DIFF_REPORTS_EXPORT_FORMATS.choices,
        type=params.DIFF_REPORTS_EXPORT_FORMATS.type)

    diff_reports_parser.add_argument(
        params.DIFF_REPORTS_THRESHOLDS.flag_short,
        params.DIFF_REPORTS_THRESHOLDS.flag_long,
        help=params.DIFF_REPORTS_THRESHOLDS.description,
        type=params.DIFF_REPORTS_THRESHOLDS.type)

    diff_reports_parser.add_argument(
        params.DIFF_REPORTS_BUILD_VARIANT.flag_short,
        params.DIFF_REPORTS_BUILD_VARIANT.flag_long,
        help=params.DIFF_REPORTS_BUILD_VARIANT.description,
        type=params.DIFF_REPORTS_BUILD_VARIANT.type)

    diff_reports_parser.add_argument(
        params.DIFF_REPORTS_IGNORE_TYPES.flag_short,
        params.DIFF_REPORTS_IGNORE_TYPES.flag_long,
        help=params.DIFF_REPORTS_IGNORE_TYPES.description,
        nargs='+',
        type=params.DIFF_REPORTS_IGNORE_TYPES.type)

    diff_reports_parser.add_argument(
        params.DIFF_REPORTS_PULL_REQUEST_ID.flag_short,
        params.DIFF_REPORTS_PULL_REQUEST_ID.flag_long,
        help=params.DIFF_REPORTS_PULL_REQUEST_ID.description,
        type=params.DIFF_REPORTS_PULL_REQUEST_ID.type)

    diff_reports_parser.add_argument(
        params.DIFF_REPORTS_BUILD_NUMBER.flag_short,
        params.DIFF_REPORTS_BUILD_NUMBER.flag_long,
        help=params.DIFF_REPORTS_BUILD_NUMBER.description,
        type=params.DIFF_REPORTS_BUILD_NUMBER.type)

    diff_reports_parser.add_argument(
        params.DIFF_REPORTS_TARGET_BRANCH.flag_short,
        params.DIFF_REPORTS_TARGET_BRANCH.flag_long,
        help=params.DIFF_REPORTS_TARGET_BRANCH.description,
        type=params.DIFF_REPORTS_TARGET_BRANCH.type)

    diff_reports_parser.add_argument(
        params.DIFF_REPORTS_SOURCE_BRANCH.flag_short,
        params.DIFF_REPORTS_SOURCE_BRANCH.flag_long,
        help=params.DIFF_REPORTS_SOURCE_BRANCH.description,
        type=params.DIFF_REPORTS_SOURCE_BRANCH.type)

    diff_reports_parser.add_argument(
        params.DIFF_REPORTS_REPORT_DIR.flag_short,
        params.DIFF_REPORTS_REPORT_DIR.flag_long,
        help=params.DIFF_REPORTS_REPORT_DIR.description,
        type=params.DIFF_REPORTS_REPORT_DIR.type)

    diff_reports_parser.add_argument(
        params.DIFF_REPORTS_SUMMARY_REPORT_BASENAME.flag_short,
        params.DIFF_REPORTS_SUMMARY_REPORT_BASENAME.flag_long,
        help=params.DIFF_REPORTS_SUMMARY_REPORT_BASENAME.description,
        type=params.DIFF_REPORTS_SUMMARY_REPORT_BASENAME.type)

    diff_reports_parser.add_argument(
        params.DIFF_REPORTS_REPORT_BASENAME.flag_short,
        params.DIFF_REPORTS_REPORT_BASENAME.flag_long,
        help=params.DIFF_REPORTS_REPORT_BASENAME.description,
        type=params.DIFF_REPORTS_REPORT_BASENAME.type)

    add_bool_arg_unified(diff_reports_parser,
                         params.DIFF_REPORTS_WITH_SUMMARY.flag_short,
                         params.DIFF_REPORTS_WITH_SUMMARY.flag_long,
                         msg=params.DIFF_REPORTS_WITH_SUMMARY.description)

    add_bool_arg_unified(diff_reports_parser,
                         params.DIFF_REPORTS_WITH_WARNINGS.flag_short,
                         params.DIFF_REPORTS_WITH_WARNINGS.flag_long,
                         msg=params.DIFF_REPORTS_WITH_WARNINGS.description)

    add_bool_arg_unified(diff_reports_parser,
                         params.DIFF_REPORTS_FAIL_IF_NEW.flag_short,
                         params.DIFF_REPORTS_FAIL_IF_NEW.flag_long,
                         msg=params.DIFF_REPORTS_FAIL_IF_NEW.description)

    diff_reports_parser.set_defaults(func=entrypoints['compiler_diff_reports'],
                                     subcommand=command_name)


def add_parse_log_args(parser, params):
    """This function adds parameters to 'compiler parse_log' subcommand
    """
    parser.add_argument(params.COMPILER_WARNINGS_BLACK_LIST.flag_short,
                        params.COMPILER_WARNINGS_BLACK_LIST.flag_long,
                        help=params.COMPILER_WARNINGS_BLACK_LIST.description,
                        nargs='+',
                        type=params.COMPILER_WARNINGS_BLACK_LIST.type)

    parser.add_argument(
        params.COMPILER_WARNINGS_CHANGED_FILES.flag_short,
        params.COMPILER_WARNINGS_CHANGED_FILES.flag_long,
        help=params.COMPILER_WARNINGS_CHANGED_FILES.description,
        type=params.COMPILER_WARNINGS_CHANGED_FILES.type)

    parser.add_argument(params.COMPILER_WARNINGS_COMPILER.flag_short,
                        params.COMPILER_WARNINGS_COMPILER.flag_long,
                        help=params.COMPILER_WARNINGS_COMPILER.description,
                        choices=params.COMPILER_WARNINGS_COMPILER.choices,
                        type=params.COMPILER_WARNINGS_COMPILER.type)

    parser.add_argument(params.COMPILER_WARNINGS_COMPILER_LOG.flag_short,
                        params.COMPILER_WARNINGS_COMPILER_LOG.flag_long,
                        help=params.COMPILER_WARNINGS_COMPILER_LOG.description,
                        type=params.COMPILER_WARNINGS_COMPILER_LOG.type)

    parser.add_argument(
        params.COMPILER_WARNINGS_MAPPING_COLUMN.flag_short,
        params.COMPILER_WARNINGS_MAPPING_COLUMN.flag_long,
        help=params.COMPILER_WARNINGS_MAPPING_COLUMN.description,
        type=params.COMPILER_WARNINGS_MAPPING_COLUMN.type)

    parser.add_argument(
        params.COMPILER_WARNINGS_REPORT_BASENAME.flag_short,
        params.COMPILER_WARNINGS_REPORT_BASENAME.flag_long,
        help=params.COMPILER_WARNINGS_REPORT_BASENAME.description,
        type=params.COMPILER_WARNINGS_REPORT_BASENAME.type)

    parser.add_argument(params.COMPILER_WARNINGS_REPORT_DIR.flag_short,
                        params.COMPILER_WARNINGS_REPORT_DIR.flag_long,
                        help=params.COMPILER_WARNINGS_REPORT_DIR.description,
                        type=params.COMPILER_WARNINGS_REPORT_DIR.type)

    parser.add_argument(params.EXPORT_FORMATS.flag_short,
                        params.EXPORT_FORMATS.flag_long,
                        help=params.EXPORT_FORMATS.description,
                        nargs='+',
                        choices=params.EXPORT_FORMATS.choices,
                        type=params.EXPORT_FORMATS.type)

    parser.add_argument(params.COMPILER_WARNINGS_JOBS.flag_short,
                        params.COMPILER_WARNINGS_JOBS.flag_long,
                        help=params.COMPILER_WARNINGS_JOBS.description,
                        type=params.COMPILER_WARNINGS_JOBS.type)

    parser.add_argument(params.COMPILER_WARNINGS_OUTPUT.flag_short,
                        params.COMPILER_WARNINGS_OUTPUT.flag_long,
                        help=params.COMPILER_WARNINGS_OUTPUT.description,
                        type=params.COMPILER_WARNINGS_OUTPUT.type)

    add_bool_arg_unified(parser,
                         params.COMPILER_WARNINGS_QUIET.flag_short,
                         params.COMPILER_WARNINGS_QUIET.flag_long,
                         msg=params.COMPILER_WARNINGS_QUIET.description)

    parser.add_argument(
        params.COMPILER_WARNINGS_TARGET_DIRECTORY.flag_short,
        params.COMPILER_WARNINGS_TARGET_DIRECTORY.flag_long,
        help=params.COMPILER_WARNINGS_TARGET_DIRECTORY.description,
        nargs='+',
        type=params.COMPILER_WARNINGS_TARGET_DIRECTORY.type)

    parser.add_argument(params.COMPILER_WARNINGS_THRESHOLD.flag_short,
                        params.COMPILER_WARNINGS_THRESHOLD.flag_long,
                        help=params.COMPILER_WARNINGS_THRESHOLD.description,
                        type=params.COMPILER_WARNINGS_THRESHOLD.type)

    parser.add_argument(
        params.COMPILER_WARNINGS_THRESHOLD_FILE.flag_short,
        params.COMPILER_WARNINGS_THRESHOLD_FILE.flag_long,
        help=params.COMPILER_WARNINGS_THRESHOLD_FILE.description,
        type=params.COMPILER_WARNINGS_THRESHOLD_FILE.type)

    parser.add_argument(params.COMPILER_WARNINGS_TYPES_DB.flag_short,
                        params.COMPILER_WARNINGS_TYPES_DB.flag_long,
                        help=params.COMPILER_WARNINGS_TYPES_DB.description,
                        type=params.COMPILER_WARNINGS_TYPES_DB.type)

    add_bool_arg_unified(
        parser,
        params.COMPILER_WARNINGS_USE_RELATIVE_PATHS.flag_short,
        params.COMPILER_WARNINGS_USE_RELATIVE_PATHS.flag_long,
        msg=params.COMPILER_WARNINGS_USE_RELATIVE_PATHS.description)

    parser.add_argument(params.COMPILER_WARNINGS_IGNORE_TYPES.flag_short,
                        params.COMPILER_WARNINGS_IGNORE_TYPES.flag_long,
                        help=params.COMPILER_WARNINGS_IGNORE_TYPES.description,
                        nargs='+',
                        type=params.COMPILER_WARNINGS_IGNORE_TYPES.type)
