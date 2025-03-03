# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: populate.py
# ----------------------------------------------------------------------------
"""Defines methods for Helix QAC project population"""

from os import makedirs, path, access, R_OK
from swq.common.config.common_config import \
    check_if_filepath_exists_and_exit_if_not
from swq.common.file.file_utils import apply_fix_to_cl_compile_commands, \
    file_contains_cl_specific_chars, get_list_of_files_from_compile_commands,\
    use_json_sync_filter, write_lines_to_file
from swq.common.filesystem.filesystem_utils import copy_file, \
    check_if_file_exist_and_exit_if_not, open_t
from swq.common.logger import LOGGER
from swq.common.return_codes import log_and_exit, RC_BUILD_ERROR, \
    RC_INVALID_FILEPATH, RC_SYNC_ERROR
from swq.qac import qac_commands
from swq.qac.baseline import retrieve_validate_baseline_file, set_baseline
from swq.qac.constants import PROJECT_GENERATION_FAILED_MESSAGE, \
    PROJECT_SYNCHRONIZATION_FAILED_MESSAGE
from swq.qac.qac_utils import check_if_return_code_in_skip_list, \
    configure_qac_software, ensure_qac_project_directory_tree_created
from swq.qac.qac_version import QacVersion
from swq.qac.suppress import suppress_file_in_static_list_s, \
    suppress_file_in_static_list_s_build_log


PATH_VALIDATION_WARNING_MESSAGE = 'There are files specified to populate' \
    ' QAC Project which do not exist on file system or located outside of' \
    ' PROJECT_ROOT. Issues are ignored as {} is set'


def qac_sync(config):
    """Entrypoint for `qac sync` subcommand"""
    _file_check_failure_message = \
        "Make sure '{}' parameter has a correct value".format(
            config.get_parameter_name('QAC_PROJECT_PATH'))
    check_if_file_exist_and_exit_if_not(config.prqa_project_xml_file,
                                        message=_file_check_failure_message)

    configure_qac_software(config)
    populate(config)


def populate(config):
    """Prepares project and populates files to it"""
    ensure_qac_project_directory_tree_created(config)

    retrieve_validate_baseline_file(config)

    generate_project_populating_input_file(config)
    filter_project_populating_input_file(config)

    set_baseline(config)

    populate_files_to_qac_project(config)
    set_compiler_extra_options(config)
    remove_files_from_qac_project(config)


def populate_files_to_qac_project(config):
    """Populates files to Helix QAC project depending on sync_type
    and checks whether return_code is in skip_exit_on_build_return_codes"""
    return_code = 0

    LOGGER.info('Populating QAC Project. Sync type: %s', config.sync_type)

    if config.sync_type == 'JSON':
        _, return_code = qac_commands.sync_project_json(config)

    if config.sync_type == 'BUILD_LOG':
        _, return_code = qac_commands.sync_project_build_log(config)

    if config.sync_type == 'MONITOR':
        _, return_code = qac_commands.sync_project_monitor(config)

    check_if_return_code_in_skip_list(config, return_code,
                                      PROJECT_SYNCHRONIZATION_FAILED_MESSAGE,
                                      RC_SYNC_ERROR)


def generate_project_populating_input_file(config):
    """Generates input file for populating Helix QAC project

    If sync_type is JSON will generate compile_commands;
    If sync_type is BUILD_LOG the build log file will be generated"""
    if config.sync_type in ['JSON', 'BUILD_LOG']:
        LOGGER.info('%s is set to %s', config.get_parameter_name('SYNC_TYPE'),
                    config.sync_type)
        if config.sync_build_command:
            LOGGER.info(
                'Running %s to generate input file for project populating',
                config.get_parameter_name('SYNC_BUILD_COMMAND'))
            return_code = run_build_command(config)
            check_if_return_code_in_skip_list(
                config, return_code, PROJECT_GENERATION_FAILED_MESSAGE,
                RC_BUILD_ERROR)

            check_if_filepath_exists_and_exit_if_not(
                config.get_parameter_name('SYNC_BUILD_LOG_FILE'),
                config.sync_build_log_file)
        else:
            LOGGER.info(
                'Project populating input file will not be generated, '
                'because %s is unset',
                config.get_parameter_name('SYNC_BUILD_COMMAND'))


