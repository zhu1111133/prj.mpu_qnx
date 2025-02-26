# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: args_qac.py
#  Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
#             Andre Silva CC-AD/ESW4 (Maintainer)
# -----------------------------------------------------------------------------
"""The argument subparser for the qac command of the QAC"""

from qac.constants import LEVELS
from common.args.args_utils import _add_bool_arg, _add_helper_config_args


def parse_args_qac(helper_sub, entrypoints):
    """ Parses qac subcommand arguments """
    qac_parser = helper_sub.add_parser('qac', help='Interacts with QAC.')
    qac_subparser = qac_parser.add_subparsers(
        title='Interacts with qacli as provided by the tool vendor')

    parse_args_qac_create(qac_subparser, entrypoints)
    parse_args_qac_analyze(qac_subparser, entrypoints)
    parse_args_qac_qaview(qac_subparser, entrypoints)
    parse_args_qac_report(qac_subparser, entrypoints)
    parse_args_qac_gui(qac_subparser, entrypoints)
    parse_args_qac_qavupload(qac_subparser, entrypoints)
    parse_args_qac_s101gen(qac_subparser, entrypoints)
    parse_args_qac_state(qac_subparser, entrypoints)
    parse_args_qac_state_no_metrics(qac_subparser, entrypoints)
    parse_args_qac_export_state(qac_subparser, entrypoints)
    parse_args_qac_fix_ninja_json(qac_subparser, entrypoints)
    parse_args_qac_filter_qaview(qac_subparser, entrypoints)

    qac_parser.set_defaults(entrypoint='qac')


def parse_args_qac_create(qac_subparser, entrypoints):
    """
    Parse arguments for qac 'create' helper subcommand

    :param qac_subparser: subparser for qac argument parser
    """
    parser_qac_create = qac_subparser.add_parser('create',
                                                 help='Create QAC project')

    add_qac_common_args(parser_qac_create)

    parser_qac_create.add_argument(
        '-hsb',
        '--helper_set_baseline',
        help='If specified, it sets a baseline when creating a new project '
        'from the baseline path.')

    parser_qac_create.add_argument('-hrfl',
                                   '--helper_remove_file_list',
                                   help='Remove the given file list from '
                                   'the project (e.g. as workaround '
                                   'for fatal errors).',
                                   default="")

    _add_bool_arg(parser_qac_create,
                  'hsc',
                  'helper_suppress_c_header',
                  msg='All C headers .h will be ignored in the analysis.')

    parser_qac_create.add_argument(
        '-hsfa',
        '--helper_suppress_file_list_a',
        help='Absolute or relative path (to project repo folder) '
        'to a text file, with the list of files to exclude from analysis.',
        default="")

    parser_qac_create.add_argument(
        '-hsfs',
        '--helper_suppress_file_list_s',
        help='Absolute or relative path (to project repo folder) '
        'to a text file, with list of files to exclude from sync.',
        default="")

    _add_bool_arg(parser_qac_create,
                  'pbs',
                  'build_shell',
                  msg='Use python build shell for running the build command.')

    parser_qac_create.add_argument(
        '-sjb',
        '--sync_build_log_via_arg',
        help='Override the build log settings from the config file. '
        'It is used as an input to create a QAC project.')

    _add_bool_arg(
        parser_qac_create,
        '-sr',
        '--source_root',
        msg='Sets whether SOURCE_ROOT is used when creating the project path')

    _add_bool_arg(parser_qac_create,
                  'coc',
                  'cleanup_on_create',
                  msg='A boolean to clean or not on create')

    parser_qac_create.add_argument(
        '-seb',
        '--skip_exit_on_build_return_codes',
        help='Prevent QAC from exit if the build returns '
        'one of the specified return codes e.g. -seb 0 2',
        nargs='+',
        type=int)

    parser_qac_create.set_defaults(func=entrypoints['qac_create'])


