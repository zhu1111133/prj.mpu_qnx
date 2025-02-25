# ============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: diff_reports.py
# ----------------------------------------------------------------------------
""" Script to find new compiler/linker warnings in comparison with the baseline
"""

# pylint: disable=R0801
import json
import os
import traceback

from jinja2 import Environment, FileSystemLoader
from swq.common.logger import LOGGER
from swq.common.return_codes import RC_NEW_WARNINGS_FOUND, log_and_exit

from swq.compiler.diff_reports.clwarnings import CLWarnings
from swq.compiler.diff_reports.git_utils import get_git_renames
from swq.compiler.diff_reports.diff_reports_utils import \
    get_baseline_commit_id, get_changed_files, get_warnings, \
    read_thresholds_file, write_json_file


class CompilerWarningsDiffReports:    # pylint: disable=R0902
    """ Class to diff compiler warnings reports
    """
    def __init__(self, config) -> None:
        self.tool = 'compilerNG'
        self.config = config

    def __call__(self):
        """Main method"""

        exception = ""

        try:
            baseline = get_warnings(self.config.diff_reports_old)
            warnings = get_warnings(self.config.diff_reports_new)

            current_warnings = CLWarnings(warnings)
            baseline_warnings = CLWarnings(baseline)

            if self.config.commit_id:
                baseline_commit_id: str = \
                    get_baseline_commit_id(self.config.commit_id)
                baseline_warnings = \
                    baseline_warnings.apply_renames(
                        get_git_renames(baseline_commit_id)).find_code_shift(
                                baseline_commit_id,
                                self.config.project_root)

            if self.config.diff_reports_for_files:
                changed_files = get_changed_files(
                    self.config.diff_reports_for_files)
                current_warnings = \
                    current_warnings.filter_with_changed_files(changed_files)
                baseline_warnings = \
                    baseline_warnings.filter_with_changed_files(changed_files)

            if self.config.diff_reports_thresholds:
                current_warnings = self._apply_thresholds(current_warnings)

            unsupressed_current_warnings = current_warnings

            if self.config.ignore_types:
                unsupressed_current_warnings = \
                    unsupressed_current_warnings.filter_by_types(
                        self.config.ignore_types)

            diff = unsupressed_current_warnings.filter_by_domain('compiler') \
                - baseline_warnings

            if diff:
                new_warning_count = sum(diff.values())
                new_warning_components = set()
                for warning in diff.keys():
                    new_warning_components.update(warning.teams)
                if 'undefined' in new_warning_components:
                    new_warning_components.remove('undefined')
                if not new_warning_components:
                    new_warning_components = list()

                report_warnings = list()
                for warning, count in diff.items():
                    warning.quantity = count
                    report_warnings.append(warning.__dict__)
                for warning, count in current_warnings.filter_by_domain(
                        'linker').items():
                    warning.quantity = count
                    report_warnings.append(warning.__dict__)

                if self.config.with_warnings:
                    if 'html' in self.config.diff_reports_export_formats:
                        delta_html_report_path = \
                            self.config.diff_report_mantissa + '.html'
                        self._create_html_report(report_warnings,
                                                 delta_html_report_path)
                        LOGGER.info('Diff report is generated: %s',
                                    delta_html_report_path)

                    if 'json' in self.config.diff_reports_export_formats:
                        delta_json_report_path = \
                            self.config.diff_report_mantissa + '.json'
                        write_json_file(delta_json_report_path,
                                        report_warnings,
                                        schema_file=os.path.join(
                                            os.path.dirname(__file__),
                                            'schemas',
                                            'compiler_warnings.json'))
                        LOGGER.info('Diff report is generated: %s',
                                    delta_json_report_path)

        except Exception as exc:    # pylint: disable=W0703
            LOGGER.error(traceback.print_exc())
            exception = exc

        if self.config.with_summary:
            _result = ':no_entry:' if exception else '0 :white_check_mark:'
            if diff:
                _result = f'{new_warning_count} :no_entry:'

            self._write_summary({
                'pr_id':
                self.config.pull_request_id,
                'build_number':
                self.config.build_number,
                'variant':
                self.config.build_variant,
                'tool':
                self.tool,
                'result':
                _result,
                'details':
                '',
                'components':
                list(),
                'comment':
                f':boom: Error: {exception}' if exception else ''
            })

        if diff:
            LOGGER.warning('Found %s new warning(s)', new_warning_count)
            if self.config.fail_if_new:
                log_and_exit(RC_NEW_WARNINGS_FOUND)
        else:
            LOGGER.info('No new warnings were found')

    def _apply_thresholds(self, warnings: CLWarnings) -> CLWarnings:
        LOGGER.info('Checking thresholds')
        warnings_per_component = warnings.get_warnings_per_component()
        thresholds = read_thresholds_file('compiler',
                                          self.config.diff_reports_thresholds)
        LOGGER.debug('Warnings per component: %s', warnings_per_component)
        LOGGER.debug('Configured thresholds: %s', thresholds)
        for component in thresholds:
            # Filter out the warnings with
            # specified threshold if threshold is -1
            if thresholds[component] == -1:
                LOGGER.info('Ignoring all warnings for component %s',
                            component)
                warnings = warnings.filter_by_component(component)
        return warnings

    def _write_summary(self, summary: dict) -> None:
        summary_json_filepath = \
            self.config.diff_report_summary_report_mantissa + '.json'
        write_json_file(summary_json_filepath,
                        summary,
                        schema_file=os.path.join(os.path.dirname(__file__),
                                                 'schemas',
                                                 'summary_table.json'))
        LOGGER.info('Summary report is generated: %s', summary_json_filepath)

    def _create_html_report(self, data: list, output_file) -> None:
        """Create HTML report with Jinja2
        """
        loader = Environment(loader=FileSystemLoader(
            os.path.join(os.path.dirname(__file__), 'templates')))
        template = loader.get_template('compiler_diff_report.html')
        page_body = template.render(
            json_data=json.dumps(data),
            pull_request_id=self.config.pull_request_id,
            variant=self.config.build_variant,
            build_number=self.config.build_number)
        report_file = open(output_file, 'w')
        report_file.write(page_body)


def diff_reports_entrypoint(config):
    """Entrypoint function for diff reports
    functionality"""
    os.makedirs(config.diff_reports_report_dir, exist_ok=True)
    CompilerWarningsDiffReports(config)()
