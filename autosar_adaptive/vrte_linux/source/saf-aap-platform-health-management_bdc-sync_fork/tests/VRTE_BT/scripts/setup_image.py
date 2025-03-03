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

import sys
import argparse
import logging
from pathlib import Path
from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.fs import FsLocal
from pytatoo.util import Util
from pytatoo.variant_management import VariantManagement

sys.path.append(str(Path.cwd()))
from conanfile_phm_constants import PhmBaseConan
sys.path.append(str(Path.cwd().joinpath("tests")))
from setup_env import setup_env, parse_sanitizer_args

LOGGER: logging.Logger = logging.getLogger(__name__)

def main():
    """ main """
    args: argparse.Namespace = Util.parse_arguments(parse_sanitizer_args)
    # read variant data
    variant_management: VariantManagement = VariantManagement.instance(profiles=Path(args.profiles_path), variant=args.variant, domain=args.domain)

    conan_runtime_dependencies = PhmBaseConan.binarytest_runtime_dependencies
    if "qnx" in args.variant:
        conan_runtime_dependencies.extend(PhmBaseConan.binarytest_runtime_dependencies_qnx_only)

    if "linux" in args.variant:
        conan_runtime_dependencies.extend(PhmBaseConan.binarytest_runtime_dependencies_linux_only)

    cwd = Path.cwd()

    # create folder containing extra files that shall be stored on the target
    test_image_fs_extra_directory: Path = cwd.joinpath('_bt_fs_extra')
    FsLocal.create_directory(test_image_fs_extra_directory)

    # construct target test image object
    target_test_image: TargetImageBuilder = TargetImageBuilder(
        build_artifact_directory=cwd.joinpath('_bt_image'),
        filesystem_extra_directory=test_image_fs_extra_directory,
        additional_packages=PhmBaseConan.binarytest_runtime_dependencies,
        tool_base_directory=cwd.joinpath('_bt_tools')
    )

    if args.command in ['all', 'install']:
        # install tooling
        LOGGER.info('install tooling')
        target_test_image.install()

    if args.command in ['all', 'image', 'image+assembly']:
        # build the target test image
        LOGGER.info('build target test image')
        copy_paths = []
        copy_paths.append(cwd.joinpath('_bin', 'lib'))
        copy_paths.append(cwd.joinpath('_bin', 'dev-aap-dlt'))
        if(cwd.joinpath('_bin', 'etc').exists()):
            copy_paths.append(cwd.joinpath('_bin', 'etc'))
        copy_paths.append(cwd.joinpath('_bin', 'saf-aap-platform-health-management'))
        copy_paths.append(cwd.joinpath('_bin', 'saf-tester-daemon'))
        copy_paths.append(cwd.joinpath('tests', 'VRTE_BT', 'scripts', 'etc'))
        # Include files for legacy QTs in the image to ease testing
        copy_paths.append(cwd.joinpath('_bin', 'dynamic'))
        copy_paths.append(cwd.joinpath('_bin', 'test_application'))
        # Copy debug apps for Linux target
        if "Linux" in args.domain:
            copy_paths.append(cwd.joinpath('tools', 'debug', 'debug_apps'))
        setup_env(args.sanitize, test_image_fs_extra_directory)
        for path in copy_paths:
            FsLocal.copy(path, test_image_fs_extra_directory)

        target_test_image.create()

    if args.command in ['all', 'assembly', 'image+assembly']:
        # assemble all artifacts needed for the test execution in test_dir folder
        LOGGER.info('assemble test artifacts')

        test_dir = cwd.joinpath('_bt')
        FsLocal.create_directory(test_dir)

        # Store variant data for later use in conftest.py
        variant_management.store(test_dir)

        # extract the images produced by JSPL to test_dir
        target_test_image.copy_target_image_files(test_dir)

        # qemu_config.json for QEMU startup
        FsLocal.copy(cwd.joinpath('tests', 'VRTE_BT', 'scripts', 'qemu-config.json'), test_dir)
        FsLocal.copy(cwd.joinpath('tests', 'conftest.py'), test_dir)

        # pytest test files
        FsLocal.copy(cwd.joinpath('tests', 'VRTE_BT', 'pytest'), test_dir)

    # target info not used here, added for demo purposes
    target_info = variant_management.variant_data.target_info
    LOGGER.info('os: %s v%s', target_info.operating_system.name, target_info.operating_system.version)
    LOGGER.info('architecture: %s', target_info.architecture)

if __name__ == '__main__':
    main()
