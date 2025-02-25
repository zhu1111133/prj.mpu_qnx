# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: steps_utils.py
# ----------------------------------------------------------------------------

import pandas as pd
from os import path as os_path, getcwd
from sys import executable as python_executable
from glob import glob
from swq.common.file.file_utils import safe_load_xml
from hamcrest import assert_that, equal_to, greater_than
from xml.dom.minidom import parse
from swq.common.logger import LOGGER
from test.integration.utils import common_utils
from swq.qac.state.report.constants import SUMMARY_REPORT_COLUMNS
from test.integration.constants import BEHAVE_FOLDER_NAME
from test.integration.constants import BEHAVE_FOLDER_NAME
from test.integration.run_behave_tests import SWQ_MODULE_PATH


def verify_reports(context, config_key):
    qac_project_path = os_path.join(
        context.test_root, BEHAVE_FOLDER_NAME, 'bin',
        context.configs[config_key][config_key]['QAC_PROJECT_PATH'])

    _check_reports_are_created(qac_project_path)
    _check_report_summary_warnings_amount(qac_project_path)
    _check_qacli_view_summary_report_warnings_amount(qac_project_path)


def modify_config(context, old_config, new_config, config_key, cr_qacpp=None):
    """ Writes the new qac json file """
    qacpp_version = ''
    cr_version = ''
    if cr_qacpp:
        cr_version = cr_qacpp[0]
        qacpp_version = cr_qacpp[1]

    project_root = os_path.join(context.project_root)

    _, _, synctype, qac_version = config_key.split('_')
    synctype = synctype.replace('-', '_')
    qac_version_min = qac_version.replace('helix', '', 1).strip()

    mapping = {
        "qac_version": qac_version,
        "qac_version_min": qac_version_min,
        "cr_version": cr_version,
        "qacpp_version": qacpp_version,
        "project_root": project_root,
        "test_root": context.test_root,
        "synctype": synctype,
        "config_key": config_key
    }

    common_utils.replace_pattern(old_config, new_config, mapping)
    return new_config


def read_parameter_table(context, config_key):
    """ Reads the parameter table given in a feature """
    LOGGER.info('For config key %s read in parameter table: %s', config_key,
                context.configs[config_key])
    json_file_id = config_key
    target_name = config_key
    target_options = context.configs[json_file_id][target_name]
    target_options = common_utils.map_target_options(context, target_options)
    common_utils.save_json_config(context, config_key,
                                  context.configs[config_key])
    modify_config(context, context.configs[config_key],
                  context.configs[config_key], config_key)


def file_contains_setting(project_xml_path, file):
    """ Checks whether prqaproject.xml contains a synced file """
    pattern = f'<file target="C++" name="{file}"'

    if os_path.exists(project_xml_path):
        with open(project_xml_path) as project_xml_file:
            contents = project_xml_file.read()
            if pattern in contents:
                return True
    else:
        print('prqaproject.xml NOT found', project_xml_path)
    return False


def xml_contains_setting_in_attribute(project_xml_path, xml_tag,
                                      attribute_name):
    """ Checks whether prqaproject.xml contains a given attribute """
    if os_path.exists(project_xml_path):
        xml_dom = parse(project_xml_path)
        matched_tags = xml_dom.getElementsByTagName(xml_tag)
        return [tag.attributes[attribute_name].value for tag in matched_tags]

    print('prqaproject.xml NOT found', project_xml_path)
    return []


def get_number_of_synced_files(path_prqaproject_xml):
    """ Counts the number of synced files in prqaproject.xml """
    if path_prqaproject_xml.endswith('prqaproject.xml'):
        xml_tag = 'file'
        if not os_path.exists(path_prqaproject_xml):
            print('prqaproject.xml NOT found', path_prqaproject_xml)
            return 0
        xml_dom = parse(path_prqaproject_xml)
        matched_tags = xml_dom.getElementsByTagName(xml_tag)
        return len(matched_tags)
    return 0


def _log_combinations(message, context, info=False):
    if info:
        LOGGER.info(f'{message} %s', context.config_combinations)
        comb_path = os_path.join(getcwd(), 'combinations.csv')
        context.config_combinations.to_csv(comb_path, index=False)


