# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: qac_utils.py
# ----------------------------------------------------------------------------
"""Defines qac utils"""
from os import makedirs, path, walk as os_walk
from datetime import datetime
from glob import glob
from swq.common.constants import LOGS_PREFIX, IS_WINDOWS
from swq.common.file.file_utils import load_json_file, safe_load_xml
from swq.common.filesystem.filesystem_utils import clean_directory, \
    safe_delete_dirtree, normalize_path
from swq.common.logger import LOGGER, BANNER_LINE
from swq.common.return_codes import log_and_exit, RC_SUCCESS, \
    RC_QAC_CONFIGURATION_INCONSISTENT, RC_QAC_MODULES_VERSION_MISMATCH, \
    RC_ANALYZE_ERROR, RC_CMD_FAILED, RC_FILE_PARSE_FAILED
from swq.common.file.file_utils import get_list_of_files_from_file, \
    parse_xml_file
from swq.qac import qac_commands
from swq.qac.constants import EXPORT_DIR, SCA_TOOL_DIR
from swq.qac import license_checker
from swq.qac.qac_version import QacVersion


def _get_component_name(component):
    return component.rsplit('-')[0]


def _get_component_version(component):
    return component.rsplit('-')[1]


def has_summary_export(config):
    """Checks if QAC version supports summary export"""
    qac_version = QacVersion(config.cli_version_string)
    (major, minor) = qac_version.major_minor()

    return qac_version.is_helix() and (major > 2019 or
                                       (major == 2019 and minor > 1))


def has_log_command(config):
    """Checks if QAC version supports 'qacli log' command"""
    return has_summary_export(config)


def resolve_filepath_list_from_path_or_pattern(filepath):
    """Resolves wildcards in a given file path and returns
    a list of all matching files"""
    if '*' in filepath:
        return glob(filepath, recursive=True)
    return [filepath]


def get_builtin_python(config):
    """Returns path to python binary distributed with Helix QAC"""
    if IS_WINDOWS:
        python_wildcard = path.join(config.qac_home_path, 'components',
                                    'python*', 'python.exe')
    else:
        python_wildcard = path.join(config.qac_home_path, 'components',
                                    'python*', 'bin', 'python')

    return resolve_filepath_list_from_path_or_pattern(python_wildcard)[0]


def get_files_from_analyze_list(config):
    """Gets files from analyze list and makes filepaths absolute"""
    absolute_paths = [
        config.get_absolute_path_or_relative_to_project_root(filepath).replace(
            '\\', '/').strip()
        for filepath in get_list_of_files_from_file(config.analyze_list)
    ]
    return [
        f.replace('\\', '/').strip() for filepath in absolute_paths
        for f in resolve_filepath_list_from_path_or_pattern(filepath)
    ]


def get_list_of_files_from_severity_summary_xml(config):
    """Generates severity summary XML report and returns list of
    files from the report"""
    files_in_summary = []
    _, return_code = qac_commands.export_project_summary(config)

    if return_code != 0:
        LOGGER.error("Failed to get list of project files")
        log_and_exit(RC_CMD_FAILED)

    LOGGER.info("Parsing Summary XML file = %s",
                config.severity_summary_xml_filepath)
    xml_tree = safe_load_xml(config.severity_summary_xml_filepath)
    xml_root = xml_tree.getroot()
    try:
        files_in_summary = [
            file_entity.find('Name').text.replace('\\', '/')
            for file_entity in xml_root.iter('File')
        ]
    except AttributeError:
        LOGGER.error("Failed get list of project files from %s",
                     config.severity_summary_xml_filepath)
        log_and_exit(RC_FILE_PARSE_FAILED)

    return files_in_summary


def get_relevant_files_for_analysis_and_exit_if_none(files_in_analyze_list,
                                                     files_in_project,
                                                     analyze_list_file):
    """Gets files from analyze list and that are present
    in QAC project"""
    LOGGER.info("Filtering out the files not existing in QAC Project "
                "from the analyze list")
    relevant_files = set(files_in_project).intersection(
        set(files_in_analyze_list))
    irrelevant_files = set(files_in_analyze_list).difference(
        set(relevant_files))
    if not relevant_files:
        LOGGER.info("None of the files from {} exist "
                    "in QAC project".format(analyze_list_file))
        log_and_exit(RC_SUCCESS)
    if irrelevant_files:
        LOGGER.warning(
            "Files that are in analyze list and do not exist "
            "in the QAC project:\n%s", "\n".join(irrelevant_files))
    else:
        LOGGER.info("All files exist in QAC Project. No filtering needed")

    return relevant_files


def get_log_timestamp():
    """Returns timestamp"""
    return datetime.today().strftime('%Y%m%d_%H%M%S.%f')[:-3]


