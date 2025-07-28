# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	state_exporter.py
# Author(s): 	Silva André (CC-AD/ESW4)
# ----------------------------------------------------------------------------
"""Exports state information to csv and html"""

import json

from os import path
from zipfile import ZipFile
from datetime import datetime

from qac.severity import count_number_of_issues
from qac.file_transfer import sha256_digest
from qac.exporters.html_exporter import create_html_from_list_of_lists, \
    LICENSE_WARNING
from qac.project_state import DEPRECATED_CSV_HEADER_WITH_FILENAME, \
    CSV_HEADER
from common.logger import LOGGER
from common.config.config_parser_utils import open_t
from common.export.csv_exporter import CsvExporter
from common.export.xlsx_exporter import XlsxExporter
from common.return_codes import log_and_exit, RC_CONFIG_PARSING_ERROR


def _create_exporter(config, basename, default_sheet):
    def xlsx_exporter_func():
        return XlsxExporter(
            _get_final_export_path(
                config, '{}-{}.xlsx'.format(basename, default_sheet)))

    def csv_exporter_func():
        return CsvExporter(_get_final_export_path(config, basename))

    export_format_to_exporter = {
        'xlsx': xlsx_exporter_func,
        'csv': csv_exporter_func
    }

    return export_format_to_exporter[config.export_format]()


def _get_final_export_path(config, filename):
    return path.join(config.qac_project_path, filename)


def _create_html_file_from_list_of_lists(
        config,
        git_commit,
        title_basename,
        html_filepath,
        list_of_lists,
        report_description: str = LICENSE_WARNING):
    title = '{} for {}'.format(title_basename,
                               path.basename(config.project_root))
    with open_t(html_filepath, mode='w+', newline='') as html_file:
        cct_files = ','.join(
            [path.basename(cct) for cct in config.compiler_list])
        rcf_file = path.basename(config.rcf_file)
        html_file.write(
            create_html_from_list_of_lists(title, config.project_root,
                                           git_commit,
                                           config.cli_version_string, rcf_file,
                                           cct_files, list_of_lists,
                                           report_description))
        LOGGER.info('State html summary written to %s', html_filepath)


def _get_open_closed_issues_from_all(values):
    open_issue_level_dict = count_number_of_issues(values)
    return [[key, value] for key, value in open_issue_level_dict.items()]


def export_view_summary(config, csv_values):
    """Converts a qacli view report to a summary of \
    open and total severities"""
    exporter = _create_exporter(config, 'qacli-view', 'summary')
    summary_sheet = exporter.create_sheet('summary')
    summary_sheet.append_rows(_get_open_closed_issues_from_all(csv_values))
    return exporter.save()


def export_view_html_summary(config, csv_values):
    open_closed_issues = _get_open_closed_issues_from_all(csv_values)
    check_qaview_html_filepath = path.join(config.qac_project_path,
                                           'qacli-view-summary.html')

    with open_t(check_qaview_html_filepath, mode='w+',
                newline='') as check_qaview_html_file:
        cct_files = ','.join(
            [path.basename(cct) for cct in config.compiler_list])
        rcf_file = path.basename(config.rcf_file)
        check_qaview_html_file.write(
            create_html_from_list_of_lists("qacli-view-summary",
                                           config.project_root,
                                           config.project_git_commit,
                                           config.cli_version_string,
                                           rcf_file,
                                           cct_files,
                                           open_closed_issues,
                                           report_description=""))
        LOGGER.info('Writing qacli-view-summary html file to %s',
                    check_qaview_html_filepath)


