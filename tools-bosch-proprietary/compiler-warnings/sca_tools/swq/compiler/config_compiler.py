# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: config_compiler.py
# ----------------------------------------------------------------------------
"""Shared compiler command variables"""

from os import path as os_path
from swq.common.config.common_config import CommonConfig, \
    check_if_filepath_exists_and_exit_if_not
from swq.common.config.config_parser_utils \
    import create_list_from_string_or_list
from swq.common.logger import LOGGER
from swq.common.params.parameter_collector import ParameterCollector
from swq.common.return_codes import RC_INVALID_PARAMETER, log_and_exit

DR_DEFAULT_EXPORT_FORMATS = ["json", "html"]
CW_COMPILER_VALUES = ['clang', 'greenhills', 'msvc', 'qcc', 'ti', 'metaware']
CW_EXPORT_FORMATS = ['xlsx', 'csv', 'json']


def create_compiler_config(params, args=None):
    """Parse configuration and creates config object"""
    parameter_collector = ParameterCollector(args, params)

    return CompilerConfig(parameter_collector)


class CompilerConfig(CommonConfig):
    """Class that abstracts the three hierarchical levels of configuration. \
    Read-only access to the variables themselves. \
    This is immutable by design"""
    def __init__(self, parameter_collector: object):
        super().__init__(parameter_collector)
        self.__check_acceptance_of_cw_compiler_value()

    def __check_acceptance_of_cw_compiler_value(self):
        if self.compiler and self.compiler not in CW_COMPILER_VALUES:
            LOGGER.error('%s has invalid value: %s',
                         self.get_parameter_name('COMPILER_WARNINGS_COMPILER'),
                         self.compiler)
            LOGGER.error('Available options are: %s', CW_COMPILER_VALUES)
            log_and_exit(RC_INVALID_PARAMETER)

    @property
    def black_list(self):
        """Gets the property black_list"""
        black_lists = create_list_from_string_or_list(
            self._get_parameter_value('COMPILER_WARNINGS_BLACK_LIST'))
        return black_lists

    @property
    def changed_files(self):
        """Gets the property changed_files"""
        changed_files = create_list_from_string_or_list(
            self._get_parameter_value('COMPILER_WARNINGS_CHANGED_FILES'))

        if changed_files:
            for file in changed_files:
                # TODO: What do if changed file does not exist on FS???
                check_if_filepath_exists_and_exit_if_not(
                    self.get_parameter_name('COMPILER_WARNINGS_CHANGED_FILES'),
                    file)
        return changed_files

    @property
    def codeowners_file(self):
        """Gets the property codeowners_file"""
        filepaths = create_list_from_string_or_list(
            self._get_parameter_value('CODEOWNERS_FILE'))

        return [
            self.get_path_relative_to_project_root(filepath)
            for filepath in filepaths
        ] if filepaths else None

    @property
    def compiler(self):
        """Gets the property compiler"""
        return self._get_parameter_value('COMPILER_WARNINGS_COMPILER')

    @property
    def compiler_log(self):
        """Gets the property compiler_log"""
        compiler_log = self._get_parameter_value(
            'COMPILER_WARNINGS_COMPILER_LOG')
        check_if_filepath_exists_and_exit_if_not(
            self.get_parameter_name('COMPILER_WARNINGS_COMPILER_LOG'),
            compiler_log)
        return compiler_log

    @property
    def export_formats(self):
        """Gets the property export_formats.
        If 'all' is included it will be replaced
        with CW_EXPORT_FORMATS"""
        export_formats = create_list_from_string_or_list(
            self._get_parameter_value('EXPORT_FORMATS', default=['all']))

        if 'all' in export_formats:
            export_formats.remove('all')
            export_formats.extend(CW_EXPORT_FORMATS)

        return set(export_formats)

    @property
    def gitignore_mapping(self):
        """Gets the property gitignore_mapping"""
        return self._get_parameter_value('GITIGNORE_MAPPING')

    @property
    def jobs(self):
        """Gets the property jobs"""
        return self._get_parameter_value('COMPILER_WARNINGS_JOBS', default=4)

    @property
    def mapping_column(self):
        """Gets the property mapping_column"""
        return self._get_parameter_value('COMPILER_WARNINGS_MAPPING_COLUMN',
                                         default='File path')

    @property
    def only_last_team(self):
        """Gets the property only_last_team"""
        only_last_team = self._get_parameter_value('ONLY_LAST_TEAM')
        return only_last_team if only_last_team else \
            self._get_parameter_value('GITIGNORE_MAPPING')

    @property
    def output(self):
        """Gets the property output"""
        return self._get_parameter_value('COMPILER_WARNINGS_OUTPUT')

    @property
    def quiet(self):
        """Gets the property output"""
        return self._get_parameter_value('COMPILER_WARNINGS_QUIET')

    @property
    def report_basename(self):
        """Gets the property report_basename"""
        return self._get_parameter_value(
            'COMPILER_WARNINGS_REPORT_BASENAME',
            default=f'compiler_warnings_{self.compiler}')

    @property
    def report_dir(self):
        """Gets the property report_dir"""
        return self.get_absolute_path_or_relative_to_project_root(
            self._get_parameter_value('COMPILER_WARNINGS_REPORT_DIR',
                                      default='reports/compiler_warnings'))

    @property
    def target_directory(self):
        """Gets the property target_directory"""
        return create_list_from_string_or_list(
            self._get_parameter_value('COMPILER_WARNINGS_TARGET_DIRECTORY'))

    @property
    def threshold(self):
        """Gets the property threshold"""
        return self._get_parameter_value('COMPILER_WARNINGS_THRESHOLD')

    @property
    def threshold_file(self):
        """Gets the property threshold_file"""
        threshold_file = self._get_parameter_value(
            'COMPILER_WARNINGS_THRESHOLD_FILE')
        if threshold_file:
            check_if_filepath_exists_and_exit_if_not(
                self.get_parameter_name('COMPILER_WARNINGS_THRESHOLD_FILE'),
                threshold_file)
        return threshold_file

    @property
    def types_db(self):
        """Gets the property types_db"""
        types_db_file = self._get_parameter_value('COMPILER_WARNINGS_TYPES_DB')
        if types_db_file:
            check_if_filepath_exists_and_exit_if_not(
                self.get_parameter_name('COMPILER_WARNINGS_TYPES_DB'),
                types_db_file)
        return types_db_file

    @property
    def use_relative_paths(self):
        """Gets the property use_relative_paths"""
        return self._get_parameter_value(
            'COMPILER_WARNINGS_USE_RELATIVE_PATHS', default=False)

    @property
    def parse_log_ignore_types(self):
        """Gets the property parse_log_ignore_types"""
        return self._get_parameter_value('COMPILER_WARNINGS_IGNORE_TYPES')

    @property
    def summary_report_mantissa(self):
        """Gets a path to summary report file without extension"""
        return os_path.join(self.report_dir, self.summary_report_basename)

    @property
    def diff_report_mantissa(self):
        """Gets a path to diff report file without extension"""
        return os_path.join(self.diff_reports_report_dir,
                            self.diff_reports_report_basename)

    @property
    def summary_report_basename(self):
        """Gets the property summary_report_basename"""
        return self._get_parameter_value(
            'DIFF_REPORTS_SUMMARY_REPORT_BASENAME', default="summary")

    @property
    def diff_report_summary_report_mantissa(self):
        """Gets a path to summary report file without extension"""
        return os_path.join(self.diff_reports_report_dir,
                            self.summary_report_basename)

    @property
    def diff_reports_report_basename(self):
        """Gets the property diff_reports_report_basename"""
        return self._get_parameter_value('DIFF_REPORTS_REPORT_BASENAME',
                                         default="diff")

    @property
    def diff_reports_report_dir(self):
        """Gets the property diff_reports_report_dir"""
        return self.get_absolute_path_or_relative_to_project_root(
            self._get_parameter_value('DIFF_REPORTS_REPORT_DIR',
                                      default='reports/diff_reports'))

    @property
    def diff_reports_for_files(self):
        """Gets the property diff_reports_for_files"""
        return self._get_final_path_if_config_exists('DIFF_REPORTS_FOR_FILES')

    @property
    def diff_reports_thresholds(self):
        """Gets the property diff_reports_thresholds"""
        return self._get_final_path_if_config_exists('DIFF_REPORTS_THRESHOLDS')

    @property
    def diff_reports_old(self):
        """Gets the property diff_reports_old"""
        diff_reports_old = \
            self._get_final_path_if_config_exists(
                'DIFF_REPORTS_OLD')

        if diff_reports_old:
            check_if_filepath_exists_and_exit_if_not('DIFF_REPORTS_OLD',
                                                     diff_reports_old)

        return diff_reports_old

    @property
    def diff_reports_new(self):
        """Gets the property diff_reports_new"""
        diff_reports_new = self._get_final_path_if_config_exists(
            'DIFF_REPORTS_NEW')

        if diff_reports_new:
            check_if_filepath_exists_and_exit_if_not('DIFF_REPORTS_NEW',
                                                     diff_reports_new)

        return diff_reports_new

    @property
    def commit_id(self):
        """Gets the property commit_id"""
        commit_id = self._get_final_path_if_config_exists(
            'DIFF_REPORTS_COMMIT_ID')

        if commit_id:
            check_if_filepath_exists_and_exit_if_not('DIFF_REPORTS_COMMIT_ID',
                                                     commit_id)

        return commit_id

    @property
    def diff_reports_export_formats(self):
        """Gets the property diff_reports_export_formats.
        If 'all' is included it will be replaced
        with DR_DEFAULT_EXPORT_FORMATS"""
        export_formats = create_list_from_string_or_list(
            self._get_parameter_value('DIFF_REPORTS_EXPORT_FORMATS',
                                      default=['all']))

        if 'all' in export_formats:
            export_formats.remove('all')
            export_formats.extend(DR_DEFAULT_EXPORT_FORMATS)

        return set(export_formats)

    @property
    def ignore_types(self):
        """Gets the property ignore_type"""
        ignore_types = create_list_from_string_or_list(
            self._get_parameter_value('DIFF_REPORTS_IGNORE_TYPES'))

        return ignore_types

    @property
    def pull_request_id(self):
        """Gets the property pull_request_id"""
        pull_request_id = \
            self._get_parameter_value('DIFF_REPORTS_PULL_REQUEST_ID',
                                      default=0)

        if pull_request_id and pull_request_id < 0:
            LOGGER.error(
                "Invalid %s parameter value. Must be greater than 0",
                self.get_parameter_name('DIFF_REPORTS_PULL_REQUEST_ID'))
            log_and_exit(RC_INVALID_PARAMETER)

        return pull_request_id

    @property
    def build_number(self):
        """Gets the property build_number"""
        build_number = \
            self._get_parameter_value('DIFF_REPORTS_BUILD_NUMBER', default=0)

        if build_number and build_number < 0:
            LOGGER.error("Invalid %s parameter value. Must be greater than 0",
                         self.get_parameter_name('DIFF_REPORTS_BUILD_NUMBER'))
            log_and_exit(RC_INVALID_PARAMETER)

        return build_number

    @property
    def build_variant(self):
        """Gets the property build_variant"""
        return self._get_parameter_value('DIFF_REPORTS_BUILD_VARIANT',
                                         default='')

    @property
    def source_branch(self):
        """Gets the property source_branch"""
        return self._get_parameter_value('DIFF_REPORTS_SOURCE_BRANCH',
                                         default='HEAD')

    @property
    def target_branch(self):
        """Gets the property target_branch"""
        return self._get_parameter_value('DIFF_REPORTS_TARGET_BRANCH',
                                         default='origin/develop')

    @property
    def with_summary(self):
        """Gets the property with_summary"""
        return self._get_parameter_value('DIFF_REPORTS_WITH_SUMMARY',
                                         default=False)

    @property
    def with_warnings(self):
        """Gets the property with_warnings"""
        return self._get_parameter_value('DIFF_REPORTS_WITH_WARNINGS',
                                         default=False)

    @property
    def fail_if_new(self):
        """Gets the property fail_if_new"""
        return self._get_parameter_value('DIFF_REPORTS_FAIL_IF_NEW',
                                         default=False)

    @property
    def relative_to_codeowners(self):
        """Gets the property relative_to_codeowners"""
        return self._get_parameter_value('RELATIVE_TO_CODEOWNERS',
                                         default=False)
