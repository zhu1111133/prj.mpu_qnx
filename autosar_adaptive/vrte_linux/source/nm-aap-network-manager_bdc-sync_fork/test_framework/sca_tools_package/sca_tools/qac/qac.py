#!/usr/bin/env python
# ----------------------------------------------------------------------------
# Usage: This is a script to help developers with the usage
# of the HELIX framework
# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: qac.py
# Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
#            Andre Silva CC-AD/ESW4 (Maintainer)
# ----------------------------------------------------------------------------

from os import chdir, getcwd, listdir, path, makedirs, remove
from datetime import datetime
from glob import glob
from xml.dom import minidom
from json import dumps, load
from re import MULTILINE, compile as re_compile, finditer
from shutil import rmtree, copytree, copy
from shutil import Error as shutilerror
from zipfile import ZipFile, ZIP_DEFLATED

from common.logger import LOGGER
from common.config.config_parser_utils import open_t
from common.return_codes import log_and_exit, RC_ANALYZE_ERROR, \
    RC_BUILD_ERROR, RC_INVALID_CMD_PARAMETERS, RC_SYNC_ERROR, \
    RC_PROJECT_DOES_NOT_EXISTS, RC_EXPORT_FAILED
from qac import qac_commands
from qac import qac_utils
from qac.config_qac_args import SYNC_BUILD_LOG_FILE, SYNC_BUILD_COMMAND, \
    QAC_ANALYSIS_PATH_BLACKLIST, TARGET_CONFIG_LEVEL, \
    QAC_SYNC_SETTINGS_INCLUDE_PATH
from qac.qac_version import QacVersion
from qac.license_checker import validate_license_settings
from qac.file_transfer import \
    copy_file_to_local_target_if_source_in_shared_folder
from qac.project_state import ProjectState, REGEX_FOR_ANALYSIS_LOG_STRING
from qac.suppress import suppress_file_in_static_list_s, \
    dump, suppress_c_header, suppress_file_in_static_list_a, \
    suppress_file_in_static_list_s_build_log
from qac.exporters.state_exporter import export_reports, \
    export_analysis_report, export_html_analysis_report, \
    export_view_html_summary, filter_csv_values_for_serverity_8_and_9


def _safe_remove_file(filepath):
    try:
        remove(filepath)
        LOGGER.info('File removed: %s', filepath)
        return True
    except OSError as error:
        LOGGER.warning('Could not remove file %s due to %s', filepath, error)
        return False


def _safe_delete_dirtree(directory):
    filepath_tree_depth = len(directory.split(path.sep))
    system_tree_depth_threshold = 3
    # Avoids problems as this can be a rather dangerous operation one should
    # check if this is not a system file or root of
    # user home folder for instance
    if path.exists(
            directory) and filepath_tree_depth >= system_tree_depth_threshold:
        LOGGER.info('Deleting directory = %s', directory)
        rmtree(directory, ignore_errors=True, onerror=None)
        # Avoids async deletion problems
        max_retries = 32768
        retries = 0
        while path.exists(directory) and retries < max_retries:
            retries += 1


def _get_export_path(config):
    return path.join(config.qac_project_path, "helper_logs", "export")


def _create_directories_structure(config):
    makedirs(config.qac_project_path, exist_ok=True)
    makedirs(path.join(config.qac_project_path, "s101"), exist_ok=True)
    makedirs(path.join(config.qac_project_path, "custom_config"),
             exist_ok=True)
    makedirs(config.helper_logs_path, exist_ok=True)
    makedirs(path.join(config.helper_logs_path, "analysis"), exist_ok=True)
    makedirs(path.join(config.helper_logs_path, "qavupload"), exist_ok=True)
    makedirs(path.join(config.helper_logs_path, "export"), exist_ok=True)
    makedirs(config.via_path, exist_ok=True)
    makedirs(_get_export_path(config), exist_ok=True)
    makedirs(config.project_reports_path, exist_ok=True)


def _cleanup_project(config):
    # make sure we clean any old projects
    _safe_delete_dirtree(config.qac_project_path)
    _create_directories_structure(config)
    _cleanup_exports(config)