def run_build_command(config):
    """Runs build_command. If use_python_build_shell is True,
    shell will be used as the program to execute command"""
    return_code = 0

    if config.use_python_build_shell:
        LOGGER.info(
            'The command will be executed through the shell, '
            'because %s enabled',
            config.get_parameter_name('USE_PYTHON_BUILD_SHELL'))
        _, return_code = qac_commands.build_project_with_shell(config)
    else:
        LOGGER.info(
            'The command will not be executed through the shell, '
            'because %s disabled',
            config.get_parameter_name('USE_PYTHON_BUILD_SHELL'))
        _, return_code = qac_commands.build_project_without_shell(config)

    return return_code


def filter_project_populating_input_file(config):
    """Filters project populating input file based on sync_type"""
    if config.sync_type == 'JSON':
        filter_json_populating_file(config)
        check_filepaths_in_json(config)

    if config.sync_type == 'BUILD_LOG':
        filter_build_log_populating_file(config)


def check_filepaths_in_json(config):
    """ Reads file field for every entry in compile_commands.json and
        verifies if the file has read access and located inside of PROJECT_ROOT
        directory.
        If the checks fail, it logs information about found issues and
        interrupts execution unless QAC_IGNORE_PATH_VALIDATION is set."""
    LOGGER.info('Validating paths in %s', config.actual_sync_json)
    filepaths = get_list_of_files_from_compile_commands(
        config.actual_sync_json)

    no_read_access = []
    not_in_project_root = []

    for file_path in filepaths:
        normed_path = path.normpath(file_path)
        if not access(normed_path, R_OK):
            no_read_access.append(file_path)
        if not normed_path.startswith(config.project_root):
            not_in_project_root.append(file_path)

    if len(no_read_access) > 0 or len(not_in_project_root) > 0:
        log_populating_input_file_issues(
            config.ignore_path_validation, no_read_access, not_in_project_root,
            config.get_parameter_name('QAC_IGNORE_PATH_VALIDATION'))
        if not config.ignore_path_validation:
            log_and_exit(RC_INVALID_FILEPATH)


def log_populating_input_file_issues(ignore_flag, access_failures,
                                     project_root_failures, param_name):
    """ Prints list of files which do not have read permissions and
        list of files located outside of PROJECT_ROOT:
        If ignore_flag is set the function logs WARNING banner and
        all list of files as errors."""
    if ignore_flag:
        LOGGER.warning_banner_with_message(
            PATH_VALIDATION_WARNING_MESSAGE.format(param_name))

    for item in access_failures:
        LOGGER.error('File does not exist or no READ access: %s', item)
    for item in project_root_failures:
        LOGGER.error('File is outside of PROJECT_ROOT: %s', item)


def filter_compile_commands(config):
    """Filters compile_commands.json file"""
    fix_cl_specific_chars(config)
    apply_json_sync_filter(config)
    suppress_files_in_compile_commands(config)


def filter_build_log(config):
    """Filters build log file"""
    if config.helper_suppress_file_list_s:
        LOGGER.info('Removing files listed in %s from build log',
                    config.get_parameter_name('HELPER_SUPPRESS_FILE_LIST_S'))

        build_log_file = config.actual_build_log
        suppressed_build_log_file = build_log_file

        suppress_file_in_static_list_s_build_log(
            build_log_file, config.helper_suppress_file_list_s,
            suppressed_build_log_file)
    else:
        LOGGER.info('Leaving build log unchanged, because %s is unset',
                    config.get_parameter_name('HELPER_SUPPRESS_FILE_LIST_S'))


def filter_json_populating_file(config):
    """Copies compile_commands to SCA project folder and filters it"""
    copy_file(config.sync_build_log_file, config.actual_sync_json)

    LOGGER.info('Filtering compile_commands.json file %s',
                config.actual_sync_json)

    filter_compile_commands(config)


