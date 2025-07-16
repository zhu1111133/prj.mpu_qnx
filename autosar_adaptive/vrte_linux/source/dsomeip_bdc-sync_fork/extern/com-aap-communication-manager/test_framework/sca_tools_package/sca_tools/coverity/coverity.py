#!/usr/bin/env python
# ----------------------------------------------------------------------------
# Usage: This is a script to help developers with the usage of the Coverity
# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: coverity.py
# Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
#            Andre Silva CC-AD/ESW4 (Maintainer)
# ----------------------------------------------------------------------------
""" Main coverity helper functions """

import re
from math import trunc
from os import path, makedirs

from common.logger import LOGGER
from common.config.config_parser_utils import open_t
from common.return_codes import log_and_exit, RC_CMD_FAILED, \
    RC_ANALYZE_ERROR, RC_INVALID_FILEPATH
from coverity.coverity_commands import cov_commit_defects, \
    coverity_export_errors, run_coverity_analyze, \
    list_coverity_translation_units, create_coverity_config_for_compiler, \
    coverity_filter_translation_unit, run_coverity_build, git_rev_parse
from coverity.exporters.state_exporter import cov_format_errors_export,\
    cov_commit_defects_export, coverity_connect_webapi_export


def create_dirs_if_neccesary(filepath):
    """Creates dir by path"""
    directory = path.dirname(filepath)
    if not path.exists(directory):
        makedirs(directory)
    return filepath


def check_return_code(return_code):
    """Checks for return code not equal to zero"""
    if return_code != 0:
        log_and_exit(RC_CMD_FAILED)


def show_credentials_environment_variables_hints():
    """Shows hints for credentials environment variables"""
    LOGGER.info('Committing to server, following credentials need to be '
                'supplied via environment variables:')
    LOGGER.info("- COVERITY_USERNAME")
    LOGGER.info("- COVERITY_PASSWORD")


def coverity_create(config):
    """Creates coverity project by config"""
    LOGGER.debug("Create")
    LOGGER.info("GIT Commit is: '%s'", git_rev_parse(config))

    for compiler in config.compiler_list:
        [_,
         return_value] = create_coverity_config_for_compiler(config, compiler)
        check_return_code(return_value)

    [_, return_value] = run_coverity_build(config)
    check_return_code(return_value)

    # list all translation units after a build
    list_translation_units(config)


def coverity_analyze(config):
    """Performs code analysis on a specified projects"""
    if config.translation_units_blacklist:
        LOGGER.info("FILTERING TRANSLATION UNITS")

        for filter_line in config.translation_units_blacklist:
            [_, return_value
             ] = coverity_filter_translation_unit(config, filter_line)
            if return_value not in (0, 2):
                log_and_exit(RC_ANALYZE_ERROR)

    # list all translation units before analysis
    list_translation_units(config)

    [_, return_value] = run_coverity_analyze(config)
    check_return_code(return_value)


def coverity_export(config):
    """Generates analysis result report"""
    coverity_json_filepath = create_dirs_if_neccesary(
        path.join(config.coverity_project_path, "export", "cov-format-errors",
                  "json-output.json"))
    LOGGER.info("coverity_json_filepath {}".format(coverity_json_filepath))
    [_, return_value] = coverity_export_errors(config, coverity_json_filepath)
    check_return_code(return_value)
    cov_format_errors_export(config, coverity_json_filepath)


def coverity_preview_report(config):
    """Instead of sending files, cross-references, and other assets \
    to the Coverity Connect server, this option sends only the defect \
    occurrences. The server returns a commit preview report, \
    which is written in JSON format"""
    show_credentials_environment_variables_hints()

    preview_report_json_export_file = create_dirs_if_neccesary(
        path.join(config.coverity_project_path, "export", "cov_commit_defects",
                  "preview-report.json"))

    [_, return_value] = cov_commit_defects(config,
                                           preview_report_json_export_file)
    check_return_code(return_value)
    cov_commit_defects_export(config, preview_report_json_export_file)


def coverity_upload(config):
    """Uploads analysis report and source data to the coverity database \
    in a specified stream"""
    show_credentials_environment_variables_hints()
    [_, return_value] = cov_commit_defects(config)
    check_return_code(return_value)


def coverity_webapi_export(config):
    """Exports specified view report from coverity"""
    view_contents_v1_json_export_file = create_dirs_if_neccesary(
        path.join(config.coverity_project_path, "export", "viewContentsV1",
                  "viewContentsV1_{}.json".format(config.webapi_view_name)))

    show_credentials_environment_variables_hints()
    coverity_connect_webapi_export(config, view_contents_v1_json_export_file)


def list_translation_units(config):
    """Returns list of translation units"""
    LOGGER.info("LISTING TRANSLATION UNITS")
    [output, _] = list_coverity_translation_units(config)
    total_numberof_tus = output.count("Translation unit:")
    numberof_failed_tus = output.count(" (failure)")
    coverity_failures = []

    for line in output.splitlines():
        if line.endswith('(failure)'):
            coverity_failures.append(line)

    numberof_successful_tus = total_numberof_tus - numberof_failed_tus
    percentage_of_successful_tus = 0
    try:
        percentage_of_successful_tus = trunc(
            (numberof_successful_tus / total_numberof_tus) * 100)
    except ZeroDivisionError:
        LOGGER.error("Couldnt calculate %, asuming 0")
    LOGGER.info("TOTAL NUMBER OF FOUND TRANSLATION UNITS: %s",
                total_numberof_tus)
    LOGGER.info("# OF FAILED TUs: %s", numberof_failed_tus)
    for fail in coverity_failures:
        LOGGER.info(" FAILED TUs: %s", fail)
    LOGGER.info("# OF SUCCESSFULL TUs: %s", numberof_successful_tus)
    LOGGER.info("%% OF TUs READY FOR ANALYSIS: %s %%",
                percentage_of_successful_tus)


