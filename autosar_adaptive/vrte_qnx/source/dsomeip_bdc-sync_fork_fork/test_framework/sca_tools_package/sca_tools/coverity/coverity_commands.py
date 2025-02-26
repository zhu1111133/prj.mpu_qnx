# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename:  coverity_commands.py
# Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
#            Andre Silva CC-AD/ESW4 (Maintainer)
# ----------------------------------------------------------------------------
"""Defines coverity commands"""

import os

from os import path
from common.command.command_decorator import command
from common.logger import LOGGER


def get_os_command_exe(config, executable_name):
    """Gets path to executable by executable_name"""
    exe = path.normpath(
        path.join(
            config.coverity_bin_path,
            "{}{}".format(executable_name, config.platform_command_extension)))
    return exe


@command(fail_fast=False)
def cov_commit_defects(config, ouput_path: str = ""):
    """cov-commit-defects command call, if output_path is supplied just
    a preview will be performed and NO data is commited to the server."""
    command_string = []
    command_string.extend([
        get_os_command_exe(config, "cov-commit-defects"), "--stream",
        config.coverity_commit_stream, "--host", config.coverity_commit_host,
        "--dataport", config.coverity_commit_dataport, "--dir",
        config.coverity_project_path
    ])

    if ouput_path:
        command_string.extend(["--preview-report-v2", ouput_path])
    return command_string


@command(fail_fast=False)
def coverity_export_errors(config, coverity_json_filepath: str):
    """Exports coverity errors"""
    command_string = []
    command_string.extend([
        get_os_command_exe(config, "cov-format-errors"), "--dir",
        config.coverity_project_path
    ])

    if config.cov_export_blacklist:
        command_string.extend(["--exclude-files", config.cov_export_blacklist])

    if config.cov_export_whitelist:
        command_string.extend(["--include-files", config.cov_export_whitelist])

    command_string.extend([
        "--json-output-v6", coverity_json_filepath, "--strip-path",
        path.normpath(config.project_root)
    ])

    return command_string


@command(fail_fast=False)
def run_coverity_analyze(config):
    """Runs coverity analysis using command decorator"""
    command_string = []
    command_string.extend([
        get_os_command_exe(config, "cov-analyze"), "--dir",
        config.coverity_project_path
    ])
    if config.cov_analyze_option_list:
        command_string.extend(config.cov_analyze_option_list)
    return command_string


@command(fail_fast=False)
def list_coverity_translation_units(config):
    """Gets list of coveritry translation units"""
    return [
        get_os_command_exe(config, "cov-manage-emit"), "--dir",
        config.coverity_project_path, "--tus-per-psf=latest", "list"
    ]


@command(fail_fast=False)
def create_coverity_config_for_compiler(config, compiler: str):
    """Creates coverity config for selected compiler"""
    os.chdir(config.project_root)
    coverity_config = path.normpath(
        path.join(config.project_root, config.coverity_project_path, "config",
                  "coverity_config.xml"))
    return [
        get_os_command_exe(config, "cov-configure"), "--config",
        coverity_config, compiler
    ]


@command(fail_fast=False)
def coverity_filter_translation_unit(config, filter_line: str):
    """Runs coverity_helper filter for translation unit"""
    LOGGER.info("Removing " + filter_line.strip())
    # Unused variable
    # coverity_config = path.normpath(
    #     path.join(config.project_root, config.coverity_project_path,
    #               "config", "coverity_config.xml"))
    return [
        get_os_command_exe(config, "cov-manage-emit"), "--dir",
        config.coverity_project_path, "--tu-pattern",
        "file('" + filter_line.strip() + "')", "delete"
    ]


@command(fail_fast=False)
def run_coverity_build(config):
    """Runs coverity build using command decorator"""
    os.chdir(config.project_root)
    coverity_config = path.normpath(
        path.join(config.project_root, config.coverity_project_path, "config",
                  "coverity_config.xml"))
    command_string = []
    command_string.extend([
        get_os_command_exe(config, "cov-build"), "--dir",
        config.coverity_project_path
    ])
    if config.cov_build_option_list:
        command_string.extend(config.cov_build_option_list)
    command_string.extend([
        "--config", coverity_config,
        path.normpath(path.join(config.project_root, config.build_command))
    ])
    return command_string


@command(fail_fast=False)
def git_rev_parse(config):
    """Gets git rev-parse command execution result"""
    os.chdir(config.project_root)
    return ["git", "rev-parse", "--verify", "HEAD"]
