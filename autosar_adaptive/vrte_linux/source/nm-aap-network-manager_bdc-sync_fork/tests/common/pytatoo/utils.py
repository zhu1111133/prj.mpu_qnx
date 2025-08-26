
from pytatoo import App, AppConfig, AppState, MachineClient
import copy
import glob
import logging
import os
from pathlib import Path

logger = logging.getLogger(__name__)


def copy_config_flatcfg_files(machine_client: MachineClient, test_name, root_test_location):
    machine_client.execute('mkdir -p /opt/vrte/rb-nm/etc/flat-cfg')
    # copy for nm config flatcfg file
    # must be generated and installed flatcfg in CMakeLists.txt per BT
#    machine_client.execute(
#        f"cp /opt/vrte/share/tests/{root_test_location}/{test_name}/flatcfg/* /opt/vrte/rb-nm/etc/flat-cfg")
    # copy for log flatcfg file
    machine_client.execute(
        f"cp /opt/vrte/share/tests/flatcfg/log_generic_process__SWCL_flatcfg.bin /opt/vrte/rb-nm/etc/flat-cfg")


def create_nm_daemon(machine_client: MachineClient, nm_config, fs, test_name, root_test_location):
    nm_config_tmp: AppConfig = copy.deepcopy(nm_config)

    if test_name == 'BT_NmSetFatal_UnsetEnv_BT':
        tgt_bin_dir = '/opt/vrte/bin'
        nm_config_unsetenv = AppConfig(
            src_path=str(Path('_bin')/'nm-network-manager'/'bin'/'rb-nm'),
            tgt_path=tgt_bin_dir,
            exe_path=f'{tgt_bin_dir}/rb-nm',
            name='rb-nm',
            env={
                'LD_LIBRARY_PATH': '/opt/vrte/lib:/lib:/usr/lib:/usr/local/lib',
                'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-nm/etc/flat-cfg',
                'PROCESSIDENTIFIER': 'rb_nm',
            },
            pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
        )
        nm_daemon = machine_client.create_daemon(nm_config_unsetenv)
        nm_daemon.set_working_dir(nm_daemon.working_dir)
        return nm_daemon
    elif test_name == 'BT_NmSetFatal_NoConfigFile_BT':
        nm_config_tmp.env[
            'NM_CONFIGURATION'] = f'/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}/config/xx_nm_config.json'
    else:
        nm_config_tmp.env[
            'NM_CONFIGURATION'] = f'/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}/config/nm_config.json'

    nm_daemon = machine_client.create_daemon(nm_config_tmp)
    nm_daemon.set_working_dir(nm_daemon.working_dir)
    return nm_daemon


def find_app_names(test_name, root_test_location, fs):
    tmp_paths = glob.glob(
        f"_bin/share/tests/{root_test_location}/{test_name}/bin/{fs}/*")
    app_paths = [p for p in tmp_paths if not os.path.isdir(p)]
    app_names = [os.path.basename(p) for p in app_paths]
    return app_names


def create_app(machine_client: MachineClient, test_name, root_test_location, fs, app_name, gtest=False, extra_env={}, report_extension='xml', index=""):
    env = {
        'LD_LIBRARY_PATH': '/opt/vrte/lib',
        'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-nm/etc/flat-cfg',
        **extra_env
    }
    app_config = AppConfig(
        src_path=f"_bin/share/tests/{root_test_location}/{test_name}/bin/{fs}/{app_name}",
        tgt_path=f"/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}",
        exe_path=f"/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}/{app_name}",
        name=f"{app_name}",
        env=env,
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )

    if gtest:
        app_config.args = {
            f'--gtest_output="xml:/opt/vrte/share/tests/{root_test_location}/results/{test_name}_test_result{index}.{report_extension}"'}

    app = machine_client.create_app(app_config)
    return app


def create_ct_app(machine_client: MachineClient, test_name, root_test_location, fs, app_name, gtest=False, extra_env={}, report_extension='xml', index=""):
    ct_config = AppConfig(
        src_path=f"_bin/share/tests/{root_test_location}/{test_name}/bin/{fs}/{app_name}",
        tgt_path=f"/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}",
        exe_path=f"/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}/{app_name}",
        name=f"{app_name}",
        env={
            'LD_LIBRARY_PATH': '/opt/vrte/lib:/lib:/usr/lib:/usr/local/lib',
            'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-nm/etc/flat-cfg',
            'PROCESSIDENTIFIER': 'rb_nm',
            'NM_CONFIGURATION': f'/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}/config/nm_config.json'
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )
    if gtest:
        ct_config.args = {
            f'--gtest_output="xml:/opt/vrte/share/tests/{root_test_location}/results/{test_name}_test_result{index}.{report_extension}"'}

    app = machine_client.create_app(ct_config)
    return app


def keep_existing(test_list, host_base_path):
    '''
    Filter non-existing tests in the list.
    '''
    return [test_name for test_name in test_list if os.path.exists(os.path.join(host_base_path, test_name))]
