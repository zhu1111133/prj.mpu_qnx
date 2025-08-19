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

""" Component test executor. """

import shutil
from pathlib import Path, PosixPath
from typing import Dict, List, Tuple

import pytatoo
import pytest


@pytest.mark.usefixtures('start_pipcd')
def test_runner_component(get_ssh, get_ct, basic_config):
    """Run all component tests on the target."""
    # Path configuration
    ct_local_dir : Path = Path('_bin/tests/phm/component')
    ct_target_dir : PosixPath = PosixPath('/opt/vrte/tests/phm/component/')
    ct_target_config_dir : PosixPath = ct_target_dir.joinpath('etc/ecu-cfg/')
    ct_report_dir : Path = basic_config.ct_reports_dir

    assert ct_local_dir.exists()
    assert ct_report_dir.exists()

    cts : Tuple[str, List[Dict]]= [
        ('Daemon', [
            {'ECUCFG_ENV_VAR_ROOTFOLDER': str(ct_target_config_dir.joinpath('daemon'))},
            ]),
        ('Factory', [
            {'ECUCFG_ENV_VAR_ROOTFOLDER': str(ct_target_config_dir.joinpath('factory'))},
            ]),
        ('InterfaceApplication', []),
        ('InterfaceApplication_ACL', []),
        ('InterfaceEXM', []),
        ('Ipc', []),
        ('Logging', [
            {'ECUCFG_ENV_VAR_ROOTFOLDER': str(ct_target_config_dir.joinpath('logging'))},
            ]),
        ('PhmLib', [
            {'ECUCFG_ENV_VAR_ROOTFOLDER': str(ct_target_config_dir.joinpath('phmlib'))},
            ]),
        ('Recovery', [
            {'PROCESSIDENTIFIER': 'rb_phmd'},
            {'ECUCFG_ENV_VAR_ROOTFOLDER': str(ct_target_config_dir.joinpath('recovery'))},
            ]),
        ('RecoveryNotification', [
            {'PROCESSIDENTIFIER': 'rb_phmd'},
            {'ECUCFG_ENV_VAR_ROOTFOLDER': str(ct_target_config_dir.joinpath('recovery'))},
            ]),
        ('Supervision', []),
        ('Timer', []),
    ]

    if get_ct is not None:
        ct_local = Path(ct_local_dir).joinpath(f'{get_ct}_SCT')
        if not ct_local.exists():
            pytest.fail(f'Component test {ct_local} does not exist')
        for ct in cts:
            if get_ct == ct[0]:
                cts = [ct]
                break
        pytatoo.FsRemoteScp(get_ssh).upload(ct_local, ct_target_dir)

    executor: pytatoo.RemoteTestExecutor = pytatoo.RemoteTestExecutor(get_ssh)
    for ct in cts:
        name = ct[0] + '_SCT'
        env_vars = ct[1]
        env_vars.append({'LD_LIBRARY_PATH': '$LD_LIBRARY_PATH:/opt/vrte/lib'})
        test_config = pytatoo.GoogleTestProcessConfiguration(
            executable_path=ct_target_dir.joinpath(name),
            name=name,
            local_report_path=ct_report_dir)
        for env_var in env_vars:
            for key, value in env_var.items():
                test_config.set_environment_variable(name=key, value=value)
        test_config.log_stdout = True
        test_config.log_path_stdout = ct_report_dir.joinpath(name).joinpath(f'{name}.log')
        test = pytatoo.RemoteTest(name=name, executable_process_configuration=test_config)
        executor.add_test(test)
    try:
        executor.run_tests(raise_on_failed_tests=True)
    except RuntimeError as e:
        pytest.fail(f'Component tests execution failed: {e}')

    # Workaround for xml download
        # The RemoteTestExecutor xml download path is correct from:
        # from: <local_report_path>/<name>/<executable_path.parent>/<name>.xml
        # to:   <local_report_path>/<name>/<name>.xml
    for ct in cts:
        name = ct[0] + '_SCT'
        xml_report = ct_report_dir.joinpath(name).joinpath(str(ct_target_dir)[1:]).joinpath(name + '.xml')
        if xml_report.exists():
            xml_destination = ct_report_dir.joinpath(name).joinpath(name + '.xml')
            shutil.move(xml_report, xml_destination)
