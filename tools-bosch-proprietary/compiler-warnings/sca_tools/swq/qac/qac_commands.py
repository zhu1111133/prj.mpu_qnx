# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: qac_commands.py
# ----------------------------------------------------------------------------
""" Defines QAC commands """
from multiprocessing import cpu_count
from subprocess import Popen
from os import path

from swq.common.command.command_runner import run_command, ProcessOptions, \
    to_command_line
from swq.common.logger import LOGGER
from swq.qac import qac_utils

# Format export in the following custom format
# %u   Context message depth
# %F - File name (absolute, including path)
# %l - Line number
# %c - Column number
# %G - Rule group
# %p - Producer component (e.g. qacpp-3.1)
# %N - Message number (zero padded to four digits)
# %r - Rule text
# %t - Message text
# %Y - Severity
# %S - Suppression type bitmask
# %j - Suppression justification

_FORMAT_SEQUENCE = [
    '%u', '%F', '%l', '%c', '%p:%N', '\\"%t\\"', '%Y', '%S', '\\"%j\\"',
    '\\"%G\\"', '\\"%r\\"'
]

DIAG_XML_FORMAT_SEQUENCE = '%F%l%c%p%N%t%Y%S%j%G%r'


def create_qac_project(config, compiler_list, config_files_pair):
    """ Runs qacli command to create QAC project """
    command_string = '{} admin --qaf-project-config -P {} {} {}'.format(
        config.qacli, config.qac_project_path, compiler_list, ' '.join([
            '--{} {}'.format(param, config_file)
            for (param, config_file) in config_files_pair if config_file
        ]))

    return run_command(command_string)


def run_qacli_command(config, qacli_command):
    """Runs qacli command in qac_project_path"""
    command = "{} {}".format(config.qacli, qacli_command)

    return run_command(command, ProcessOptions(cwd=config.qac_project_path))


def run_with_qac_python(config, script):
    """Executes specified python script
       using Helix QAC built-in python"""
    python_bin = qac_utils.get_builtin_python(config)
    return run_command([python_bin, script],
                       ProcessOptions(fail_fast=False, silent=True))


def set_license_server(config, server_url: str):
    """Sets license server"""
    LOGGER.info("License server will be set to %s", server_url)
    command = [config.qacli, "admin", "--set-license-server", server_url]

    return run_command(command)


def list_license_server(config):
    """Lists configured license servers"""
    command = [config.qacli, "admin", "--list-license-servers"]

    return run_command(command)


def check_license_server(config):
    """Checks licenses"""
    command = [config.qacli, "admin", "--check-license"]

    return run_command(command)


def set_debug_level(config):
    """Sets Helix QAC debug level"""
    command = [
        config.qacli, "admin", "--debug-level", config.qac_logging_level
    ]

    return run_command(command)


# TODO: Refactor function
def analyze_file(config, filepath_or_command, output_log_file):
    """Analyzes a specified file with QAC - if empty will analyze
    the whole project"""
    process_options = ProcessOptions(fail_fast=False, cwd=config.project_root)

    if filepath_or_command is None:
        filepath = ""
    else:
        filepath = filepath_or_command

    # String representation is used as config.analyze_params is a string and
    # may contain several parameters
    command = "{} analyze -P {} --output-progress {} {} {}".format(
        config.qacli, config.qac_project_path, output_log_file,
        config.analyze_params, filepath)

    return run_command(command, process_options)


def set_default_config(config):
    """Sets project default configuration"""
    command = [
        config.qacli, "admin", "--qaf-project", config.qac_project_path,
        "--set-default-config", "--config", "Initial"
    ]

    return run_command(command)


def set_source_code_root(config):
    """Sets project source code root directory"""
    LOGGER.info('Setting the root directory of source code to %s',
                config.project_root)

    command = [
        config.qacli, "admin", "--qaf-project", config.qac_project_path,
        "--set-source-code-root", config.project_root
    ]

    return run_command(command)


def set_source_root(config):
    """Sets project SOURCE_ROOT directory"""
    _source_root = '${PROJECT_ROOT}' + path.normcase(
        '/' + path.relpath(config.project_root, config.qac_project_path))

    LOGGER.info('Setting the root directory of source code to %s',
                _source_root)

    command = [
        config.qacli, "admin", "--qaf-project", config.qac_project_path,
        "--set-project-root", "SOURCE_ROOT", "--path", _source_root,
        "--project-level"
    ]

    return run_command(command)


