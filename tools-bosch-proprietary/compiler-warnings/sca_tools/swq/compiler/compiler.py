# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: compiler.py
# ----------------------------------------------------------------------------
"""Module with a collection of parsers to operate over different
compiler logs"""

from swq.common.logger import LOGGER
from swq.compiler.parse_log.compiler_warnings import \
    parse_log_entrypoint
from swq.compiler.diff_reports.diff_reports import diff_reports_entrypoint


_EXPERIMENTAL_COMMAND_WARNING_MESSAGE = \
    'This command is currently marked as experimental.'


def compiler_warnings(config):
    """Entrypoint function for compiler warnings functionality"""
    parse_log_entrypoint(config)


def compiler_parse_log(config):
    """Entrypoint function for compiler parse_log functionality"""
    LOGGER.warning_banner_with_message(_EXPERIMENTAL_COMMAND_WARNING_MESSAGE)
    parse_log_entrypoint(config)


def compiler_diff_reports(config):
    """Entrypoint function for compiler diff_reports functionality"""
    LOGGER.warning_banner_with_message(_EXPERIMENTAL_COMMAND_WARNING_MESSAGE)
    diff_reports_entrypoint(config)
