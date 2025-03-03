#!/usr/bin/env python3
""" unit test setup """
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
import os
import sys
import glob
from pathlib import Path
from typing import List
from pytatoo.target_test_image import TargetTestImage
from pytatoo.util import Util
from pytatoo.variant_management import VariantManagement
sys.path.append(str(Path(__file__).resolve().parent.parent.parent.parent))
import conanfile_daemon_requirements

LOGGER: logging.Logger = logging.getLogger(__name__)
PROJECT_PATH = Path(__file__).resolve().parent.parent.parent.parent

#
# list all conan runtime dependencies needed on the target
#
conan_runtime_dependencies: List[str] = [
    conanfile_daemon_requirements.core_types,
    conanfile_daemon_requirements.exm_stateclient_lib,
    conanfile_daemon_requirements.execution_manager_configuration,
    conanfile_daemon_requirements.googletest_vrte,
]

def get_files_via_pattern( f_Dir ):
    files = glob.glob(str(f_Dir))
    filesFilter = []
    for file in files:
        filesFilter.append(file)
    return filesFilter

def assemble_test_image_fs_extra_directory(test_image_fs_extra_directory):

    cwd = Path.cwd()
    source_build = cwd/'_build'

    # libs
    dest_lib = test_image_fs_extra_directory/'tests'/'UT'/'lib'
    for lib in get_files_via_pattern( source_build /'lib'/'*.so'):
        Util.copy(lib, dest_lib)

    for lib in get_files_via_pattern( source_build /'_ut_lib'/'*.so'):
        Util.copy(lib, dest_lib)

    for lib in get_files_via_pattern( source_build /'tests'/'*.so'):
        Util.copy(lib, dest_lib)

    # ut binaries
    dest_ut = test_image_fs_extra_directory/'tests'/'ut'
    for ut_binary in get_files_via_pattern( source_build /'VRTE_UT'/'**'/'*_UT'):
        folderPath =  os.path.basename(str(ut_binary)).replace("_UT", "")
        Util.copy(ut_binary, dest_ut/folderPath)

    dest_scripts = test_image_fs_extra_directory/'tests'
    Util.copy(PROJECT_PATH/'tests'/'VRTE_UT'/'scripts'/'run_tests.sh', dest_scripts)

def _is_pipeline_build():
    return os.getenv('AZURE_DEVOPS_EXT_PAT') != None

def main():
    """ main """
    args: argparse.Namespace = Util.parse_arguments()
    # read variant data
    variant_management: VariantManagement = VariantManagement(Path(args.profiles_path), args.variant, args.domain)

    cwd = Path.cwd()

    # create folder containing extra files that shall be stored on the target
    test_image_fs_extra_directory: Path = cwd/'_ut_fs_extra'
    Util.create_directory(test_image_fs_extra_directory)

    # construct target test image object
    target_test_image: TargetTestImage = TargetTestImage(
        variant_data=variant_management.variant_data,
        build_artifact_directory=cwd/'_ut_image',
        filesystem_extra_directory=test_image_fs_extra_directory,
        additional_packages=conan_runtime_dependencies,
        tool_base_directory=cwd/'_ut_tools'
    )

    if args.command in ['all', 'install']:
        # install tooling
        LOGGER.info('install tooling')
        target_test_image.install()

    if args.command in ['all', 'image', 'image+assembly']:
        # Build the target test image. Everything which needs to
        # be on the qemu target image has to be copied to the
        # test_image_fs_extra_directory after that target_test_image.create()
        # can be called.
        LOGGER.info('build target test image')
        assemble_test_image_fs_extra_directory(test_image_fs_extra_directory)
        target_test_image.create()

    if args.command in ['all', 'assembly', 'image+assembly']:
        # Assemble all artifacts needed for the test execution in ut_dir folder.
        # The ut_dir folder can be mounted in the ut docker-image for
        # manual execution of tests.
        LOGGER.info('assemble test artifacts')

        ut_dir = cwd/'_ut'
        Util.create_directory(ut_dir)

        # store variant data for later use in ut_run.py
        variant_management.store(ut_dir)

        # copy UT test execution entry point script
        Util.copy(PROJECT_PATH/'tests'/'VRTE_UT'/'scripts'/'ut_run.py', ut_dir)

        # extract the images produced by JSPL to ut_dir
        target_test_image.copy_target_image_files(ut_dir)

        # qemu_config.json for QEMU startup
        Util.copy(PROJECT_PATH/'tests'/'VRTE_UT'/'scripts'/'qemu-config.json', ut_dir)

        # qemu_config.json for QEMU startup
        Util.copy(PROJECT_PATH/'tests'/'VRTE_UT'/'scripts'/'start_qemu.py', ut_dir)

if __name__ == '__main__':
    main()