def get_qac_installed_component_path(qac_home_path,
                                     component_name,
                                     check_version=True):
    """Searchs and returns QAC component path if such exists.
    Search can be done with exact component version or with name only"""
    def get_component_path_if_exists_or_none(component_path, target_component):
        component_name = path.basename(component_path).lower()
        if not check_version:
            component_name = _get_component_name(component_name)

        return target_component.lower() == component_name

    qac_components_path = path.normpath(path.join(qac_home_path, 'components'))

    for component_filepath in glob('{}/**'.format(qac_components_path)):
        if get_component_path_if_exists_or_none(component_filepath,
                                                component_name):

            return component_filepath

    return None


def get_components_from_acf_file(acf_filepath):
    """Returns list of components from ACF file"""
    xml_tree = parse_xml_file(acf_filepath)
    xml_root = xml_tree.getroot()
    components = xml_root.find('components')

    if components is None:
        return []

    return [
        "{}-{}".format(component.attrib['name'], component.attrib['version'])
        for component in components.findall('component')
        if component.attrib['name'] and component.attrib['version']
    ]


def check_if_component_versions_differ(first_component, second_component):
    """Checks if provided component version differ"""

    if _get_component_version(first_component) != \
        _get_component_version(second_component):
        LOGGER.error(
            "Component version specified in ACF and available "
            "in components folder are different. "
            "Please check %s component's version",
            _get_component_name(first_component))

        return True

    return False


def verify_components_compatibility(config):
    """Checks components defined in ACF and QAC_MODULES"""
    components_from_acf = get_components_from_acf_file(
        config.acf_file.get_result_filepath())

    _error_detected = False
    _mismatch_error_detected = False
    for component in config.qac_modules:
        if component not in components_from_acf:
            _error_detected = True
            LOGGER.error("QAC component %s is not present in ACF file",
                         component)

    for component in components_from_acf:
        component_name = _get_component_name(component)
        qac_installed_component_path = get_qac_installed_component_path(
            config.qac_home_path, component_name, check_version=False)

        if not qac_installed_component_path:
            LOGGER.warning("Component %s cannot be found in components path",
                           component)
            continue

        qac_installed_component = path.basename(qac_installed_component_path)
        _mismatch_error_detected |= check_if_component_versions_differ(
            component, qac_installed_component)

    if config.ignore_validation:
        if _error_detected or _mismatch_error_detected:
            _warning_message = 'QAC components validation errors are ' + \
                'ignored, because "{}" is set. See errors above!'.format(
                    config.get_parameter_name('IGNORE_VALIDATION'))
            LOGGER.warning_banner_with_message(_warning_message)
    else:
        if _error_detected:
            log_and_exit(RC_QAC_CONFIGURATION_INCONSISTENT)
        if _mismatch_error_detected:
            log_and_exit(RC_QAC_MODULES_VERSION_MISMATCH)


def get_module_toolchain(config, module):
    """Returns module toolchain specified in 'target' field
    by its name and version"""
    def _get_qacli_supported_toolchain(target):
        if target == 'C_CPP':
            return 'C/C++'
        return target

    xml_tree = parse_xml_file(config.acf_file.get_result_filepath())
    xml_root = xml_tree.getroot()
    components = xml_root.find('components')
    module_name = module.split('-')[0]
    module_version = module.split('-')[1]

    for component in components.findall('component'):
        if component.attrib['name'] == module_name and \
            component.attrib['version'] == module_version:
            return _get_qacli_supported_toolchain(component.attrib['target'])

    return None


def check_if_return_code_in_skip_list(config, return_code, message, exit_code):
    """Checks if return_code is in skip_exit_on_build_return_codes and
    exit otherwise"""
    parameter_name = \
        config.get_parameter_name('SKIP_EXIT_ON_BUILD_RETURN_CODES')
    if return_code != 0:
        if return_code not in config.skip_exit_on_build_return_codes:
            LOGGER.error('%s. Return code %s is not in %s list', message,
                         return_code, parameter_name)
            log_and_exit(exit_code)
        else:
            LOGGER.info('Return code %s is in %s list', return_code,
                        parameter_name)


def configure_qac_software(config):
    """Configures Helix QAC software according to provided settings
    in configuration file"""
    license_checker.ensure_license_servers_configured(config)

    qac_commands.set_debug_level(config)

    if has_log_command(config):
        qac_commands.enable_project_logging(config)

    if config.max_parallel_workers:
        LOGGER.info('Setting number of CPUs to be used in analysis to %s',
                    config.max_parallel_workers)

        qac_commands.set_maximum_cpu(config)
    else:
        LOGGER.info('Number of CPU to use for QAC analysis left unchanged. '
                    'Using pre-configured value')


def prepare_directory_tree(config):
    """Prepares directory tree for Helix QAC project creation and
    further SCA processing"""
    if config.cleanup_on_create:
        LOGGER.info(
            'Cleaning up project and exports directories, '
            'because %s enabled',
            config.get_parameter_name('CLEANUP_ON_CREATE'))

        remove_qac_export_directories(config)
        cleanup_qac_project_directory(config)
    else:
        LOGGER.info('Not performing cleanup, because %s disabled',
                    config.get_parameter_name('CLEANUP_ON_CREATE'))

    ensure_qac_project_initial_directory_tree_created(config)


