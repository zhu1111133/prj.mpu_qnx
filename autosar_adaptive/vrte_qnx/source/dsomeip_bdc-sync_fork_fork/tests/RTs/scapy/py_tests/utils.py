import glob
import os
from pytatoo.target import App, AppConfig
from pytatoo.target.machine_client import MachineClient
import signal
from pathlib import Path
import time
import copy
import logging


logger = logging.getLogger(__name__)


def copy_config_flatcfg_files(machine_client: MachineClient, test_name, root_test_location):
    machine_client.execute('mkdir -p /opt/vrte/rb-com/etc/flat-cfg')
    machine_client.execute(
        f"cp -r /opt/vrte/share/tests/{root_test_location}/{test_name}/flatcfg/* /opt/vrte/rb-com/etc/flat-cfg")
    machine_client.execute(
        f"cp /opt/vrte/bin/flatcfg/comclient_com_sipgateway__SWCL_1_flatcfg.bin /opt/vrte/rb-com/etc/flat-cfg/gateway/")

    file_path = 'tests/copy_log_bin.sh'
    try:
        with open(file_path, 'r') as file:
            # Read the entire content of the file
            command = file.read()
            # Copy the log bin in every folder
            machine_client.execute(command)

    except FileNotFoundError:
        print(f"Error: The file '{file_path}' was not found.")
    except IOError as e:
        print(f"Error: Unable to read the file '{file_path}'. {e}")
    except Exception as e:
        print(f"An unexpected error occurred: {e}")
        
    # Add read rights for others and group
    machine_client.execute(f"chmod -R og+r /opt/vrte/rb-com/etc/flat-cfg")


def checkstatus_radar(line):
    return True


