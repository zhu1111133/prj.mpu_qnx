# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: config_unify_reports.py
# ----------------------------------------------------------------------------
"""Shared unify reports project variables"""
from os import path

from swq.common.config.common_config import CommonConfig
from swq.common.config.config_parser_utils import \
    create_list_from_string_or_list
from swq.common.params.parameter_collector import ParameterCollector

_DEFAULT_EXPORT_FORMATS = ['csv', 'xlsx']


def create_unify_reports_config(params, args=None):
    """Parse configuration and creates config object"""
    parameter_collector = ParameterCollector(args, params)

    return UnifyReportsConfig(parameter_collector)


class UnifyReportsConfig(CommonConfig):
    """Class that abstracts the three hierarchical levels of configuration. \
    Read-only access to the variables themselves. \
    This is immutable by design"""
    @property
    def unify_report_variant_input(self):
        """Gets the property unify_report_variant_input"""
        return self._get_or_read_list_of_paths('UNIFY_REPORT_VARIANT_INPUT')

    @property
    def unify_report_output(self):
        """Gets the property unify_report_output"""
        filepath = self._get_parameter_value('UNIFY_REPORT_OUTPUT')
        if path.isdir(filepath):
            filepath = path.join(filepath, 'unified-report')
            return self.get_path_relative_to_project_root(filepath)

        return self.get_path_relative_to_project_root(
            path.splitext(filepath)[0])

    @property
    def unify_report_type(self):
        """Gets the type of unified reports, either qac or coverity"""
        return self._get_parameter_value('UNIFY_REPORT_TYPE')

    @property
    def export_formats(self):
        """Gets the property export_formats.
        If 'all' is included it will be replaced
        with _DEFAULT_EXPORT_FORMATS"""
        export_formats = create_list_from_string_or_list(
            self._get_parameter_value('UNIFY_REPORTS_EXPORT_FORMATS',
                                      default=['all']))

        if 'all' in export_formats:
            export_formats.remove('all')
            export_formats.extend(_DEFAULT_EXPORT_FORMATS)

        return set(export_formats)
