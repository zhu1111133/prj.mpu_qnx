""" Setup test framework """
#!/usr/bin/env python3
# copyright 2022 Robert Bosch GmbH. All rights reserved.
#
# precondition: primary packages are build with conan

import os
import shutil
import argparse
import logging
import glob
import subprocess
import re

from pathlib import Path
from typing import List
from pytatoo.util import Util

LOGGER: logging.Logger = logging.getLogger(__name__)


def find_repo_root(path: str) -> str:
    """
    Find the root of a git repository by searching for ".git" in parent directories

    :param str path: absolute path to start searching from
    """
    for i in Path(path).parents:
        git_dir = i.joinpath(".git")
        if git_dir.exists():
            return i

    return ""


def prepare_ut(args: argparse.Namespace, path: Path = Path.cwd()):
    """ Prepare UTs """

    # TODO: ut_dir should be in _bin - this seems to be caused by not having a variant picked up. Once the host variant
    # is available, we should be able to swap "package" -> "_bin", as that's where the installed files will be.
    # Create UT install directory
    ut_dir: Path = path.joinpath("package", "share", "test", "VRTE_UT")
    ut_install_dir = os.path.join(find_repo_root(os.getcwd()), "_ut")
    Util.create_directory(ut_install_dir)

    # copy UTs
    Util.copy(ut_dir, ut_install_dir)

    # copy target run scripts
    Util.copy(path.joinpath("tests", "VRTE_UT",
                            "scripts", "run_batch.sh"), ut_install_dir)

    # copy UT test execution entry point script
    Util.copy(path.joinpath("tests", "scripts", "run.py"), ut_install_dir)


def prepare_sct(args: argparse.Namespace, path: Path = Path.cwd()):
    """ Prepare SCTs """

    # TODO: sct_dir should be in _bin
    # Create SCT install directory
    sct_dir: Path = path.joinpath("package", "share", "test", "VRTE_SCT")
    sct_install_dir = os.path.join(find_repo_root(os.getcwd()), "_ct")
    Util.create_directory(sct_install_dir)

    # copy SCTs
    Util.copy(sct_dir, sct_install_dir)

    # copy SCT test execution entry point script
    Util.copy(path.joinpath("tests", "scripts", "run.py"), sct_install_dir)


def prepare_bt(args: argparse.Namespace, path: Path = Path.cwd()):
    """ Prepare BTs """

    # TODO: bt_dir should be in _bin
    # Create BT install directory
    bt_dir: Path = path.joinpath("package", "share", "test", "VRTE_BT")
    bt_install_dir = os.path.join(find_repo_root(os.getcwd()), "_bt")
    Util.create_directory(bt_install_dir)

    # copy BTs
    Util.copy(bt_dir, bt_install_dir)

    # copy BT test execution entry point script
    Util.copy(path.joinpath("tests", "scripts", "run.py"), bt_install_dir)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument(
        "-v",
        "--verbose",
        action="store_true",
        help="Enable verbose output"
    )

    parser.add_argument(
        '-t',
        '--type',
        choices=['ut', 'bt', 'sct'],
        help='type of tests to execute'
    )

    args = parser.parse_args()

    logging.basicConfig(
        level=logging.INFO, format="%(asctime)s [%(levelname)-5s] %(name)s %(message)s"
    )

    if args.verbose:
        LOGGER.setLevel(logging.DEBUG)
        LOGGER.debug("Enabled debug logging")

    if args.type in ['all', 'ut']:
        prepare_ut(args)

    if args.type in ['all', 'sct']:
        prepare_sct(args)

    if args.type in ['all', 'bt']:
        prepare_bt(args)