def create_radar_app(machine_client_fs: MachineClient, fs, test_name, root_test_location):
    radar_config = AppConfig(
        src_path=Path('_bin')/'share'/'tests'/root_test_location /
        test_name/'bin'/fs/f'{test_name}_Radar_RTs',
        tgt_path=f'/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}',
        exe_path=f'/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}/{test_name}_Radar_RTs',
        name='radar',
        env={
            'LD_LIBRARY_PATH': '/opt/vrte/lib', 'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-com/etc/flat-cfg/process_radar_app1', 'PROCESSIDENTIFIER': 'radar'

        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )
    radar_app = machine_client_fs.create_app(radar_config)
    return radar_app


def create_radar_app2(machine_client_fs: MachineClient, fs, test_name, root_test_location):
    radar_config = AppConfig(
        src_path=Path('_bin')/'share'/'tests'/root_test_location /
        test_name/'bin'/fs/f'{test_name}_Radar2_RTs',
        tgt_path=f'/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}',
        exe_path=f'/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}/{test_name}_Radar2_RTs',
        name='radar2',
        env={
            'LD_LIBRARY_PATH': '/opt/vrte/lib', 'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-com/etc/flat-cfg/process_radar_app2', 'PROCESSIDENTIFIER': 'radar2'

        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )
    radar_app = machine_client_fs.create_app(radar_config)
    return radar_app


def checkstatus_fusion(line):
    return True


def create_fusion_app(machine_client_fs: MachineClient, fs, test_name, root_test_location):
    fusion_config = AppConfig(
        src_path=Path('_bin')/'share'/'tests'/root_test_location /
        test_name/'bin'/fs/f'{test_name}_Fusion_RTs',
        tgt_path=f'/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}',
        exe_path=f'/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}/{test_name}_Fusion_RTs',
        name='fusion',
        env={
            'LD_LIBRARY_PATH': '/opt/vrte/lib', 'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-com/etc/flat-cfg/process_fusion_app1', 'PROCESSIDENTIFIER': 'fusion'
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )
    fusion_app = machine_client_fs.create_app(fusion_config)
    return fusion_app

def create_fusion_app2(machine_client_fs: MachineClient, fs, test_name, root_test_location):
    fusion_config = AppConfig(
        src_path=Path('_bin')/'share'/'tests'/root_test_location /
        test_name/'bin'/fs/f'{test_name}_Fusion2_RTs',
        tgt_path=f'/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}',
        exe_path=f'/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}/{test_name}_Fusion2_RTs',
        name=f'fusion2',
        env={
            f'LD_LIBRARY_PATH': '/opt/vrte/lib', 'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-com/etc/flat-cfg/process_fusion_app2', 'PROCESSIDENTIFIER': 'fusion2'
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )
    fusion_app = machine_client_fs.create_app(fusion_config)
    return fusion_app


def checkstatus_someip(line):
    return True


def create_someip_domain_gateway_daemon(machine_client: MachineClient, someip_domain_gateway_config, fs, ma, test_name, root_test_location):
    someip_domain_gateway_config_tmp: AppConfig = copy.deepcopy(
        someip_domain_gateway_config)

    # due to different naming conventions, find test specific someip config file
    someip_conf_path = glob.glob(
        f"_bin/share/tests/{root_test_location}/{test_name}/bin/{fs}/config/Machine*.json")
    try:
        someip_conf_name = os.path.basename(someip_conf_path[0])
    except IndexError:
        logger.error("No someip configuration file found")

    someip_domain_gateway_config_tmp.env[
        'DSOMEIP_CONFIGURATION'] = f"/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}/config/{someip_conf_name}"
    someip_domain_gateway_daemon = machine_client.create_daemon(
        someip_domain_gateway_config_tmp
    )
    return someip_domain_gateway_daemon


def kill_apps_and_someip_domain_gateway_daemon(machine_client: MachineClient, someip_domain_gateway_config: AppConfig):
    machine_client.kill_all_apps(signal=signal.SIGKILL)
    for daemon in machine_client.daemons:
        if daemon.name == someip_domain_gateway_config.name:
            daemon.kill(signal=signal.SIGKILL)
    time.sleep(1)

def create_crypto_daemon_daemon(machine_client: MachineClient, crypto_daemon_config):
    crypto_daemon = machine_client.create_daemon(crypto_daemon_config)
    return crypto_daemon

def create_scapy_app(machine_client: MachineClient, working_dir, test_report_xml):
    scapy_app_config = AppConfig(
        exe_path='/usr/bin/pytest',
        name='pytest',
        args=[
            #           '-k', '"not log and not net_delay"', # Filtering disabled as we may have log-based test for error-logging requirements.
            '-p no:cacheprovider',
            '-v',
            '-s',
            f'--junitxml="{test_report_xml}"'
        ],
        env={
            'PYTHONUNBUFFERED': '1',
            'PYTHONPATH': '/opt/scapy_utils'
        }
    )
    scapy_app: App = machine_client.create_app(scapy_app_config)
    scapy_app.working_dir = Path(working_dir)
    return scapy_app


def find_app_names(test_name, root_test_location, fs):
    tmp_paths = glob.glob(
        f"_bin/share/tests/{root_test_location}/{test_name}/bin/{fs}/*")
    app_paths = [p for p in tmp_paths if not os.path.isdir(p)]
    app_names = [os.path.basename(p) for p in app_paths]
    return app_names


def create_app(machine_client: MachineClient, test_name, root_test_location, fs, app_name, gtest=False, report_extension='xml', index=""):
    app_config = AppConfig(
        src_path=f"_bin/share/tests/{root_test_location}/{test_name}/bin/{fs}/{app_name}",
        tgt_path=f"/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}",
        exe_path=f"/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}/{app_name}",
        name=f"{app_name}",
        env={
            'LD_LIBRARY_PATH': '/opt/vrte/lib', 
            'ECUCFG_ENV_VAR_ROOTFOLDER': f'/opt/vrte/rb-com/etc/flat-cfg/{app_name.lower()}'
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )

    if gtest:
        app_config.args = {
            f'--gtest_output="xml:/opt/vrte/results/{test_name}_[{app_name}]_report{index}.{report_extension}"'}

    app = machine_client.create_app(app_config)
    return app


def collect_futures_from_test_apps(test_apps):
    futures = list()
    for app in test_apps:
        futures.append(app.future)
    return futures


def keep_existing(test_list, host_base_path):
    '''
    Filter non-existing tests in the list.
    '''
    return [test_name for test_name in test_list if os.path.exists(os.path.join(host_base_path, test_name))]
