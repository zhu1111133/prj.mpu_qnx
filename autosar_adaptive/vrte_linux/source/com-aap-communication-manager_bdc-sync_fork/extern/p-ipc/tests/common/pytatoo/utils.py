
from pytatoo import App, AppConfig, AppState, MachineClient
import glob
import logging
import os


def create_pipcd_daemon(machine_client: MachineClient, pipcd_config):
    """Adds a pipcd daemon to the given 'machine_client' using the 'pipcd_config' fixture"""

    pipcd_daemon = machine_client.create_daemon(pipcd_config)
    pipcd_daemon.set_working_dir(pipcd_daemon.working_dir)
    return pipcd_daemon

def create_app_config(test_name, root_test_location, app_name, gtest=False) -> AppConfig:
    """
    Create a config for an app.

    The returned app config is configured by the given paths and names. If the optional 'gtest' parameter
    is set to true, this app is considered a googletest app and will therefore have an
    additional argument to generate a xml report at the desired location with the desired name.
    """

    app_config = AppConfig(
        src_path=f"_bin/{root_test_location}/{test_name}/{app_name}",
        tgt_path=f"/opt/vrte/{root_test_location}/{test_name}",
        exe_path=f"/opt/vrte/{root_test_location}/{test_name}/{app_name}",
        name=f"{app_name}",
        env={
            'LD_LIBRARY_PATH': '/opt/vrte/lib', 'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-com/etc/ecu-cfg'
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )

    if gtest is True:
        app_config.args = {
            f'--gtest_output="xml:/opt/vrte/{root_test_location}/results/{test_name}_[{app_name}]_report.xml"'}

    return app_config


def find_app_names(test_name, root_test_location):
    """Finds and returns a lit of all app names at '_bin/<root_test_location>/<test_name>'"""

    tmp_paths = glob.glob(
        f"_bin/{root_test_location}/{test_name}/*")
    app_paths = [p for p in tmp_paths if not os.path.isdir(p)]
    app_names = [os.path.basename(p) for p in app_paths]
    return app_names


def collect_futures_from_test_apps(test_apps):
    """Collects the app.future of all 'test_apps' and returns them in a list"""
    
    futures = list()
    for app in test_apps:
        futures.append(app.future)
    return futures
