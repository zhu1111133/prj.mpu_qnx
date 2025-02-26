"""
pytest configuration file for DSOMEIP scapy tests
"""

def pytest_addoption(parser):
    """
    Add command-line argument to pass the log file name to a test run.
    """
    parser.addoption("--log", action="append", help="the log file name")


def pytest_generate_tests(metafunc):
    """
    Configure generation of tests passing the log CLI argument
    as the log_file_name function argument.
    """
    log_param = 'log_file_name'
    if log_param in metafunc.fixturenames:
        log_value= metafunc.config.getoption('log')
        if log_value is not None:
            metafunc.parametrize(log_param, log_value)
