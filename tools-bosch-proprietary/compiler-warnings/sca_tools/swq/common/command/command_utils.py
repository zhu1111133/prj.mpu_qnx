# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: command_utils.py
# ----------------------------------------------------------------------------
"""Helper functions for the command runner module"""

import sys
import codecs
from shlex import split as shlex_split

from swq.common.constants import IS_WINDOWS
from swq.common.logger import LOGGER


def _ensure_utf8_in_output(a_output):
    if a_output.encoding.upper() != 'UTF-8':
        return codecs.getwriter('utf-8')(a_output.buffer, 'strict')
    return a_output


def ensure_utf8_stdout_call_once():
    """Forces output in utf-8 encoding. Must only be called once \
    during initialization"""
    def _can_be_utf8_patched(a_output):
        return hasattr(a_output, 'encoding')

    if _can_be_utf8_patched(sys.stdout):
        sys.stdout = _ensure_utf8_in_output(sys.stdout)

    if _can_be_utf8_patched(sys.stderr):
        sys.stderr = _ensure_utf8_in_output(sys.stderr)


def get_os_specific_command_format(command):
    """Performs a transformation to the commandline to the OS it
    is running into"""
    # In an Unix system the commandline string needs to be split for
    # proper parameter forwarding and also it will break if parameters
    # are bound directly to the command string
    _command = command

    if not IS_WINDOWS and isinstance(command, str):
        _command = shlex_split(command)

    if isinstance(_command, list):
        _command = list(map(str, _command))

    LOGGER.debug('Arguments to Popen: %s', _command)

    return _command
