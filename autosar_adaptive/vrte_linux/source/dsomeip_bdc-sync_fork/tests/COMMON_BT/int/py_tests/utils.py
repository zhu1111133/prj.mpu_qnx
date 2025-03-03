
from pytatoo import App, AppConfig, AppState, MachineClient
import copy
import glob
import logging
import os


def copy_config_flatcfg_files(machine_client: MachineClient, test_name, root_test_location):
    machine_client.execute('mkdir -p /opt/vrte/rb-com/etc/flat-cfg')
    machine_client.execute(
        f"cp /opt/vrte/share/tests/{root_test_location}/{test_name}/flatcfg/* /opt/vrte/rb-com/etc/flat-cfg")


def checkstatus_someip(line):
    return True


def create_someip_domain_gateway_daemon(machine_client: MachineClient, someip_domain_gateway_config, fs, test_name, root_test_location):
    logger = logging.getLogger(__name__)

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
        someip_domain_gateway_config_tmp)
    someip_domain_gateway_daemon.set_working_dir(
        someip_domain_gateway_daemon.working_dir)
    return someip_domain_gateway_daemon


def create_arapipcd_daemon(machine_client: MachineClient, arapipcd_config):
    arapipcd_daemon = machine_client.create_daemon(arapipcd_config)
    arapipcd_daemon.set_working_dir(arapipcd_daemon.working_dir)
    return arapipcd_daemon

def create_crypto_daemon_daemon(machine_client: MachineClient, crypto_daemon_config):
    crypto_daemon = machine_client.create_daemon(crypto_daemon_config)
    crypto_daemon.set_working_dir(crypto_daemon.working_dir)
    return crypto_daemon


def create_app(machine_client: MachineClient, test_name, root_test_location, fs, app_name, gtest=False, report_extension='xml', index=""):
    app_config = AppConfig(
        src_path=f"_bin/share/tests/{root_test_location}/{test_name}/bin/{fs}/{app_name}",
        tgt_path=f"/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}",
        exe_path=f"/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}/{app_name}",
        name=f"{app_name}",
        env={
            'LD_LIBRARY_PATH': '/opt/vrte/lib',
            'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-com/etc/flat-cfg'
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )

    if gtest:
        app_config.args = {
            f'--gtest_output="xml:/opt/vrte/share/tests/{root_test_location}/results/{test_name}_[{app_name}]_report{index}.{report_extension}"'}

    app = machine_client.create_app(app_config)
    return app


def find_app_names(test_name, root_test_location, fs):
    tmp_paths = glob.glob(
        f"_bin/share/tests/{root_test_location}/{test_name}/bin/{fs}/*")
    app_paths = [p for p in tmp_paths if not os.path.isdir(p)]
    app_names = [os.path.basename(p) for p in app_paths]
    return app_names


def collect_futures_from_test_apps(test_apps):
    futures = list()
    for app in test_apps:
        futures.append(app.future)
    return futures