def _cleanup_exports(config):
    export_path = _get_export_path(config)
    _safe_delete_dirtree(export_path)
    makedirs(export_path, exist_ok=True)
    _safe_delete_dirtree(config.project_reports_path)
    makedirs(config.project_reports_path, exist_ok=True)


def create_prqa_project(config, compiler_list, rcf, acf, vcf, ncf, messages):
    return_value = 0
    config_files_pair = [
        ('rcf', rcf),
        ('acf', acf),
        ('vcf', vcf),
        ('ncf', ncf),    # this ncf config style is deprecated with HELIX
        ('user-messages', messages)
    ]

    [_,
     return_value] = qac_commands.create_qac_project(config, compiler_list,
                                                     config_files_pair)

    qac_commands.set_source_root_path(config)
    qac_commands.set_default_config(config)
    qac_commands.set_source_code_root(config)
    qac_commands.setup_c_as_cpp_extensions(config)
    # disabled listing of config files since it takes up to 30sec
    # list_config_files(config)
    # HELIX conformal ncf config:
    # set_namerule_config(config)
    return return_value


def report(config, report_type, copy_to_reports: bool = True):
    def _get_ignore_dependencies_flag():
        qac_version = QacVersion(config.cli_version_string)
        (major, minor) = qac_version.major_minor()
        return qac_version.is_helix() and major >= 2019 and minor >= 2

    def _get_parallel_flag():
        qac_version = QacVersion(config.cli_version_string)
        (major, _) = qac_version.major_minor()
        return qac_version.is_helix() and major >= 2020

    output_path = config.project_reports_path
    report_path = path.join(config.qac_project_path, "report")
    qac_commands.export_report(
        config,
        report_type,
        parallel=_get_parallel_flag(),
        ignore_dependencies=_get_ignore_dependencies_flag())
    if copy_to_reports:
        try:
            _safe_delete_dirtree(report_path)
            copytree(output_path, report_path)
            LOGGER.info("Report folder copied to project root %s", report_path)
        except shutilerror as excp:
            LOGGER.error("Failed copying report folder: %s", excp)
    return report_path


def export_qa_message(config):
    _, return_code = qac_commands.export_project_overview(config)
    if return_code in [0, 2]:
        LOGGER.info(
            "Export okay, Return code 2 equals Command Processing Failure, \
            please check logs for findings")
    else:
        LOGGER.error("view export return code: %s", return_code)
        log_and_exit(RC_EXPORT_FAILED)


def export_qacli_view(config):
    """ Export view"""
    csv_values = ProjectState(config).get_analysis_csv_values()
    only_8_and_9_csv_values = filter_csv_values_for_serverity_8_and_9(
        csv_values)

    export_analysis_report(config, config.project_git_commit, csv_values)
    if config.generate_html:
        export_html_analysis_report(config, config.project_git_commit,
                                    only_8_and_9_csv_values)
        export_view_html_summary(config, csv_values)


def _create_project_state(config, metrics: bool):
    _cleanup_exports(config)
    # Generates results_data.xml and json files
    if metrics:
        report(config, 'HMR', copy_to_reports=False)
    # Generates severity_summary.xml
    if qac_utils.has_summary_export(config):
        qac_commands.export_project_summary(config)
    # Creates unified state.json
    project_state = ProjectState(config).create()
    with ZipFile(config.state_filepath, 'w',
                 compression=ZIP_DEFLATED) as state_file:
        state_file.writestr('state.json', dumps(project_state))
        LOGGER.info('Created successfully a state dump of the project at %s',
                    config.state_filepath)


def save_output(qac_project_path, log_name, output):
    save_build_path = path.join(qac_project_path, "helper_logs", "output")
    makedirs(save_build_path, exist_ok=True)
    output_log_file = path.join(save_build_path, log_name)
    LOGGER.info("Saving output log to file %s", output_log_file)
    with open_t(output_log_file, mode="w") as output_file:
        output_file.write(output)