def _convert_state_to_severity_summary(config, git_commit, state_analysis,
                                       summary_details: bool):
    def _get_row_csv_values(files_with_summary, total_sums):
        filepath, file_state = files_with_summary
        row = [
            filepath,
            file_state.get('analysis_error_count'),
            file_state.get('analysis_exit_status'),
            file_state.get('severities_total')
        ]
        # Fills in the analysis_log parts of the file if present
        if file_state.get('analysis_log'):
            analysis_log = file_state.get('analysis_log')
            row.append(','.join([
                '{}:{}'.format(analysis['module'], analysis['analysis_code'])
                for analysis in analysis_log
            ]))
            module_errors = len([
                analysis for analysis in analysis_log
                if analysis['analysis_code'] != '0'
            ])
            row.append(module_errors)
            # Module errors sum
            total_sums[5] += module_errors
        else:
            row.extend(['-', 0])
        row.extend(
            [file_state['severities'][(str(id))] for id in range(0, 10)])
        indices_to_sum = [1, 3]
        indices_to_sum.extend(list(range(6, 16)))
        for i in indices_to_sum:
            total_sums[i] = total_sums[i] + int(row[i])

        return row

    headers = [
        'filename', 'analysis_error_count', 'analysis_exit_status',
        'severities_total', 'module_outputs', 'module_error_count'
    ]
    headers.extend(['severity{}'.format(id) for id in range(0, 10)])
    files_with_summary = [(filepath, file_state['summary'])
                          for filepath, file_state in state_analysis.items()
                          if file_state.get('summary')]

    exporter = _create_exporter(config, 'report', 'summary')
    summary_sheet = exporter.create_sheet('summary')
    csv_values = [headers]
    total_sums = ['Total', 0, '-', 0, '-', 0]
    total_sums.extend([0 for i in range(0, 10)])
    csv_values.extend([
        row for row in map(lambda x: _get_row_csv_values(x, total_sums),
                           files_with_summary) if row
    ])
    # Printing details will require a QAC License and therefore
    # should be avoided in some specific use cases
    report_description = ""
    if summary_details:
        csv_values.insert(1, total_sums)
        report_description = LICENSE_WARNING
    else:
        csv_values = [headers, total_sums]
    summary_sheet.append_rows(csv_values)
    summary_sheet.enable_filters()
    exporter.save()

    if config.generate_html:
        _create_html_file_from_list_of_lists(
            config, git_commit, 'Static Code Analysis Summary Report',
            path.join(config.qac_project_path, 'report-summary.html'),
            csv_values, report_description)


def _convert_state_to_file_metrics(config, git_commit, state_analysis):
    def _get_row_csv_values(file_with_submetrics):
        filepath, submetrics = file_with_submetrics

        def _convert_submetric_to_rows(entity_type, entity_name, entity_line,
                                       metrics):
            if not metrics or not entity_type:
                return None

            rows = []
            rows.extend([[
                filepath, entity_name, entity_line, entity_type, metric_name,
                metric_value
            ] for metric_name, metric_value in metrics.items()])

            return rows

        rows = []
        subrows = map(
            lambda x: _convert_submetric_to_rows(x.get('type'), x.get(
                'name'), x.get('line'), x.get('metrics')), submetrics)
        for subrow in subrows:
            if subrow:
                rows.extend(subrow)

        return rows

    headers = [
        'path', 'entity_name', 'entity_line', 'entity_type', 'metric_name',
        'metric_value'
    ]
    files_with_submetrics = [
        (filepath, file_state['submetrics'])
        for filepath, file_state in state_analysis.items()
        if file_state.get('submetrics')
    ]

    exporter = _create_exporter(config, 'report', 'metrics')
    metrics_sheet = exporter.create_sheet('metrics')
    csv_values = [headers]
    for row in map(_get_row_csv_values, files_with_submetrics):
        if row:
            csv_values.extend(row)
    metrics_sheet.append_rows(csv_values)
    metrics_sheet.enable_filters()
    exporter.save()

    if config.generate_html:
        _create_html_file_from_list_of_lists(
            config, git_commit, 'Code Metrics Report',
            path.join(config.qac_project_path, 'report-metrics.html'),
            csv_values)


