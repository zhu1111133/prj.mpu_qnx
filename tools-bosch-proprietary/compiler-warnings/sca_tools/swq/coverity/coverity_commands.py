# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: coverity_commands.py
# ----------------------------------------------------------------------------
"""Defines coverity commands"""

from os import path, environ
from swq.common.return_codes import log_and_exit, RC_MISSING_PARAMETER
from swq.coverity.coverity_version import CoverityVersion
from swq.common.command.command_runner import ProcessOptions, run_command
from swq.common.logger import LOGGER


def get_os_command_exe(config, executable_name):
    """Gets path to executable by executable_name"""
    exe = path.normpath(
        path.join(
            config.coverity_bin_path,
            "{}{}".format(executable_name, config.platform_command_extension)))
    return exe


def _ensure_cov_env_parity(config):
    if config.webapi_coverity_user:
        if environ.get('COV_USER'):
            LOGGER.warning('Overriding COV_USER with %s',
                           config.get_parameter_name('COVERITY_USERNAME'))
        environ['COV_USER'] = config.webapi_coverity_user

    if config.webapi_coverity_passcode:
        if environ.get('COVERITY_PASSPHRASE'):
            LOGGER.warning('Overriding COVERITY_PASSPHRASE with %s',
                           config.get_parameter_name('COVERITY_PASSWORD'))
        environ['COVERITY_PASSPHRASE'] = config.webapi_coverity_passcode


def extend_coverity_command_with_connection_options(config, command):
    """Exntends coverity command with connection options"""
    if config.coverity_commit_url:
        command.extend(['--url', config.coverity_commit_url])
    if config.coverity_commit_host:
        command.extend(['--host', config.coverity_commit_host])
    if config.coverity_commit_dataport:
        command.extend(['--dataport', config.coverity_commit_dataport])

    if not (config.auth_key_filepath or
            (config.webapi_coverity_user and config.webapi_coverity_passcode)):
        LOGGER.error('Either %s with %s or %s should be defined',
                     config.get_parameter_name('COVERITY_USERNAME'),
                     config.get_parameter_name('COVERITY_PASSWORD'),
                     config.get_parameter_name('COVERITY_AUTH_KEY_FILEPATH'))
        log_and_exit(RC_MISSING_PARAMETER)

    if config.auth_key_filepath:
        command.extend(['--auth-key-file', config.auth_key_filepath])
    else:
        _ensure_cov_env_parity(config)


def _extend_cov_commit_defects_with_extra_options(config, command):
    """Extends cov-commit-defects command with additional options"""
    if config.commit_defects_description:
        command.extend(['--description', config.commit_defects_description])

    if config.commit_defects_target:
        command.extend(['--target', config.commit_defects_target])

    if config.commit_defects_version:
        command.extend(['--version', config.commit_defects_version])

    if config.commit_defects_extra_options:
        command.extend(config.commit_defects_extra_options)


def _cov_commit_defects(config, output_path: str):
    command = [
        get_os_command_exe(config, 'cov-commit-defects'), '--stream',
        config.coverity_commit_stream, '--dir', config.coverity_project_path
    ]

    extend_coverity_command_with_connection_options(config, command)

    if config.output_tag:
        command.extend(['--output-tag', config.output_tag])

    _extend_cov_commit_defects_with_extra_options(config, command)

    if output_path:
        command.extend(['--preview-report-v2', output_path])

    return command


def cov_commit_defects(config, output_path: str = ""):
    """cov-commit-defects command call, if output_path is supplied just
    a preview will be performed and NO data is committed to the server."""
    process_options = ProcessOptions(cwd=config.project_root)

    command = _cov_commit_defects(config, output_path)

    return run_command(command, process_options)


def _get_version_of_json_format(config):
    (major, _) = CoverityVersion(config.cli_version_string).major_minor()
    return 8 if major >= 2021 else 6


def _coverity_export_errors(config):
    command_string = "{} --dir {}".format(
        get_os_command_exe(config, 'cov-format-errors'),
        config.coverity_project_path)

    if config.cov_export_blacklist:
        command_string = "{} --exclude-files {}".format(
            command_string, config.cov_export_blacklist)

    if config.cov_export_whitelist:
        command_string = "{} --include-files {}".format(
            command_string, config.cov_export_whitelist)

    if config.output_tag:
        command_string = "{} --output-tag {}".format(command_string,
                                                     config.output_tag)

    return command_string