def filter_build_log_populating_file(config):
    """Copies build_log file to SCA project folder and filters it"""
    copy_file(config.sync_build_log_file, config.actual_build_log)

    LOGGER.info('Filtering build log file %s', config.actual_build_log)

    filter_build_log(config)


def apply_json_sync_filter(config):
    """Applies JSON sync filter if sync_type_json_path_pattern is specified."""
    if config.sync_type_json_path_pattern:
        LOGGER.info(
            'Removing files that are not matching patterns listed in %s '
            'from compile_commands.json',
            config.get_parameter_name('SYNC_TYPE_JSON_PATH_PATTERN_WHITELIST'))

        compile_commands_file = config.actual_sync_json
        filtered_compile_commands_file = compile_commands_file

        use_json_sync_filter(config.sync_type_json_path_pattern,
                             compile_commands_file,
                             filtered_compile_commands_file)
    else:
        LOGGER.info(
            'Leaving compile_commands.json unchanged, because %s is unset',
            config.get_parameter_name('SYNC_TYPE_JSON_PATH_PATTERN_WHITELIST'))


def fix_cl_specific_chars(config):
    """In case file contains CL specified characters ('@<<', '<<'),
    remove them"""
    compile_commands_file = config.actual_sync_json

    if file_contains_cl_specific_chars(compile_commands_file):
        LOGGER.info('CL specific characters were found in %s. '
                    'Applying fix', compile_commands_file)

        apply_fix_to_cl_compile_commands(compile_commands_file)
    else:
        LOGGER.info('CL specific characters were not found in %s',
                    compile_commands_file)


def suppress_files_in_compile_commands(config):
    """Suppresses files in compile_commands.json in case
    helper_suppress_file_list_s is specified"""
    if config.helper_suppress_file_list_s:
        LOGGER.info('Removing files listed in %s from compile_commands.json',
                    config.get_parameter_name('HELPER_SUPPRESS_FILE_LIST_S'))

        compile_commands_file = config.actual_sync_json
        suppressed_compile_commands_file = compile_commands_file

        suppress_file_in_static_list_s(compile_commands_file,
                                       config.helper_suppress_file_list_s,
                                       suppressed_compile_commands_file)
    else:
        LOGGER.info(
            'Leaving compile_commands.json unchanged, because %s is unset',
            config.get_parameter_name('HELPER_SUPPRESS_FILE_LIST_S'))


def set_compiler_extra_options(config):
    """Sets compiler extra options to files and directories in project"""
    if config.compiler_extra_options:
        qac_version = QacVersion(config.cli_version_string)
        (major, _) = qac_version.major_minor()
        if major < 2022:
            LOGGER.warning_banner_with_message(
                "Compiler extra options won't be applied, "
                "as this feature is only available starting "
                "from Helix QAC version 2022.1")
            return

        i = 0
        for object_item in config.compiler_extra_options:
            for target_path in object_item:
                options_filepath = path.join(config.analysis_path,
                                             f'options-{i}.lst')
                with open_t(options_filepath, 'w') as options_file:
                    lines_to_write = [
                        "%s\n" % line for line in object_item[target_path]
                    ]
                    options_file.writelines(lines_to_write)
                for component in config.qac_modules:
                    LOGGER.info("Setting options from %s file to %s",
                                options_filepath, target_path)
                    qac_commands.project_files(config, component,
                                               options_filepath, target_path)
                i += 1


def remove_files_from_qac_project(config):
    """Removes files from helper_remove_file_list from QAC project"""
    if len(config.helper_remove_file_list) > 0:
        makedirs(config.via_path, exist_ok=True)
        via_file = path.join(config.via_path, "remove_file_list.via")

        write_lines_to_file(via_file, config.helper_remove_file_list)
        LOGGER.info('Removing files listed in %s from Helix QAC project',
                    config.get_parameter_name('HELPER_REMOVE_FILE_LIST'))
        output, return_code = \
            qac_commands.remove_files_from_project(config, via_file)
        if return_code != 0:
            LOGGER.error(
                "Cannot remove files listed in %s from QAC project\n%s",
                config.get_parameter_name('HELPER_REMOVE_FILE_LIST'), output)