def coverity_show_build_log_metrics(config):
    """Shows build log metrics"""
    coverity_build_log_path = path.join(config.coverity_project_path,
                                        "build-log.txt")
    translation_units_blacklist = config.translation_units_blacklist
    LOGGER.info("CHECKING COVERITY {}".format(coverity_build_log_path))
    coverity_non_compilation_unit_errors = []
    coverity_compilation_unit_errors_in_scope = []
    coverity_non_compilation_unit_warnings = []
    coverity_compilation_unit_warnings_in_scope = []
    relevant_tus = 0
    total_tus = 0
    if not translation_units_blacklist:
        translation_units_blacklist = []
    if not path.exists(coverity_build_log_path):
        LOGGER.error("%s does not exist.", coverity_build_log_path)
        log_and_exit(RC_INVALID_FILEPATH)
    else:
        with open_t(coverity_build_log_path) as build_log:
            data = build_log.read()
            # get the relevant and total numbers of compilation units
            for matches in re.findall("Emit for file '(.*?)' complete.", data):
                total_tus = total_tus + 1
                try:
                    if not any(
                            re.match(regex, matches)
                            for regex in translation_units_blacklist):
                        relevant_tus = relevant_tus + 1
                except ValueError:
                    LOGGER.error('Failure in parsing regex in .json: '
                                 'TRANSLATION_UNITS_BLACKLIST')
            all_coverity_errors = re.findall("[ERROR](.*)", data)
            for errors in all_coverity_errors:
                compilation_unit = re.search("compilation of \"(.*?)\"",
                                             errors)
                if compilation_unit:
                    # check if the comilation unit is relevant
                    if not any(
                            re.match(regex, compilation_unit.group(1))
                            for regex in translation_units_blacklist):
                        coverity_compilation_unit_errors_in_scope.append(
                            errors)
                else:
                    coverity_non_compilation_unit_errors.append(errors)

            all_coverity_warnings = re.findall("[WARNING](.*)", data)
            for warnings in all_coverity_warnings:
                compilation_unit = re.search("compilation of \"(.*?)\"",
                                             warnings)
                if compilation_unit:
                    # check if the comilation unit is relevant
                    if not any(
                            re.match(regex, compilation_unit.group(1))
                            for regex in translation_units_blacklist):
                        coverity_compilation_unit_warnings_in_scope.append(
                            warnings)
                else:
                    coverity_non_compilation_unit_warnings.append(warnings)

    numberof_successful_tus_in_scope = relevant_tus - len(
        coverity_compilation_unit_errors_in_scope)
    percentage_of_successful_tus_in_scope = 0
    try:
        percentage_of_successful_tus_in_scope = trunc(
            (numberof_successful_tus_in_scope / relevant_tus) * 100)
    except ZeroDivisionError:
        LOGGER.error("Couldnt calculate %%, asuming 0")
    LOGGER.info("------------ Project file scope ------------")
    for item in translation_units_blacklist:
        LOGGER.info("blacklist regex: %s", item)

    coverity_warnings = coverity_non_compilation_unit_warnings +\
        coverity_compilation_unit_warnings_in_scope
    unique_coverity_warnings = set(coverity_warnings)
    if len(coverity_warnings) != 0:
        LOGGER.warning(
            "------------ Unique Coverity [WARNING] in scope ------------")
        for warning in unique_coverity_warnings:
            LOGGER.warning("Coverity [WARNING]%s", warning.rstrip())
    coverity_errors = coverity_non_compilation_unit_errors +\
        coverity_compilation_unit_errors_in_scope
    unique_coverity_errors = set(coverity_errors)
    if len(coverity_errors) != 0:
        LOGGER.warning(
            "------------ Unique Coverity [ERROR] in scope ------------")
        for error in unique_coverity_errors:
            LOGGER.warning("Coverity [ERROR]%s", error)

    LOGGER.info("------------------------")
    LOGGER.info("Total [WARNING] found: %d in %s", len(all_coverity_warnings),
                coverity_build_log_path)
    LOGGER.info("[WARNING] in scope: %d in %s. Please have a look.",
                len(unique_coverity_warnings), coverity_build_log_path)
    LOGGER.info("Total [ERROR] found: %d in %s", len(all_coverity_errors),
                coverity_build_log_path)
    LOGGER.info("[ERROR] in scope: %d in %s. Please have a look.",
                len(unique_coverity_errors), coverity_build_log_path)
    LOGGER.info("Total [Compilation Units] found: %d in %s", total_tus,
                coverity_build_log_path)
    LOGGER.info(
        "[Compilation Units] in scope: %d. (%s%%) are ready for analysis.",
        relevant_tus, percentage_of_successful_tus_in_scope)
    if len(unique_coverity_errors) != 0:
        LOGGER.error("Coverity [ERROR] in file scope, Analysis failed.")
        log_and_exit(RC_ANALYZE_ERROR)
