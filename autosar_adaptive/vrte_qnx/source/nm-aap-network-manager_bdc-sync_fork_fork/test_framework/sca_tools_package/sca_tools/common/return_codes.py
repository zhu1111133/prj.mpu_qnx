# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	return_codes.py
# Author(s): 	Andre Silva (CC-AD/ESW4)
# ----------------------------------------------------------------------------
"""Defines common return codes for the scripts"""

import platform

from getpass import getuser as getpass_getuser
from json import dumps as json_dumps
from inspect import stack as inspect_stack
from os import getcwd as os_getcwd
from os import environ as os_environ
from sys import exit as sys_exit
from sys import version as sys_version
from re import findall as re_findall
from socket import gethostname as socket_gethostname
from socket import gethostbyname as socket_gethostbyname
from uuid import getnode as uuid_getnode
from psutil import virtual_memory as psutil_virtual_memory

from common.logger import LOGGER

RC_SUCCESS = 0
RC_INVALID_CMD_PARAMETERS = 1
RC_CMD_FAILED = 2
RC_CONFIG_NOT_FOUND = 3
RC_CONFIG_PARSING_ERROR = 4
RC_ANALYZE_ERROR = 5
RC_SYNC_ERROR = 6
RC_PROJECT_DOES_NOT_EXISTS = 7
RC_EXPORT_FAILED = 8
RC_INVALID_FILEPATH = 9
RC_MISSING_PARAMETER = 10
RC_WEB_API_CALL_FAILED = 11
RC_FINDINGS_LARGER_THAN_THRESHOLD = 12
RC_BUILD_ERROR = 13


def _get_system_info():
    try:
        info = {}
        info['platform_system'] = platform.system()
        info['platform_release'] = platform.release()
        info['platform_version'] = platform.version()
        info['platform_architecture'] = platform.machine()
        info['python_version'] = sys_version
        info['hostname'] = socket_gethostname()
        info['username'] = getpass_getuser()
        info['cwd'] = os_getcwd()
        info['ip_address'] = socket_gethostbyname(socket_gethostname())
        info['mac_address'] = ':'.join(
            re_findall('..', '%012x' % uuid_getnode()))
        info['processor'] = platform.processor()
        info['ram'] = str(round(psutil_virtual_memory().total /
                                (1024.0**3))) + " GB"
        info['env'] = {k: os_environ[k] for k in os_environ}

        return info
    except Exception as exception:
        LOGGER.error(exception)
        return {}


def log_and_exit(error_code):
    """Logs error code and exits"""
    callee_name = inspect_stack()[1][3]
    LOGGER.info('System info:\n%s\n', json_dumps(_get_system_info()))
    LOGGER.info("Callee stack:\n%s\n", inspect_stack()[1])
    LOGGER.error('Exiting with error code %s from %s', error_code, callee_name)
    sys_exit(error_code)
