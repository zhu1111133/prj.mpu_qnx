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

from os import path as os_path, environ as os_environ
from csv import DictReader
from json import loads as json_loads

from sys import executable as python_executable
from hamcrest import assert_that, equal_to
import pandas as pd
from test.integration.utils import common_utils
from test.integration.constants import BEHAVE_FOLDER_NAME
from test.integration.run_behave_tests import SWQ_MODULE_PATH
from swq.common.logger import LOGGER


def verify_reports(context, config_key):
    coverity_project_path = os_path.join(
        context.test_root, BEHAVE_FOLDER_NAME, 'bin',
        context.configs[config_key][config_key]['COVERITY_PROJECT_PATH'])

    _check_reports_are_created(coverity_project_path)
    _check_number_of_warnings(coverity_project_path)


def verify_preview_reports(context, config_key):
    coverity_project_path = os_path.join(
        context.test_root, BEHAVE_FOLDER_NAME, 'bin',
        context.configs[config_key][config_key]['COVERITY_PROJECT_PATH'])

    _check_preview_reports_are_created(coverity_project_path)
    _check_cid_column_is_present_in_reports(coverity_project_path)
    _compare_preview_report_with_commit_deffects(coverity_project_path)


def verify_web_api_export_report(context, config_key):
    coverity_project_path = os_path.join(
        context.test_root, BEHAVE_FOLDER_NAME, 'bin',
        context.configs[config_key][config_key]['COVERITY_PROJECT_PATH'])
    view_name = \
        common_utils.get_paramter_from_environment_or_config(
            context, config_key, 'WEBAPI_VIEW_NAME')

    _check_web_api_reports_are_created(coverity_project_path, view_name)
    _check_number_of_warnings_in_webapi(coverity_project_path, view_name)


def _check_web_api_reports_are_created(coverity_project_path, view_name):
    report_mantissa = os_path.join(
        coverity_project_path, 'sca_tools',
        'export', 'viewContentsV1', 'viewContentsV1_' + view_name)

    reports = [
        report_mantissa + '.json',
        report_mantissa + '.xlsx',
        report_mantissa + f'-{view_name}.csv'
    ]

    for report in reports:
        assert_that(
            os_path.exists(report), equal_to(True),
            os_path.basename(report) + ' was not created')


def _check_number_of_warnings_in_webapi(coverity_project_path, view_name):
    webapi_report_filepath = os_path.join(
        coverity_project_path, 'sca_tools',
        'export', 'viewContentsV1',
        f'viewContentsV1_{view_name}-{view_name}.csv')
    json_report_filepath = os_path.join(coverity_project_path, 'sca_tools',
                                        'export', 'cov-format-errors',
                                        'json-output.json')

    number_of_issues_from_webapi_report = \
        get_amount_of_issues_from_csv_report(webapi_report_filepath)
    number_of_issues_from_coverity_json_report = \
        get_amount_of_issues_from_json_report(json_report_filepath)

    assert_that(
        number_of_issues_from_webapi_report,
        equal_to(number_of_issues_from_coverity_json_report),
        f'Number of warnings in {webapi_report_filepath}'
        f' is not as in {json_report_filepath}')


def _check_preview_reports_are_created(coverity_project_path):
    json_preview_report = os_path.join(
        coverity_project_path, 'sca_tools',
        'export', 'cov_commit_defects', 'preview-report.json')
    preview_report_mantissa = os_path.join(
        coverity_project_path, 'sca_tools',
        'export', 'cov_commit_defects', 'preview-report')
    preview_report_filtered_mantissa = os_path.join(
        coverity_project_path, 'sca_tools',
        'export', 'cov_commit_defects', 'preview-report-filtered')

    reports = [
        json_preview_report,
        preview_report_mantissa + '.xlsx',
        preview_report_mantissa + '-export.csv',
        preview_report_filtered_mantissa + '.xlsx',
        preview_report_filtered_mantissa + '-export.csv'
    ]

    for report in reports:
        assert_that(
            os_path.exists(report), equal_to(True),
            os_path.basename(report) + ' was not created')


def _check_cid_column_is_present_in_reports(coverity_project_path):
    preview_report_mantissa = os_path.join(
        coverity_project_path, 'sca_tools',
        'export', 'cov_commit_defects', 'preview-report')
    preview_report_filtered_mantissa = os_path.join(
        coverity_project_path, 'sca_tools',
        'export', 'cov_commit_defects', 'preview-report-filtered')

    reports = [
        preview_report_mantissa + '.xlsx',
        preview_report_mantissa + '-export.csv',
        preview_report_filtered_mantissa + '.xlsx',
        preview_report_filtered_mantissa + '-export.csv'
    ]

    for report in reports:
        dataframe = pd.DataFrame()
        if 'csv' in report:
            dataframe = pd.read_csv(report)
        if 'xlsx' in report:
            dataframe = pd.read_excel(report)

        assert_that(
            'cid' in dataframe.columns, equal_to(True),
            f'expected `cid` column to present in {report} report')