def _add_qac_version(row, context):
    _combination = {
        'synctype': '',
        "qac_version": row['qac_version'],
        'cr_version': row['coding_rules_version'],
        'qacpp_version': row['component_version'],
        'rcf_file': row['rcf_file'],
        'cct': '',
        'compiler': ''
    }
    context.config_combinations = context.config_combinations.append(
        _combination, ignore_index=True)
    _log_combinations('_add_qac_version', context)


def _add_synctype(df_comb_templates, row, context):
    def _add_synctype_combination(combination_row, feature_row):
        if combination_row["synctype"] == '':
            combination_row["synctype"] = feature_row["synctype"]
        return combination_row

    df_comb_new = df_comb_templates.copy()
    df_comb_new.apply(lambda x: _add_synctype_combination(x, row), axis=1)
    # LOGGER.info('df_comb_new %s', df_comb_new)
    context.config_combinations = pd.concat(
        [context.config_combinations, df_comb_new])
    _log_combinations('_add_synctype', context)


def _create_config(context, row):
    cr_qacpp = [row.cr_version, row.qacpp_version]
    config_key = f'qac_{row.compiler}_{row.synctype}_{row.qac_version}'
    config_key = config_key.lower()
    old_config = context.base_config
    new_config = context.configs[config_key] = {}

    context.configs[config_key] = modify_config(context, old_config,
                                                new_config, config_key,
                                                cr_qacpp)

    context.configs[config_key]['COMPILER_LIST'] = row.cct
    context.configs[config_key]['RCF_FILE'] = row.rcf_file
    context.configs[config_key]['SYNC_TYPE'] = row.synctype.replace('-', '_')
    LOGGER.info('Config created for %s', config_key)
    common_utils.save_json_config(context, config_key,
                                  context.configs[config_key])


def _get_compilers(context):
    df_compilers = pd.DataFrame(columns=['qac_version', 'cct', 'compiler'])
    for row in context.table.rows:
        _combination = {
            "qac_version":
            row['qac_version'],
            "cct":
            common_utils._get_value_field_as_single_value_or_list(row['cct']),
            "compiler":
            row['compiler']
        }
        df_compilers = df_compilers.append(_combination, ignore_index=True)
    return df_compilers


def _merge_compilers(context, df_compilers):
    context.config_combinations = pd.merge(context.config_combinations,
                                           df_compilers,
                                           how='outer',
                                           on='qac_version')
    cols_drop = ['cct_x', 'compiler_x']
    context.config_combinations.drop(columns=cols_drop, inplace=True)

    cols_rename = {"cct_y": "cct", "compiler_y": "compiler"}
    context.config_combinations.rename(columns=cols_rename, inplace=True)


def _check_reports_are_created(qac_project_path):
    qacli_view_report_mantaissa = os_path.join(
        qac_project_path, 'sca_tools',
        'export', 'qacli-view')
    metrics_report_mantissa = os_path.join(
        qac_project_path, 'sca_tools',
        'export', 'metrics')
    summary_report_mantissa = os_path.join(
        qac_project_path, 'sca_tools',
        'export', 'report-summary')
    diagnostics_basedir = os_path.join(
        qac_project_path, 'sca_tools',
        'export', 'diagnostics_output')

    reports = [
        summary_report_mantissa + '.csv',
        summary_report_mantissa + '.html',
        summary_report_mantissa + '.xlsx',

        metrics_report_mantissa + '.csv',
        metrics_report_mantissa + '.html',
        metrics_report_mantissa + '.xlsx',

        qacli_view_report_mantaissa + '.xlsx',
        qacli_view_report_mantaissa + '-info.csv',
        qacli_view_report_mantaissa + '-info.html',
        qacli_view_report_mantaissa + '-summary.csv',
        qacli_view_report_mantaissa + '-summary.html',
        qacli_view_report_mantaissa + '-analysis.csv',
        qacli_view_report_mantaissa + '-analysis.html',
    ]

    list_of_annsrc_html_reports = glob(
        os_path.normpath('{}/**/*-annsrc.html'.format(diagnostics_basedir)),
        recursive=True)
    assert_that(len(list_of_annsrc_html_reports),
                greater_than(0), 'No ANNSRC HTML reports found')

    for report in reports:
        assert_that(
            os_path.exists(report), equal_to(True),
            os_path.basename(report) + ' was not created')


