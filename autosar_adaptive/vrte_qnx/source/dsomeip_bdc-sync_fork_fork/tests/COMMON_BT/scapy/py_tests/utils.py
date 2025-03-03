from collections import namedtuple
import glob
import os
from typing import NamedTuple
from pytatoo.target import App, AppConfig
from pytatoo.target.machine_client import MachineClient
import signal
from pathlib import Path
import time
import copy
import logging
from ..common_utils import *

SSH_IGNORE_KEY = '-o StrictHostKeyChecking=no -o UserKnownHostsFile=/dev/null'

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
        test_name/'bin'/fs/f'{test_name}_Radar_BTs_DSOMEIP',
        tgt_path=f'/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}',
        exe_path=f'/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}/{test_name}_Radar_BTs_DSOMEIP',
        name='radar',
        env={
            'LD_LIBRARY_PATH': '/opt/vrte/lib', 'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-com/etc/flat-cfg/process_radar_app', 'PROCESSIDENTIFIER': 'radar'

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
        test_name/'bin'/fs/f'{test_name}_Fusion_BTs_DSOMEIP',
        tgt_path=f'/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}',
        exe_path=f'/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}/{test_name}_Fusion_BTs_DSOMEIP',
        name='fusion',
        env={
            'LD_LIBRARY_PATH': '/opt/vrte/lib', 'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-com/etc/flat-cfg/process_fusion_app', 'PROCESSIDENTIFIER': 'fusion'
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )
    fusion_app = machine_client_fs.create_app(fusion_config)
    return fusion_app


def create_fusion_app2(machine_client_fs: MachineClient, fs, test_name, root_test_location):
    fusion_config = AppConfig(
        src_path=Path('_bin')/'share'/'tests'/root_test_location /
        test_name/'bin'/fs/f'{test_name}_Fusion2_BTs_DSOMEIP',
        tgt_path=f'/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}',
        exe_path=f'/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}/{test_name}_Fusion2_BTs_DSOMEIP',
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
    if get_os_info(machine_client).name == 'QNX':
        someip_domain_gateway_config_tmp.env[
            'LD_PRELOAD'] = "/opt/vrte/lib/liballochook.so"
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


def download_and_validate_cpu_meter_files(source_file, test_name, port, os_name):
    target_dir = Path
    root_dir = Path.cwd()
    bt_reports_dir = root_dir.joinpath("_test_reports", "_bt_reports")
    ct_reports_dir = root_dir.joinpath("_test_reports", "_ct_reports")
    test_type = None
    if test_name.lower()[:2:] == 'bt':
        test_type = "Binary"
    elif test_name.lower()[:2:] == 'ct':
        test_type = "Component"
    else:
        raise Exception('No known test_type found')

    if test_type == "Binary":
        target_dir = bt_reports_dir
    elif test_type == "Component":
        target_dir = ct_reports_dir

    target_file = f'{test_name}_on_{port}_cpu_load_measurements_on_{os_name}.txt'
    logger.info(
        f'Downloading CPU meter stats... Saving to {str(target_dir)}/{str(target_file)}')
    username = 'root'
    remote_host = 'localhost'
    password = 'root'
    try:
        os.system(
            f'! test -f {target_dir}/{target_file} && touch {target_dir}/{target_file}')
        command = f'sshpass -p {password} scp -r -q {SSH_IGNORE_KEY} -P {port} {username}@{remote_host}:{source_file} {target_dir}/{target_file}'
        os.system(command)
        # force remove the existing file so no conflicts will be present in other files
        command = f'sshpass -p {password} {SSH_IGNORE_KEY} -P {port} {username}@{remote_host} "rm -fr /tmp/cpu_load.dat"'
        os.system(command)
        valid = validate_CPU_meter_output(f'{target_dir}/{target_file}')
        if not valid:
            logger.critical(
                'Failed to validate CPU meter files: results are not present in the file as expected')
        else:
            logger.info('CPU and Mem Load Logs : OK')
    except Exception as e:
        logger.critical(f"Failed to download CPU meter files: {str(e)}")
        if str(e).lower() == 'no such file or directory':
            logger.info('CPU load is not enabled in current test!')
