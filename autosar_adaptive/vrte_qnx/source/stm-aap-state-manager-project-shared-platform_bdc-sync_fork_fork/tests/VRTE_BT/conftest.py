#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2023"

'''
This file adds custom arguments to the pytest call.
'''

import pytest
from pathlib import Path
import os
import sys

sys.path.append(str(Path(__file__).resolve().parent.parent))
from stm_test_tools import binary_test

def pytest_addoption(parser):
    ''' Add custom options to pytest '''

    # This option allows the caller to specify a custom log directory.
    parser.addoption('--logs-dir', help='Base directory for log files', action='store', default='logs')
    parser.addoption('--subdir', action='store', default='_bt')

    # This option makes all remaining tests are skipped.
    parser.addoption('--skip_remains', help='Skip all remaining test cases, due to the required test failed.', action='store_true', default=False)

    # This option alows activate/deactivate verify or run CM related logs or tests.
    parser.addoption('--cm_activated', type=int, help='Activate/deactivate CM related test cases', action='store', default=0)
    parser.addoption('--safe_memory_allocator', type=int, help='Enable/disable safe memory allocator', action='store', default=0)

@pytest.fixture
def get_options(request):
    request.cls.logs_dir = request.config.getoption('--logs-dir')
    request.cls.subdir = request.config.getoption('--subdir')
    request.cls.cm_activated = request.config.getoption("--cm_activated")
    request.cls.safe_memory_allocator = request.config.getoption("--safe_memory_allocator")


def pytest_collection_modifyitems(config, items):
    if config.getoption("--skip_remains"):
        skip_remains = pytest.mark.skip(reason="Some required tests failed")
        for item in items:
            item.add_marker(skip_remains)

def pytest_configure(config):
    ''' clean up the testing environment before calling pytest testcase.py '''
    # remove snapshot file qnx and linux
    snapshot_file = config.getoption('--subdir') + '/' + binary_test.TestCase.snapshot_name_file
    snapshot_file_linux = config.getoption('--subdir') + '/' + binary_test.TestCase.snapshot_name_file_linux
    binary_test.TestCase.cm_activated = config.getoption('--cm_activated')
    binary_test.TestCase.safe_memory_allocator = config.getoption('--safe_memory_allocator')

    if os.path.exists(snapshot_file):
        os.remove(snapshot_file)
    if os.path.exists(snapshot_file_linux):
        os.remove(snapshot_file_linux)


def pytest_runtest_setup(item):
    '''
    This setup will be run before every test cases (even before setUp of unittest.TestCase)
    '''
    _setup_configuration(item)

def _setup_configuration(item):
    '''
    Select config set per test class/ testcase
    '''

    markers = item.iter_markers(name='glob')

    # Default config set 'cfg001' is used
    config_set = next((m.kwargs['configset'] for m in markers if 'configset' in m.kwargs), 'cfg001')

    if config_set in _list_configs():
        binary_test.TestCase.configset = config_set
    else:
        pytest.skip(f'Config set {config_set} is invalid for test {item.cls.__name__}:{item.name}')

def _list_configs():
    '''
    Get config list from BT config directory.
    Config sets should be available as following:
        <project-root-path>/tests/VRTE_BT/config/
            cfg001/
            cfg002/
            ...
    '''
    cfg_dir = Path(__file__).parent.joinpath('config')
    return [ f.name for f in os.scandir(str(cfg_dir)) if f.is_dir() ]
