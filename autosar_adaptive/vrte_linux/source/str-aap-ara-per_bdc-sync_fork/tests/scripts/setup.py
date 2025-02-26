""" Setup test framework """
#!/usr/bin/env python3
# copyright 2022 Robert Bosch GmbH. All rights reserved.
#
# precondition: primary packages are build with conan

import os
import shutil
import argparse
import logging
import re
import sys

from pathlib import Path
from typing import List
from pytatoo.target_test_image import TargetTestImage
from pytatoo.util import Util
from pytatoo.variant_management import VariantManagement

sys.path.append("./")
from conanfile_base import AraPerConanBase


LOGGER: logging.Logger = logging.getLogger(__name__)

#
# list all conan runtime dependencies needed on the target
#
ut_runtime_dependencies: List[str] = [AraPerConanBase.packages_map[p] for p in [
    "core-types",
    "googletest-vrte",
]]

sct_runtime_dependencies: List[str] = [AraPerConanBase.packages_map[p] for p in [
    "core-types",
    "exm-executionclient-lib",
    "log-framework-if",
    "vrte_crc_lib",
    "flatcfg-lib",
    "googletest-vrte",
]]

bt_runtime_dependencies: List[str] = [AraPerConanBase.packages_map[p] for p in [
    "core-types",
    "exm-executionclient-lib",
    "log-framework-if",
    "vrte_crc_lib",
    "flatcfg-lib",
    "googletest-vrte",
]]


def custom_arghandler(parser: argparse.ArgumentParser):
    """ custom arguments callback """
    types = ['all', 'ut', 'bt', 'sct']
    parser.add_argument('-t', '--type', choices=types,
                        help='type of tests to execute', default='all')
    parser.add_argument(
        '-V', '--verbose', help='increase verbosity (up to 3 times)', action='count', default=0)
    arg_guessing(parser)


def arg_guessing(parser: argparse.ArgumentParser):
    """ arg parser callback function

    Brief:
        read conanbuildinfo.cmake file and extract OS and ARCH settings. Parse the options and try to guess parameters.
        List variant files in the '_sys_variants' directory and match against the parameters.

    Hints:
        - unable to distinguish between rpi4 and rcarh3 both use 'armv8'
        - quality packages are discarded
        - '_sys_variants' is used as default variant config directory
        - only prp_class1 profiles are considered

    Args:
        parser (argparse.ArgumentParser): parsing options

    """

    if not Path("conanbuildinfo.cmake").is_file():
        LOGGER.error(
            "Cannot to guess arguments as conanbuildinfo.cmake is missing")
        return

    with open("conanbuildinfo.cmake", "r", encoding="utf-8") as file:
        for line in file:
            match_domain = re.search(
                r'set\s*\(\s*CONAN_SETTINGS_OS\s*\"(.*)\".*$', line)
            match_arch = re.search(
                r'set\s*\(\s*CONAN_SETTINGS_ARCH\s*\"(.*)\".*$', line)

            if match_domain:
                domain = match_domain.group(1)

            if match_arch:
                arch = match_arch.group(1)

    if domain == "Linux":
        domain = "VRTEonLinux"
    elif domain == "Neutrino":
        domain = "VRTEonQNX"
    else:
        LOGGER.error("Cowardly refusing to guess the domain (%s)", domain)
        return

    if arch == "x86_64":
        arch = "x86"
    # unable to distinguish between rpi4 and rcarh3 both use 'armv8'
    else:
        LOGGER.error("Cowardly refusing to guess the architecture (%s)", arch)
        return

    profile_dir = Path('_sys_variants')
    profiles = []

    if profile_dir.is_dir():
        profiles = os.listdir(profile_dir)
    else:
        LOGGER.error(
            "Cowardly refusing to guess the variants set (%s)", profile_dir)
        return

    profiles = [x for x in profiles if ".quality" not in x and "prp_class1" in x]
    profiles = [x for x in profiles if arch + "_" + domain in x]

    if not profiles:
        LOGGER.error("Cowardly refusing. Empty variant set (%s)", profile_dir)
        return

    variant, domain = profiles[0].rsplit("_", 1)

    parser.set_defaults(variant=variant, domain=domain)


