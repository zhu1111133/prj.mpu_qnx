# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: create.py
# ----------------------------------------------------------------------------
"""Defines methods for qac create sumbcommand"""

from re import MULTILINE, finditer

from swq.common.file.file_utils import write_lines_to_file
from swq.common.logger import LOGGER
from swq.common.return_codes import log_and_exit, RC_CMD_FAILED
from swq.qac import qac_commands
from swq.qac.custom_help import set_bosch_custom_help, set_builtin_qac_help, \
    set_component_path_in_xml, set_help_path_in_rcf, \
    set_help_path_in_user_messages
from swq.qac.populate import populate
from swq.qac.qac_utils import configure_qac_software, get_module_toolchain, \
    verify_components_compatibility, prepare_directory_tree
from swq.qac.suppress import suppress_c_header, \
    suppress_file_in_static_list_a


def qac_create(config):
    """Entrypoint for `qac create` subcommand"""
    qac_setup(config)
    populate(config)


def qac_setup(config):
    """Entrypoint for `qac setup` subcommand"""
    configure_qac_software(config)
    prepare_directory_tree(config)

    verify_components_compatibility(config)
    ensure_configuration_file_exists(config)
    link_help_pages_to_warnings(config)

    create_qac_project(config)
    run_post_create_qacli_commands(config)
    configure_qac_project(config)

    configure_files_suppression(config)


def run_post_create_qacli_commands(config):
    """Runs commands defined in QACLI_POST_CREATE_COMMANDS parameter"""
    if config.qacli_post_create_commands:
        LOGGER.info('Configuring QAC project using commands from %s',
                    config.get_parameter_name('QACLI_POST_CREATE_COMMANDS'))

        for command in config.qacli_post_create_commands:
            qac_commands.run_qacli_command(config, command)


def ensure_configuration_file_exists(config):
    """Ensures configuration file for Helix QAC exists
    (ACF, VCF, RCF, NCF and USER_MESSAGES files) in case
    they are defined in configuration"""
    LOGGER.debug('Checking if ACF file exists')
    getattr(config, 'acf_file')
    LOGGER.debug('Checking if VCF file exists')
    getattr(config, 'vcf_file')
    LOGGER.debug('Checking if NCF file exists')
    getattr(config, 'ncf_file')
    LOGGER.debug('Checking if RCF file exists')
    getattr(config, 'rcf_file')
    LOGGER.debug('Checking if User Messages file exists')
    getattr(config, 'user_messages')
    LOGGER.debug('Checking if Custom help file exists')
    getattr(config, 'custom_help_path')


def link_custom_help_pages(config):
    """Links custom help page paths in configuration files"""
    rcf_filepath = config.rcf_file.get_result_filepath()
    user_messages_filepath = config.user_messages.get_result_filepath()

    if config.help_pages_root_dir:
        LOGGER.info(
            'Linking custom help pages from %s in RCF and user messages files',
            config.get_parameter_name('HELP_PAGES_ROOT_DIR'))
        set_help_path_in_rcf(rcf_filepath, config.help_pages_root_dir)
        set_help_path_in_user_messages(user_messages_filepath,
                                       config.help_pages_root_dir)

    if config.custom_help_path:
        LOGGER.info(
            'Linking custom help pages from %s in RCF and user messages files',
            config.get_parameter_name('CUSTOM_HELP_PATH'))
        set_bosch_custom_help(rcf_filepath, config.custom_help_path)
        set_bosch_custom_help(user_messages_filepath, config.custom_help_path)


def link_qac_builtin_help_pages(config):
    """Links QAC builtin help page paths in configuration files"""
    user_messages_filepath = config.user_messages.get_result_filepath()

    LOGGER.info('Linking QAC built-in help pages in user messages file')

    set_builtin_qac_help(user_messages_filepath, config.qac_home_path)
    set_component_path_in_xml(user_messages_filepath, config.qac_home_path)


def link_help_pages_to_warnings(config):
    """Links custom and builtin help page paths to warnings
    in configuration files"""
    link_custom_help_pages(config)
    link_qac_builtin_help_pages(config)


def create_qac_project(config):
    """Creates Helix QAC project"""
    LOGGER.info('Creating Helix QAC project')

    qacli_compiler_options = ' '.join('--cct {}'.format(compiler)
                                      for compiler in config.compiler_list)

    config_files_pair = [('acf', config.acf_file.get_result_filepath()),
                         ('rcf', config.rcf_file.get_result_filepath()),
                         ('vcf', config.vcf_file),
                         ('ncf', config.ncf_file.get_result_filepath()),
                         ('user-messages',
                          config.user_messages.get_result_filepath())]

    output, _ = qac_commands.create_qac_project(config, qacli_compiler_options,
                                                config_files_pair)
    rerun_failed_configuration_scripts(config, output)


