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


def execute_qac_session_and_verify_results(session, context, config_key):
    LOGGER.info('Create reports for the projects given by the config_key %s',
                config_key)

    command = get_command(context, config_key, session)

    return_value = execute_command(command)
    assert_that(return_value, equal_to(True), session + ' session failed')

    verify_reports(context, config_key)


@then(u'create, analyze and export a report \
for config {config_key} using full project analysis')
def perform_qac_steps_with_full_project_analysis(context, config_key):
    execute_qac_session_and_verify_results(
        'qac_analyze_export', context, config_key)


@then(u'create, analyze and export a report \
for config {config_key} using delta project analysis')
def perform_qac_steps_with_delta_project_analysis(context, config_key):
    execute_qac_session_and_verify_results(
        'qac_analyze_delta_export', context, config_key)


@then(u'create, analyze, create baseline and export a report for config \
{config_key} using compile_commands full project analysis')
def perform_qac_steps_with_full_project_analysis_with_baseline(
        context, config_key):
    execute_qac_session_and_verify_results(
        'qac_analyze_baseline_export', context, config_key)


@then(u'setup, sync, analyze and export a report \
for config {config_key} using delta project analysis')
def perform_qac_steps_with_delta_project_analysis(context, config_key):
    execute_qac_session_and_verify_results(
        'qac_setup_sync_analyze_delta_export', context, config_key)