def parse_args_qac_analyze(qac_subparser, entrypoints):
    """
    Parse arguments for qac 'analyze' helper subcommand

    :param qac_subparser: subparser for qac argument parser
    """
    parser_qac_analyze = qac_subparser.add_parser('analyze',
                                                  help='Analyze QAC project')

    add_qac_common_args(parser_qac_analyze)

    parser_qac_analyze.add_argument('-af',
                                    '--analyze_file',
                                    help='Analyze single file.')

    parser_qac_analyze.add_argument(
        '-al', '--analyse_list', help='Analyze all files contained in a list.')

    _add_bool_arg(
        parser_qac_analyze,
        'hcb',
        'helper_create_baseline',
        msg='If specified, a baseline will be created after an analysis run.')

    parser_qac_analyze.add_argument(
        '-see',
        '--skip_exit_on_analysis_return_codes',
        help='Prevent QAC from exit if the analysis returns '
        'one of the specified return codes e.g. -see 3 9',
        nargs='+',
        type=int)

    _add_bool_arg(parser_qac_analyze,
                  'vsc',
                  'vscode_integration',
                  msg='Integrate output into MS VS Code.')

    parser_qac_analyze.set_defaults(func=entrypoints['qac_analyze'])


def parse_args_qac_qaview(qac_subparser, entrypoints):
    """
    Parse arguments for qac 'qaview' helper subcommand

    :param qac_subparser: subparser for qac argument parser
    """
    parser_qac_qaview = qac_subparser.add_parser(
        'qaview', help='Generate QAC analysis qaview report')

    add_qac_common_args(parser_qac_qaview)
    qac_export_format_args(parser_qac_qaview)

    _add_bool_arg(parser_qac_qaview,
                  'sq',
                  'sonarqube',
                  msg='Generate output message and MDR report '
                  'for SonarQube Plugin from DOIT Cx.')

    parser_qac_qaview.set_defaults(func=entrypoints['qac_qaview'])


def parse_args_qac_report(qac_subparser, entrypoints):
    """
    Parse arguments for qac 'report' helper subcommand

    :param qac_subparser: subparser for qac argument parser
    """
    parser_qac_report = qac_subparser.add_parser(
        'report', help='Generate QAC analysis report')
    add_qac_common_args(parser_qac_report)
    parser_qac_report.set_defaults(func=entrypoints['qac_report'])


def parse_args_qac_gui(qac_subparser, entrypoints):
    """
    Parse arguments for qac 'gui' helper subcommand

    :param qac_subparser: subparser for qac argument parser
    """
    parser_qac_gui = qac_subparser.add_parser('gui',
                                              help='Open project in QAC GUI')
    add_qac_common_args(parser_qac_gui)
    parser_qac_gui.set_defaults(func=entrypoints['qac_gui'])


def parse_args_qac_qavupload(qac_subparser, entrypoints):
    """
    Parse arguments for qac 'qavupload' helper subcommand

    :param qac_subparser: subparser for qac argument parser
    """
    parser_qac_qavupload = qac_subparser.add_parser('qavupload',
                                                    help='Upload to QAView')
    add_qac_common_args(parser_qac_qavupload)

    parser_qac_qavupload.add_argument('-qpn',
                                      '--qav_project_name',
                                      help='QAVerify project name.')

    parser_qac_qavupload.add_argument('-qps',
                                      '--qav_project_snapshot',
                                      help='QAVerify project snapshot name.')

    parser_qac_qavupload.add_argument('-qsu',
                                      '--qav_server_url',
                                      help='QAVerify server URL.')

    parser_qac_qavupload.add_argument('-qus',
                                      '--qav_upload_source',
                                      help='QAVerify upload source directory.')

    parser_qac_qavupload.set_defaults(func=entrypoints['qac_qavupload'])


def parse_args_qac_s101gen(qac_subparser, entrypoints):
    """
    Parse arguments for qac 's101gen' helper subcommand

    :param qac_subparser: subparser for qac argument parser
    """
    parser_qac_s101gen = qac_subparser.add_parser('s101gen', help='s101gen')
    add_qac_common_args(parser_qac_s101gen)
    parser_qac_s101gen.set_defaults(func=entrypoints['qac_s101gen'])


def parse_args_qac_state(qac_subparser, entrypoints):
    """
    Parse arguments for qac 'state' helper subcommand

    :param qac_subparser: subparser for qac argument parser
    """
    parser_qac_state = qac_subparser.add_parser('state',
                                                help='Generate project state '
                                                'report with metrics')
    add_qac_common_args(parser_qac_state)
    qac_export_format_args(parser_qac_state)
    parser_qac_state.set_defaults(func=entrypoints['qac_state'])