def list_config_files(config):
    """Lists project configuration files"""
    command = [
        config.qacli, "admin", "--qaf-project", config.qac_project_path,
        "--list-config-files"
    ]

    return run_command(command)


def export_report(config,
                  report_type: str,
                  parallel: bool = False,
                  ignore_dependencies: bool = False):
    """Exports a helix report using the report cmd line"""
    cmd_base = [config.qacli, "report"]
    args = []
    # This is used as a workaround for RCMA which can yield
    # the report cmd unusable if files are out-of-date/sync
    if ignore_dependencies:
        args.append('--ignore')
    if parallel:
        args.extend(['-j', str(cpu_count())])

    args.extend(["-P", config.qac_project_path, "--type", report_type])

    if config.reuse_analyze_list:
        args.extend(['--files', config.actual_analyze_list])
    elif config.analyze_list:
        args.extend(['--files', config.analyze_list])

    command = [*cmd_base, *args]

    return run_command(command)


def set_up_project(config, compiler_list, appendix: list):
    """Configures QAC project"""
    LOGGER.info("Creating QAC project in:  %s", config.qac_project_path)
    command = [
        config.qacli, "admin", "--qaf-project-config", "-P",
        config.qac_project_path, compiler_list, *appendix
    ]

    return run_command(command)


def _get_qacli_view_command(config, extra_args: list):
    """Assembles qacli view command"""
    return [
        config.qacli, 'view', '--qaf-project', config.qac_project_path,
        *extra_args, *config.qacli_view_extra_args
    ]


def _adapt_qacli_view_to_partial_analysis(config, command):
    """Extends qacli view command with options to limit export scope
    to analyzed files only"""
    if config.reuse_analyze_list:
        command.extend(['--files', config.actual_analyze_list])

    elif config.analyze_list:
        command.extend(['--files', config.analyze_list])

    elif config.analyze_file:
        command.append(config.analyze_file)


def _adapt_qacli_view_for_vscode_integration(config, command):
    """Extends qacli view command with options to limit export scope
    to analyzed files only. With analyze_list it uses already filtered
    file during analysis."""
    if config.analyze_list:
        command.extend(['--files', config.actual_analyze_list])

    elif config.analyze_file:
        command.append(config.analyze_file)


def _get_summary_export_command(config):
    """Assembles project summary export command"""
    export_args = ['-m', 'XML', '-o', config.project_reports_path]

    if qac_utils.has_summary_export(config):
        export_args = [
            '-t', 'SUMMARY', '-m', 'XML', '-o', config.project_reports_path
        ]

    return _get_qacli_view_command(config, extra_args=export_args)


def export_project_summary(config):
    """Exports a XML summary of the project current findings"""

    process_options = ProcessOptions(fail_fast=False,
                                     use_logger=False,
                                     silent=True,
                                     cwd=config.project_root)

    command = _get_summary_export_command(config)

    return run_command(command, process_options)


def _export_formatted_project_analysis(config):
    return _get_qacli_view_command(config,
                                   extra_args=[
                                       '--suppressed-messages', '--rules',
                                       '--medium', 'STDOUT', '--format',
                                       ','.join(_FORMAT_SEQUENCE)
                                   ])


def export_formatted_project_analysis(config):
    """Exports a formatted project analysis in a csv compliant format"""
    process_options = ProcessOptions(fail_fast=False,
                                     use_logger=False,
                                     silent=True,
                                     cwd=config.project_root)

    return run_command(_export_formatted_project_analysis(config),
                       process_options)


def _export_native_html_report(config):
    extra_args = [
        '-a', '-n', '-m', 'HTML', '-o', config.project_diagnostics_path
    ]
    _adapt_qacli_view_to_partial_analysis(config, extra_args)
    return _get_qacli_view_command(config, extra_args=extra_args)


def export_native_html_report(config):
    """Exports QAC warnings in natively supported ANNSRC HTML format"""
    process_options = ProcessOptions(fail_fast=False,
                                     use_logger=False,
                                     silent=True,
                                     cwd=config.project_root)

    return run_command(_export_native_html_report(config), process_options)


