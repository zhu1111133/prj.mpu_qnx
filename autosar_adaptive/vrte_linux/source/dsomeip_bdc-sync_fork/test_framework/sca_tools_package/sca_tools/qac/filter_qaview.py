# ----------------------------------------------------------------------------
# Usage: This is a script to help developers with the usage
# of the HELIX QAC
# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: filter_qaview.py
# Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
# ----------------------------------------------------------------------------
"""
The purpose of this script is to parse the export of Helix QAC (via qaview
command from helper) for which severity levels are contained in the export
and then fail or pass the build on jenkins.

For example, if there are several severitylevel 8 warnings, 300 ID 4444,
9000 ID 1234 and 3000 ID 1239 in the export you could implement a jenkins
gate to fail the build if there are 301 warnings via:
python.exe sca_tools.py qac filter_qaview \
    --qaview_csv qacli-view.csv \
    --severity_level_fail_threshold_for_level_8 301 \
    --ignore_ids 1234,1239 \
    --datastore_path config.json \
    --datastore_target "target"
"""

from csv import reader
from qac.constants import LEVELS
from qac.severity import count_number_of_issues, list_of_open_issue_level, \
    print_issues, file_has_problems
from common.logger import LOGGER
from common.config.config_parser_utils import open_t
from common.return_codes import log_and_exit, RC_INVALID_FILEPATH, \
    RC_FINDINGS_LARGER_THAN_THRESHOLD


def filter_qaview_entrypoint(config):
    """Entrypoint for filter_qaview command"""
    if file_has_problems(config.qaview_csv):
        LOGGER.error("File \"" + str(config.qaview_csv) + "\" is not readable")
        log_and_exit(RC_INVALID_FILEPATH)

    arg_ids_to_ignore_tuple = config.ignore_ids.split(',') \
        if config.ignore_ids else ()
    LOGGER.info(f"IDs that were ignored: {arg_ids_to_ignore_tuple} \n")

    fail_dict = {}
    for level in reversed(LEVELS):
        if not getattr(config, f"fail_{level}"):
            continue
        fail_dict.update(
            {f"fail{level}": int(getattr(config, f"fail_{level}"))})

    LOGGER.debug(f"Failure settings: {fail_dict} \n")

    with open_t(config.qaview_csv) as csv_file:
        file_content = csv_file.read()

    csv_from_output = reader(file_content.split('\n'),
                             delimiter=',',
                             quotechar='"')

    issues_dict = count_number_of_issues(csv_from_output,
                                         arg_ids_to_ignore_tuple)
    print_issues(issues_dict)
    open_issue_level = list_of_open_issue_level(issues_dict, fail_dict)
    if open_issue_level:
        LOGGER.info("\nOpen/Unsuppressed Issues of level(s) {} found!".format(
            ", ".join(open_issue_level)))
        log_and_exit(RC_FINDINGS_LARGER_THAN_THRESHOLD)