def save_build_log(qac_project_path, build_log):
    save_build_path = path.join(qac_project_path, "helper_logs", "build")
    makedirs(save_build_path, exist_ok=True)
    build_log_file = path.join(save_build_path, "build.log")
    LOGGER.info("Saving build log to: " + build_log_file)
    copy(build_log, build_log_file)


def sync_project(config):
    LOGGER.info("### SYNC PROJECT ###")
    return_value = RC_SYNC_ERROR
    chdir(config.project_root)
    sync_type = config.sync_type
    if sync_type in ("JSON", "BUILD_LOG"):
        LOGGER.info("using build log: " + config.sync_build_log_file)

    if sync_type == "JSON":
        sync_type_json_path_pattern_string = config.sync_type_json_path_pattern
        build_log = config.sync_build_log_file
        if sync_type_json_path_pattern_string:
            build_log = _use_json_sync_filter(
                sync_type_json_path_pattern_string, build_log)
        save_build_log(config.qac_project_path, build_log)
        if config.helper_suppress_file_list_s:
            LOGGER.info("### SUPPRESS FILE IN STATIC LIST FOR SYNC###")
            file_list_path_s = config.helper_suppress_file_list_s
            LOGGER.info("Use sync suppression list: %s", file_list_path_s)
            build_log = suppress_file_in_static_list_s(build_log,
                                                       file_list_path_s)
        [_, return_value] = qac_commands.sync_project_json(config, build_log)

    if sync_type == "BUILD_LOG":
        build_log = config.sync_build_log_file
        if config.helper_suppress_file_list_s:
            LOGGER.info("### SUPPRESS FILE IN STATIC LIST FOR SYNC###")
            file_list_path_s = config.helper_suppress_file_list_s
            LOGGER.info("Use sync suppression list: " + file_list_path_s)
            build_log = suppress_file_in_static_list_s_build_log(
                config.project_root, build_log, file_list_path_s)
        [_, return_value] = qac_commands.\
            sync_project_build_log(config, build_log)

    if sync_type == "MONITOR":
        [_, return_value] = qac_commands.sync_project_monitor(config)
        optimize_helix_project(config)

    if return_value not in config.skip_exit_on_build_return_codes:
        LOGGER.error("Sync step return code was %s not in %s", return_value,
                     config.skip_exit_on_build_return_codes)
        log_and_exit(RC_SYNC_ERROR)

    return return_value


def _use_json_sync_filter(sync_type_json_path_pattern_string, build_log):
    LOGGER.info("# using JSON filters: " + sync_type_json_path_pattern_string)
    pattern_regex = re_compile(sync_type_json_path_pattern_string)

    modified_buildlog = build_log + ".tmp"

    modified_json = []
    with open_t(build_log) as fin:
        data = load(fin)
        LOGGER.info("Original JSON length: %s", len(data))
        for item in data:
            if pattern_regex.search(item['file']):
                modified_json.append(item)
    LOGGER.info("Filtered JSON length: %s", len(modified_json))
    with open_t(modified_buildlog, mode="wt") as fout:
        dump(modified_json, fout, sort_keys=True, indent=4, ensure_ascii=False)
    return modified_buildlog


def check_for_custom_help(config, file_to_check):
    if config.custom_help_path:
        LOGGER.info("Using custom help")
        help_keyword = "__bosch_help__"
        modified_file = path.join(config.qac_project_path, 'custom_config',
                                  'custom_rcf.xml')
        makedirs(path.dirname(modified_file), exist_ok=True)
        with open_t(file_to_check) as fin:
            with open_t(modified_file, mode="wt") as fout:
                for line in fin:
                    fout.write(
                        line.replace(help_keyword, config.custom_help_path))
        return modified_file

    return file_to_check