def prepare_ut(args: argparse.Namespace, path: Path = Path.cwd()):
    """ Prepare UT test image """

    # read variant data
    variant: VariantManagement = VariantManagement(
        Path(args.profiles_path), args.variant, args.domain
    )

    # create folder containing extra files that shall be stored on the target
    fs_extra: Path = path.joinpath("_ut_fs_extra")
    lib_dir: Path = fs_extra.joinpath("lib")
    ut_dir: Path = path.joinpath("_bin", "share", "test", "VRTE_UT")
    ctc_lib: Path = ut_dir.joinpath("lib", "libctchota.so")

    Util.create_directory(fs_extra)

    # libctchota
    if ctc_lib.is_file():
        Util.copy(ctc_lib, lib_dir)

    # copy UTs
    Util.copy(ut_dir, fs_extra)

    # copy target run scripts
    Util.copy(path.joinpath("tests", "VRTE_UT",
                            "scripts", "run_batch.sh"), fs_extra)

    # construct target test image object
    test_image: TargetTestImage = TargetTestImage(
        variant_data=variant.variant_data,
        build_artifact_directory=path.joinpath("_ut_image"),
        filesystem_extra_directory=fs_extra,
        additional_packages=ut_runtime_dependencies,
    )

    if args.command in ["all", "install"]:
        # install tooling
        LOGGER.info("install tooling")
        test_image.install()

    if args.command in ["all", "image"]:
        # build the target test image
        test_image.create()

    # target info not used here, added for demo purposes
    target_info = variant.target_info
    LOGGER.info(
        "os: %s v%s",
        target_info.operating_system.name,
        target_info.operating_system.version,
    )
    LOGGER.info("architecture: %s", target_info.architecture)

    if args.command in ["all", "assembly"]:
        # assemble all artifacts needed for the test execution in ut_dir folder
        LOGGER.info("assemble test artifacts")

        ut_dir = path.joinpath("_ut")
        Util.create_directory(ut_dir)

        # copy UT test execution entry point script
        Util.copy(path.joinpath("tests", "scripts", "run.py"), ut_dir)

        # extract the images produced by JSPL to ut_dir
        test_image.copy_target_image_files(ut_dir)

        # qemu_config.json for QEMU startup
        Util.copy(path.joinpath("tests", "scripts", "qemu-config.json"), ut_dir)


def prepare_sct(args: argparse.Namespace, path: Path = Path.cwd()):
    """ Prepare SCT test image """
    # read variant data
    variant_management: VariantManagement = VariantManagement(
        Path(args.profiles_path), args.variant, args.domain
    )

    # create folder containing extra files that shall be stored on the target
    fs_extra: Path = path.joinpath("_ct_fs_extra")
    Util.create_directory(fs_extra)

    # copy SCTs
    Util.copy(
        path.joinpath("_bin", "share", "test", "VRTE_SCT"),
        fs_extra
    )

    # copy the freshly built lib
    Util.copy(
        path.joinpath("_bin", "lib"),
        fs_extra,
    )

    # construct target test image object
    test_image: TargetTestImage = TargetTestImage(
        variant_data=variant_management.variant_data,
        build_artifact_directory=path.joinpath("_ct_image"),
        filesystem_extra_directory=fs_extra,
        additional_packages=sct_runtime_dependencies,
    )

    if args.command in ["all", "install"]:
        # install tooling
        LOGGER.info("install tooling")
        test_image.install()

    if args.command in ["all", "image"]:
        # build the target test image
        test_image.create()

    # target info not used here, added for demo purposes
    target_info = variant_management.target_info
    LOGGER.info(
        "os: %s v%s",
        target_info.operating_system.name,
        target_info.operating_system.version,
    )
    LOGGER.info("architecture: %s", target_info.architecture)

    if args.command in ["all", "assembly"]:
        # assemble all artifacts needed for the test execution in ct_dir folder
        LOGGER.info("assemble test artifacts")

        ct_dir = path.joinpath("_ct")
        Util.create_directory(ct_dir)

        # copy BT test execution entry point script
        Util.copy(path.joinpath("tests", "scripts", "run.py"), ct_dir)

        # extract the images produced by JSPL to ct_dir
        test_image.copy_target_image_files(ct_dir)

        # qemu_config.json for QEMU startup
        Util.copy(path.joinpath("tests", "scripts", "qemu-config.json"), ct_dir)