def qac_suppress(config, module, filepath):
    """Suppresses a specific filepath"""
    final_filepath = config.get_absolute_path_or_relative_to_project_root(
        filepath)

    command = [
        config.qacli, "pprops", "--qaf-project", config.qac_project_path, "-c",
        module, "-O", final_filepath, "--set-options"
    ]

    return run_command(command, ProcessOptions(fail_fast=False))


def _get_common_qac_sync_command(config):
    command_base = [
        config.qacli, 'sync', '--qaf-project', config.qac_project_path
    ]

    if not config.disable_optimization and config.optimization:
        command_base.append(config.optimization)

    return command_base


def sync_project_build_log(config):
    """Populates QAC project with BUILD_LOG synchronization type"""
    command = _get_common_qac_sync_command(config)
    command.extend(['--type', 'BUILD_LOG', config.actual_build_log])

    return run_command(command, ProcessOptions(fail_fast=False))


def sync_project_json(config):
    """Populates QAC project with JSON synchronization type"""
    command = _get_common_qac_sync_command(config)
    command.extend(['--type', 'JSON', config.actual_sync_json])

    return run_command(command, ProcessOptions(fail_fast=False))


def apply_sync_settings(config, sync_option, option):
    """Applies synchronization settings"""
    command = [
        config.qacli, "pprops", "-P", config.qac_project_path,
        "--sync-setting", sync_option, "--set", option
    ]

    return run_command(command)


def _remove_files_from_project(config, via_file):
    return [
        config.qacli, "admin", "--qaf-project", config.qac_project_path, "-D",
        via_file
    ]


def remove_files_from_project(config, via_file):
    """Removes files listed in helper_remove_file_list from qac project"""
    process_options = ProcessOptions(cwd=config.project_root, fail_fast=False)

    return run_command(_remove_files_from_project(config, via_file),
                       process_options)


def sync_project_monitor(config):
    """Populates QAC project with MONITOR synchronization type"""
    command = _get_common_qac_sync_command(config)

    command.extend(['--type', 'MONITOR', config.sync_build_command])

    return run_command(
        command, ProcessOptions(fail_fast=False, cwd=config.project_root))


def s101_gen(config):
    """Runs qacli s101 upload"""
    command = [
        config.qacli, "upload", "--qaf-project", config.qac_project_path,
        "--s101-upload", "--upload-location",
        path.join(config.qac_project_path, "s101")
    ]

    return run_command(command)


def list_components(config):
    """Lists available components"""
    command = [
        config.qacli, "pprops", "--qaf-project", config.qac_project_path,
        "--list-components"
    ]

    return run_command(command)


def vscode_output(config):
    """Runs qacli view with output format that can be consumed
    by 'problemMatcher' VSCode task"""
    process_options = ProcessOptions(fail_fast=False,
                                     use_logger=False,
                                     cwd=config.project_root)

    extra_args = ['--format', '%F:%l:%c: %p-%N-%r %t', '-m', 'STDOUT']

    _adapt_qacli_view_for_vscode_integration(config, extra_args)

    command = _get_qacli_view_command(config, extra_args=extra_args)

    return run_command(command, process_options)


def setup_baseline(config, baseline_path: str):
    """Sets local baseline"""
    command = [
        config.qacli, "baseline", "-P", config.qac_project_path,
        "--baseline-type", "LOCAL", "--set-baseline", "--local-source",
        baseline_path
    ]

    return run_command(command)


def create_baseline(config):
    """Creates QAC baseline"""
    LOGGER.info("Baseline will be created in %s",
                config.target_baseline_folder)

    command = [
        config.qacli, "baseline", "-P", config.qac_project_path,
        "--baseline-type", "LOCAL", "--generate-baseline"
    ]

    return run_command(command)


def apply_sync_filter(config, sync_filter: str):
    """Sets FILE_FILTER for synchronization setting"""
    command = [
        config.qacli, "pprops", "--qaf-project", config.qac_project_path,
        "--sync-setting", "FILE_FILTER", "--set", sync_filter
    ]

    return run_command(command)


def apply_path_blacklist(config, module: str, analysis_filters_file: str,
                         toolchain: str):
    """Configures paths blacklist"""
    command = [
        config.qacli, "pprops", "--qaf-project", config.qac_project_path, "-c",
        module, "-O", analysis_filters_file, "--set-options", "--toolchain",
        toolchain
    ]

    return run_command(command)


