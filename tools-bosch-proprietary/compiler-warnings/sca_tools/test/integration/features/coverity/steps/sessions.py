# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: sessions.py
# ----------------------------------------------------------------------------

from steps_utils import get_command, verify_reports
from behave import then
from hamcrest import assert_that, equal_to
from test.integration.utils.common_utils import execute_command
from swq.common.logger import LOGGER
from test.integration.features.coverity.steps.steps_utils import \
    verify_reports, verify_preview_reports, verify_web_api_export_report


def execute_coverity_session(session, context, config_key):
    LOGGER.info('Create reports for the projects given by the config_key %s',
                config_key)

    command = get_command(context, config_key, session)

    return_value = execute_command(command)
    assert_that(return_value, equal_to(True), session + ' session failed')


@then(u'create, analyze and export a report for config {config_key} \
using full project analysis')
def perform_coverity_steps_with_full_project_analysis(context, config_key):
    execute_coverity_session(
        'coverity_analyze_export', context, config_key)
    verify_reports(context, config_key)


@then(u'create, analyze and export a report for config {config_key} \
using delta project analysis')
def perform_coverity_steps_with_delta_project_analysis(context, config_key):
    execute_coverity_session(
        'coverity_analyze_delta_export', context, config_key)
    verify_reports(context, config_key)


@then(u'create, analyze and export a report for config {config_key} \
using compile_commands full project analysis')
def perform_coverity_steps_with_full_project_analysis_using_compile_commands(
        context, config_key):
    execute_coverity_session(
        'coverity_json_analyze_export', context, config_key)
    verify_reports(context, config_key)


@then(u'create, perform desktop analysis and export a report for \
config {config_key} using delta project analysis')
def perform_coverity_steps_with_delta_desktop_project_analysis(
    context, config_key):
    execute_coverity_session(
        'coverity_run_desktop_delta_export', context, config_key)
    verify_reports(context, config_key)


@then(u'get a preview report for config {config_key}')
def get_preview_report(
        context, config_key):
    execute_coverity_session(
        'coverity_get_analysis_result_information_from_server',
        context, config_key)
    verify_preview_reports(context, config_key)


@then(u'upload analysis results to Coverity Connect server \
for config {config_key}')
def upload_analysis_results(
        context, config_key):
    execute_coverity_session(
        'coverity_upload_analysis_results_to_server',
        context, config_key)


@then(u'export report from Coverity Covnnect server for config {config_key}')
def export_report_from_server(
        context, config_key):
    execute_coverity_session(
        'coverity_download_complete_triage_information_from_server',
        context, config_key)
    verify_web_api_export_report(context, config_key)
