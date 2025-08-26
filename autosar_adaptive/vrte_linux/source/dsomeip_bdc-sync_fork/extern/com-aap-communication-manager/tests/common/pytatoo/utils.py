
from pytatoo import App, AppConfig, AppState, MachineClient
import copy
import glob
import logging
import os

logger = logging.getLogger(__name__)


def copy_config_flatcfg_files(machine_client: MachineClient, test_name, root_test_location, fs=''):
    machine_client.execute('mkdir -p /opt/vrte/rb-com/etc/flat-cfg')
    machine_client.execute(
        f"cp /opt/vrte/share/tests/{root_test_location}/{test_name}/flatcfg/* /opt/vrte/rb-com/etc/flat-cfg")
    # in case of using different flatcfg files for different machines
    if fs and os.path.exists(f"_bin/share/tests/{root_test_location}/{test_name}/bin/{fs}/flatcfg"):
        machine_client.execute(
            f"cp /opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}/flatcfg/* /opt/vrte/rb-com/etc/flat-cfg")


def checkstatus_someip(line):
    return True


def create_someip_domain_gateway_daemon(machine_client: MachineClient, someip_domain_gateway_config, test_name, root_test_location, use_mock_someip = False):
    someip_domain_gateway_config_tmp: AppConfig = copy.deepcopy(
        someip_domain_gateway_config)
    someip_domain_gateway_config_tmp.name = f"{machine_client.name}/{someip_domain_gateway_config_tmp.name}"

    if use_mock_someip:
        someip_domain_gateway_config_tmp.env['LD_PRELOAD']="/opt/vrte/lib/libsomeip_mock_server.so"
    else:
        # due to different naming conventions, find test specific someip config file
        someip_conf_path = glob.glob(
            f"_bin/share/tests/{root_test_location}/{test_name}/bin/{machine_client.name}/config/Machine*.json")
        try:
            someip_conf_name = os.path.basename(someip_conf_path[0])
        except IndexError:
            logger.error("No someip configuration file found")

        someip_domain_gateway_config_tmp.env[
            'DSOMEIP_CONFIGURATION'] = f"/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{machine_client.name}/config/{someip_conf_name}"
    

    someip_domain_gateway_daemon = machine_client.create_daemon(
        someip_domain_gateway_config_tmp)
    someip_domain_gateway_daemon.set_working_dir(
        someip_domain_gateway_daemon.working_dir)
    return someip_domain_gateway_daemon


def create_crypto_daemon_daemon(machine_client: MachineClient, crypto_daemon_config):
    crypto_daemon = machine_client.create_daemon(crypto_daemon_config)
    crypto_daemon.set_working_dir(crypto_daemon.working_dir)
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
    scapy_app.set_working_dir(working_dir)
    return scapy_app


def find_app_names(test_name, root_test_location, fs):
    tmp_paths = glob.glob(
        f"_bin/share/tests/{root_test_location}/{test_name}/bin/{fs}/*")
    app_paths = [p for p in tmp_paths if not os.path.isdir(p)]
    app_names = [os.path.basename(p) for p in app_paths]
    return app_names


def create_app(machine_client: MachineClient, test_name, root_test_location, app_name, gtest=False, benchmark=False, extra_env={}, report_extension='xml', index=""):
    env = {
        'LD_LIBRARY_PATH': '/opt/vrte/lib',
        'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-com/etc/flat-cfg',
        **extra_env
    }
    app_config = AppConfig(
        src_path=f"_bin/share/tests/{root_test_location}/{test_name}/bin/{machine_client.name}/{app_name}",
        tgt_path=f"/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{machine_client.name}",
        exe_path=f"/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{machine_client.name}/{app_name}",
        name=f"{machine_client.name}/{app_name}",
        env=env,
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )

    if gtest:
        app_config.args = {
            f'--gtest_output="xml:/opt/vrte/share/tests/{root_test_location}/results/{test_name}_[{app_name}]_report{index}.{report_extension}"'}
    if benchmark:
        app_config.args = {
            f'--benchmark_out_format=csv --benchmark_out="/opt/vrte/share/tests/{root_test_location}/results/{test_name}_{app_name}_benchmark.csv"'}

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