def build_project_with_shell(config):
    """"Builds project with build shell active"""
    process_options = ProcessOptions(fail_fast=False,
                                     shell=True,
                                     cwd=config.project_root)

    return run_command(config.sync_build_command, process_options)


def build_project_without_shell(config):
    """"Builds project without build shell"""
    process_options = ProcessOptions(fail_fast=False,
                                     shell=False,
                                     cwd=config.project_root)

    return run_command(config.sync_build_command, process_options)


def launch_gui(config):
    """Launchs the QAC UI according to configured version
    for the specified project"""
    launch_gui_command = [
        config.qagui, "--qaf-project", config.qac_project_path
    ]

    LOGGER.info("Launching gui with command \"%s\"",
                to_command_line(launch_gui_command))
    Popen(launch_gui_command)


def upload_qaf_project(config):
    """Uploads project to QAVerify"""
    command = [
        config.qacli, "upload", "--qaf-project", config.qac_project_path,
        "--qav-upload", "--upload-project", config.qav_project_name,
        "--snapshot-name", config.qav_project_snapshot, "--upload-source",
        config.qav_upload_source, "--url", config.qav_server_url, "--username",
        config.qav_username, "--password", config.qav_password
    ]

    return run_command(command, ProcessOptions(fail_fast=False))


def cli_version(config):
    """Runs qacli version"""
    command = [config.qacli, "--version"]

    return run_command(command)


def cli_config_folder(config):
    """Gets user data location"""
    command = [config.qacli, "admin", "--get-user-data-location"]

    return run_command(command, ProcessOptions(fail_fast=False))


def set_namerule_config(config):
    """Configures namerule"""
    command = [
        config.qacli, "pprops", "--qaf-project", config.qac_project_path, "-c",
        "namecheck-2.0.0", "-T", "C++", "-o", "nrf", "--set",
        config.ncf_file.get_result_filepath()
    ]

    return run_command(command)


def setup_c_as_cpp_extensions(config):
    """Adds C-related file extensions to C++ analysis"""
    def _remove_file_extension_from_language(config, extension, language='C'):
        command = [
            config.qacli, 'admin', '--qaf-project', config.qac_project_path,
            '--target-language', language, '--remove-source-extension',
            extension
        ]

        return run_command(command)

    def _add_file_extension_to_language(config, extension, language='C++'):
        command = [
            config.qacli, 'admin', '--qaf-project', config.qac_project_path,
            '--target-language', language, '--add-source-extension', extension
        ]

        return run_command(command)

    _remove_file_extension_from_language(config, '.c', 'C')
    _remove_file_extension_from_language(config, '.C', 'C')
    _add_file_extension_to_language(config, '.c', 'C++')
    _add_file_extension_to_language(config, '.C', 'C++')


def export_diagnostics(config):
    """ Exports diagnostics for each analyzed file """
    _extra_args = [
        '--suppressed-messages', '-m', 'XML', '-o',
        config.project_diagnostics_path, '--xml-format',
        f'{DIAG_XML_FORMAT_SEQUENCE}', '--format', ''
    ]

    _adapt_qacli_view_to_partial_analysis(config, _extra_args)

    command = _get_qacli_view_command(config, extra_args=_extra_args)

    return run_command(
        command, ProcessOptions(fail_fast=False, cwd=config.project_root))


def set_maximum_cpu(config):
    """Sets maximum number of CPUs for parallel workers"""
    command = [
        config.qacli, 'admin', '--set-cpus', config.max_parallel_workers
    ]

    return run_command(command)


def project_files(config, component, options_filepath, target_path):
    """Sets compiler extra options to files and directories in project"""
    command = [
        config.qacli, 'project', 'files', '-P', config.qac_project_path, '-s',
        '-c', component, '-O', options_filepath, '--', target_path
    ]

    return run_command(command, ProcessOptions(cwd=config.project_root))


def enable_project_logging(config):
    """Enables QAC project specific logging. All project related QAC commands
    will write logs to 'prqa/configs/Initial/logs' sub-directory of QAC
    project directory"""
    command = [config.qacli, 'log', '--project-logging', 'enable']

    return run_command(command)
