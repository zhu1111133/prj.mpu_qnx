#!/usr/bin/python3
# ============================================================================
# C O P Y R I G H T
# ----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ============================================================================

from pytatoo.util import Util
from pytatoo.variant_management import VariantManagement
from pytatoo.target_test_image import TargetTestImage
import configparser
import dotenv
from os.path import exists
import os
import traceback
import logging
import sys
import shutil
import subprocess
from typing import List
from pathlib import Path
import testImageConstants as tic
import e2eFileSystemInfo as e2efsi

logging.basicConfig(level=logging.DEBUG)
logger: logging.Logger = logging.getLogger(__name__)

QNX_OS_NAME = "Neutrino"
LINUX_OS_NAME = "Linux"
CONAN_USER = "vrte-ci"

logger.info(120*'-')
logger.info('Project root directory is %s', tic.project_root_dir)
logger.info(120*'-')

sys_varinat_info: dict = {"Neutrino": {"domain": "VRTEonQNX", "variant": "prp_class1_qnx_qemu_x86"},
                          "Linux": {"domain": "VRTEonLinux", "variant": "prp_class1_linux_qemu_x86"}}


def printConanInstallInstructions():
    """prints the conan installation commands"""

    logger.info(
        "Run: conan install <Conan file> -u -pr:b=default -pr:h _sys_variants/<system variant file>.quality")
    logger.info(
        f"To install system variant profiles, run: conan install system_variant_profiles/[^2.0.0]@{CONAN_USER}/stable")
    logger.info(
        "Note: It may be necessary to upgrade to a higher major version ([^X.0.0]) in the future!")
    logger.info("Note: Verify that you have the correct Conan file installed!")


def printConanBuildInstructions():
    """prints the conan build command"""

    logger.info("Execute: conan build <Conan file>")


def getConanInfo() -> configparser.ConfigParser:
    """returns the content of the conaninfo.txt as a ConfigParser object"""

    conaninfo_file: Path = tic.project_root_dir.joinpath("conaninfo.txt")

    if exists(conaninfo_file):

        try:
            conan_info = configparser.ConfigParser(
                delimiters=('='), allow_no_value=True)
            conan_info.read(conaninfo_file)
        except Exception:
            sys.exit(traceback.format_exc())

    else:
        printConanInstallInstructions()
        sys.exit(f"File {conaninfo_file} dose not exist")

    return conan_info


def loadConanBuildEnvInfo() -> bool:
    """loads the conan build info contained in environment.sh.env into the environment"""

    conan_env_file: Path = tic.project_root_dir.joinpath(
        "environment.sh.env")

    if exists(conan_env_file):

        try:
            build_env = dotenv.load_dotenv(conan_env_file)
        except Exception:
            sys.exit(traceback.format_exc())
    else:
        printConanInstallInstructions()
        sys.exit(f"File {conan_env_file} dose not exist")

    return build_env


def getTargetOsName() -> str:
    """returns the name of the operating system of the target"""

    ci = getConanInfo()

    return ci['settings']['os']


def getTargetArch() -> str:
    """returns the architecture of the target"""

    ci = getConanInfo()

    return ci['settings']['arch']


def getConanRuntimeDependencies() -> List[str]:
    """returns a list of the runtime dependencies as defined in the Conan file"""

    ci = getConanInfo()
    conan_runtime_dependencies: List[str] = []
    for crd in ci['full_requires']:
        conan_runtime_dependencies.append(str(crd).split(':')[0])

    return conan_runtime_dependencies


def getQnxTarget():
    """returns the full path to the target/qnx7 folder"""

    if getTargetOsName() == QNX_OS_NAME:
        if loadConanBuildEnvInfo():
            return os.getenv('QNX_TARGET')
        else:
            printConanInstallInstructions()
            sys.exit("Could not load conan build environment file")
    else:
        sys.exit(f"qnx target path is not defined {getTargetOsName()}")