def prepare_bt(args: argparse.Namespace, path: Path = Path.cwd()):
    """ Prepare BT test image """

    # read variant data
    variant: VariantManagement = VariantManagement(
        Path(args.profiles_path), args.variant, args.domain
    )

    # create folder containing extra files that shall be stored on the target
    fs_extra: Path = path.joinpath("_bt_fs_extra")
    Util.create_directory(fs_extra)

    # copy BTs
    # Once all QTs are migrated to the BT-folder this can be used instead
    # of the copy orgy below
    # Util.copy(
    #     cwd.joinpath("_bin", "share", "test", "VRTE_BT"),
    #     fs_extra,
    # )

    # This is only needed until we have all tests in the BT-folder
    # Copy all BT and QT to the BT-folder
    if os.path.isdir(path.joinpath("_bin", "share", "test", "VRTE_QT")):
        shutil.copytree(path.joinpath("_bin", "share", "test", "VRTE_QT"),
                        fs_extra.joinpath("VRTE_BT"), dirs_exist_ok=True)
    if os.path.isdir(path.joinpath("_bin", "share", "test", "VRTE_BT")):
        shutil.copytree(path.joinpath("_bin", "share", "test", "VRTE_BT"),
                        fs_extra.joinpath("VRTE_BT"), dirs_exist_ok=True)

    # copy the freshly built lib
    Util.copy(
        path.joinpath("_bin", "lib"),
        fs_extra,
    )

    # construct target test image object
    test_image: TargetTestImage = TargetTestImage(
        variant_data=variant.variant_data,
        build_artifact_directory=path.joinpath("_bt_image"),
        filesystem_extra_directory=fs_extra,
        additional_packages=bt_runtime_dependencies,
    )

    if args.command in ["all", "install"]:
        # install tooling
        LOGGER.info("install tooling")
        test_image.install()

    if args.command in ["all", "image"]:
        # build the target test image
        test_image.create()

    # target info not used here, added for demo purposes
    target_info = variant.target_info
    LOGGER.info(
        "os: %s v%s",
        target_info.operating_system.name,
        target_info.operating_system.version,
    )
    LOGGER.info("architecture: %s", target_info.architecture)

    if args.command in ["all", "assembly"]:
        # assemble all artifacts needed for the test execution in bt_dir folder
        LOGGER.info("assemble test artifacts")

        bt_dir = path.joinpath("_bt")
        Util.create_directory(bt_dir)

        # copy BT test execution entry point script
        Util.copy(path.joinpath("tests", "scripts", "run.py"), bt_dir)

        # extract the images produced by JSPL to bt_dir
        test_image.copy_target_image_files(bt_dir)

        # qemu_config.json for QEMU startup
        Util.copy(path.joinpath("tests", "scripts", "qemu-config.json"), bt_dir)


def set_log_level_from_verbose(args):
    """ set verbosity level for root logger
    """
    format='%(asctime)s %(levelname)s: %(message)s'

    # Set force=True to override existing basic config set by pytatoo
    if not args.verbose:
        logging.basicConfig(level=logging.ERROR, format=format, force=True)
    elif args.verbose == 1:
        logging.basicConfig(level=logging.WARNING, format=format, force=True)
    elif args.verbose == 2:
        logging.basicConfig(level=logging.INFO, format=format, force=True)
    elif args.verbose >= 3:
        logging.basicConfig(level=logging.DEBUG, format=format, force=True)
    else:
        logging.critical("Illegal verbosity level")


def main():
    """ main """
    print("Setup pytatoo testframework")
    print("")

    args: argparse.Namespace = Util.parse_arguments(custom_arghandler)

    set_log_level_from_verbose(args)

    if args.type in ['all', 'ut']:
        prepare_ut(args)

    if args.type in ['all', 'sct']:
        prepare_sct(args)

    if args.type in ['all', 'bt']:
        prepare_bt(args)


if __name__ == "__main__":
    main()