def _get_expected_total_warnings_from_qac_severity_summary(qac_project_path):
    summary_xml_filepath = os_path.join(
        qac_project_path,
        os_path.normpath('prqa/configs/Initial/reports'),
        'severity_summary.xml')
    xml_tree = safe_load_xml(summary_xml_filepath)
    xml_root = xml_tree.getroot()

    expected_total_warnings = int(
        xml_root.find("./Summary/SeverityTotal").text)

    return expected_total_warnings


def _get_expected_total_warnings_from_qac_results_data(qac_project_path):
    summary_xml_filepath = os_path.join(
        qac_project_path,
        os_path.normpath('prqa/configs/Initial/reports'),
        'results_data.xml')
    xml_tree = safe_load_xml(summary_xml_filepath)
    xml_root = xml_tree.getroot()

    expected_total_warnings = int(
        xml_root.find('./dataroot/tree')[0].attrib['active'])

    return expected_total_warnings


def _get_actual_total_warings_from_sca_qacli_summary_csv(qac_project_path):
    qacli_view_summary_csv_filepath = os_path.join(
        qac_project_path, 'sca_tools',
        'export', 'qacli-view-summary.csv')

    warnings_column_name = SUMMARY_REPORT_COLUMNS[0]

    qacli_view_summary_csv = pd.read_csv(qacli_view_summary_csv_filepath)
    actual_total_warnings = qacli_view_summary_csv.loc[
        qacli_view_summary_csv[warnings_column_name] ==
        'project_active_warnings'].values[0][1]

    return actual_total_warnings


def _get_actual_total_warings_from_sca_report_summary_csv(qac_project_path):
    report_summary_csv_filepath = os_path.join(
        qac_project_path, 'sca_tools',
        'export', 'report-summary.csv')

    qacli_view_summary_csv = pd.read_csv(report_summary_csv_filepath)
    actual_total_warnings = int(qacli_view_summary_csv.loc[
        qacli_view_summary_csv['filename'] == 'Total'].values[0][1])

    return actual_total_warnings


def _check_report_summary_warnings_amount(qac_project_path):
    expected_total_warnings = \
        _get_expected_total_warnings_from_qac_results_data(qac_project_path)
    actual_total_warnings = \
        _get_actual_total_warings_from_sca_report_summary_csv(qac_project_path)

    assert_that(
        actual_total_warnings,
        equal_to(expected_total_warnings),
        'number of total warnings in report-summary report is not as expected')


def _check_qacli_view_summary_report_warnings_amount(qac_project_path):
    expected_total_warnings = \
        _get_expected_total_warnings_from_qac_severity_summary(
            qac_project_path)
    actual_total_warnings = \
        _get_actual_total_warings_from_sca_qacli_summary_csv(qac_project_path)

    assert_that(
        actual_total_warnings,
        equal_to(expected_total_warnings),
        'number of total warnings in '
        'qacli-view-summary report is not as expected')


def get_command(context, config_key, session, options=None):
    json_filepath = os_path.join(context.json_path, f'{config_key}.json')
    project_root = os_path.join(context.project_root)
    qac_bin_path = \
        common_utils.get_paramter_from_environment_or_config(
            context, config_key, 'QAC_BIN_PATH')
    nox_file_path = os_path.join(project_root, 'noxfile.py')

    command = [
        python_executable, '-m', 'nox', '-f', nox_file_path, '-s', session,
        '--', '--qac_json', json_filepath, '--qac_bin_path', qac_bin_path,
        '--project_root', project_root, '--variant', config_key, '--sca_tools',
        os_path.join(SWQ_MODULE_PATH.absolute(), 'sca_tools.py')
    ]

    common_utils.extend_command_with_options(command, options)

    return command