def parse_args_qac_state_no_metrics(qac_subparser, entrypoints):
    """
    Parse arguments for qac 'state_no_metrics' helper subcommand

    :param qac_subparser: subparser for qac argument parser
    """
    parser_qac_state_no_metrics = qac_subparser.add_parser(
        'state_no_metrics',
        help='Generate project state '
        'report without metrics')
    add_qac_common_args(parser_qac_state_no_metrics)
    qac_export_format_args(parser_qac_state_no_metrics)
    parser_qac_state_no_metrics.set_defaults(
        func=entrypoints['qac_state_no_metrics'])


def parse_args_qac_export_state(qac_subparser, entrypoints):
    """
    Parse arguments for qac 'export_state' helper subcommand

    :param qac_subparser: subparser for qac argument parser
    """
    parser_qac_export_state = qac_subparser.add_parser(
        'export_state', help='Export state information')
    add_qac_common_args(parser_qac_export_state)
    qac_export_format_args(parser_qac_export_state)
    parser_qac_export_state.set_defaults(func=entrypoints['qac_export_state'])


def parse_args_qac_fix_ninja_json(qac_subparser, entrypoints):
    """
    Parse arguments for qac 'fix_ninja_json' helper subcommand

    :param qac_subparser: subparser for qac argument parser
    """
    parser_qac_fix_ninja_json = qac_subparser.add_parser(
        'fix_ninja_json',
        help='Fix ninja build based compile_commands.json that contain @<<')
    add_qac_common_args(parser_qac_fix_ninja_json)

    parser_qac_fix_ninja_json.add_argument('-inj',
                                           '--input_ninja_json',
                                           help='Path to '
                                           'JSON file that should be modified',
                                           required=True)

    parser_qac_fix_ninja_json.set_defaults(
        func=entrypoints['qac_fix_ninja_json'])


def add_qac_common_args(subparser):
    """
    Parse common arguments for helper subcommands

    :param subparser: argument parser
    """
    _add_helper_config_args(subparser)

    subparser.add_argument(
        '-qac',
        '--qac_bin_path',
        help='Absolute path to the directory where QAC is installed.')

    subparser.add_argument(
        '-qaf',
        '--qac_config_path',
        help='Absolute path to the QAC preferred configurations search path')

    subparser.add_argument(
        '-qap',
        '--qac_project_path',
        help='It overrides the project path specified in the json datastore.')

    subparser.add_argument('-qll',
                           '--qac_logging_level',
                           help='Set verbosity of the QAC output.',
                           choices=['NONE', 'ERROR', 'INFO', 'DEBUG', 'TRACE'],
                           default='ERROR')

    subparser.add_argument(
        '-hlp',
        '--helper_logs_path',
        help='Sets the helper logs folder path. Either absolute \
                or relative to PROJECT_ROOT')


def qac_export_format_args(subparser):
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


def parse_args_qac_filter_qaview(qac_subparser, entrypoints):
    """
    Parse arguments for qac 'filter_qaview' helper subcommand

    :param qaview-csv: path to qaview export
    :param fail-threshold-severity-{level}: amount of maximum warnings
    :param ignore: error ids that can be ignored
    """
    parser_qac_filter_qaview = qac_subparser.add_parser(
        'filter_qaview',
        help='Parse the export of Helix QAC (via qaview command from helper)'
        'for which severity levels are contained in the export and then'
        'fail or pass the build on jenkins')
    add_qac_common_args(parser_qac_filter_qaview)

    parser_qac_filter_qaview.add_argument('-qacsv',
                                          '--qaview_csv',
                                          help='Path to qaview export',
                                          required=False)

    parser_qac_filter_qaview.add_argument('-i',
                                          '--ignore_ids',
                                          help='Error IDs that can be ignored '
                                          '(as a CSV list)',
                                          required=False)
    for level in reversed(LEVELS):
        parser_qac_filter_qaview.add_argument(
            f"-f{level}",
            f"--severity_level_fail_threshold_for_level_{level}",
            help=f"script will fail if amount of warnings of level"
            f" {level} exceeds this integer",
            required=False)

    parser_qac_filter_qaview.set_defaults(
        func=entrypoints['qac_filter_qaview'])