def rerun_failed_configuration_scripts(config, content):
    """Parses QAC Project creation output log and re-runs failed scripts.
       If at least one script returns non-zero exit code, execution of the
       SCA Tools will be stopped.
       Helix QAC neither fails nor prints output of the script.
       It is a workaround for quicker localization of the
       configuration issues"""
    regex = r'^((.*)\.py)\r?\nExit Code: (\d+) \(0x[0-9a-fA-F]+\)$'
    return_codes = []
    for match in finditer(regex, content, MULTILINE):
        configuration_script = match.group(1)
        LOGGER.error(
            'Script failed during QAC Project configuration. '
            'Exit code %s:  %s', match.group(3), configuration_script)
        LOGGER.info('Re-run the script...')
        _, ret_code = qac_commands.run_with_qac_python(config,
                                                       configuration_script)
        return_codes.append(ret_code)

    if any(return_codes):
        log_and_exit(RC_CMD_FAILED)


def set_include_path_sync_setting(config):
    """Sets INCLUDE_PATH sync setting in case they are defined
    in qac_sync_settings_include_path"""
    if config.qac_sync_settings_include_path:
        LOGGER.info(
            'Setting the symbols used to extract Include Paths from the '
            'compiler command line, as %s is set',
            config.get_parameter_name('QAC_SYNC_SETTINGS_INCLUDE_PATH'))
        for option in config.qac_sync_settings_include_path:
            qac_commands.apply_sync_settings(config, 'INCLUDE_PATH', option)
    else:
        LOGGER.info(
            'Using QAC default symbols to extract Include Paths from the '
            'compiler command line, as %s is unset',
            config.get_parameter_name('QAC_SYNC_SETTINGS_INCLUDE_PATH'))


def generate_analysis_filter_file(config):
    """Generates options for exclude filter configuration
    from qac_analysis_path_blacklist"""
    LOGGER.info(
        'Generating options file %s for exclude filter configuration from %s',
        config.analysis_filter_filepath,
        config.get_parameter_name('QAC_ANALYSIS_PATH_BLACKLIST'))
    _paths_filter = ('-q {}'.format(path_filter)
                     for path_filter in config.qac_analysis_path_blacklist)
    write_lines_to_file(config.analysis_filter_filepath, _paths_filter)


def configure_exclude_filter_for_module(config, module):
    """Configures blacklist filter specified in qac_analysis_path_blacklist
    to separated QAC module"""
    LOGGER.info('Configuring exclude filter for %s module', module)
    toolchain = get_module_toolchain(config, module)
    qac_commands.apply_path_blacklist(config, module,
                                      config.analysis_filter_filepath,
                                      toolchain)


def configure_exclude_filter_for_modules(config):
    """Configures blacklist filter specified in qac_analysis_path_blacklist
    to QAC modules listed in qac_modules"""
    if config.qac_analysis_path_blacklist:
        generate_analysis_filter_file(config)
        for module in config.qac_modules:
            configure_exclude_filter_for_module(config, module)
    else:
        LOGGER.info(
            'Exclude filter configuration for modules will not be performed, '
            'because %s is unset',
            config.get_parameter_name('QAC_ANALYSIS_PATH_BLACKLIST'))


def configure_exclude_filter_for_sync(config):
    """Configures blacklist filter specified in qac_sync_path_blacklist
    for QAC project synchronization"""
    if config.project_sync_path_blacklist:
        for path in config.project_sync_path_blacklist:
            LOGGER.info(
                'Configuring %s path to be excluded from '
                'project synchronization', path)
            qac_commands.apply_sync_filter(config, path)
    else:
        LOGGER.info(
            'Exclude filter configuration for sync will not be performed, '
            'because %s is unset',
            config.get_parameter_name('QAC_SYNC_PATH_BLACKLIST'))


def configure_qac_project(config):
    """Configures Helix QAC project"""
    qac_commands.set_default_config(config)
    qac_commands.set_source_root(config)

    if not config.c_files_analyzed_as_c:
        LOGGER.info(
            'Removing C extensions from C language and '
            'associating it with C++ language, because %s disabled',
            config.get_parameter_name('C_FILES_ANALYZED_AS_C'))

        qac_commands.setup_c_as_cpp_extensions(config)
    else:
        LOGGER.info(
            'C extension associated with C language, '
            'because %s enabled',
            config.get_parameter_name('C_FILES_ANALYZED_AS_C'))

    set_include_path_sync_setting(config)
    configure_exclude_filter_for_sync(config)
    configure_exclude_filter_for_modules(config)


def configure_files_suppression(config):
    """Configures suppression for QAC project

    If helper_suppress_c_header is specified C headers will be excluded
    from analysis
    If helper_suppress_file_list_a is specified, files from
    helper_suppress_file_list_a will be excluded from analysis"""
    if config.helper_suppress_c_header:
        LOGGER.info(
            'Header files (.h, .hpp) will be excluded from analysis, '
            'because %s enabled',
            config.get_parameter_name('HELPER_SUPPRESS_C_HEADER'))
        suppress_c_header(config)

    if config.helper_suppress_file_list_a:
        LOGGER.info('Files listed in %s will be excluded from analysis',
                    config.get_parameter_name('HELPER_SUPPRESS_FILE_LIST_A'))
        suppress_file_in_static_list_a(config,
                                       config.helper_suppress_file_list_a)