def _compare_preview_report_with_commit_deffects(coverity_project_path):
    preview_report = os_path.join(
        coverity_project_path, 'sca_tools',
        'export', 'cov_commit_defects', 'preview-report.xlsx')
    json_output_report = os_path.join(
        coverity_project_path, 'sca_tools',
        'export', 'cov-format-errors', 'json-output.xlsx')

    json_output_dataframe = pd.read_excel(json_output_report)
    preview_report_dataframe = pd.read_excel(preview_report)

    assert_that(
        set(json_output_dataframe["mergeKey"]) -
        set(preview_report_dataframe["mergeKey"]),
        equal_to(set()),
        'Merge keys are not the same'
    )


def _check_reports_are_created(coverity_project_path):
    json_output_report_mantissa = os_path.join(
        coverity_project_path, 'sca_tools',
        'export', 'cov-format-errors', 'json-output')
    json_output_export_mantissa = os_path.join(
        coverity_project_path, 'sca_tools',
        'export', 'cov-format-errors', 'json-output-export')
    json_output_filtered_report_mantissa = os_path.join(
        coverity_project_path, 'sca_tools',
        'export', 'cov-format-errors', 'json-output-filtered')
    html_native_report = os_path.join(
        coverity_project_path, 'sca_tools',
        'export', 'cov-format-errors', 'html',
        'index.html')

    reports = [
        json_output_report_mantissa + '.json',
        json_output_report_mantissa + '.xlsx',
        json_output_export_mantissa + '.csv',
        json_output_filtered_report_mantissa + '.xlsx',
        json_output_filtered_report_mantissa + '-export.csv',
        html_native_report
    ]

    for report in reports:
        assert_that(
            os_path.exists(report), equal_to(True),
            os_path.basename(report) + ' was not created')


def _check_number_of_warnings(coverity_project_path):
    csv_filename = 'json-output-export.csv'
    csv_report_filepath = os_path.join(coverity_project_path, 'sca_tools',
                                       'export', 'cov-format-errors',
                                        csv_filename)

    json_filename = 'json-output.json'
    json_report_filepath = os_path.join(coverity_project_path, 'sca_tools',
                                        'export', 'cov-format-errors',
                                        json_filename)

    amount_of_issues_from_csv_report = \
        get_amount_of_issues_from_csv_report(csv_report_filepath)
    amount_of_issues_from_json_report = \
        get_amount_of_issues_from_json_report(json_report_filepath)

    assert_that(
        amount_of_issues_from_csv_report,
        equal_to(amount_of_issues_from_json_report),
        f'Number of warnings in {csv_filename} not as in {json_filename}')


def modify_coverity_config(context, old_config, new_config, config_key):
    """ Writes the new coverity json file """
    coverity_version_min = context.coverity_version.replace('coverity', '',
                                                            1).strip()

    mapping = {
        "coverity_version": context.coverity_version,
        "coverity_version_min": coverity_version_min,
        "project_root": context.project_root,
        "config_key": config_key,
        "test_root": context.test_root
    }

    common_utils.replace_pattern(old_config, new_config, mapping)

    return new_config


def read_parameter_table(context, config_key):
    """ Reads the parameter table given in a feature """
    LOGGER.debug(' read_parameter_table: %s', context.configs)
    target_options = context.configs[config_key][config_key]
    common_utils.map_target_options(context, target_options)
    common_utils.save_json_config(context, config_key,
                                  context.configs[config_key])
    modify_coverity_config(context, context.configs[config_key],
                           context.configs[config_key], config_key)


def get_command(context, config_key, session, options=None):
    json_filepath = os_path.join(context.json_path, f'{config_key}.json')
    project_root = os_path.join(context.project_root)
    coverity_bin_path = \
        common_utils.get_paramter_from_environment_or_config(
            context, config_key, 'COVERITY_BIN_PATH')
    nox_file_path = os_path.join(project_root, 'noxfile.py')
    command = [
        python_executable, '-m', 'nox', '-f', nox_file_path, '-s', session,
        '--', '--coverity_json', json_filepath, '--coverity_bin_path',
        coverity_bin_path, '--project_root', project_root, '--variant',
        config_key, '--sca_tools',
        os_path.join(SWQ_MODULE_PATH.absolute(), 'sca_tools.py')
    ]

    common_utils.extend_command_with_options(command, options)

    return command


def get_amount_of_issues_from_csv_report(csv_filepath):
    with open(csv_filepath, newline='') as csv_file:
        csv_rows = DictReader(csv_file)
        return len(list(csv_rows))


def get_amount_of_issues_from_json_report(json_filepath):
    amount_of_issues = 0

    with open(json_filepath, 'r') as json_file:
        json_data = json_loads(json_file.read())
        for json_block in json_data['issues']:
            amount_of_issues += json_block['occurrenceNumberInMK'] == 1

    return amount_of_issues
