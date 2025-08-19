#!/usr/bin/python3
# ==============================================================================================
#  C O P Y R I G H T
# ----------------------------------------------------------------------------------------------
#  (c) [2022-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as well as the communication of
#  its contents to others without express authorization is prohibited. Offenders will be held
#  liable for the payment of damages. All rights reserved in the event of the grant of a patent,
#  utility model or design.
# ==============================================================================================

from pytatoo.fs.fs_local import FsLocal
from pytatoo.variants import Variants
from pytatoo.target.target_image_builder import TargetImageBuilder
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
import e2eTestImageDefines as e2etid

logging.basicConfig(level=logging.DEBUG)
logger: logging.Logger = logging.getLogger(__name__)

QNX_OS_NAME = "Neutrino"
LINUX_OS_NAME = "Linux"
CONAN_USER = "vrte-ci"

logger.info(120*'-')
logger.info('Project root directory is %s', e2etid.project_root_dir)
logger.info(120*'-')

sys_variant_info: dict = {"Neutrino": {"domain": "VRTEonQNX", "variant": "prp_class1_qnx_qemu_x86"},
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

    conaninfo_file: Path = e2etid.project_root_dir.joinpath("conaninfo.txt")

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

    conan_env_file: Path = e2etid.project_root_dir.joinpath(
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

def getVariants() -> Variants:
    "returns Variants object"
    variants: Variants = Variants()
    try:
        variants.load_from_profiles_path(
            profiles_path=e2etid.sys_variants_dir,
            variant=sys_variant_info[getTargetOsName()]["variant"],
            domain=sys_variant_info[getTargetOsName()]["domain"]
        )
    except Exception:
        sys.exit(traceback.format_exc())

    return variants

def assembleTestImage() -> TargetImageBuilder:
    "creates a targetTestImage and returns it"
    target_image_builder: TargetImageBuilder = None
    try:
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=e2etid.build_artifact_dir,
            filesystem_extra_directory=e2etid.fs_extra_dir,
            additional_packages=getConanRuntimeDependencies(),
            tool_base_directory=e2etid.tool_base_dir
        )

    except Exception:
        sys.exit(traceback.format_exc())

    return target_image_builder

def installTargetTestImage(target_image_builder: TargetImageBuilder):
    try:
        logger.info('jspl install tooling')
        if not exists(e2etid.tmp_dir) or not exists(e2etid.tool_base_dir):
            target_image_builder.install()
        else:
            logger.info(
                'jspl tools and runtime dependencies are already installed')
    except Exception:
        sys.exit(traceback.format_exc())

def createRootFileSystem():
    """Creates the root file system which will be mounted at /opt/vrte/"""
    try:
        if exists(e2etid.fs_extra_dir):
            shutil.rmtree(e2etid.fs_extra_dir)
        os.mkdir(e2etid.fs_extra_dir)
    except Exception:
        sys.exit(traceback.format_exc())

    for fs_dir in e2etid.target_dir_structure:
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
        if exists(e2etid.bin_dir):
            for source_path in e2etid.build_artifact_to_file_system_map:
                print(source_path,
                      e2etid.build_artifact_to_file_system_map[source_path])
                FsLocal.copy(
                    str(source_path),
                    str(e2etid.build_artifact_to_file_system_map[source_path])
                )
        else:
            raise Exception(f"${e2etid.bin_dir} folder is not existing")
    except Exception:
        printConanBuildInstructions()
        sys.exit(traceback.format_exc())

def rebuildAndInstall():
    """executes make and make install in the _build folder"""
    if exists(e2etid.build_dir):
        try:
            ret = subprocess.run(
                f"make -j$(nproc) -C {e2etid.build_dir} && make install -j$(nproc) -C {e2etid.build_dir}", shell=True, check=True, capture_output=True)
            print("stdout:", ret.stdout.decode())
            print("stderr", ret.stderr.decode())
        except Exception:
            sys.exit(traceback.format_exc())

    else:
        printConanBuildInstructions()
        sys.exit(-1)


# TODO: Extend to prepareTestImage(name : str) to support testing with
# multiple qemu instances
# see https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/test-automation-tooling?path=/tests/qemu_ctrl/test_qemu_ctrl.py
def prepareTestImage(qemu_config_name: str):
    """prepares the test image"""

    test_image_dir_name = Path(str(e2etid.test_image_dir)+"_" + qemu_config_name)
    rebuildAndInstall()
    variants = getVariants()
    target_image_builder = assembleTestImage()
    installTargetTestImage(target_image_builder)
    populateRootFileSystem()

    try:
        target_image_builder.create()
        target_image_builder.copy_target_image_files(
            test_image_dir_name)
    except Exception:
        sys.exit(traceback.format_exc())

    try:
        FsLocal.copy(str(e2etid.test_dir.joinpath(qemu_config_name+".json")),
                  str(test_image_dir_name))
    except Exception:
        sys.exit(traceback.format_exc())

    # target info not used here, added for demo purposes
    target_info = variants.variant_data.target_info
    logger.info('os: %s v%s', target_info.operating_system.name,
                target_info.operating_system.version)
    logger.info('architecture: %s', target_info.architecture)

def prepareTestImagesForConfigurations():
    prepareTestImage("provider")
    prepareTestImage("consumer")

if __name__ == "__main__":
    prepareTestImagesForConfigurations()