def check_and_replace_component_path_in_xml(config, xml_in_filepath: str):
    def get_prqa_component_path(component_name):
        def is_component_name_in_qac_bin_path(component_path,
                                              target_component):
            component_name = path.basename(component_path).rsplit(
                '-')[0].lower()
            return target_component.lower() == component_name

        # TODO - Workaround to avoid changing all the script behavior
        # to expect the qac_bin_path to be the root of the PRQA package
        # and not the bin folder
        prqa_components_path = config.qac_bin_path
        common_bin_rel_path = path.join('common', 'bin')
        if common_bin_rel_path in config.qac_bin_path:
            prqa_components_path = path.normpath(
                path.join(config.qac_bin_path, '..', '..', 'components'))

        for component_filepath in glob('{}\\**'.format(prqa_components_path)):
            if is_component_name_in_qac_bin_path(component_filepath,
                                                 component_name):
                return component_filepath

        return None

    help_keyword = '__component_path__'
    LOGGER.info('config.qac_project_path= {} xml_in_filepath= {}'.format(
        config.qac_project_path, xml_in_filepath))

    xml_out_filepath = path.join(config.qac_project_path, 'custom_config',
                                 'custom_messages.xml')

    with open_t(xml_in_filepath) as xml_in_file:
        xml_in_content = xml_in_file.read()
        if help_keyword not in xml_in_content:
            LOGGER.info(
                'Not creating a new messages file due to absence of %s',
                help_keyword)
            return xml_in_filepath

        LOGGER.info('Using custom cpp help')
        dom_tree = minidom.parseString(xml_in_content)
        messages = dom_tree.getElementsByTagName('messages')
        for message in messages:
            component_name = message.getAttribute('component')
            component_filepath = get_prqa_component_path(component_name)
            if component_filepath is not None:
                for component_message in message.getElementsByTagName(
                        'message'):
                    help_attribute = component_message.getAttribute('help')

                    if help_keyword in help_attribute:
                        component_message.setAttribute(
                            'help',
                            help_attribute.replace(help_keyword,
                                                   component_filepath))
            else:
                LOGGER.error("component not found: " + component_name)
        with open_t(xml_out_filepath, mode="w+") as output_file:
            xml_content = dom_tree.toprettyxml(newl='')
            output_file.write(xml_content)

        return xml_out_filepath


def check_for_qa_msg(config, file_to_check):
    qa_help_keyword = "__qa_help__"

    LOGGER.info("file_to_check= %s", file_to_check)
    LOGGER.info("config.qac_project_path= %s", config.qac_project_path)

    modified_file = path.join(config.qac_project_path, 'custom_config',
                              'custom_messages.xml')
    with open_t(file_to_check) as fin:
        fin_content = fin.read()

        if qa_help_keyword in fin_content:
            LOGGER.info("Using built-in prqa help")
            with open_t(modified_file, mode="wt") as fout:
                for line in fin.readlines():
                    fout.write(
                        line.replace(qa_help_keyword, config.qa_help_path))

            return modified_file

    return file_to_check


def check_if_project_exists(qac_project_path):
    if not path.exists(qac_project_path):
        LOGGER.error("Project not found on path %s. Can't continue",
                     qac_project_path)
        log_and_exit(RC_PROJECT_DOES_NOT_EXISTS)


def get_log_timestamp():
    return datetime.today().strftime('%Y%m%d_%H%M%S.%f')[:-3]


def analyze_project(config):
    def analyze_file_and_check(a_file):
        output_log_file = path.join(
            config.analysis_path,
            "analyze_output_{}.log".format(get_log_timestamp()))
        [_, return_value] = qac_commands.analyze_file(config, a_file,
                                                      output_log_file)
        check_analysis_output_for_nonzeros(config, output_log_file,
                                           return_value)
        return return_value

    _clean_analysis_logs(config.qac_log_path)
    return_value = 0
    if config.analyze_list:
        file_list_path = config.analyze_list
        if path.exists(file_list_path):
            _return_value = analyze_file_and_check(
                '-F  {}'.format(file_list_path))
            return_value = _return_value if _return_value != 0 else 0
        else:
            LOGGER.error("The file {} doesn't exist!".format(file_list_path))
            log_and_exit(RC_ANALYZE_ERROR)
    elif config.use_flist:
        return_value = analyze_file_and_check(config.analyze_file)
    else:
        # empty files analyzes the whole project
        return_value = analyze_file_and_check(None)

    _save_analysis_logs(config)

    return return_value


