#!/usr/bin/env python
# ----------------------------------------------------------------------------
# Usage: This is a script to help developers with the usage
# of the Helix QAC and Coverity frameworks
# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: sca_tools.py
# Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
#            Andre Silva CC-AD/ESW4 (Maintainer)
# ----------------------------------------------------------------------------

import argparse

from sys import version_info, argv
from os import path, makedirs
from datetime import datetime

from version import VERSION
from common.logger import LOGGER
from common.command.command_decorator import ensure_utf8_stdout_call_once
from qac import config_qac_parser
from qac.args_qac import parse_args_qac
from qac.qac import qac_create, qac_analyze, qac_report, \
    qac_qavupload, qac_gui, qac_s101gen, qac_state, \
    qac_state_no_metrics, qac_qaview, qac_export_state
from qac.fix_ninja_json import fix_ninja_json_entrypoint
from qac.filter_qaview import filter_qaview_entrypoint
from find_includes.args_find_includes import parse_args_find_includes
from find_includes.find_includes import find_includes_entrypoint
from find_includes import config_find_includes_parser
from coverity.args_coverity import parse_args_coverity
from coverity.coverity import coverity_create, \
    coverity_show_build_log_metrics, coverity_analyze, \
    coverity_export, coverity_preview_report, coverity_upload, \
    coverity_webapi_export
from coverity import config_coverity_parser

# python version check, to ensure that the correct python version is used
assert version_info >= (3, 6)

_MODULE_NAME = 'SCA_TOOLS'


def init_logger_for_helper_command(config, command):
    """ Initialize logger for helper command """
    log_filepath = create_dirs_if_neccesary(
        path.join(
            config.helper_logs_path, 'sca_tools_{}_{}.log'.format(
                command,
                datetime.today().strftime('%Y%m%d_%H%M%S.%f')[:-3])))
    LOGGER.initialize_file_once(log_filepath)
    LOGGER.info("sca_tools_version: {}".format(VERSION))
    LOGGER.info("helper_command: {}".format(command))
    LOGGER.info('Logging into file %s', log_filepath)
    LOGGER.info("commandline_config: {}".format(config.commandline_config))
    LOGGER.info("general_config: {}".format(config.general_config))
    LOGGER.info("target_config: {}".format(config.target_config))


def create_dirs_if_neccesary(filepath):
    """ Creates dir by path """
    directory = path.dirname(filepath)
    if not path.exists(directory):
        makedirs(directory)
    return filepath


def _create_top_level_arguments_parser(entrypoints):
    parser = argparse.ArgumentParser(
        description='Helper for the configuration and analysis of \
            QAC and Coverity. Version = {}'.format(VERSION))

    parser.add_argument('-d',
                        '--debug',
                        action='store_true',
                        default=False,
                        help='Enable debug mode')

    helper_sub = parser.add_subparsers(title='SCA Sub-Commands')
    parse_args_find_includes(helper_sub, entrypoints)
    parse_args_qac(helper_sub, entrypoints)
    parse_args_coverity(helper_sub, entrypoints)

    return parser


def _parse_arguments(entrypoints, args=None):
    """Parses arguments from commandline"""

    parser = _create_top_level_arguments_parser(entrypoints)
    if args:
        parsed_args = parser.parse_args(args)
    else:
        parsed_args = parser.parse_args()

    return parsed_args


def run():
    """ Main entry function of SCA helper """
    ensure_utf8_stdout_call_once()
    LOGGER.initialize_once(_MODULE_NAME)
    helper_filepath = path.realpath(__file__)
    entrypoints = {
        'find_includes': find_includes_entrypoint,
        'qac_create': qac_create,
        'qac_analyze': qac_analyze,
        'qac_report': qac_report,
        'qac_qavupload': qac_qavupload,
        'qac_gui': qac_gui,
        'qac_s101gen': qac_s101gen,
        'qac_state': qac_state,
        'qac_state_no_metrics': qac_state_no_metrics,
        'qac_qaview': qac_qaview,
        'qac_export_state': qac_export_state,
        'qac_fix_ninja_json': fix_ninja_json_entrypoint,
        'qac_filter_qaview': filter_qaview_entrypoint,
        'coverity_create': coverity_create,
        'coverity_check_buildlog': coverity_show_build_log_metrics,
        'coverity_analyze': coverity_analyze,
        'coverity_export': coverity_export,
        'coverity_preview_report': coverity_preview_report,
        'coverity_upload': coverity_upload,
        'coverity_webapi_export': coverity_webapi_export
    }

    parsed_args = _parse_arguments(entrypoints)

    if parsed_args.debug:
        LOGGER.set_verbose()

    if parsed_args.entrypoint == "qac":
        config = config_qac_parser.parse_configuration_dicts(
            helper_filepath, vars(parsed_args))
    elif parsed_args.entrypoint == "coverity":
        config = config_coverity_parser.parse_configuration_dicts(
            helper_filepath, vars(parsed_args))
    elif parsed_args.entrypoint == "find_includes":
        config = config_find_includes_parser.parse_configuration_dicts(
            vars(parsed_args))

    entry_index = argv.index(parsed_args.entrypoint)
    slice_length = 1 if argv[entry_index + 1].startswith('-') else 2
    helper_command = '_'.join(argv[entry_index:entry_index + slice_length])
    init_logger_for_helper_command(config, helper_command)

    parsed_args.func(config)

    LOGGER.info("- done -")


if __name__ == "__main__":
    run()
