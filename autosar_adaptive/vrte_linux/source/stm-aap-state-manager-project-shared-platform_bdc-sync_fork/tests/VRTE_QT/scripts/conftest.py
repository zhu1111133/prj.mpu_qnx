import pytest
import os
import utils

def pytest_addoption(parser):
    ''' Add custom options to pytest '''

    # This option allows the caller to specify a custom log directory.
    parser.addoption('--logs_dir', help='Base directory for log files', action='store', default='logs')

    # This option makes all remaining tests are skipped.
    parser.addoption('--skip_remains', help='Skip all remaining test cases, due to the required test failed.', action='store_true', default=False)

@pytest.fixture
def logs_dir(request):
    request.cls.logs_dir = request.config.getoption("--logs_dir")

def pytest_collection_modifyitems(config, items):
    if config.getoption("--skip_remains"):
        skip_remains = pytest.mark.skip(reason="Some required tests failed")
        for item in items:
            item.add_marker(skip_remains)

def pytest_configure():
    ''' clean up the testing environment before calling pytest testcase.py '''
    # remove snapshot file
    if os.path.exists(utils.TestCase.snapshot_name_file):
        os.remove(utils.TestCase.snapshot_name_file)