def check_analysis_output_for_nonzeros(config, output_log_file, return_value):
    def _log_errors_and_exit_if_necessary(failed_files):
        if len(failed_files) > 0:
            LOGGER.error("Found %s with non-0 exit codes.", len(failed_files))
            with open_t(output_log_file.replace("analyze_output_",
                                                "analyze_failures_"),
                        mode="w+",
                        encoding='utf-8') as output_file:
                output_file.writelines(failed_files)
        if return_value != 0:
            LOGGER.error(
                "Analysis failed with return code %s. Failed files = %s",
                return_value, failed_files)

            if config.skip_exit_on_analysis_return_codes and (return_value in (
                    config.skip_exit_on_analysis_return_codes)):
                LOGGER.info("skip_exit_on_analysis_return_codes: {}".format(
                    config.skip_exit_on_analysis_return_codes))
            else:
                _save_analysis_logs(config)
                log_and_exit(RC_ANALYZE_ERROR)

    LOGGER.info('Checking out analysis output for potential failures')
    failed_files = []

    if not path.exists(output_log_file):
        LOGGER.warning("Analysis log not found: %s", output_log_file)
        return

    with open_t(output_log_file) as analysis_log:
        analysis_log_content = analysis_log.read()
        for match in finditer(REGEX_FOR_ANALYSIS_LOG_STRING,
                              analysis_log_content, MULTILINE):
            prqa_return_code = match.group('return_code')
            if prqa_return_code != "0":
                match_string = 'path={}, module={}, return_code={}'.format(
                    match.group('path'), match.group('module'),
                    match.group('return_code'))
                if match.group('timestamp'):
                    match_string = '{}, timestamp={}'.format(
                        match_string, match.group('timestamp'))
                LOGGER.error(match_string)
                failed_files.append(match_string)
        _log_errors_and_exit_if_necessary(failed_files)
    return failed_files


def _save_analysis_logs(config):
    log_artifact_dir = config.analysis_path
    logs_dir = config.qac_log_path
    LOGGER.info("Saving logs from %s to %s", logs_dir, log_artifact_dir)

    if path.exists(config.qac_log_path):
        makedirs(log_artifact_dir, exist_ok=True)
        filelist = listdir(logs_dir)
        for filepath in filelist:
            LOGGER.info("Saving file %s", filepath)
            copy(path.join(logs_dir, filepath), log_artifact_dir)
    else:
        LOGGER.info("Nothing to save in %s", logs_dir)


def _clean_analysis_logs(logs_dir):
    LOGGER.info("Cleaning logs in directory %s", logs_dir)
    if path.exists(logs_dir):
        for filename in listdir(logs_dir):
            _safe_remove_file(path.join(logs_dir, filename))
    else:
        LOGGER.info("Nothing to clean in the directory %s", logs_dir)


def build_project_when_json_or_build_log(config) -> int:
    sync_type = config.sync_type
    return_value = 0
    if sync_type in ['JSON', 'BUILD_LOG']:
        uses_sync_file = config.sync_build_log_file \
            or config.sync_build_log_via_arg
        if uses_sync_file and config.sync_build_command:
            if config.use_python_build_shell:
                [_,
                 return_value] = qac_commands.build_project_with_shell(config)
            else:
                [_, return_value
                 ] = qac_commands.build_project_without_shell(config)
        else:
            LOGGER.warning("No %s or %s provided in config, skipping build.",
                           SYNC_BUILD_LOG_FILE, SYNC_BUILD_COMMAND)

    if return_value not in config.skip_exit_on_build_return_codes:
        LOGGER.error("Build step return code was %s not in %s", return_value,
                     config.skip_exit_on_build_return_codes)
        log_and_exit(RC_BUILD_ERROR)

    return return_value