def filter_csv_values_for_serverity_8_and_9(csv_values):
    def _get_row_open_severity_8and9_csv_values(row):
        suppression_type_bitmask_value = row[6]
        severity_value = row[5]
        if suppression_type_bitmask_value == '0' and (severity_value in ('8',
                                                                         '9')):
            return row
        return None

    only_8_and_9_csv_values = [DEPRECATED_CSV_HEADER_WITH_FILENAME]
    only_8_and_9_csv_values.extend([
        row
        for row in map(_get_row_open_severity_8and9_csv_values, csv_values[1:])
        if row
    ])

    return only_8_and_9_csv_values


def _convert_state_to_file_analysis(config, git_commit, state_analysis):
    def _get_row_csv_values(file_with_findings):
        filepath, findings = file_with_findings

        def _convert_finding_to_rows(finding):
            if not finding:
                return None

            row = [filepath]
            row.extend([finding.get(col_name) for col_name in CSV_HEADER])
            return row

        return [
            finding for finding in map(_convert_finding_to_rows, findings)
            if finding
        ]

    files_with_findings = [(filepath, file_state['findings'])
                           for filepath, file_state in state_analysis.items()
                           if file_state.get('findings')]

    csv_values = [DEPRECATED_CSV_HEADER_WITH_FILENAME]
    for row in map(_get_row_csv_values, files_with_findings):
        csv_values.extend(row)

    export_analysis_report(config, git_commit, csv_values)
    export_view_summary(config, csv_values)

    only_8_and_9_csv_values = filter_csv_values_for_serverity_8_and_9(
        csv_values)
    export_html_analysis_report(config, git_commit, only_8_and_9_csv_values)


def export_analysis_report(config, git_commit, csv_values):
    """Creates analysis files for qacli-view"""
    exporter = _create_exporter(config, 'qacli', 'view')
    baseline_sha = "" if not path.exists(
        config.local_baseline_cache_filepath) else sha256_digest(
            config.local_baseline_cache_filepath)

    # Info sheet
    info_sheet = exporter.create_sheet('info')
    info_sheet.append_rows(
        [['License', LICENSE_WARNING],
         ['Date', datetime.now().strftime('%d/%m/%Y %H:%M:%S')],
         ['Git Commit', git_commit],
         ['QAC version', config.cli_version_string],
         ['Project root', config.project_root],
         ['RCF', path.basename(config.rcf_file)],
         [
             'CCT',
             ','.join([path.basename(cct) for cct in config.compiler_list])
         ], ["Cache Baseline path", config.local_baseline_cache_dir_path],
         ["Local Baseline path", config.local_baseline_path],
         ["Local Baseline sha", baseline_sha]])

    # Summary sheet
    summary_sheet = exporter.create_sheet('summary')
    summary_sheet.append_rows(_get_open_closed_issues_from_all(csv_values))

    # View sheet
    view_sheet = exporter.create_sheet('view')
    view_sheet.append_rows(csv_values)
    view_sheet.enable_filters()

    return exporter.save()


def export_html_analysis_report(config, git_commit, csv_values):
    """Creates HTML for qacli-view"""
    if config.generate_html:
        _create_html_file_from_list_of_lists(
            config, git_commit,
            '- Open Severity 8 and 9 issues from qacli-view',
            path.join(config.qac_project_path,
                      'open-8-and-9-qacli-view.html'), csv_values)


def export_reports(config, metrics: bool, summary_details: bool = True):
    """Export State information to CSV and HTML"""
    LOGGER.info('Reading state file with path %s', config.state_filepath)
    with ZipFile(config.state_filepath) as state_zip_file:
        with state_zip_file.open('state.json') as state_file:
            state = json.loads(state_file.read())
            state_analysis = state.get('analysis')

            if not state_analysis:
                LOGGER.error('No analysis in state file found. Exiting')
                log_and_exit(RC_CONFIG_PARSING_ERROR)

            git_commit = state.get('git_commit')
            _convert_state_to_severity_summary(config, git_commit,
                                               state_analysis, summary_details)
            # TODO(slv2abt): Summarize metrics into a nicer base format.
            if metrics:
                _convert_state_to_file_metrics(config, git_commit,
                                               state_analysis)
            _convert_state_to_file_analysis(config, git_commit, state_analysis)
