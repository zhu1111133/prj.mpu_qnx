from common.logger import LOGGER
from os import getcwd as os_getcwd
from os import path
from datetime import datetime

from sca_tools import create_dirs_if_neccesary

LOGGER.initialize_once('SCA TOOLS PACKAGE INTEGRATION TESTS')
_INTEGRATION_TESTS_LOG_PATH = path.join(
    os_getcwd(), 'logs', 'integration_tests_{}.log'.format(
        datetime.today().strftime('%Y%m%d_%H%M%S.%f')[:-3]))
create_dirs_if_neccesary(_INTEGRATION_TESTS_LOG_PATH)
LOGGER.initialize_file_once(_INTEGRATION_TESTS_LOG_PATH)