def apply_qac_analysis_path_blacklist(config):
    def _apply_to_module(module):
        analysis_filter_filepath = path.join(config.via_path,
                                             "analysis_filter.via")
        LOGGER.info("Appyling %s to module %s", QAC_ANALYSIS_PATH_BLACKLIST,
                    module)
        qac_commands.apply_path_blacklist(config, module,
                                          analysis_filter_filepath)

    # without modules we cant continue
    modules = config.qac_modules
    if modules and config.qac_analysis_path_blacklist:
        LOGGER.info('Using %s = %s', QAC_ANALYSIS_PATH_BLACKLIST,
                    config.qac_analysis_path_blacklist)
        with open_t(path.join(config.via_path, "analysis_filter.via"),
                    mode="w+") as analysis_filter_file:
            analysis_filter_file.writelines([
                '-q {}\n'.format(path_filter)
                for path_filter in config.qac_analysis_path_blacklist
            ])
        list(map(_apply_to_module, modules))


def create_new_project(config):
    LOGGER.info("### CREATING NEW PRQA PROJECT ###")
    return_value = 0
    # Always creates the directory structure to avoid path problems
    _create_directories_structure(config)
    if config.cleanup_on_create:
        _cleanup_project(config)
    # pre processing config
    absolute_rcf = check_for_custom_help(config, config.rcf_file)
    LOGGER.info('cwd = %s, user_messages = %s', getcwd(), config.user_messages)
    absolute_messages = check_for_qa_msg(config, config.user_messages)
    absolute_messages = check_and_replace_component_path_in_xml(
        config, absolute_messages)
    absolute_vcf = config.vcf_file
    absolute_ncf = config.ncf_file
    absolute_acf = config.acf_file
    compiler_list = ' '.join([
        '--cct {}'.format(compiler) for compiler in config.compiler_list
    ]).rstrip()

    LOGGER.info(
        'cwd = %s, acf = %s, ncf = %s, rcf = %s, vcf = %s, user_messages = %s',
        getcwd(), absolute_acf, absolute_ncf, absolute_rcf, absolute_vcf,
        absolute_messages)
    return_value = create_prqa_project(config, compiler_list, absolute_rcf,
                                       absolute_acf, absolute_vcf,
                                       absolute_ncf, absolute_messages)

    LOGGER.info("### APPLYING PRQA SYNC FILE FILTERS ###")
    qac_commands.apply_sync_filters(config)

    LOGGER.info("### APPLYING PRQA ANALYSIS FILE FILTERS ###")
    apply_qac_analysis_path_blacklist(config)

    validate_license_settings(config)

    LOGGER.info("### SETTING DEBUG LEVEL ###")
    qac_commands.set_debug_level(config)

    if config.verbose:
        LOGGER.info("### LIST COMPONENTS ###")
        qac_commands.list_components(config)

    if config.helper_suppress_c_header:
        LOGGER.info("### SUPPRESS C HEADER ###")
        suppress_c_header(config)

    if config.helper_suppress_file_list_a:
        LOGGER.info("### SUPPRESS FILE IN STATIC LIST FOR ANALYSIS###")
        file_list_path_a = config.helper_suppress_file_list_a
        LOGGER.info(file_list_path_a)
        suppress_file_in_static_list_a(config, file_list_path_a)
    return return_value


def optimize_helix_project(config):
    """
    Starting with QAC2019.1 an "optimize" flag was introduced to remove
    duplicates in the project.xml. This increases the performance in
    projects with a lot of files in it. Currently we pass this flag for json
    and buildlogs directly, but for monitor builds we need this workaround.
    """
    if QacVersion(config.cli_version_string).is_helix():
        LOGGER.info("### OPTIMIZE HELIX PROJECT ###")
        optimization_workaround_path = path.join(config.qac_project_path,
                                                 "custom_config",
                                                 "helix_optimization.txt")
        with open_t(optimization_workaround_path,
                    mode="w") as optimization_workaround_file:
            # \n is placed to indicate EOL (End of Line)
            optimization_workaround_file.write(
                "helix_optimization_workaround_file.cpp\n")
        _ = qac_commands.delete_file_to_optimize_project(
            config, optimization_workaround_path)
        LOGGER.info(
            "### OPTIMIZE done, non-zero exit status 2 is okay here ###")


