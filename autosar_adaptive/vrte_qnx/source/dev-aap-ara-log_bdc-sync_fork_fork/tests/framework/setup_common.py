#!/usr/bin/env python3
# ================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------
# (c) [2024] ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy,
# use or distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ================================================================================

import logging
from pathlib import Path
import shutil
import os
import sys
import re
from dotenv import load_dotenv
from pytatoo.util import Util
from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.fs.fs_local import FsLocal

sys.path.append(os.path.dirname(__file__))

import testkit
import globals as cfg
from exceptions import GtestTransferError

LOGGER: logging.Logger = logging.getLogger(__name__)

def initialize_environment(image_dir, args):
    """Initialize necessary arguments and directories."""

    # create folder containing extra files that shall be stored on the target
    FsLocal.create_directory(cfg.fs_extra_dir)
    cwd = Path.cwd()

    # Create the image directory
    image_dir_path = cwd.joinpath(image_dir)
    FsLocal.create_directory(image_dir_path)

    conan_dependencies = cfg.conan_runtime_dependencies

    if args.get_argument('domain') == "VRTEonQNX":
        conan_dependencies += cfg.qnx_specific_dependencies
    elif args.get_argument('domain') == "VRTEonLinux":
        conan_dependencies += cfg.linux_specific_dependencies
    else:
        logging.error(
            "target domain name doesn't match with VRTEonQNX or VRTEonLinux"
    )

    # construct target test image object
    target_image_builder = TargetImageBuilder(
        build_artifact_directory=image_dir_path,
        filesystem_extra_directory=cfg.fs_extra_dir,
        additional_packages=conan_dependencies,
    )

    if args.get_argument('command') in ["all", "install"]:
        # install tooling
        LOGGER.info("install tooling")
        target_image_builder.install()

    return target_image_builder

def get_conan_runtime_dependencies(self):
    """Get Conan runtime dependencies."""
    # NOTE: we can reference saf-aap-platform-health-management way of creating different dependencies regarding OS
    return cfg.conan_runtime_dependencies

def transfer_to_target(target_image_builder, args):
    """Transfer binaries and libs to target."""
    LOGGER.info("Transferring binaries and libraries to target")

    # Build the target test image.
    if args.get_argument('command') in ["all", "image"]:
        # Everything which needs to be on the qemu target image has to be copied to the
        # fs_extra_dir after that target_image_builder.create() can be called.

        dst = Path(cfg.fs_extra_dir) / "test/bin"
        for src in cfg.test_bin_dirs:
            if os.path.exists(src):
                shutil.copytree(src, dst, dirs_exist_ok=True)

        tsan_dst = Path(cfg.fs_extra_dir) / "test/tsan_suppressions.txt"
        shutil.copyfile(cfg.tsan_suppressions_file, tsan_dst)

        # googletest libs
        # NOTE: The package name should be same as the one provided in conanfile
        with open("conanbuildinfo.txt", "r", encoding="utf-8") as file:
            line = None
            for line in file:
                if re.search(f"{cfg.gtest_package_name}/package/.*/lib$", line):
                    break
            if line is not None:
                gtest_file_dir = Path(line.strip())
                lib_file_pattern = "*.so.1.11.0"
                LOGGER.info(
                    "Searching folder: %s for %s", str(gtest_file_dir), lib_file_pattern
                )
                files = gtest_file_dir.glob(lib_file_pattern)
                for lib in files:
                    cfg.test_lib_dirs.append(lib)
            else:
                raise GtestTransferError("Unable to transfer googletest libraries")

        # add shared objects
        for tld in cfg.test_lib_dirs:
            if tld.exists():
                libs = testkit.find_in(tld, "*.so")
                FsLocal.copy(
                    tld,
                    Path.joinpath(cfg.fs_extra_dir, "test", "lib"),
                    libs,
                )

        # transfer dlt receiver to target: dlt daemon deployment include "dlt-receive" under folder utils
        dlt_utils = cfg.root_dir.joinpath(
            "_tools", "target_test_image", "log-dlt-utils", "utils"
        )
        if dlt_utils.exists():
            util_list = testkit.find_in(dlt_utils, "*")
            FsLocal.copy(
                dlt_utils,
                Path.joinpath(cfg.fs_extra_dir, "dev-aap-dlt", "utils"),
                util_list,
            )

        # transfer waitfor script to target
        if args.get_argument('domain') == "VRTEonLinux":
            wait_for_script = Path(__file__).resolve().parent.joinpath("waitfor")
            env_dict = Util.source_shell_script_to_dict(str(cfg.root_dir.joinpath("activate.sh")))
            lib_asan = Path(env_dict["SDKTARGETSYSROOT"]).joinpath("usr").joinpath("lib").joinpath("libasan.so.5")
            lib_tsan = Path(env_dict["SDKTARGETSYSROOT"]).joinpath("usr").joinpath("lib").joinpath("libtsan.so.0")
            lib_ubsan1 = Path(env_dict["SDKTARGETSYSROOT"]).joinpath("usr").joinpath("lib").joinpath("libubsan.so.1")
            lib_lsan0 = Path(env_dict["SDKTARGETSYSROOT"]).joinpath("usr").joinpath("lib").joinpath("liblsan.so.0")

            if wait_for_script.exists():
                FsLocal.copy(wait_for_script, cfg.test_utils_dir)
            else:
                logging.error(
                    "waitfor script NOT found!!!"
                )
            if lib_asan.exists():
                FsLocal.copy(lib_asan,cfg.test_lib_dir)
            if lib_tsan.exists():
                FsLocal.copy(lib_tsan,cfg.test_lib_dir)
            if lib_ubsan1.exists():
                FsLocal.copy(lib_ubsan1, cfg.test_lib_dir)
            if lib_lsan0.exists():
                FsLocal.copy(lib_lsan0, cfg.test_lib_dir)

        # transfer mkfifo and unlink to target for VRTEonQNX
        if args.get_argument('domain') == "VRTEonQNX":
            try:
                environment_sh_en = cfg.root_dir.joinpath("environment.sh.env")
                load_dotenv(str(environment_sh_en))
                qnx_target = os.getenv("QNX_TARGET")
                qnx_target_bin_path = Path(qnx_target).joinpath("x86_64", "usr", "bin")
                mkfifo_bin = qnx_target_bin_path.joinpath("mkfifo")
                unlink_bin = qnx_target_bin_path.joinpath("unlink")
                for user_bin in [str(mkfifo_bin), str(unlink_bin)]:
                    FsLocal.copy(user_bin, cfg.test_utils_dir)

            except Exception as exception:
                LOGGER.warning("Unable to transfer mkfifo, unlink to target")

        target_image_builder.create()

def collect_artifacts_for_test_execution(target_image_builder, args):
    """Assemble artifacts for the test execution."""
    LOGGER.info("Collecting artifacts for test execution")

    if args.get_argument('command') in ["all", "assembly"]:
        # Assemble all artifacts needed for the test execution in test_dir folder.
        # The test_dir folder can be mounted in the bt docker-image for
        # manual execution of tests.

        LOGGER.info("Assembling test artifacts")

        FsLocal.create_directory(cfg.test_dir)

        target_image_builder.copy_target_image_files(cfg.test_dir)

        # qemu_config.json for QEMU startup
        script_path = Path(__file__)
        FsLocal.copy(script_path.parent / "qemu-config.json", cfg.test_dir)
