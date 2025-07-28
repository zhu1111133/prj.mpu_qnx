# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	severity.py
# Author(s): 	Andre Silva (CC-AD/ESW4)
# ----------------------------------------------------------------------------
"""Defines qac severity util methods"""

import re
import os
from contextlib import suppress

from common.logger import LOGGER
from qac.constants import QAVIEW_TABLE_COLUMN_IDS_INDEX, \
    QAVIEW_TABLE_COLUMN_SUPPRESSION_FLAG_INDEX, LEVELS, \
    QAVIEW_TABLE_COLUMN_SEVERITY_LEVEL_INFO_INDEX


def print_issues(issues_dict):
    """Prints all the issues from provided dict"""
    LOGGER.info("QAC issues:")
    for key, value in sorted(issues_dict.items(), reverse=True):
        LOGGER.info("{}: {}".format(key, value))


def list_of_open_issue_level(issues_dict, fail_dict=None):
    """Gets all the open issues from provided issues and fail dicts"""
    open_issues = []
    for level in reversed(LEVELS):
        if fail_dict and f"fail{level}" not in fail_dict:
            continue
        if issues_dict.get(f"open_number_of_severitylevel{level}") > int(
                fail_dict.get(f"fail{level}")):
            open_issues.append(str(level))
    return open_issues


def file_has_problems(path):
    """Returns true if provided path is a file, false if else"""
    if not os.path.isfile(path):
        return True
    return False


def match_severity_level(item: str):
    """Returns a match or None"""
    return re.search(r"severitylevel(?P<level>\d)", item)


def get_severity_level(item):
    """Get the severity level of the warning
    Args:
        item (str): row item with severity level info
    Returns:
        int: severity level. If no level is found, return None
    """
    match = match_severity_level(item)
    if match:
        return int(match.group("level"))
    return None


def count_number_of_issues(csv_list, ids_to_ignore_tuple=()):
    """Counts and gets dict with its issues from csv_list"""

    # Containers for number of warnings
    total_number_of_severitylevel = [0] * 10
    total_number_of_severitylevel_bitmask_comment = [0] * 10
    total_number_of_severitylevel_bitmask_pragma = [0] * 10
    total_number_of_severitylevel_bitmask_baseline = [0] * 10
    open_number_of_severitylevel = [0] * 10
    project_total_warnings = 0
    project_open_warnings = 0

    issues_dict = {}
    for row in csv_list:
        # Suppress rows that don't correspond to warnings
        with suppress(IndexError):
            level = get_severity_level(
                row[QAVIEW_TABLE_COLUMN_SEVERITY_LEVEL_INFO_INDEX])
            if not level:
                continue
            total_number_of_severitylevel[level] += 1
            project_total_warnings += 1
            if not any(s in row[QAVIEW_TABLE_COLUMN_IDS_INDEX]
                       for s in ids_to_ignore_tuple):
                # check bitmask types and count accordingly,
                # at this point, we ignore dashboard types
                if row[QAVIEW_TABLE_COLUMN_SUPPRESSION_FLAG_INDEX] == "0":
                    open_number_of_severitylevel[level] += 1
                    project_open_warnings += 1
                if row[QAVIEW_TABLE_COLUMN_SUPPRESSION_FLAG_INDEX] == "1":
                    total_number_of_severitylevel_bitmask_comment[level] += 1
                if row[QAVIEW_TABLE_COLUMN_SUPPRESSION_FLAG_INDEX] == "4":
                    total_number_of_severitylevel_bitmask_baseline[level] += 1
                if row[QAVIEW_TABLE_COLUMN_SUPPRESSION_FLAG_INDEX] == "5":
                    total_number_of_severitylevel_bitmask_pragma[level] += 1

    for level in LEVELS:
        total_number_message = f"total_number_of_severitylevel{level}"
        issues_dict.update(
            {f"{total_number_message}": total_number_of_severitylevel[level]})
        if level >= 8:
            issues_dict.update({
                f"{total_number_message}_suppression_bitmask_comment":
                total_number_of_severitylevel_bitmask_comment[level]
            })
            issues_dict.update({
                f"{total_number_message}_suppression_bitmask_baseline":
                total_number_of_severitylevel_bitmask_baseline[level]
            })
            issues_dict.update({
                f"{total_number_message}_suppression_bitmask_pragma":
                total_number_of_severitylevel_bitmask_pragma[level]
            })
        issues_dict.update({
            f"open_number_of_severitylevel{level}":
            open_number_of_severitylevel[level]
        })
    issues_dict.update({"project_total_warnings": project_total_warnings})
    issues_dict.update({"project_open_warnings": project_open_warnings})
    return issues_dict