def upload_to_qa_verify(config):
    LOGGER.info("### UPLOAD TO QAVERIFY ###")
    [output, return_value] = qac_commands.upload_qaf_project(config)
    save_output(config.qac_project_path,
                "qavupload_output_{}.log".format(get_log_timestamp()), output)

    if return_value != 0:
        LOGGER.error("Dashboard \"qavupload\" failed with return code %s",
                     return_value)


def update_baseline(config):
    baseline_path = config.local_baseline_path

    if baseline_path:
        norm_baseline_path = path.normpath(baseline_path)
        local_baseline_path = config.local_baseline_cache_dir_path
        final_baseline_path = (
            copy_file_to_local_target_if_source_in_shared_folder(
                norm_baseline_path, local_baseline_path, 'files.sup'))
        qac_commands.setup_baseline(config, final_baseline_path)

        return final_baseline_path

    return None


def set_baseline(config):
    LOGGER.info('Final baseline path = %s', config.final_baseline_path)


def set_sync_settings(config):
    """Executes the sync settings command"""
    return_values = []
    if config.qac_sync_settings_include_path:

        for option in config.qac_sync_settings_include_path:
            return_value = qac_commands.apply_sync_settings(
                config, "INCLUDE_PATH", option)
            return_values.append(return_value)
    return return_values


def state(config):
    _create_project_state(config, metrics=True)
    return export_reports(config, metrics=True, summary_details=True)


def state_no_metrics(config):
    _create_project_state(config, metrics=False)
    return export_reports(config, metrics=False, summary_details=True)


def qac_create(config):
    # this step verifies if we have a working build to fail fast,
    # otherwise we could call it before sync
    build_project_when_json_or_build_log(config)
    create_new_project(config)
    set_baseline(config)
    sync_project(config)
    set_sync_settings(config)
    # Feature to remove files (compilation units) from a
    # qac project (after sync, monitor etc) that should not be analyzed,
    # maybe because they cause a fatal error that has no other workaround
    if config.helper_remove_file_list:
        chdir(config.project_root)
        if path.exists(config.helper_remove_file_list):
            LOGGER.info("Removing Files from project")
            [_output,
             _return_value] = qac_commands.remove_files_from_project(config)
        else:
            LOGGER.warning("Option helper_remove_file_list set \
                but file does not exist")


def qac_analyze(config):
    analyze_project(config)
    if config.helper_create_baseline:
        qac_commands.create_baseline(config)
    if config.use_vscode_integration:
        qac_commands.vscode_output(config)


def qac_report(config):
    check_if_project_exists(config.qac_project_path)
    report(config, 'RCR')


def qac_qavupload(config):
    def check_config_or_exit_if_none(name: str):
        if not getattr(config, name):
            LOGGER.error("Configuration parameter %s is missing", name)
            log_and_exit(RC_INVALID_CMD_PARAMETERS)

    qav_config = (item for item in TARGET_CONFIG_LEVEL if item[0:4] == 'qav_')
    for config_name in qav_config:
        check_config_or_exit_if_none(config_name)

    check_if_project_exists(config.qac_project_path)
    upload_to_qa_verify(config)


def qac_gui(config):
    check_if_project_exists(config.qac_project_path)
    qac_commands.launch_gui(config)


def qac_s101gen(config):
    check_if_project_exists(config.qac_project_path)
    qac_commands.s101_gen(config)


def qac_state(config):
    check_if_project_exists(config.qac_project_path)
    state(config)


def qac_state_no_metrics(config):
    check_if_project_exists(config.qac_project_path)
    state_no_metrics(config)


def qac_qaview(config):
    check_if_project_exists(config.qac_project_path)
    export_qacli_view(config)
    if config.use_sonarqube:
        export_qa_message(config)
        report(config, 'MDR')


def qac_export_state(config):
    check_if_project_exists(config.qac_project_path)
    export_reports(config, metrics=True, summary_details=True)
