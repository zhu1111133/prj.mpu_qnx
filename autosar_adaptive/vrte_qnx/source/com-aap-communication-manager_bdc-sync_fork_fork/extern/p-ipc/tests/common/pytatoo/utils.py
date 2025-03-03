from pytatoo.target.app_config import AppConfig
from pytatoo.target.machine_client import MachineClient
import glob
import os
import sys
from typing import List
from pathlib import Path


def create_app_config(
    test_name: str, root_test_location, app_name, gtest=False
) -> AppConfig:
    """
    Create a config for an app.

    The returned app config is configured by the given paths and names. If the optional 'gtest' parameter
    is set to True, this app is considered a googletest app and will therefore have an
    additional argument to generate a xml report at the desired location with the desired name.

    :param test_name: Name of the current test which is executed.
    :param root_test_location: Part of the location where the test is installed.
    :param app_name: Name of the application a config shall be created for.
    :param gtest: Boolean flag if the app is a gtest application.
    :return: AppConfig for the given application.
    """

    app_config = AppConfig(
        src_path=f"_bin/tests/{root_test_location}/{test_name}/{app_name}",
        tgt_path=f"/opt/vrte/tests/{root_test_location}/{test_name}",
        exe_path=f"/opt/vrte/tests/{root_test_location}/{test_name}/{app_name}",
        name=f"{app_name}",
        env={
            "LD_LIBRARY_PATH": "/opt/vrte/lib",
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh",
    )

    if gtest is True:
        app_config.args = {
            f'--gtest_output="xml:/opt/vrte/tests/{root_test_location}/results/{test_name}_[{app_name}]_report.xml"'
        }

    return app_config


def find_app_names(test_name: str, root_test_location: Path) -> List[str]:
    """
    Find and return a list of all app names at '_bin/<root_test_location>/<test_name>'

    :param test_name: Name of the current test which is executed.
    :param root_test_location: Part of the location where the test is installed.
    :return: List of applications for the given test at the given location.
    """

    tmp_paths: List[str] = glob.glob(f"_bin/tests/{root_test_location}/{test_name}/*")
    app_paths: List[str] = [p for p in tmp_paths if not os.path.isdir(p)]
    app_names: List[str] = [os.path.basename(p) for p in app_paths]
    return app_names


def keep_existing(test_list: List[str], host_base_path: Path) -> List[str]:
    """
    Filter out tests for which no folder with the same name as the test exists at host_base_path.

    :param test_list: A list of test names to be filtered.
    :param host_base_path: Base path to look for folders with the same name as the test.
    :return: List of tests which actually exist.
    """
    return [
        test_name
        for test_name in test_list
        if os.path.exists(host_base_path.joinpath(test_name))
    ]


def specify_variant_store(store_path: str) -> None:
    """Add the variant store to the program arguments if not already present."""
    if "-s" not in sys.argv and "--variant-store" not in sys.argv:
        sys.argv.insert(1, "--variant-store")
        sys.argv.insert(2, store_path)