def coverity_export_errors_json(config, coverity_json_filepath: str):
    """Exports coverity errors in JSON format"""
    process_options = ProcessOptions(cwd=config.project_root)

    command_string = _coverity_export_errors(config)
    version = _get_version_of_json_format(config)
    command_string = "{} --json-output-v{} {}".format(command_string, version,
                                                      coverity_json_filepath)

    return run_command(command_string, process_options)


def coverity_export_errors_html(config):
    """Exports coverity errors in HTML format"""
    process_options = ProcessOptions(cwd=config.project_root)
    command_string = "{} --html-output {}".format(
        _coverity_export_errors(config), config.cov_errors_html_dirpath)

    return run_command(command_string, process_options)


def _get_coverity_analyze_command(config):
    """Runs coverity analysis"""
    command_string = "{} --dir {} --strip-path {}".format(
        get_os_command_exe(config, 'cov-analyze'),
        config.coverity_project_path, path.normpath(config.project_root))

    if config.output_tag:
        command_string = "{} --output-tag {}".format(command_string,
                                                     config.output_tag)

    if config.cov_analyze_option_list:
        command_string = "{} {}".format(
            command_string, ' '.join([
                option for option in config.cov_analyze_option_list if option
            ]))

    return command_string


def run_coverity_analyze(config):
    """Runs coverity analysis"""
    process_options = ProcessOptions(cwd=config.project_root)

    command = _get_coverity_analyze_command(config)

    return run_command(command, process_options)


def run_cov_run_desktop(config):
    """Runs cov_run_desktop"""
    command = [
        get_os_command_exe(config, 'cov-run-desktop'), '--stream',
        config.coverity_commit_stream, '--dir', config.coverity_project_path,
        '--analyze-captured-source'
    ]

    extend_coverity_command_with_connection_options(config, command)

    if config.coverity_config_filepath:
        command.extend(['--config', config.coverity_config_filepath])

    if config.run_desktop_extra_options:
        command.extend(config.run_desktop_extra_options)

    return run_command(command)


def get_coverity_analysis_version(config):
    """Gets coverity analysis version and build number"""
    command = [
        get_os_command_exe(config, 'cov-analyze'),
        '--ident',
    ]

    return run_command(command)


def list_coverity_translation_units(config):
    """Gets list of coverity translation units"""
    command = [
        get_os_command_exe(config, 'cov-manage-emit'), '--dir',
        config.coverity_project_path, '--tus-per-psf=latest', 'list'
    ]

    return run_command(command)


def _coverity_config_for_compiler_command(config, compiler: str):
    coverity_config = path.normpath(
        path.join(config.project_root, config.coverity_project_path, 'config',
                  'coverity_config.xml'))
    command_string = "{} --config {} {}".format(
        get_os_command_exe(config, 'cov-configure'), coverity_config, compiler)

    return command_string


def create_coverity_config_for_compiler(config, compiler: str):
    """Creates coverity config for selected compiler"""
    process_options = ProcessOptions(cwd=config.project_root)

    command_string = _coverity_config_for_compiler_command(config, compiler)

    return run_command(command_string, process_options)


def coverity_filter_translation_unit(config, filter_line: str):
    """Runs coverity_helper filter for translation unit"""
    line_after_strip = filter_line.strip()
    LOGGER.info('Removing %s', line_after_strip)

    command_string = "{} --dir {} --tu-pattern \"file('{}')\" delete".format(
        get_os_command_exe(config, 'cov-manage-emit'),
        config.coverity_project_path, line_after_strip)

    return run_command(command_string, ProcessOptions(fail_fast=False))


def _build_project_command(config, build_command):
    coverity_config = path.normpath(
        path.join(config.project_root, config.coverity_project_path, 'config',
                  'coverity_config.xml'))

    command_string = "{} --dir {}".format(
        get_os_command_exe(config, 'cov-build'), config.coverity_project_path)

    if config.cov_build_option_list:
        command_string = "{} {}".format(
            command_string, ' '.join(
                [option for option in config.cov_build_option_list if option]))

    command_string = "{} --config {} {}".format(command_string,
                                                coverity_config, build_command)

    return command_string


def run_coverity_build(config, build_command):
    """Runs coverity build"""
    process_options = ProcessOptions(cwd=config.project_root)

    command = _build_project_command(config, build_command)

    return run_command(command, process_options)


def run_generate_compile_commands(config):
    """Runs shell script to generate compile_commands.json"""
    process_options = ProcessOptions(cwd=config.project_root)

    return run_command(config.compile_commands_build_command, process_options)