def getVariantManagement() -> VariantManagement:
    "returns VariantManagement object"
    variant_management: VariantManagement = None
    try:
        variant_management = VariantManagement(
            tic.sys_variants_dir, sys_varinat_info[getTargetOsName()]["variant"], sys_varinat_info[getTargetOsName()]["domain"])
    except Exception:
        sys.exit(traceback.format_exc())

    return variant_management


def assembleTestImage(variant_management: VariantManagement) -> TargetTestImage:
    "creates a targetTestImage and returns it"
    target_test_image: TargetTestImage = None
    try:
        target_test_image: TargetTestImage = TargetTestImage(
            variant_data=variant_management.variant_data,
            build_artifact_directory=tic.build_artifact_dir,
            filesystem_extra_directory=tic.fs_extra_dir,
            additional_packages=getConanRuntimeDependencies(),
            tool_base_directory=tic.tool_base_dir
        )

    except Exception:
        sys.exit(traceback.format_exc())

    return target_test_image


def installTargetTestImage(target_test_image: TargetTestImage):
    try:
        logger.info('jspl install tooling')
        if not exists(tic.tmp_dir) or not exists(tic.tool_base_dir):
            target_test_image.install()
        else:
            logger.info(
                'jspl tools and runtime dependencies are already installed')
    except Exception:
        sys.exit(traceback.format_exc())


def createRootFileSystem():
    """Creates the root file system which will be mounted at /opt/vrte/"""
    try:
        if exists(tic.fs_extra_dir):
            shutil.rmtree(tic.fs_extra_dir)
        os.mkdir(tic.fs_extra_dir)
    except Exception:
        sys.exit(traceback.format_exc())

    for fs_dir in tic.target_dir_structure:
        try:
            if not exists(fs_dir):
                os.mkdir(fs_dir)
        except Exception:
            sys.exit(traceback.format_exc())


def populateRootFileSystem():
    """populates the root file system with test binaries and libraries"""

    logger.info('build target test image')
    createRootFileSystem()
    try:
        if exists(tic.bin_dir):
            for source_path in e2efsi.build_artifact_to_file_system_map:
                print(source_path,
                      e2efsi.build_artifact_to_file_system_map[source_path])
                Util.copy(
                    str(source_path),
                    str(e2efsi.build_artifact_to_file_system_map[source_path])
                )
        else:
            raise Exception(f"${tic.bin_dir} folder is not existing")
    except Exception:
        printConanBuildInstructions()
        sys.exit(traceback.format_exc())


def rebuildAndInstall():
    """executes make and make install in the _build folder"""
    if exists(tic.build_dir):
        try:
            ret = subprocess.run(
                f"make -j$(nproc) -C {tic.build_dir} && make install -j$(nproc) -C {tic.build_dir}", shell=True, check=True, capture_output=True)
            print("stdout:", ret.stdout.decode())
            print("stderr", ret.stderr.decode())
        except Exception:
            sys.exit(traceback.format_exc())

    else:
        printConanBuildInstructions()
        sys.exit(-1)


# TODO: Extend to prepareTestImage(name : str) to support testing with
# multiple qmeu instances
# see https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/test-automation-tooling?path=/tests/qemu_ctrl/test_qemu_ctrl.py
def prepareTestImage(qemu_config_name: str):
    """prepares the test image"""

    test_image_dir_name = Path(str(tic.test_image_dir)+"_" + qemu_config_name)
    rebuildAndInstall()
    variant_management = getVariantManagement()
    target_test_image = assembleTestImage(variant_management)
    installTargetTestImage(target_test_image)
    populateRootFileSystem()

    try:
        target_test_image.create()
        target_test_image.copy_target_image_files(
            test_image_dir_name)
    except Exception:
        sys.exit(traceback.format_exc())

    try:
        Util.copy(str(tic.test_dir.joinpath(qemu_config_name+".json")),
                  str(test_image_dir_name))
    except Exception:
        sys.exit(traceback.format_exc())

    # target info not used here, added for demo purposes
    target_info = variant_management.target_info
    logger.info('os: %s v%s', target_info.operating_system.name,
                target_info.operating_system.version)
    logger.info('architecture: %s', target_info.architecture)
