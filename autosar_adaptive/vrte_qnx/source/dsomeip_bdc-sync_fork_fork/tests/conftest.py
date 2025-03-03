"""
Common pytest fixtures for
    - Unit Tests
    - Component Tests
    - Binary Tests
    - Robustness Tests
"""


import os
import shutil
from pathlib import Path
import pytest


def pytest_addoption(parser):
    """
    Add pytest options

    ini file options:
        - test_type: [Unit, Component, Binary, Robustness]

    command line options:
        - '--ct': Select Software Component Test
        - '--ut': Select Unit Test
    """
    parser.addini("test_type", type="string",
                  help="Select test type [Unit, Component, Binary, Robustness]", default=None)
    parser.addoption("--ct", action="store",
                     help="Run single Component Test (manual start of qemu required!)", default=None)
    parser.addoption("--ut", action="store",
                     help="Run single Unit Test (manual start of qemu required!)", default=None)

    # CLI option to start with a clean test report folder
    parser.addoption("--clean", action="store_true",
                     help="Delete all existing test reports at the test report location prior to the test execution.")


@pytest.fixture(name="get_ct", scope="session")
def fixture_get_ct(request):
    """
    Fixture: Get requested Software Component Test
    """
    return request.config.getoption("--ct")


@pytest.fixture(name="get_ut", scope="session")
def fixture_get_ut(request):
    """
    Fixture: Get requested Unit Test
    """
    return request.config.getoption("--ut")


class PytestConfig():  # pylint: disable=too-few-public-methods
    """
    Common configuration for pytest
    """
    root_dir = Path.cwd()
    bt_source_dir = root_dir / "tests" / "BTs_DSOMEIP"
    bt_dir = root_dir.joinpath("_bt")
    bt_reports_dir = root_dir.joinpath("_test_reports", "_bt_reports")
    bt_qemu_config_dir = root_dir/"tests"/"COMMON_BT"/"scripts"
    bt_logs_dir = bt_dir/"logs"
    ct_dir = root_dir.joinpath("_ct")
    ct_reports_dir = root_dir.joinpath("_test_reports", "_ct_reports")
    ct_qemu_config_dir = root_dir/"tests"/"CTs"/"scripts"
    ct_logs_dir = ct_dir/"logs"
    ut_dir = root_dir.joinpath("_ut")
    ut_reports_dir = root_dir.joinpath("_test_reports", "_ut_reports")
    ut_coverage_dir = root_dir.joinpath(
        "_test_reports", "_codecoverage_reports")
    ut_logs_dir = ut_dir/"logs"
    rt_dir = root_dir.joinpath("_rt")
    rt_reports_dir = root_dir.joinpath("_test_reports", "_rt_reports")
    rt_qemu_config_dir = root_dir/"tests"/"RTs"/"scripts"
    rt_logs_dir = rt_dir/"logs"
    TC8_dir = root_dir.joinpath("_TC8")
    TC8_reports_dir = root_dir.joinpath("_test_reports", "_TC8_reports")
    TC8_qemu_config_dir = root_dir/"tests"/"TC8"/"scripts"
    TC8_logs_dir = TC8_dir/"logs"

    dsl_dir = root_dir.joinpath("_dsl")
    dsl_reports_dir = root_dir.joinpath("_test_reports", "_dsl_reports")
    dsl_logs_dir = dsl_dir/"logs"


@pytest.fixture(name="basic_config", scope="session")
def fixture_basic_config() -> PytestConfig:
    """
    Fixture: Get basic pytest configuration
    """
    config = PytestConfig()
    yield config


@pytest.fixture(name="reset_report_dir", scope="session", autouse=True)
def fixture_reset_report_dir(request, basic_config):
    cleanup = request.config.getoption("--clean")
    test_type = request.config.getini("test_type")

    if test_type == "Unit":
        if cleanup:
            # clean up UT report directories
            if basic_config.ut_reports_dir.exists():
                shutil.rmtree(basic_config.ut_reports_dir)
            if basic_config.ut_coverage_dir.exists():
                shutil.rmtree(basic_config.ut_coverage_dir)

        # create report directories if they don't exist already
        os.makedirs(basic_config.ut_reports_dir, exist_ok=True)
        os.makedirs(basic_config.ut_coverage_dir, exist_ok=True)

        # clean up and re-create UT logs folder in any case
        if basic_config.ut_logs_dir.exists():
            shutil.rmtree(basic_config.ut_logs_dir)
        os.makedirs(basic_config.ut_logs_dir)

    elif test_type == "Component":
        if cleanup:
            # clean up CT report directory
            if basic_config.ct_reports_dir.exists():
                shutil.rmtree(basic_config.ct_reports_dir)

        # create report directory if it doesn't exist already
        os.makedirs(basic_config.ct_reports_dir, exist_ok=True)

        # clean up and re-create CT logs folder in any case
        if basic_config.ct_logs_dir.exists():
            shutil.rmtree(basic_config.ct_logs_dir)
        os.makedirs(basic_config.ct_logs_dir)

    elif test_type == "Binary":
        if cleanup:
            # clean up BT report directory
            if basic_config.bt_reports_dir.exists():
                shutil.rmtree(basic_config.bt_reports_dir)

        # create report directory if it doesn't exist already
        os.makedirs(basic_config.bt_reports_dir, exist_ok=True)

        # clean up and re-create BT logs folder in any case
        if basic_config.bt_logs_dir.exists():
            shutil.rmtree(basic_config.bt_logs_dir)
        os.makedirs(basic_config.bt_logs_dir)

    elif test_type == "DSL":
        if cleanup:
            # clean up DSL report directory
            if basic_config.dsl_reports_dir.exists():
                shutil.rmtree(basic_config.dsl_reports_dir)

        # create report directory if it doesn't exist already
        os.makedirs(basic_config.dsl_reports_dir, exist_ok=True)

        # clean up and re-create DSL logs folder in any case
        if basic_config.dsl_logs_dir.exists():
            shutil.rmtree(basic_config.dsl_logs_dir)
        os.makedirs(basic_config.dsl_logs_dir)

    elif test_type == "Robustness":
        if cleanup:
            # clean up RT report directory
            if basic_config.rt_reports_dir.exists():
                shutil.rmtree(basic_config.rt_reports_dir)

        # create report directory if it doesn't exist already
        os.makedirs(basic_config.rt_reports_dir, exist_ok=True)

        # clean up and re-create RT logs folder in any case
        if basic_config.rt_logs_dir.exists():
            shutil.rmtree(basic_config.rt_logs_dir)
        os.makedirs(basic_config.rt_logs_dir)

    elif test_type == "TC8":
        if cleanup:
            # clean up TC8 report directory
            if basic_config.TC8_reports_dir.exists():
                shutil.rmtree(basic_config.TC8_reports_dir)

        # create report directory if it doesn't exist already
        os.makedirs(basic_config.TC8_reports_dir, exist_ok=True)

        # clean up and re-create TC8 logs folder in any case
        if basic_config.TC8_logs_dir.exists():
            shutil.rmtree(basic_config.TC8_logs_dir)
        os.makedirs(basic_config.TC8_logs_dir)

    else:
        raise Exception('No known test_type found')


@pytest.fixture(name="xfailed_extension")
def fixture_xfailed_extension():
    '''
    This returns the extension for the reports of xfailed tests.
    Rationale is to not make pipeline fail for xfailed tests.
    '''
    return 'xfailxml'
