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

from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.fs.fs_local import FsLocal
from pytatoo.util import Util
import pytatoo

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

    # construct target test image object
    target_image_builder = TargetImageBuilder(
        build_artifact_directory=image_dir_path,
        filesystem_extra_directory=cfg.fs_extra_dir,
        additional_packages=cfg.conan_runtime_dependencies,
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
                libs = testkit.find_in(tld, "*.so*")
                FsLocal.copy(
                    tld,
                    Path.joinpath(cfg.fs_extra_dir, "test", "lib"),
                    libs,
                )

        # Add sanitizer libraries for VRTEonLinux test image creation.
        if args.get_argument('domain') == "VRTEonLinux":
            env_dict = Util.source_shell_script_to_dict(str(cfg.root_dir.joinpath("activate.sh")))
            lib_asan5 = Path(env_dict["SDKTARGETSYSROOT"]).joinpath("usr").joinpath("lib").joinpath("libasan.so.5")
            lib_ubsan1 = Path(env_dict["SDKTARGETSYSROOT"]).joinpath("usr").joinpath("lib").joinpath("libubsan.so.1")
            lib_lsan0 = Path(env_dict["SDKTARGETSYSROOT"]).joinpath("usr").joinpath("lib").joinpath("liblsan.so.0")
            lib_tsan0 = Path(env_dict["SDKTARGETSYSROOT"]).joinpath("usr").joinpath("lib").joinpath("libtsan.so.0")

            if lib_asan5.exists():
                FsLocal.copy(lib_asan5, cfg.test_lib_dir)
            if lib_ubsan1.exists():
                FsLocal.copy(lib_ubsan1, cfg.test_lib_dir)
            if lib_lsan0.exists():
                FsLocal.copy(lib_lsan0, cfg.test_lib_dir)
            if lib_tsan0.exists():
                FsLocal.copy(lib_tsan0, cfg.test_lib_dir)

        target_image_builder.create()

def upload_file(connection_details: pytatoo.ConnectionDetails, src: str, dest: str):
    """
    Copy files from host to target

    :param: connection_details: The connection details of a protocol connection to a remote target. 
    :param: src: source path on host
    :param: dest: destination path on target
    """
    with pytatoo.FsRemoteScp(connection_details) as scp_client:
        scp_client.upload(local_path=Path(src), remote_path=Path(dest))
