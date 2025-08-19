#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 DENSO CORPORATION. All rights reserved.
# 
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================
from utils import utils
import pytest
import network_settings

@pytest.fixture(name="cpu_load_radar", scope="module")
def fixture_cpu_load_radar():
    c = utils.CPULoadClient(hostname=network_settings.RADAR_IP,
                            username='root',
                            password='root')
    yield c.cpu_load # already created object with ssh client connected
    
@pytest.fixture(name="cpu_load_fusion", scope="module")
def fixture_cpu_load_fusion():
    c = utils.CPULoadClient(hostname=network_settings.FUSION_IP,
                            username='root',
                            password='root')
    yield c.cpu_load # already created object with ssh client connected

    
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