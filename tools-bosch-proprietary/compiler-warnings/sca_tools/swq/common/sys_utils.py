# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: sys_utils.py
# ----------------------------------------------------------------------------
"""Module contains functions collecting system information
"""

import platform

from getpass import getuser as getpass_getuser
from os import getcwd as os_getcwd, environ as os_environ, cpu_count

import shutil
from sys import version as sys_version
from re import findall as re_findall
from socket import gethostbyname as socket_gethostbyname,\
    gethostname as socket_gethostname
from uuid import getnode as uuid_getnode
from psutil import virtual_memory as psutil_virtual_memory

from swq.common.constants import IS_WINDOWS, filter_sensitive_keys_from_dict
from swq.common.logger import LOGGER
if not IS_WINDOWS:
    from os import getuid    # pylint: disable=E0611,C0412


def get_system_info(env=False):
    """Collects system information"""
    try:
        info = {}
        info['CPU'] = cpu_count()
        ram = psutil_virtual_memory()
        info['RAM_Total'] = str(round(ram.total / (1024.0**3))) + " Gb"
        info['RAM_Used'] = str(round(ram.used / (1024.0**2))) + " Mb"
        info['RAM_Available'] = str(round(ram.available / (1024.0**2))) + " Mb"
        hdd_total, hdd_used, hdd_free = shutil.disk_usage("/")

        info['HDD_total'] = str(hdd_total // (2**30)) + " Gb"
        info['HDD_Used'] = str(hdd_used // (2**30)) + " Gb"
        info['HDD_Free'] = str(hdd_free // (2**30)) + " Gb"
        info['Platform_system'] = platform.system()
        info['Platform_release'] = platform.release()
        info['Platform_version'] = platform.version()
        info['Platform_architecture'] = platform.machine()
        info['Processor'] = platform.processor()
        info['Python_version'] = sys_version
        info['Hostname'] = socket_gethostname()
        _username = getpass_getuser()
        info['Username'] = _username
        info['User_ID'] = _username if IS_WINDOWS else getuid()
        info['CWD'] = os_getcwd()
        info['IP_address'] = socket_gethostbyname(socket_gethostname())
        info['MAC_address'] = ':'.join(
            re_findall('..', '%012x' % uuid_getnode()))
        if env:
            env_dict = {k: os_environ[k] for k in os_environ}
            info['env'] = filter_sensitive_keys_from_dict(env_dict)

        return info
    except Exception as exception:
        LOGGER.error(exception)
        return {}
