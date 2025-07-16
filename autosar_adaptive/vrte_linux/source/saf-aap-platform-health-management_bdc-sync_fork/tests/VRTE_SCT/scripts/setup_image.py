""" Setup Component Test image and tests """
# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import sys
import re
import argparse
import logging
from pathlib import Path
from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.util import Util
from pytatoo.fs import FsLocal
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

    current_working_directory = Path.cwd()

    # create folder containing extra files that shall be stored on the target
    filesystem_extra_directory: Path = current_working_directory.joinpath('_ct_fs_extra')
    FsLocal.create_directory(filesystem_extra_directory)

    runtime_dependencies = PhmBaseConan.comptest_runtime_dependencies
    if "linux" in args.variant:
        runtime_dependencies.extend(PhmBaseConan.comptest_runtime_dependencies_linux_only)

    # construct target test image object
    target_test_image: TargetImageBuilder = TargetImageBuilder(
        build_artifact_directory=current_working_directory.joinpath('_ct_image'),
        filesystem_extra_directory=filesystem_extra_directory,
        additional_packages=runtime_dependencies,
        tool_base_directory=current_working_directory.joinpath('_ct_tools')
    )

    if args.command in ['all', 'install']:
        # install tooling
        LOGGER.info('install tooling')
        target_test_image.install()

    if args.command in ['all', 'image', 'image+assembly']:
        # build the target test image````
        LOGGER.info('build target test image')
        copy_paths = []
        copy_paths.append(current_working_directory.joinpath('_bin', 'tests'))
        # Copy debug apps for Linux target
        if "Linux" in args.domain:
            copy_paths.append(current_working_directory.joinpath('tools', 'debug', 'debug_apps'))
        setup_env(args.sanitize, filesystem_extra_directory)
        for path in copy_paths:
            FsLocal.copy(path, filesystem_extra_directory)

        target_test_image.create()

    if args.command in ['all', 'assembly', 'image+assembly']:
        # assemble all artifacts needed for the test execution in '_ct' folder
        LOGGER.info('assemble test artifacts')

        test_dir = current_working_directory.joinpath('_ct')
        FsLocal.create_directory(test_dir)

        # Store variant data for later use in conftest.py
        variant_management.store(test_dir)

        # extract the images produced by JSPL to '_ct' folder
        target_test_image.copy_target_image_files(test_dir)

        # qemu_config.json for QEMU startup
        FsLocal.copy(current_working_directory.joinpath('tests', 'VRTE_SCT', 'scripts', 'qemu-config.json'), test_dir)
        FsLocal.copy(current_working_directory.joinpath('tests', 'conftest.py'), test_dir)

        # pytest test files
        FsLocal.copy(current_working_directory.joinpath('tests', 'VRTE_SCT', 'pytest'), test_dir)

    # target info not used here, added for demo purposes
    target_info = variant_management.variant_data.target_info
    LOGGER.info('os: %s v%s', target_info.operating_system.name, target_info.operating_system.version)
    LOGGER.info('architecture: %s', target_info.architecture)

if __name__ == '__main__':
    main()
