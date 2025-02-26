""" binary test setup """
# precondition: primary packages are build with conan
# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import argparse
import logging
import shutil
import glob
import os
import sys
from pathlib import Path
from typing import List
from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.util import Util
from pytatoo.fs.fs_local import FsLocal
from pytatoo.variant_management import VariantManagement
import re

sys.path.append(str(Path(__file__).resolve().parent.parent.parent.parent))
import conanfile_constants


LOGGER: logging.Logger = logging.getLogger(__name__)


#
# list all conan runtime dependencies needed on the target
#
conan_runtime_dependencies: List[str] = [
    # Build order level 0
    #'vrte_crc_lib/latest@vrte-ci/baselines',
    # Build order level 1
    conanfile_constants.core_types,
    #'safe-json-parser-lib/latest@vrte-ci/baselines',     # <-- downloaded by log-dlt-daemon
    # Build order level 2
    conanfile_constants.flatcfg_lib,
    #'exm-executionclient-lib/latest@vrte-ci/baselines',  # <-- downloaded by log-dlt-daemon
    # Build order level 3
    conanfile_constants.log_cfg_adaptor,
    # Build order level 4
    conanfile_constants.log_dlt_daemon,
    # Build order level 5
    conanfile_constants.log_framework_if,  # <-- downloads also log-framework-core
    #'per-lib/latest@vrte-ci/baselines',
    # Build order level 6
    #'com-communication-manager/latest@vrte-ci/baselines',
    conanfile_constants.googletest_vrte,
]


def assemble_test_image_fs_extra_directory(
    variant_management, test_image_fs_extra_directory
):
    cwd = Path.cwd()

    # coyping all _bin/test/VRTE_QT into _bt_fs_extras with the original directory structure
    (test_image_fs_extra_directory / "tests").mkdir(
        parents=True, exist_ok=True
    )  # create the /opt/vrte/tests folder
    FsLocal.copy(
        cwd / "_bin" / "tests" / "VRTE_QT", test_image_fs_extra_directory / "tests"
    )

    # coyping all _bin/exm-aap-execution-manager into _bt_fs_extras with the original directory structure
    FsLocal.copy(
        cwd / "_bin" / "exm-aap-execution-manager", test_image_fs_extra_directory
    )

    # coyping all _bin/lib into _bt_fs_extras with the original directory structure
    FsLocal.copy(cwd / "_bin" / "lib", test_image_fs_extra_directory)

    # coyping EXM headers from inside _bin/inc into _bt_fs_extras with the original directory structure
    (test_image_fs_extra_directory / "inc" / "config" / "ar-21-11").mkdir(
        parents=True, exist_ok=True
    )  # create the /opt/vrte/inc/config/ar-21-11 folder
    FsLocal.copy(
        cwd / "_bin" / "inc" / "config" / "ar-21-11",
        test_image_fs_extra_directory / "inc" / "config",
    )

    # copying startup script and tests script
    FsLocal.copy(
        cwd
        / "tests"
        / "VRTE_QT"
        / "scripts"
        / variant_management.variant_data.variant
        / variant_management.variant_data.domain
        / "startup_test.sh",
        test_image_fs_extra_directory / "tests" / "VRTE_QT",
    )
    FsLocal.copy(
        cwd
        / "tests"
        / "VRTE_QT"
        / "scripts"
        / variant_management.variant_data.variant
        / variant_management.variant_data.domain
        / "test_mp_QT.sh",
        test_image_fs_extra_directory / "tests" / "VRTE_QT",
    )
    FsLocal.copy(
        cwd
        / "tests"
        / "VRTE_QT"
        / "scripts"
        / variant_management.variant_data.variant
        / variant_management.variant_data.domain
        / "test_daemon_QT.sh",
        test_image_fs_extra_directory / "tests" / "VRTE_QT",
    )


def main():
    """main"""
    print("test-automation-fc-blueprint binary test example")
    print("")

    args: argparse.Namespace = Util.parse_arguments()
    # read variant data
    variant_management: VariantManagement = VariantManagement.instance(
        profiles=Path(args.profiles_path), variant=args.variant, domain=args.domain
    )

    cwd = Path.cwd()

    # create folder containing extra files that shall be stored on the target
    test_image_fs_extra_directory: Path = cwd / "_bt_fs_extra"
    FsLocal.create_directory(test_image_fs_extra_directory)

    # construct target test image object
    target_image_builder: TargetImageBuilder = TargetImageBuilder(
        build_artifact_directory=cwd / "_bt_image",
        filesystem_extra_directory=test_image_fs_extra_directory,  # -> _bt_fs_extra
        additional_packages=conan_runtime_dependencies,  # like ara-log, dlt daemon, etc.
        tool_base_directory=cwd / "_bt_tools",
    )

    if args.command in ["all", "install"]:  # the args.command is "all"
        # install tooling
        LOGGER.info("install tooling")
        target_image_builder.install()

    if args.command in ["all", "image", "image+assembly"]:
        # Build the target test image. Everything which needs to
        # be on the qemu target image has to be copied to the
        # test_image_fs_extra_directory after that target_image_builder.create()
        # can be called.
        LOGGER.info("build target test image")
        assemble_test_image_fs_extra_directory(
            variant_management, test_image_fs_extra_directory
        )
        target_image_builder.create()

    if args.command in ["all", "assembly", "image+assembly"]:
        # Assemble all artifacts needed for the test execution in bt_dir folder.
        # The bt_dir folder can be mounted in the bt docker-image for
        # manual execution of tests.
        LOGGER.info("assemble test artifacts")

        bt_dir = cwd / "_bt"
        bt_dirlog = bt_dir / "QTReports"
        FsLocal.create_directory(bt_dir)
        FsLocal.create_directory(bt_dirlog)

        # store variant data for later use in bt_run.py
        variant_management.store(bt_dir)

        # copy BT test execution entry point script
        FsLocal.copy(cwd / "tests" / "VRTE_QT" / "scripts" / "bt_run.py", bt_dir)
        FsLocal.copy(cwd / "dev" / "bt" / "run" / "bt_run.sh", bt_dir)

        # extract the images produced by JSPL to bt_dir
        target_image_builder.copy_target_image_files(bt_dir)

        ##########################################
        # Alternative 1: Pytest (without fixtures)
        # Simpler approach
        ##########################################
        # qemu_config.json for QEMU startup
        FsLocal.copy(cwd / "tests" / "VRTE_QT" / "scripts" / "qemu-config.json", bt_dir)
        # pytest test files
        FsLocal.copy(cwd / "tests" / "VRTE_QT" / "pytest", bt_dir)

        #####################################
        # Alternative 2: Pytest with fixtures
        # This variant eases debugging
        #####################################
        # pytest with fixtures files
        FsLocal.copy(cwd / "tests" / "VRTE_QT" / "pytest_with_fixtures", bt_dir)
        FsLocal.copy(cwd / "tests" / "conftest.py", bt_dir / "pytest_with_fixtures")
        FsLocal.copy(
            cwd
            / "tests"
            / "VRTE_QT"
            / "scripts"
            / "qemu-config_pytest_with_fixtures.json",
            bt_dir,
        )

        # TargetControlUtils
        # TargetXferUtils
        # DockerUtils (?)

        # further FC individual control scripts

    # target info not used here, added for demo purposes
    target_info = variant_management.variant_data.target_info
    LOGGER.info(
        "os: %s v%s",
        target_info.operating_system.name,
        target_info.operating_system.version,
    )
    LOGGER.info("architecture: %s", target_info.architecture)


if __name__ == "__main__":
    main()