def cleanup_qac_project_directory(config):
    """Cleans up qac_project_path directory"""
    # Temporary solution to keep sca log files during cleanup
    if config.qac_project_path in config.helper_logs_path:
        clean_directory(config.qac_project_path,
                        exclude_regex=rf'{LOGS_PREFIX}.*\.log')

        for dir_path, _, _ in os_walk(config.qac_project_path):
            absolute_path = path.join(config.qac_project_path, dir_path)
            # Do not remove files under helper_logs_path
            if config.helper_logs_path in absolute_path:
                continue

            if absolute_path not in config.helper_logs_path:
                clean_directory(absolute_path)
                safe_delete_dirtree(absolute_path)
    else:
        safe_delete_dirtree(config.qac_project_path)


def ensure_qac_project_initial_directory_tree_created(config):
    """Ensures initial directory tree for QAC project is created"""
    makedirs(config.qac_project_path, exist_ok=True)
    makedirs(path.join(config.qac_project_path, SCA_TOOL_DIR, 'configuration'),
             exist_ok=True)
    makedirs(path.join(config.qac_project_path, SCA_TOOL_DIR, 'logs'),
             exist_ok=True)
    makedirs(config.custom_config_path, exist_ok=True)
    makedirs(config.helper_logs_path, exist_ok=True)


def ensure_qac_project_directory_tree_created(config):
    """Ensures directory tree for QAC project analysis results is created"""
    makedirs(path.join(config.qac_project_path, SCA_TOOL_DIR, EXPORT_DIR),
             exist_ok=True)
    makedirs(path.join(config.qac_project_path, 's101'), exist_ok=True)
    makedirs(path.join(config.helper_logs_path, 'analysis'), exist_ok=True)
    makedirs(path.join(config.helper_logs_path, 'qavupload'), exist_ok=True)
    makedirs(config.target_baseline_folder, exist_ok=True)
    makedirs(config.export_path, exist_ok=True)
    makedirs(config.project_reports_path, exist_ok=True)
    makedirs(config.analysis_path, exist_ok=True)


def ensure_qac_exports_directory_tree_created(config):
    """Ensures directory tree for QAC exports created"""
    makedirs(config.export_path, exist_ok=True)
    makedirs(config.project_reports_path, exist_ok=True)
    makedirs(config.project_diagnostics_path, exist_ok=True)


def remove_qac_export_directories(config):
    """Removes QAC export directories"""
    safe_delete_dirtree(config.export_path)
    safe_delete_dirtree(config.project_reports_path)
    safe_delete_dirtree(config.project_diagnostics_path)


def get_analyze_list_file(config):
    """Returns path to analyze list.
    If reuse_analyze_list is set, returns path to processed analyze_list
    which were used on analyze step.
    If analyze_list is set, returns path to its value if reuse_analyze_list is
    not set, otherwise ignored."""
    analyze_list_file = None
    if config.reuse_analyze_list:
        LOGGER.info(
            '%s is set. Reuse file from analysis to generate reports: %s',
            config.get_parameter_name('REUSE_ANALYZE_LIST'),
            config.actual_analyze_list)
        analyze_list_file = config.actual_analyze_list
    elif config.analyze_list:
        LOGGER.info('%s is set. File is to be used to generate reports: %s',
                    config.get_parameter_name('ANALYZE_LIST'),
                    config.analyze_list)
        analyze_list_file = config.analyze_list
    return analyze_list_file


def exit_if_file_empty_or_not_exist(filepath):
    """Checks if file is empty or does not exist and exits with SUCCESS
    exit code if it is True"""
    if filepath is not None:
        if not path.exists(filepath):
            LOGGER.info(
                'No files specified to generate reports. '
                'File does not exist: %s', filepath)
            log_and_exit(RC_SUCCESS)
        if path.getsize(filepath) == 0:
            LOGGER.info(
                'No files specified to generate reports. '
                'File is empty: %s', filepath)
            log_and_exit(RC_SUCCESS)


def validate_analysis_results(config):
    """ Check if config.analysis_lock file exists (it means qac analyze
    command was run) and does not contain QAC component failures (non-zero
    exit codes), which means code parser errors, etc."""
    if not path.exists(config.analysis_lock):
        LOGGER.error_banner_with_message(
            'QAC Analysis either was not run or failed. '
            'Please re-run qac analyze..')
        log_and_exit(RC_ANALYZE_ERROR)

    analyze_errors = load_json_file(config.analysis_lock)

    if len(analyze_errors) > 0:
        LOGGER.error_banner_with_message(
            'There were failures happened during file analysis')
        LOGGER.error('QAC Component - Return Code - File path')
        for item in analyze_errors:
            LOGGER.error('%-6s - %-2s - %s', item['module'],
                         item['return_code'],
                         normalize_path(config.project_root, item['path']))
        LOGGER.error(BANNER_LINE)
        log_and_exit(RC_ANALYZE_ERROR)
