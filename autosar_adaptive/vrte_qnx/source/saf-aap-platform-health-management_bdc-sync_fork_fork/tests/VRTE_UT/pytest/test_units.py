# ===================================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------------
# @copyright (c) 2022 - 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# ===================================================================================

""" Unit test executor. """

import logging
import shutil
from pathlib import Path, PosixPath
from typing import List

import pytatoo
import pytest


def run_tests(uts, ssh:pytatoo.SshClient, target_dir:PosixPath, report_dir: Path):
    """Run all unit tests in parallel buckets on the target.

    Args:
        uts: Path list of unit test executables.
        ssh: SSH client.
        target_dir: Target directory where the unit tests are located.
        report_dir: Local directory where the reports are stored.
    """
    executor: pytatoo.RemoteTestExecutor = pytatoo.RemoteTestExecutor(ssh)
    for ut in uts:
        test_config = pytatoo.GoogleTestProcessConfiguration(
            executable_path=target_dir.joinpath(ut.name),
            name=ut.name,
            environment_variables={'LD_LIBRARY_PATH': '$LD_LIBRARY_PATH:/opt/vrte/lib'},
            local_report_path=report_dir)
        test_config.log_stdout = True
        test_config.log_path_stdout = report_dir.joinpath(ut.name).joinpath(f'{ut.name}.log')
        test = pytatoo.RemoteTest(name=ut.name, executable_process_configuration=test_config)
        executor.add_test(test)
    executor.shuffle_tests_to_buckets(max_buckets=4)
    try:
        executor.run_tests(raise_on_failed_tests=True)
    except RuntimeError as e:
        pytest.fail(f'Unit tests execution failed: {e}')

    # Workaround for xml download
        # The RemoteTestExecutor xml download path is correct from:
        # from: <local_report_path>/<name>/<executable_path.parent>/<name>.xml
        # to:   <local_report_path>/<name>/<name>.xml
    for ut in uts:
        xml_report = report_dir.joinpath(ut.name).joinpath(str(target_dir)[1:]).joinpath(ut.name + '.xml')
        if xml_report.exists():
            xml_destination = report_dir.joinpath(ut.name).joinpath(ut.name + '.xml')
            shutil.move(xml_report, xml_destination)

    # Workaround for single MON.txt download
    # The RemoteTestExecutor expects MON.txt per UT, which needs to be merged by ara-dev tooling (not yet rolled out).
    # In the current state a single MON.txt is appended on the target.
    mon_txt: PosixPath = target_dir.joinpath('MON.txt')
    try:
        pytatoo.FsRemoteScp(ssh).download(mon_txt,  report_dir)
    except FileNotFoundError:
        logging.getLogger().warning('MON.txt not found on target: %s', mon_txt)

def test_runner_unit(get_ssh, get_ut, basic_config):
    """Run all unit tests in parallel buckets on the target."""

    # Path configuration
    ut_local_dir : Path = Path('_bin/tests/phm/unit')
    ut_target_dir : PosixPath = PosixPath('/opt/vrte/share/test/ut/')
    ut_report_dir : Path = basic_config.ut_reports_dir

    assert ut_local_dir.exists()
    assert ut_report_dir.exists()

    uts : List[Path] = []
    if get_ut is None:
        uts : List[Path] = list(Path.cwd().glob(str(ut_local_dir) + '/*_UT'))
    else:
        ut = Path(ut_local_dir).joinpath(f'{get_ut}_UT')
        if not ut.exists():
            pytest.fail(f'Unit test {ut} does not exist')
        uts : List[Path] = [ut]
        pytatoo.FsRemoteScp(get_ssh).upload(ut, ut_target_dir)

    run_tests(uts, get_ssh, ut_target_dir, ut_report_dir)
